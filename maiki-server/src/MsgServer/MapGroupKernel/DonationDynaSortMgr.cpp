#include "AllMsg.h"
#include "MsgDataArray.h"
#include "DonationDynaSortMgr.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Team.h"
#include "AutoPtr.h"
#include "MsgEffect.h"
char	szDonationSortTable[]	= "cq_donation_dynasort_rec";
#include "MsgDonationSortList.h"
CDonationDynaSortMgr::CDonationDynaSortMgr()
{
	m_idProcess	= ID_NONE;
}

CDonationDynaSortMgr::~CDonationDynaSortMgr()
{
	Clear();
}

int CDonationDynaSortMgr::CalcNobility(int nRank, unsigned __int64 u64Value)
{
	if(nRank >= 0 && nRank < DONATION_NOBILITY_RANK_LIMIT)
	{
		if(nRank < 3)
			return DONATION_NOBILITY_KING;
		return nRank >= 15 ? DONATION_NOBILITY_MARQUIS : DONATION_NOBILITY_DUKE;
	}

	if(u64Value >= 200000000)
		return DONATION_NOBILITY_LORD1;
	if(u64Value >= 100000000)
		return DONATION_NOBILITY_LORD2;
	if(u64Value >= 30000000)
		return DONATION_NOBILITY_LORD3;
	return DONATION_NOBILITY_NONE;
}

int CDonationDynaSortMgr::NobilityToValue(int nNobility)
{
	switch(nNobility)
	{
	case DONATION_NOBILITY_KING:
	case DONATION_NOBILITY_QUEEN:
		return 6;
	case DONATION_NOBILITY_DUKE:
		return 5;
	case DONATION_NOBILITY_MARQUIS:
		return 4;
	case DONATION_NOBILITY_LORD1:
		return 3;
	case DONATION_NOBILITY_LORD2:
		return 2;
	case DONATION_NOBILITY_LORD3:
		return 1;
	}
	return 0;
}

bool CDonationDynaSortMgr::Create(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;

	IDatabase* pDb = Database();
	CHECKF(pDb);
	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ORDER BY value DESC, user_id ASC LIMIT %d", "cq_donation_dynasort_rec", MK_DONATION_SORT_LIMIT);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(!pRes) return true;
	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		CDonationData* pData = CDonationData::CreateNew();
		CHECKF(pData);
		CHECKF(pData->Create(pRes));

		m_setData.push_back(pData);
		pRes->MoveNext();
	}

	return true;
}

void CDonationDynaSortMgr::Clear()
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		CDonationData* pData = m_setData[i];
		if(pData)
		{
			pData->Update();
			pData->ReleaseByOwner();
		}
	}
}

CDonationData* CDonationDynaSortMgr::FindMember(OBJID idUser, DONATION_MEMBER* pOutInfo)
{
	for(int i = 0; i < m_setData.size(); i++)
	{
		CDonationData* pData = m_setData[i];
		if(pData && pData->GetInt(DONATIONDATA_UserId) == idUser)
		{
			if(pOutInfo)
			{
				pOutInfo->infoDonation.idUser	= idUser;
				SafeCopy(pOutInfo->infoDonation.szName, pData->GetStr(DONATIONDATA_UserName), _MAX_NAMESIZE);
				pOutInfo->infoDonation.i64Value	= pData->GetInt64(DONATIONDATA_Value);
				pOutInfo->nRank			= i;
				pOutInfo->usNobility	= CalcNobility(i, pOutInfo->infoDonation.i64Value);
			}
			return pData;
		}
	}
	return NULL;
}

bool CDonationDynaSortMgr::FillInfo(CDonationData* pMember, DONATION_MEMBER* pOutInfo)
{
	CHECKF(pMember);
	if(!pOutInfo)
		return false;

	__int64 i64Value = pMember->GetInt64(DONATIONDATA_Value);
	int nNobility = 0;
	if(i64Value > 0)
		nNobility = CalcNobility(-1, i64Value);
	pOutInfo->infoDonation.idUser	= pMember->GetInt(DONATIONDATA_UserId);
	pOutInfo->infoDonation.i64Value	= i64Value;
	SafeCopy(pOutInfo->infoDonation.szName, pMember->GetStr(DONATIONDATA_UserName), _MAX_NAMESIZE);
	pOutInfo->nRank			= -1;
	pOutInfo->usNobility	= nNobility;
	return true;
}

bool CDonationDynaSortMgr::GetMemberInfo(OBJID idUser, DONATION_MEMBER* pOutInfo)
{
	CHECKF(pOutInfo);

	if(FindMember(idUser, pOutInfo))
		return true;

	CUser* pUser = UserManager()->GetUser(idUser);
	if(!pUser)
		return false;
	return GetUserInfo(pUser, pOutInfo);
}

bool CDonationDynaSortMgr::GetUserInfo(CUser* pUser, DONATION_MEMBER* pOutInfo)
{
	CHECKF(pOutInfo);
	CHECKF(pUser);

	__int64 i64Value = pUser->GetDonaiton();
	int nNobility = 0;
	if(i64Value > 0)
		nNobility = CalcNobility(-1, i64Value);
	pOutInfo->infoDonation.idUser	= pUser->GetID();
	pOutInfo->infoDonation.i64Value	= i64Value;
	SafeCopy(pOutInfo->infoDonation.szName, pUser->GetName(), _MAX_NAMESIZE);
	pOutInfo->nRank			= -1;
	pOutInfo->usNobility	= nNobility;
	return true;
}

bool CDonationDynaSortMgr::CanJoin(CUser* pUser)
{
	CHECKF(pUser);

	if(pUser->GetLev() < DONATION_JOIN_LEVEL)
		return false;
	return (unsigned __int64)pUser->GetDonaiton() > 0;
}

bool CDonationDynaSortMgr::SortInsert(CDonationData* pMember, int* pnPos)
{
	CHECKF(pMember);
	CHECKF(NULL == FindMember( pMember->GetInt(DONATIONDATA_UserId) ));

	int nPos = 0;
	DONATION_SET::iterator iter;
	for(iter = m_setData.begin(); iter != m_setData.end(); iter++, nPos++)
	{
		CDonationData* pData = *iter;
		if(!pData)
			continue;
		if(pMember->GetInt64(DONATIONDATA_Value) > pData->GetInt64(DONATIONDATA_Value))
			break;
		if(pMember->GetInt64(DONATIONDATA_Value) == pData->GetInt64(DONATIONDATA_Value)
				&& pMember->GetInt(DONATIONDATA_UserId) < pData->GetInt(DONATIONDATA_UserId))
			break;
	}
	m_setData.insert(iter, pMember);

	if(pnPos)
		*pnPos	= nPos;
	return true;
}

bool CDonationDynaSortMgr::AddMember(CUser* pUser, DONATION_MEMBER* pOutInfo)
{
	CHECKF(pUser);
	if(!CanJoin(pUser))
		return false;

	DONATION_MEMBER	info;
	if(m_setData.size() >= MK_DONATION_SORT_LIMIT && m_setData.back())
	{
		CDonationData* pLast = m_setData.back();
		bool bAbove = (unsigned __int64)pUser->GetDonaiton() > (unsigned __int64)pLast->GetInt64(DONATIONDATA_Value);
		bool bEqual = (pUser->GetDonaiton() == pLast->GetInt64(DONATIONDATA_Value) && pUser->GetID() < pLast->GetInt(DONATIONDATA_UserId));
		if(!(bAbove || bEqual))
		{
			GetUserInfo(pUser, &info);
			int nOld = pUser->GetNobilityRank();
			if(nOld > 0 ? info.usNobility < nOld : info.usNobility > nOld)
				OnNobilityUp(pUser, info);
			SyncNobility(pUser, info, 2);
			if(pOutInfo)
				*pOutInfo	= info;
			return false;
		}
	}

	DEBUG_TRY
	CDonationData* pRec = NULL;
	bool bFound = false;
	int nOldPos = -1;
	DONATION_SET::iterator iter;
	for(iter = m_setData.begin(); iter != m_setData.end(); iter++)
	{
		nOldPos++;
		CDonationData* pData = *iter;
		if(pData && pUser->GetID() == pData->GetInt(DONATIONDATA_UserId))
		{
			pRec	= pData;
			bFound	= true;
			m_setData.erase(iter);
			break;
		}
	}

	if(pRec)
	{
		if(pUser->GetDonaiton() != pRec->GetInt64(DONATIONDATA_Value))
		{
			pRec->SetInt64(DONATIONDATA_Value, pUser->GetDonaiton());
			pRec->Update();
		}
	}
	else
	{
		if(m_setData.size() >= MK_DONATION_SORT_LIMIT)
		{
			pRec	= m_setData.back();
			m_setData.pop_back();
		}

		if(pRec)
		{
			CUser* pOld = UserManager()->GetUser(pRec->GetInt(DONATIONDATA_UserId));
			if(pOld)
			{
				FillInfo(pRec, &info);
				SyncNobility(pOld, info, 1);
			}
			else
			{
				char	szSQL[1024];
				sprintf(szSQL, "UPDATE %s SET nobility=%d WHERE id=%u LIMIT 1", _TBL_USER, CalcNobility(-1, pRec->GetInt64(DONATIONDATA_Value)), pRec->GetInt(DONATIONDATA_UserId));
				Database()->ExecuteSQL(szSQL, true);
			}
			pRec->SetInt(DONATIONDATA_UserId, pUser->GetID());
			pRec->SetStr(DONATIONDATA_UserName, pUser->GetName(), _MAX_NAMESIZE);
			pRec->SetInt64(DONATIONDATA_Value, pUser->GetDonaiton());
			pRec->Update();
		}
		else
		{
			CDonationData* pData = CDonationData::CreateNew();
			CHECKF(pData);
			CHECKF(pData->Create(Database(), ID_NONE));
			pData->SetInt(DONATIONDATA_UserId, pUser->GetID());
			pData->SetStr(DONATIONDATA_UserName, pUser->GetName(), _MAX_NAMESIZE);
			pData->SetInt64(DONATIONDATA_Value, pUser->GetDonaiton());
			pData->InsertRecord();
			pRec	= pData;
		}
	}

	int nPos = -1;
	if(!SortInsert(pRec, &nPos))
	{
		pRec->DeleteRecord();
		pRec->ReleaseByOwner();
		GetUserInfo(pUser, &info);
		int nOld = pUser->GetNobilityRank();
		if(nOld > 0 ? info.usNobility < nOld : info.usNobility > nOld)
			OnNobilityUp(pUser, info);
		SyncNobility(pUser, info, 2);
		if(pOutInfo)
			*pOutInfo	= info;
		return false;
	}

	if(bFound && nOldPos == nPos)
	{
		FillInfo(pRec, &info);
		int nNobility = CalcNobility(nPos, pRec->GetInt64(DONATIONDATA_Value));
		if(nNobility == DONATION_NOBILITY_KING && pUser->GetSex() == SEX_WOMAN)
			nNobility	= DONATION_NOBILITY_QUEEN;
		info.nRank		= nPos;
		info.usNobility	= nNobility;
		int nOld = pUser->GetNobilityRank();
		if(nOld > 0 ? info.usNobility < nOld : info.usNobility > nOld)
			OnNobilityUp(pUser, info);
		SyncNobility(pUser, info, 2);
		return true;
	}

	int i = (nOldPos == -1 || nOldPos > nPos) ? nPos : nOldPos;
	i = i < 0 ? 0 : i;
	for(; i < m_setData.size(); i++)
	{
		CDonationData* pData = m_setData[i];
		if(!pData)
			continue;

		OBJID idMember = pData->GetInt(DONATIONDATA_UserId);
		int nNobility = CalcNobility(i, pData->GetInt64(DONATIONDATA_Value));
		CUser* pMember = NULL;
		if(pUser->GetID() == idMember)
			pMember	= pUser;
		else
			pMember	= UserManager()->GetUser(idMember);
		if(!pMember)
			continue;

		FillInfo(pData, &info);
		if(nNobility == DONATION_NOBILITY_KING && pMember->GetSex() == SEX_WOMAN)
			nNobility	= DONATION_NOBILITY_QUEEN;
		info.nRank		= i;
		info.usNobility	= nNobility;
		int nOld = pMember->GetNobilityRank();
		if(info.usNobility > 0)
		{
			if(pUser->GetID() == idMember && !bFound)
				OnNobilityUp(pMember, info);
			else if(nOld > 0 ? info.usNobility < nOld : info.usNobility > nOld)
				OnNobilityUp(pMember, info);
		}
		SyncNobility(pMember, info, 2);
		if(pUser->GetID() == idMember && pOutInfo)
			*pOutInfo	= info;
	}
	DEBUG_CATCH("CDonationDynaSortMgr::AddMember()")
	return true;
}
void CDonationDynaSortMgr::SyncNobility(CUser* pUser, DONATION_MEMBER& infoMember, int nSynchro)
{
	CHECK(pUser);

	if(infoMember.usNobility == DONATION_NOBILITY_KING && pUser->GetSex() == SEX_WOMAN)
		infoMember.usNobility	= DONATION_NOBILITY_QUEEN;
	pUser->SetAttrib(_USERATTRIB_NOBILITYRANK, infoMember.usNobility, nSynchro);
	SendDonationInfo(pUser, infoMember, false);

	CTeam* pTeam = pUser->GetTeam();
	if(pTeam)
	{
		char szBuf[1024];
		sprintf(szBuf, "%u %d %s", pUser->GetID(), infoMember.usNobility, pUser->GetName());
		CMsgName	msg;
		IF_OK(msg.Create(NAMEACT_NOBILITY_RANK_TO_TEAM, szBuf))
			pTeam->BroadcastTeamMsg(&msg, NULL);
	}
}

void CDonationDynaSortMgr::SendDonationInfo(CUser* pUser, DONATION_MEMBER& infoMember, bool bList)
{
	CHECK(pUser);

	if(bList)
	{
		CMsgDonationSortList	msg;
		IF_OK(msg.Create(infoMember))
			pUser->SendMsg(&msg);
		return;
	}

	char szBuf[1024];
	sprintf(szBuf, "%d %d %I64d", infoMember.usNobility, infoMember.nRank, infoMember.infoDonation.i64Value);
	CMsgName	msg;
	IF_OK(msg.Create(NAMEACT_DONATION_INFO, szBuf))
		pUser->SendMsg(&msg);
}

void CDonationDynaSortMgr::SendMemberList(CUser* pUser, int nPageNo)
{
	CHECK(pUser);
	CHECK(nPageNo >= 0);

	DEBUG_TRY
	int nAmount = m_setData.size();
	if(nAmount >= DONATION_NOBILITY_RANK_LIMIT)
		nAmount = DONATION_NOBILITY_RANK_LIMIT;
	int nBegin = nPageNo * 10;
	if(nBegin > nAmount)
		return;
	int nEnd = (nPageNo + 1) * 10;
	int nPgAmount = nAmount / 10 + ((nAmount % 10) ? 1 : 0);

	CMsgDonationSortList	msg;
	IF_NOT(msg.Create( nPageNo, nPgAmount, 0 ))
		return;

	int nCount = 0;
	for(int i = 0; i < m_setData.size() && i < nEnd; i++)
	{
		if(nBegin > i)
			continue;
		if(i >= DONATION_NOBILITY_RANK_LIMIT)
			break;
		CDonationData* pData = m_setData[i];
		if(!pData)
			continue;

		DONATION_MEMBER	info;
		memset(&info, 0, sizeof(info));
		FillInfo(pData, &info);
		info.nRank		= i;
		info.usNobility	= CalcNobility(i, info.infoDonation.i64Value);
		if(info.usNobility == DONATION_NOBILITY_KING)
		{
			CUser* pMember = UserManager()->GetUser(info.infoDonation.idUser);
			if(pMember && pMember->GetSex() == SEX_WOMAN)
				info.usNobility	= DONATION_NOBILITY_QUEEN;
		}
		msg.Append(info);
		nCount++;
	}

	if(nCount > 0 || nPageNo == 0)
		pUser->SendMsg(&msg);
	DEBUG_CATCH("CDonationDynaSortMgr::SendMemberList()")
}
void CDonationDynaSortMgr::SendMember(CUser* pUser, OBJID idUser)
{
	CHECK(pUser);

	DONATION_MEMBER	info;	memset(&info, 0, sizeof(info));
	if(GetMemberInfo(idUser, &info))
		SendDonationInfo(pUser, info, true);
}

void CDonationDynaSortMgr::SendNobility(CUser* pUser, OBJID idUser, int nQueryMode)
{
	CHECK(pUser);

	DONATION_MEMBER	info;
	if(GetMemberInfo(idUser, &info))
	{
		char szBuf[1024];
		sprintf(szBuf, "%u %d %s", info.infoDonation.idUser, info.usNobility, info.infoDonation.szName);
		CMsgName	msg;
		IF_OK(msg.Create(NAMEACT_NOBILITY_RANK, szBuf, nQueryMode))
			pUser->SendMsg(&msg);
	}
}

int CDonationDynaSortMgr::GetUserDonation(OBJID idUser)
{
	CHECKF(idUser);

	DONATION_MEMBER	info;
	if(GetMemberInfo(idUser, &info))
		return info.usNobility;
	return 0;
}

int CDonationDynaSortMgr::GetNobilityBonus(CUser* pUser)
{
	CHECKF(pUser);

	if(pUser->GetLev() < 100)
		return 0;
	DONATION_MEMBER	info;
	if(!GetMemberInfo(pUser->GetID(), &info))
		return 0;

	switch(info.usNobility)
	{
	case DONATION_NOBILITY_KING:
	case DONATION_NOBILITY_QUEEN:
		return 400;
	case DONATION_NOBILITY_DUKE:
		return 300;
	case DONATION_NOBILITY_MARQUIS:
	case DONATION_NOBILITY_LORD1:
		return 200;
	case DONATION_NOBILITY_LORD2:
	case DONATION_NOBILITY_LORD3:
		return 100;
	}
	return 0;
}

bool CDonationDynaSortMgr::UpdateMember(CUser* pUser, DONATION_MEMBER* pOutInfo)
{
	CHECKF(pUser);
	return AddMember(pUser, pOutInfo);
}

bool CDonationDynaSortMgr::DonateMoney(CUser* pUser, DWORD dwMoney)
{
	CHECKF(pUser);

	if(pUser->GetLev() < DONATION_JOIN_LEVEL)
		return false;
	__int64 i64Money = dwMoney;
	if((__int64)pUser->GetMoney() < i64Money)
		return false;
	if(i64Money < DONATION_MIN_MONEY)
		return false;
	if(!pUser->AddAttrib(_USERATTRIB_MONEY, -i64Money, SYNCHRO_TRUE))
		return true;
	if(!pUser->AddAttrib(_USERATTRIB_DONATION, i64Money, SYNCHRO_TRUE))
		return true;
	UpdateMember(pUser, NULL);

	long lData[1];
	lData[0] = dwMoney;
	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_NOBILITY_RANK_DONATION, 1, lData ))
		pUser->SendMsg(&msg);
	return true;
}

bool CDonationDynaSortMgr::AddDonation(CUser* pUser, DWORD dwMoney)
{
	CHECKF(pUser);

	if(pUser->GetLev() < DONATION_JOIN_LEVEL)
		return false;
	__int64 i64Money = dwMoney;
	if(i64Money < DONATION_MIN_MONEY)
		return false;
	IF_OK(pUser->AddAttrib(_USERATTRIB_DONATION, i64Money, SYNCHRO_TRUE))
	{
		UpdateMember(pUser, NULL);
		return true;
	}
	return false;
}

bool CDonationDynaSortMgr::DonateEmoney(CUser* pUser, DWORD dwEmoney)
{
	CHECKF(pUser);

	if(pUser->GetLev() < DONATION_JOIN_LEVEL)
		return false;
	if((__int64)pUser->GetEmoney() < (__int64)dwEmoney)
		return false;
	__int64 i64Money = (__int64)dwEmoney * 73000;
	if(i64Money < DONATION_MIN_MONEY)
		return false;
	if(!pUser->AddAttrib(_USERATTRIB_EMONEY, -(__int64)dwEmoney, SYNCHRO_TRUE))
		return true;
	EmoneyTraceLog(33, pUser->GetID(), ID_NONE, dwEmoney);
	if(!pUser->AddAttrib(_USERATTRIB_DONATION, i64Money, SYNCHRO_TRUE))
		return true;
	UpdateMember(pUser, NULL);

	long lData[1];
	lData[0] = (DWORD)i64Money;
	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_NOBILITY_RANK_DONATION, 1, lData ))
		pUser->SendMsg(&msg);
	return true;
}

void CDonationDynaSortMgr::OnUserLogin(CUser* pUser)
{
	if(CanJoin(pUser) && !UpdateMember(pUser, NULL))
	{
		DONATION_MEMBER	info;
		if(GetMemberInfo(pUser->GetID(), &info))
			SendDonationInfo(pUser, info, false);
	}
}

void CDonationDynaSortMgr::SendNobilityNotice(CUser* pUser)
{
	if(!CanJoin(pUser))
		return;

	int nRank = pUser->GetNobilityRank();
	if(nRank > 0 && nRank <= DONATION_NOBILITY_MARQUIS)
	{
		CMsgName	msg;
		IF_OK(msg.Create(NAMEACT_NOBILITY_RANK_NOTICE, pUser->GetName(), nRank))
			pUser->BroadcastMapMsg(&msg, true);
	}
}

void CDonationDynaSortMgr::DelRoleProc(CUser* pUser)
{
	if(!CanJoin(pUser))
		return;

	DEBUG_TRY
	int i = 0;
	for(i = 0; i < m_setData.size(); i++)
	{
		CDonationData* pData = m_setData[i];
		if(pData && pData->GetInt(DONATIONDATA_UserId) == pUser->GetID())
		{
			m_setData.erase(m_setData.begin() + i);
			pData->DeleteRecord();
			pData->ReleaseByOwner();
			break;
		}
	}

	for(; i < m_setData.size(); i++)
	{
		CDonationData* pData = m_setData[i];
		if(!pData)
			continue;

		DONATION_MEMBER	info;
		FillInfo(pData, &info);
		info.usNobility	= CalcNobility(i, info.infoDonation.i64Value);
		info.nRank		= i;
		CUser* pMember = UserManager()->GetUser(info.infoDonation.idUser);
		if(!pMember)
			continue;

		int nOld = pMember->GetNobilityRank();
		if(nOld > 0 ? info.usNobility < nOld : info.usNobility > nOld)
			OnNobilityUp(pMember, info);
		SyncNobility(pMember, info, 2);
	}
	DEBUG_CATCH("CDonationDynaSortMgr::DelRoleProc()")
}

void CDonationDynaSortMgr::OnNobilityUp(CUser* pUser, DONATION_MEMBER& infoMember)
{
	CHECK(pUser);

	char	szMsg[1024];
	USHORT	usStrIndex = 0;
	switch(infoMember.usNobility)
	{
	case DONATION_NOBILITY_KING:
		sprintf(szMsg, "This day will go down in history forever: player %s has won supreme glory and blessing and ascended the King's throne!", infoMember.infoDonation.szName);
		break;
	case DONATION_NOBILITY_QUEEN:
		sprintf(szMsg, "All eyes are on this moment! %s has at last put on the sacred crown. Let us cheer for the new Queen of Cronus!", infoMember.infoDonation.szName);
		break;
	case DONATION_NOBILITY_DUKE:
		sprintf(szMsg, "The bells of Cronus ring out: %s has made a great contribution to the kingdom and is named a Royal Duke!", infoMember.infoDonation.szName);
		break;
	case DONATION_NOBILITY_MARQUIS:
		sprintf(szMsg, "The horns of glory sound: %s is named a Royal Marquis. May the banner of his glory shine forever!", infoMember.infoDonation.szName);
		break;
	case DONATION_NOBILITY_LORD1:
		usStrIndex	= 1;
		break;
	case DONATION_NOBILITY_LORD2:
		usStrIndex	= 2;
		break;
	case DONATION_NOBILITY_LORD3:
		usStrIndex	= 3;
		break;
	}

	switch(infoMember.usNobility)
	{
	case DONATION_NOBILITY_KING:
	case DONATION_NOBILITY_QUEEN:
	case DONATION_NOBILITY_DUKE:
	case DONATION_NOBILITY_MARQUIS:
		{
			CMsgTalk	msg;
			IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_GM))
				pUser->BroadcastMapMsg(&msg, true);
		}
		break;
	case DONATION_NOBILITY_LORD1:
	case DONATION_NOBILITY_LORD2:
	case DONATION_NOBILITY_LORD3:
		{	CMsgEffect	msg;
		IF_OK(msg.Create(EFFECT_DonationNobilityRank, infoMember.infoDonation.idUser, usStrIndex))
			{ msg.AppendString(infoMember.infoDonation.szName); pUser->BroadcastMapMsg(&msg, true); }	}
		break;
	}
}

void CDonationDynaSortMgr::SendDonationMarket(CUser* pUser)
{
	CHECK(pUser);

	unsigned __int64	u64Long[6] = { 0, 0, 0, 200000000, 100000000, 30000000 };
	int nAmount = m_setData.size();
	if(nAmount >= 3 && m_setData[2])
		u64Long[0]	= m_setData[2]->GetInt64(DONATIONDATA_Value);
	if(nAmount >= 15 && m_setData[14])
		u64Long[1]	= m_setData[14]->GetInt64(DONATIONDATA_Value);
	if(nAmount >= 50 && m_setData[49])
		u64Long[2]	= m_setData[49]->GetInt64(DONATIONDATA_Value);

	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_DONATION_MARKET, 6, u64Long ))
		pUser->SendMsg(&msg);
}
