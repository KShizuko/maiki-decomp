#include "MsgEffect.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "Npc.h"
#include "Item.h"
#include "ItemData.h"
#include "ItemType.h"
#include "GameMap.h"
#include "BattleSystem.h"
#include "Magic.h"
#include "Talent.h"
#include "Team.h"
#include "Enemy.h"
#include "Bout.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "SynWarMgr.h"
#include "NewTrainMgr.h"
#include "BegTradeMgr.h"
#include "CounterMgr.h"
#include "VariableSet.h"
#include "OnlineEudemonMgr.h"
#include "LevExp.h"
#include "GameConfig.h"
#include "DynaSort.h"
#include "CombineRole.h"
#include "EudemonGradeDataSet.h"
#include "EudemonRbnTypeSet.h"
#include "EudemonFunc.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "EudemonOfficial.h"
#include "I_MDatabase.h"
#include "AutoPtr.h"
#include "MsgItem.h"
#include "MsgItemInfo.h"
#include "MsgEudemonInfo.h"
#include "MsgEudemonAttrib.h"
#include "MsgCallPetInfo.h"
#include "MsgUserAttrib.h"
#include "MsgAction.h"
#include "MsgTalk.h"
#include "UserData.h"
#include "UserPackage.h"
#include "TalentGainSet.h"
#include "TalentTypeSet.h"
#include "EudemonRbnRqrSet.h"
#include "TotemGroup.h"
#include "TutorDataSet.h"
#include "Tutor.h"
#include "MapManager.h"
#include "GameAction.h"
#include "MyArray.h"
#include "Analyst.h"
#include "MsgDataArray.h"
#include "MsgInteract.h"
#include "MsgAI_Player.h"
extern I_MemDb*	g_pMemDb;	extern IIntraMsg*	g_pMapGroupMsg;
extern int	GetServerMajorVersion();
int		GetSortGrade(int nStarLev, int nRank);

MYHEAP_IMPLEMENTATION(CEudemon,s_heap)

#include "MsgTrain.h"
WORD GetEudemonRebornLimit(OBJID idType)
{
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	CHECKF(pGradeData);
	return (WORD)pGradeData->GetInt(0x31);
}

void EudemonGrowNotice(CUser* pUser, EUDGROW_INFO* pInfo)
{
	CHECK(pInfo && pUser);

	int nOld = pInfo->nOldValue / 100;
	int nNew = pInfo->nNewValue / 100;
	if(nNew > nOld)
		CounterMgr()->EudemonStarUp(pInfo->dwType, nOld, nNew);

	CEudemon* pEudemon = pInfo->pEudemon;
	if(pEudemon && pInfo->nNewValue > pInfo->nOldValue && pEudemon->GetInt(EUD_BASE_OFFICIAL11) > 0)
	{
		int nGrade = GetSortGrade(nNew, DynaSortMgr()->GetEudRank(pInfo->idEudemon, pInfo->dwType, 40));
		if(nGrade > pEudemon->m_ucPart22)
		{
			pEudemon->m_ucPart22	= nGrade;
			CMsgEudemonAttrib	msg;
			if(msg.Create(pInfo->idEudemon, 58, nGrade, 1))
				pUser->SendMsg(&msg);
		}
	}
}

CEudemon::CEudemon()
{
	memset(m_nTalentBonus, 0, sizeof(m_nTalentBonus));
	memset(&m_infoChart, 0, sizeof(m_infoChart));
	SetObjType(OBJ_EUDEMON);

	m_linkEud.Init(this);
	m_bPart12		= false;
	m_pEudemonData	= NULL;
	m_pBaseData		= NULL;
	m_bPart23		= true;
	m_fRebornProgress		= 0;
	m_nPart24		= 0;
	m_nPart25		= 0;
	m_nPart26		= 0;
	m_nPart27		= 0;
	m_tFidelity.Startup(300);
	m_tIncLife.Startup(10);
	m_tSaveRecord.Startup(5400);
	m_tChksum.Startup(20);
	m_pTalent		= NULL;
	m_bPart28		= false;
	m_bPart17		= false;
	m_bPart29		= false;
	m_dwPart30		= 0;
	m_dwPart31		= 0;
	m_ucPart22		= 0;
}

CEudemon::~CEudemon()
{
	ASSERT(m_pItem);

	DEBUG_TRY
	if(m_tChksum.IsTimeOut())
	{
		DWORD dwChksum = CalcChksum();
		int nOld = GetInt(EUD_CHKSUM);
		if(nOld != (int)dwChksum)
		{
			::SysLogSave("eudemon_chksum", "Version:%u eudemon:%u chksum- error:%u correct:%u.", GetServerMajorVersion(), GetID(), nOld, dwChksum);
			SetInt(EUD_CHKSUM, dwChksum, false);
		}
	}
	if(m_pItem && m_pEudemonData)
		m_pEudemonData->Update();
	DEBUG_CATCH("~CEudemon::SaveInfo")

	MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Del(GetInt(EUD_CARD_ID));
	if(m_pOwner && m_pOwner->IsMounted() && m_pOwner->GetMountedEudemonID() == GetID())
		m_pOwner->Dismount(0);
	CallBack();

	IF_OK(m_pOwner)
	{
		if(m_pOwner->QueryCombineRole()->QueryMember(GetID()))	{
			m_pOwner->QueryCombineRole()->DelMember(GetID());

		CMsgItem	msg;
		if(msg.Create(GetItemID(), ITEMACT_DETACH_EUDEMON, ITEMPOSITION_NONE, 0))
			SendMsg(&msg);
		}
	}
	SAFE_RELEASE(m_pTalent);
}

int CEudemon::GetInt(int idx)
{
	if(idx >= EUD_BASE_ATK_MIN && idx < EUDDATA_OFFSET)
	{
		switch(idx)
		{
		case EUD_BASE_ATK_MIN:			return m_pBaseData->GetInt(ITEMTYPEDATA_ATTACK_MIN);
		case EUD_BASE_ATK_MAX:			return m_pBaseData->GetInt(ITEMTYPEDATA_ATTACK_MAX);
		case EUD_BASE_MAGIC_ATK_MIN:	return m_pBaseData->GetInt((ITEMTYPEDATA)17);
		case EUD_BASE_MAGIC_ATK_MAX:	return m_pBaseData->GetInt((ITEMTYPEDATA)29);
		case EUD_BASE_LIFE:				return m_pBaseData->GetInt(ITEMTYPEDATA_LIFE);
		case EUD_BASE_DEFENSE:			return m_pBaseData->GetInt(ITEMTYPEDATA_DEFENSE);
		case EUD_BASE_MAGIC_DEF:		return m_pBaseData->GetInt((ITEMTYPEDATA)30);
		case EUD_BASE_DODGE:			return m_pBaseData->GetInt((ITEMTYPEDATA)18);
		case EUD_BASE_ATK_SPEED:		return m_pBaseData->GetInt((ITEMTYPEDATA)32);
		case EUD_BASE_ABLE_MASK:		return m_pBaseData->GetInt((ITEMTYPEDATA)36);
		case EUD_BASE_OFFICIAL1:		return m_pBaseData->GetInt((ITEMTYPEDATA)39);
		case EUD_BASE_OFFICIAL2:		return m_pBaseData->GetInt((ITEMTYPEDATA)40);
		case EUD_BASE_OFFICIAL3:		return m_pBaseData->GetInt((ITEMTYPEDATA)41);
		case EUD_BASE_OFFICIAL4:		return m_pBaseData->GetInt((ITEMTYPEDATA)42);
		case EUD_BASE_OFFICIAL5:		return m_pBaseData->GetInt((ITEMTYPEDATA)43);
		case EUD_BASE_OFFICIAL6:		return m_pBaseData->GetInt((ITEMTYPEDATA)44);
		case EUD_BASE_OFFICIAL7:		return m_pBaseData->GetInt((ITEMTYPEDATA)45);
		case EUD_BASE_OFFICIAL8:		return m_pBaseData->GetInt((ITEMTYPEDATA)46);
		case EUD_BASE_OFFICIAL9:		return m_pBaseData->GetInt((ITEMTYPEDATA)47);
		case EUD_BASE_OFFICIAL10:		return m_pBaseData->GetInt((ITEMTYPEDATA)48);
		case EUD_BASE_OFFICIAL11:		return m_pBaseData->GetInt((ITEMTYPEDATA)49);
		case EUD_BASE_EXP_TYPE:			return m_pBaseData->GetInt((ITEMTYPEDATA)37);
		default:
			ASSERT(!"eudemon::getInt");
			return m_pBaseData->GetInt((ITEMTYPEDATA)idx);
		}
	}
	else if(idx > EUDDATA_OFFSET)
	{
		return m_pEudemonData->GetInt((EUDEMONDATA)(idx - EUDDATA_OFFSET));
	}
	ASSERT(!"eudemon::getInt");
	return 0;
}

LPCTSTR CEudemon::GetStr(int idx)
{
	if(idx == EUD_BASE_NAME)
		return m_pBaseData->GetStr(ITEMTYPEDATA_NAME);
	else if(idx > EUDDATA_OFFSET)
		return m_pEudemonData->GetStr((EUDEMONDATA)(idx - EUDDATA_OFFSET));
	ASSERT(!"eudemon::getStr");
	return NULL;
}

void CEudemon::SetInt(int idx, int nData, bool bUpdate )
{
	if(idx > EUDDATA_OFFSET)
	{
		m_pEudemonData->SetInt(idx - EUDDATA_OFFSET, nData);
		if(bUpdate)
			m_pEudemonData->Update();
		return;
	}
	ASSERT(!"eudemon::setInt");
}

__int64 CEudemon::GetInt64(int idx)
{
	CHECKF(idx > EUDDATA_OFFSET);
	return m_pEudemonData->GetInt64((EUDEMONDATA)(idx - EUDDATA_OFFSET));
}

void CEudemon::SetInt64(int idx, __int64 i64Data, bool bUpdate )
{
	CHECK(idx > EUDDATA_OFFSET);
	m_pEudemonData->SetInt64((EUDEMONDATA)(idx - EUDDATA_OFFSET), i64Data);
	if(bUpdate)
		m_pEudemonData->Update();
}

void CEudemon::SetGrowInt(int idx, int nData, bool bUpdate )
{
	OBJID idType = GetItemType();
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	CEudemonRbnTypeData* pRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
	char szStack[1024];
	int nMax = 0;
	switch(idx)
	{
	case EUD_LIFE_GROW_RATE:
		{
			bool bReborn = pRbnTypeData->GetInt(1) > 0;
			nMax = pGradeData->GetInt(5);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "LIFE_GROW_RATE id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_PHYATK_GROW_RATE_MAX:
		{
			bool bReborn = pRbnTypeData->GetInt(2) > 0;
			nMax = pGradeData->GetInt(0x11);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "PHYATK_GROW_RATE_MAX id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_PHYATK_GROW_RATE:
		{
			bool bReborn = pRbnTypeData->GetInt(2) > 0;
			nMax = pGradeData->GetInt(0x0B);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "PHYATK_GROW_RATE id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_PHYDEF_GROW_RATE:
		{
			bool bReborn = pRbnTypeData->GetInt(3) > 0;
			nMax = pGradeData->GetInt(0x17);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "PHYDEF_GROW_RATE id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_MAGICATK_GROW_RATE_MAX:
		{
			bool bReborn = pRbnTypeData->GetInt(4) > 0;
			nMax = pGradeData->GetInt(0x23);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "MAGICATK_GROW_RATE_MAX id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_MAGICATK_GROW_RATE:
		{
			bool bReborn = pRbnTypeData->GetInt(4) > 0;
			nMax = pGradeData->GetInt(0x1D);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "MAGICATK_GROW_RATE id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	case EUD_MAGICDEF_GROW_RATE:
		{
			bool bReborn = pRbnTypeData->GetInt(5) > 0;
			nMax = pGradeData->GetInt(0x29);
			if(!bReborn && nData > nMax)
			{
				::SysLogSave("error_eudemon_set", "MAGICATK_GROW_RATE id:%u type:%u nData:%d B:%d %s", GetID(), idType, nData, nMax, ::DumpCallStack(6, szStack, NULL));
				nData = ::MulDiv(nMax, 100, 100);
			}
		}
		break;
	}
	SetInt(idx, nData, bUpdate);
}

void CEudemon::RepairGrow()
{
	OBJID idType = GetItemType();
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	CEudemonRbnTypeData* pRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
	CHECK(pGradeData && pRbnTypeData);

	EUDEMON_ATTR_INFO info;
	memset(&info, 0, sizeof(info));
	FillAttrInfo(&info);

	bool bReborn = pRbnTypeData->GetInt(1) > 0;
	int nMax = pGradeData->GetInt(5);
	if(!bReborn && info.nLifeGrowRate > nMax)
	{
		int nNew = ::MulDiv(nMax, 100, 100);
		SetInt(EUD_LIFE_GROW_RATE, nNew, false);
		::SysLogSave("eudemon_repair", "id:%u type:%u LifeGrow:%d ---> %d.", GetID(), idType, info.nLifeGrowRate, nNew);
	}
	if(pRbnTypeData->GetInt(2) <= 0)
	{
		nMax = pGradeData->GetInt(0x11);
		if(info.nPhyAtkGrowRateMax > nMax)
		{
			int nNew = ::MulDiv(nMax, 100, 100);
			SetInt(EUD_PHYATK_GROW_RATE_MAX, nNew, false);
			::SysLogSave("eudemon_repair", "id:%u type:%u PhyAtkMaxGrow:%d ---> %d.", GetID(), idType, info.nPhyAtkGrowRateMax, nNew);
		}
		nMax = pGradeData->GetInt(0x0B);
		if(info.nPhyAtkGrowRate > nMax)
		{
			int nNew = ::MulDiv(nMax, 100, 100);
			SetInt(EUD_PHYATK_GROW_RATE, nNew, false);
			::SysLogSave("eudemon_repair", "id:%u type:%u PhyAtkMinGrow:%d ---> %d.", GetID(), idType, info.nPhyAtkGrowRate, nNew);
		}
	}
	bReborn = pRbnTypeData->GetInt(3) > 0;
	nMax = pGradeData->GetInt(0x17);
	if(!bReborn && info.nPhyDefGrowRate > nMax)
	{
		int nNew = ::MulDiv(nMax, 100, 100);
		SetInt(EUD_PHYDEF_GROW_RATE, nNew, false);
		::SysLogSave("eudemon_repair", "id:%u type:%u PhyAtkMinGrow:%d ---> %d.", GetID(), idType, info.nPhyDefGrowRate, nNew);
	}
	if(pRbnTypeData->GetInt(4) <= 0)
	{
		nMax = pGradeData->GetInt(0x23);
		if(info.nMgcAtkGrowRateMax > nMax)
		{
			int nNew = ::MulDiv(nMax, 100, 100);
			SetInt(EUD_MAGICATK_GROW_RATE_MAX, nNew, false);
			::SysLogSave("eudemon_repair", "id:%u type:%u MgcAtkMaxGrow:%d ---> %d.", GetID(), idType, info.nMgcAtkGrowRateMax, nNew);
		}
		nMax = pGradeData->GetInt(0x1D);
		if(info.nMgcAtkGrowRate > nMax)
		{
			int nNew = ::MulDiv(nMax, 100, 100);
			SetInt(EUD_MAGICATK_GROW_RATE, nNew, false);
			::SysLogSave("eudemon_repair", "id:%u type:%u MgcAtkMinGrow:%d ---> %d.", GetID(), idType, info.nMgcAtkGrowRate, nNew);
		}
	}
	bReborn = pRbnTypeData->GetInt(5) > 0;
	nMax = pGradeData->GetInt(0x29);
	if(!bReborn && info.nMgcDefGrowRate > nMax)
	{
		int nNew = ::MulDiv(nMax, 100, 100);
		SetInt(EUD_MAGICDEF_GROW_RATE, nNew, false);
		::SysLogSave("eudemon_repair", "id:%u type:%u MgcDefGrow:%d ---> %d.", GetID(), idType, info.nMgcDefGrowRate, nNew);
	}
}

bool CEudemon::CheckGrow(OBJID idType, EUDEMON_ATTR_INFO* pInfo, int nArg)
{
	CHECKF(pInfo);
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	CEudemonRbnTypeData* pRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
	CHECKF(pGradeData && pRbnTypeData);

	bool bOk = true;
	if(pRbnTypeData->GetInt(1) <= 0 && pInfo->nLifeGrowRate > pGradeData->GetInt(5))
	{
		LOGDUMP("life grow:%d B:%d\n", pInfo->nLifeGrowRate, pGradeData->GetInt(5));
		bOk = false;
	}
	if(pRbnTypeData->GetInt(2) <= 0 && (pInfo->nPhyAtkGrowRateMax > pGradeData->GetInt(0x11) || pInfo->nPhyAtkGrowRate > pGradeData->GetInt(0x0B)))
	{
		LOGDUMP("PhyAtkMax grow:%d B:%d\n", pInfo->nPhyAtkGrowRateMax, pGradeData->GetInt(0x11));
		LOGDUMP("PhyAtkMin grow:%d B:%d\n", pInfo->nPhyAtkGrowRate, pGradeData->GetInt(0x0B));
		bOk = false;
	}
	if(pRbnTypeData->GetInt(3) <= 0 && pInfo->nPhyDefGrowRate > pGradeData->GetInt(0x17))
	{
		LOGDUMP("PhyDef grow:%d B:%d\n", pInfo->nPhyDefGrowRate, pGradeData->GetInt(0x17));
		bOk = false;
	}
	if(pRbnTypeData->GetInt(4) <= 0 && (pInfo->nMgcAtkGrowRateMax > pGradeData->GetInt(0x23) || pInfo->nMgcAtkGrowRate > pGradeData->GetInt(0x1D)))
	{
		LOGDUMP("MgcAtkMax grow:%d B:%d\n", pInfo->nMgcAtkGrowRateMax, pGradeData->GetInt(0x23));
		LOGDUMP("MgcAtkMin grow:%d B:%d\n", pInfo->nMgcAtkGrowRate, pGradeData->GetInt(0x1D));
		bOk = false;
	}
	if(pRbnTypeData->GetInt(5) <= 0 && pInfo->nMgcDefGrowRate > pGradeData->GetInt(0x29))
	{
		LOGDUMP("MgcDef grow:%d B:%d\n", pInfo->nMgcDefGrowRate, pGradeData->GetInt(0x29));
		bOk = false;
	}
	return bOk;
}

static LPCTSTR GetEudemonLogFile(CEudemon* pEudemon)
{
	if(!pEudemon->IsRebornOrEvolved())
		return "gmlog/error_eudemon_raw.log";
	if(pEudemon->GetInt(EUD_REBORN_TIMES) == 0)
		return "gmlog/error_eudemon_evolve.log";
	return "gmlog/error_eudemon.log";
}

static bool LogGrow(CEudemon* pEudemon, EUDEMON_ATTR_INFO* pInfo)
{
	CHECKF(pEudemon && pInfo);
	::SysLogSave("error_eudemon_main", "======");
	::SysLogSave("error_eudemon_main", "id:%u type:%u", pEudemon->GetID(), pEudemon->GetItemType());
	::SysLogSave("error_eudemon_main", "grow:%u %u %u %u %u %u %u", pInfo->nLifeGrowRate, pInfo->nPhyAtkGrowRateMax, pInfo->nPhyAtkGrowRate, pInfo->nPhyDefGrowRate, pInfo->nMgcAtkGrowRateMax, pInfo->nMgcAtkGrowRate, pInfo->nMgcDefGrowRate);
	::SysLogSave("error_eudemon_main", "init:%u %u %u %u %u %u %u %u", pInfo->nInitPhyAtkMin, pInfo->nInitPhyAtkMax, pInfo->nInitMgcAtkMin, pInfo->nInitMgcAtkMax, pInfo->nInitDef, pInfo->nInitMgcDef, pInfo->nInitLife, pInfo->nLuck);
	return true;
}
bool CEudemon::Create(PROCESS_ID idProcess, CUser* pOwner, CItem* pItem, int nMode )
{
	m_pBaseData = ItemType()->QueryItemType(pItem->GetInt(ITEMDATA_TYPE));
	CHECKF(m_pBaseData);
	m_idProcess		= idProcess;
	m_pEudemonData	= pItem->QueryEudemonData();

	CNpcType* pType = MonsterType()->GetObj(pItem->GetInt(ITEMDATA_MONSTERTYPE));
	CHECKF(pType);

	if(!pOwner->GetMap())
		return false;

	ST_CREATENEWNPC	info;
	memset(&info, 0, sizeof(ST_CREATENEWNPC));
	info.id				= m_pEudemonData->GetID();
	info.usAction		= 1;
	info.usType			= pItem->GetInt(ITEMDATA_MONSTERTYPE);
	info.ucOwnerType	= 1;
	info.idOwner		= pOwner->GetID();
	info.idMap			= pOwner->GetMapID();
	info.usPosX			= pOwner->GetPosX();
	info.usPosY			= pOwner->GetPosY();
	info.idData			= pType->GetInt(NPCTYPEDATA_AITYPE);
	info.nData			= 0;

	DWORD dwChksum = CalcChksum();
	if(dwChksum != GetInt(EUD_CHKSUM))
	{
		::SysLogSave("eudemonchksum", "userid[%u] eudemon_id[%u] [%u] checksum failed.", pOwner->GetID(), m_pEudemonData->GetID(), (info.id + 1) ^ dwChksum);
		return false;
	}

	if(!CMonster::Create(idProcess, pType, &info, pOwner, pItem->GetID()))
		return false;

	RoleManager()->QuerySet()->DelObj(GetID());
	RoleManager()->QuerySet()->AddObj(QueryRole());

	m_pItem	= pItem;

	OBJID idSyn = GetInt(EUD_SYNDICATE_ID);
	if(idSyn != ID_NONE)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		if(pSyn)
		{
			if(!pSyn->IsEudemonRegistered(this))
			{
				pSyn->Unregister(pOwner, GetID(), true);
				SetSyndicateID(ID_NONE, true, true);
			}
		}
		else
			SetSyndicateID(ID_NONE, true, true);
	}

	SendFeedTimes();

	OBJID idType	= GetItemType();
	OBJID idRcdType	= GetInt(EUD_MAGIC_DEFENCE);
	if(idRcdType != ID_NONE && idType % 1000 - idType % 10 != idRcdType % 1000 - idRcdType % 10)
		::SysLogSave("error_eudemon_m.log", "eudemon type mismatch. user[%s] id[%u] eudemon_id[%u] idType[%u] idRcdType[%u]", m_pOwner->GetName(), m_pOwner->GetID(), GetID(), idType, idRcdType);

	EUDEMON_ATTR_INFO	infoGrow;
	memset(&infoGrow, 0, sizeof(EUDEMON_ATTR_INFO));
	FillAttrInfo(&infoGrow);
	if(!CheckGrow(idType, &infoGrow, 0))
	{
		LogGrow(this, &infoGrow);
		RepairGrow();
	}

	int nStarLev = CalcStarLev(0, false);
	if(nStarLev != GetInt(EUD_STAR_LEV))
		SetInt(EUD_STAR_LEV, nStarLev, false);
	if(nStarLev >= 11000)
	{
		::MyLogSave(GetEudemonLogFile(this), "eud_create user[%s] id[%u] eudemon_id[%u] star_lev[%u]", m_pOwner->GetName(), m_pOwner->GetID(), GetID(), nStarLev);
		SetRelationBits(4, false);
	}

	CMsgAction	msg;
	if(msg.Create(GetID(), 0, 0, 0, 210, GetItemID()))
		pOwner->SendMsg(&msg);

	if(IsRebornOrEvolved())
		DynaSortMgr()->UpdateEudemon(this);

	m_pTalent = new CTalent;
	if(m_pTalent)
		m_pTalent->Create(idProcess, m_pOwner, this);

	CSyndicate* pOwnerSyn = m_pOwner->GetSyndicate();
	if(pOwnerSyn)
		pOwnerSyn->CheckRegister(m_pOwner, this, false);

	OBJID idCard = GetInt(EUD_CARD_ID);
	if(idCard != ID_NONE)
		MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Add(idCard, GetID(), GetItemID());

	CHECKF(m_pMagic == NULL);
	m_pMagic = CMagic::CreateNew(idProcess, QueryRole());
	CHECKF(m_pMagic);
	if(nMode == 1)
	{
		IRecordset* pRes = g_pMemDb->GetRecordset(GetID(), 1000);
		CAutoPtr<IRecordset>	pAutoRes(pRes);
		if(!m_pMagic->CreateAll(pRes))
			return false;
	}
	else
	{
		if(!m_pMagic->CreateAll())
			return false;
	}

	m_ucPart22 = GetSortGrade(GetStarLevel(), DynaSortMgr()->GetEudRank(GetID(), GetItemType(), 40));
	return true;
}

static int RandDelta(int nA, int nB, bool bBrood, bool bRbnLimit)
{
	int nDelta = nB - nA;
	CHECKF(nDelta >= 0);
	int nRange = nDelta;
	if(bRbnLimit)
		nRange = nDelta * 55 / 100;
	int nData = (int)(RandomDeviationGet(nRange) + 0.5) + nA;
	if(nData < 0)
		nData = 0;
	if(bBrood)
	{
		if(bRbnLimit)
			return nDelta * 40 / 100 + nA;
		if(nData < nA)
			nData = nA;
	}
	return nData;
}

static bool RandEudemonAttr(EUDEMON_ATTR_INFO* pInfo, bool bBrood, CEudemonGradeData* pGradeData, CEudemonRbnTypeData* pEudemonRbnTypeData)
{
	CHECKF(pGradeData && pEudemonRbnTypeData);

	int nA		= pGradeData->GetInt(4);
	int nB		= pGradeData->GetInt(5);
	bool bRbn	= pEudemonRbnTypeData->GetInt(1) > 0;
	CHECKF(nB >= nA);
	int nGrow = RandDelta(nA, nB, bBrood, bRbn);
	if(nGrow == 0)
		nGrow = 2500;
	pInfo->nLifeGrowRate = nGrow;

	int nMaxB	= pGradeData->GetInt(17);
	int nMaxA	= pGradeData->GetInt(16);
	int nMinB	= pGradeData->GetInt(11);
	int nMinA	= pGradeData->GetInt(10);
	CHECKF(nMaxB >= nMaxA && nMinB >= nMinA);
	bRbn = pEudemonRbnTypeData->GetInt(2) > 0;
	int nMax = RandDelta(nMaxA, nMaxB, bBrood, bRbn);
	int nMin = RandDelta(nMinA, nMinB, bBrood, bRbn);
	nMin = __min(nMin, nMax);
	pInfo->nPhyAtkGrowRate = nMin;
	pInfo->nPhyAtkGrowRateMax = nMax;

	nB		= pGradeData->GetInt(23);
	nA		= pGradeData->GetInt(22);
	bRbn	= pEudemonRbnTypeData->GetInt(3) > 0;
	CHECKF(nB >= nA);
	pInfo->nPhyDefGrowRate = RandDelta(nA, nB, bBrood, bRbn);

	nMaxB	= pGradeData->GetInt(35);
	nMaxA	= pGradeData->GetInt(34);
	nMinB	= pGradeData->GetInt(29);
	nMinA	= pGradeData->GetInt(28);
	bRbn	= pEudemonRbnTypeData->GetInt(4) > 0;
	CHECKF(nMaxB >= nMaxA && nMinB >= nMinA);
	nMax = RandDelta(nMaxA, nMaxB, bBrood, bRbn);
	nMin = RandDelta(nMinA, nMinB, bBrood, bRbn);
	nMin = __min(nMin, nMax);
	pInfo->nMgcAtkGrowRate = nMin;
	pInfo->nMgcAtkGrowRateMax = nMax;

	nB		= pGradeData->GetInt(41);
	nA		= pGradeData->GetInt(40);
	bRbn	= pEudemonRbnTypeData->GetInt(5) > 0;
	CHECKF(nB >= nA);
	pInfo->nMgcDefGrowRate = RandDelta(nA, nB, bBrood, bRbn);

	int nDeltaInitial = pGradeData->GetInt(2) - pGradeData->GetInt(1);
	IF_NOT(nDeltaInitial >= 0)
		return false;
	int nRand = (int)(RandomDeviationGet(nDeltaInitial) + 0.5);
	if(nRand < 0)
		nRand /= 10;
	DWORD dwData = __max(0, pGradeData->GetInt(1) + nRand);
	if(bBrood)
		dwData = __max(pGradeData->GetInt(1), dwData);
	if(dwData == 0)
		dwData = 20;
	pInfo->nInitLife = dwData;

	int nDeltaInitialMax = pGradeData->GetInt(14) - pGradeData->GetInt(13);
	int nDeltaInitialMin = pGradeData->GetInt(8) - pGradeData->GetInt(7);
	IF_NOT(nDeltaInitialMax >= 0 && nDeltaInitialMin >= 0)
		return false;
	int nRandMax = (int)(RandomDeviationGet(nDeltaInitialMax) + 0.5);
	if(nRandMax < 0)
		nRandMax /= 10;
	int nRandMin = (int)(RandomDeviationGet(nDeltaInitialMin) + 0.5);
	if(nRandMin < 0)
		nRandMin /= 10;
	DWORD dwMax = __max(0, pGradeData->GetInt(13) + nRandMax);
	DWORD dwMin = __max(0, pGradeData->GetInt(7) + nRandMin);
	if(bBrood)
	{
		dwMax = __max(pGradeData->GetInt(13), dwMax);
		dwMin = __max(pGradeData->GetInt(7), dwMin);
	}
	dwMin = __min(dwMin, dwMax);
	pInfo->nInitPhyAtkMin = dwMin;
	pInfo->nInitPhyAtkMax = dwMax;

	nDeltaInitialMax = pGradeData->GetInt(32) - pGradeData->GetInt(31);
	nDeltaInitialMin = pGradeData->GetInt(26) - pGradeData->GetInt(25);
	IF_NOT(nDeltaInitialMax >= 0 && nDeltaInitialMin >= 0)
		return false;
	nRandMax = (int)(RandomDeviationGet(nDeltaInitialMax) + 0.5);
	if(nRandMax < 0)
		nRandMax /= 10;
	nRandMin = (int)(RandomDeviationGet(nDeltaInitialMin) + 0.5);
	if(nRandMin < 0)
		nRandMin /= 10;
	dwMax = __max(0, pGradeData->GetInt(31) + nRandMax);
	dwMin = __max(0, pGradeData->GetInt(25) + nRandMin);
	if(bBrood)
	{
		dwMax = __max(pGradeData->GetInt(31), dwMax);
		dwMin = __max(pGradeData->GetInt(25), dwMin);
	}
	dwMin = __min(dwMin, dwMax);
	pInfo->nInitMgcAtkMin = dwMin;
	pInfo->nInitMgcAtkMax = dwMax;

	nDeltaInitial = pGradeData->GetInt(20) - pGradeData->GetInt(19);
	IF_NOT(nDeltaInitial >= 0)
		return false;
	nRand = (int)(RandomDeviationGet(nDeltaInitial) + 0.5);
	if(nRand < 0)
		nRand /= 10;
	DWORD dwDef = __max(0, pGradeData->GetInt(19) + nRand);
	if(bBrood)
		dwDef = __max(pGradeData->GetInt(19), dwDef);

	nDeltaInitial = pGradeData->GetInt(38) - pGradeData->GetInt(37);
	IF_NOT(nDeltaInitial >= 0)
		return false;
	nRand = (int)(RandomDeviationGet(nDeltaInitial) + 0.5);
	if(nRand < 0)
		nRand /= 10;
	DWORD dwMagicDef = __max(0, pGradeData->GetInt(37) + nRand);
	if(bBrood)
		dwMagicDef = __max(pGradeData->GetInt(37), dwMagicDef);
	pInfo->nInitDef = dwDef;
	pInfo->nInitMgcDef = dwMagicDef;

	nDeltaInitial = pGradeData->GetInt(44) - pGradeData->GetInt(43);
	IF_NOT(nDeltaInitial >= 0)
		return false;
	nRand = (int)(RandomDeviationGet(nDeltaInitial) + 0.5);
	if(nRand < 0)
		nRand /= 3;
	DWORD dwLuck = __max(0, pGradeData->GetInt(43) + nRand);
	if(bBrood)
		dwLuck = __max(pGradeData->GetInt(43), dwLuck);
	pInfo->nLuck = dwLuck;
	return true;
}

bool CEudemon::Hatch(CUser* pUser, CItem* pItem, bool bSendMsg)
{
	CHECKF(pItem->IsEudemonEgg());

	OBJID idEudType = pItem->GetInt(ITEMDATA_TYPE) % 10000 + 1070000;
	CItemTypeData* pTypeData = ItemType()->QueryItemType(idEudType);
	CHECKF(pTypeData);

	CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(idEudType);
	if(!pEudemonRbnTypeData)
	{
		::DataLogSave("Hatching: cq_eudemon_rbn_type type[%u] not found.", idEudType);
		return false;
	}
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idEudType);
	if(!pGradeData)
	{
		::DataLogSave("Hatching: type [%u] not found in cq_grade", idEudType);
		return false;
	}

	CEudemonData* pData = pItem->QueryEudemonData();
	CHECKF(pData);

	pData->SetStr(EUDEMONDATA_NAME, pTypeData->GetStr(ITEMTYPEDATA_NAME), _MAX_NAMESIZE);
	pItem->ChangeType(idEudType);

	bool bBrood = false;
	if(pUser && pUser->QueryUserData()->GetBroodTimes() >= 300)
	{
		bBrood = true;
		pUser->QueryUserData()->SetBroodTimes(0, false);
	}

	EUDEMON_ATTR_INFO	info;
	memset(&info, 0, sizeof(EUDEMON_ATTR_INFO));
	RandEudemonAttr(&info, bBrood, pGradeData, pEudemonRbnTypeData);
	int nStarLev = CalcEudemonScore((idEudType % 1000) / 10, &info, 0, 0, 0, pGradeData, pEudemonRbnTypeData, NULL);
	if(nStarLev > 3000)
		::MyLogSave("gmlog/error_eudemon.log", "eud_hatch user[%s] user_id[%u] eudemon_id[%u] star_lev[%u]", pUser->GetName(), pUser->GetID(), pItem->GetID(), nStarLev);

	pData->SetInt(EUDEMONDATA_LIFE_GROW_RATE,			info.nLifeGrowRate);
	pData->SetInt(EUDEMONDATA_PHYATK_GROW_RATE_MAX,		info.nPhyAtkGrowRateMax);
	pData->SetInt(EUDEMONDATA_PHYATK_GROW_RATE,			info.nPhyAtkGrowRate);
	pData->SetInt(EUDEMONDATA_PHYDEF_GROW_RATE,			info.nPhyDefGrowRate);
	pData->SetInt(EUDEMONDATA_MAGICATK_GROW_RATE_MAX,	info.nMgcAtkGrowRateMax);
	pData->SetInt(EUDEMONDATA_MAGICATK_GROW_RATE,		info.nMgcAtkGrowRate);
	pData->SetInt(EUDEMONDATA_MAGICDEF_GROW_RATE,		info.nMgcDefGrowRate);
	pData->SetInt(EUDEMONDATA_INITIAL_LIFE,				info.nInitLife);
	pData->SetInt(EUDEMONDATA_INITIAL_PHY,				info.nInitPhyAtkMin * 100 + info.nInitPhyAtkMax);
	pData->SetInt(EUDEMONDATA_INITIAL_MAGIC,			info.nInitMgcAtkMin * 100 + info.nInitMgcAtkMax);
	pData->SetInt(EUDEMONDATA_INITIAL_DEF,				info.nInitDef * 100 + info.nInitMgcDef);
	pData->SetInt(EUDEMONDATA_LUCK,						info.nLuck);
	pData->SetInt(EUDEMONDATA_MAGIC_DEFENCE,			idEudType);
	if(pUser)
		pData->SetStr(EUDEMONDATA_ORI_OWNER_NAME, pUser->GetName(), _MAX_NAMESIZE);
	else
		pData->SetStr(EUDEMONDATA_ORI_OWNER_NAME, "SYSTEM", _MAX_NAMESIZE);
	pData->SetInt(EUDEMONDATA_LEVEL, 1);
	pData->SetInt(EUDEMONDATA_DAMAGE_TYPE, ::RandGet(4) + 1);
	pData->SetInt(EUDEMONDATA_FIDELITY, 10000);
	pData->SetInt(EUDEMONDATA_LIFE, pData->GetInt(EUDEMONDATA_INITIAL_LIFE));

	int nHole = -1;
	RollTalentHole(&nHole, 0, idEudType, 0);
	if(nHole != -1)
		OpenTalentHole(&nHole, pUser, pItem);

	if(pData->GetInt(EUDEMONDATA_TALENT1) == 255)
	{
		TALENTGAIN_INFO infoGain;	infoGain.nKind = infoGain.idTalent = infoGain.nPart32 = -1;
		RollTalentGain(&infoGain, idEudType, pData->GetInt(EUDEMONDATA_DAMAGE_TYPE));
		if(infoGain.idTalent != -1)
			GainTalent(&infoGain, pUser, pItem);
	}

	pItem->SetInt(ITEMDATA_AVAILABLETIME, 0, false);
	pItem->SaveInfo();

	if(pUser)
	{
		if(bSendMsg)
			pUser->SendSysMsg("Eudemon %s has hatched.", pItem->GetStr(ITEMDATA_NAME));
		CMsgItem	msg;
		if(msg.Create(pItem->GetID(), 42, 0xFF, 0))
			pUser->SendMsg(&msg);
	}
	return true;
}

int CalcGrowGrade(int nGrow1, int nGrow2, int nGrow3)
{
	int nGrow = (nGrow1 + nGrow2 + nGrow3) / 3;
	if(nGrow < 100)
		return 0;
	if(nGrow < 120)
		return 1;
	if(nGrow < 140)
		return 2;
	return (nGrow >= 160) ? 4 : 3;
}

int CEudemon::GetGrowGrade()
{
	int nPhyAtkGrow		= GetInt(EUD_PHYATK_GROW_RATE);
	int nMagicAtkGrow	= GetInt(EUD_MAGICATK_GROW_RATE);
	int nLifeGrow		= GetInt(EUD_LIFE_GROW_RATE);
	return CalcGrowGrade(nPhyAtkGrow, nMagicAtkGrow, nLifeGrow);
}

void CEudemon::AwardBattleExp(__int64 i64Exp, bool bGemEffect , DWORD dwData )
{
	CHECK(m_pOwner);

	if(!IsAlive())
		return;

	if(GetLev() < m_pOwner->GetLev() + 3)
		AwardExp(i64Exp);

	if(bGemEffect)
	{
		struct { DWORD dwPart33; int nSourceType; __int64 i64Exp; __int64 i64ExpPart3; } infoExp = { 0, 3, i64Exp, i64Exp };
		m_pOwner->AwardBattleExp(i64Exp, true, (DWORD)&infoExp);
	}
}

int CEudemon::EudemonActionA(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
	CHECKF(m_pOwner);

	if(m_pOwner->QueryStatus(STATUS_XPFULL))
	{
		CTeam* pTeam = m_pOwner->GetTeam();
		if(pTeam)
		{
			CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
			if(pLeader)
			{
				CTeam* pLeaderTeam = pLeader->GetTeam();
				if(pLeaderTeam)
					pLeaderTeam->AwardXpShareExp(this, (IRole*)dw0, dw1);
			}
			return 0;
		}

		m_pOwner->AwardSourceExp((IRole*)dw0, dw1, 0, true, 0);

		for(int i = 0; i < m_pOwner->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = m_pOwner->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && (pEudemon->IsPart12() || pEudemon->IsPart28())
					&& GetID() != pEudemon->GetID())
				pEudemon->AwardHitExp((IRole*)dw0, dw1, true, 0);
		}

		for(int i = 0; i < m_pOwner->QueryCombineRole()->GetMemberAmount(); i++)
		{
			CEudemon* pEudemon = NULL;
			IRole* pRole = m_pOwner->QueryCombineRole()->GetMemberByIndex(i);
			if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->GetID() != GetID())
				pEudemon->AwardHitExp((IRole*)dw0, dw1, true, 0);
		}

		return AwardHitExp((IRole*)dw0, dw1, (BYTE)dw3 != 0, 0);
	}

	return AwardHitExp((IRole*)dw0, dw1, (BYTE)dw3 != 0, dw4);
}

int CEudemon::AwardHitExp(IRole* pTarget, int nRawExp, bool bAward, DWORD dwData)
{
	CHECKF(pTarget);

	int nExp = AwardTeamShareExp(pTarget, nRawExp);
	IF_OK(nExp >= 0)
		m_nPart24	+= nExp;
	if(bAward)
		EudemonActionC(dwData);
	return nExp;
}

int CEudemon::EudemonActionB(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
	IRole* pKiller = (IRole*)p0;
	IRole* pTarget = (IRole*)dw1;
	CHECKF(pKiller && pTarget && m_pOwner);

	if(!pKiller->QueryOwnerUser() || pTarget->IsAlive())
		return 0;

	if(m_pOwner->QueryStatus(STATUS_XPFULL))
	{
		CTeam* pTeam = m_pOwner->GetTeam();
		if(pTeam)
		{
			CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
			if(pLeader)
			{
				CTeam* pLeaderTeam = pLeader->GetTeam();
				if(pLeaderTeam)
					pLeaderTeam->AwardXpShareKill(pKiller, pTarget, m_pOwner);
			}
			return 0;
		}
	}

	return AwardKillExp(pKiller, pTarget, (BYTE)dw3 != 0, dw4);
}

int CEudemon::AwardKillExp(IRole* pAtker, IRole* pTarget, bool bAward, DWORD dwData)
{
	EXPOFFER_INFO infoExpOffer = { 0, 0 };
	int nExp = AwardTeamShareKill(pAtker, pTarget, pTarget->GetMaxLife(true) * 5 / 100, &infoExpOffer);
	IF_OK(nExp >= 0)
	{
		m_nPart25	+= nExp;
		m_nPart27	+= (int)infoExpOffer.i64ExpPart11;
	}
	if(bAward)
		EudemonActionC(dwData);
	return nExp;
}

int CEudemon::EudemonActionC(DWORD dw0)
{
	__int64 i64Exp = m_nPart25 + m_nPart24;
	CHECKF(i64Exp >= 0);

	CGameMap* pMap = GetMap();
	CHECKF(pMap);

	if(m_pOwner && m_nPart25 > 0 && !(pMap->GetType() & 0x8000)
			&& !pMap->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && !(pMap->GetType() & 0x0200))
		this->SendSysMsg("Gained %u extra EXP for the kill.", m_nPart25);

	if(i64Exp > 0)
	{
		if((BYTE)dw0 && m_nPart27 > 0 && (m_pOwner->GetProfessionByte() % 1000) / 10 == 3)
		{
			double dSoul = m_pOwner->CalcSoulByExp(m_nPart27, 0);
			m_pOwner->AddSoulValue(dSoul);
		}
		m_nPart27	= 0;
		m_nPart25	= 0;
		m_nPart24	= 0;
		AwardBattleExp(i64Exp, (BYTE)dw0 != 0, 0);
	}
	return (int)i64Exp;
}

int CEudemon::AwardTeamShareExp(IRole* pTarget, int nExp)
{
	CHECKF(m_pOwner);

	if(pTarget->IsObjType(OBJ_MONSTER))
	{
		IStatus* pStatus = pTarget->QueryStatus(129);
		if(pStatus)
			nExp = CRole::AdjustDataEx(nExp, pStatus->GetPower());
	}

	nExp = AdjustExp(pTarget, nExp);
	if(m_pOwner->GetTeam() && m_pOwner->QueryStatus(STATUS_XPFULL))
		return nExp;

	nExp = (int)LevExpSet()->AdjustExp(this, nExp, OVERADJUST_AUTO, 100);

	CMonster* pMonster = NULL;
	if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->GetLevAddition(0) > 0 && GetLev() > 80)
	{
		int nDeltaLev	= GetLevAddition(0) - pMonster->GetLevAddition(0);
		int nExtraExp	= pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_EXP);
		if(nDeltaLev > 0 && nExtraExp > 0)
			nExp += ::MulDiv(nExp, nExtraExp * nDeltaLev, 10000);
	}

	if(GetInt(EUD_REBORN_TIMES) > 0)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(pData)
			nExp = ::MulDiv(nExp, pData->GetInt(LEVEXPDATA_METEMPSYCHOSIS), 100);
	}

	int nAddPercent = 0;
	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_ADD_EXP);
	if(pStatus)
		nAddPercent = pStatus->GetPower();
	pStatus = m_pOwner->QueryStatus(158);
	if(pStatus)
		nAddPercent = __max(nAddPercent, pStatus->GetPower());
	if(nAddPercent > 0)
		nExp = ::CutTrail(0, ::MulDiv(nExp, nAddPercent + 100, 100));

	int nGemEffect = m_pOwner->GetGemExpEffect();
	if(nGemEffect > 0)
		nExp = ::MulDiv(nExp, nGemEffect + 100, 100);

	CConfigData* pConfig = ConfigSet()->QueryConfig(2000);
	if(pConfig)
	{
		int nDateHour = ::DateHourStamp(0);
		if(nDateHour >= pConfig->GetInt(CONFIGDATA_DATA1) && nDateHour <= pConfig->GetInt(CONFIGDATA_DATA2))
			nExp *= 2;
	}
	return nExp;
}

int CEudemon::AwardTeamShareKill(IRole* pAtker, IRole* pTarget, int nExp, EXPOFFER_INFO* pInfo)
{
	CHECKF(m_pOwner);

	if(pInfo)
	{
		pInfo->i64Exp2Role	= nExp;
		pInfo->i64ExpPart11	= nExp;
	}
	if(m_pOwner->GetTeam() && m_pOwner->QueryStatus(STATUS_XPFULL))
		return nExp;

	nExp = (int)LevExpSet()->AdjustExp(this, nExp, OVERADJUST_KILLBONUS, 100);
	int nAwardExp = nExp;

	CMonster* pMonster = NULL;
	if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->GetLevAddition(0) > 0 && GetLev() > 80)
	{
		int nDeltaLev	= GetLevAddition(0) - pMonster->GetLevAddition(0);
		int nExtraExp	= pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_EXP);
		if(nDeltaLev > 0 && nExtraExp > 0)
			nAwardExp += ::MulDiv(nAwardExp, nExtraExp * nDeltaLev, 10000);
	}

	if(GetInt(EUD_REBORN_TIMES) > 0)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(pData)
			nAwardExp = ::MulDiv(nAwardExp, pData->GetInt(LEVEXPDATA_METEMPSYCHOSIS), 100);
	}

	int nAddPercent = 0;
	IStatus* pStatus = m_pOwner->QueryStatus(STATUS_ADD_EXP);
	if(pStatus)
		nAddPercent = pStatus->GetPower();
	pStatus = m_pOwner->QueryStatus(158);
	if(pStatus)
		nAddPercent = __max(nAddPercent, pStatus->GetPower());
	if(nAddPercent > 0)
	{
		nAwardExp = ::CutTrail(0, ::MulDiv(nAwardExp, nAddPercent + 100, 100));
		if(pInfo)
			nExp = ::CutTrail(0, ::MulDiv(nExp, nAddPercent + 100, 100));
	}

	int nGemEffect = m_pOwner->GetGemExpEffect();
	if(nGemEffect > 0)
	{
		nAwardExp = ::MulDiv(nAwardExp, nGemEffect + 100, 100);
		if(pInfo)
			nExp = ::MulDiv(nExp, nGemEffect + 100, 100);
	}

	CConfigData* pConfig = ConfigSet()->QueryConfig(2000);
	if(pConfig)
	{
		int nDateHour = ::DateHourStamp(0);
		if(nDateHour >= pConfig->GetInt(CONFIGDATA_DATA1) && nDateHour <= pConfig->GetInt(CONFIGDATA_DATA2))
		{
			nAwardExp *= 2;
			if(pInfo)
				nExp *= 2;
		}
	}

	if(pInfo)
	{
		pInfo->i64Exp2Role	= nAwardExp;
		pInfo->i64ExpPart11	= nExp;
	}
	return nAwardExp;
}

void CEudemon::AwardTeamShareTotal()
{
	if(m_nPart26 > 0 && IsAlive())
	{
		__int64 i64Exp = LevExpSet()->AdjustExp(this, m_nPart26, OVERADJUST_XPTEAM, 100);
		if(GetInt(EUD_REBORN_TIMES) > 0)
		{
			CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
			IF_OK(pData)
				i64Exp = ::MulDivInt64(i64Exp, pData->GetInt(LEVEXPDATA_METEMPSYCHOSIS), 100);
		}
		IF_OK(i64Exp > 0)
			AwardBattleExp(i64Exp, false, 0);
	}
	m_nPart26	= 0;
}

void CEudemon::AwardOwnerXpShareExp(DWORD dwExp)
{
	if(dwExp > 0)
	{
		DWORD dwAwardExp = ::MulDiv((int)LevExpSet()->AdjustExp(this, dwExp / 4, OVERADJUST_XPTEAM, 100), 70, 100);
		if(GetInt(EUD_REBORN_TIMES) > 0)
		{
			CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
			IF_OK(pData)
				dwAwardExp = ::MulDiv(dwAwardExp, pData->GetInt(LEVEXPDATA_METEMPSYCHOSIS), 100);
		}
		if(dwAwardExp > 0)
			AwardBattleExp(dwAwardExp, false, 0);
	}
}
DWORD CEudemon::GetInterAtkRate()
{
	int nRate = CMonster::GetInterAtkRate();
	nRate = AdjustData(nRate, GetInt(EUD_BASE_ATK_SPEED));
	return __max(0, nRate);
}

void CEudemon::AddCurrLife(int nAddLife, DWORD dwData)
{
	int nLife = GetInt(EUD_LIFE) + nAddLife;
	int nMaxLife = GetMaxLife(1);
	nLife = __max(0, nLife);
	nLife = __min(nMaxLife, nLife);
	SetInt(EUD_LIFE, nLife);
	if(dwData && m_pOwner)
	{
		CMsgEudemonAttrib msg;
		if(msg.Create(GetItemID(), EUDATTR_LIFE, GetLife(), 1))
			m_pOwner->SendMsg(&msg);
	}
}

void CEudemon::SendShow(IRole* pRole)
{
	CHECK(pRole);

	CMsgEudemonInfo msg;
	if(msg.Create(this, 0))
		pRole->SendMsg(&msg);
	if(IsAlive() && m_bPart12 && m_bPart29 && (GetMap()->GetType() & 0x200) != 0 && QueryMagic())
	{
		IMagicData* pMagicData = QueryMagic()->FindMagic(m_dwPart30);
		if(pMagicData)
		{
			CMsgTrain msgTrain;
			IF_OK(msgTrain.Create(MSG_TRAIN_ATTACK, this->GetID(), this->GetTrainMagicType(), pMagicData->GetInt(MAGICDATA_LEVEL), this->GetTrainTargetId()))
				pRole->SendMsg(&msgTrain);
		}
	}
}

void CEudemon::SendInfo(IRole* pRole)
{
	CHECK(pRole);
	CMsgEudemonInfo msg;
	if(msg.Create(this, 1))
		pRole->SendMsg(&msg);
}

bool CEudemon::UpdateBroadcastSet(bool bClearSet )
{
	CGameMap* pMap = GetMap();
	CHECKF(pMap);

	typedef std::vector<IRole*>		ROLE_SET;
	ROLE_SET		setNewRole;
	int nPosX = GetPosX();
	int nPosY = GetPosY();
	int x,y,z;
	IRole*	pRole = NULL;
	FOR_9_BLOCKTHINGS(pMap, nPosX, nPosY)
	{
		IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
		if(!pTarget)
			continue;

		if (abs(pTarget->GetPosX() - nPosX) <= CELLS_PER_VIEW
			&& abs(pTarget->GetPosY() - nPosY) <= CELLS_PER_VIEW)
		{
			if (pTarget->QueryRole(IPP_OF(pRole)))
			{
				if (pRole->GetID() != this->GetID() && pRole->IsObjType(OBJ_USER|OBJ_MONSTER))
					setNewRole.push_back(pRole);
			}
		}
	}

	BROADCAST_SET::iterator it = m_setBCRole.begin();
	for (; it!=m_setBCRole.end(); )
	{
		OBJID id = *it;
		bool  bMatch = false;
		ROLE_SET::iterator iter = setNewRole.begin();
		for (; iter!=setNewRole.end(); iter++)
		{
			IRole* pRole = *iter;
			if (pRole && pRole->GetID() == id)
			{
				bMatch = true;
				setNewRole.erase(iter);
				break;
			}
		}
		BROADCAST_SET::iterator itErase = it;
		++it;
		if (!bMatch)
		{
			m_setBCRole.erase(itErase);

			RemoveFromBCRoleSet(id);

			IRole* pRole = RoleManager()->QueryRole(id);
			if (pRole)
				pRole->RemoveFromBCRoleSet(this->GetID());
		}
	}

	bool bFirstMonster = true;
	if (!setNewRole.empty())
	{
		ROLE_SET::iterator it=setNewRole.begin();
		for (; it!=setNewRole.end(); it++)
		{
			IRole* pRole = *it;
			if (pRole)
			{
				AddToBCRoleSet(pRole, false);
				if (pRole->IsObjType(OBJ_MONSTER))
				{
					if (bFirstMonster)
					{
						pRole->AddToBCRoleSet(this, true);
						bFirstMonster = false;
					}
					else
						pRole->AddToBCRoleSet(this, false);
				}
				else
					pRole->AddToBCRoleSet(this, true);
			}
		}
	}

	return true;
}

int CEudemon::AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg )
{
	CHECKF(pTarget);
	if(nRawExp <= 0)
		return 0;

	CNpc* pNpc = NULL;
	pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));
	int nExp = CBattleSystem::AdjustExp(this, pTarget, nRawExp);
	if(m_pOwner)
		nExp = ::MulDiv(nExp, m_pOwner->GetEudExpAddPercent() + 100, 100);
	if(pNpc && pNpc->IsNpcKindA())
		nExp = __max(1, nExp / 5);
	return nExp;
}

bool CEudemon::SetAttackTarget(IRole* pTarget )
{
	CHECKF(m_pOwner);
	if(!m_pBattleSystem)
		return false;
	if(!pTarget)
	{
		m_pBattleSystem->ResetBattle();
		return true;
	}

	if(m_bPart17)
	{
		if(pTarget->QueryOwnerUser() && GetMap()->IsInRegionType(0x08, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
			return false;
		if(!IsAtkable(pTarget, true))
			return false;
		if(pTarget->IsWing() && !IsWing() && !IsBowman() && !IsSimpleMagicAtk())
			return false;
		CNpc* pNpc = NULL;
		pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));
		if(pNpc && pNpc->IsNpcKindA())
		{
			if(GetLev() < pNpc->GetLev() || pNpc->GetType() != _WEAPONGOAL_NPC)
				return false;
		}
		if(m_pOwner->GetDistance(pTarget->QueryMapThing()) > GetAttackRange(pTarget->GetSizeAdd()))
		{
			m_pBattleSystem->ResetBattle();
			return false;
		}
		m_pOwner->CheckCrime(pTarget);
		m_pBattleSystem->CreateBattle(pTarget->GetID());
		return true;
	}
	return CMonster::SetAttackTarget(pTarget);
}

void CEudemon::BeKill(IRole* pTarget )
{
	CRole::BeKill(pTarget);
	CHECK(m_pOwner);

	QueryTalent()->RefreshAllStatus();
	if(m_pOwner->QueryStatus(159))
	{
		if(m_pOwner->IsPkAllowed(pTarget))
		{
			MapGroup(m_idProcess)->GetBout()->OnEudemonDie(m_pOwner, this, true);
			SetStatus(STATUS_DIE, false);
			AttachStatus(60, GetID(), 86400, 0, 0, 0, 0);
			m_pOwner->RefreshEudemon(GetItemID());
			ApplyTalents(4);
			if(QueryStatus(150))
				EudemonEquipAction();
			return;
		}
		MapGroup(m_idProcess)->GetBout()->OnEudemonDie(m_pOwner, this, false);
	}

	CGameMap* pMap = GetMap();
	if(!pMap->IsSynMap() && !pMap->IsPkGameMap() && !pMap->IsInRegionType(0x20, GetPosX(), GetPosY()))
	{
		AddFidelity(-100, true);
		AddAttrib(_USERATTRIB_POTENTIAL, -5, 1);
		CMsgEudemonAttrib msg;
		if(msg.Create(GetItemID(), 8, GetFidelity(), 1))
			m_pOwner->SendMsg(&msg);

		if(m_pOwner->GetPk() >= PKVALUE_BLACKNAME)
		{
			std::vector<OBJID>	setItem;
			for(int i = 1; i < 13; i++)
			{
				CItem* pItem = GetEquipItemByPos(i);
				if(pItem)
					setItem.push_back(pItem->GetID());
			}
			if(!setItem.empty())
			{
				OBJID idItem = setItem[::RandGet(setItem.size())];
				POINT pos;
				pos.x = GetPosX(); pos.y = GetPosY();
				GetMap()->FindDropItemCell(5, &pos);
				DropItem(idItem, pos.x, pos.y);
			}
		}

		CUser* pUser = NULL;
		CMonster* pMonster = NULL;
		if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsEudemon())
			pUser = pMonster->QueryOwnerUser();
		else
			pTarget->QueryObj(OBJ_USER, IPP_OF(pUser));

		if(pUser && m_pOwner->GetID() != pUser->GetID())
			m_pOwner->QueryEnemy()->Add(pUser->GetID(), pUser->GetName(), true, true);

		if(m_pOwner && pUser && !pMap->IsPkField() && !pMap->IsInRegionType(0x10, GetPosX(), GetPosY()))
			pUser->AddPk(m_pOwner->CalcKillPk(pUser) / 2);
	}

	SetStatus(STATUS_DIE, false);
	AttachStatus(60, GetID(), 86400, 0, 0, 0, 0);
	ApplyTalents(4);
	if(QueryStatus(150))
		EudemonEquipAction();
	if(m_pOwner->RefreshEudemon(GetItemID()))
		m_pOwner->ProcessEudemonKiller(pTarget);

	if(GetMap()->IsSynMap() && MapGroup(m_idProcess)->GetSynWarMgr()->IsWarTime() && pTarget)
	{
		CUser* pOwnerUser = QueryOwnerUser();
		CUser* pKillerUser = pTarget->QueryOwnerUser();
		if(pOwnerUser && pKillerUser)
		{
			CMsgEffect msgEffectKill;
			IF_OK(msgEffectKill.CreateA(EFFECT_EUD_BEKILL_IN_SYNWAR, this->GetID(), 1))
			{	bool bAppend = msgEffectKill.AppendString(pOwnerUser->GetName());	bAppend &= msgEffectKill.AppendString(GetName());	if(bAppend & msgEffectKill.AppendString(pKillerUser->GetName()))
					pOwnerUser->SendMsg(&msgEffectKill);	}
		}
	}
}

bool CEudemon::CheckCrime(IRole* pRole)
{
	CHECKF(m_pOwner && pRole);
	return m_pOwner->CheckCrime(pRole);
}

bool CEudemon::QueryObj(OBJID idObjType, void** ppv)
{
	*ppv = NULL;
	switch(idObjType)
	{
	case OBJ_MONSTER:
	case OBJ_EUDEMON:
		*ppv = this;
		break;
	case 0x1000000:
		{
			CCombineRole* pCombine = NULL;
			if(m_pOwner && m_pOwner->QueryRole()->QueryObj(0x1000000, IPP_OF(pCombine)) && pCombine->QueryMember(GetID()))
				*ppv = pCombine;
		}
		break;
	}
	return *ppv != NULL;
}

bool CEudemon::SendMsg(CNetMsg* pMsg)
{
	CHECKF(m_pOwner);
	return m_pOwner->SendMsg(pMsg);
}

void CEudemon::SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)
{
	if(m_bPart17)
	{
		if(m_pOwner)
			m_pOwner->SendDamageMsg(idTarget, nDamage, pInfo);
	}
	else
		CMonster::SendDamageMsg(idTarget, nDamage, pInfo);
}

bool CEudemon::IsCallOutEnable()
{
	CHECKF(m_pOwner);
	return m_pOwner->TryItem(GetItemID(), 0xFF, true);
}

bool CEudemon::CallOut(int nPosX, int nPosY)
{
	CHECKF(m_pOwner);
	if(m_bPart12)
		return false;
	if(!m_bPart23)
	{
		m_pOwner->SendSysMsg("The Eudemon cannot be summoned now.");
		return false;
	}
	if(!IsCallOutEnable())
	{
		m_pOwner->SendSysMsg("You are not yet able to control this Eudemon.");
		return false;
	}
	if(IsAlive() && GetFidelity() < 50)
	{
		m_pOwner->SendSysMsg("This Eudemon refuses to obey you.");
		return false;
	}
	if(m_pOwner && m_pOwner->QueryStatus(159))
	{
		if(MapGroup(m_idProcess)->GetBout()->IsCallOutForbidden(this))
			return false;
	}

	m_pMap = m_pOwner->GetMap();
	ASSERT(m_pMap->IsValidPoint(nPosX, nPosY));
	if(GetInt(EUD_STAR_LEV) >= 11000)
	{
		MyLogSave(GetEudemonLogFile(this), "eud_callout user[%s] id[%u] eudemon_id[%u] star_lev[%u]", m_pOwner->GetName(), m_pOwner->GetID(), GetID(), GetInt(EUD_STAR_LEV));
		m_pOwner->SendSysMsg("Error: your Eudemon's data is abnormal. Unable to summon it.");
		SetRelationBits(4, false);
		return false;
	}

	CMsgCallPetInfo msg;
	IF_OK(msg.Create(GetID(), GetLookFace(), m_pType->GetInt(NPCTYPEDATA_AITYPE), nPosX, nPosY, GetItemID()))
		m_pOwner->SendMsg(&msg);

	CMsgUserAttrib msgAtt;
	if(msgAtt.Create(GetID(), _USERATTRIB_POTENTIAL, GetPotential()))
		SendMsg(&msgAtt);

	m_bPart12 = true;
	m_nPosX = nPosX;
	m_nPosY = nPosY;
	EnterMapGroup();
	if(!IsAlive())
	{
		SetStatus(STATUS_DIE, false);
		AttachStatus(60, GetID(), 86400, 0, 0, 0, 0);
	}
	if(QueryMagic())
		QueryMagic()->SendInfoToClient();
	ApplyTalents(1);
	if(m_pOwner->QueryStatus(150))
		IsEudemonEquipQuery();
	QueryTalent()->AttachAllStatus();
	if(m_infoChart.ucBestType || GetInt(EUD_DAMAGE_TYPE) == 5)
	{
		CMsgItem msgItem;
		if(msgItem.Create(GetItemID(), ITEMACT_CALL_EUDEMON, GetID(), 0))
			m_pOwner->BroadcastRoomMsg(&msgItem, true);
	}
	if(m_pOwner && m_pOwner->QueryStatus(159))
		MapGroup(m_idProcess)->GetBout()->OnEudemonCallOut(this);
	SyncLife(true);
	return true;
}

void CEudemon::Reborn(bool bFlag)
{
	if(bFlag)
		AddAttrib(_USERATTRIB_LIFE, GetMaxLife(1), 1);
	ClsStatus(STATUS_DIE, true);
	DetachStatus(60);
	m_fRebornProgress = 0;
	ApplyTalents(2);
	if(m_pOwner && m_pOwner->QueryStatus(150))
		IsEudemonEquipQuery();
	QueryTalent()->AttachAllStatus();
	if(m_pOwner && m_pOwner->QueryStatus(159))
		MapGroup(m_idProcess)->GetBout()->OnEudemonReborn(this);
}

bool CEudemon::CallBack()
{
	CHECKF(m_pOwner);
	if(!m_bPart12)
		return false;
	m_bPart12 = false;
	if(m_pBattleSystem)
		m_pBattleSystem->ResetBattle();
	NewTrainMgr()->OnEudemonCallBack(this);

	CMsgItem msg;
	if(msg.Create(GetItemID(), ITEMACT_KILL_EUDEMON, GetID(), 0))
		m_pOwner->BroadcastRoomMsg(&msg, true);
	LeaveMapGroup();
	SendLeaveFromBlock();
	ApplyTalents(3);
	if(QueryStatus(150))
		EudemonEquipAction();
	SyncLife(true);
	QueryTalent()->RefreshAllStatus();
	return true;
}

void CEudemon::SynchroAttrib(int nAttr, int nData)
{
	CHECK(m_pOwner);

	CMsgEudemonAttrib msg;
	if(msg.Create(GetItemID(), nAttr, nData, EUDATTRI_QUERY_SELF))
		m_pOwner->SendMsg(&msg);
}

void CEudemon::SynchroExp(int nAttr)
{
	CHECK(m_pOwner);

	CMsgEudemonAttrib msg;
	msg.Create(GetItemID(), EUDATTRI_QUERY_SELF);
	if(nAttr == EUDATTR_EXP)
	{
		msg.AppendExp(EUDATTR_EXP, GetExp());
		m_pOwner->SendMsg(&msg);
	}
	else
		LOGERROR("Not support %d eudemon attrib synchro.", nAttr);
}

void CEudemon::SendAllAttrib(CUser* pUserTarget, int nQueryType, bool bAll)
{
	CHECK(m_pOwner && m_pItem);

	CMsgEudemonAttrib msg;
	if(nQueryType == 0)
		nQueryType = EUDATTRI_QUERY_SELF;
	if(msg.Create(GetItemID(), EUDATTR_LIFE, GetLife(), nQueryType))
	{
		BOOL bSuc = msg.Append(7, GetMaxLife(1));
		bSuc &= msg.Append(0x0A, GetLev());
		bSuc &= msg.Append(8, GetFidelity());
		bSuc &= msg.AppendExp(EUDATTR_EXP, GetExp());
		bSuc &= msg.Append(0x0C, GetInt(EUD_DAMAGE_TYPE));
		bSuc &= msg.Append(0x0E, GetInt(EUD_TALENT1));
		bSuc &= msg.Append(0x0F, GetInt(EUD_TALENT2));
		bSuc &= msg.Append(0x10, GetInt(EUD_TALENT3));
		bSuc &= msg.Append(0x11, GetInt(EUD_TALENT4));
		bSuc &= msg.Append(0x12, GetInt(EUD_TALENT5));
		bSuc &= msg.Append(0x13, GetInt(EUD_BASE_ABLE_MASK));
		bSuc &= msg.Append(0x15, GetInt(EUD_SKILL_NUM_LIMIT));
		bSuc &= msg.Append(0x17, GetEudemonQueryA());
		bSuc &= msg.Append(0x19, GetInt(EUD_INITIAL_PHY));
		bSuc &= msg.Append(0x1A, GetInt(EUD_INITIAL_MAGIC));
		bSuc &= msg.Append(0x1B, GetInt(EUD_INITIAL_DEF));
		bSuc &= msg.Append(0x1C, GetInt(EUD_INITIAL_LIFE));
		bSuc &= msg.Append(0x32, GetInt(EUD_RELATIONSHIP));
		bSuc &= msg.Append(0x33, GetInt(EUD_METE_LEV));
		if(GetInt(EUD_SYNDICATE_ID))
			bSuc &= msg.Append(0x34, GetInt(EUD_SYNDICATE_ID));
		if(GetContractTime())
			bSuc &= msg.Append(0x35, GetContractTime());
		if(GetInt(EUD_CARD_ID))
			bSuc &= msg.Append(EUDATTR_CARDID, GetInt(EUD_CARD_ID));
		int nCoolDown = VariableSet()->GetCoolDown(GetID(), 100);
		if(nCoolDown > 0)
			bSuc &= msg.Append(0x38, nCoolDown);
		if(IsRebornOrEvolved() || bAll)
		{
			bSuc &= msg.Append(0x14, GetInt(EUD_REBORN_TIMES));
			bSuc &= msg.Append(0x18, GetInt(EUD_STAR_LEV));
			bSuc &= msg.Append(0x0D, GetInt(EUD_LUCK));
			bSuc &= msg.Append(_EUDEMONATTRIB_ATK_MIN, GetMinAtk());
			bSuc &= msg.Append(_EUDEMONATTRIB_ATK_MAX, GetMaxAtk());
			bSuc &= msg.Append(_EUDEMONATTRIB_MAGICATK_MIN, GetMgcMinAtk());
			bSuc &= msg.Append(_EUDEMONATTRIB_MAGICATK_MAX, GetMgcMaxAtk());
			bSuc &= msg.Append(_EUDEMONATTRIB_DEF, GetDefRaw());
			bSuc &= msg.Append(_EUDEMONATTRIB_MAGICDEF, GetMagicDefRaw());
			if(GetInt(EUD_REBORN_LIMIT_ADD) > 0)
				bSuc &= msg.Append(0x36, GetInt(EUD_REBORN_LIMIT_ADD));
			if(GetInt(EUD_CINNABAR) > 0)
				msg.Append(0x39, GetInt(EUD_CINNABAR));
		}

		IF_OK(bSuc && pUserTarget)
			pUserTarget->SendMsg(&msg);
	}
}

void CEudemon::SendAllAttrib(bool bAll)
{
	SendAllAttrib(m_pOwner, 0, bAll);
}

static void MeteLevUp(CEudemon* pEudemon, int nLev, DWORD dwExp)
{
	CHECK(pEudemon);

	__int64 i64Exp = 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(pEudemon->GetEudemonQueryA(), nLev);
	IF_OK(pData)
		i64Exp = ::MulDivInt64(pData->GetInt64(LEVEXPDATA_EUDUPLEVEXP), dwExp, 100000);
	pEudemon->SetLev(nLev, false, true);
	pEudemon->SetInt64(EUD_EXP, i64Exp, false);
	pEudemon->SetInt(EUD_METE_LEV, 0, false);
}

void CEudemon::UpLevel()
{
	CHECK(m_pOwner);

	if(!IsAlive())
		Reborn(true);
	int nSkillExp = m_pOwner->CalcEudemonSkillExp(this);
	m_pOwner->AwardEudemonSkillExp(this, nSkillExp, false);
	AddFidelity(100, false);
	SetInt(EUD_LIFE, GetMaxLife(1), false);
	SetInt64(EUD_EXP, 0, false);
	SetLev(GetInt(EUD_LEVEL)+1, false, false);

	if(GetInt(EUD_REBORN_TIMES) > 0 && GetInt(EUD_METE_LEV) > 0)
	{
		int		nLev		= GetLev();
		DWORD	nMeteLev	= GetInt(EUD_METE_LEV) / 100000;
		int		nMeteExp	= GetInt(EUD_METE_LEV) % 100000;
		bool	bUnderstand	= true;
		if(nLev >= 40 && nLev <= 50 && (GetInt(EUD_STAR_LEV) <= 510 || nMeteLev < 50))
			{ if(nMeteLev < 40) nMeteLev = 40; }
		else if(nLev >= 50 && nLev <= 60 && (GetInt(EUD_STAR_LEV) <= 1010 || nMeteLev < 70))
			{ if(nMeteLev < 50) nMeteLev = 50; }
		else if(nLev == 70)
			{ if(nMeteLev < (DWORD)nLev) nMeteLev = nLev; }
		else
			bUnderstand = false;
		if(bUnderstand)
		{
			::MeteLevUp(this, nMeteLev, nMeteExp);
			if(m_pOwner)
			{
				m_pOwner->SendSysMsg("Congratulations! On leveling up, Eudemon %s was enlightened and leaped to its pre-rebirth level.", GetName());
				CMsgItem msgMeteLight;
				IF_OK(msgMeteLight.Create(this->GetItemID(), ITEMACT_EUDEMON_UNDERSTAND, ITEMPOSITION_NONE, m_pOwner->GetID()))
					m_pOwner->BroadcastRoomMsg(&msgMeteLight, true);
			}
		}
	}

	if(QueryMagic())
	{
		QueryMagic()->OwnerUpLevel(GetInt(EUD_LEVEL));
		QueryMagic()->AutoLearnMagic();
	}

	if(GetEvolveLevel() == EVO_SECOND_LEVEL && GetInt(EUD_CARD_ID) == 0)
	{
		CConfigData* pData = ConfigSet()->QueryConfig(0);
		IF_OK(pData)
		{
			OBJID idCard = pData->GetInt(CONFIGDATA_DATA1) + 1;
			SetInt(EUD_CARD_ID, idCard, false);
			pData->SetInt(CONFIGDATA_DATA1, idCard);
			pData->Update();
			MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Add(idCard, GetID(), GetItemID());

			char szMsg[1024];
			sprintf(szMsg, "%s's Eudemon %s, tempered in battle, has won recognition and a unique Eudemon ID %d!", m_pOwner->GetName(), GetName(), idCard);
			m_pOwner->BroadcastRoomMsg(szMsg, true);

			CMsgEudemonAttrib msg;
			IF_OK(msg.Create(GetItemID(), EUDATTR_CARDID, idCard, EUDATTRI_QUERY_SELF))
				m_pOwner->SendMsg(&msg);
		}
	}

	m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	AddAttrib(_USERATTRIB_POTENTIAL, 5, SYNCHRO_TRUE);
}

void CEudemon::AwardExp(__int64 i64Exp)
{
	CHECK(m_pOwner);

	if(i64Exp == 0)
		return;
	if(GetLev() == ConfigSet()->GetType2001())
		return;

	if(i64Exp < 0)
	{
		__int64 i64NewExp = GetExp() + i64Exp;
		if(i64NewExp < 0)
			i64NewExp = 0;
		SetInt64(EUD_EXP, i64NewExp, true);
		SynchroExp(EUDATTR_EXP);
		return;
	}

	if(GetLev() >= m_pOwner->GetLev() + 3)
		::SysLogSave("error_eudemon", "eudemon awardexp when >= owner 3 level.");

	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	if(!pData)
	{
		::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
		return;
	}
	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = m_pOwner->GetFatigueState();
		if(nFatigue == 1)
			i64Exp = i64Exp / 2;
		else if(nFatigue == 2)
			return;
	}

	__int64 i64LevUpExp = pData->GetInt64(LEVEXPDATA_EUDUPLEVEXP);
	i64Exp += GetExp();
	SetInt64(EUD_EXP, 0, false);
	int nUpLev = 0;
	int nLoop = 0;
	while(i64Exp > 0)
	{
		pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(!pData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
			return;
		}
		i64LevUpExp = pData->GetInt64(LEVEXPDATA_EUDUPLEVEXP);
		if(i64Exp < i64LevUpExp)
			break;

		UpLevel();
		i64Exp += GetExp() - i64LevUpExp;
		nUpLev++;
		SetInt64(EUD_EXP, 0, false);
		if(GetLev() >= m_pOwner->GetLev() + 3)
		{
			i64Exp = 0;
			break;
		}
		if(GetLev() >= ConfigSet()->GetType2001())
		{
			i64Exp = 0;
			break;
		}
		DEAD_LOOP_BREAK(nLoop, 50)
	}

	if(i64Exp < 0)
		i64Exp = 0;
	SetInt64(EUD_EXP, i64Exp, false);
	if(nUpLev > 0)
	{
		SendAllAttrib(false);
		CMsgAction msg;
		if(msg.Create(GetID(), 0, 0, 0, actionUplev, nUpLev))
			BroadcastRoomMsg(&msg, true);
		m_pEudemonData->SetPart2(1);
	}
	else
		SynchroExp(EUDATTR_EXP);
}

void CEudemon::SendFeedTimes()
{
	int nTimes = GetFeedTimes();
	CMsgItem msg;
	if(msg.Create(GetID(), 62, nTimes, 0, 0, GetID()))
		SendMsg(&msg);
}

int CEudemon::GetFeedTimes()
{
	CHECKF(m_pItem);

	int nTimes = 0;
	DWORD dwData = m_pItem->GetInt(ITEMDATA_AVAILABLETIME);
	if(::DateStamp() % 10000 == dwData / 10)
		nTimes = dwData % 10 + 1;
	return nTimes;
}

bool CEudemon::SetFeedTimes(int nTimes)
{
	CHECKF(m_pItem);
	CHECKF(nTimes >= 0 && nTimes <= 9);

	m_pItem->SetInt(ITEMDATA_AVAILABLETIME, (::DateStamp() % 10000) * 10 + nTimes);
	return true;
}

bool CEudemon::FillExp(int nExp, MK_UPLEV_INFO* pAdjust, int nMaxLev, bool bCheckFatigue)
{
	CHECKF(m_pOwner && pAdjust);

	if(bCheckFatigue && ConfigSet()->IsOpen(6005))
	{
		int nFatigue = m_pOwner->GetFatigueState();
		if(nFatigue == 1)
			nExp = nExp / 2;
		else if(nFatigue == 2)
			nExp = 0;
	}

	pAdjust->dExpRate	= 0;
	pAdjust->sUpLev		= 0;
	int		nPercent	= 0;
	int		nLev		= GetLev();
	__int64		i64CurExp	= GetExp();
	if(nMaxLev == 0)
		nMaxLev = m_pOwner->GetLev() + 9;
	if(nLev >= nMaxLev)
		return false;

	DWORD	nMeteLev	= 0;
	DWORD	nMeteExp	= 0;
	bool	bNormal		= true;
	bool	bMeteFlag	= false;
	int		nLoop		= 0;
	while(nExp >= 0)
	{
		if(nLev >= ConfigSet()->GetType2001())
		{
			nPercent = 0;
			break;
		}
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nLev);
		if(!pData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), nLev);
			return false;
		}
		__int64		i64LevUpExp	= pData->GetInt64(LEVEXPDATA_EUDUPLEVEXP);
		DWORD	dwUpLevTime	= pData->GetInt(LEVEXPDATA_UPLEVTIME) * 10;
		__int64		i64NeedExp	= i64LevUpExp - i64CurExp;
		CHECKF(i64LevUpExp > i64CurExp);
		DWORD	dwNeed		= (DWORD)::MulDivInt64(i64NeedExp, dwUpLevTime, i64LevUpExp);
		if((DWORD)nExp >= dwNeed)
		{
			nLev++;
			i64CurExp = 0;
			if(!bMeteFlag && GetInt(EUD_REBORN_TIMES) > 0 && GetInt(EUD_METE_LEV) > 0)
			{
				nMeteLev	= GetInt(EUD_METE_LEV) / 100000;
				int nStar	= GetInt(EUD_STAR_LEV);
				bool bUnderstand = true;
				if(nLev >= 40 && nLev <= 50 && (nStar <= 510 || nMeteLev < 50))
					{ if(nMeteLev < 40) nMeteLev = 40; }
				else if(nLev >= 50 && nLev <= 60 && (nStar <= 1010 || nMeteLev < 70))
					{ if(nMeteLev < 50) nMeteLev = 50; }
				else if(nLev == 70)
					{ if(nMeteLev < (DWORD)nLev) nMeteLev = nLev; }
				else
					bUnderstand = false;
				if(bUnderstand)
				{
					bMeteFlag = true;
					CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nMeteLev);
					IF_OK(pData)
					{
						nMeteExp = GetInt(EUD_METE_LEV) % 100000;
						nExp += ::MulDivDword(nMeteExp, pData->GetInt(LEVEXPDATA_UPLEVTIME)*10, 100000);
					}
					pAdjust->sMeteUpLev	= nMeteLev - nLev;
					pAdjust->bMete		= true;
					nLev = nMeteLev;
					if(nMeteLev >= (DWORD)nMaxLev)
						bNormal = false;
				}
			}
		}
		else
		{
			nPercent = ::MulDiv(nExp, 100000, dwUpLevTime) + (int)::MulDivInt64(i64CurExp, 100000, i64LevUpExp);
		}

		nExp -= dwNeed;
		nLoop++;
		CHECKF(nLoop < 150);
	}

	if(!bNormal)
	{
		CHECKF(bMeteFlag);
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nMeteLev);
		CHECKF(pData);
		pAdjust->dExpRate	= nMeteExp;
		pAdjust->sUpLev		= nMeteLev - GetLev();
		return true;
	}
	if(nLev >= nMaxLev)
	{
		pAdjust->sUpLev		= nMaxLev - GetLev();
		pAdjust->dExpRate	= 0;
	}
	else
	{
		pAdjust->dExpRate	= nPercent;
		pAdjust->sUpLev		= nLev - GetLev();
	}
	return true;
}

bool CEudemon::UseExpItem(OBJID idItem, MK_UPLEV_INFO* pAdjust)
{
	CHECKF(m_pOwner && pAdjust);

	CItem* pExpItem = m_pOwner->GetItem(idItem);
	CHECKF(pExpItem);

	pAdjust->dExpRate	= 0;
	pAdjust->sUpLev		= 0;
	if(CItem::IsType(pExpItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40))
		return FillExp(::MulDiv(pExpItem->GetInt(ITEMDATA_DATA), 180, 10000), pAdjust, 0, true);
	if(CItem::IsType(pExpItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind42))
		return FillExp(pExpItem->GetInt(ITEMDATA_DATA) * 100, pAdjust, 0, true);
	return false;
}

bool CEudemon::Feed(OBJID idItem)
{
	CHECKF(m_pOwner);

	CItem* pItem = m_pOwner->GetItem(idItem);
	if(pItem && CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40) && pItem->GetInt(ITEMDATA_DATA) > 0)
	{
		int nTimes = 0;
		if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
		{
			nTimes = GetFeedTimes();
			if(nTimes >= 5)
			{
				SendSysMsg("Eudemon %s has been fed and used Exp Balls too often today. Unable to use more. Please try again tomorrow.", GetName());
				return false;
			}
		}

		MK_UPLEV_INFO info;
		if(UseExpItem(idItem, &info))
		{
			CMsgItem msg;
			if(msg.Create(GetID(), 50, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
				SendMsg(&msg);
		}
	}
	return true;
}

bool CEudemon::UseExpBall(OBJID idItem)
{
	CHECKF(m_pOwner);

	CItem* pItem = m_pOwner->GetItem(idItem);
	if(!pItem || !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40) || pItem->GetInt(ITEMDATA_DATA) < 1000000)
		return false;
	if(m_pOwner->GetFatigueState() == 2 && ConfigSet()->IsOpen(6005))
		return false;

	int nTimes = GetFeedTimes();
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41) && nTimes >= 5)
	{
		m_pOwner->SendSysMsg("Eudemon %s has been fed and used Exp Balls too often today. Unable to use more. Please try again tomorrow.", GetName());
		return false;
	}
	if(!IsAlive() || !m_bPart12)
		return false;

	MK_UPLEV_INFO info;
	if(!UseExpItem(idItem, &info))
		return false;
	if(!FillExpByAdjust(&info, 0))
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
		SetFeedTimes(nTimes++);

	char szMsg[1024];
	sprintf(szMsg, " %s's Eudemon %s used an Exp Ball made by %s and gained an EXP reward!", m_pOwner->GetName(), GetName(), pItem->GetStr(ITEMDATA_FORGENAME));
	m_pOwner->BroadcastMapMsg(szMsg, true);
	m_pOwner->EraseItem(pItem->GetID(), true, true);

	CMsgItem msg;
	if(msg.Create(GetID(), 51, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
		SendMsg(&msg);
	return true;
}

bool CEudemon::UseExpBall2(OBJID idItem)
{
	CHECKF(m_pOwner);

	CItem* pItem = m_pOwner->GetItem(idItem);
	if(!pItem || !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind42) || pItem->GetInt(ITEMDATA_DATA) <= 0)
		return false;

	int nTimes = GetFeedTimes();
	if(nTimes >= 2)
	{
		CMsgItem msg;
		if(msg.Create(GetID(), 54, nTimes, 0, 0, GetID()))
			SendMsg(&msg);
		return false;
	}

	MK_UPLEV_INFO info;
	if(!UseExpItem(idItem, &info))
		return false;
	CMsgItem msg;
	if(msg.Create(GetID(), 54, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
		SendMsg(&msg);
	return true;
}

bool CEudemon::UseExpCrystal(OBJID idItem)
{
	CHECKF(m_pOwner);

	CItem* pItem = m_pOwner->GetItem(idItem);
	if(!pItem || !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind42) || pItem->GetInt(ITEMDATA_DATA) <= 0)
		return false;
	if(m_pOwner->GetFatigueState() == 2 && ConfigSet()->IsOpen(6005))
		return false;
	int nTimes = GetFeedTimes();
	if(nTimes >= 2)
		return false;
	if(!IsAlive() || !m_bPart12)
		return false;
	if(m_pOwner->GetLev() < 20)
		return false;
	if(GetLev() > m_pOwner->GetLev() + 3)
		return false;

	MK_UPLEV_INFO info;
	if(!UseExpItem(idItem, &info))
		return false;
	if(!FillExpByAdjust(&info, 0))
		return false;
	SetFeedTimes(nTimes++);

	CMsgItem msg;
	if(msg.Create(GetID(), 55, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
		m_pOwner->SendMsg(&msg);

	if(pItem->GetInt(ITEMDATA_DATA) >= 180)
		::MyLogSave("gmlog/exp_crystal", "userid:[%u] eudemon_id[%u] exp_crystal:[id=%u, type=%u, power=%u]", m_pOwner->GetID(), GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_DATA));
	if(pItem->GetInt(ITEMDATA_DATA) >= 1300)
	{
		CMsgEffect msg;
		IF_OK(msg.Create(EFFECT_EUD_UseExpSpar, this->GetID(), 1)) { msg.AppendString(m_pOwner->GetName()); msg.AppendString(GetName()); char szTemp[16] = {0}; sprintf(szTemp, "%d", GetLev()); msg.AppendString(szTemp); memset(szTemp, 0, sizeof(szTemp)); int nRate = (int)(info.dExpRate + 5) / 10; sprintf(szTemp, "%d.%02d", nRate/100, nRate%100); msg.AppendString(szTemp); UserManager()->BroadcastMsg(&msg, NULL); }
	}
	m_pOwner->EraseItem(pItem->GetID(), true, true);
	return true;
}

bool CEudemon::FeedByEmoney(int nType)
{
	CHECKF(m_pOwner);
	if(!IsAlive())
		return false;
	int nTimes = GetFeedTimes();
	if(nTimes >= 5)
		return false;

	int		nExp	= 0;
	int		nAction	= 0;
	CItemTypeData*	pType	= NULL;
	char	szMsg[1024];
	switch(nType)
	{
	case 3001:
		{
			if(m_pOwner->GetItemByType(723003))
				return false;
			CItem* pBall = m_pOwner->GetItemByType(500001);
			if(pBall && pBall->GetInt(ITEMDATA_DATA) >= 1000000)
				return false;
			if(nTimes < 2
				&& GetLev() <= m_pOwner->GetLev() + 3)
				return false;
			nExp	= 1800;
			pType	= ItemType()->QueryItemType(723003);
			sprintf(szMsg, "You spent 29 EP on a feeding Exp Ball and fed it to Eudemon %s.", GetName());
			nAction	= 51;
		}
		break;
	case 3000:
		{
			if(m_pOwner->GetItemByType(729011))
				return false;
			if(m_pOwner->GetItemByType(500002))
				return false;
			if(nTimes >= 2)
				return false;
			if(GetLev() > m_pOwner->GetLev() + 3)
				return false;
			nExp	= 2000;
			pType	= ItemType()->QueryItemType(729011);
			sprintf(szMsg, "You spent 19 EP on a Eudemon Crystal and fed it to Eudemon %s.", GetName());
			nAction	= 55;
		}
		break;
	default:
		return false;
	}
	if(!pType)
		return false;
	int nCost = pType->GetInt((ITEMTYPEDATA)38);
	if(nCost <= 0)
		return false;

	CUser::PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	if(!m_pOwner->CanPay(&payInfo, nCost))
		return false;
	MK_UPLEV_INFO	info;
	if(!FillExp(nExp * 10, &info, 0, true))
		return false;
	payInfo.idUser	= m_pOwner->GetID();
	payInfo.idData	= GetID();
	payInfo.nCost	= nCost;
	payInfo.nPart15	= 23;
	payInfo.nPart16	= 17;
	bool bFlag = m_pOwner->Pay(&payInfo);
	CHECKF(bFlag);
	if(!FillExpByAdjust(&info, 0))
		return false;
	SetFeedTimes(nTimes++);
	SendSysMsg(szMsg);

	CMsgItem msg;
	if(msg.Create(GetID(), nAction, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
		SendMsg(&msg);
	return true;
}

bool CEudemon::UseExpSpar(OBJID idItem)
{
	CHECKF(m_pOwner);

	CItem* pItem = m_pOwner->GetItem(idItem);
	if(!pItem)
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind60)
			&& !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind61)
			&& !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind62))
		return false;
	int nType;
	if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind60))
		nType = 3000;
	else if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind61))
		nType = 3001;
	else if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind62))
		nType = 3002;
	else
		return false;

	CConfigData* pData = ConfigSet()->QueryConfig(nType);
	if(!pData)
		return false;
	if(m_pOwner->GetLev() < 20)
		return false;
	if(!IsAlive() || !m_bPart12)
		return false;
	int nTimes = GetFeedTimes();
	if(nType == 3000)
	{
		if(nTimes >= 2)
			return false;
		if(GetLev() > m_pOwner->GetLev() + 3)
			return false;
	}
	else if(nType == 3001)
	{
		if(nTimes >= 5)
			return false;
	}
	else if(nTimes < 5)
		return false;

	int nExp = pData->GetInt(CONFIGDATA_DATA1);
	MK_UPLEV_INFO	info;
	if(!FillExp(nExp, &info, 0, true))
		return false;
	if(!FillExpByAdjust(&info, 0))
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind62))
		SetFeedTimes(nTimes++);

	if(nType == 3001 || nType == 3002)
	{
		char szMsg[1024];
		sprintf(szMsg, " %s's Eudemon %s used an Exp Ball made by %s and gained an EXP reward!", m_pOwner->GetName(), GetName(), "");
		m_pOwner->BroadcastMapMsg(szMsg, true);
	}
	int nKind = 0;
	switch(nType)
	{
	case 3000:	nKind = 1;	break;
	case 3001:	nKind = 2;	break;
	case 3002:	nKind = 3;	break;
	}
	CMsgItem msg;
	if(msg.Create(nKind, 104, nTimes, info.sUpLev, (int)info.dExpRate, GetID()))
		m_pOwner->SendMsg(&msg);

	if(nType == 3000 && nExp / 100 >= 1300)
	{
		CMsgEffect msg;
		IF_OK(msg.Create(EFFECT_EUD_UseExpSpar, this->GetID(), 1)) { msg.AppendString(m_pOwner->GetName()); msg.AppendString(GetName()); char szTemp[16] = {0}; sprintf(szTemp, "%d", GetLev()); msg.AppendString(szTemp); memset(szTemp, 0, sizeof(szTemp)); int nRate = (int)(info.dExpRate + 5) / 10; sprintf(szTemp, "%d.%02d", nRate/100, nRate%100); msg.AppendString(szTemp); UserManager()->BroadcastMsg(&msg, NULL); }
	}
	m_pOwner->EraseItem(pItem->GetID(), true, true);
	return true;
}

bool CEudemon::FillExpByAdjust(MK_UPLEV_INFO* pAdjust, int nMaxLev)
{
	CHECKF(m_pOwner && pAdjust);

	if(GetLev() >= ConfigSet()->GetType2001())
		return false;

	if(pAdjust->sUpLev > 0)
	{
		if(nMaxLev == 0)
			nMaxLev = m_pOwner->GetLev() + 9;
		int nNewLev = GetLev() + pAdjust->sUpLev;
		if(!pAdjust->bMete && nNewLev > nMaxLev)
			SysLogSave("error_eudemon", "Error uplevnum when FillExpByAdjust.");

		int nNormalUp = pAdjust->sUpLev - pAdjust->sMeteUpLev;
		if(nNormalUp > 0)
		{
			AddFidelity(nNormalUp*100, false);
			AddAttrib(_USERATTRIB_POTENTIAL, nNormalUp*5, SYNCHRO_FALSE);
			if(!IsAlive())
				Reborn(true);
		}

		DWORD dwMeteLev = 0;
		if(pAdjust->bMete)
		{
			CHECKF(this->GetInt(EUD_REBORN_TIMES) > 0 && this->GetInt(EUD_METE_LEV) > 0);
			dwMeteLev = GetInt(EUD_METE_LEV) / 100000;
			SetInt(EUD_METE_LEV, 0);
		}

		DWORD dwOldLev = GetLev();
		int nStarLev = GetInt(EUD_STAR_LEV);
		int nLevLimit;
		if(nStarLev <= 510)
			nLevLimit = 50;
		else
			nLevLimit = (nStarLev > 1010) ? 70 : 60;

		int nSkillExp;
		if(dwMeteLev == 0)
			nSkillExp = m_pOwner->SumEudemonUplevTime(this, dwOldLev, nNewLev);
		else
		{
			nSkillExp = m_pOwner->SumEudemonUplevTime(this, dwOldLev, nLevLimit);
			if((DWORD)nNewLev > dwMeteLev)
				nSkillExp += m_pOwner->SumEudemonUplevTime(this, dwMeteLev, nNewLev);
		}
		m_pOwner->AwardEudemonSkillExp(this, nSkillExp, true);

		SetLev(nNewLev, false, pAdjust->bMete);
		SetInt(EUD_LIFE, GetMaxLife(1));
		if(QueryMagic())
		{
			QueryMagic()->OwnerUpLevel(GetInt(EUD_LEVEL));
			QueryMagic()->AutoLearnMagic();
		}

		CMsgAction	msg;
		if(msg.Create(GetID(), 0, 0, 0, actionUplev, pAdjust->sUpLev))
			BroadcastRoomMsg(&msg, true);
	}

	if(pAdjust->bMete)
	{
		m_pOwner->SendSysMsg("Congratulations! On leveling up, Eudemon %s was enlightened and leaped to its pre-rebirth level.", GetName());
		CMsgItem	msgMeteLight;
		IF_OK(msgMeteLight.Create(this->GetItemID(), ITEMACT_EUDEMON_UNDERSTAND, ITEMPOSITION_NONE, m_pOwner->GetID()))
			m_pOwner->BroadcastRoomMsg(&msgMeteLight, true);
	}

	SetInt64(EUD_EXP, 0);
	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	IF_OK(pData)
	{
		__int64 i64Exp = (__int64)(pData->GetInt64(LEVEXPDATA_EUDUPLEVEXP) * pAdjust->dExpRate * 0.00001);
		if(i64Exp >= 0)
			SetInt64(EUD_EXP, i64Exp);
	}
	SendAllAttrib(NULL);
	if(m_pItem && m_pEudemonData)
		m_pEudemonData->SetPart2(1);
	m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	return true;
}

void CEudemon::SetEvolveLevel(CItem* pItem, int nLevel)
{
	CHECK(nLevel >=0 && nLevel <= 2);
	CHECK(pItem);

	int nType = pItem->GetInt(ITEMDATA_TYPE);
	pItem->ChangeType(nType - nType%10 + nLevel);
}

int CEudemon::GetEvolveLevel(CItem* pItem)
{
	CHECKF(pItem);

	int nLevel = pItem->GetInt(ITEMDATA_TYPE) % 10;
	CHECKF(nLevel>=0 && nLevel <= 2);
	return nLevel;
}

int CEudemon::GetEvolveLevel()
{
	CHECKF(m_pItem);
	return GetEvolveLevel(m_pItem);
}

void CEudemon::ChangeEvolve(int nLevel)
{
	CHECK(m_pOwner && m_pItem);

	SetEvolveLevel(m_pItem, nLevel);

	m_pType = MonsterType()->GetObj(m_pItem->GetInt(ITEMDATA_MONSTERTYPE));
	CHECK(m_pType);

	if(IsAlive() && m_bPart12)
	{
		CMsgCallPetInfo	msg;
		IF_OK(msg.Create(GetID(), GetLookFace(), m_pType->GetInt(NPCTYPEDATA_AITYPE), GetPosX(), GetPosY(), GetItemID()))
			m_pOwner->SendMsg(&msg);
	}

	CMsgItemInfo	msgInfo;
	if(msgInfo.Create(m_pItem, ITEMINFO_UPDATE, 0, 0))
		m_pOwner->SendMsg(&msgInfo);
}

bool CEudemon::IsEvolveEnable(int nLevelEvoTo)
{
	CHECKF(nLevelEvoTo == EVO_FIRST_LEVEL || nLevelEvoTo == EVO_SECOND_LEVEL);

	int nEvolveLev	= GetEvolveLevel();
	int nLev		= GetInt(EUD_LEVEL);
	if(nLevelEvoTo == EVO_FIRST_LEVEL)
	{
		if(nEvolveLev != 0 || nLev < 20)
			return false;
	}
	else if(nLevelEvoTo == EVO_SECOND_LEVEL)
	{
		if(nEvolveLev != 1 || nLev < 40)
			return false;
	}
	return true;
}

bool CEudemon::Evolve(int nLevelEvoTo)
{
	CHECKF(m_pOwner);
	CHECKF(IsEvolveEnable(nLevelEvoTo));

	ChangeEvolve(nLevelEvoTo);

	EUDGROW_INFO	info;
	info.idEudemon	= GetID();
	info.dwType		= GetItemType();
	info.nOldValue	= 0;
	if(IsRebornOrEvolved())
		info.nOldValue	= GetInt(EUD_STAR_LEV);

	FillTalentHole();

	int nRand	= ::RandGet(10000);
	int nChance	= 10;
	IStatus* pStatus = QueryStatus(140);
	if(pStatus)
		nChance = pStatus->GetPower() + 10;
	if(nRand < nChance && GetInt(EUD_DAMAGE_TYPE) != 5)
		MutateNotice();

	if(nLevelEvoTo == EVO_SECOND_LEVEL && GetInt(EUD_CARD_ID) == 0)
	{
		CConfigData* pData = ConfigSet()->QueryConfig(0);
		IF_OK(pData)
		{
			OBJID idCard = pData->GetInt(CONFIGDATA_DATA1) + 1;
			SetInt(EUD_CARD_ID, idCard);
			pData->SetInt(CONFIGDATA_DATA1, idCard);
			pData->Update();
			MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Add(idCard, GetID(), GetItemID());

			char szMsg[1024];
			sprintf(szMsg, "%s's Eudemon %s, tempered in battle, has won recognition and a unique Eudemon ID %d!", m_pOwner->GetName(), GetName(), idCard);
			m_pOwner->BroadcastRoomMsg(szMsg, true);

			CMsgEudemonAttrib	msg;
			IF_OK(msg.Create(GetItemID(), EUDATTR_CARDID, idCard, EUDATTRI_QUERY_SELF))
				m_pOwner->SendMsg(&msg);
		}
	}

	DWORD dwStarLev = GetStarLevel();
	if(GetInt(EUD_REBORN_TIMES) <= 0 && dwStarLev > 0)
	{
		SCORE_INFO	infoScore;
		int nStarAdd = (CalcStarLev(&infoScore, false) - infoScore.nRarityScore) / 100;
		if(nStarAdd >= 1 && nStarAdd < 4)
		{
			char szMsg[1024] = "";
			sprintf(szMsg, "%s is in luck and evolved a top-grade %u-star %s Eudemon!", m_pOwner->GetName(), dwStarLev, GetStr(EUD_NAME));
			m_pOwner->BroadcastMapMsg(szMsg, true);
		}
		else if(nStarAdd >= 4)
		{
			char szMsg[1024] = "";
			sprintf(szMsg, "%s is beaming with good fortune and evolved a top-grade %u-star %s Eudemon!", m_pOwner->GetName(), dwStarLev, GetStr(EUD_NAME));
			CMsgTalk	msg;
			msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xffffff, _TXTATR_SYSTEM, _TXT_NORMAL, 0);
			UserManager()->BroadcastMsg(&msg, NULL);
		}
		else
			m_pOwner->SendSysMsg("%s's Eudemon %s rose from the flames and evolved!", m_pOwner->GetName(), GetStr(EUD_NAME));
	}

	SendAllAttrib(NULL);
	m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	if(nLevelEvoTo == EVO_FIRST_LEVEL && GetInt(EUD_REBORN_TIMES) == 0)
	{
		DynaSortMgr()->UpdateEudemon(this);
		BegTradeMgr()->OfferEudemon(m_pOwner, m_pItem, false, false, false);
	}

	info.nNewValue	= GetInt(EUD_STAR_LEV);
	info.pEudemon	= this;
	EudemonGrowNotice(m_pOwner, &info);

	CSyndicate* pSyn = m_pOwner->GetSyndicate();
	if(pSyn)
		pSyn->CheckRegister(m_pOwner, this, false);
	return true;
}

void CEudemon::Mutate(bool bNotice)
{
	CHECK(m_pItem);
	CHECK(m_pOwner);

	EUDGROW_INFO	info;
	info.idEudemon	= GetID();
	info.dwType		= GetItemType();
	info.nOldValue	= 0;
	if(IsRebornOrEvolved())
		info.nOldValue	= GetInt(EUD_STAR_LEV);

	int nType = m_pItem->GetInt(ITEMDATA_TYPE);
	m_pItem->ChangeType(nType - nType%10000 + 9000 + nType%1000);
	SetInt(EUD_DAMAGE_TYPE, 5, true);

	int nOldStarLev = GetStarLevel();
	CalcStarLev(NULL, true);

	CMsgEffect	msg;
	IF_OK(msg.Create(EFFECT_EUD_ToThunder, this->GetID()))
		BroadcastRoomMsg(&msg, true);

	if(nOldStarLev < 20 && GetStarLevel() >= 20)
		AutoBindSoulContract();
	m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	DynaSortMgr()->UpdateEudemonType(this, 40);

	info.nNewValue	= GetInt(EUD_STAR_LEV);
	if(bNotice)
	{
		info.pEudemon	= this;
		EudemonGrowNotice(m_pOwner, &info);
	}
}

void CEudemon::MutateNotice()
{
	CHECK(m_pOwner);

	Mutate(false);
	m_pOwner->SendSysMsg("Dumb luck! Your Eudemon mutated while evolving.");
}

bool CEudemon::KeepTalent(int idx)
{
	CHECKF(idx>=1 && idx<=3);

	if(GetLev() < 80)
		return false;
	int nLimit = 1;
	if(GetGrowGrade() >= 2)
		nLimit = 2;
	if(m_setPart34.size() >= (UINT)nLimit)
		return false;

	m_setPart34.push_back(idx);
	IF_OK(m_pOwner)
		m_pOwner->SendSysMsg("The Eudemon kept its talents.");
	return true;
}

bool CEudemon::KeepSkill(OBJID idSkillType)
{
	CHECKF(idSkillType != ID_NONE);

	if(GetLev() < 80)
		return false;
	int nLimit = 1;
	if(GetGrowGrade() >= 2)
		nLimit = 2;
	if(m_setPart35.size() >= (UINT)nLimit)
		return false;

	IMagicSet* pSet = QueryMagic()->QuerySet();
	for(int i = 0; i < pSet->GetAmount(); i++)
	{
		IMagicData* pData = pSet->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_TYPE) == idSkillType)
		{
			m_setPart35.push_back(idSkillType);
			IF_OK(m_pOwner)
				m_pOwner->SendSysMsg("The Eudemon kept its talents.");
			return true;
		}
	}
	return false;
}

void CEudemon::AddBroodTimes()	{	IF_NOT(m_pOwner) return;
	if((DWORD)GetStarLevel() >= 1)
		return;
	m_pOwner->QueryUserData()->SetBroodTimes(m_pOwner->QueryUserData()->GetBroodTimes() + 1, false);
}

bool CEudemon::CanSacrificeTo(CEudemon* pSacrifice)
{
	CHECKF(m_pOwner && pSacrifice);
	if(!(IsPart12() || IsPart28()) || !pSacrifice->IsPart12())
		return false;
	if(!QueryItem() || !pSacrifice->QueryItem())
		return false;

	int nKind		= (GetItemType() % 1000) / 10;
	int nKindSac	= (pSacrifice->GetItemType() % 1000) / 10;
	if(pSacrifice->IsUniversal() && (GetInt(0x0A) >> 1) & 1)
		return true;
	if(!pSacrifice->IsHaveOperatorAble(7))
		return false;
	return nKind == nKindSac;
}

bool CEudemon::IsKindMatch(CEudemon* pSacrifice)
{
	CHECKF(pSacrifice);

	int nKind		= (GetItemType() % 1000) / 10;
	int nKindSac	= (pSacrifice->GetItemType() % 1000) / 10;
	if(pSacrifice->IsUniversal())
	{
		switch(nKind)
		{
		case 46:
		case 56:
		case 70:
		case 71:
		case 72:
		case 73:
			return true;
		}
	}
	return nKind == nKindSac;
}

bool CEudemon::IsKindMatchAttr(CEudemon* pSacrifice, int nAttr)
{
	CHECKF(pSacrifice);

	int nKind	= (GetItemType() % 1000) / 10;
	if(!pSacrifice->IsUniversal())
		return false;
	switch(nKind)
	{
	case 70:
	case 71:
	case 46:
		switch(nAttr)
		{
		case 33:
		case 34:
		case 45:
		case 46:
			return true;
		}
		break;
	case 72:
	case 73:
	case 56:
		if(nAttr >= 30 && nAttr <= 31)
			return true;
		break;
	}
	return false;
}

bool CEudemon::RebuildVice(CEudemon* pSacrifice)
{
	IF_NOT(pSacrifice)
		return false;
	IF_NOT(m_pOwner)
		return false;
	if(!(IsPart12() || IsPart28()) || !pSacrifice->IsPart12())
		return false;
	if(!QueryItem() || !pSacrifice->QueryItem())
		return false;
	if(!IsKindMatch(pSacrifice))
		return false;
	if(GetLev() < 70)
		return false;
	if(pSacrifice->GetLev() < 40)
		return false;
	if(!pSacrifice->IsHaveOperatorAble(7))
		return false;

	bool bSuc = TransferViceGrowRates(pSacrifice);
	if(!bSuc)
	{
		m_pOwner->SendSysMsg("Sorry, none of the minor Eudemon's minor attribute GRs exceeds the major Eudemon's.");
		return false;
	}

	DWORD dwKeep = 0;
	if(IsUniversal() && GetStarLevel() <= 15 && (pSacrifice->GetInt(0x68) & 0x3000000))
		dwKeep = pSacrifice->GetInt(0x68) & 0x3000000;

	int nStarSac = pSacrifice->GetInt(0x70);
	if(nStarSac >= 100)
		::DLogSave("sacrifice", "%s[%d] sacrified eudemon[id:%u][type:%u][star_lev:%u] to rebuild vice [%u]",
					m_pOwner->GetName(), m_pOwner->GetID(), pSacrifice->GetID(), pSacrifice->GetItemType(), nStarSac, GetID());

	pSacrifice->GetID();
	m_pOwner->EraseItem(pSacrifice->GetItemID(), true, true);
	if(dwKeep)
		SetRelationBits(dwKeep, false);
	ResetLevel(true, false);
	SendAllAttrib(false);

	CMsgAction	msg;
	if(msg.Create(GetID(), 0, 0, 0, 218, bSuc))
		m_pOwner->SendMsg(&msg);
	return true;
}

bool CEudemon::SwapCard(CEudemon* pOther)
{
	if(!m_pOwner || !pOther)
		return false;
	if(!(IsPart12() || IsPart28()) || !pOther->IsPart12())
	{
		m_pOwner->SendSysMsg("Sorry, please summon all the Eudemons you wish to compose first.");
		return false;
	}
	if(GetLev() < 70 || pOther->GetLev() < 70)
	{
		m_pOwner->SendSysMsg("Sorry, this composing requires all Eudemons to be at least level 70.");
		return false;
	}
	if(!GetInt(0x81) || !pOther->GetInt(0x81))
	{
		m_pOwner->SendSysMsg("Sorry, this composing requires both Eudemons to have an ID.");
		return false;
	}
	if(!IsAlive() || !pOther->IsAlive())
	{
		m_pOwner->SendSysMsg("Sorry, a dead eudemon can't be composed.");
		return false;
	}
	CItem* pItem = m_pOwner->QueryPackage()->GetItemByType(1037160);
	if(!pItem)
	{
		m_pOwner->SendSysMsg("Sorry, this composing requires a red stone.");
		return false;
	}
	m_pOwner->SpendItem(pItem);

	OBJID idCard		= GetInt(0x81);
	OBJID idCardOther	= pOther->GetInt(0x81);
	SetInt(0x81, idCardOther, true);
	pOther->SetInt(0x81, idCard, true);
	MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Add(idCardOther, GetID(), GetItemID());
	MapGroup(m_idProcess)->GetOnlineEudemonMgr()->Add(idCard, pOther->GetID(), pOther->GetItemID());
	ResetLevel(true, false);
	SendAllAttrib(false);
	pOther->ResetLevel(true, false);
	pOther->SendAllAttrib(false);

	CMsgAction	msg;
	if(msg.Create(m_pOwner->GetID(), 0, 0, 0, 235, 1))
		SendMsg(&msg);
	return true;
}

bool CEudemon::RebuildMainLuck(CEudemon* pSacrifice)
{
	if(!m_pOwner || !pSacrifice)
		return false;
	if(!IsPart12() && !IsPart28())
	{
		m_pOwner->SendSysMsg("Sorry, please summon the major Eudemon you wish to compose first.");
		return false;
	}
	if(!pSacrifice->IsPart12())
	{
		m_pOwner->SendSysMsg("Sorry, please summon the minor Eudemon you wish to compose first.");
		return false;
	}
	if(!pSacrifice->IsHaveOperatorAble(7))
		return false;
	if((pSacrifice->GetType() % 1000) / 10 != (GetType() % 1000) / 10)
	{
		if(!pSacrifice->IsUniversal())
		{
			m_pOwner->SendSysMsg("Sorry, Eudemons of different types can't be composed.");
			return false;
		}
		if(!m_pOwner->GetItem(GetItemID()))
			return false;
		if(!((GetInt(0x0A) >> 1) & 1))
		{
			m_pOwner->SendSysMsg("Sorry, a major Eudemon of this type can't be composed with a universal Eudemon.");
			return false;
		}
	}
	if(GetLev() < 70)
	{
		m_pOwner->SendSysMsg("Sorry, your major Eudemon is below level 70. Unable to compose.");
		return false;
	}
	if(pSacrifice->GetLev() < 40)
	{
		m_pOwner->SendSysMsg("Sorry, this composing requires a level 40 minor Eudemon. The requirement is not met. Unable to compose.");
		return false;
	}
	int nLuck		= GetInt(0x77);
	int nLuckSac	= pSacrifice->GetInt(0x77);
	if(nLuckSac <= nLuck)
	{
		m_pOwner->SendSysMsg("Sorry, the minor Eudemon's luck does not exceed the major Eudemon's. Unable to perform Luck composing.");
		return false;
	}
	SetInt(0x77, nLuck + (int)((nLuckSac - nLuck + 0.5) * 0.8), true);

	DWORD dwKeep = 0;
	if(IsUniversal() && GetStarLevel() <= 15 && (pSacrifice->GetInt(0x68) & 0x3000000))
		dwKeep = pSacrifice->GetInt(0x68) & 0x3000000;

	int nStarSac = pSacrifice->GetInt(0x70);
	if(nStarSac >= 100)
		::DLogSave("sacrifice", "%s[%d] sacrified eudemon[id:%u][type:%u][star_lev:%u] to rebuild main [%u] %u",
					m_pOwner->GetName(), m_pOwner->GetID(), pSacrifice->GetID(), pSacrifice->GetItemType(), nStarSac, GetID(), ::TimeGet());

	m_pOwner->EraseItem(pSacrifice->GetItemID(), true, true);
	if(dwKeep)
		SetRelationBits(dwKeep, false);
	ResetLevel(true, false);
	SendAllAttrib(false);

	CMsgAction	msg;
	if(msg.Create(m_pOwner->GetID(), 0, 0, 0, 234, 1))
		SendMsg(&msg);
	return true;
}

bool CEudemon::LuckCompose(OBJID idGem)
{
	if(!m_pOwner)
		return false;
	if(GetInt(0x91))
		return false;
	CItem* pGem = m_pOwner->GetItem(idGem);
	if(!pGem)
		return false;
	if(!pGem->IsGemForUpLevel())
	{
		m_pOwner->SendSysMsg("Sorry, only a violet stone can be used for Luck composing with a Eudemon.");
		return false;
	}
	int nLuck = GetInt(0x77);
	if(nLuck < 70)
	{
		m_pOwner->SendSysMsg("Sorry, a eudemon whose luck is below 70 can only add its luck by Luck composing.");
		return false;
	}
	if(nLuck > 120)
	{
		m_pOwner->SendSysMsg("Sorry, this Eudemon's luck is already at its maximum.");
		return false;
	}
	if(!IsPart12())
	{
		m_pOwner->SendSysMsg("Sorry, please summon the Eudemon you wish to compose first.");
		return false;
	}
	if(!IsAlive())
	{
		m_pOwner->SendSysMsg("This Eudemon is dead. Unable to perform Luck composing.");
		return false;
	}
	if((int)GetLev() < 70)
	{
		m_pOwner->SendSysMsg("Sorry, Luck composing requires the Eudemon to be at least level 70.");
		return false;
	}
	if(!IsRebornOrEvolved())
	{
		m_pOwner->SendSysMsg("Sorry, this eudemon hasn't been evolved and reborn. It can't perform the luck composing.");
		return false;
	}

	int nChance = 30;
	if(nLuck >= 110)
	{
		if(pGem->GetInt(ITEMDATA_TYPE) % 10 != 9)
		{
			m_pOwner->SendSysMsg("Sorry, your Eudemon's luck is 110 or more. Use a Super violet stone for Luck composing.");
			return false;
		}
		nChance = 90;
	}
	IF_NOT(m_pOwner->SpendItem(pGem))
		return false;

	int nResult = 0;
	if(::RandGet(100) < nChance)
	{
		SetInt(0x77, nLuck + 1, true);
		ResetLevel(false, false);
		SendAllAttrib(false);
		nResult = 1;
	}
	else
	{
		if(nLuck >= 100)
		{
			ResetLevel(false, false);
			SendAllAttrib(false);
		}
		nResult = 2;
	}

	CMsgAction	msg;
	if(msg.Create(m_pOwner->GetID(), 0, 0, 0, 233, nResult))
		SendMsg(&msg);
	return true;
}

bool CEudemon::RebuildMainInit(CEudemon* pSacrifice)
{
	IF_NOT(pSacrifice)
	{
		m_pOwner->SendSysMsg("Sorry, please put in a suitable Eudemon as the minor Eudemon.");
		return false;
	}
	IF_NOT(m_pOwner)
		return false;
	if(!IsPart12() && !IsPart28())
	{
		m_pOwner->SendSysMsg("Sorry, please summon the major Eudemon you wish to compose first.");
		return false;
	}
	if(!pSacrifice->IsPart12())
	{
		m_pOwner->SendSysMsg("Sorry, please summon the minor Eudemon you wish to compose first.");
		return false;
	}
	if(!QueryItem())
		return false;
	if(!pSacrifice->QueryItem())
		return false;
	if(!pSacrifice->IsHaveOperatorAble(7))
		return false;
	if(!IsKindMatch(pSacrifice))
	{
		m_pOwner->SendSysMsg("Sorry, Eudemons of different kinds can't be composed.");
		return false;
	}
	if(GetLev() < 70)
	{
		m_pOwner->SendSysMsg("Sorry, your major Eudemon's level is too low. It must reach level 70 to be composed.");
		return false;
	}
	if(pSacrifice->GetLev() < 40)
	{
		m_pOwner->SendSysMsg("Sorry, your minor Eudemon's level is too low. It must reach level 40 to be composed.");
		return false;
	}

	int nAtkMin		= GetInitAtkMin()		- pSacrifice->GetInitAtkMin();
	int nAtkMax		= GetInitAtkMax()		- pSacrifice->GetInitAtkMax();
	int nMgcAtkMin	= GetInitMgcAtkMin()	- pSacrifice->GetInitMgcAtkMin();
	int nMgcAtkMax	= GetInitMgcAtkMax()	- pSacrifice->GetInitMgcAtkMax();
	int nDef		= GetInitDef()			- pSacrifice->GetInitDef();
	int nMgcDef		= GetInitMgcDef()		- pSacrifice->GetInitMgcDef();
	int nLife		= GetInitLife()			- pSacrifice->GetInitLife();
	if(nAtkMin >= 0 && nAtkMax >= 0 && nMgcAtkMin >= 0 && nMgcAtkMax >= 0 && nDef >= 0 && nMgcDef >= 0 && nLife >= 0)
	{
		m_pOwner->SendSysMsg("Sorry, your minor Eudemon's quality is too low to serve as the minor Eudemon.");
		return false;
	}
	int nKind = (GetItemType() % 1000) / 10;
	if((nKind == 70 || nKind == 71 || nKind == 46)
			&& nMgcAtkMin < 0 && nMgcAtkMax < 0 && nAtkMin >= 0 && nAtkMax >= 0 && nDef >= 0 && nMgcDef >= 0 && nLife >= 0)
	{
		m_pOwner->SendSysMsg("Sorry, only the minor Eudemon's initial M-atk exceeds the major's, but a warrior-type Eudemon's M-atk can't be raised. Unable to compose.");
		return false;
	}

	int nIncAtkMin = 0, nIncAtkMax = 0, nIncMgcAtkMin = 0, nIncMgcAtkMax = 0, nIncDef = 0, nIncMgcDef = 0, nIncLife = 0;
	if(nAtkMin < 0)
	{
		nIncAtkMin	= (50 - 75 * nAtkMin) / 100;
		nAtkMin		= GetInitAtkMin() + nIncAtkMin;
	}
	else
		nAtkMin		= GetInitAtkMin();
	if(nAtkMax < 0)
	{
		nIncAtkMax	= (50 - 75 * nAtkMax) / 100;
		nAtkMax		= GetInitAtkMax() + nIncAtkMax;
	}
	else
		nAtkMax		= GetInitAtkMax();
	if(nMgcAtkMin < 0 && !IsKindMatchAttr(pSacrifice, 45))
	{
		nIncMgcAtkMin	= (50 - 75 * nMgcAtkMin) / 100;
		nMgcAtkMin		= GetInitMgcAtkMin() + nIncMgcAtkMin;
	}
	else
		nMgcAtkMin		= GetInitMgcAtkMin();
	if(nMgcAtkMax < 0 && !IsKindMatchAttr(pSacrifice, 46))
	{
		nIncMgcAtkMax	= (50 - 75 * nMgcAtkMax) / 100;
		nMgcAtkMax		= GetInitMgcAtkMax() + nIncMgcAtkMax;
	}
	else
		nMgcAtkMax		= GetInitMgcAtkMax();
	if(nDef < 0)
	{
		nIncDef		= (50 - 75 * nDef) / 100;
		nDef		= GetInitDef() + nIncDef;
	}
	else
		nDef		= GetInitDef();
	if(nMgcDef < 0)
	{
		nIncMgcDef	= (50 - 75 * nMgcDef) / 100;
		nMgcDef		= GetInitMgcDef() + nIncMgcDef;
	}
	else
		nMgcDef		= GetInitMgcDef();
	if(nLife < 0)
	{
		nIncLife	= (50 - 75 * nLife) / 100;
		nLife		= GetInitLife() + nIncLife;
	}
	else
		nLife		= GetInitLife();

	DWORD dwKeep = 0;
	if(IsUniversal() && GetStarLevel() <= 15 && (pSacrifice->GetInt(0x68) & 0x3000000))
		dwKeep = pSacrifice->GetInt(0x68) & 0x3000000;

	int nStarSac = pSacrifice->GetInt(0x70);
	if(nStarSac >= 100)
		::DLogSave("sacrifice", "%s[%d] sacrified eudemon[id:%u][type:%u][star_lev:%u] to rebuild main [%u]",
					m_pOwner->GetName(), m_pOwner->GetID(), pSacrifice->GetID(), pSacrifice->GetItemType(), nStarSac, GetID());

	pSacrifice->GetID();
	m_pOwner->EraseItem(pSacrifice->GetItemID(), true, true);
	SetInt(0x84, nAtkMin * 100 + nAtkMax, false);
	SetInt(0x85, nMgcAtkMin * 100 + nMgcAtkMax, false);
	SetInt(0x86, nDef * 100 + nMgcDef, false);
	SetInt(0x87, nLife, false);
	if(dwKeep)
		SetRelationBits(dwKeep, false);
	ResetLevel(true, false);

	CMsgEudemonAttrib	msg;
	if(msg.Create(GetItemID(), 1))
	{
		BOOL bSuc = true;
		if(nIncAtkMin > 0)
			bSuc &= msg.Append(43, nIncAtkMin);
		if(nIncAtkMax > 0)
			bSuc &= msg.Append(44, nIncAtkMax);
		if(nIncMgcAtkMin > 0)
			bSuc &= msg.Append(45, nIncMgcAtkMin);
		if(nIncMgcAtkMax > 0)
			bSuc &= msg.Append(46, nIncMgcAtkMax);
		if(nIncDef > 0)
			bSuc &= msg.Append(47, nIncDef);
		if(nIncMgcDef > 0)
			bSuc &= msg.Append(48, nIncMgcDef);
		if(nIncLife > 0)
			bSuc &= msg.Append(49, nIncLife);
		IF_OK(bSuc)
			m_pOwner->SendMsg(&msg);
	}
	SendAllAttrib(false);

	CMsgAction	msgAction;
	if(msgAction.Create(GetID(), 0, 0, 0, 219, 1))
		SendMsg(&msgAction);
	return true;
}

void CEudemon::GetRebornRqr(int* pSacrificeLev, int* pStarLev, int* pFidelity, int* pDmgType)
{
	CRbnRqrData* pRqr = QueryRebornRqr();
	if(!pRqr)
		return;
	*pSacrificeLev	= pRqr->GetInt(RBNRQRDATA_SACRIFICE_LEV);
	*pStarLev		= pRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV);
	*pFidelity		= pRqr->GetInt(RBNRQRDATA_SACRIFICE_FIDELITY);
	int nDmgType	= pRqr->GetInt(RBNRQRDATA_SACRIFICE_DMG_TYPE);
	*pDmgType		= GetInt(0x78);
	if(!nDmgType || *pDmgType == 5)
		*pDmgType	= 0;
}

bool CEudemon::RebuildReborn(CEudemon* pSacrifice)
{
	IF_NOT(pSacrifice)
		return false;
	IF_NOT(m_pOwner)
		return false;
	if(!CanSacrificeTo(pSacrifice))
		return false;

	int nMinLev = 40;
	int nStar = GetStarLevel();
	if(nStar >= 5)
		nMinLev = 50;
	else if(nStar >= 10)
		nMinLev = 70;
	if(GetLev() < (DWORD)nMinLev)
		return false;

	CRbnRqrData* pRqr = QueryRebornRqr();
	IF_NOT(pRqr)
		return false;
	if(pSacrifice->GetLev() < (DWORD)pRqr->GetInt(RBNRQRDATA_SACRIFICE_LEV))
	{
		m_pOwner->SendSysMsg("Sorry, this composing requires a level %d minor Eudemon. The requirement is not met. Unable to compose.", pRqr->GetInt(RBNRQRDATA_SACRIFICE_LEV));
		return false;
	}
	if(pSacrifice->GetFidelity() < (DWORD)pRqr->GetInt(RBNRQRDATA_SACRIFICE_FIDELITY))
	{
		m_pOwner->SendSysMsg("Sorry, the minor Eudemon's loyalty is below %d.", pRqr->GetInt(RBNRQRDATA_SACRIFICE_FIDELITY));
		return false;
	}
	int nStarSac = pSacrifice->GetInt(0x70);
	if(pRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV) && nStarSac < pRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV))
	{
		m_pOwner->SendSysMsg("Sorry, the minor Eudemon's star mark is below %d.", pRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV));
		return false;
	}
	int nBonus = (nStarSac - pRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV)) * 100 / 300;
	if(nBonus > 50)
		nBonus = 50;
	else if(nBonus < 0)
		nBonus = 0;
	if(pRqr->GetInt(RBNRQRDATA_SACRIFICE_DMG_TYPE) && GetInt(0x78) != 5 && pSacrifice->GetInt(0x78) != 5
			&& GetInt(0x78) != pSacrifice->GetInt(0x78))
	{
		m_pOwner->SendSysMsg("Sorry, your main and minor eudemons are of different races.");
		return false;
	}

	int nChance = pRqr->GetInt(RBNRQRDATA_SUC_PERCENT);
	if(::RandGet(100) >= nChance && !pSacrifice->IsUniversal())
	{
		m_pOwner->SendSysMsg("What luck! The minor Eudemon did not vanish in this composing: it was reborn with the major Eudemon at level 1.");
		ResetLevel(true, false);
		SendAllAttrib(false);
		pSacrifice->ResetLevel(true, false);
		pSacrifice->SendAllAttrib(false);

		CMsgAction	msg;
		if(msg.Create(GetID(), nBonus, 0, 0, 215, 0))
		{
			IF_OK(m_pOwner)
				m_pOwner->SendMsg(&msg);
		}
		return false;
	}

	DWORD dwKeep = 0;
	if(IsUniversal() && GetStarLevel() <= 15 && (pSacrifice->GetInt(0x68) & 0x3000000))
		dwKeep = pSacrifice->GetInt(0x68) & 0x3000000;

	if(nStarSac >= 100)
		::DLogSave("sacrifice", "%s[%d] sacrified eudemon[id:%u][type:%u][star_lev:%u] to rebuild main [%u]",
					m_pOwner->GetName(), m_pOwner->GetID(), pSacrifice->GetID(), pSacrifice->GetItemType(), nStarSac, GetID());

	pSacrifice->GetID();
	m_pOwner->EraseItem(pSacrifice->GetItemID(), true, true);

	int nMode = 0;
	if(m_pOwner->HasEudRebornItemA())
		nMode = 1;
	else if(m_pOwner->HasEudRebornItemB())
		nMode = 2;
	bool bOk = RerollGrowRates(nBonus, nMode, 1);
	if(bOk)
	{
		if(nMode == 1)
			m_pOwner->SpendEudRebornItemA();
		else if(nMode == 2)
			m_pOwner->SpendEudRebornItemB();
	}
	if(dwKeep)
		SetRelationBits(dwKeep, false);
	ResetLevel(true, false);
	SendAllAttrib(false);

	CMsgAction	msg;
	if(msg.Create(m_pOwner->GetID(), nBonus, 0, 0, 215, bOk))
	{
		IF_OK(m_pOwner)
			m_pOwner->SendMsg(&msg);
	}
	return true;
}

int CEudemon::RandGrowRate(int nRate1, int nRate2, int nPercent, int nUnused, int* pStar, int nMode)
{
	int nMax = nRate1, nMin = nRate2;
	if(nRate1 < nRate2)
	{
		nMax = nRate2;
		nMin = nRate1;
	}
	*pStar = RandStar();
	if(nMode == 1)
		*pStar = 5;
	else if(nMode == 2)
		*pStar = 0;

	nMax = nMax * nPercent / 10000;
	nMin = nMin * nPercent / 10000;
	int nRange = nMax * 100 - nMin * 100;
	if(nRange == 0)
		return nMin;
	if(nMode == 1)
		return nMax;
	if(nMode == 2)
		return nMin;
	int nRand = ::RandGet(nRange + 100);
	int nStar = (int)(nRand * 5.0f / nRange + 0.5);
	if(nStar > 5)
		nStar = 5;
	*pStar = nStar;
	return nMin + nRand / 100;
}

int CEudemon::RandStar()
{
	int nStar = ::RandGet(3) + 3;
	if(nStar > 5)
		nStar = 5;
	else if(nStar < 3)
		nStar = 3;
	return nStar;
}

bool CEudemon::RerollGrowRates(int nBonus, int nMode, int nQueryType)
{
	IF_NOT(m_pOwner)
		return false;
	CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(GetItemType());
	IF_NOT(pEudemonRbnTypeData)
		return false;
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(GetItemType());
	IF_NOT(pGradeData)
		return false;

	m_pOwner->GetID();
	bool bChanged = false;
	int nRate = 10000;
	CItem* pItem = m_pOwner->GetItem(GetItemID());
	if(pItem)
	{
		CItemTypeData* pType = ItemType()->QueryItemType(pItem->GetInt(ITEMDATA_TYPE));
		if(pType)
		{
			nRate = pType->GetInt((ITEMTYPEDATA)0x21);
			if(nRate <= 0)
				nRate = 10000;
		}
	}
	nRate *= __max(nBonus + 100, 0);

	int setStar[7] = { 0, 0, 0, 0, 0, 0, 0 };
	if(pEudemonRbnTypeData->GetInt(1) > 0)
	{
		int nDeltaStdRate = pGradeData->GetInt(5) - pGradeData->GetInt(4);
		IF_NOT(nDeltaStdRate >= 0)
			return false;
		if(nDeltaStdRate != 0)
		{
			int nValue = GetInt(0x6B) - pGradeData->GetInt(4);
			CRbnRqrData* pRqr = QueryRbnRqr((int)(nValue * 100.0f / nDeltaStdRate));
			IF_NOT(pRqr)
				return false;
			DWORD dwAdd = RandGrowRate(pRqr->GetInt(RBNRQRDATA_MAX), pRqr->GetInt(RBNRQRDATA_MIN), nDeltaStdRate, pRqr->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[0], nMode);
			if(dwAdd < 1)
				dwAdd = 1;
			dwAdd = ::MulDivDword(dwAdd, nRate, 1000000);
			if(dwAdd < 1)
				dwAdd = 1;
			SetGrowInt(0x6B, GetInt(0x6B) + dwAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 29, dwAdd, nQueryType);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(pEudemonRbnTypeData->GetInt(2) > 0)
	{
		int nDeltaStdMaxRate = pGradeData->GetInt(0x11) - pGradeData->GetInt(0x10);
		int nDeltaStdMinRate = pGradeData->GetInt(0x0B) - pGradeData->GetInt(0x0A);
		IF_NOT(nDeltaStdMaxRate >= 0 && nDeltaStdMinRate >= 0)
			return false;
		if(nDeltaStdMaxRate != 0 && nDeltaStdMinRate != 0)
		{
			float fMax = (GetInt(0x6C) - pGradeData->GetInt(0x10)) * 100.0f / nDeltaStdMaxRate;
			float fMin = (GetInt(0x69) - pGradeData->GetInt(0x0A)) * 100.0f / nDeltaStdMinRate;
			CRbnRqrData* pRqrMax = QueryRbnRqr((int)fMax);
			IF_NOT(pRqrMax)
				return false;
			CRbnRqrData* pRqrMin = QueryRbnRqr((int)fMin);
			IF_NOT(pRqrMin)
				return false;
			DWORD dwAddMax = RandGrowRate(pRqrMax->GetInt(RBNRQRDATA_MAX), pRqrMax->GetInt(RBNRQRDATA_MIN), nDeltaStdMaxRate, pRqrMax->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[2], nMode);
			if(dwAddMax < 1)
				dwAddMax = 1;
			dwAddMax = ::MulDivDword(dwAddMax, nRate, 1000000);
			if(dwAddMax < 1)
				dwAddMax = 1;
			DWORD dwAddMin = RandGrowRate(pRqrMin->GetInt(RBNRQRDATA_MAX), pRqrMin->GetInt(RBNRQRDATA_MIN), nDeltaStdMinRate, pRqrMin->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[1], nMode);
			if(dwAddMin < 1)
				dwAddMin = 1;
			dwAddMin = ::MulDivDword(dwAddMin, nRate, 1000000);
			if(dwAddMin < 1)
				dwAddMin = 1;
			DWORD dwMax = GetInt(0x6C) + dwAddMax;
			DWORD dwMin = GetInt(0x69) + dwAddMin;
			SetGrowInt(0x6C, dwMax, false);
			if(dwMax >= dwMin)
				dwMax = dwMin;
			SetGrowInt(0x69, dwMax, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 31, dwAddMax, nQueryType);
			msg.Append(30, dwAddMin);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(pEudemonRbnTypeData->GetInt(3) > 0)
	{
		int nDeltaStdRate = pGradeData->GetInt(0x17) - pGradeData->GetInt(0x16);
		IF_NOT(nDeltaStdRate >= 0)
			return false;
		if(nDeltaStdRate != 0)
		{
			int nValue = GetInt(0x88) - pGradeData->GetInt(0x16);
			CRbnRqrData* pRqr = QueryRbnRqr((int)(nValue * 100.0f / nDeltaStdRate));
			IF_NOT(pRqr)
				return false;
			DWORD dwAdd = RandGrowRate(pRqr->GetInt(RBNRQRDATA_MAX), pRqr->GetInt(RBNRQRDATA_MIN), nDeltaStdRate, pRqr->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[3], nMode);
			if(dwAdd < 1)
				dwAdd = 1;
			dwAdd = ::MulDivDword(dwAdd, nRate, 1000000);
			if(dwAdd < 1)
				dwAdd = 1;
			SetGrowInt(0x88, GetInt(0x88) + dwAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 32, dwAdd, nQueryType);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(pEudemonRbnTypeData->GetInt(4) > 0)
	{
		int nDeltaStdMaxRate = pGradeData->GetInt(0x23) - pGradeData->GetInt(0x22);
		int nDeltaStdMinRate = pGradeData->GetInt(0x1D) - pGradeData->GetInt(0x1C);
		IF_NOT(nDeltaStdMaxRate >= 0 && nDeltaStdMinRate >= 0)
			return false;
		if(nDeltaStdMaxRate != 0 && nDeltaStdMinRate != 0)
		{
			float fMax = (GetInt(0x6D) - pGradeData->GetInt(0x22)) * 100.0f / nDeltaStdMaxRate;
			float fMin = (GetInt(0x6A) - pGradeData->GetInt(0x1C)) * 100.0f / nDeltaStdMinRate;
			CRbnRqrData* pRqrMax = QueryRbnRqr((int)fMax);
			IF_NOT(pRqrMax)
				return false;
			CRbnRqrData* pRqrMin = QueryRbnRqr((int)fMin);
			IF_NOT(pRqrMin)
				return false;
			DWORD dwAddMax = RandGrowRate(pRqrMax->GetInt(RBNRQRDATA_MAX), pRqrMax->GetInt(RBNRQRDATA_MIN), nDeltaStdMaxRate, pRqrMax->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[5], nMode);
			if(dwAddMax < 1)
				dwAddMax = 1;
			dwAddMax = ::MulDivDword(dwAddMax, nRate, 1000000);
			if(dwAddMax < 1)
				dwAddMax = 1;
			DWORD dwAddMin = RandGrowRate(pRqrMin->GetInt(RBNRQRDATA_MAX), pRqrMin->GetInt(RBNRQRDATA_MIN), nDeltaStdMinRate, pRqrMin->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[4], nMode);
			if(dwAddMin < 1)
				dwAddMin = 1;
			dwAddMin = ::MulDivDword(dwAddMin, nRate, 1000000);
			if(dwAddMin < 1)
				dwAddMin = 1;
			DWORD dwMax = GetInt(0x6D) + dwAddMax;
			DWORD dwMin = GetInt(0x6A) + dwAddMin;
			SetGrowInt(0x6D, dwMax, false);
			if(dwMax >= dwMin)
				dwMax = dwMin;
			SetGrowInt(0x6A, dwMax, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 34, dwAddMax, nQueryType);
			msg.Append(33, dwAddMin);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(pEudemonRbnTypeData->GetInt(5) > 0)
	{
		int nDeltaStdRate = pGradeData->GetInt(0x29) - pGradeData->GetInt(0x28);
		IF_NOT(nDeltaStdRate >= 0)
			return false;
		if(nDeltaStdRate != 0)
		{
			int nValue = GetInt(0x89) - pGradeData->GetInt(0x28);
			CRbnRqrData* pRqr = QueryRbnRqr((int)(nValue * 100.0f / nDeltaStdRate));
			IF_NOT(pRqr)
				return false;
			DWORD dwAdd = RandGrowRate(pRqr->GetInt(RBNRQRDATA_MAX), pRqr->GetInt(RBNRQRDATA_MIN), nDeltaStdRate, pRqr->GetInt(RBNRQRDATA_RAND_TYPE), &setStar[6], nMode);
			if(dwAdd < 1)
				dwAdd = 1;
			dwAdd = ::MulDivDword(dwAdd, nRate, 1000000);
			if(dwAdd < 1)
				dwAdd = 1;
			SetGrowInt(0x89, GetInt(0x89) + dwAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 35, dwAdd, nQueryType);
			SendMsg(&msg);
			bChanged = true;
		}
	}

	if(bChanged)
	{
		CMsgDataArray	msg;
		if(msg.Create(74, 7, (long*)setStar))
		{
			IF_OK(m_pOwner)
				m_pOwner->SendMsg(&msg);
		}
	}
	return bChanged;
}

bool CEudemon::TransferViceGrowRates(CEudemon* pSacrifice)
{
	IF_NOT(m_pOwner)
		return false;
	IF_NOT(pSacrifice)
		return false;
	CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(GetItemType());
	IF_NOT(pEudemonRbnTypeData)
		return false;

	m_pOwner->GetID();
	bool bChanged = false;
	int nDelta = 0;
	if(!(pEudemonRbnTypeData->GetInt(1) > 0))
	{
		nDelta = pSacrifice->GetInt(0x6B) - GetInt(0x6B);
		if(nDelta > 0)
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x6B, GetInt(0x6B) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 29, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(!(pEudemonRbnTypeData->GetInt(2) > 0))
	{
		nDelta = pSacrifice->GetInt(0x6C) - GetInt(0x6C);
		if(nDelta > 0 && !IsKindMatchAttr(pSacrifice, 31))
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetInt(0x6C, GetInt(0x6C) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 31, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
		nDelta = pSacrifice->GetInt(0x69) - GetInt(0x69);
		if(nDelta > 0 && !IsKindMatchAttr(pSacrifice, 30))
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x69, GetInt(0x69) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 30, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(!(pEudemonRbnTypeData->GetInt(3) > 0))
	{
		nDelta = pSacrifice->GetInt(0x88) - GetInt(0x88);
		if(nDelta > 0)
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x88, GetInt(0x88) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 32, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(!(pEudemonRbnTypeData->GetInt(4) > 0))
	{
		nDelta = pSacrifice->GetInt(0x6D) - GetInt(0x6D);
		if(nDelta > 0 && !IsKindMatchAttr(pSacrifice, 34))
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x6D, GetInt(0x6D) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 34, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
		nDelta = pSacrifice->GetInt(0x6A) - GetInt(0x6A);
		if(nDelta > 0 && !IsKindMatchAttr(pSacrifice, 33))
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x6A, GetInt(0x6A) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 33, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	if(!(pEudemonRbnTypeData->GetInt(5) > 0))
	{
		nDelta = pSacrifice->GetInt(0x89) - GetInt(0x89);
		if(nDelta > 0)
		{
			int nAdd = __max(nDelta * 75 / 100, 1);
			SetGrowInt(0x89, GetInt(0x89) + nAdd, false);
			CMsgEudemonAttrib	msg;
			msg.Create(GetItemID(), 35, nAdd, 1);
			SendMsg(&msg);
			bChanged = true;
		}
	}
	return bChanged;
}

void CEudemon::FormatStarText(char* pszBuf, LPCTSTR szOwner, LPCTSTR szEudemon, int nStar)
{
	static const char*	setText[]	= {
		"%s's eudemon %s has reached %d-star Super quality through composing. How glorious!",
		"The quality of %s's eudemon %s jumped to %d-star Super through composing. Congratulations!",
		"The quality of %s's eudemon %s rose to %d-star Super in one go. How enviable!",
		"The ancient oath is fulfilled and a great light is coming! After tireless efforts, %s's eudemon %s has reached %d-star Super quality!",
		"An ancient will lives on in overwhelming power: %s's eudemon %s has been composed to %d-star Super quality. Our warmest congratulations!",
		"Victory and hope are calling, and the power of the gods gathers: %s's eudemon %s shows the air of a king and has become %d-star Super!",
	};
	const int nSize = sizeof(setText) / sizeof(setText[0]);
	CHECK(nStar >= 20);
	int nIndex = (nStar - 20) / 10;
	if(nIndex >= 5)
		nIndex = 5;
	CHECK(nIndex >= 0 && nIndex < nSize);
	sprintf(pszBuf, setText[nIndex], szOwner, szEudemon, nStar);
}

void CEudemon::ResetLevel(bool bAddRebornTimes, bool bKeepMaxMete)
{
	CHECK(m_pOwner && m_pItem);

	EUDGROW_INFO	info;
	info.idEudemon	= GetID();
	info.dwType		= GetItemType();
	info.nOldValue	= 0;
	if(IsRebornOrEvolved())
		info.nOldValue	= GetInt(0x70);

	if(bKeepMaxMete)
	{
		DWORD dwMete = 0;
		CLevExpData* pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(pLevExp)
		{
			__int64 i64Need = pLevExp->GetInt64(LEVEXPDATA_EUDUPLEVEXP);
			if(i64Need < 1)
				i64Need = 1;
			__int64 i64Base = 100000;
			__int64 i64Exp = GetExp();
			dwMete = GetLev() * 100000 + (DWORD)::MulDivInt64(i64Exp, i64Base, i64Need);
		}
		else
			dwMete = GetLev() * 100000;
		if(dwMete <= (DWORD)GetInt(0x8A))
			dwMete = GetInt(0x8A);
		SetInt(0x8A, dwMete, false);
	}
	else
	{
		DWORD dwMete = 0;
		CLevExpData* pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(pLevExp)
		{
			__int64 i64Need = pLevExp->GetInt64(LEVEXPDATA_EUDUPLEVEXP);
			if(i64Need < 1)
				i64Need = 1;
			__int64 i64Base = 100000;
			__int64 i64Exp = GetExp();
			dwMete = GetLev() * 100000 + (DWORD)::MulDivInt64(i64Exp, i64Base, i64Need);
		}
		else
			dwMete = GetLev() * 100000;
		SetInt(0x8A, dwMete, false);
	}
	SetInt(0x6F, GetInt(0x87), false);
	SetInt64(0x7A, 0, false);
	SetInt(0x79, 1, false);
	ChangeEvolve(0);

	int i = 0;
	for(i = 0; i <= 4; i++)
	{
		if(GetTalent(i) == 0)
			break;
	}
	if(i <= 4)
	{
		int nHole = -1;
		if(RollTalentHole(&nHole, i, GetItemType(), GetInt(0x80)))
			OpenTalentHole(&nHole, m_pOwner, m_pItem);
	}
	FillTalentHole();

	GetInt(0x80);
	if(bAddRebornTimes)
	{
		int nLimit = GetRebornLimit();
		SetInt(0x80, __min(nLimit, GetInt(0x80) + 1), false);
	}

	int nOldStar	= GetInt(0x70);
	int nNewStar	= CalcStarLev(0, false);
	SetInt(0x70, nNewStar, true);
	info.nNewValue	= nNewStar;
	int nOldLev		= nOldStar / 100;
	if(nOldLev < 20 && nNewStar / 100 >= 20)
		AutoBindSoulContract();
	int nNewLev		= nNewStar / 100;
	if(nNewLev >= 20 && nNewLev - nOldLev >= 1)
	{
		char szMsg[1024] = "";
		FormatStarText(szMsg, m_pOwner->GetName(), GetStr(0x67), nNewLev);
		if(nNewLev >= 50)
		{
			CMsgTalk	msg;
			IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_GM))
				UserManager()->BroadcastMsg(&msg, NULL);
		}
		else
		{
			m_pOwner->BroadcastRoomMsg(szMsg, true);
		}

		CMsgItem	msg;
		if(msg.Create(GetItemID(), 107, nNewStar, m_pOwner->GetID()))
			m_pOwner->BroadcastRoomMsg(&msg, true);
		if(ActionSet()->GetObj(4401500))
			GameAction()->ProcessAction(4401500, m_pOwner, this ? QueryRole() : NULL, NULL, NULL, 0);
	}

	m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	if(IsRebornOrEvolved())
	{
		DynaSortMgr()->UpdateEudemon(this);
		CSyndicate* pSyn = m_pOwner->GetSyndicate();
		if(pSyn)
			pSyn->CheckRegister(m_pOwner, this, false);
	}
	info.pEudemon	= this;
	::EudemonGrowNotice(m_pOwner, &info);

	CTutor* pTutor = m_pOwner->QueryTutor();
	if(pTutor && pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		MK_USER_TUTOR_SHARE* pShare = m_pOwner->QueryTutorShare();
		if(pShare)
		{
			const STUDENTTYPE* pTypeInfo = StudentTypeSet()->QueryByLev(0, m_pOwner->GetLev());
			CHECK(pTypeInfo);
			float fMax = 100.0f / pTypeInfo->nRebornTimes;
			pShare->fShare	+= (fMax < nNewStar * 0.0002f + 1.0f) ? fMax : nNewStar * 0.0002f + 1.0f;
		}
	}
}

CRbnRqrData* CEudemon::QueryRebornRqr()
{
	CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(GetItemType());
	IF_NOT(pEudemonRbnTypeData)
		return NULL;
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(GetItemType());
	IF_NOT(pGradeData)
		return NULL;

	float fRate = 0;
	int nFactorCount = 0;
	if(pEudemonRbnTypeData->GetInt(1) > 0)
	{
		int nDelta = pGradeData->GetInt(5) - pGradeData->GetInt(4);
		IF_NOT(nDelta >= 0)
			return NULL;
		if(nDelta)
		{
			nFactorCount++;
			fRate = (GetInt(0x6B) - pGradeData->GetInt(4)) * 100.0f / nDelta;
		}
	}
	if(pEudemonRbnTypeData->GetInt(2) > 0)
	{
		int nDeltaMax = pGradeData->GetInt(0x11) - pGradeData->GetInt(0x10);
		IF_NOT(nDeltaMax >= 0)
			return NULL;
		int nDeltaMin = pGradeData->GetInt(0x0B) - pGradeData->GetInt(0x0A);
		IF_NOT(nDeltaMin >= 0)
			return NULL;
		float fMax = 0, fMin = 0;
		if(nDeltaMax)
			fMax = (GetInt(0x6C) - pGradeData->GetInt(0x10)) * 100.0f / nDeltaMax;
		if(nDeltaMin)
			fMin = (GetInt(0x69) - pGradeData->GetInt(0x0A)) * 100.0f / nDeltaMin;
		if(nDeltaMax && nDeltaMin)
			fRate += (fMin + fMax) * 0.5f;
		else
			fRate += fMin + fMax;
		nFactorCount++;
	}
	if(pEudemonRbnTypeData->GetInt(3) > 0)
	{
		int nDelta = pGradeData->GetInt(0x17) - pGradeData->GetInt(0x16);
		IF_NOT(nDelta >= 0)
			return NULL;
		if(nDelta)
		{
			nFactorCount++;
			fRate += (GetInt(0x88) - pGradeData->GetInt(0x16)) * 100.0f / nDelta;
		}
	}
	if(pEudemonRbnTypeData->GetInt(4) > 0)
	{
		int nDeltaMax = pGradeData->GetInt(0x23) - pGradeData->GetInt(0x22);
		IF_NOT(nDeltaMax >= 0)
			return NULL;
		int nDeltaMin = pGradeData->GetInt(0x1D) - pGradeData->GetInt(0x1C);
		IF_NOT(nDeltaMin >= 0)
			return NULL;
		float fMax = 0, fMin = 0;
		if(nDeltaMax)
			fMax = (GetInt(0x6D) - pGradeData->GetInt(0x22)) * 100.0f / nDeltaMax;
		if(nDeltaMin)
			fMin = (GetInt(0x6A) - pGradeData->GetInt(0x1C)) * 100.0f / nDeltaMin;
		if(nDeltaMax && nDeltaMin)
			fRate += (fMin + fMax) * 0.5f;
		else
			fRate += fMin + fMax;
		nFactorCount++;
	}
	if(pEudemonRbnTypeData->GetInt(5) > 0)
	{
		int nDelta = pGradeData->GetInt(0x29) - pGradeData->GetInt(0x28);
		IF_NOT(nDelta >= 0)
			return NULL;
		if(nDelta)
		{
			nFactorCount++;
			fRate += (GetInt(0x89) - pGradeData->GetInt(0x28)) * 100.0f / nDelta;
		}
	}
	IF_NOT(nFactorCount > 0)
		return NULL;
	return QueryRbnRqr((int)(fRate / nFactorCount));
}

CRbnRqrData* CEudemon::QueryRbnRqr(int nRate)
{
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(GetItemType());
	CHECKF(pGradeData);
	return EudemonRbnRqrSet()->QueryRbnRqr(pGradeData->GetInt(50), nRate + 1000);
}

void CEudemon::RebuildNotSupport()
{
	ASSERT(!"Not support now.");
}

int CEudemon::GetAdjustData(int nKind)
{
	CHECKF(m_pOwner);
	if(nKind != GetInt(0x78) && GetInt(0x78) != 5)
		return 0;
	int nSum1 = 0, nSum2 = 0, nSum3 = 0, nSum4 = 0;
	for(int i = 1; i < 13; i++)
	{
		CItem* pItem = m_pOwner->GetEquipItemByPos(i);
		if(pItem)
		{
			nSum1 += pItem->GetInt((ITEMDATA)0x11);
			nSum2 += pItem->GetInt((ITEMDATA)0x12);
			nSum3 += pItem->GetInt((ITEMDATA)0x13);
			nSum4 += pItem->GetInt((ITEMDATA)0x14);
		}
	}
	if(nKind == 1)
		return nSum1;
	else if(nKind == 2)
		return nSum2;
	else if(nKind == 3)
		return nSum3;
	else if(nKind == 4)
		return nSum4;
	else if(nKind == 5)
		ASSERT(!"DAMAGE_THUNDER");
	return 0;
}

int CEudemon::GetTypeDataByIndex(int nIndex)
{
	CHECKF(m_pOwner);
	return m_pOwner->GetTypeDataByIndex(nIndex);
}

void CEudemon::AddFidelity(int nAdd, bool bUpdate)
{
	int nOld = GetInt(0x7B);
	int nFidelity = nOld + nAdd;
	if(nFidelity >= 15000)
		nFidelity = 15000;
	nFidelity = __max(nFidelity, 0);
	if(nFidelity != nOld)
		SetInt(0x7B, nFidelity, bUpdate);
}

bool CEudemon::IsAlive()
{
	return !TestEffect(2) && GetLife() > 0;
}

void CEudemon::OnTimer(time_t tCurr, int* pTimerState)
{
	CAnalystTimer	timer(ANALYST_EUDEMON_ONTIMER);

	DWORD dwContractTime = GetContractTime();
	if(dwContractTime && dwContractTime <= ::TimeGet(TIME_MINUTE) / 100)
	{
		ClearRelationBits(8, false);
		SetInt(0x75, 0, false);
		SynchroAttrib(53, 0);
		if(m_pOwner)
		{
			OBJID setEudId[1];
			setEudId[0]	= GetID();
			CMsgDataArray	msgTime;
			IF_OK(msgTime.Create(_DATAARRAY_REMOVE_EUDGHOSTCONTRACT, 1, setEudId))
				m_pOwner->SendMsg(&msgTime);
		}
	}

	QueryTalent()->OnTimer(tCurr);

	DEBUG_TRY
	if (m_pBattleSystem && m_pBattleSystem->IsActived()
		&& m_tFight.ToNextTick(GetInterAtkRate() + m_nFightPause)
		&& (!QueryMagic() || !QueryMagic()->IsActive()))
	{
		CAnalystTimer	timerBattle(ANALYST_EUDONTIMERBATTLE);
		m_pBattleSystem->ProcAttack_Hand2Hand();
		m_nFightPause	= 0;
	}
	DEBUG_CATCH("CMonster ProcAttack_Hand2Hand")

	if (m_pMagic)
	{
		DEBUG_TRY
		m_pMagic->OnTimer(tCurr);
		DEBUG_CATCH("CMonster magic timer crash.")
	}

	DEBUG_TRY
	IStatusSet* pStatusSet = QueryStatusSet();
	for(int i = pStatusSet->GetAmount()-1; i >= 0; i--)
	{
		IStatus* pStatus = pStatusSet->GetObjByIndex(i);
		if(pStatus)
		{
			pStatus->OnTimer(tCurr);
			OBJID idStatus = pStatus->GetID();
			if(!pStatus->IsValid())
				pStatusSet->DelObj(idStatus);
		}
	}
	DEBUG_CATCH("eudemon magic poison")

	if(m_pOwner == NULL && !IsDeleted())
	{
		LOGERROR("Eudemon don't find owner! del self.");
		DelMonster(DEL_NOW);
	}

	if(m_tFidelity.ToNextTime())
	{
		int nFidelity = GetInt(0x7B);
		if(IsAlive() && nFidelity < 15000)
		{
			DWORD dwOld = GetFidelity();
			AddFidelity(IsOriOwner(m_pOwner) ? 10 : 5, false);
			if(dwOld != GetFidelity())
			{
				CMsgEudemonAttrib	msg;
				if(msg.Create(GetItemID(), 8, GetFidelity(), 1))
					SendMsg(&msg);
			}
		}
	}

	DEBUG_TRY
	if(m_tIncLife.ToNextTime())
	{
		if(IsAlive() && GetLife() < GetMaxLife(1))
			AddAttrib(_USERATTRIB_LIFE, (int)(GetMaxLife(1) * 10 / 100), true);
	}
	DEBUG_CATCH("CEudemon increase life")

	if(m_pEudemonData->IsNeedUpdate() && m_tSaveRecord.ToNextTime())
		m_pEudemonData->Update();
}

bool CEudemon::IsOriOwner(CUser* pUser)
{
	CHECKF(pUser);
	return strcmp(pUser->GetName(), GetStr(0x66)) == 0;
}

int CEudemon::GetPosX()
{
	if(IsShowAsOwner() && m_pOwner)
		return m_pOwner->GetPosX();
	return m_nPosX;
}

int CEudemon::GetPosY()
{
	if(IsShowAsOwner() && m_pOwner)
		return m_pOwner->GetPosY();
	return m_nPosY;
}

CGameMap* CEudemon::GetMap()
{
	if(IsShowAsOwner() && m_pOwner)
		return m_pOwner->GetMap();
	return CRole::GetMap();
}

int CEudemon::GetInitAtkMin()		{ return (GetInt(0x84) / 100) % 100; }
int CEudemon::GetInitAtkMax()		{ return GetInt(0x84) % 100; }
int CEudemon::GetInitMgcAtkMin()	{ return (GetInt(0x85) / 100) % 100; }
int CEudemon::GetInitMgcAtkMax()	{ return GetInt(0x85) % 100; }
int CEudemon::GetInitDef()			{ return (GetInt(0x86) / 100) % 100; }
int CEudemon::GetInitMgcDef()		{ return GetInt(0x86) % 100; }
int CEudemon::GetInitLife()			{ return GetInt(0x87); }

DWORD CEudemon::GetMaxLife(DWORD dwFlag)
{
	DWORD dwLife = GetInt(0x87) * 100 + (GetLev() - 1) * GetInt(0x6B);
	if((IsPart12() || IsShowAsOwner()) && m_pOwner)
	{
		if(m_pOwner->QueryEudemonOfficial() && m_pOwner->QueryEudemonOfficial()->GetPart3() > 0)
			dwLife += ::MulDiv(dwLife, m_pOwner->QueryEudemonOfficial()->GetPart3(), 1000);
	}
	return dwLife / 100;
}

DWORD CEudemon::GetMinAtk()			{ return (CEudemon::GetInitAtkMin() * 1000 + (GetLev() - 1) * GetInt(0x69)) / 1000; }
DWORD CEudemon::GetMaxAtk()			{ return (CEudemon::GetInitAtkMax() * 1000 + (GetLev() - 1) * GetInt(0x6C)) / 1000; }
DWORD CEudemon::GetMgcMinAtk()		{ return (CEudemon::GetInitMgcAtkMin() * 1000 + (GetLev() - 1) * GetInt(0x6A)) / 1000; }
DWORD CEudemon::GetMgcMaxAtk()		{ return (CEudemon::GetInitMgcAtkMax() * 1000 + (GetLev() - 1) * GetInt(0x6D)) / 1000; }
DWORD CEudemon::GetDefRaw()			{ return (CEudemon::GetInitDef() * 1000 + (GetLev() - 1) * GetInt(0x88)) / 1000; }

DWORD CEudemon::GetDef()
{
	CHECKF(m_pOwner);
	if((m_pOwner->GetProfessionByte() % 1000) / 10 == 1 && IsPart12())
	{
		DWORD dwMax = 0;
		for(int i = 0; i < m_pOwner->GetEudemonAmount(); i++)
		{
			CEudemon* pEudemon = m_pOwner->GetEudemonByIndex(i);
			if(pEudemon && pEudemon->IsPart12() && pEudemon->IsAlive() && pEudemon->GetDefRaw() > dwMax)
				dwMax = pEudemon->GetDefRaw();
		}
		return dwMax;
	}
	return GetDefRaw();
}

DWORD CEudemon::GetMagicDefRaw()	{ return (CEudemon::GetInitMgcDef() * 1000 + (GetLev() - 1) * GetInt(0x89)) / 1000; }

DWORD CEudemon::GetMagicDef()
{
	CHECKF(m_pOwner);
	if((m_pOwner->GetProfessionByte() % 1000) / 10 == 1 && IsPart12())
	{
		DWORD dwMax = 0;
		for(int i = 0; i < m_pOwner->GetEudemonAmount(); i++)
		{
			CEudemon* pEudemon = m_pOwner->GetEudemonByIndex(i);
			if(pEudemon && pEudemon->IsPart12() && pEudemon->IsAlive() && pEudemon->GetMagicDefRaw() > dwMax)
				dwMax = pEudemon->GetMagicDefRaw();
		}
		return dwMax;
	}
	return GetMagicDefRaw();
}

bool CEudemon::MoveToward(int nDir, bool bSync)				{ if(IsPart12()) return CRole::MoveToward(nDir, bSync); return false; }
void CEudemon::TransPos(int nPosX, int nPosY)				{ if(IsPart12()) CRole::TransPos(nPosX, nPosY); }
void CEudemon::JumpPos(int nPosX, int nPosY)				{ if(IsPart12()) CRole::JumpPos(nPosX, nPosY); }
bool CEudemon::SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction)	{ if(IsPart12()) return CRole::SyncTrackTo(nPosX, nPosY, nDir, dwAction); return false; }
void CEudemon::ActiveTransPos(int nPosX, int nPosY)			{ if(!IsPart12()) CRole::ActiveTransPos(nPosX, nPosY); }

int CEudemon::SetPos(OBJID idMap, int nPosX, int nPosY)
{
	CHECKF(m_pMap != NULL);
	if(idMap == ID_NONE)
		idMap = m_pMap->GetID();
	CGameMap* pMap = MapManager()->GetGameMap(idMap, true);
	if(pMap && nPosX >= 0 && nPosX < pMap->GetWidth() && nPosY >= 0 && nPosY < pMap->GetHeight())
	{
		m_nPosY	= nPosY;
		m_pMap	= pMap;
		m_nPosX	= nPosX;
		return 0;
	}
	LOGMSG("FLY map[%u]: illegal coordinates [%u][%u]!", idMap, nPosX, nPosY);
	return -1;
}

void CEudemon::ApplyTalents(int nMode)
{
	vector<int>	setTalent;
	int nTalent1 = GetInt(0x7C), nTalent2 = GetInt(0x7D), nTalent3 = GetInt(0x7E), nTalent4 = GetInt(0x82), nTalent5 = GetInt(0x83);
	if(nTalent1)
		setTalent.push_back(nTalent1);
	if(nTalent2)
		setTalent.push_back(nTalent2);
	if(nTalent3)
		setTalent.push_back(nTalent3);
	if(nTalent4)
		setTalent.push_back(nTalent4);
	if(nTalent5)
		setTalent.push_back(nTalent5);
	if(setTalent.size() == 0)
		return;

	for(UINT i = 0; i < setTalent.size(); i++)
		ApplyTalent(setTalent[i], nMode);
	if(m_nTalentBonus[0])
		AttachStatus(49, m_nTalentBonus[0] + 30100, 86400, 0, 0, 0, 0);
	if(m_nTalentBonus[1])
		AttachStatus(53, m_nTalentBonus[1] + 30100, 86400, 0, 0, 0, 0);
	if(m_nTalentBonus[2])
		AttachStatus(52, m_nTalentBonus[2] + 30100, 86400, 0, 0, 0, 0);
	if(m_nTalentBonus[3])
		AttachStatus(48, m_nTalentBonus[3] + 30100, 86400, 0, 0, 0, 0);
}

void CEudemon::ApplyTalent(int nTalent, int nMode)
{
	CHECK(nTalent != 0);
	memset(m_nTalentBonus, 0, sizeof(m_nTalentBonus));
	switch(nTalent)
	{
	case 1:		m_nTalentBonus[0]	+= 5;	break;
	case 2:		m_nTalentBonus[1]	+= 5;	break;
	case 3:		m_nTalentBonus[2]	+= 5;	break;
	case 9:		m_nTalentBonus[0]	+= 10;	break;
	case 10:	m_nTalentBonus[1]	+= 10;	break;
	case 11:	m_nTalentBonus[2]	+= 10;	break;
	case 17:	m_nTalentBonus[0]	+= 15;	break;
	case 18:	m_nTalentBonus[1]	+= 15;	break;
	case 19:	m_nTalentBonus[2]	+= 15;	break;
	case 7:		m_nTalentBonus[3]	+= 10;	break;
	case 15:	m_nTalentBonus[3]	+= 20;	break;
	case 23:	m_nTalentBonus[3]	+= 30;	break;
	case 8:		m_nTalentBonus[4]	= 10;	break;
	case 16:	m_nTalentBonus[4]	= 20;	break;
	case 24:	m_nTalentBonus[4]	= 30;	break;
	}
	switch(nMode)
	{
	case 1:
	case 2:
		AttachOwnerTalentStatus(nTalent);
		break;
	case 3:
	case 4:
		DetachOwnerTalentStatus(nTalent);
		break;
	}
}

int CEudemon::TalentToOwnerStatus(int nTalent)
{
	switch(nTalent)
	{
	case 32:	return 133;
	case 33:	return 134;
	case 34:	return 136;
	}
	return 256;
}

void CEudemon::AttachOwnerTalentStatus(int nTalent)
{
	CHECK(m_pOwner);
	int nStatus = TalentToOwnerStatus(nTalent);
	if(nStatus != 256 && !m_pOwner->QueryStatus(nStatus))
		m_pOwner->AttachStatus(nStatus, GetID(), 86400, 0, 0, 0, 0);
}

void CEudemon::DetachOwnerTalentStatus(int nTalent)
{
	CHECK(m_pOwner);
	int nStatus = TalentToOwnerStatus(nTalent);
	if(nStatus != 256 && m_pOwner->QueryStatus(nStatus))
		m_pOwner->DetachStatus(nStatus);
}

int CEudemon::MagicTypeAction(OBJID idMagicType, DWORD dw1, DWORD dw2, DWORD dw3)
{
	CHECKF(m_pOwner && idMagicType != ID_NONE);
	if(!QueryMagic())
		return 0;
	int nLimit = GetInt(0x7F);
	if(QueryMagic()->QuerySet()->GetAmount() >= nLimit)
	{
		m_pOwner->SendSysMsg("The Eudemon's skills are at their limit. Unable to learn new skills.");
		return 0;
	}
	if(!QueryMagic())
		return 0;
	return QueryMagic()->LearnMagic(idMagicType, dw1, dw2, dw3);
}

void CEudemon::SelfRoleAction(DWORD dw0, DWORD dw1, DWORD dw2)
{
	CHECK(!this->IsAlive());
	if(!QueryStatus(60))
		return;

	DWORD dwLev = GetLev();
	float fAdd = 0;
	if((int)dwLev <= 20)
		fAdd = 1.0f;
	else if((int)dwLev <= 50)
		fAdd = 0.1f;
	else if((int)dwLev <= 70)
		fAdd = 0.05f;
	else if((int)dwLev <= 90)
		fAdd = 0.0334f;
	else
		fAdd = 0.025f;
	double dProgress = (double)m_fRebornProgress + fAdd;	m_fRebornProgress = (float)dProgress;
	if(dProgress >= 0.999999f)
	{
		Reborn(true);
		return;
	}

	CMsgInteract	msg;
	float fMaxLife = (float)GetMaxLife(1);
	if(msg.Create(32, GetID(), ((IRole*)dw0)->GetID(), GetPosX(), GetPosY(), (USHORT)dw1, (USHORT)(int)(fMaxLife * GetRebornProgress())))
		BroadcastRoomMsg(&msg, true);
}

float CEudemon::GetRebornProgress()
{
	if(IsAlive())
		return 1.0f;
	return m_fRebornProgress;
}

void CEudemon::AddRebornProgress(float fAdd)
{
	double dProgress = (double)m_fRebornProgress + fAdd;	m_fRebornProgress = (float)dProgress;
	if(dProgress < 0.0)
		m_fRebornProgress = 0;
	if(m_fRebornProgress >= 1.0f)
	{
		Reborn(true);
		return;
	}

	CMsgInteract	msg;
	if(msg.Create(32, GetID(), 0, GetPosX(), GetPosY(), 1, (USHORT)(int)((double)GetMaxLife(1) * m_fRebornProgress)))
		BroadcastRoomMsg(&msg, true);
}

bool CEudemon::IsEudemonEquipQuery()
{
	CHECKF(m_pOwner);
	if(!m_pOwner->QueryStatus(150))
		return false;
	if(!QueryMagic())
		return false;
	QueryMagic()->AbortMagic(false);
	AttachStatus(150, 0, 86400, 0, 0, 0, 0);
	return true;
}

void CEudemon::EudemonEquipAction()
{
	if(QueryMagic())
		QueryMagic()->AbortMagic(false);
	DetachStatus(150);
}

bool CEudemon::IsUniversal()		{ int nKind = (GetItemType() % 1000) / 10; return nKind == 99 || nKind == 98; }
bool CEudemon::IsKind99()		{ int nKind = (GetItemType() % 1000) / 10; return nKind == 99; }
bool CEudemon::IsKind98()		{ int nKind = (GetItemType() % 1000) / 10; return nKind == 98; }
bool CEudemon::IsKind42or52()		{ int nKind = (GetItemType() % 1000) / 10; return nKind == 42 || nKind == 52; }

bool CEudemon::IsRebornOrEvolved()
{
	return GetInt(0x80) > 0 || GetEvolveLevel() > 0;
}

int CEudemon::GetStarLevel()
{
	int nStar = GetInt(0x70) / 100;
	return nStar < 0 ? 0 : nStar;
}

void CEudemon::FillAttrInfo(EUDEMON_ATTR_INFO* pInfo)
{
	CHECK(pInfo);
	pInfo->nInitLife			= GetInt(0x87);
	pInfo->nLifeGrowRate		= GetInt(0x6B);
	pInfo->nInitPhyAtkMin		= (GetInt(0x84) / 100) % 100;
	pInfo->nInitPhyAtkMax		= GetInt(0x84) % 100;
	pInfo->nPhyAtkGrowRate		= GetInt(0x69);
	pInfo->nPhyAtkGrowRateMax	= GetInt(0x6C);
	pInfo->nInitDef				= (GetInt(0x86) / 100) % 100;
	pInfo->nInitMgcDef			= GetInt(0x86) % 100;
	pInfo->nPhyDefGrowRate		= GetInt(0x88);
	pInfo->nInitMgcAtkMin		= (GetInt(0x85) / 100) % 100;
	pInfo->nInitMgcAtkMax		= GetInt(0x85) % 100;
	pInfo->nMgcAtkGrowRate		= GetInt(0x6A);
	pInfo->nMgcAtkGrowRateMax	= GetInt(0x6D);
	pInfo->nMgcDefGrowRate		= GetInt(0x89);
	pInfo->nLuck				= GetInt(0x77);
}

int CEudemon::CalcStarLev(SCORE_INFO* pScore, bool bUpdate)
{
	OBJID idType = GetItemType();
	CEudemonGradeData* pGradeData = EudemonGradeDataSet()->GetObj(idType);
	if(!pGradeData)
	{
		::DataLogSave("Type [%u] not found in cq_grade", GetItemType());
		return 0;
	}
	CEudemonRbnTypeData* pEudemonRbnTypeData = EudemonRbnTypeSet()->GetObj(idType);
	if(!pEudemonRbnTypeData)
	{
		::DataLogSave("table cq_eudemon_rbn_type [%u] not found.", GetItemType());
		return 0;
	}

	EUDEMON_ATTR_INFO	info;
	memset(&info, 0, sizeof(info));
	FillAttrInfo(&info);
	int nStar = ::CalcEudemonScore((idType % 1000) / 10, &info, GetInt(0x78), GetInt(0x80), GetInt(0x94), pGradeData, pEudemonRbnTypeData, pScore);
	if(nStar >= 11000)
	{
		::MyLogSave("gmlog/error_eudemon.log", "EUD_ATTR(%u) =\t  EUD_INIT_LIFE(%u) + EUD_LIFE_GROW_RATE(%u) ", GetID(), GetInt(0x87), GetInt(0x6B));
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ EUD_INIT_PHY(%u) + EUD_PHYATK_GROW_RATE(%u)", GetInt(0x84), GetInt(0x69));
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ EUD_PHYATK_GROW_RATE_MAX(%u) + EUD_INIT_DEF(%u)", GetInt(0x6C), GetInt(0x86));
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ EUD_PHYDEF_GROW_RATE(%u) + EUD_INIT_MAGIC(%u)", GetInt(0x88), GetInt(0x85));
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ EUD_MAGICATK_GROW_RATE(%u) + EUD_MAGICDEF_GROW_RATE(%u)", GetInt(0x6A), GetInt(0x89));
		::MyLogSave("gmlog/error_eudemon.log", "\t\t\t+ EUD_MAGICATK_GROW_RATE_MAX(%u)", GetInt(0x6D));
	}
	if(bUpdate && GetInt(0x70) != nStar)
	{
		SetInt(0x70, nStar, false);
		if(IsRebornOrEvolved())
		{
			SynchroAttrib(24, nStar);
			DynaSortMgr()->UpdateEudemonType(this, 40);
		}
	}
	return nStar;
}

DWORD CEudemon::GetLevTotal(DWORD dwFlags)
{
	if(m_pOwner && IsRebornOrEvolved())
		return GetLev() + m_pOwner->GetLevAddition(0);
	return GetLev();
}

DWORD CEudemon::GetLevAddition(DWORD dwFlags)
{
	if(m_pOwner && IsRebornOrEvolved())
		return m_pOwner->GetLevAddition(0);
	return 0;
}

bool CEudemon::SetTalent(BYTE nTalent, int nPosition)
{
	CHECKF(m_pOwner);
	CHECKF(nPosition >= TALENT1_POSITION && nPosition <= TALENT5_POSITION);
	for(int i = 0; i <= 4; i++)
	{
		if(GetTalent(i) == nTalent)
			return false;
	}

	int setTalentIdx[5] = { 0x7C, 0x7D, 0x7E, 0x82, 0x83 };
	CMyArray<int, 5>	setIdx(setTalentIdx, 5);
	SetInt(setIdx[nPosition], nTalent, true);

	CMsgEudemonAttrib	msg;
	if(msg.Create(GetItemID(), 14, GetInt(0x7C), 1))
	{
		msg.Append(15, GetInt(0x7D));
		msg.Append(16, GetInt(0x7E));
		msg.Append(17, GetInt(0x82));
		msg.Append(18, GetInt(0x83));
		m_pOwner->SendMsg(&msg);
	}
	CMsgItem	msgItem;
	if(msgItem.Create(GetID(), 44, m_pOwner->GetID(), nTalent))
		m_pOwner->BroadcastRoomMsg(&msgItem, true);
	QueryTalent()->AttachAllStatus();
	if(m_pTalent)
		m_pTalent->SetTalent(nPosition, nTalent);
	return true;
}

bool CEudemon::RollTalentGain(TALENTGAIN_INFO* pInfo, OBJID idGainType, int nArg)
{
	CHECKF(pInfo);
	pInfo->nKind		= -1;
	pInfo->nPart32		= -1;
	pInfo->idTalent		= -1;
	CTalentGainData* pData = TalentGainSet()->GetObj(idGainType);
	if(!pData)
	{
		::DataLogSave("cq_talentgain type[%u] not found.", idGainType);
		return false;
	}
	if(::RandGet(10000) >= pData->GetInt(2))
		return false;

	vector<int>	setWeight(3, 0);
	setWeight[0]	= pData->GetInt(4);
	setWeight[1]	= pData->GetInt(6);
	setWeight[2]	= pData->GetInt(8);
	int nIndex = WeightedPick(&setWeight, 10000);
	if(nIndex >= 0 && nIndex < 3)
	{
		int setCol[3] = { 3, 5, 7 };
		pInfo->idTalent	= pData->GetInt(setCol[nIndex]);
		pInfo->nKind	= 0;
		pInfo->nPart32	= 0;
		return true;
	}
	vector<int>	setType;
	int nAmount = CollectTalentTypes(&setType, idGainType, nArg, 1);
	if(nAmount > 0)
	{
		pInfo->nKind	= 1;
		pInfo->idTalent	= setType[::RandGet(nAmount)];
		pInfo->nPart32	= 0;
		return true;
	}
	return false;
}

int CEudemon::WeightedPick(vector<int>* pSet, int nTotal)
{
	if(pSet->empty())
		return -1;
	int nRand = ::RandGet(nTotal);
	int nSum = 0;
	UINT i = 0;
	for(i = 0; i < pSet->size(); i++)
	{
		nSum += (*pSet)[i];
		if(nRand < nSum)
			break;
	}
	return i;
}

bool CEudemon::RollTalentGainByRank(TALENTGAIN_INFO* pInfo, int nTalentPos, OBJID idType, int nDamageType)
{
	CHECKF(pInfo);
	CHECKF(nTalentPos >= 0 && nTalentPos < 5);
	pInfo->nKind		= -1;
	pInfo->nPart32		= -1;
	pInfo->idTalent		= -1;
	CTalentGainData* pData = TalentGainSet()->GetObj(idType - idType % 10);
	if(!pData)
	{
		::DataLogSave("cq_talentgain type[%u] not found.", idType);
		return false;
	}
	int setChanceCol[5] = { 9, 9, 10, 10, 11 };
	int nCol = setChanceCol[nTalentPos];
	if(::RandGet(10000) >= pData->GetInt(nCol))
		return false;
	int nRank = nCol - 8;
	CHECKF(nRank >= 1);
	int setCol[3] = { 6 * nRank + 6, 6 * nRank + 8, 6 * nRank + 10 };
	vector<int>	setWeight(3, 0);
	setWeight[0]	= pData->GetInt(setCol[0] + 1);
	setWeight[1]	= pData->GetInt(setCol[1] + 1);
	setWeight[2]	= pData->GetInt(setCol[2] + 1);
	int nIndex = WeightedPick(&setWeight, 10000);
	if(nIndex >= 0 && nIndex < 3)
	{
		pInfo->nKind	= 2;
		pInfo->idTalent	= pData->GetInt(setCol[nIndex]);
		pInfo->nPart32	= setCol[nIndex];
		return true;
	}
	vector<int>	setType;
	int nAmount = CollectTalentTypes(&setType, idType, nDamageType, nRank);
	if(nAmount > 0)
	{
		pInfo->idTalent	= setType[::RandGet(nAmount)];
		pInfo->nKind	= 3;
		pInfo->nPart32	= nTalentPos;
		return true;
	}
	return false;
}

bool CEudemon::GainTalent(TALENTGAIN_INFO* pInfo, CUser* pUser, CItem* pItem)
{
	CHECKF(pInfo);
	CHECKF(pUser && pItem);
	if(pInfo->idTalent == -1)
		return false;
	CEudemonData* pEudData = pItem->QueryEudemonData();
	CHECKF(pEudData);
	CTalentTypeData* pType = TalentTypeSet()->GetObj(pInfo->idTalent);
	if(!pType)
		return true;
	int nPos = GetTalentPosByIndex(pInfo->nPart32);
	CHECKF(nPos != -1);
	pEudData->SetInt(nPos, pInfo->idTalent);
	char szMsg[1024];	sprintf(szMsg, "%s's Eudemon %s has gained the talent %s.", pUser->GetName(), pItem->GetTypeName(), pType->GetStr(2));
	pUser->BroadcastRoomMsg(szMsg, true);
	return true;
}

int CEudemon::GetTalentPosByIndex(int nIndex)
{
	static const int setTalentPos[5] = { 24, 25, 26, 30, 31 };
	if(nIndex >= 0 && nIndex < 5)	return setTalentPos[nIndex];
	LOGERROR("GetTalentPosByIndex error param %u.", nIndex);	return -1;
}

bool CEudemon::FillTalentHole()
{
	int i = 0;
	for(i = 0; i <= 4; i++)
	{
		if(GetTalent(i) == 0xFF)
			break;
	}
	if(i > 4)
		return false;

	TALENTGAIN_INFO	info;
	info.nPart32		= -1;
	info.nKind		= -1;
	info.idTalent	= -1;
	RollTalentGainByRank(&info, i, GetItemType(), GetInt(0x78));
	if(info.idTalent != -1)
		SetTalent(info.idTalent, i);
	return true;
}

int CEudemon::CollectTalentTypes(vector<int>* pSet, OBJID idEudType, int nDamageType, int nRank)
{
	pSet->clear();
	for(int i = 0; i < TalentTypeSet()->GetAmount(); i++)
	{
		CTalentTypeData* pType = TalentTypeSet()->GetObjByIndex(i);
		if(!pType)
			continue;
		if((pType->GetInt(42) == nDamageType || pType->GetInt(42) == 0)
				&& pType->GetInt(41) == nRank
				&& (pType->GetInt(43) == (int)idEudType || pType->GetInt(44) == (int)idEudType || pType->GetInt(45) == (int)idEudType
					|| (pType->GetInt(43) == 0 && pType->GetInt(44) == 0 && pType->GetInt(45) == 0)))
			pSet->push_back(pType->GetID());
	}
	return pSet->size();
}

bool CEudemon::RollTalentHole(int* pInfo, int nHole, OBJID idType, int nRebornTimes)
{
	CHECKF(pInfo);
	CTalentGainData* pData = TalentGainSet()->GetObj(idType);
	if(!pData)
	{
		::DataLogSave("cq_talentgain type[%u] not found.", idType);
		return false;
	}
	int nChance = pData->GetInt(nHole + 30);
	if(::RandGet(10000) < nChance)
		*pInfo	= nHole;
	else if(nHole < 3 && nRebornTimes > 0 && nRebornTimes >= 10000 / nChance)
		*pInfo	= nHole;
	return true;
}

bool CEudemon::OpenTalentHole(int* pInfo, CUser* pUser, CItem* pItem)
{
	CHECKF(pInfo);
	CHECKF(pUser && pItem);
	CEudemonData* pEudData = pItem->QueryEudemonData();
	CHECKF(pEudData);
	int nHole = *pInfo;
	if(nHole == -1)
		return true;
	int nPos = GetTalentPosByIndex(nHole);
	CHECKF(nPos != -1);
	pEudData->SetInt(nPos, 0xFF);
	pUser->SendSysMsg("Your Eudemon %s can now master talent no. %d.", pItem->GetStr((ITEMDATA)0x65), nHole + 1);
	if(nHole == 3)
	{
		char szMsg[1024] = "";
		sprintf(szMsg, "%s's Eudemon %s can now master talent no. %d.", pUser->GetName(), pItem->GetStr((ITEMDATA)0x65), 4);
		pUser->BroadcastRoomMsg(szMsg, false);
	}
	else if(nHole == 4)
	{
		char szMsg[256] = "";
		sprintf(szMsg, "%s's Eudemon %s can now master talent no. %d.", pUser->GetName(), pItem->GetStr((ITEMDATA)0x65), 5);
		RoleManager()->BroadcastMapGroupMsg(szMsg, NULL);
	}
	return true;
}

void CEudemon::JoinChart(int nType, int nRank)
{
	if(nRank <= 0)
		return;
	if(GetInt(0x90) && m_pOwner && nType == 40 && nRank < m_infoChart.setRank[15] && nRank < 100)
	{
		int nOldRank = m_infoChart.setRank[15];
		CSyndicate* pSyn = m_pOwner->GetSyndicate();
		if(pSyn && pSyn->QueryTotemGroup())
			pSyn->QueryTotemGroup()->OnStarUp(m_pOwner, this, nRank, nOldRank - nRank);
	}
	switch(nType)
	{
	case 10:	case 11:	case 12:	case 13:	case 14:	case 15:	case 16:
		m_infoChart.setRank[nType - 10]	= nRank;
		break;
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:	case 26:
		m_infoChart.setRank[nType - 20 + 7]	= nRank;
		break;
	case 30:
		m_infoChart.setRank[14]	= nRank;
		break;
	case 40:
		m_infoChart.setRank[15]	= nRank;
		break;
	case 50:
		m_infoChart.setRank[16]	= nRank;
		break;
	case DSTYPE_EUD_OFFICIAL:
		m_infoChart.ucOfficialRank	= nRank;
		break;
	default:
		ASSERT(!"JoinChart::nType");
		return;
	}
	if(m_infoChart.ucBestRank == 0 || m_infoChart.ucBestRank > nRank
			|| (m_infoChart.ucBestRank == nRank && nType == 40 && m_infoChart.ucBestType != (BYTE)nType))
	{
		m_infoChart.ucBestType	= nType;
		m_infoChart.ucBestRank	= nRank;
	}
}

bool CEudemon::CancelOfficialChart(int nType)
{
	CHECKF(nType == DSTYPE_EUD_OFFICIAL);
	m_infoChart.ucOfficialRank	= 0;
	if(m_infoChart.ucBestType != DSTYPE_EUD_OFFICIAL)
		return false;
	RecalcBestChart();
	return true;
}

void CEudemon::RecalcBestChart()
{
	m_infoChart.ucBestType	= 0;
	m_infoChart.ucBestRank	= 0;
	int nType = 0;
	for(nType = 10; nType <= 16; nType++)
	{
		int nRank = GetChartRank(nType);
		if(nRank > 0 && nRank < m_infoChart.ucBestRank)
		{
			m_infoChart.ucBestType	= nType;
			m_infoChart.ucBestRank	= nRank;
		}
	}
	for(nType = 20; nType <= 26; nType++)
	{
		int nRank = GetChartRank(nType);
		if(nRank > 0 && nRank < m_infoChart.ucBestRank)
		{
			m_infoChart.ucBestType	= nType;
			m_infoChart.ucBestRank	= nRank;
		}
	}
	int nRank = GetChartRank(30);
	if(nRank > 0 && nRank < m_infoChart.ucBestRank)
	{
		m_infoChart.ucBestType	= 30;
		m_infoChart.ucBestRank	= nRank;
	}
	nRank = GetChartRank(40);
	if(nRank > 0 && nRank <= m_infoChart.ucBestRank)
	{
		m_infoChart.ucBestType	= 40;
		m_infoChart.ucBestRank	= nRank;
	}
	nRank = GetChartRank(50);
	if(nRank > 0 && nRank < m_infoChart.ucBestRank)
	{
		m_infoChart.ucBestType	= 50;
		m_infoChart.ucBestRank	= nRank;
	}
	nRank = GetChartRank(DSTYPE_EUD_OFFICIAL);
	if(nRank > 0 && nRank < m_infoChart.ucBestRank)
	{
		m_infoChart.ucBestType	= DSTYPE_EUD_OFFICIAL;
		m_infoChart.ucBestRank	= nRank;
	}
}

int CEudemon::GetChartRank(int nType)
{
	switch(nType)
	{
	case 10:	case 11:	case 12:	case 13:	case 14:	case 15:	case 16:
		return m_infoChart.setRank[nType - 10];
	case 20:	case 21:	case 22:	case 23:	case 24:	case 25:	case 26:
		return m_infoChart.setRank[nType - 20 + 7];
	case 30:
		return m_infoChart.setRank[14];
	case 40:
		return m_infoChart.setRank[15];
	case 50:
		return m_infoChart.setRank[16];
	case DSTYPE_EUD_OFFICIAL:
		return m_infoChart.ucOfficialRank;
	}
	ASSERT(!"CancelJoinDynaChart(nType)");
	return 0;
}

int CEudemon::GetStarRankValue()
{
	return CDynaSortMgr::RankToValue(m_infoChart.setRank[15]);
}

void CEudemon::SendChartInfo(CUser* pUser, bool bForce)
{
	if(!m_infoChart.ucBestType && !bForce)
		return;
	CMsgAction	msg;
	if(msg.CreateB(m_pOwner->GetID(), GetItemID(), m_infoChart.ucBestType, m_infoChart.ucBestRank, 0, 238, 0))
	{
		CUser* pTarget = pUser ? pUser : (CUser*)m_pOwner;
		pTarget->SendMsg(&msg);
	}
}

DWORD CEudemon::CalcChksum()
{
	CHECKF(m_pEudemonData);
	return m_pEudemonData->CalcChksum();
}

void CEudemon::SetLev(int nLev, bool bUpdate, bool bQuiet)
{
	CHECK(m_pOwner);
	SetInt(0x79, nLev, bUpdate);
	if(GetLev() >= 10 && (GetInt(0x68) & 1))
		ClearRelationBits(1, false);
	if(nLev > (int)m_pOwner->GetLev() + 9)
	{
		CallBack();
		m_pOwner->RefreshEudemon(GetItemID());
		if(!bQuiet)
		{
			char szCallStack[1024];
			::SysLogSave("error_eudemon", "Version:%u eudemon set lev over ten.%s", GetServerMajorVersion(), ::DumpCallStack(6, szCallStack, NULL));
		}
	}
}

void CEudemon::SetRelationBits(DWORD dwBits, bool bUpdate)
{
	CHECK(m_pOwner);
	DWORD dwOld = GetInt(0x68);
	DWORD dwNew = dwOld | dwBits;
	if(dwOld == dwNew)
		return;
	SetInt(0x68, dwNew, bUpdate);
	CMsgEudemonAttrib	msg;
	if(msg.Create(GetItemID(), 50, dwNew, 1))
		m_pOwner->SendMsg(&msg);
}

void CEudemon::ClearRelationBits(DWORD dwBits, bool bUpdate)
{
	CHECK(m_pOwner);
	DWORD dwOld = GetInt(0x68);
	DWORD dwNew = dwOld & ~dwBits;
	if(dwOld == dwNew)
		return;
	SetInt(0x68, dwNew, bUpdate);
	CMsgEudemonAttrib	msg;
	if(msg.Create(GetItemID(), 50, dwNew, 1))
		m_pOwner->SendMsg(&msg);
}

bool CEudemon::IsHaveOperatorAble(int nType)
{
	CHECKF(m_pOwner);
	if(nType >= 1 && nType <= 9)
	{
		OBJID idSyn = GetInt(0x90);
		if(idSyn)
		{
			if(m_pOwner->GetSynID() == idSyn)
				return false;
			ASSERT(!"IsHaveOperatorAble::UpdateSynID");
			SetSyndicateID(ID_NONE, true, true);
		}
	}
	switch(nType)
	{
	case 1:
		if(GetInt(0x68) & 0x7FFA)
			return false;
		if(GetStarLevel() >= 20)
			return false;
		if(m_pItem->GetValueForOwner(QueryOwnerUser()) >= 1350)
			return false;
		return !IsOwnerTopEudemon();
	case 2:
		return (GetInt(0x68) & 0x7FF5) == 0;
	case 3:
	case 4:
		if(GetInt(0x68) & 0x7FFD)
			return false;
		if(GetInt(0x91))
			return false;
		return !IsOwnerTopEudemon();
	case 5:
		if(GetInt(0x68) & 0x7FFD)
			return false;
		if(GetMaxLife(1) == 0)
			return false;
		if(GetInt(0x91))
			return false;
		return !IsOwnerTopEudemon();
	case 6:
		if(GetInt(0x68) & 0x3007FFD)
			return false;
		if(GetMaxLife(1) == 0)
			return false;
		if(GetInt(0x91))
			return false;
		return !IsOwnerTopEudemon();
	case 7:
		if((BYTE)GetInt(0x68) & 0x0D)
			return false;
		return GetInt(0x91) == 0;
	case 8:
		if((BYTE)GetInt(0x68) & 0x0C)
			return false;
		return GetInt(0x91) == 0;
	case 9:
		if(GetInt(0x68) & 0x300000C)
			return false;
		return GetInt(0x91) == 0;
	default:
		ASSERT(!"Not support type.");
		break;
	}
	return true;
}

bool CEudemon::IsEvil()
{
	CHECKF(m_pOwner);
	return m_pOwner->IsEvil();
}

bool CEudemon::SendSelfToBlock()
{
	CMsgEudemonInfo	msg;
	if(msg.Create(this, 0))
		BroadcastRoomMsg(&msg, true);

	if(m_idNpc >= 2000000000 && m_idNpc <= 3899999999)
	{
		CMsgAI_Player	msgAI;
		if(msgAI.Create(this ? QueryRole() : NULL))
			g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msgAI);
	}

	if(IsAlive() && m_bPart12 && m_bPart29 && (GetMap()->GetType() & 0x200) != 0 && QueryMagic())
	{
		IMagicData* pMagicData = QueryMagic()->FindMagic(m_dwPart30);
		if(pMagicData)
		{
			CMsgTrain msgTrain;
			IF_OK(msgTrain.Create(MSG_TRAIN_ATTACK, this->GetID(), this->GetTrainMagicType(), pMagicData->GetInt(MAGICDATA_LEVEL), this->GetTrainTargetId())) BroadcastRoomMsg(&msgTrain, true);	}	}
	return true;
}

bool CEudemon::IsOwnerTopEudemon()
{
	CHECKF(m_pOwner);
	if(m_pOwner->QueryUserData()->GetBusiness() == 0xFF)
		return false;
	if(IsUniversal())
		return false;
	if(!IsRebornOrEvolved())
		return false;
	if(GetStarLevel() <= 0)
		return false;

	int nStar = GetInt(0x70);
	int nBetter = 0;
	int nAmount = m_pOwner->GetEudemonAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = m_pOwner->GetEudemonByIndex(i);
		if(pEudemon && pEudemon->GetID() != GetID() && !pEudemon->IsUniversal() && pEudemon->GetInt(0x70) > nStar)
			nBetter++;
	}
	if(nBetter >= 3)
		return false;
	return true;
}

bool CEudemon::SetSyndicateID(OBJID idSyn, bool bUpdate, bool bSend)
{
	CHECKF(m_pOwner);
	SetInt(0x90, idSyn, bUpdate);
	if(bSend)
	{
		CMsgEudemonAttrib	msg;
		if(msg.Create(GetID(), 52, idSyn, 1))
			m_pOwner->SendMsg(&msg);
	}
	return true;
}

bool CEudemon::CanRide()
{
	CHECKF(m_pOwner);
	if(!IsAlive())
		return false;
	if(!((GetInt(0x0A) >> 2) & 1))
		return false;
	if(GetLev() > GetLev() + 9)
		return false;
	if(GetFidelity() < 100)
		return false;
	if(m_pOwner->QueryStatus(164) || m_pOwner->QueryStatus(172) || m_pOwner->QueryStatus(174) || m_pOwner->QueryStatus(184) || m_pOwner->QueryStatus(150))
		return false;
	CGameMap* pMap = m_pOwner->GetMap();
	if(!pMap)
		return false;
	if((pMap->GetType() >> 16) & 1)
		return false;
	if(pMap->IsInRegionType(0x40, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
		return false;
	BYTE ucStar = GetStarLevel();
	if(ucStar < 10)
		return false;
	EUD_CHART_INFO* pChart = QueryChartInfo();
	if(pChart && pChart->ucBestRank == 1)
		return true;
	if(pMap->IsInRegionType(1, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && ucStar < 25)
		return false;
	if(pMap->IsInRegionType(0x80, m_pOwner->GetPosX(), m_pOwner->GetPosY()) && ucStar < 35)
		return false;
	return true;
}

OBJID CEudemon::GetOwnerID()
{
	CHECKF(m_pOwner);
	return m_pOwner->GetID();
}

int CEudemon::GetRebornLimit()
{
	CItem* pItem = QueryItem();
	CHECKF(pItem);
	CEudemonData* pEudData = pItem->QueryEudemonData();
	CHECKF(pEudData);
	return pEudData->GetRebornLimit();
}

void CEudemon::AutoBindSoulContract()
{
	CHECK(m_pOwner);
	if(m_pOwner->QueryUserData()->GetBusiness() == 0xFF)
		return;
	if(GetStarLevel() < 20)
		return;
	if((GetInt(0x68) >> 3) & 1)
		return;
	int nKind = (GetType() / 10) % 100;
	if(nKind == 98 || nKind == 99)
		return;
	if(GetInt(0x91))
		return;
	if(GetContractTime() > ::TimeGet(TIME_MINUTE) / 100)
		return;
	SetRelationBits(8, false);
	SetInt(0x75, 0, false);
	m_pOwner->SendMessageBox("For safety, %s has a Soul Blood Pact: no trade, sale, drop, egg swap or use as a minor.", GetName());
}

void CEudemon::SyncLife(bool bSend)
{
	CHECK(m_pOwner);
	int nCurLife = GetLife();
	int nMaxLife = GetMaxLife(1);
	if(nCurLife > nMaxLife)
	{
		SetInt(0x6F, nMaxLife, false);
		nCurLife = nMaxLife;
	}
	if(bSend)
	{
		CMsgEudemonAttrib	msg;
		IF_OK(msg.Create( this->GetItemID(), EUDATTR_LIFE, nCurLife, EUDATTRI_QUERY_SELF))
		{
			msg.Append(7, nMaxLife);
			m_pOwner->SendMsg(&msg);
		}
	}
}

bool CEudemon::CanAddCinnabar()
{
	int nCinnabar	= GetInt(EUD_CINNABAR);
	int nStar		= GetInt(EUD_STAR_LEV);
	int nLev		= GetLev();
	if(!IsAlive())
		return false;
	if(nCinnabar >= 1000)
		return false;
	if(IsUniversal())
	{
		if(nCinnabar <= 300)
			return nStar >= 3500 && nLev >= 70;
		else if(nCinnabar <= 600)
			return nStar >= 4000 && nLev >= 70;
		else if(nCinnabar <= 900)
			return nStar >= 4500 && nLev >= 70;
		else
			return nStar >= 5500 && nLev >= 70;
	}
	else
	{
		if(nCinnabar <= 300)
			return GetInt(EUD_REBORN_TIMES) >= 5 && nLev >= 50;
		else if(nCinnabar <= 600)
			return nStar >= 2000 && nLev >= 70;
		else if(nCinnabar <= 900)
			return nStar >= 3500 && nLev >= 70;
		else
			return nStar >= 5500 && nLev >= 70;
	}
}

bool CEudemon::IsFreeForCinnabar()
{
	if(!IsAlive())
		return false;
	if(GetLev() < 40)
		return false;
	if(GetInt(EUD_RELATIONSHIP) & 0x7FFE)
		return false;
	if(GetInt(EUD_PLUNDER))
		return false;
	CSyndicate* pSyn = m_pOwner->GetSyndicate();
	if(pSyn && pSyn->QueryTotemGroup() && pSyn->QueryTotemGroup()->FindAnyPole(GetID()))
		return false;
	return true;
}

bool CEudemon::AddCinnabar(OBJID setIdEudemon[], int nAmount)
{
	CHECKF(m_pOwner);
	CHECKF(nAmount >= 1);
	if(!CanAddCinnabar())
		return false;
	int n99 = 0, n98 = 0, nStar99 = 0, nStar98 = 0, n98Star12 = 0, n98Star19 = 0;
	int i;
	for(i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonByID(setIdEudemon[i]);
		if(!pEudemon || !pEudemon->IsFreeForCinnabar())
			return false;
		int nStar = pEudemon->GetStarLevel();
		if(pEudemon->IsKind99())
		{
			n99++;
			if(nStar99 <= 0 || nStar99 >= nStar)
				nStar99 = nStar;
		}
		else if(pEudemon->IsKind98())
		{
			n98++;
			if(nStar98 <= 0 || nStar98 >= nStar)
				nStar98 = nStar;
			if(nStar >= 12)
				n98Star12++;
			if(nStar >= 19)
				n98Star19++;
		}
	}
	if(!CinnabarBonus(GetInt(EUD_CINNABAR), n99, n98, nStar99, nStar98, n98Star12, n98Star19))
		return false;

	for(i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonByID(setIdEudemon[i]);
		if(pEudemon)
			m_pOwner->EraseItem(pEudemon->GetItemID(), true, true);
	}
	int nCinnabar = GetInt(EUD_CINNABAR);
	int nNext = 0;
	if(CinnabarNext(nCinnabar, &nNext))
		SetInt(EUD_CINNABAR, nNext, false);
	else
		LOGERROR("Invalid cinnabar:%u user_id:%u eudemon_id:%u", nCinnabar, m_pOwner->GetID(), GetID());
	ResetLevel(true, true);
	SendAllAttrib(false);

	long setData[2] = { (long)GetID(), 1 };
	CMsgDataArray	msg;
	if(msg.Create(_DATAARRAY_EUDEMON_SKILL, 2, setData))
		m_pOwner->SendMsg(&msg);
	return true;
}

static const int	s_setCinnabarStep[71] = { 0, 80, 150, 210, 260, 300, 324, 348, 372, 394, 416, 438, 458, 478, 498, 516, 534, 552, 568, 584,
		600, 610, 620, 630, 640, 650, 660, 670, 680, 690, 700, 710, 720, 730, 740, 750, 760, 770, 780, 790, 800, 810, 820, 830, 840, 850,
		860, 870, 880, 890, 900, 905, 910, 915, 920, 925, 930, 935, 940, 945, 950, 955, 960, 965, 970, 975, 980, 985, 990, 995, 1000 };
bool CEudemon::CinnabarNext(int nCinnabar, int* pNext)
{
	for(int i = 0; i < 70; i++)
	{
		if(s_setCinnabarStep[i] == nCinnabar)
		{
			*pNext = s_setCinnabarStep[i + 1];
			return true;
		}
	}
	return false;
}

bool CEudemon::CinnabarBonus(int nCinnabar, int n99, int n98, int nStar99, int nStar98, int n98Star12, int n98Star19)
{
	int nNeed99 = 0, nNeed98 = 0, nNeedStar99 = 0, nNeedStar98 = 0, nNeed12 = 0, nNeed19 = 0;
	if(nCinnabar >= 980)		{ nNeed98 = 6; nNeed12 = 6; nNeed19 = 6; }
	else if(nCinnabar >= 960)	{ nNeed98 = 6; nNeed12 = 6; nNeed19 = 4; }
	else if(nCinnabar >= 940)	{ nNeed98 = 6; nNeed12 = 6; nNeed19 = 3; }
	else if(nCinnabar >= 920)	{ nNeed98 = 6; nNeed12 = 6; nNeed19 = 2; }
	else if(nCinnabar >= 900)	{ nNeed98 = 5; nNeed12 = 5; nNeed19 = 2; }
	else if(nCinnabar >= 850)	{ nNeed99 = 3; nNeed98 = 2; nNeedStar99 = 6; }
	else if(nCinnabar >= 800)	{ nNeed99 = 2; nNeed98 = 3; nNeedStar99 = 6; }
	else if(nCinnabar >= 750)	{ nNeed99 = 2; nNeed98 = 2; nNeedStar99 = 6; }
	else if(nCinnabar >= 700)	{ nNeed99 = 1; nNeed98 = 3; nNeedStar99 = 6; }
	else if(nCinnabar >= 650)	{ nNeed99 = 1; nNeed98 = 2; nNeedStar99 = 6; }
	else if(nCinnabar >= 600)	nNeed98 = 3;
	else if(nCinnabar >= 552)	nNeed99 = 2;
	else if(nCinnabar >= 498)	nNeed99 = 2;
	else if(nCinnabar >= 438)	nNeed99 = 2;
	else if(nCinnabar >= 372)	nNeed99 = 2;
	else if(nCinnabar >= 300)	nNeed99 = 2;
	else if(nCinnabar >= 260)	nNeed99 = 1;
	else if(nCinnabar >= 210)	nNeed99 = 1;
	else if(nCinnabar >= 150)	nNeed99 = 1;
	else if(nCinnabar >= 80)	nNeed99 = 1;
	else if(nCinnabar >= 0)		nNeed99 = 1;
	return n99 == nNeed99 && n98 == nNeed98 && nStar99 >= nNeedStar99 && nStar98 >= nNeedStar98 && n98Star12 >= nNeed12 && n98Star19 >= nNeed19;
}

void CEudemon::AddLuck(int nValue)
{
	CHECK(nValue < 255);
	CHECK(m_pOwner);
	EUDGROW_INFO	info;
	info.idEudemon	= GetID();
	info.dwType		= GetItemType();
	info.nOldValue	= GetInt(0x70);
	int nLuck = GetLuck() + nValue;
	if(nLuck >= 255)
		nLuck = 255;
	SetInt(0x77, nLuck, true);
	CalcStarLev(0, true);
	SynchroAttrib(13, nLuck);
	if(m_pOwner)
		m_pOwner->QueryEudemonOfficial()->UpdateEudemon(this);
	info.nNewValue	= GetInt(0x70);
	info.pEudemon	= this;
	::EudemonGrowNotice(m_pOwner, &info);
}
