#include "windows.h"
#include "define.h"
#include "FamilyAttr.h"
#include "Family.h"
#include "FamilyMgr.h"
#include "User.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "MagicFieldMgr.h"
#include "Network/MsgPlayer.h"
#include "Network/MsgTalk.h"
#include "UserManager.h"
char	szFamilyAttrTable[] = "cq_family_attr";
MYHEAP_IMPLEMENTATION(CFamilyAttr,s_heap)
CFamilyAttr::CFamilyAttr()
{
	m_pData	= NULL;
}
CFamilyAttr::~CFamilyAttr()
{
	SaveInfo();
	if(m_pData)
		m_pData->Release();
}
CFamilyAttr* CFamilyAttr::CreateNew(OBJID idProcess, CUser* pUser)
{
	CFamilyAttr* pAttr = new CFamilyAttr;
	CHECKF(pAttr);
	pAttr->m_idProcess	= idProcess;
	pAttr->m_pUser		= pUser;
	return pAttr;
}
bool CFamilyAttr::Create()
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(!m_pData);
	CHECKF(m_pUser);

	m_pData = CFamilyAttrData::CreateNew();
	CHECKF(m_pData);
	if(!m_pData->Create(m_pUser->GetID(), Database()) || m_pData->GetID() == ID_NONE)
	{
		SAFE_RELEASE(m_pData);
		return true;
	}
	CFamily* pFamily = FamilyMgr()->QueryFamily(GetFamilyID());
	if(!pFamily)
	{
		m_pData->DeleteRecord();
		SAFE_RELEASE(m_pData);
		return true;
	}
	if(m_pData->GetInt(FAMILYATTRDATA_rank) == FAMILY_MBRANK_LEADER)
	{
		if(pFamily->QueryMember(m_pUser->GetID(), NULL))
			return true;
		pFamily->AddMember(m_pUser->GetID(), m_pUser->GetName(), FAMILY_MBRANK_LEADER);
		pFamily->SetInt(FAMILYDATA_amount, pFamily->GetMemberAmount(false), true, false);
		return true;
	}
	if(!pFamily->IsMateMember(m_pUser->GetID()))
		return true;
	if(m_pUser->IsMarried() && pFamily->IsNormalMemberByName(m_pUser->GetMate()))
		return true;
	LeaveFamily(false, false);
	return true;
}
CFamily* CFamilyAttr::QueryFamily()
{
	OBJID idFamily = GetFamilyID();
	if(idFamily == ID_NONE)
		return NULL;
	if(m_pFamily && m_pFamily->GetID() == idFamily)
		return m_pFamily;
	CFamily* pFamily = FamilyMgr()->QueryFamily(GetFamilyID());
	if(pFamily)
		m_pFamily = pFamily;
	return m_pFamily;
}
bool CFamilyAttr::HaveFamily()
{
	return GetFamilyID() != ID_NONE;
}
bool CFamilyAttr::SaveInfo()
{
	if(m_pData)
		return m_pData->Update();
	return true;
}
bool CFamilyAttr::SyncFamilyInfo(bool bAnnounce)
{
	CHECKF(m_pUser);

	SendInfoToClient();
	CMsgPlayer	msgPlayer;
	IF_OK(msgPlayer.Create(m_pUser->QueryRole()))
		m_pUser->BroadcastRoomMsg(&msgPlayer, true);
	if(bAnnounce)
	{
		LPCTSTR pszAnnounce = "";
		CFamily* pFamily = FamilyMgr()->QueryFamily(GetFamilyID());
		if(pFamily)
			pszAnnounce = pFamily->GetStr(FAMILYDATA_ANNOUNCE);
		CMsgTalk	msg;
		IF_OK(msg.Create( SYSTEM_NAME, m_pUser->GetName(), pszAnnounce, NULL, 0xff0000, _TXTATR_FAMILY_ANNOUNCE))
			m_pUser->SendMsg(&msg);
	}
	return true;
}
#include "Network/MsgFamilyAttrInfo.h"
#include "Network/MsgFamilyMemberInfo.h"
bool CFamilyAttr::SendInfoToClient()
{
	CHECKF(m_pUser);
	MK_FAMILYATTR_INFO	info;

	CHECKF(GetInfoEx( &info ));
	CMsgFamilyAttrInfo	msg;

	IF_OK(msg.Create( &info ))
		m_pUser->SendMsg(&msg);
	return true;
}
bool CFamilyAttr::GetInfoEx(MK_FAMILYATTR_INFO* pInfo)
{
	CHECKF(pInfo && m_pUser);
	memset(pInfo, 0, sizeof(MK_FAMILYATTR_INFO));
	if(!m_pData)
		return true;
	OBJID idFamily		= m_pData->GetInt(FAMILYATTRDATA_family_id);
	pInfo->usRank		= m_pData->GetInt(FAMILYATTRDATA_rank);
	pInfo->nProffer		= m_pData->GetInt(FAMILYATTRDATA_proffer);
	if(idFamily == ID_NONE)
		return true;
	CFamily* pFamily = FamilyMgr()->QueryFamily(idFamily);
	if(pFamily)
	{
		pInfo->idFamily		= idFamily;
		SafeCopy(pInfo->szFamilyName, pFamily->GetStr(FAMILYDATA_family_name), 16);
		pInfo->usFamilyRank	= pFamily->GetInt(FAMILYDATA_RANK);
		SafeCopy(pInfo->szLeaderName, pFamily->GetStr(FAMILYDATA_LEADER_NAME), 16);
		pInfo->i64Money		= pFamily->GetInt64(FAMILYDATA_MONEY);
		pInfo->nRepute		= pFamily->GetInt(FAMILYDATA_REPUTE);
		pInfo->nAmount		= pFamily->GetInt(FAMILYDATA_amount);
		pInfo->idChallengeMap	= pFamily->GetInt(FAMILYDATA_CHALLENGE_MAP);
		pInfo->idFamilyMap	= pFamily->GetInt(FAMILYDATA_FAMILY_MAP);
		pInfo->nFightMapAttr	= pFamily->GetFightMapAttr();
		pInfo->nStarTower	= pFamily->GetStarTower();
	}
	return true;
}
bool CFamilyAttr::GetInfo(MK_FAMILYATTR_BRIEF* pInfo)
{
	CHECKF(pInfo && m_pUser);
	memset(pInfo, 0, sizeof(MK_FAMILYATTR_BRIEF));
	bool bAutoExercise = false;
	if(m_pUser->QueryUserData())
		bAutoExercise = m_pUser->QueryUserData()->GetAutoExercise() != 0;
	pInfo->idUser	= m_pUser->GetID();
	pInfo->dwAutoExercise	= bAutoExercise;
	if(m_pData)
	{
		pInfo->idFamily		= m_pData->GetInt(FAMILYATTRDATA_family_id);
		pInfo->nRank		= m_pData->GetInt(FAMILYATTRDATA_rank);
		pInfo->nProffer		= m_pData->GetInt(FAMILYATTRDATA_proffer);
		pInfo->nJoinDate	= m_pData->GetInt(FAMILYATTRDATA_join_date) / 100;
	}
	return true;
}
bool CFamilyAttr::GetMemberInfo(MK_FAMILY_MEMBER_INFO* pInfo)
{
	CHECKF(pInfo && m_pUser);
	memset(pInfo, 0, sizeof(*pInfo));
	bool bAutoExercise = false;
	if(m_pUser->QueryUserData())
		bAutoExercise = m_pUser->QueryUserData()->GetAutoExercise() != 0;
	SafeCopy(pInfo->szName, m_pUser->GetName(), 16);
	SafeCopy(pInfo->szMate, m_pUser->GetMate(), 16);
	pInfo->dwLookFace	= m_pUser->GetLookFace();
	pInfo->ucLevel		= m_pUser->GetLev();
	pInfo->ucProfession	= m_pUser->GetProfession();
	pInfo->nProffer		= GetInt(FAMILYATTRDATA_proffer);
	pInfo->usPart14		= m_pUser->GetPk();
	pInfo->usRank		= GetInt(FAMILYATTRDATA_rank);
	pInfo->dwAutoExercise		= bAutoExercise;
	return true;
}
bool CFamilyAttr::JoinFamily(OBJID idFamily, int nRank, int nProffer)
{
	CHECKF(!m_pData && m_pUser);
	m_pData = CFamilyAttrData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create( m_pUser->GetID(), Database() ))
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}
	bool bAutoExercise = false;
	if(m_pUser->QueryUserData())
		bAutoExercise = m_pUser->QueryUserData()->GetAutoExercise() != 0;
	OBJID idUser = m_pUser->GetID();
	m_pData->SetInt(FAMILYATTRDATA_id, idUser);
	m_pData->SetInt(FAMILYATTRDATA_family_id, idFamily);
	m_pData->SetInt(FAMILYATTRDATA_rank, nRank);
	m_pData->SetInt(FAMILYATTRDATA_proffer, nProffer);
	m_pData->SetInt(FAMILYATTRDATA_join_date, ::TimeGet(TIME_MINUTE, 0));
	m_pData->SetInt(FAMILYATTRDATA_auto_exercise, bAutoExercise);
	if(m_pData->InsertRecord() != idUser)
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}
	CFamily* pFamily = FamilyMgr()->QueryFamily(idFamily);
	if(pFamily)
	{
		pFamily->AddInt(FAMILYDATA_amount, 1, true, false);
		pFamily->AddMember(m_pUser->GetID(), m_pUser->GetName(), nRank);
		pFamily->SendFamilyToUser(m_pUser);
		m_pFamily = pFamily;
	}
	SyncFamilyInfo(false);
	if(pFamily)
	{
		MK_FAMILY_MEMBER info;
		memset(&info, 0, sizeof(info));
		if(pFamily->QueryMember(m_pUser->GetID(), &info))
			pFamily->BroadcastMemberChange(&info, m_pUser, true);
	}
	return true;
}
bool CFamilyAttr::LeaveFamily(bool bKick, bool bDelRole)
{
	CHECKF(m_pData && m_pUser);
	OBJID idFamily = m_pData->GetInt(FAMILYATTRDATA_family_id);
	if(bDelRole)
	{
		if(m_pData->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_LEADER)
			m_pData->DeleteRecord();
	}
	else
		m_pData->DeleteRecord();
	SAFE_RELEASE(m_pData);

	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	CFamily* pFamily = FamilyMgr()->QueryFamily(idFamily);
	if(pFamily)
	{
		pFamily->QueryMember(m_pUser->GetID(), &info);
		IF_OK(pFamily->GetInt( FAMILYDATA_amount ) > 0)
			pFamily->AddInt(FAMILYDATA_amount, -1, true, true);
		pFamily->DelMember(m_pUser->GetID());
	}
	SyncFamilyInfo(false);
	if(pFamily && info.idPlayer != ID_NONE)
		pFamily->BroadcastMemberChange(&info, m_pUser, false);
	FamilyMgr()->AddLeaveTimes(m_pUser->GetID());
	MgcFieldMgr()->DelFieldByUser(m_pUser, 5, NULL);
	return true;
}
bool CFamilyAttr::SendFamilyInfo()
{
	CHECKF(m_pUser);
	if(m_pUser->IsMarried())
	{
		CFamily* pFamily = m_pUser->QueryFamilyAttr() ? m_pUser->QueryFamilyAttr()->QueryFamily() : NULL;
		if(pFamily)
		{
			pFamily->AddMateMember(m_pUser, NULL);
			return true;
		}
		CUser* pMate = UserManager()->GetUser(m_pUser->GetMate());
		if(pMate)
		{
			CFamily* pMateFamily = pMate->QueryFamilyAttr() ? pMate->QueryFamilyAttr()->QueryFamily() : NULL;
			if(pMateFamily)
			{
				pMateFamily->AddMateMember(pMate, m_pUser);
				return true;
			}
		}
	}
	return true;
}
bool CFamilyAttr::JoinFamilyAsMate(OBJID idMember, OBJID idFamily, int nRank, int nProffer)
{
	CHECKF(!m_pData && m_pUser);
	CFamily* pFamily = QueryFamily();
	if(pFamily)
		return pFamily->GetID() == idFamily;
	if(FamilyMgr()->GetLeaveTimes(m_pUser->GetID()) > 0)
		return false;
	return JoinFamily(idFamily, nRank, nProffer);
}
bool CFamilyAttr::MateLeave(OBJID idMember, bool bKick)
{
	CHECKF(m_pData && m_pUser);
	if(m_pData->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_MATE)
		return false;
	CFamily* pFamily = QueryFamily();
	CHECKF(pFamily);
	if(!pFamily->QueryMember(idMember, NULL))
		return false;
	return LeaveFamily(bKick, false);
}
bool CFamilyAttr::ChangeFamily(OBJID idFamily, int nRank, int nProffer)
{
	CHECKF(m_pData && m_pUser);

	CFamily* pOldFamily = QueryFamily();
	CFamily* pNewFamily = FamilyMgr()->QueryFamily(idFamily);
	CHECKF(pOldFamily && pNewFamily);

	OBJID idUser = m_pUser->GetID();
	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	if(pOldFamily->QueryMember(idUser, &info))
	{
		pOldFamily->DelMember(idUser);
		pOldFamily->AddInt(FAMILYDATA_amount, -1, true, true);
		if(info.idPlayer != ID_NONE)
			pOldFamily->BroadcastMemberChange(&info, m_pUser, false);
	}
	m_pData->SetInt(FAMILYATTRDATA_family_id, idFamily);
	m_pData->SetInt(FAMILYATTRDATA_rank, nRank);
	m_pData->SetInt(FAMILYATTRDATA_proffer, nProffer);
	m_pData->SetInt(FAMILYATTRDATA_join_date, ::TimeGet(TIME_DAY, 0));
	m_pData->Update();
	pNewFamily->AddInt(FAMILYDATA_amount, 1, true, false);
	pNewFamily->AddMember(m_pUser->GetID(), m_pUser->GetName(), nRank);
	pNewFamily->SendFamilyToUser(m_pUser);
	m_pFamily = pNewFamily;
	SyncFamilyInfo(false);
	memset(&info, 0, sizeof(info));
	if(pNewFamily->QueryMember(m_pUser->GetID(), &info))
		pNewFamily->BroadcastMemberChange(&info, m_pUser, true);
	FamilyMgr()->AddLeaveTimes(m_pUser->GetID());
	return true;
}
bool CFamilyAttr::DonateMoney(int nMoney, bool bUpdate, bool bSync)
{
	CHECKF(m_pUser && m_pData);

	if(m_pUser->GetMoney() < nMoney)
		return false;

	CFamily* pFamily = QueryFamily();
	CHECKF(pFamily);
	int nDonate = pFamily->AddMoneyLimit(nMoney, bUpdate, false);
	if(nDonate <= -1)
		return false;
	if(nDonate > 0)
	{
		m_pUser->SpendMoney(nDonate, bSync);
		AddProffer(nDonate, bUpdate, bSync);
		char szMsg[1024];
		sprintf(szMsg, "%s donated %d to the Family, laying a good foundation for its future.", m_pUser->GetName(), nDonate);
		pFamily->BroadcastFamilyMsg(szMsg, NULL);
		if(pFamily->IsMoneyFull())
			m_pUser->SendSysMsg("After your donation of %d gold, the Family fund is plentiful.", nDonate);
		return true;
	}
	m_pUser->SendSysMsg("The Family fund is plentiful; no donation is needed for now.");
	return true;
}
bool CFamilyAttr::AddProffer(int nProffer, bool bUpdate, bool bSync)
{
	CHECKF(m_pUser && m_pData);
	int nLeft = 0x7FFFFFFF - nProffer - m_pData->GetInt(FAMILYATTRDATA_proffer);
	int nNewProffer = 0x7FFFFFFF;
	if(nLeft > 0)
		nNewProffer -= nLeft;
	SetInt(FAMILYATTRDATA_proffer, nNewProffer, bUpdate, bSync);
	return true;
}
bool CFamilyAttr::OnFamilyDismiss()
{
	CHECKF(m_pUser && m_pData);

	FamilyMgr()->AddLeaveTimes(m_pUser->GetID());
	m_pData->DeleteRecord();
	SAFE_RELEASE(m_pData);
	SyncFamilyInfo(false);
	MgcFieldMgr()->DelFieldByUser(m_pUser, 5, NULL);
	return true;
}
bool CFamilyAttr::AddInt(FAMILYATTRDATA idx, int nData, bool bUpdate, bool bSync)
{
	CHECKF(idx > FAMILYATTRDATA_MIN && idx < FAMILYATTRDATA_MAX);
	CHECKF(m_pData);
	m_pData->SetInt(idx, m_pData->GetInt(idx) + nData);
	if(bUpdate)
		m_pData->Update();
	if(bSync)
		SendInfoToClient();
	return true;
}
bool CFamilyAttr::SetInt(FAMILYATTRDATA idx, int nData, bool bUpdate, bool bSync)
{
	CHECKF(idx > FAMILYATTRDATA_MIN && idx < FAMILYATTRDATA_MAX);
	CHECKF(m_pData);
	m_pData->SetInt(idx, nData);
	if(bUpdate)
		m_pData->Update();
	if(bSync)
		SendInfoToClient();
	return true;
}
CFamily* CUser::QueryFamily()
{
	return m_pFamilyAttr ? m_pFamilyAttr->QueryFamily() : NULL;
}
OBJID CUser::GetFamilyID()
{
	return m_pFamilyAttr ? m_pFamilyAttr->GetFamilyID() : ID_NONE;
}
int CUser::GetFamilyMemberRank()
{
	return m_pFamilyAttr ? m_pFamilyAttr->GetInt(FAMILYATTRDATA_rank) : 0;
}
