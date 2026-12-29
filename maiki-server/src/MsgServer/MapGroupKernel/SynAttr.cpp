#include "allmsg.h"
#include "common.h"
#include "User.h"
#include "SynAttr.h"
#include "MapGroup.h"
#include "AutoPtr.h"
#include "MsgSyndicate.h"
#include "MsgSynAttrInfo.h"
#include "SynManager.h"
#include "SynProfferSort.h"
#include "BoothMgr.h"
#include "MagicFieldMgr.h"
#include "VariableSet.h"
#include "G_Common.h"
#include "MsgSynProfferAttrib.h"
const int	MINI_SUB_SYN			= 20;

MYHEAP_IMPLEMENTATION(CSynAttr,s_heap)
char	szSynAttrTable[]	= _TBL_SYNATTR;
CSynAttr::CSynAttr()
{
	m_pData	= NULL;
	m_nProfferInc=0;
	strcpy(m_szAssistant, "");
	m_pSynUserEudSortMgr	= NULL;
}

CSynAttr::~CSynAttr()
{
	SaveInfo();
	if(m_pData)
		m_pData->Release();
	if(m_pSynUserEudSortMgr)
		m_pSynUserEudSortMgr->Release();
}

CSynAttr* CSynAttr::CreateNew(PROCESS_ID idProcess, CUser* pUser)
{
	CSynAttr* pSynAttr = new CSynAttr;
	CHECKF(pSynAttr);

	pSynAttr->m_idProcess	= idProcess;
	pSynAttr->m_pUser		= pUser;

	return pSynAttr;
}

bool CSynAttr::Create(IRecordset* pRes)
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(m_pUser);
	CHECKF(!m_pData);

	if(!pRes)
		return true;

	m_pData	= CSynAttrData::CreateNew();
	CHECKF(m_pData);

	if(!m_pData->Create(pRes))
	{
		ASSERT(!"SynAttr::Create");
		SAFE_RELEASE (m_pData);
		return true;
	}

	if(SynManager()->QuerySyndicate(GetSynID()) == NULL)
	{
		SAFE_RELEASE (m_pData);
		return true;
	}

	CSyndicate* pSyn = QuerySyndicate();
	if(pSyn)
	{
		if(m_pData->GetInt(SYNATTRDATA_RANK) == RANK_Leader && !pSyn->IsMember(m_pUser->GetID()))
		{
			AddMemberList(pSyn->GetID(), m_pUser->GetName(), m_pUser->GetLev(), RANK_Leader);
			pSyn->SetInt(SYNDATA_AMOUNT, pSyn->QueryMemberSet()->GetAmount(), true);
			pSyn->SynchroInfo(true);
		}

		int nEudProffer = pSyn->GetUserShare(m_pUser->GetID());
		if(m_pData)
		{
			m_pData->SetInt(SYNATTRDATA_PROFFER_EUDEMON, nEudProffer);
			m_pData->Update();
		}
	}

	m_pSynUserEudSortMgr	= new CSynUserEudSortMgr;
	if(m_pSynUserEudSortMgr)
		m_pSynUserEudSortMgr->Create(m_pUser);

	return true;
}

bool CSynAttr::SendInfoToClient(bool bBrief)
{
	CHECKF(m_pUser);

	SynAttrInfoStruct	info;
	GetInfo(&info);

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if (!pSyn)
		return true;

	CMsgSynAttrInfo msg;
	IF_OK(msg.Create(&info, pSyn))
		m_pUser->SendMsg(&msg);

	if(!bBrief)
	{
		LPCTSTR pAssistantName = GetAssistantName();
		if(pAssistantName)
		{
			CMsgName msgName;
			IF_OK(msgName.Create(NAMEACT_SYN_ASSISTANTNAME, pAssistantName, m_pUser->GetID()))
				m_pUser->SendMsg(&msgName);
		}

		SendProfferAttrib(0, NULL);
	}
	return true;
}

bool CSynAttr::SaveInfo()
{
	if(m_pData)
		return m_pData->Update();
	return true;
}

bool CSynAttr::GetInfo(SynAttrInfoStruct* pInfo)
{
	CHECKF(pInfo && m_pUser);
	memset(pInfo, 0, sizeof(SynAttrInfoStruct));
	pInfo->id			= m_pUser->GetID();
	if(m_pData)
	{
		pInfo->idSyn		= m_pData->GetInt(SYNATTRDATA_SYNID);
		pInfo->usRank		= GetSynRank();
		pInfo->usRankShow	= GetSynRankShow();
		pInfo->nProffer		= m_pData->GetInt(SYNATTRDATA_PROFFER);
		pInfo->nProfferInc	= m_pData->GetInt(SYNATTRDATA_PROFFERINC);
		pInfo->usMantle		= 0;
		pInfo->ucLevel		= m_pData->GetInt(SYNATTRDATA_MEMBERLEVEL);
	}

	return true;
}

bool CSynAttr::AppendSynAttr(SynAttrInfoStruct* pInfo)
{
	CHECKF(!m_pData);
	if(pInfo->idSyn != ID_NONE)
	{
		m_pData = CSynAttrData::CreateNew();
		CHECKF(m_pData);
		IF_NOT(m_pData->Create(GameDataDefault()->GetSynAttrData(), pInfo->id))
			return false;

		m_pData->SetInt(SYNATTRDATA_SYNID, pInfo->idSyn);
		SetRank(pInfo->usRank, false);
		m_pData->SetInt(SYNATTRDATA_PROFFER, pInfo->nProffer);
		m_pData->SetInt(SYNATTRDATA_PROFFERINC, pInfo->nProfferInc);
		m_pData->SetInt(SYNATTRDATA_MEMBERLEVEL, pInfo->ucLevel);
		m_pData->ClearUpdateFlags();
	}

	return true;
}

bool CSynAttr::CreateSyndicate(LPCTSTR szName, int nMoney)
{
	CHECKF(!m_pData && m_pUser);

	CreateSyndicateInfo	info;
	info.idSyn	= ID_NONE;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	SafeCopy(info.szTenet, DEFAULT_TENET, MAX_TENETSIZE);
	SafeCopy(info.szLeaderTitle, DEFAULT_TENET, _MAX_NAMESIZE);
	info.nMemberTitle	= m_pUser->GetMemberTitle();
	info.idLeader	= m_pUser->GetID();
	SafeCopy(info.szLeader, m_pUser->GetName(), _MAX_NAMESIZE);
	info.nMoney		= nMoney;
	info.idFealty	= ID_NONE;
	info.nMantle	= 0;
	info.nSynFlag	= 0;

	OBJID idSyn = SynManager()->QuerySynchro()->CreateSyndicate(&info);
	if(idSyn == ID_NONE)
	{
		m_pUser->SendSysMsg("You are forbidden to use this /rank9999 name.");
		return false;
	}

	if(!JoinSyn(idSyn, RANK_Leader, nMoney, true))
	{
		::GmLogSave("Error: player[%s] created a Legion, but the leader's record can't be created!", m_pUser->GetName());
		LOGERROR("Error: player[%s] created a Legion, but the leader's record can't be created!", m_pUser->GetName());
	}
	CHECKF(m_pData);

	CSyndicate* pSyn = QuerySyndicate();
	if(pSyn)
	{
		CSynProfferSortMgr* pSortMgr = pSyn->QuerySynProfferSortMgr();
		pSortMgr->Update(1, m_pUser->GetID(), nMoney);
		pSortMgr->Update(2, m_pUser->GetID(), nMoney);
		pSortMgr->Update(3, m_pUser->GetID(), 0);
		pSortMgr->Update(4, m_pUser->GetID(), 0);
		pSortMgr->Update(5, m_pUser->GetID(), 0);
		pSortMgr->Update(6, m_pUser->GetID(), 0);
		DWORD dwRedFlower = 0, dwWhiteFlower = 0;
		CUserData* pUserData = m_pUser->QueryUserData();
		if(pUserData && m_pUser->GetSex() == SEX_WOMAN)
		{
			dwRedFlower		= pUserData->GetInfo().dwFlower;
			dwWhiteFlower	= pUserData->GetInfo().dwFlower_w;
		}
		pSortMgr->Update(7, m_pUser->GetID(), dwRedFlower);
		pSortMgr->Update(8, m_pUser->GetID(), dwWhiteFlower);
	}

	return true;
}

bool CSynAttr::JoinSyn(OBJID idSyn, int nRank, int nProffer, bool bKeepRank)
{
	CHECKF(!m_pData && m_pUser);

	m_pData	= CSynAttrData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(GameDataDefault()->GetSynAttrData(), m_pUser->GetID()))
	{
		m_pData->Release();
		m_pData = NULL;
		return false;
	}
	if(!bKeepRank)
		nRank	= RANK_Normal;
	ResetProffer(false);
	m_pData->SetInt(SYNATTRDATA_ID, m_pUser->GetID());
	m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
	m_pData->SetInt(SYNATTRDATA_RANK, nRank);
	m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);
	m_pData->SetInt(SYNATTRDATA_PROFFERINC, nProffer);
	m_pData->SetInt(SYNATTRDATA_TIMEONLINE, 0);
	m_pData->SetInt(SYNATTRDATA_TIMEDETECTED, ::TimeGet(TIME_SECOND));
	CUserData* pUserData = m_pUser->QueryUserData();
	if(pUserData)
	{
		m_pData->SetInt(SYNATTRDATA_FLOWER, pUserData->GetInfo().dwFlower);
		m_pData->SetInt(SYNATTRDATA_FLOWER_W, pUserData->GetInfo().dwFlower_w);
	}

	if(m_pData->InsertRecord() != m_pUser->GetID())
	{
		m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
		m_pData->SetInt(SYNATTRDATA_RANK, nRank);
		m_pData->SetInt(SYNATTRDATA_PROFFER, nProffer);
		m_pData->SetInt(SYNATTRDATA_PROFFERINC, nProffer);
		m_pData->Update();
	}

	AddMemberList(idSyn, m_pUser->GetName(), m_pUser->GetLev(), nRank);

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(pSyn)
	{
		pSyn->AddData(SYNDATA_AMOUNT, 1, false, true);
		pSyn->AddData(SYNDATA_REPUTE, REPUTE_PER_MEMBER, false, true);
		pSyn->AddMoney(MONEY_PER_MEMBER, false);
	}

	SynchroInfo(true);
	if(pSyn)
	{
		pSyn->SendInfoToClient(m_pUser);
		pSyn->SendPostLowest(m_pUser);
	}
	SAFE_RELEASE(m_pSynUserEudSortMgr);
	m_pSynUserEudSortMgr	= new CSynUserEudSortMgr;
	if(m_pSynUserEudSortMgr)
		m_pSynUserEudSortMgr->Create(m_pUser);
	if(pSyn)
		pSyn->SendCoachList(m_pUser);
	return true;
}

bool CSynAttr::AddMemberList(OBJID idSyn, LPCTSTR szName, int nLevel, int nRank)
{
	CHECKF(m_pUser);
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
	IF_OK(pSyn)
	{
		OBJID idAssistant = ID_NONE, idMaster = ID_NONE;
		if(m_pData)
		{
			idAssistant	= m_pData->GetInt(SYNATTRDATA_ASSISTANT_ID);
			idMaster	= m_pData->GetInt(SYNATTRDATA_MASTER_ID);
		}
		pSyn->AddMember(m_pUser->GetID(), szName, nRank, idAssistant, idMaster, m_pUser->GetMate(), nLevel, 0);
	}

	return true;
}

void CSynAttr::UpLevel(int nLevel)
{
}

void CSynAttr::SynchroInfo(BOOL bAnnounce)
{
	CHECK(m_pUser);
	SynAttrInfoStruct	info;
	GetInfo(&info);
	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	CMsgSynAttrInfo msg;
	IF_OK(msg.Create(&info, pSyn))
		m_pUser->SendMsg(&msg);

	LPCTSTR pAssistantName = GetAssistantName();
	if(pAssistantName)
	{
		CMsgName msgName;
		IF_OK(msgName.Create(NAMEACT_SYN_ASSISTANTNAME, pAssistantName, m_pUser->GetID()))
			m_pUser->SendMsg(&msgName);
	}
	SendProfferAttrib(0, NULL);

	CMsgPlayer msgPlayer;
	IF_OK(msgPlayer.Create(m_pUser->QueryRole()))
		m_pUser->BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);

	if(bAnnounce)
	{
		LPCTSTR pAnnounce = "";
		if(pSyn)
		{
			CSyndicate* pMaster = pSyn->GetMasterSyn();
			ASSERT(pMaster);
			pAnnounce = pMaster->GetStr(SYNDATA_ANNOUNCE);
		}
		m_pUser->SendSysMsg(_TXTATR_SYNANNOUNCE, pAnnounce);
	}
}

bool CSynAttr::LeaveSyn(bool bKickout , bool bDeleteRecord , bool bSynchro , bool bKeepLeader)
{
	CHECKF(m_pData);

	OBJID idOldSyn = GetSynID();
	bool bNotLeader = !(bKeepLeader && GetSynRank() == RANK_Leader);

	if(bDeleteRecord && bNotLeader)
		m_pData->DeleteRecord();
	m_pData->Release();
	m_pData	= NULL;

	if(bSynchro)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idOldSyn);
		if(m_pUser)
			DelMemberList(idOldSyn, m_pUser->GetName(), bNotLeader);
		IF_OK(pSyn && pSyn->GetInt(SYNDATA_AMOUNT) > 0)
		{
			pSyn->AddData(SYNDATA_AMOUNT, -1, false, true);
			if (bKickout)
			{
				pSyn->AddData(SYNDATA_REPUTE, -1*REPUTE_KICKOUT, false, true);
				pSyn->AddMoney(-1*MONEY_KICKOUT, false);
			}
			else
			{
				pSyn->AddData(SYNDATA_REPUTE, -1*REPUTE_PER_MEMBER_OUT, false, true);
				pSyn->AddMoney(-1*MONEY_PER_MEMBER_OUT, false);
			}
		}

		SynchroInfo();
	}

	if(m_pUser)
		MapGroup(m_idProcess)->GetBoothMgr()->LeaveSyn(m_pUser, idOldSyn);
	MgcFieldMgr()->DelFieldByUser(m_pUser, 4, NULL);

	return true;
}

bool CSynAttr::DelMemberList(OBJID idOldSyn, LPCTSTR szName, bool bNotLeader)
{
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idOldSyn);
	IF_OK(pSyn)
		pSyn->DelMemberByName(szName, false, bNotLeader);

	return true;
}

bool CSynAttr::SendProfferAttrib(WORD nType, CUser* pTarget)
{
	if(!m_pUser || m_pUser->GetSynID() == ID_NONE)
		return false;

	CSynAttr* pSynAttr = pTarget ? pTarget->QuerySynAttr() : m_pUser->QuerySynAttr();
	OBJID idTarget = pTarget ? pTarget->GetID() : m_pUser->GetID();
	if(!pSynAttr || idTarget == ID_NONE)
		return false;

	CMsgSynProfferAttrib msg;
	switch(nType)
	{
	case SYN_PROFFER_NONE:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_MONEY, pSynAttr->GetProfferMoney()))
		{
			BOOL bSucc = msg.Append(SYN_PROFFER_EXPLOIT, pSynAttr->GetProfferExploit());
			bSucc &= msg.Append(SYN_PROFFER_TRAIN, pSynAttr->GetProfferTrain());
			bSucc &= msg.Append(SYN_PROFFER_EUDEMON, pSynAttr->GetEudProffer());
			bSucc &= msg.Append(SYN_PROFFER_REDFLOWER, pSynAttr->GetRedFlower());
			bSucc &= msg.Append(SYN_PROFFER_WHITEFLOWER, pSynAttr->GetWhiteFlower());
			bSucc &= msg.Append(SYN_PROFFER_EMONEY, pSynAttr->GetProfferEMoney());
			if(bSucc)
				m_pUser->SendMsg(&msg);
		}
		break;
	case SYN_PROFFER_TOTAL:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_TOTAL, pSynAttr->GetProfferTotal()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_EXPLOIT:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_EXPLOIT, pSynAttr->GetProfferExploit()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_MONEY:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_MONEY, pSynAttr->GetProfferMoney()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_TRAIN:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_TRAIN, pSynAttr->GetProfferTrain()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_EUDEMON:
		{
			DWORD dwEudProffer = 0;
			CSyndicate* pSyn = QuerySyndicate();
			if(pTarget)
				pSyn = pTarget->GetSyndicate();
			if(pSyn)
				dwEudProffer = pSyn->GetUserShare(idTarget);

			IF_OK(msg.Create(idTarget, SYN_PROFFER_EUDEMON, dwEudProffer ))
				m_pUser->SendMsg(&msg);
		}
		break;
	case SYN_PROFFER_REDFLOWER:

		IF_OK(msg.Create(idTarget, SYN_PROFFER_REDFLOWER, pSynAttr->GetRedFlower()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_WHITEFLOWER:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_WHITEFLOWER, pSynAttr->GetWhiteFlower()))
			m_pUser->SendMsg(&msg);
		break;
	case SYN_PROFFER_EMONEY:
		IF_OK(msg.Create(idTarget, SYN_PROFFER_EMONEY, pSynAttr->GetProfferEMoney()))
			m_pUser->SendMsg(&msg);
		break;
	}
	return true;
}

bool CSynAttr::AddTrainProffer(DWORD nExp)
{
	if(!m_pUser || m_pUser->GetSynID() == ID_NONE)
		return false;
	CSyndicate* pSyn = QuerySyndicate();
	if(!pSyn)
		return false;
	DWORD dwData = __min(__max(nExp / 100, 1), 10);
	DWORD dwAdd = pSyn->AddDailyProfferLimited(m_pUser->GetID(), dwData, 4);
	if(dwAdd > 0)
	{
		DWORD dwProffer = GetProfferTrain() + dwAdd;
		if(dwProffer >= 2000000000)
			return false;
		SetProfferTrain(dwProffer);
		SendProfferAttrib(4, NULL);
		m_pUser->SendSysMsg("You led new members of your /rank9999 in training and gained %u /rank9999 tutoring contribution.", dwAdd);
	}
	return true;
}

bool CSynAttr::DonateMoney(int nMoney)
{
	if(!m_pUser || m_pUser->GetSynID() == ID_NONE)
		return false;

	if(nMoney < 1000)
		return false;

	if((DWORD)nMoney > m_pUser->GetMoney())
		return false;

	CSyndicate* pSyn = QuerySyndicate();
	if(!pSyn)
		return false;

	if(pSyn->GetInt64(SYNDATA_MONEY) + nMoney >= 9000000000000000000)
	{
		m_pUser->SendSysMsg("The /rank9999 fund is plentiful; no donation is needed for now.");
		return false;
	}

	int nAdd		= nMoney / 1000;
	int nOld		= GetProfferMoney();
	int nProffer	= nOld + nAdd;
	if(nProffer - 300000 <= 0)
		SetProfferMoney((DWORD)nProffer > 0 ? nProffer : 0);
	else if((DWORD)nOld >= 300000)
		SetProfferMoney(nOld + nAdd / 10);
	else
		SetProfferMoney(300000 + (nProffer - 300000) / 10);

	m_pUser->SpendMoney(nMoney, SYNCHRO_TRUE);
	pSyn->AddMoney((__int64)nMoney, false);
	SendProfferAttrib(3, NULL);

	MSGBUF szMsg;
	sprintf(szMsg, "%s donated %u gold to build up the /rank9999!", m_pUser->GetName(), nMoney);
	CMsgTalk	msg;
	IF_OK (msg.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msg);

	return true;
}

bool CSynAttr::DonateEMoney(int nEMoney)
{
	if(!m_pUser || m_pUser->GetSynID() == ID_NONE)
		return false;

	CSyndicate* pSyn = QuerySyndicate();
	if(!pSyn || nEMoney <= 0)
		return false;
	if(m_pUser->GetEmoney() < (DWORD)nEMoney)
		return false;

	if((DWORD)pSyn->GetInt(SYNDATA_EMONEY) >= 0x7FFFFFFF)
		return false;
	if((__int64)(DWORD)(pSyn->GetInt(SYNDATA_EMONEY) + nEMoney) > 0x7FFFFFFF)
		return false;

	IF_NOT(m_pUser->AddAttrib(_USERATTRIB_EMONEY, -nEMoney, SYNCHRO_TRUE))
		return false;

	::EmoneyCostLog(30, m_pUser->GetID(), nEMoney, pSyn->GetID(), 0, 0, 0, 0, 0, 0);
	::EmoneyTraceLog(39, m_pUser->GetID(), pSyn->GetID(), nEMoney);
	pSyn->AddEmoney(nEMoney, false);
	__int64 i64Proffer = (DWORD)GetProfferEMoney() + (__int64)nEMoney * 200;
	SetProfferEMoney(i64Proffer >= 0x7FFFFFFF ? 0x7FFFFFFF : (int)i64Proffer);
	SendProfferAttrib(6, NULL);

	MSGBUF szMsg;
	sprintf(szMsg, "%s, thinking of the Legion's future, generously donated %u EP to the Legion!", m_pUser->GetName(), nEMoney);
	CMsgTalk	msg;
	IF_OK (msg.Create(_TXTATR_SYNDICATE, szMsg))
		pSyn->BroadcastSynMsg(&msg);

	return true;
}

int CSynAttr::AddExploitProffer(int nData)
{
	if(!m_pUser || m_pUser->GetSynID() == ID_NONE || nData == 0)
		return 0;

	int nProffer	= GetProfferExploit();
	int nDaily		= VariableSet()->GetCoolDown(m_pUser->GetID(), 1);
	if(nData > 0)
	{
		if(nDaily >= 1000)
			return 0;
		if(nDaily + nData > 1000)
			nData = 1000 - nDaily;
		nProffer += nData;
		if(nProffer >= 2000000000)
			nProffer = 2000000000;
	}
	else
	{
		nProffer += nData;
		if(nProffer <= -2000000000)
			nProffer = -2000000000;
	}
	VariableSet()->SetCoolDown(m_pUser->GetID(), 1, nDaily + nData);
	SetProfferExploit(nProffer);
	SendProfferAttrib(2, NULL);
	return nData;
}

bool CSynAttr::AddProffer(int nData)
{
	SetProfferMoney(GetProfferMoney() + nData);
	return true;
}

void CSynAttr::SetProffer(int nData)
{
	CHECK(m_pUser && m_pData && nData > 0);
	nData = __min(nData, SYNPROFFER_LIMIT);

	m_pData->SetInt(SYNATTRDATA_PROFFER, nData);

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(m_pUser->GetID(), _USERATTRIB_PROFFER, nData))
		m_pUser->SendMsg(&msg);
}

bool CSynAttr::SetRank(int nRank, bool bLeader )
{
	CHECKF(m_pUser);
	CSyndicate* pSyn = QuerySyndicate();
	IF_OK(pSyn)
	{
		pSyn->SetMemberRank(m_pUser->GetID(), nRank, __LINE__, true);
	}
	return true;
}

int CSynAttr::GetSynRank()
{
	CSyndicate* pSyn = QuerySyndicate();
	IF_OK(pSyn)
	{
		SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(m_pUser->GetID());
		if(pInfo)
			return pInfo->nRank;
	}
	return 0;
}

bool CSynAttr::SetIdRank(OBJID idSyn, int nRank, bool bSynchro)
{
	m_pData->SetInt(SYNATTRDATA_SYNID, idSyn);
	SetRank(nRank, false);
	m_pData->Update();

	if(bSynchro)
		SynchroInfo();
	return true;
}

bool CSynAttr::KickoutMember(LPCTSTR szTarget)
{
	CHECKF(m_pUser && szTarget);

	OBJID idSyn = GetSynID();
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE name='%s' LIMIT 1", _TBL_USER, szTarget);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return false;
	OBJID idUser = pRes->GetInt(0);

	sprintf(szSQL, "SELECT memberlevel FROM %s WHERE id=%u && syn_id=%u  LIMIT 1", _TBL_SYNATTR, idUser, idSyn);
	CAutoPtr<IRecordset> pLevelRes = Database()->CreateNewRecordset(szSQL);
	if(!pLevelRes)
		return false;
	int nMemberLevel = pLevelRes->GetInt(0);
	if(pSyn && !pSyn->CanKickout(nMemberLevel))
		return false;

	sprintf(szSQL, "DELETE FROM %s WHERE id=%u && syn_id=%u && rank!=%u LIMIT 1", _TBL_SYNATTR, idUser, idSyn, RANK_Leader);
	Database()->ExecuteSQL(szSQL, false);

	OBJID	idOldSyn = GetSynID();
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idOldSyn);
		DelMemberList(idOldSyn, szTarget, true);
		IF_OK(pSyn && pSyn->GetInt(SYNDATA_AMOUNT) > 0)
		{
			pSyn->AddData(SYNDATA_AMOUNT, -1, false, true);
			pSyn->AddData(SYNDATA_REPUTE, -1*REPUTE_KICKOUT, false, true);
			pSyn->AddMoney(-1*MONEY_KICKOUT, false);
		}
	}

	CMsgSyndicate MsgSyn;
	IF_OK(MsgSyn.Create(KICKOUT_MEMBER,idUser))
		m_pUser->SendMsg(&MsgSyn);
	return true;
}

DWORD CSynAttr::GetSynRankShow		()
{
	if(GetSynID() != ID_NONE)
		return GetSynRank();
	return RANK_NONE;
}

CSyndicate* CSynAttr::QuerySyndicate()
{
	if(GetSynID() == ID_NONE)
		return NULL;

	if(m_linkSyn && m_linkSyn->GetID() == GetSynID())
		return m_linkSyn;

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(pSyn)
	{
		m_linkSyn	= pSyn->QueryLink();
	}

	return m_linkSyn;
}

void CSynAttr::IncTimeOnline(unsigned short usTimeInc)
{
	DEBUG_TRY

	unsigned int uiTimeOnline = GetTimeOnline();

	if( uiTimeOnline >= TIMEONLINE_FIRSTJOIN )
		return ;

	unsigned int uiTimeSum = uiTimeOnline + usTimeInc;

	m_pData->SetInt(SYNATTRDATA_TIMEONLINE,uiTimeSum);
	m_pData->Update();

	DEBUG_CATCH("void CSynAttr::IncTimeOnline(UINT8 uiTimeInc)")

}

int CSynAttr::GetRankPower()
{
	int nRank = GetSynRank();
	if(nRank <= 201)
		return 100;
	if(nRank <= 490)
		return 105;
	if(nRank <= 590)
		return 110;
	if(nRank <= 690)
		return 120;
	if(nRank <= 890)
		return 130;
	return nRank > 990 ? 150 : 140;
}

LPCTSTR CSynAttr::GetRankTitle(int nRank)
{
	if(nRank == 0)
		nRank = GetSynRank();
	switch(nRank)
	{
	case	100:
		return "/rank100";
	case	201:
		return "/rank201";
	case	401:
		return "/rank401";
	case	402:
		return "/rank402";
	case	403:
		return "/rank403";
	case	404:
		return "/rank404";
	case	405:
		return "/rank405";
	case	420:
		return "/rank420";
	case	490:
		return "/rank490";
	case	510:
		return "/rank510";
	case	511:
		return "/rank511";
	case	520:
		return "/rank520";
	case	521:
		return "/rank521";
	case	590:
		return "/rank590";
	case	600:
	case	611:
		return "/rank611";
	case	602:
		return "/rank602";
	case	610:
		return "/rank610";
	case	620:
		return "/rank620";
	case	680:
		return "/rank680";
	case	690:
		return "/rank690";
	case	840:
		return "/rank840";
	case	850:
		return "/rank850";
	case	880:
		return "/rank880";
	case	890:
		return "/rank890";
	case	920:
		return "/rank920";
	case	980:
		return "/rank980";
	case	990:
		return "/rank990";
	case	1000:
		return "/rank1000";
	}
	return "/rank200";
}

void CSynAttr::SetAssistant(OBJID idAssistant)
{
	CHECK(m_pUser);

	CSyndicate* pSyn = QuerySyndicate();
	IF_OK(pSyn)
		pSyn->SetMemberAssistant(m_pUser->GetID(), idAssistant);
}

OBJID CSynAttr::GetAssistant()
{
	CSyndicate* pSyn = QuerySyndicate();
	if(!pSyn)
		return ID_NONE;
	return pSyn->GetMemberAssistant(m_pUser->GetID());
}

LPCTSTR CSynAttr::GetAssistantName()
{
	if(strcmp(m_szAssistant, "") != 0)
		return m_szAssistant;

	CSyndicate* pSyn = QuerySyndicate();
	if(pSyn)
	{
		OBJID idAssistant = GetAssistant();
		if(idAssistant)
		{
			SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(idAssistant);
			if(pInfo)
				return pInfo->GetName();
		}
	}
	return NULL;
}

DWORD CSynAttr::GetEudProffer()
{
	CHECKF(m_pData);
	CHECKF(m_pUser);

	CSyndicate* pSyn = QuerySyndicate();
	if(!pSyn)
		return 0;
	return pSyn->GetUserShare(m_pUser->GetID());
}

int CSynAttr::GetProfferTotal()
{
	if(!m_pData)
		return 0;

	__int64 i64Total = (__int64)GetProfferMoney() + GetProfferEMoney() + GetProfferTrain() + GetProfferExploit() + GetEudProffer();
	if(i64Total >= 0x7FFFFFFF)
		return 0x7FFFFFFF;
	return (int)i64Total;
}

void CSynAttr::ResetProffer(bool bUpdate)
{
	if(m_pData)
	{
		m_pData->SetInt(SYNATTRDATA_PROFFER, 0);
		m_pData->SetInt(SYNATTRDATA_PROFFER_EXPLOIT, 0);
		m_pData->SetInt(SYNATTRDATA_PROFFER_TRAIN, 0);
		m_pData->SetInt(SYNATTRDATA_PROFFER_EUDEMON, 0);
		m_pData->SetInt(SYNATTRDATA_PROFFER_EMONEY, 0);
		m_pData->SetInt(SYNATTRDATA_FLOWER, 0);
		m_pData->SetInt(SYNATTRDATA_FLOWER_W, 0);
		if(bUpdate)
			m_pData->Update();
	}
}
