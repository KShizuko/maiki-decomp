#include "AllMsg.h"
#include "AutoLink.h"
#include "Syndicate.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "SynManager.h"
#include "User.h"
#include "UserManager.h"
#include "TotemGroup.h"
#include "SynPostDistribute.h"
#include "SynProfferSort.h"
#include "MsgSyndicate.h"
#include "MsgSynInfo.h"
#include "ClusterMsg.h"
#include "BoothMgr.h"
#include "AdNpcSet.h"
#include "Npc.h"
#include "AutoPtr.h"
#include <vector>
#include <map>
#include "T_StlSort.h"
#include "MsgDataArray.h"
#include "MsgSynAttrInfo.h"
#include "MsgPlayer.h"
#include "Eudemon.h"
#include "DonationDynaSortMgr.h"

char	szSynTable[] = _TBL_SYNDICATE;

MYHEAP_IMPLEMENTATION(CSyndicate,s_heap)

struct MEMBER_BLOCK
{
	int				nSize;
	int				nUsed;
	MEMBER_BLOCK*	pNext;
	SYNMEMBER_INFO	setMember[1];
};
typedef	std::map<int, MEMBER_BLOCK*>	MAP_MEMBERBLOCK;
static MAP_MEMBERBLOCK	s_mapMemberBlock;

static MEMBER_BLOCK* NewMemberBlock(int nSize)
{
	CHECKF(nSize >=0);
	MEMBER_BLOCK* pBlock = (MEMBER_BLOCK*)calloc(1, sizeof(SYNMEMBER_INFO)*nSize + 12);
	pBlock->nSize	= nSize;
	pBlock->nUsed	= 0;
	pBlock->pNext	= NULL;
	return pBlock;
}
static bool AllocMemberBlock(int idSyn, int nSize)
{
	if(s_mapMemberBlock.find(idSyn) != s_mapMemberBlock.end())
	{
		LOGERROR("syn alloc dup key %u.", idSyn);
		return false;
	}
	MEMBER_BLOCK* alloc = NewMemberBlock(nSize);
	CHECKF(alloc);
	s_mapMemberBlock[idSyn] = alloc;
	return true;
}

static SYNMEMBER_INFO* AllocMemberInfo(int idSyn)
{
	MEMBER_BLOCK* pBlock = s_mapMemberBlock[idSyn];
	int nLoop = 0;
	while(pBlock)
	{
		if(pBlock->nUsed < pBlock->nSize)
			return &pBlock->setMember[pBlock->nUsed++];

		if(!pBlock->pNext)
		{
			MEMBER_BLOCK* pNext = NewMemberBlock(20);
			if(!pNext)
				break;
			pBlock->pNext = pNext;
		}
		pBlock = pBlock->pNext;
		DEAD_LOOP_BREAK(nLoop, 20)
	}

	LOGCATCH("AllocMemberInfo alloc is null.");
	return (SYNMEMBER_INFO*)calloc(1, sizeof(SYNMEMBER_INFO));
}

static void FreeMemberBlock(int idSyn)
{
	MEMBER_BLOCK* pBlock = s_mapMemberBlock[idSyn];
	int nLoop = 0;
	while(pBlock)
	{
		MEMBER_BLOCK* pNext = pBlock->pNext;
		free(pBlock);
		pBlock = pNext;
		DEAD_LOOP_BREAK(nLoop, 20)
	}
	s_mapMemberBlock[idSyn] = NULL;
}

CSyndicate::CSyndicate()
{
	SetObjType(OBJ_SYN);
	m_idSyn	= ID_NONE;
	m_pData	= NULL;
	m_obj.m_pOwner	= this;
	m_link.Init(this);
	m_pTotemGroup			= NULL;
	m_pSynPostDistribute	= NULL;
	m_pSynProfferSortMgr	= NULL;
	m_usLevelChange				= 0;
	for(int i = 0; i < POST_PRO_LOWEST_SIZE; i++)
		m_setPostLowest[i]	= 0;
}

CSyndicate::~CSyndicate()
{
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}

	ClearDailyProffer();
	SAFE_RELEASE(m_pTotemGroup);
	SAFE_RELEASE(m_pSynPostDistribute);
	SAFE_RELEASE(m_pSynProfferSortMgr);
	FreeMemberBlock(m_idSyn);
}

void CSyndicate::SaveInfo()
{
	if(m_pData)
		m_pData->Update();
}

bool CSyndicate::Create(IRecordset* pRes)
{
	ASSERT(!m_pData);

	m_pData = CSynBase::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pRes))
		return false;

	if(m_pData->GetInt(SYNDATA_DEL_FLAG) != 0)
		return false;

	m_idSyn	= m_pData->GetKey();
	m_pSynPostDistribute = CSynPostDistribute::CreateNew();
	if(m_pSynPostDistribute)
		m_pSynPostDistribute->Create(QueryLink());

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT COUNT(*) FROM %s as s LEFT JOIN %s AS u ON u.id=s.id WHERE s.syn_id=%u && u.id IS NOT NULL", _TBL_SYNATTR, _TBL_USER, m_pData->GetID());
	IRecordset* pResCount = Database()->CreateNewRecordset(szSQL, true);
	CAutoPtr<IRecordset>	pAutoResCount(pResCount);
	int nAmount = 0;
	if(pResCount)
	{
		nAmount = pResCount->GetInt(0);
		bool bUpdate = false;
		if(nAmount != m_pData->GetInt(SYNDATA_AMOUNT))
		{
			m_pData->SetInt(SYNDATA_AMOUNT, nAmount);
			bUpdate = true;
		}
		if(nAmount == 0 && m_pData->GetInt(SYNDATA_DEL_FLAG) == 0)
		{
			m_pData->SetInt(SYNDATA_DEL_FLAG, 2);
			m_pData->Update();
			return false;
		}
		if(bUpdate)
			m_pData->Update();
	}

	if(!Init(nAmount))
		return false;

	std::vector<SYNMEMBER_LOAD>	setLoad;
	setLoad.reserve(300);
	sprintf(szSQL, "SELECT s.id, u.name, s.rank, s.assistant_id, u.mate,s.proffer_exploit, s.proffer_money, s.proffer_train, s.proffer_eudemon,s.employtime, s.master_id, u.flower, u.flower_w, u.lookface, u.level, s.proffer_emoney FROM %s as s LEFT JOIN %s AS u ON u.id=s.id WHERE s.syn_id=%u && u.id IS NOT NULL ORDER BY s.rank DESC, u.name LIMIT %d", _TBL_SYNATTR, _TBL_USER, m_pData->GetID(), 1234567890);
	IRecordset* pResMember = Database()->CreateNewRecordset(szSQL, true);
	if(pResMember)
	{
		for(int i = 0; i < pResMember->RecordCount(); i++)
		{
			SYNMEMBER_LOAD	info;
			info.idUser		= pResMember->GetInt(0);
			SafeCopy(info.szName, pResMember->GetStr(1), _MAX_NAMESIZE);
			info.nRank		= pResMember->GetInt(2);
			if(info.nRank < 200)
				info.nRank	= 200;
			info.idAssistant	= pResMember->GetInt(3);
			LPCTSTR szMate		= pResMember->GetStr(4);
			info.nExploit		= pResMember->GetInt(5);
			info.nMoney			= pResMember->GetInt(6);
			info.nTrain			= pResMember->GetInt(7);
			info.dwEmployTime	= pResMember->GetInt(9);
			info.idMaster		= pResMember->GetInt(10);
			info.nFlower		= pResMember->GetInt(11);
			info.nFlowerW		= pResMember->GetInt(12);
			info.ucSex			= (pResMember->GetInt(13)%2 == 0) ? SEX_WOMAN : SEX_MAN;
			int nLevel			= pResMember->GetInt(14);
			info.nEmoney		= pResMember->GetInt(15);

			if(info.idMaster != ID_NONE)
				AddHenchman(info.idUser, nLevel, info.szName, info.idMaster);
			setLoad.push_back(info);
			AddMemberInfo(info.idUser, info.szName, info.nRank, info.idAssistant, info.idMaster, szMate, nLevel, info.dwEmployTime);
			if(info.nRank > 201)
				SetOfficerRank(info.idUser, info.nRank);
			pResMember->MoveNext();
		}
		pResMember->Release();
	}

	bool bTotem = InitTotemGroup();
	this->GetID();
	int nRank = 1;
	if(bTotem)
		nRank = GetRankOfBattle(m_pTotemGroup->CountOpenPoles(true));
	if(SetRankIfChanged(nRank, GetInt(SYNDATA_RANK)))
	{
		m_pData->SetInt(SYNDATA_RANK, nRank);
		m_pData->Update();
	}
	DistributeAtLoad(setLoad);
	if(m_pSynPostDistribute)
		m_pSynPostDistribute->Distribute();
	return true;
}

bool CSyndicate::Create(const CreateSyndicateInfo* pInfo)
{
	ASSERT(!m_pData);

	m_pData = CSynBase::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(GameDataDefault()->GetSynData(), ID_NONE))
		return false;

	m_pData->SetInt(SYNDATA_ID, ID_NONE);
	m_pData->SetStr(SYNDATA_NAME, pInfo->szName, _MAX_NAMESIZE);
	m_pData->SetStr(SYNDATA_TENET, pInfo->szTenet, MAX_TENETSIZE);
	m_pData->SetStr(SYNDATA_ANNOUNCE, pInfo->szLeaderTitle, MAX_TENETSIZE);
	m_pData->SetInt(SYNDATA_MEMBERTITLE, pInfo->nMemberTitle);
	m_pData->SetInt(SYNDATA_LEADERID, pInfo->idLeader);
	m_pData->SetStr(SYNDATA_LEADERNAME, pInfo->szLeader, _MAX_NAMESIZE);
	m_pData->SetInt64(SYNDATA_MONEY, pInfo->nMoney);
	m_pData->SetInt(SYNDATA_FEALTY, pInfo->idFealty);
	m_pData->SetInt(SYNDATA_MANTLE_FALG, pInfo->nMantle);
	m_pData->SetInt(SYNDATA_RANK, 1);
	m_pData->SetInt(SYNDATA_REPUTE, 0);
	m_pData->SetInt(SYNDATA_AMOUNT, 0);

	m_idSyn	= m_pData->InsertRecord();
	CHECKF(m_idSyn != ID_NONE);
	ASSERT(!m_pSynPostDistribute);
	m_pSynPostDistribute = CSynPostDistribute::CreateNew();
	if(m_pSynPostDistribute)
		m_pSynPostDistribute->Create(QueryLink());
	IF_NOT(Init())
		return false;
	IF_NOT(InitTotemGroup())
		return false;
	return true;
}

bool CSyndicate::Init(int nSize)
{
	if(!AllocMemberBlock(GetID(), nSize))
		return false;

	m_pSynProfferSortMgr = CSynProfferSortMgr::CreateNew();
	if(m_pSynProfferSortMgr)
		m_pSynProfferSortMgr->Create(this);
	return true;
}

bool CSyndicate::DestroySyndicate()
{
	CHECKF(m_pData);

	OBJID idSyn = GetID();
	MapGroup(PID)->GetBoothMgr()->DelSynBooth(idSyn);
	SQLBUF	szMsg;
	sprintf(szMsg, STR_SYNDICATE_DESTROY_s, GetStr(SYNDATA_LEADERNAME), GetStr(SYNDATA_NAME));
	RoleManager()->BroadcastMapGroupMsg(szMsg);

	CMsgSyndicate	msg;
	IF_OK(msg.Create(DESTROY_SYN, idSyn))
		RoleManager()->BroadcastMapGroupMsg(&msg);

	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		if(pUser && pUser->QuerySynAttr()->GetSynID() == idSyn)
		{
			RemoveTotemOfUser(pUser->GetID());
			pUser->QuerySynAttr()->LeaveSyn(false, DELRECORD_FALSE, SYNCHRO_FALSE, false);
		}
	}

	m_pData->SetInt(SYNDATA_DEL_FLAG, 1);
	m_pData->Update();
	SAFE_RELEASE(m_pData);

	for(int i = 0; i < AdNpcSet()->GetAmount(); i++)
	{
		CNpc* pNpc = NULL;
		IRole* pRole = RoleManager()->QueryRole(AdNpcSet()->GetByIndex(i));
		if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			pNpc->DelSynAdvert(idSyn);
	}
	return true;
}

bool CSyndicate::IsMember(OBJID idUser)
{
	return m_setMember.GetById(idUser) != NULL;
}

bool CSyndicate::AddMember(OBJID idUser, LPCTSTR szName, int nRank, OBJID idAssistant, OBJID idMaster, LPCTSTR szMate, int nLevel, bool bSynchro)
{
	CHECKF(idUser && szName);
	DelMemberByName(szName, false, true);
	AddMemberInfo(idUser, szName, nRank, idAssistant, idMaster, szMate, nLevel, 0);
	if(bSynchro)
	{
		CUser* pUser = UserManager()->GetUser(idUser);
		if(pUser)
		{
			pUser->QuerySynAttr()->SynchroInfo(false);
			if(m_pTotemGroup)
				m_pTotemGroup->SendBattleSynchro(pUser);
		}
	}
	return true;
}

bool CSyndicate::SetMemberRankRaw(OBJID idUser, int nRank, int nLine)
{
	SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
	if(!pInfo)
		return false;

	if((pInfo->nRank == 1000 || nRank == 1000) && nLine != 31415926)
	{
		::MyLogSave("gmlog/error_syndicate", "SetMemberRankRaw cannot set leader rank. line:%u this[%d] to [%d].", nLine, pInfo->nRank, nRank);
		return false;
	}

	if(nRank < 200)
		nRank = 200;
	pInfo->nRank	= nRank;
	SetOfficerRank(pInfo->idUser, nRank);
	return true;
}

bool CSyndicate::AddMemberInfo(OBJID idUser, LPCTSTR szName, int nRank, OBJID idAssistant, OBJID idMaster, LPCTSTR szMate, int nLevel, DWORD dwEmployTime)
{
	if(!idUser || !szName)
		return false;

	SYNMEMBER_INFO* pMember = AllocMemberInfo(GetID());
	CHECKF(pMember);
	pMember->Create(idUser, szName, szMate, nRank, idAssistant, idMaster, nLevel, dwEmployTime);
	m_setMember.Add(pMember);
	return true;
}

int CSyndicate::GetMemberAmountByRank(int nRank)
{
	int nAmount = 0;
	for(int i = 0; i < m_setMember.GetAmount(); i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(pInfo && pInfo->nRank == nRank)
			nAmount++;
	}
	return nAmount;
}

void CSyndicate::ClearAssistantOf(OBJID idAssistant)
{
	SYNMEMBER_INFO* pInfo = FindMemberByAssistant(idAssistant);
	if(!pInfo)
		return;

	CUser* pUser = UserManager()->GetUser(pInfo->idUser);
	if(pUser)
	{
		pUser->QuerySynAttr()->SetAssistant(ID_NONE);
		pUser->QuerySynAttr()->SetAssistantName(NULL);
	}
	else
		SetMemberAssistant(pInfo->idUser, ID_NONE);
}

bool CSyndicate::DelMemberByName(LPCTSTR szName, bool bSynchro, bool bDeleteRecord)
{
	CHECKF(szName);
	SYNMEMBER_INFO* pInfo = m_setMember.GetByName(szName);
	if(!pInfo)
		return false;
	return DelMember(pInfo->idUser, bSynchro, bDeleteRecord);
}

bool CSyndicate::DelMember(OBJID idUser, bool bSynchro, bool bDeleteRecord)
{
	if(!idUser)
		return false;
	SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
	if(!pInfo)
		return false;

	OnRankChanged(pInfo->idUser, pInfo->nRank, 0);
	if((pInfo->nRank/10)%10 == 1)
		ClearAssistantOf(pInfo->idUser);

	OBJID idAssistant = pInfo->idAssistant;
	char szMate[_MAX_NAMESIZE] = "";
	SafeCopy(szMate, pInfo->szMate, _MAX_NAMESIZE);
	if(bSynchro)
		SynchroMember(pInfo->idUser);
	DelMemberRecord(pInfo->idUser, bDeleteRecord);
	UpdateMateAndAssistant(idAssistant, szMate, 0, bSynchro);
	return true;
}

bool CSyndicate::SetMemberRank(OBJID idUser, int nRank, int nLine, bool bSynchro)
{
	CHECKF(idUser != ID_NONE);
	SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
	if(!pInfo)
		return true;

	if((pInfo->nRank/10)%10 == 1 && (nRank/10)%10 != 1)
		ClearAssistantOf(pInfo->idUser);
	OnRankChanged(idUser, pInfo->nRank, nRank);

	OBJID idAssistant = pInfo->idAssistant;
	char szMate[_MAX_NAMESIZE] = "";
	SafeCopy(szMate, pInfo->szMate, _MAX_NAMESIZE);
	if(idAssistant && !CanHaveAssistant(nRank))
	{
		CUser* pUser = UserManager()->GetUser(idUser);
		if(pUser)
		{
			pUser->QuerySynAttr()->SetAssistant(ID_NONE);
			pUser->QuerySynAttr()->SetAssistantName(NULL);
		}
		else
			SetMemberAssistant(idUser, ID_NONE);
	}

	if(IsSavedRank(pInfo->nRank) && !IsSavedRank(nRank))
		UpdateMemberRank(idUser, 0);
	if(IsSavedRank(nRank))
		UpdateMemberRank(idUser, nRank);

	if(IsOfficialRank(pInfo->nRank) && !IsOfficialRank(nRank))
	{
		pInfo->dwEmployTime	= 0;
		CUser* pUser = UserManager()->GetUser(pInfo->idUser);
		if(pUser)
			pUser->QuerySynAttr()->SetEmployTime(0);
		else
			UpdateMemberEmployTime(pInfo->idUser, 0);
	}

	SetMemberRankRaw(idUser, nRank, nLine);
	if(bSynchro)
		SynchroMember(idUser);
	UpdateMateAndAssistant(idAssistant, szMate, nRank, bSynchro);
	return true;
}

bool CSyndicate::SetMemberAssistant(OBJID idUser, OBJID idAssistant)
{
	if(!idUser)
		return false;
	SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
	if(!pInfo)
		return false;

	pInfo->idAssistant	= idAssistant;
	UpdateMemberAssistant(idUser, idAssistant);
	return true;
}

OBJID CSyndicate::GetMemberAssistant(OBJID idUser)
{
	CHECKF(idUser != ID_NONE);
	SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
	if(!pInfo)
		return ID_NONE;
	return pInfo->idAssistant;
}

SYNMEMBER_INFO* CSyndicate::FindMemberByAssistant(OBJID idAssistant)
{
	if(!idAssistant)
		return NULL;
	int nAmount = m_setMember.GetAmount();
	for(int i = 0; i < nAmount; i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(pInfo && pInfo->idAssistant == idAssistant)
			return pInfo;
	}
	return NULL;
}

bool CSyndicate::SendMemberList(CUser* pUser, int idxLast, bool bOnlineFirst, int nType)
{
	CHECKF(this->GetMemberAmount() > 0);
	CMsgName	msg;
	int nAmount = this->GetMemberAmount();
	if(nType == 1)
		nAmount -= GetOfficerCount();
	CHECKF(msg.CreateHead2(NAMEACT_MEMBERLIST, idxLast, nAmount));
	int idx = (idxLast > 0) ? idxLast : 0;
	if(bOnlineFirst)
	{
		int nCount = AppendOnlineMember(msg, idx, nType);
		if(nCount < MEMBERLIST_SIZE)
			AppendOfflineMember(msg, 0, nCount, nType);
	}
	else
		AppendOfflineMember(msg, idx, 0, nType);
	pUser->SendMsg(&msg);
	return true;
}

int CSyndicate::AppendOnlineMember(CMsgName& msg, int idx, int nType)
{
	int nCount	= 0;
	int nAmount	= m_setMember.GetAmount();
	for(int i = idx; i < nAmount && nCount < MEMBERLIST_SIZE; i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(!pInfo)
			continue;
		if(nType == 1 && IsAboveMember(pInfo->nRank))
			continue;
		CUser* pUser = UserManager()->GetUser(pInfo->idUser);
		bool bOnline = (pUser != NULL);
		if(bOnline)
		{
			char szMsg[256];
			sprintf(szMsg, "%u %s %d %d %u %d", GetID(), pInfo->szName, pInfo->nRank, bOnline, pInfo->idUser, pUser->GetLev());
			CHECKF(msg.AppendString2(szMsg, i));
			nCount++;
		}
	}
	return nCount;
}

int CSyndicate::AppendOfflineMember(CMsgName& msg, int idx, int nCount, int nType)
{
	int nAmount	= m_setMember.GetAmount();
	for(int i = idx; i < nAmount && nCount < MEMBERLIST_SIZE; i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(!pInfo)
			continue;
		if(nType == 1 && IsAboveMember(pInfo->nRank))
			continue;
		CUser* pUser = UserManager()->GetUser(pInfo->idUser);
		bool bOnline = (pUser != NULL);
		if(!bOnline)
		{
			char szMsg[256];
			sprintf(szMsg, "%u %s %d %d %u %d", GetID(), pInfo->szName, pInfo->nRank, 0, pInfo->idUser, pInfo->nLevel);
			CHECKF(msg.AppendString2(szMsg, i));
			nCount++;
		}
	}
	return nCount;
}

bool CSyndicate::Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, bool bSave)
{
	if(!( idOldLeader==(OBJID)m_pData->GetInt(SYNDATA_LEADERID) || (OBJID)m_pData->GetInt(SYNDATA_LEADERID)==ID_NONE ))
		return false;

	NAMESTR	szNewLeader2;
	SafeCopy(szNewLeader2, szNewLeader, _MAX_NAMESIZE);

	m_pData->SetInt(SYNDATA_LEADERID, idNewLeader);
	m_pData->SetStr(SYNDATA_LEADERNAME, szNewLeader2, _MAX_NAMESIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();

	CUser* pOldUser = UserManager()->GetUser(idOldLeader);
	if(pOldUser)
	{
		pOldUser->QuerySynAttr()->SetIdRank(GetID(), 200, SYNCHRO_FALSE);
		pOldUser->QuerySynAttr()->SaveInfo();
		pOldUser->QuerySynAttr()->SynchroInfo(false);
	}
	else
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "UPDATE %s SET rank=%d WHERE id=%u LIMIT 1", _TBL_SYNATTR, 200, idOldLeader);
		Database()->ExecuteSQL(szSQL, true);
	}

	CUser* pNewUser = UserManager()->GetUser(idNewLeader);
	if(pNewUser)
	{
		pNewUser->QuerySynAttr()->SetIdRank(this->GetID(), 1000, SYNCHRO_FALSE);
		pNewUser->QuerySynAttr()->SaveInfo();
		pNewUser->QuerySynAttr()->SynchroInfo(false);
	}
	else
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "UPDATE %s SET rank=%d WHERE id=%u LIMIT 1", _TBL_SYNATTR, 1000, idNewLeader);
		Database()->ExecuteSQL(szSQL, true);
	}

	CMsgSynInfo	msg;
	if(msg.Create(this, 0))
		this->BroadcastSynMsg(&msg);

	return true;
}

bool CSyndicate::SetTenet(LPCTSTR szTenet, bool bSave)
{
	CHECKF(strlen(szTenet)<MAX_TENETSIZE);

	m_pData->SetStr(SYNDATA_TENET, szTenet, MAX_TENETSIZE);
	if(bSave)
		m_pData->Update();
	return true;
}

bool CSyndicate::SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave)
{
	m_pData->SetStr(SYNDATA_ANNOUNCE, szLeaderTitle, MAX_TENETSIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true;
}

bool CSyndicate::SetMemberTitle(int nMemberTitle, bool bSave)
{
	m_pData->SetInt(SYNDATA_MEMBERTITLE, nMemberTitle);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true;
}

void CSyndicate::AddMoney(__int64 i64Add, bool bSave)
{
	if(i64Add == 0)
		return;

	__int64 i64Old	= GetInt64(SYNDATA_MONEY);
	__int64 i64New	= i64Old + i64Add;
	if(i64New >= 9000000000000000000)
		i64New	= 9000000000000000000;
	::SysLogSave("syn_money", "syn_id:%u add:%I64d last:%I64d now:%I64d", GetID(), i64Add, i64Old, i64New);
	if(i64Add >= 100000 || i64Add <= -100000)
		bSave	= true;
	SetMoney(i64New, bSave);

	if(i64Old > 0 && m_pData->GetInt64(SYNDATA_MONEY) <= 0)
	{
		CMsgTalk	msg;
		IF_OK(msg.Create(_TXTATR_SYNDICATE, STR_DESTROY_SYNDICATE_SOON))
			BroadcastSynMsg(&msg);
	}

	SynchroInfo(0);
}

void CSyndicate::SetEmoney(DWORD dwEmoney, bool bSave)
{
	::SysLogSave("syn_emoney", "syn_id:%u emoney:%u", GetID(), dwEmoney);
	SetInt(SYNDATA_EMONEY, dwEmoney);
	if(bSave)
		SaveInfo();
	SynchroInfo(0);
}

void CSyndicate::AddEmoney(int nAdd, bool bSave)
{
	DWORD dwOld	= GetInt(SYNDATA_EMONEY);
	DWORD dwNew	= dwOld + nAdd;
	if((__int64)dwNew >= (__int64)0xFFFFFFFF)
		dwNew	= 0xFFFFFFFF;
	::SysLogSave("syn_emoney", "syn_id:%u add:%u last:%u now:%u", GetID(), nAdd, dwOld, dwNew);
	SetEmoney(dwNew, bSave);
	SynchroInfo(0);
}

bool CSyndicate::AddData(SYNDATA idx, int nData, bool bSave, bool bSynchro)
{
	CHECKF(idx != SYNDATA_MONEY);

	int nAllData = ::AddToTop(m_pData->GetInt(idx), nData, SYNMONEY_LIMIT);
	m_pData->SetInt(idx, nAllData);
	if(bSave)
		m_pData->Update();

	if(bSynchro)
		SynchroInfo(0);

	return true;
}

bool CSyndicate::SetData(SYNDATA idx, int nData, bool bSave)
{
	int	nOldData = m_pData->GetInt(idx);
	m_pData->SetInt(idx, nData);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();

	SynchroInfo(0);
	if(idx >= SYNDATA_ENEMY0 && idx < SYNDATA_ENEMY0+MAX_SYNENEMYSIZE)
	{
		if(nData)
		{
			CMsgName msg;
			IF_OK(msg.CreateForSynInfo(NAMEACT_SYN_ADD_ENEMY, nData))
				BroadcastSynMsg(&msg);
		}
		else
		{
			CMsgSyndicate msg;
			IF_OK(msg.Create(CLEAR_ANTAGONIZE, nOldData))
				BroadcastSynMsg(&msg);
		}
	}
	else if(idx >= SYNDATA_ALLY0 && idx < SYNDATA_ALLY0+MAX_SYNALLYSIZE)
	{
		if(nData)
		{
			CMsgName msg;
			IF_OK(msg.CreateForSynInfo(NAMEACT_SYN_ADD_ALLY, nData))
				BroadcastSynMsg(&msg);
		}
		else
		{
			CMsgSyndicate msg;
			IF_OK(msg.Create(CLEAR_ALLY, nOldData))
				BroadcastSynMsg(&msg);
		}
	}

	return true;
}

bool CSyndicate::PresentMoney(OBJID idSyn, int nMoney, bool bSave)
{
	ASSERT(!"Disable");
	return false;
}

bool CSyndicate::SetSynName(LPCTSTR szSynName, bool bSave)
{
	m_pData->SetStr(SYNDATA_NAME, szSynName, _MAX_NAMESIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true;
}

bool CSyndicate::GainBadge(int nData, int nUnused2, int nCost, int nUnused4, LPCTSTR szItemName, bool bSave)
{
	m_pData->SetInt(SYNDATA_SYMBOL, nData);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	((ISynModify*)this)->AddData(SYNDATA_SYMBOL, -nCost, bSave, true);

	CMsgTalk	msg;
	char szMsg[1024];
	sprintf(szMsg, "Your /rank9999 gained the %s badge.", szItemName);
	IF_OK(msg.Create(_TXTATR_SYNDICATE,szMsg))
		BroadcastSynMsg(&msg);
	return true;
}

bool CSyndicate::ChangeSyndicate(const SynFuncInfo0* pFuncInfo)
{
	CHECKF(pFuncInfo->idSyn == GetID());

	switch(pFuncInfo->ucFuncType)
	{
	case	SYNFUNC_DEMISE:
		return ((ISynModify*)this)->Demise(pFuncInfo->IntParam[0], pFuncInfo->IntParam[3],pFuncInfo->IntParam[1], (LPCTSTR)&pFuncInfo->IntParam[5], pFuncInfo->IntParam[4],pFuncInfo->IntParam[2], pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_SETTENET:
		{
			bool bRet = (SetTenet(pFuncInfo->StrParam, pFuncInfo->ucSaveFlag!=0)
							&& SetData(SYNDATA_PUBLISHTIME, pFuncInfo->dwData[0], pFuncInfo->ucSaveFlag!=0));
			if (bRet)
			{
				CMsgSyndicate msg;
				if (msg.Create(SYN_SET_PUBLISHTIME, GetID(), GetInt(SYNDATA_PUBLISHTIME)))
					BroadcastSynMsg(&msg);
			}
			return bRet;
		}
		break;
	case	SYNFUNC_SETLEADERTITLE:
		return SetLeaderTitle(pFuncInfo->StrParam, pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_SETMEMBERTITLE:
		return SetMemberTitle(pFuncInfo->IntParam[0], pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_ADDDATA:
		return AddData((SYNDATA)pFuncInfo->IntParam[0], pFuncInfo->IntParam[1], pFuncInfo->ucSaveFlag!=0, true);
		break;
	case	SYNFUNC_SETDATA:
		return SetData((SYNDATA)pFuncInfo->IntParam[0], pFuncInfo->IntParam[1], pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_PRESENT:
		return PresentMoney(pFuncInfo->IntParam[0], pFuncInfo->IntParam[1], pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_SETSYNNAME:
		return SetSynName(pFuncInfo->StrParam, pFuncInfo->ucSaveFlag!=0);
		break;
	case	SYNFUNC_GAINBADGE:
		return GainBadge(pFuncInfo->IntParam[0], pFuncInfo->IntParam[1], pFuncInfo->IntParam[2], pFuncInfo->IntParam[3], pFuncInfo->StrParam, pFuncInfo->ucSaveFlag!=0);
		break;
	default:
		ASSERT(!"switch CSyndicate::ChangeSyndicate()");
		break;
	}
	return false;
}

bool CSyndicate::XSynModify::Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, OBJID idBackSyn, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_DEMISE;
	pInfo->IntParam[0]	= idOldLeader;
	pInfo->IntParam[1]	= idNewLeader;
	pInfo->IntParam[2]	= idBackSyn;
	pInfo->IntParam[3]	= nOldSynMemberLevel;
	pInfo->IntParam[4]	= nNewSynMemberLevel;
	SafeCopy((char*)(&(pInfo->IntParam[5])), szNewLeader, _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= (unsigned char)bSave;
	pInfo->nSize		= 0x38;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::SetTenet(LPCTSTR szTenet, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->dwData[0]	= DateStamp();
	pInfo->ucFuncType	= SYNFUNC_SETTENET;
	SafeCopy(pInfo->StrParam, szTenet, MAX_TENETSIZE);
	pInfo->ucSaveFlag		= (unsigned char)bSave;
	pInfo->nSize		= 0x118;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_SETLEADERTITLE;
	SafeCopy(pInfo->StrParam, szLeaderTitle, _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + _MAX_NAMESIZE;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::SetMemberTitle(int nMemberTitle, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_SETMEMBERTITLE;
	pInfo->IntParam[0]	= nMemberTitle;
	pInfo->ucSaveFlag		= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + _MAX_NAMESIZE;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::AddData(SYNDATA idx, int nData, bool bSave, bool bSynchro)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_ADDDATA;
	pInfo->IntParam[0]	= idx;
	pInfo->IntParam[1]	= nData;
	pInfo->ucSaveFlag	= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + sizeof(int)*2;

	if ((idx == SYNDATA_MONEY || idx == SYNDATA_REPUTE) && This()->GetInt(SYNDATA_FEALTY) != ID_NONE)
	{
		CSyndicate* pSyn = This()->GetMasterSyn();
		IF_OK (pSyn)
			pInfo->idSyn = pSyn->GetID();
	}
	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::SetData(SYNDATA idx, int nData, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_SETDATA;
	pInfo->IntParam[0]	= idx;
	pInfo->IntParam[1]	= nData;
	pInfo->ucSaveFlag	= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + sizeof(int)*2;

	ASSERT(idx != SYNDATA_MONEY);
	ASSERT(idx != SYNDATA_REPUTE);
	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::PresentMoney(OBJID idSyn, int nMoney, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_PRESENT;
	pInfo->IntParam[0]	= idSyn;
	pInfo->IntParam[1]	= nMoney;
	pInfo->ucSaveFlag	= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + sizeof(int)*2;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::SetSynName(LPCTSTR szSynName, bool bSave)
{
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_SETSYNNAME;
	SafeCopy(pInfo->StrParam, szSynName, _MAX_NAMESIZE);
	pInfo->ucSaveFlag		= (unsigned char)bSave;
	pInfo->nSize		= sizeof(SynFuncInfo0) + _MAX_NAMESIZE;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

bool CSyndicate::XSynModify::GainBadge(int nData, int nUnused2, int nCost, int nUnused4, LPCTSTR szItemName, bool bSave)
{
	CHECKF(szItemName);
	MESSAGESTR	buf;
	SynFuncInfo0*	pInfo = (SynFuncInfo0*)&buf;
	pInfo->idSyn		= This()->GetID();
	pInfo->ucFuncType	= SYNFUNC_GAINBADGE;
	SafeCopy(pInfo->StrParam, szItemName, _MAX_NAMESIZE);
	pInfo->IntParam[0]	= nData;
	pInfo->IntParam[1]	= nUnused2;
	pInfo->IntParam[2]	= nCost;
	pInfo->IntParam[3]	= nUnused4;
	pInfo->ucSaveFlag	= (unsigned char)bSave;
	pInfo->nSize		= 0x34;

	MapGroup(This()->m_idProcess)->QuerySynMessage()->ChangeSyndicate(pInfo);
	return true;
}

void CSyndicate::BroadcastLocalSynMsg(CNetMsg* pMsg, CUser* pExcludeSender)
{
	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));
	for(int i = 0; i < m_setMember.GetAmount(); i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(!pInfo)
			continue;
		CUser* pUser = UserManager()->GetUser(pInfo->idUser);
		if(pUser && !(pExcludeSender && pExcludeSender->GetID() == pUser->GetID()) )
			msgCluster.AddSocket(pUser->GetSocketID());
	}
	msgCluster.Send();
}

void CSyndicate::BroadcastSynMsg(CNetMsg* pMsg, CUser* pExcludeSender)
{
	BroadcastLocalSynMsg(pMsg, pExcludeSender);
}

void CSyndicate::BroadcastSynTalk(LPCTSTR szMsg, CUser* pExcludeSender, int nAttribute)
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFF0000, nAttribute))
		BroadcastLocalSynMsg(&msg, pExcludeSender);
}

void CSyndicate::BroadcastSubSynMsg(SOCKET_ID idSocket, OBJID idNpc, LPCTSTR szMsg, CUser* pExcludeSender, LPCTSTR pszEmotion, DWORD dwColor, int nAttribute)
{
	CHECK(szMsg);
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, pszEmotion, dwColor, nAttribute))
		BroadcastSynMsg(&msg, pExcludeSender);

	MapGroup(PID)->QueryIntraMsg()->TransmitMsg(&msg, idSocket, idNpc);
}

LPCTSTR CSyndicate::GetFealtyName()
{
	OBJID idFealty = GetInt(SYNDATA_FEALTY);
	if(idFealty)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idFealty);
		if(pSyn)
			return pSyn->GetStr(SYNDATA_NAME);
	}

	return SYNNAME_NONE;
}

bool CSyndicate::IsNearSyn(OBJID idTarget)
{
	if(idTarget == ID_NONE)
		return false;

	if(GetID() == idTarget)
		return true;

	CSyndicate* pTarget = SynManager()->QuerySyndicate(idTarget);
	if(!pTarget)
		return false;

	if(pTarget->GetInt(SYNDATA_FEALTY) == ID_NONE)
	{
		if(GetInt(SYNDATA_FEALTY) == idTarget)
			return true;
	}
	else
	{
		if(pTarget->GetInt(SYNDATA_FEALTY) == GetID() || pTarget->GetInt(SYNDATA_FEALTY) == GetInt(SYNDATA_FEALTY))
			return true;
	}

	return false;
}

CSyndicate* CSyndicate::GetMasterSyn()
{
	if(GetInt(SYNDATA_FEALTY) != ID_NONE)
	{
		CSyndicate* pFealtySyn= SynManager()->QuerySyndicate(GetInt(SYNDATA_FEALTY));

		IF_OK(pFealtySyn)
		{
			return pFealtySyn->GetMasterSyn();
		}
	}

	return this;
}

void CSyndicate::SendSynRelationInfo(CUser* pUser)
{
	CHECK(pUser);

	std::vector<OBJID>	setID;
	setID.reserve(MAX_SYNENEMYSIZE+1);
	setID.push_back(GetID());
	for(int i = 0; i < MAX_SYNENEMYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)(SYNDATA_ENEMY0+i));
		if(idSyn != ID_NONE)
			setID.push_back(idSyn);
	}
	if(!setID.empty())
	{
		CMsgName	msg;
		IF_OK(msg.CreateForSynInfoList(NAMEACT_SYN_ENEMY_INFO, setID))
			pUser->SendMsg(&msg);
	}

	setID.clear();
	setID.push_back(GetID());
	for(int i = 0; i < MAX_SYNALLYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)(SYNDATA_ALLY0+i));
		if(idSyn != ID_NONE)
			setID.push_back(idSyn);
	}
	if(!setID.empty())
	{
		CMsgName	msg;
		IF_OK(msg.CreateForSynInfoList(NAMEACT_SYN_ALLY_INFO, setID))
			pUser->SendMsg(&msg);
	}
}

void CSyndicate::SendInfoToClientEx(CUser* pUser)
{
	OBJID idSyn = this->GetID();
	CMsgSyndicate	msg;
	IF_OK(msg.Create(SET_SYN, idSyn, this->GetInt(SYNDATA_FEALTY),this->GetInt(SYNDATA_INDEXCODE),this->GetStr(SYNDATA_NAME)))
		pUser->SendMsg(&msg);

	IF_OK(msg.Create(SYN_SET_PUBLISHTIME, idSyn, this->GetInt(SYNDATA_PUBLISHTIME)))
		pUser->SendMsg(&msg);

	if (this->IsMasterSyn())
	{
		CMsgName	msgTenet;
		IF_OK(msgTenet.CreateHead(NAMEACT_QUERY_SYN_TENET, 0))
		{
			char szTenet[MAX_TENETSIZE] = {0};
			LPCTSTR pTenet = GetStr(SYNDATA_TENET);
			if(pTenet && strlen(pTenet) > 0)
			{
				SafeCopy(szTenet, pTenet, MAX_TENETSIZE);
				msgTenet.AppendStr(szTenet);
				pUser->SendMsg(&msgTenet);
			}
		}

		CMsgName	msgAnnounce;
		IF_OK(msgAnnounce.CreateHead(NAMEACT_QUERY_SYN_ANNOUNCE, 0))
		{
			char szAnnounce[MAX_TENETSIZE] = {0};
			LPCTSTR pAnnounce = GetStr(SYNDATA_ANNOUNCE);
			if(pAnnounce && strlen(pAnnounce) > 0)
			{
				SafeCopy(szAnnounce, pAnnounce, MAX_TENETSIZE);
				msgAnnounce.AppendStr(szAnnounce);
				pUser->SendMsg(&msgAnnounce);
			}
		}
	}

	if(m_pTotemGroup)
		m_pTotemGroup->SendBattleSynchro(pUser);
}

void CSyndicate::SendInfoToClient(CUser* pUser)
{
	CHECK(pUser);

	std::vector<OBJID>	setID;
	setID.reserve(MAX_SYNENEMYSIZE+1);
	setID.push_back(GetID());
	for(int i = 0; i < MAX_SYNENEMYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)(SYNDATA_ENEMY0+i));
		if(idSyn != ID_NONE)
			setID.push_back(idSyn);
	}
	if(!setID.empty())
	{
		CMsgName	msg;
		IF_OK(msg.CreateForSynInfoList(NAMEACT_SYN_ENEMY_INFO, setID))
			pUser->SendMsg(&msg);
	}

	setID.clear();
	setID.push_back(GetID());
	for(int i = 0; i < MAX_SYNALLYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)(SYNDATA_ALLY0+i));
		if(idSyn != ID_NONE)
			setID.push_back(idSyn);
	}
	if(!setID.empty())
	{
		CMsgName	msg;
		IF_OK(msg.CreateForSynInfoList(NAMEACT_SYN_ALLY_INFO, setID))
			pUser->SendMsg(&msg);
	}

	OBJID idSyn = this->GetID();
	CMsgSyndicate	msg;
	IF_OK(msg.Create(SET_SYN, idSyn, this->GetInt(SYNDATA_FEALTY),this->GetInt(SYNDATA_INDEXCODE),this->GetStr(SYNDATA_NAME)))
		pUser->SendMsg(&msg);

	IF_OK(msg.Create(SYN_SET_PUBLISHTIME, idSyn, this->GetInt(SYNDATA_PUBLISHTIME)))
		pUser->SendMsg(&msg);

	if (this->IsMasterSyn())
	{
		LPCTSTR pTenet = GetStr(SYNDATA_TENET);
		if(strlen(pTenet) > 0)
			pUser->SendSysMsg(_TXTATR_SYNTENET, pTenet);
		LPCTSTR pAnnounce = GetStr(SYNDATA_ANNOUNCE);
		if(strlen(pAnnounce) > 0)
			pUser->SendSysMsg(_TXTATR_SYNANNOUNCE, pAnnounce);
	}

	if(m_pTotemGroup)
		m_pTotemGroup->SendBattleSynchro(pUser);
}

void CSyndicate::CheckSynRelation()
{
	for(int i = SYNDATA_ENEMY0; i < SYNDATA_ENEMY0+MAX_SYNENEMYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)i);
		if(idSyn != ID_NONE && !SynManager()->QuerySyndicate(idSyn))
		{
			SetInt((SYNDATA)i, ID_NONE);
			SaveInfo();
		}
	}
	for(int i = SYNDATA_ALLY0; i < SYNDATA_ALLY0+MAX_SYNALLYSIZE; i++)
	{
		OBJID idSyn = GetInt((SYNDATA)i);
		if(idSyn != ID_NONE && !SynManager()->QuerySyndicate(idSyn))
		{
			SetInt((SYNDATA)i, ID_NONE);
			SaveInfo();
		}
	}
}

void CSyndicate::AddSynWarScore(OBJID idNpc, int nScore)
{
	for(int i = 0; i < m_setSynWarScore.size(); i++)
	{
		if(m_setSynWarScore[i].idNpc == idNpc)
		{
			m_setSynWarScore[i].nScore	+= nScore;
			return;
		}
	}

	SynWarInfo	info;
	info.idNpc		= idNpc;
	info.nScore		= nScore;
	m_setSynWarScore.push_back(info);
}

int CSyndicate::GetSynWarScore(OBJID idNpc)
{
	for(int i = 0; i < m_setSynWarScore.size(); i++)
	{
		if(m_setSynWarScore[i].idNpc == idNpc)
			return m_setSynWarScore[i].nScore;
	}
	return 0;
}

void CSyndicate::ClearSynWarScore(OBJID idNpc)
{
	for(int i = 0; i < m_setSynWarScore.size(); i++)
	{
		if(m_setSynWarScore[i].idNpc == idNpc)
		{
			m_setSynWarScore.erase(m_setSynWarScore.begin() + i);
			return ;
		}
	}
}

bool CSyndicate::IsFriendly(OBJID idTarget, BOOL bNest)
{
	if(idTarget == ID_NONE)
		return false;
	CSyndicate* pTarget = SynManager()->QuerySyndicate(idTarget);
	CHECKF(pTarget);
	idTarget = pTarget->GetMasterSynID();

	if(bNest && GetInt(SYNDATA_FEALTY) != ID_NONE)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(GetInt(SYNDATA_FEALTY));
		IF_OK(pSyn)
			return pSyn->IsFriendly(idTarget);
	}

	for(int i = SYNDATA_ALLY0; i < SYNDATA_ALLY0 + MAX_SYNALLYSIZE; i++)
	{
		if(GetInt((SYNDATA)i) == idTarget)
			return true;
	}

	return false;
}

bool CSyndicate::IsHostile(OBJID idTarget, BOOL bNest)
{
	CSyndicate* pTarget = SynManager()->QuerySyndicate(idTarget);
	CHECKF(pTarget);
	idTarget = pTarget->GetMasterSynID();

	if(bNest && GetInt(SYNDATA_FEALTY) != ID_NONE)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(GetInt(SYNDATA_FEALTY));
		IF_OK(pSyn)
			return pSyn->IsHostile(idTarget);
	}

	for(int i = SYNDATA_ENEMY0; i < SYNDATA_ENEMY0 + MAX_SYNENEMYSIZE; i++)
	{
		if(GetInt((SYNDATA)i) == idTarget)
			return true;
	}

	return false;
}

bool CSyndicate::ClearAllySyn(CSyndicate* pTargetSyn)
{
	CHECKF (pTargetSyn);

	for(int i = 0; i < MAX_SYNALLYSIZE; i++)
	{
		OBJID idTarget = GetInt((SYNDATA)(SYNDATA_ALLY0+i));
		if(idTarget == pTargetSyn->GetID())
		{
			SetData((SYNDATA)(SYNDATA_ALLY0+i), ID_NONE, true);
			break;
		}
	}
	for(int i = 0; i < MAX_SYNALLYSIZE; i++)
	{
		OBJID idTarget = pTargetSyn->GetInt((SYNDATA)(SYNDATA_ALLY0+i));
		if(idTarget == GetID())
		{
			pTargetSyn->SetData((SYNDATA)(SYNDATA_ALLY0+i), ID_NONE, true);
			break;
		}
	}
	CMsgSyndicate	msg;
	IF_OK(msg.Create(CLEAR_ALLY, pTargetSyn->GetID()))
		MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(GetID(), &msg);

	return true;
}

bool CSyndicate::ClearEnemySyn(CSyndicate* pTargetSyn)
{
	CHECKF (pTargetSyn);

	for(int i = 0; i < MAX_SYNENEMYSIZE; i++)
	{
		OBJID idTarget = GetInt((SYNDATA)(SYNDATA_ENEMY0+i));
		if(idTarget == pTargetSyn->GetID())
		{
			SetData((SYNDATA)(SYNDATA_ENEMY0+i), ID_NONE, true);
			break;
		}
	}
	CMsgSyndicate	msg;
	IF_OK(msg.Create(CLEAR_ANTAGONIZE, pTargetSyn->GetID()))
		MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(GetID(), &msg);

	return true;
}

OBJID CSyndicate::GetMasterSynID()
{
	CSyndicate* pSyn = this;
	while(pSyn->GetInt(SYNDATA_FEALTY) != ID_NONE)
	{
		CSyndicate* pFealtySyn= SynManager()->QuerySyndicate(pSyn->GetInt(SYNDATA_FEALTY));

		IF_OK(pFealtySyn)
			pSyn = pFealtySyn;
		else
			break;
	}

	return pSyn->GetID();
}

void CSyndicate::SynchroInfo(bool bBrief)
{
	for(int i = 0; i < m_setMember.GetAmount(); i++)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
		if(pInfo)
		{
			CUser* pUser = UserManager()->GetUser(pInfo->idUser);
			if(pUser)
				pUser->QuerySynAttr()->SendInfoToClient(bBrief);
		}
	}
}

bool CSyndicate::CanKickout(int nCount)
{
	DWORD	dwNow	= ::TimeGet(TIME_SECOND);
	BYTE	ucIndex	= 0;
	switch(GetLevel())
	{
	case 0:
		return true;
	case 1:
		{
			DWORD	dwMin	= 0xFFFFFFFF;
			BYTE	ucMin	= 0;
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME1) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME1);
				ucMin	= 1;
			}
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME2) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME2);
				ucMin	= 2;
			}
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME3) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME3);
				ucMin	= 3;
			}
			if(nCount >= 5 && dwMin + 86400 >= dwNow)
				return false;
			ucIndex	= ucMin;
		}
		break;
	case 2:
		{
			DWORD	dwMin	= 0;
			BYTE	ucMin	= 0;
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME1) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME1);
				ucMin	= 1;
			}
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME2) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME2);
				ucMin	= 2;
			}
			if(GetInt(SYNDATA_KICKOUTMEMBERTIME3) <= dwMin)
			{
				dwMin	= GetInt(SYNDATA_KICKOUTMEMBERTIME3);
				ucMin	= 3;
			}
			if(nCount >= 3 && dwMin + 86400 >= dwNow)
				return false;
			ucIndex	= ucMin;
		}
		break;
	}

	switch(ucIndex)
	{
	case 1:
		SetData(SYNDATA_KICKOUTMEMBERTIME1, dwNow, true);
		return true;
	case 2:
		SetData(SYNDATA_KICKOUTMEMBERTIME2, dwNow, true);
		return true;
	case 3:
		SetData(SYNDATA_KICKOUTMEMBERTIME3, dwNow, true);
		return true;
	}
	return false;
}

int CSyndicate::GetLevel()
{
	OBJID idFealty = GetInt(SYNDATA_FEALTY);
	if(idFealty == ID_NONE)
		return 0;
	CSyndicate* pFealty = SynManager()->QuerySyndicate(idFealty);
	if(!pFealty)
		return 0;
	if(pFealty->GetInt(SYNDATA_FEALTY) == ID_NONE)
		return 1;
	if(SynManager()->QuerySyndicate(pFealty->GetInt(SYNDATA_FEALTY)))
		return 2;
	return 1;
}

void CSyndicate::DelMemberRecord(OBJID idUser, bool bDelete)
{
	CHECK(this->IsMember(idUser));

	if(bDelete)
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "DELETE FROM %s WHERE id=%u && syn_id=%u LIMIT 1", _TBL_SYNATTR, idUser, GetID());
		Database()->ExecuteSQL(szSQL, true);
	}
	RemoveTotemOfUser(idUser);
	m_setMember.Del(idUser);
	RemoveProffer(idUser);
}

bool CSyndicate::UpdateMemberRank(OBJID idUser, int nRank)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET rank=%d WHERE id=%u LIMIT 1", _TBL_SYNATTR, nRank, idUser);
	return Database()->ExecuteSQL(szSQL, true);
}

bool CSyndicate::UpdateMemberAssistant(OBJID idUser, OBJID idAssistant)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET assistant_id=%u WHERE id=%u LIMIT 1", _TBL_SYNATTR, idAssistant, idUser);
	return Database()->ExecuteSQL(szSQL, true);
}

bool CSyndicate::UpdateMemberMaster(OBJID idUser, OBJID idMaster)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET master_id=%u WHERE id=%u LIMIT 1", _TBL_SYNATTR, idMaster, idUser);
	return Database()->ExecuteSQL(szSQL, true);
}

bool CSyndicate::ClearHenchmenMaster(OBJID idMaster)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET master_id=0 WHERE master_id=%u  LIMIT 100", _TBL_SYNATTR, idMaster);
	return Database()->ExecuteSQL(szSQL, true);
}

bool CSyndicate::UpdateMemberEmployTime(OBJID idUser, DWORD dwTime)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET employtime=%u WHERE id=%u LIMIT 1", _TBL_SYNATTR, dwTime, idUser);
	return Database()->ExecuteSQL(szSQL, true);
}

void CSyndicate::UpdateMateAndAssistant(OBJID idAssistant, LPCTSTR szMate, int nRank, bool bSend)
{
	OBJID	idMate			= ID_NONE;
	int		nMateRank		= 0;
	int		nMateOldRank	= 0;
	OBJID	idMateAssistant	= ID_NONE;

	if(szMate && strcmp(szMate, "") != 0)
	{
		SYNMEMBER_INFO* pMate = m_setMember.GetByName(szMate);
		if(pMate && (pMate->nRank/10)%10 == 2)
		{
			idMateAssistant	= pMate->idAssistant;
			idMate			= pMate->idUser;
			nMateOldRank	= pMate->nRank;
			switch(nRank)
			{
			case 1000:
				nMateRank	= 920;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			case 980:
			case 990:
				nMateRank	= 620;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			case 880:
			case 890:
				nMateRank	= 520;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			case 840:
			case 850:
				nMateRank	= 521;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			case 680:
			case 690:
				nMateRank	= 420;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			default:
				nMateRank	= 200;
				SetMemberRankRaw(idMate, nMateRank, __LINE__);
				break;
			}
			OnRankChanged(idMate, nMateOldRank, nMateRank);
			if(bSend)
			{
				CUser* pUser = UserManager()->GetUser(idMate);
				if(pUser)
					pUser->QuerySynAttr()->SynchroInfo(false);
			}
		}
	}

	if(idAssistant != ID_NONE && m_setMember.GetById(idAssistant))
	{
		switch(nRank)
		{
		case 980:
		case 990:
			SetMemberRankRaw(idAssistant, 611, __LINE__);
			break;
		case 920:
			SetMemberRankRaw(idAssistant, 610, __LINE__);
			break;
		case 880:
		case 890:
			SetMemberRankRaw(idAssistant, 510, __LINE__);
			break;
		case 840:
		case 850:
			SetMemberRankRaw(idAssistant, 511, __LINE__);
			break;
		default:
			SetMemberRankRaw(idAssistant, 200, __LINE__);
			break;
		}
		if(bSend)
		{
			CUser* pUser = UserManager()->GetUser(idAssistant);
			if(pUser)
				pUser->QuerySynAttr()->SynchroInfo(false);
		}
	}

	if(idMateAssistant != ID_NONE && m_setMember.GetById(idMateAssistant))
	{
		if(idMate != ID_NONE && nMateOldRank != 990 && nMateOldRank != 920 && nMateOldRank != 890 && nMateOldRank != 850)
		{
			CUser* pMate = UserManager()->GetUser(idMate);
			if(pMate)
			{
				pMate->QuerySynAttr()->SetAssistant(ID_NONE);
				pMate->QuerySynAttr()->SetAssistantName(NULL);
			}
			else
				SetMemberAssistant(idMate, ID_NONE);
		}
		switch(nMateRank)
		{
		case 980:
		case 990:
			SetMemberRankRaw(idMateAssistant, 611, __LINE__);
			break;
		case 920:
			SetMemberRankRaw(idMateAssistant, 610, __LINE__);
			break;
		case 880:
		case 890:
			SetMemberRankRaw(idMateAssistant, 510, __LINE__);
			break;
		case 840:
		case 850:
			SetMemberRankRaw(idMateAssistant, 511, __LINE__);
			break;
		default:
			SetMemberRankRaw(idMateAssistant, 200, __LINE__);
			break;
		}
		if(bSend)
		{
			CUser* pUser = UserManager()->GetUser(idMateAssistant);
			if(pUser)
				pUser->QuerySynAttr()->SynchroInfo(false);
		}
	}
}

int CSyndicate::GetLevelTier()
{
	CHECKF(m_pData);
	int nLevel = m_pData->GetInt(SYNDATA_RANK);
	if(nLevel >= 4 && nLevel <= 7)
		return 2;
	else if(nLevel > 7)
		return 4;
	return 0;
}

int CSyndicate::GetPostMaxAmount(int nRank)
{
	CHECKF(m_pData);
	switch(m_pData->GetInt(SYNDATA_RANK))
	{
	case 1:
		switch(nRank)
		{
		case 590: case 680: case 840: case 880: case 890: case 980:
			return 1;
		case 990:
			return 2;
		}
		break;
	case 2:
		switch(nRank)
		{
		case 590: case 680: case 690: case 840: case 880: case 890: case 980:
			return 1;
		case 490: case 990:
			return 2;
		}
		break;
	case 3:
		switch(nRank)
		{
		case 840: case 880: case 980:
			return 1;
		case 490: case 590: case 680: case 690: case 890: case 990:
			return 2;
		}
		break;
	case 4:
		switch(nRank)
		{
		case 840: case 880: case 980:
			return 1;
		case 590: case 680: case 890:
			return 2;
		case 690: case 990:
			return 3;
		case 490:
			return 4;
		case 850:
			return GetLevelTier() + 5;
		}
		break;
	case 5:
		switch(nRank)
		{
		case 880: case 980:
			return 1;
		case 840:
			return 2;
		case 990:
			return 3;
		case 490: case 590: case 680: case 690: case 890:
			return 4;
		case 850:
			return GetLevelTier() + 5;
		}
		break;
	case 6:
		switch(nRank)
		{
		case 840: case 880: case 980:
			return 2;
		case 990:
			return 3;
		case 590: case 680: case 890:
			return 4;
		case 690:
			return 5;
		case 490:
			return 6;
		case 850:
			return GetLevelTier() + 5;
		}
		break;
	case 7:
		switch(nRank)
		{
		case 840: case 880: case 980:
			return 2;
		case 990:
			return 4;
		case 490: case 590: case 680: case 690: case 890:
			return 6;
		case 850:
			return GetLevelTier() + 5;
		}
		break;
	case 8:
		switch(nRank)
		{
		case 880: case 980:
			return 2;
		case 840: case 990:
			return 4;
		case 590: case 680: case 890:
			return 6;
		case 490: case 690:
			return 8;
		case 850:
			return GetLevelTier() + 10;
		}
		break;
	case 9:
		switch(nRank)
		{
		case 880: case 980:
			return 2;
		case 840: case 990:
			return 4;
		case 490: case 590: case 680: case 690: case 890:
			return 8;
		case 850:
			return GetLevelTier() + 10;
		}
		break;
	case 10:
		switch(nRank)
		{
		case 880: case 980:
			return 2;
		case 840: case 990:
			return 4;
		case 680:
			return 8;
		case 490: case 590: case 690: case 890:
			return 10;
		case 850:
			return GetLevelTier() + 10;
		}
		break;
	}
	return 0;
}

bool CSyndicate::CanAppoint(int nOwnRank, int nTargetRank)
{
	switch(nOwnRank)
	{
	case 1000:
		return nTargetRank <= 200 || nTargetRank == 990 || nTargetRank == 920;
	case 980:
	case 990:
		return nTargetRank <= 200 || nTargetRank == 620 || nTargetRank == 611;
	case 920:
		return nTargetRank <= 200 || nTargetRank == 610;
	case 880:
	case 890:
		return nTargetRank <= 200 || nTargetRank == 520 || nTargetRank == 510;
	case 840:
	case 850:
		return nTargetRank == 521 || nTargetRank == 511;
	}
	return false;
}

bool CSyndicate::CanDismiss(int nOwnRank, int nTargetRank)
{
	if(nOwnRank == nTargetRank)
		return false;
	switch(nOwnRank)
	{
	case 920:
	case 980:
	case 990:
		return nTargetRank <= 600;
	case 1000:
		return true;
	}
	return false;
}

bool CSyndicate::CanDo(int nOwnRank, int nTargetRank, int nType)
{
	switch(nType)
	{
	case 1:
		return CanAppoint(nOwnRank, nTargetRank);
	case 2:
		return CanDismiss(nOwnRank, nTargetRank);
	}
	return false;
}

int CSyndicate::AddDailyProfferLimited(OBJID idUser, int nData, int nType)
{
	if(nType != 4)
		return 0;
	int nCurr = GetDailyProffer(idUser, 4);
	int nLeft = 1000 - nCurr;
	if(nLeft - nData >= 0)
	{
		AddDailyProffer(idUser, nData, 4);
		return nData;
	}
	if(nCurr >= 1000)
		return 0;
	nData = (nLeft > 0) ? nLeft : 0;
	AddDailyProffer(idUser, nData, 4);
	return nData;
}

bool CSyndicate::AddDailyProffer(OBJID idUser, int nData, int nType)
{
	if(idUser == ID_NONE || nData <= 0)
		return false;
	DAILY_SET::iterator iter = m_setDailyProffer.find(idUser);
	if(iter != m_setDailyProffer.end())
	{
		if(nType == 4)
			iter->second += nData;
		return true;
	}
	m_setDailyProffer.insert(DAILY_SET::value_type(idUser, nData));
	return true;
}

int CSyndicate::GetDailyProffer(OBJID idUser, int nType)
{
	if(idUser == ID_NONE)
		return 0;
	DAILY_SET::iterator iter = m_setDailyProffer.find(idUser);
	if(iter != m_setDailyProffer.end() && nType == 4)
		return iter->second;
	return 0;
}

void CSyndicate::ClearDailyProffer()
{
	m_setDailyProffer.clear();
}

bool CSyndicate::InitTotemGroup()
{
	if(m_pTotemGroup)
		m_pTotemGroup->Release();
	m_pTotemGroup = CTotemGroup::CreateNew(m_idProcess);
	if(m_pTotemGroup)
		return m_pTotemGroup->Create(this);
	return false;
}

void CSyndicate::RemoveTotemOfUser(OBJID idUser)
{
	if(m_pTotemGroup)
		m_pTotemGroup->RemoveAllOfUser(idUser, true);
}

int CSyndicate::GetRankOfBattle(int nAmount)
{
	if(nAmount >= 28)
		return 10;
	if(nAmount >= 24)
		return 9;
	if(nAmount >= 21)
		return 8;
	if(nAmount >= 18)
		return 7;
	if(nAmount >= 15)
		return 6;
	if(nAmount >= 12)
		return 5;
	if(nAmount >= 9)
		return 4;
	if(nAmount >= 6)
		return 3;
	if(nAmount >= 3)
		return 2;
	return 1;
}

int CSyndicate::GetTotemSharePercent(int nRank)
{
	switch(nRank)
	{
	case 200:
		return 10;
	case 201:
		return 15;
	case 401: case 402: case 403: case 404: case 405: case 420: case 490:
		return 20;
	case 510: case 511: case 520: case 521: case 590:
		return 30;
	case 602: case 610: case 611: case 620: case 680: case 690:
		return 50;
	case 840: case 850:
		return 70;
	case 880: case 890:
		return 80;
	case 920: case 980: case 990:
		return 90;
	case 1000:
		return 100;
	}
	return 0;
}

DWORD CSyndicate::GetTotemShare(int nRank)
{
	CHECKF(m_pTotemGroup);
	DWORD dwBattle = m_pTotemGroup->GetBattleTotal();
	if(dwBattle == 0)
		return 0;
	int nPercent = GetTotemSharePercent(nRank);
	if(nPercent == 0)
		return 0;
	return dwBattle * nPercent / 100;
}

int CSyndicate::GetUserShare(OBJID idUser)
{
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->GetUserShare(idUser);
}

bool CSyndicate::OpenPole(int nTypeID)
{
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->OpenPole(nTypeID, true);
}

bool CSyndicate::OpenPoleByUser(CUser* pUser, int nTypeID)
{
	CHECKF(pUser);
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->OpenPoleByUser(pUser, nTypeID);
}

__int64 CSyndicate::GetTotemPole64()
{
	CHECKF(m_pData);
	return m_pData->GetInt64(SYNDATA_TOTEM_POLE);
}

bool CSyndicate::SetTotemPole64(__int64 i64Pole, bool bUpdate)
{
	CHECKF(m_pData);
	m_pData->SetInt64(SYNDATA_TOTEM_POLE, i64Pole);
	if(bUpdate)
		m_pData->Update();
	return true;
}

bool CSyndicate::Register(CUser* pUser, OBJID idEudemon)
{
	CHECKF(pUser);
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->Register(pUser, idEudemon);
}

bool CSyndicate::Unregister(CUser* pUser, OBJID idEudemon, bool bByOther)
{
	CHECKF(pUser);
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->Unregister(pUser, idEudemon, bByOther);
}

bool CSyndicate::OnEudemonChange(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->OnEudemonChange(pEudemon->QueryOwnerUser(), pEudemon);
}

bool CSyndicate::IsEudemonRegistered(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	CHECKF(m_pTotemGroup);
	return m_pTotemGroup->FindByEudemon(pEudemon) != NULL;
}

bool CSyndicate::CheckRegister(CUser* pUser, OBJID idEudemon, bool bQuery)
{
	CHECKF(pUser);
	CHECKF(m_pTotemGroup);
	CEudemon* pEud = pUser->QueryEudemonByID(idEudemon);
	CHECKF(pEud);
	return m_pTotemGroup->CheckRegister(pUser, pEud, bQuery);
}

bool CSyndicate::CheckRegister(CUser* pUser, CEudemon* pEudemon, bool bQuery)
{
	CHECKF(pUser);
	CHECKF(m_pTotemGroup);
	CHECKF(pEudemon);
	return m_pTotemGroup->CheckRegister(pUser, pEudemon, bQuery);
}

void CSyndicate::BattleAdd(CUser* pUser, int nTypeID, int nAdd)
{
	CHECK(pUser);
	CHECK(m_pTotemGroup);
	m_pTotemGroup->BattleAdd(pUser, nTypeID, nAdd);
}

void CSyndicate::ExpireTotemAdds()
{
	CHECK(m_pTotemGroup);
	m_pTotemGroup->ExpireAdds(true);
}

bool CSyndicate::CanHaveAssistant(int nRank)
{
	return nRank == 990 || nRank == 920 || nRank == 890 || nRank == 850 || nRank == 980 || nRank == 880 || nRank == 840;
}

bool CSyndicate::IsOfficialRank(int nRank)
{
	return nRank == 980 || nRank == 680 || nRank == 880 || nRank == 840;
}

bool CSyndicate::IsHenchmanRank(int nRank)
{
	return (nRank >= 401 && nRank <= 405) || nRank == 602;
}

bool CSyndicate::SendProfferSort(CUser* pReceive, int nType, BYTE nPage, bool bSnoop)
{
	CHECKF(pReceive && m_pSynProfferSortMgr);
	return m_pSynProfferSortMgr->SendSortList(pReceive, nType, nPage, bSnoop);
}

bool CSyndicate::RemoveProffer(OBJID idUser)
{
	CHECKF(m_pSynProfferSortMgr);
	return m_pSynProfferSortMgr->Remove(idUser);
}

void CSyndicate::ChangeMemberTitle(int nMemberTitle, bool bUpdate, bool bSend)
{
	CHECK(m_pData);
	if(nMemberTitle != m_pData->GetInt(SYNDATA_MEMBERTITLE))
	{
		m_pData->SetInt(SYNDATA_MEMBERTITLE, nMemberTitle);
		if(bUpdate)
			m_pData->Update();
		if(bSend)
		{
			for(int i = 0; i < m_setMember.GetAmount(); i++)
			{
				SYNMEMBER_INFO* pInfo = m_setMember.GetByIndex(i);
				if(pInfo)
				{
					CUser* pUser = UserManager()->GetUser(pInfo->idUser);
					if(pUser)
						pUser->QuerySynAttr()->SynchroInfo(false);
				}
			}
		}
	}
}
bool CSyndicate::SetLeader(OBJID idLeader, LPCTSTR szName, bool bUpdate)
{
	CHECKF(m_pData && idLeader != ID_NONE && szName != NULL);
	m_pData->SetInt(SYNDATA_LEADERID, idLeader);
	m_pData->SetStr(SYNDATA_LEADERNAME, szName, _MAX_NAMESIZE);
	if(bUpdate)
		m_pData->Update();
	return true;
}

void SYNMEMBER_INFO::Create(OBJID idUser, LPCTSTR szName, LPCTSTR szMate, int nRank, OBJID idAssistant, OBJID idMaster, int nLevel, DWORD dwEmployTime)
{
	this->idUser		= idUser;
	SafeCopy(this->szName, szName, _MAX_NAMESIZE);
	SafeCopy(this->szMate, szMate, _MAX_NAMESIZE);
	this->nRank			= nRank;
	this->idAssistant	= idAssistant;
	this->idMaster		= idMaster;
	this->dwEmployTime	= dwEmployTime;
	this->nLevel		= nLevel;
}

bool CSynMemberSet::Add(SYNMEMBER_INFO* pObj)
{
	CHECKF(pObj);
	m_setObj.push_back(pObj);

	ID_INDEX::iterator i = m_idIndex.find(pObj->idUser);
	ASSERT(i == m_idIndex.end());
	m_idIndex.insert(ID_INDEX::value_type(pObj->idUser, pObj));

	STR_INDEX::iterator j = m_strIndex.find(pObj->szName);
	ASSERT(j == m_strIndex.end());
	m_strIndex.insert(STR_INDEX::value_type(pObj->szName, pObj));
	return true;
}

void CSynMemberSet::Del(OBJID idUser)
{
	for(int i = 0; i < m_setObj.size(); i++)
	{
		SYNMEMBER_INFO* pObj = m_setObj[i];
		if(pObj && pObj->idUser == idUser)
		{
			m_setObj.erase(m_setObj.begin() + i);
			m_idIndex.erase(idUser);
			m_strIndex.erase(pObj->szName);
			return;
		}
	}
}

SYNMEMBER_INFO* CSynMemberSet::GetById(OBJID idUser)
{
	ID_INDEX::iterator i = m_idIndex.find(idUser);
	if(i != m_idIndex.end())
		return i->second;
	return NULL;
}

SYNMEMBER_INFO* CSynMemberSet::GetByName(LPCTSTR szName)
{
	STR_INDEX::iterator j = m_strIndex.find(szName);
	if(j != m_strIndex.end())
		return j->second;
	return NULL;
}

SYNMEMBER_INFO* CSynMemberSet::GetByIndex(int nIndex)
{
	CHECKF(nIndex >= 0 && nIndex < m_setObj.size());
	return m_setObj[nIndex];
}

void CSyndicate::SynchroMember(OBJID idUser)
{
	CUser* pUser = UserManager()->GetUser(idUser);
	if(pUser)
		pUser->QuerySynAttr()->SynchroInfo(false);
}

void CSyndicate::DistributeAtLoad(const std::vector<SYNMEMBER_LOAD>& setLoad)
{
	for(int i = 0; i < setLoad.size(); i++)
	{
		const SYNMEMBER_LOAD& info = setLoad[i];
		int nTotem = GetUserShare(info.idUser);
		__int64 i64Total = (__int64)info.nExploit + info.nMoney + info.nTrain + info.nEmoney + nTotem;
		int nTotal = (i64Total >= 0x7FFFFFFF) ? 0x7FFFFFFF : (int)i64Total;
		if(m_pSynPostDistribute)
			m_pSynPostDistribute->AddMember(info.idUser, info.idAssistant, info.idMaster, info.nRank, info.nExploit, info.nMoney, info.nTrain,
											nTotem, info.nFlower, info.nFlowerW, info.dwEmployTime, info.ucSex, info.nEmoney);
		if(m_pSynProfferSortMgr)
		{
			m_pSynProfferSortMgr->Update(1, info.idUser, nTotal);
			m_pSynProfferSortMgr->Update(2, info.idUser, info.nMoney);
			m_pSynProfferSortMgr->Update(3, info.idUser, info.nTrain);
			m_pSynProfferSortMgr->Update(4, info.idUser, info.nExploit);
			m_pSynProfferSortMgr->Update(5, info.idUser, nTotem);
			m_pSynProfferSortMgr->Update(6, info.idUser, info.nEmoney);
			if(info.ucSex == SEX_WOMAN)
			{
				m_pSynProfferSortMgr->Update(7, info.idUser, info.nFlower);
				m_pSynProfferSortMgr->Update(8, info.idUser, info.nFlowerW);
			}
		}
	}

	static const int setPostRank[] = { 890, 690, 590, 490 };
	for(int j = 0; j < sizeof(setPostRank)/sizeof(setPostRank[0]); j++)
	{
		if(GetPostMaxAmount(setPostRank[j]) <= 0)
		{
			int idx = GetPostIndex(setPostRank[j], 0);
			if(idx != -1)
				m_setPostLowest[idx] = -1;
		}
	}
	if(GetPostMaxAmount(850) <= 0)
	{
		for(int k = 1; k <= 7; k++)
		{
			int idx = GetPostIndex(850, k);
			if(idx != -1)
				m_setPostLowest[idx] = -1;
		}
	}
}

const int	POST_PRO_LOWEST_KEY[POST_PRO_LOWEST_SIZE]	= { 890, 690, 590, 490, 10850, 20850, 30850, 40850, 50850, 60850, 70850 };

int CSyndicate::GetPostIndex(int nRank, int nSub)
{
	int nKey = nSub*10000 + nRank;
	for(int i = 0; i < POST_PRO_LOWEST_SIZE; i++)
	{
		if(POST_PRO_LOWEST_KEY[i] == nKey)
			return i;
	}
	return -1;
}

void CSyndicate::SetPostLowest(OBJID idUser, int nRank, int nValue, int nSub)
{
	int nIndex = GetPostIndex(nRank, nSub);
	if(nIndex == -1)
		return;
	CHECK(nIndex < POST_PRO_LOWEST_SIZE);
	if(m_setPostLowest[nIndex] == 0 || nValue < m_setPostLowest[nIndex])
		m_setPostLowest[nIndex] = nValue;
}

void CSyndicate::SendPostLowest(CUser* pTarget)
{
	CHECK(pTarget);
	m_setPostLowest[POST_PRO_LOWEST_SIZE] = GetID();
	CMsgDataArray	msg;
	if(msg.Create(210, POST_PRO_LOWEST_SIZE+1, (long*)(char*)m_setPostLowest))
		pTarget->SendMsg(&msg);
}

int CSyndicate::GetHenchmanLimit(int nRank)
{
	CHECKF(m_pData);
	switch(m_pData->GetInt(SYNDATA_RANK))
	{
	case 1:
	case 2:
		return 1;
	case 3:
	case 4:
		return 2;
	case 5:
	case 6:
	case 7:
		return 3;
	case 8:
	case 9:
		return 4;
	case 10:
		return 5;
	}
	return 0;
}

bool CSyndicate::IsLeaderRank(int nRank)
{
	return nRank == 1000;
}

void CSyndicate::AddHenchman(OBJID idHench, int nLevel, LPCTSTR szName, OBJID idMaster)
{
	HENCHMAN_SET::iterator iter = m_setHenchman.find(idHench);
	if(iter != m_setHenchman.end())
		m_setHenchman.erase(iter);

	HENCHMAN_INFO	info;
	info.nLevel		= nLevel;
	info.idMaster	= idMaster;
	if(szName)
		SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	m_setHenchman.insert(HENCHMAN_SET::value_type(idHench, info));
}

void CSyndicate::DelHenchman(OBJID idHench)
{
	HENCHMAN_SET::iterator iter = m_setHenchman.find(idHench);
	if(iter != m_setHenchman.end())
		m_setHenchman.erase(iter);
}

bool CSyndicate::DismissHenchmenOf(OBJID idMaster, bool bSend)
{
	if(idMaster == ID_NONE)
		return false;

	bool	bDismiss	= false;
	int		nLoop		= 0;
	for(HENCHMAN_SET::iterator iter = m_setHenchman.begin(); iter != m_setHenchman.end(); )
	{
		DEAD_LOOP_BREAK(nLoop, 1000)
		HENCHMAN_SET::iterator iterCurr = iter++;
		if(iterCurr->second.idMaster == idMaster)
		{
			SYNMEMBER_INFO* pInfo = m_setMember.GetById(iterCurr->first);
			if(pInfo)
			{
				pInfo->idMaster	= ID_NONE;
				pInfo->nRank	= 200;
				SetOfficerRank(pInfo->idUser, 200);
			}
			if(bSend)
				SendSynAttr(iterCurr->first);
			m_setHenchman.erase(iterCurr);
			bDismiss = true;
		}
	}
	return bDismiss;
}

void CSyndicate::SendSynAttr(OBJID idUser)
{
	CUser* pHenchMan = UserManager()->GetUser(idUser);
	if(!pHenchMan)
		return;
	CSynAttr* pSynAttr = pHenchMan->QuerySynAttr();
	if(!pSynAttr)
		return;

	SynAttrInfoStruct	info;
	pSynAttr->GetInfo(&info);
	CMsgSynAttrInfo	msg;
	IF_OK(msg.Create(&info, this))
		pHenchMan->SendMsg(&msg);
	CMsgPlayer	msgPlayer;
	IF_OK(msgPlayer.Create(pHenchMan->QueryRole()))
		pHenchMan->BroadcastRoomMsg(&msgPlayer, true);
}
void CSyndicate::RebuildHenchmen()
{
	typedef std::map<OBJID, OBJID>	MASTER_SET;
	MASTER_SET	setMaster;
	OBJID		idLast	= ID_NONE;
	int nLoop = 0;
	for(HENCHMAN_SET::iterator iter = m_setHenchman.begin(); iter != m_setHenchman.end(); )
	{
		idLast	= iter->first;
		DEAD_LOOP_BREAK(nLoop, 1000)
		HENCHMAN_SET::iterator iterCurr = iter++;
		OBJID idMaster = iterCurr->second.idMaster;
		SYNMEMBER_INFO* pMaster = m_setMember.GetById(idMaster);
		if(pMaster && IsLeaderRank(pMaster->nRank))
		{
			SYNMEMBER_INFO* pHench = m_setMember.GetById(iterCurr->first);
			if(pHench)
			{
				switch(pMaster->nRank)
				{
				case 880:
					pHench->nRank = 401;
					SetOfficerRank(pHench->idUser, 401);
					break;
				case 890:
					pHench->nRank = 402;
					SetOfficerRank(pHench->idUser, 402);
					break;
				case 920:
					pHench->nRank = 403;
					SetOfficerRank(pHench->idUser, 403);
					break;
				case 980:
					pHench->nRank = 404;
					SetOfficerRank(pHench->idUser, 404);
					break;
				case 990:
					pHench->nRank = 405;
					SetOfficerRank(pHench->idUser, 405);
					break;
				case 1000:
					pHench->nRank = 602;
					SetOfficerRank(pHench->idUser, 602);
					break;
				}
			}
		}
		else
		{
			SYNMEMBER_INFO* pHench = m_setMember.GetById(iterCurr->first);
			if(pHench)
				pHench->idMaster = ID_NONE;
			m_setHenchman.erase(iterCurr);
			setMaster[idMaster] = idMaster;
		}
	}

	for(MASTER_SET::iterator it = setMaster.begin(); it != setMaster.end(); it++)
		ClearHenchmenMaster(idLast);
}

void CSyndicate::OnRankChanged(OBJID idUser, int nOldRank, int nNewRank)
{
	if(IsLeaderRank(nOldRank) && !IsLeaderRank(nNewRank) && DismissHenchmenOf(idUser, true))
	{
		ClearHenchmenMaster(idUser);
		CUser* pMaster = UserManager()->GetUser(idUser);
		if(pMaster)
		{
			CMsgPlayer	msgPlayer;
			IF_OK(msgPlayer.Create(pMaster->QueryRole()))
				pMaster->BroadcastRoomMsg(&msgPlayer, true);
		}
	}
	if(IsHenchmanRank(nOldRank) && !IsHenchmanRank(nNewRank))
	{
		DelHenchman(idUser);
		UpdateMemberMaster(idUser, ID_NONE);
	}
	if(nOldRank != nNewRank && IsLeaderRank(nOldRank) && IsLeaderRank(nNewRank))
		ReRankHenchmen(idUser, nNewRank, true);
}

void CSyndicate::ReRankHenchmen(OBJID idMaster, int nRank, bool bSend)
{
	int nAmount	= 0;
	int nMax	= GetHenchmanLimit(nRank);
	int nLoop	= 0;
	for(HENCHMAN_SET::iterator iter = m_setHenchman.begin(); iter != m_setHenchman.end(); )
	{
		DEAD_LOOP_BREAK(nLoop, 1000)
		HENCHMAN_SET::iterator iterCurr = iter++;
		if(iterCurr->second.idMaster != idMaster)
			continue;

		SYNMEMBER_INFO* pInfo = m_setMember.GetById(iterCurr->first);
		nAmount++;
		if(nAmount > nMax)
		{
			if(pInfo)
			{
				pInfo->idMaster	= ID_NONE;
				pInfo->nRank	= 200;
				SetOfficerRank(pInfo->idUser, 200);
			}
			UpdateMemberMaster(iterCurr->first, ID_NONE);
		}
		else if(pInfo)
		{
			switch(nRank)
			{
			case 880:
				pInfo->nRank = 401;
				SetOfficerRank(pInfo->idUser, 401);
				break;
			case 890:
				pInfo->nRank = 402;
				SetOfficerRank(pInfo->idUser, 402);
				break;
			case 920:
				pInfo->nRank = 403;
				SetOfficerRank(pInfo->idUser, 403);
				break;
			case 980:
				pInfo->nRank = 404;
				SetOfficerRank(pInfo->idUser, 404);
				break;
			case 990:
				pInfo->nRank = 405;
				SetOfficerRank(pInfo->idUser, 405);
				break;
			case 1000:
				pInfo->nRank = 602;
				SetOfficerRank(pInfo->idUser, 602);
				break;
			}
		}
		if(bSend)
			SendSynAttr(iterCurr->first);
		if(nAmount > nMax)
			m_setHenchman.erase(iterCurr);
	}
}

int CSyndicate::CountHenchmen(OBJID idMaster)
{
	int nAmount = 0;
	for(HENCHMAN_SET::iterator iter = m_setHenchman.begin(); iter != m_setHenchman.end(); iter++)
	{
		if(iter->second.idMaster == idMaster)
			nAmount++;
	}
	return nAmount;
}

void CSyndicate::SendHenchmanInfo(CUser* pUser, OBJID idMaster)
{
	CHECK(pUser);
	CMsgName	msgInfo;
	char	szMaster[32];
	sprintf(szMaster, "%u", idMaster);
	int		nAmount = CountHenchmen(idMaster);
	CHECK(msgInfo.Create(NAMEACT_QUERYHENCHMANINFO, szMaster, nAmount));

	SYNMEMBER_INFO* pMasterInfo = m_setMember.GetById(idMaster);
	if(pMasterInfo && pMasterInfo->idAssistant != ID_NONE)
	{
		OBJID idAssistant = pMasterInfo->idAssistant;
		SYNMEMBER_INFO* pAssistantInfo = m_setMember.GetById(idAssistant);
		if(pAssistantInfo)
		{
			char szAssistant[256];
			CUser* pAssistant = UserManager()->GetUser(idAssistant);
			if(pAssistant)
				sprintf(szAssistant, "%u %s %d", idAssistant, pAssistant->GetName(), pAssistant->GetLev());
			else
				sprintf(szAssistant, "%u %s %d", idAssistant, pAssistantInfo->szName, pAssistantInfo->nLevel);
			CHECK(msgInfo.AppendStr(szAssistant));
		}
	}

	for(HENCHMAN_SET::iterator iter = m_setHenchman.begin(); iter != m_setHenchman.end(); iter++)
	{
		if(iter->second.idMaster != idMaster)
			continue;
		char szMsg[256];
		CUser* pHench = UserManager()->GetUser(iter->first);
		if(pHench)
			sprintf(szMsg, "%u %s %d", iter->first, iter->second.szName, pHench->GetLev());
		else
			sprintf(szMsg, "%u %s %d", iter->first, iter->second.szName, iter->second.nLevel);
		CHECK(msgInfo.AppendStr(szMsg));
	}

	pUser->SendMsg(&msgInfo);
}

bool CSyndicate::IsSavedRank(int nRank)
{
	return nRank == 980 || nRank == 680 || nRank == 840 || nRank == 880 || nRank == 990 || nRank == 1000;
}

bool CSyndicate::SetRankIfChanged(int nNew, int nOld)
{
	if(nNew == nOld)
		return false;
	m_usLevelChange = (nNew <= nOld) ? 2 : 1;
	return true;
}

void CSyndicate::SendSynLevelInfo(CUser* pUser)
{
	CHECK(pUser);

	long arrData[3];
	arrData[0]	= m_usLevelChange;
	arrData[1]	= 0;
	arrData[2]	= 0;
	if(m_pTotemGroup)
	{
		arrData[1]	= m_pTotemGroup->CountOpenPoles(false);
		arrData[2]	= (m_pTotemGroup->GetOpenCount() != 0);
	}
	CMsgDataArray	msg;
	IF_OK(msg.Create( _DATAARRAY_SYN_TOTEM_INFO, 3, arrData))
		pUser->SendMsg(&msg);
}

void CSyndicate::SendRankInfo(CUser* pUser)
{
	CHECK(pUser);

	CMsgName	msgRank;
	IF_OK(msgRank.CreateHead( NAMEACT_SYN_RANK_INFO, this->GetInt(SYNDATA_RANK) ))
	{
		int setRank[] = { 990, 980, 890, 880, 850, 840, 690, 680, 590, 490 };
		for(int i = 0; i < 10; i++)
		{
			char szMsg[1024];
			sprintf(szMsg, "%u %d %d %d", GetID(), setRank[i], GetMemberAmountByRank(setRank[i]), GetPostMaxAmount(setRank[i]));
			msgRank.AppendStr(szMsg);
		}
		pUser->SendMsg(&msgRank);
	}
}

struct OFFICER_SORT_INFO
{
	int				bOnline;
	int				nRank;
	SYNMEMBER_INFO*	pInfo;
};
static bool OfficerSortCmp(const OFFICER_SORT_INFO& a, const OFFICER_SORT_INFO& b)
{
	return a.nRank > b.nRank;
}

static bool IsOfficerOfGroup(int nGroupRank, int nRank)
{
	switch(nGroupRank)
	{
	case 490:
		return nRank == 490;
	case 590:
		return nRank == 590;
	case 680:
	case 690:
		return nRank == 690 || nRank == 680 || nRank == 420;
	case 840:
	case 850:
		return nRank == 850 || nRank == 840 || nRank == 521 || nRank == 511;
	case 880:
	case 890:
		return nRank == 890 || nRank == 880 || nRank == 520 || nRank == 510 || nRank == 402 || nRank == 401;
	case 980:
	case 990:
		return nRank == 990 || nRank == 980 || nRank == 620 || nRank == 611 || nRank == 405 || nRank == 404;
	case 1000:
		return nRank == 1000 || nRank == 920 || nRank == 610 || nRank == 602 || nRank == 403;
	}
	return false;
}

void CSyndicate::SendOfficerList(CUser* pUser, int nRank, bool bFlag)
{
	if(!pUser)
		return;

	std::vector<OFFICER_SORT_INFO>	setOfficer;
	for(OFFICER_SET::iterator iter = m_setOfficer.begin(); iter != m_setOfficer.end(); iter++)
	{
		if(!IsOfficerOfGroup(nRank, iter->second))
			continue;
		OBJID idUser = iter->first;
		SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
		if(!pInfo)
			continue;
		OFFICER_SORT_INFO	info;
		info.bOnline	= (UserManager()->GetUser(idUser) != NULL);
		info.nRank		= pInfo->nRank;
		info.pInfo		= pInfo;
		setOfficer.push_back(info);
	}
	if(setOfficer.size())
		StlSort(setOfficer.begin(), setOfficer.end(), OfficerSortCmp);

	CMsgName	msg;
	int nMaxCount	= setOfficer.size();
	int nCount		= 0;
	for(int i = 0; i < setOfficer.size(); i++)
	{
		SYNMEMBER_INFO* pInfo = setOfficer[i].pInfo;
		if(!pInfo)
			continue;
		if(nCount == 0)
		{
			int nMsgType = bFlag ? 231 : 129;
			IF_NOT(msg.CreateHead(nMsgType, nMaxCount))
				return;
		}
		int nDonation = MapGroup(m_idProcess)->GetDonationSortMgr()->GetUserDonation(pInfo->idUser);
		char szMsg[1024];
		memset(szMsg, 0, sizeof(szMsg));
		sprintf(szMsg, "%u %s %d %d %u %s %u %u %d %d", GetID(), pInfo->szName, pInfo->nRank, setOfficer[i].bOnline, pInfo->idUser, pInfo->szMate,
				pInfo->idMaster, pInfo->idAssistant, pInfo->nLevel, nDonation);
		CHECK(msg.AppendStr(szMsg));
		if(++nCount == 15)
		{
			pUser->SendMsg(&msg);
			nCount = 0;
		}
	}
	if(nCount != 0)
		pUser->SendMsg(&msg);
}

bool CSyndicate::IsAboveMember(int nRank)
{
	return nRank > 201;
}

void CSyndicate::SetOfficerRank(OBJID idUser, int nRank)
{
	if(idUser == ID_NONE)
		return;
	OFFICER_SET::iterator iter = m_setOfficer.find(idUser);
	if(iter != m_setOfficer.end())
	{
		if(IsAboveMember(nRank))
			iter->second = nRank;
		else
			m_setOfficer.erase(iter);
		return;
	}
	if(IsAboveMember(nRank))
		m_setOfficer.insert(OFFICER_SET::value_type(idUser, nRank));
}

int CSyndicate::GetOfficerCount()
{
	return m_setOfficer.size();
}

int CSyndicate::GetProfferRank(int nType, OBJID idUser)
{
	if(m_pSynProfferSortMgr)
		return m_pSynProfferSortMgr->GetRank(nType, idUser);
	return 0;
}

int CSyndicate::GetCoachLimit()
{
	CHECKF(m_pData);
	switch(m_pData->GetInt(SYNDATA_RANK))
	{
	case 2:		return 1;
	case 3:		return 2;
	case 4:		return 3;
	case 5:		return 4;
	case 6:		return 5;
	case 7:		return 6;
	case 8:		return 7;
	case 9:		return 8;
	case 10:	return 9;
	}
	return 0;
}

int CSyndicate::GetCoachRoom()
{
	int nLimit = GetCoachLimit();
	if(nLimit == 0)
		return 0;
	int nAmount = 0;
	for(int i = 0; i < 9; i++)
	{
		if(GetInt((SYNDATA)(SYNDATA_COACH_USER0+i)))
			nAmount++;
	}
	return nLimit - nAmount;
}

void CSyndicate::AddCoach(CUser* pUser, bool bSend)
{
	CHECK(pUser);
	for(int i = 0; i < 9; i++)
	{
		if(GetInt((SYNDATA)(SYNDATA_COACH_USER0+i)) == 0)
		{
			SetInt((SYNDATA)(SYNDATA_COACH_USER0+i), pUser->GetID(), true);
			break;
		}
	}
	if(bSend)
	{
		char szBuf[1024];
		sprintf(szBuf, "%s", pUser->GetName());
		CMsgName	msg;
		IF_OK(msg.Create(NAMEACT_ADD_SYN_COACH_MEMBER, szBuf, this->GetID()))
			BroadcastLocalSynMsg(&msg, NULL);
	}
}

void CSyndicate::ClearCoaches(bool bSend)
{
	bool bClear = false;
	for(int i = 0; i < 9; i++)
	{
		if(GetInt((SYNDATA)(SYNDATA_COACH_USER0+i)))
		{
			SetInt((SYNDATA)(SYNDATA_COACH_USER0+i), 0);
			bClear = true;
		}
	}
	if(bClear && bSend)
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_CLR_SYN_COACH_MEMBERLIST, this->GetID()))
			BroadcastLocalSynMsg(&msg, NULL);
	}
}

void CSyndicate::SendCoachList(CUser* pUser)
{
	if(!pUser)
		return;
	int nAmount = 0;
	for(int i = 0; i < 9; i++)
	{
		if(GetInt((SYNDATA)(SYNDATA_COACH_USER0+i)))
			nAmount++;
	}
	CMsgName	msg;
	IF_NOT(msg.CreateHead(NAMEACT_QUERY_SYN_COACH_MEMBERLIST, nAmount))
		return;
	for(int j = 0; j < 9; j++)
	{
		OBJID idCoach = GetInt((SYNDATA)(SYNDATA_COACH_USER0+j));
		if(idCoach)
		{
			SYNMEMBER_INFO* pInfo = m_setMember.GetById(idCoach);
			if(pInfo)
			{
				IF_NOT(msg.AppendStr(pInfo->GetName()))
					return;
			}
		}
	}
	pUser->SendMsg(&msg);
}

bool CSyndicate::IsCoach(OBJID idUser)
{
	for(int i = 0; i < 9; i++)
	{
		if(GetInt((SYNDATA)(SYNDATA_COACH_USER0+i)) == idUser && idUser != ID_NONE)
			return true;
	}
	return false;
}

void CSyndicate::SetMemberMate(OBJID idUser, LPCTSTR szMate)
{
	if(idUser && szMate)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
		if(pInfo)
		{
			memset(pInfo->szMate, 0, sizeof(pInfo->szMate));
			SafeCopy(pInfo->szMate, szMate, _MAX_NAMESIZE);
		}
	}
}

void CSyndicate::ClrMemberMate(OBJID idUser)
{
	if(idUser)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetById(idUser);
		if(pInfo)
			memset(pInfo->szMate, 0, sizeof(pInfo->szMate));
	}
}

void CSyndicate::ClrMemberMateByName(LPCTSTR szName)
{
	if(szName)
	{
		SYNMEMBER_INFO* pInfo = m_setMember.GetByName(szName);
		if(pInfo)
			memset(pInfo->szMate, 0, sizeof(pInfo->szMate));
	}
}
