#include "AllMsg.h"
#include "GameObj.h"
#include "Magic.h"
#include "MapGroup.h"
#include "StatusOnce.h"
#include "StatusMore.h"
#include "RoleManager.h"
#include "AiNpc.h"
#include "MsgMagicInfo.h"
#include "MsgFlushExp.h"
#include "MsgMagicEffect.h"
#include "MsgInteract.h"
#include "MsgMagicIntone.h"
#include "MsgAction.h"
#include "User.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "EudemonOfficial.h"
#include "GameMap.h"
#include "MyStack.h"
#include "Npc.h"
#include "GameConfig.h"
#include "UserManager.h"
#include "DisdainDataSet.h"
#include "VariableSet.h"
#include "NewTrainMgr.h"
#include "MsgTrain.h"
char			szMagicTable[] = _TBL_MAGIC;
const OBJID		MIN_TEMPORARY_MAGICID	= (DWORD)40*10000*10000 + 1;
long			CMagic::m_lockNextID	= (long)MIN_TEMPORARY_MAGICID;
unsigned char	Prof2MaskTable[] = {
	10,
	11,
	20,
	21,
	30,
	31,
};

const int	MAX_USER_PROFS = sizeof(Prof2MaskTable)/sizeof(Prof2MaskTable[0]);
const DWORD MASK_ALLPROF	= 0;
DWORD	Prof2Mask(int nProf)
{
	for(int i = 0; i < MAX_USER_PROFS; i++)
		if(Prof2MaskTable[i] == nProf)
			return 1 << i;
	return 0;
}

struct UNION_INFO	{ OBJID idMagicType; vector<int> setEudemonIndex; };
struct UNION_MAGIC_INFO	{ OBJID idMagicType; int nEudemonIndex; };
struct UNION_LEVEL_INFO	{ OBJID idMagicType; int nLevel; };
class CUnionInfoSet
{ public:	virtual ~CUnionInfoSet()		{ for(int i = 0; i < m_set.size(); i++) { UNION_INFO* pInfo = m_set.at(i); if(pInfo) delete pInfo; } }	vector<UNION_INFO*>	m_set; };
inline int CalcUnionLevel(OBJID idMagicType, const vector<UNION_LEVEL_INFO>& setLevel)
{
	int nLevel = 0;
	CHECKF(idMagicType != ID_NONE);

	int nLoop = 0;
	for(int i = 0; i < setLevel.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 10)
		if(setLevel[i].idMagicType == idMagicType)
			nLevel += setLevel[i].nLevel + 1;
	}
	return nLevel - 1;
}
MYHEAP_IMPLEMENTATION(CMagicData,s_heap)
CMagicData::~CMagicData()
{
	SAFE_RELEASE (m_pData);
}

IMagicData* IMagicData::CreateNew()
{
	return CMagicData::CreateNew();
}

bool CMagicData::Create(IRecordset* pDefaultRecord, OBJID idNewKey)
{
	m_pData	= CMagicDataBase::CreateNew();
	if (m_pData && m_pData->Create(pDefaultRecord, idNewKey))
	{
		return true;
	}

	SAFE_RELEASE (m_pData);
	return false;
}

bool CMagicData::Create(IRecordset* pRecordset)
{
	m_pData	= CMagicDataBase::CreateNew();
	if (m_pData && m_pData->Create(pRecordset))
	{
		SetDelay(0);
		return true;
	}

	SAFE_RELEASE (m_pData);
	return false;
}

bool CMagicData::Create(ST_MAGIC_DATA* pMagicData)
{
	ASSERT(!"CMagicData::Create(ST_MAGIC_DATA* pMagicData)");
	return false;
}

int CMagicData::GetInt(MAGICDATA nDataName)
{
	CHECKF (m_pData);

	if(m_pType == NULL)
	{
		IF_NOT(FindType())
		{
			::DataLogSave("Magic type not found. type[%d],level[%d]", m_pData->GetInt(MAGICDATA_TYPE), m_pData->GetInt(MAGICDATA_LEVEL));
			return false;
		}
	}

	if(nDataName < MAGICTYPEDATA_OFFSET)
		return m_pData->GetInt(nDataName);

	return m_pType->GetInt((MAGICTYPEDATA)(nDataName - MAGICTYPEDATA_OFFSET));
}

void CMagicData::SetInt(MAGICDATA idx, int nData)
{
	ASSERT(idx < MAGICTYPEDATA_OFFSET);

	m_pData->SetInt(idx, nData);

	if(idx == MAGICDATA_LEVEL)
	{
		CHECK(FindType());
	}
}

bool CMagicData::FindType()
{
	m_pType = CMagic::FindMagicType(m_pData->GetInt(MAGICDATA_TYPE), m_pData->GetInt(MAGICDATA_LEVEL));
	return (m_pType != NULL);
}

bool CMagicTempData::FindType()
{
	m_pType = CMagic::FindMagicType(m_data.usType, m_data.usLevel);
	return (m_pType != NULL);
}

MYHEAP_IMPLEMENTATION(CMagic,s_heap)
CMagic::CMagic(PROCESS_ID idProcess, IRole* pRole)
	: m_nMagicState(MAGICSTATE_NONE), m_nApplyTimes(0), m_bTargetLocked(false)
{
	ASSERT (pRole);

	m_idProcess = idProcess;
	m_pOwner		= pRole;

	m_setData	= CMagicSet::CreateNew(true);
	m_setTempMagic	= CMagicSet::CreateNew(true);
	m_pMagic	= NULL;

	m_nRawDelay = 800;

	m_tDelay.SetInterval(m_nRawDelay);
	m_nDelay	= m_nRawDelay;
	m_dwAcupointTime	= 0;

	m_tIntone.Clear();
	m_tApply.Clear();
	m_bTempMagic	= false;
}

CMagic::~CMagic()
{
	SAFE_RELEASE(m_setData);
	SAFE_RELEASE(m_setTempMagic);
}

int CMagic::GetDieMode()
{
	return HitByMagic()?DIE_MAGIC:(m_pOwner->IsBowman()?DIE_ARROWSHOOT:DIE_NORMAL);
}

CMagic* CMagic::CreateNew(PROCESS_ID idProcess, IRole* pRole)
{
	CHECKF (pRole);

	CMagic* pMagic = new CMagic(idProcess, pRole);
	CHECKF(pMagic);

	pMagic->m_idProcess = idProcess;
	pMagic->m_pOwner		= pRole;

	return pMagic;
}

bool CMagic::CreateAll()
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(m_setData);
	CHECKF(m_pOwner);

	SQLBUF	szSQL;
#ifdef	PALED_DEBUG_X
	sprintf(szSQL, "SELECT * FROM %s WHERE ownerid=%u && unlearn=0 XXXXXXXX", _TBL_MAGIC, m_pOwner->GetID());
#else
	sprintf(szSQL, "SELECT * FROM %s WHERE ownerid=%u && unlearn=0", _TBL_MAGIC, m_pOwner->GetID());
#endif
	CHECKF(m_setData->Create(szSQL, Database()));

	return true;
}

bool CMagic::CreateAll(IRecordset* pRes)
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(m_setData);
	CHECKF(m_pOwner);

	CHECKF(m_setData->Create(pRes));

	return true;
}

bool CMagic::SendInfoToClient(IRole* pTarget)
{
	for(int i = m_setData->GetAmount()-1; i >= 0; i--)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_TYPE))
		{
			if(!IsWeaponMagic(pData->GetInt(MAGICDATA_TYPE)))
			{
				if(CMagic::FindMagicType(pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL)))
				{
					if ((pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
					{
						CMsgMagicInfo msg;
						IF_OK(msg.Create(m_pOwner->GetID(),
										pData->GetInt(MAGICDATA_TYPE),
										pData->GetInt(MAGICDATA_LEVEL),
										pData->GetInt(MAGICDATA_EXP)))
							pTarget->SendMsg(&msg);
					}
				}
				else
				{
					LOGWARNING("A character learned an illegal magic: [%s][%d].", m_pOwner->GetName(), m_pOwner->GetID());
					m_setData->DelObj(pData->GetID());
				}
			}
		}
		else
		{
			LOGWARNING("A character learned an illegal magic: [%s][%d]", m_pOwner->GetName(), m_pOwner->GetID());
		}
	}

	return true;
}

bool CMagic::SaveInfo()
{
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		IF_OK(pData)
		{
			if(!IsWeaponMagic(pData->GetInt(MAGICDATA_TYPE)))
				pData->Update();
		}
	}
	return true;
}

bool CMagic::GetInfoByIndex(MagicInfoStruct* pInfo, int idx)
{
	CHECKF(pInfo);
	CHECKF(idx >= 0 && idx < m_setData->GetAmount());

	IMagicData* pData = m_setData->GetObjByIndex(idx);
	IF_OK(pData)
	{
		pInfo->id		= pData->GetID();
		pInfo->idOwner	= m_pOwner->GetID();
		pInfo->nType	= pData->GetInt(MAGICDATA_TYPE);
		pInfo->nLevel	= pData->GetInt(MAGICDATA_LEVEL);
		pInfo->dwExp	= pData->GetInt(MAGICDATA_EXP);
		return true;
	}
	return false;
}

bool CMagic::AppendMagic(const MagicInfoStruct* pInfo)
{
	IMagicData* pData = NULL;
	if (pInfo->id >= MIN_TEMPORARY_MAGICID)
	{
		pData = CMagicTempData::CreateNew();
		CHECKF (pData);
		ST_MAGIC_DATA	data;
		memset(&data, 0L, sizeof(ST_MAGIC_DATA));
		data.idMagic	= pInfo->id;
		IF_NOT (pData->Create(&data))
			return false;
	}
	else
	{
		pData = CMagicData::CreateNew();
		CHECKF(pData);
		IF_NOT(pData->Create(GameDataDefault()->GetMagicData(), pInfo->id))
			return false;
	}

	pData->SetInt(MAGICDATA_OWNERID, pInfo->idOwner);
	pData->SetInt(MAGICDATA_TYPE, pInfo->nType);
	pData->SetInt(MAGICDATA_LEVEL, pInfo->nLevel);
	pData->SetInt(MAGICDATA_EXP, pInfo->dwExp);
	pData->ClearUpdateFlags();
	pData->FindType();

	m_setData->AddObj(pData);
	return true;
}

bool CMagic::IsImmunity(IRole* pRole, int nData)
{
	CHECKF(m_pMagic);
	CHECKF(pRole);

	if(!m_pOwner->IsAtkable(pRole, false, nData))
		return true;

	return m_pOwner->IsImmunity(pRole);
}

IMagicData* CMagic::FindMagic(int nType)
{
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_TYPE) == nType)
			return pData;
	}
	return NULL;
}

CMagicTypeData* CMagic::FindMagicType(int nType, int nLevel)
{
	for(int i = 0; i < MagicTypeSet()->GetAmount(); i++)
	{
		CMagicTypeData* pType = MagicTypeSet()->GetObjByIndex(i);
		if(pType && pType->GetInt(MAGICTYPEDATA_TYPE) == nType && pType->GetInt(MAGICTYPEDATA_LEVEL) == nLevel)
			return pType;
	}
	return NULL;
}

int CMagic::GetMaxMagicLevel(int nType)
{
	int nMaxLevel = 0;
	for(int i = 0; i < MagicTypeSet()->GetAmount(); i++)
	{
		CMagicTypeData* pType = MagicTypeSet()->GetObjByIndex(i);
		if(pType && pType->GetInt(MAGICTYPEDATA_TYPE) == nType && pType->GetInt(MAGICTYPEDATA_LEVEL) > nMaxLevel)
			nMaxLevel = pType->GetInt(MAGICTYPEDATA_LEVEL);
	}
	return nMaxLevel;
}

bool CMagic::AwardExpOfLife(IRole* pTarget, int nLifeLost, BOOL bMagicRecruit )
{
	CHECKF(pTarget);

	CNpc* pNpc;
	if(pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsAwardScore() && !bMagicRecruit)
	{
		m_pOwner->AwardSynWarScore(pNpc, nLifeLost);
	}
	if(IsExpTarget(m_pOwner, pTarget) && !bMagicRecruit)
	{
		m_pOwner->EudemonActionA((DWORD)pTarget, nLifeLost, 0, 0, 1);
		ProcessTargetDie(pTarget);
	}

	return true;
}

bool CMagic::AwardExp(int nType, int nBattleExp, int nExp)
{
	IMagicData* pData = FindMagic(nType);
	if (!pData)
		return false;

	IMagicData* pMagic = m_pMagic;
	m_pMagic	= pData;

	bool bRet = false;
	DEBUG_TRY
	CHECKF(m_pOwner);
	bRet = AwardExp(nExp, true);
	DEBUG_CATCH("CMagic::AwardExp(nBattleExp, nSkillExp)")
	m_pMagic	= pMagic;
	return false;
}

int CMagic::CheckAwardExpEnable(DWORD dwProf)
{
	CHECKF(m_pMagic);
	int nOwnerLev	= m_pOwner->GetLev();
	int nNeedLev	= m_pMagic->GetInt(MAGICDATA_NEED_LEVEL);
	int nNeedExp	= m_pMagic->GetInt(MAGICDATA_NEED_EXP);
	int nNeedProf	= m_pMagic->GetInt(MAGICDATA_NEED_PROFMASK);
	if(nOwnerLev >= nNeedLev
								&& nNeedExp != AUTOLEVELUP_EXP
								&& nNeedExp != DISABLELEVELUP_EXP
								&& this->CheckProfession(dwProf, nNeedProf))
		return 1;
	return 0;
}

bool CMagic::AwardExp(int nExp, bool bIgnoreFlag)
{
	if(!CheckAwardExpEnable(m_pOwner->GetProfession()))
		return false;

	if(!(m_pMagic->GetInt(MAGICDATA_NEED_EXP) >= 0
		&& ((m_pMagic->GetInt(MAGICDATA_AUTO_ACTIVE)&AUTOACTIVE_EXPDISABLE) == 0)
			|| bIgnoreFlag))
		return false;

	CUser* pUser = m_pOwner->QueryOwnerUser();
	if(pUser && ConfigSet()->IsOpen(6005))
	{
		if(pUser->GetFatigueState() == 1)
		{
			bool bAward = (::RandGet(100) < 50);
			if(!bAward)
				return false;
		}
		else if(pUser->GetFatigueState() == 2)
			return false;
	}

	int	nAllExp = m_pMagic->GetInt(MAGICDATA_EXP) + nExp;
	m_pMagic->SetInt(MAGICDATA_EXP, nAllExp);

	if ((m_pMagic->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
	{
		CMsgFlushExp	msg;
		IF_OK(msg.Create(MSGFLUSHEXP_MAGIC, m_pMagic->GetInt(MAGICDATA_TYPE), nAllExp, m_pOwner->GetID()))
			m_pOwner->SendMsg(&msg);
	}
	UpLevel(SYNCHRO_TRUE);
	return true;
}

bool CMagic::IsExpTarget(IRole* pAtker, IRole* pTarget)
{
	CHECKF(pAtker && pTarget);
	if(pTarget->IsMonster())
		return true;

	CNpc* pNpc = NULL;
	if(pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsNpcKindA() && pAtker->GetLev() >= pNpc->GetLev())
		return true;

	return false;
}

void CMagic::ProcessTargetDie(IRole* pTarget)
{
	CHECK(m_pOwner && pTarget);
	if(!pTarget->IsAlive())
	{
		m_pOwner->EudemonActionB(m_pOwner, (DWORD)pTarget, 0, 0, 1);
		CUser* pUser = m_pOwner->QueryOwnerUser();
		if(pUser)
		{
			pUser->KillTargetHookA(m_pOwner, pTarget);
			pUser->KillTargetHookB(m_pOwner, pTarget);
		}
	}
}

bool CMagic::AwardSkillUplevtime(int nType, int nUplevtime)
{
	CHECKF(m_pOwner);

	IMagicData* pData = FindMagic(nType);
	CHECKF(pData);

	IMagicData* pMagic = m_pMagic;
	m_pMagic	= pData;

	bool bRet = false;
	DEBUG_TRY
	bRet = AwardUplevtime(nUplevtime);
	DEBUG_CATCH("CMagic::AwardSkillUplevtime(nUplevtime)")
	m_pMagic	= pMagic;
	return bRet;
}

bool CMagic::AwardUplevtime(int nUplevtime)
{
	CHECKF(nUplevtime>0);
	CHECKF(m_pMagic);
	CHECKF(m_pOwner);

	if(!CheckAwardExpEnable(m_pOwner->GetProfession()))
		return false;

	int nNeedExp		= m_pMagic->GetInt(MAGICDATA_NEED_EXP);
	int nNeedUplevtime	= m_pMagic->GetInt(MAGICDATA_NEED_UPLEVTIME);
	if(nNeedExp <= 0 || nNeedUplevtime <= 0)
		return false;

	if((m_pMagic->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_EXPDISABLE) == AUTOACTIVE_EXPDISABLE)
		return false;

	int nLoop = 0;
	do
	{
		DEAD_LOOP_BREAK(nLoop, 10)
		if(nNeedExp <= 0 || nNeedUplevtime <= 0)
			break;

		int nExp		= m_pMagic->GetInt(MAGICDATA_EXP);
		int nExpTime	= nExp * nNeedUplevtime / nNeedExp;
		if(nExpTime + nUplevtime >= nNeedUplevtime)
		{
			m_pMagic->SetInt(MAGICDATA_EXP, nNeedExp);
			nUplevtime += nExpTime - nNeedUplevtime;
			if(nUplevtime < 0)
				nUplevtime = 0;
			UpLevel(false);
		}
		else
		{
			m_pMagic->SetInt(MAGICDATA_EXP, nUplevtime * nNeedExp / nNeedUplevtime + nExp);
			m_pMagic->Update();
			nUplevtime = 0;
		}

		nNeedExp		= m_pMagic->GetInt(MAGICDATA_NEED_EXP);
		nNeedUplevtime	= m_pMagic->GetInt(MAGICDATA_NEED_UPLEVTIME);
	} while(nUplevtime > 0);

	if((m_pMagic->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
	{
		CMsgMagicInfo msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pMagic->GetInt(MAGICDATA_EXP)))
			m_pOwner->SendMsg(&msg);
	}
	return true;
}

bool CMagic::UpLevel(bool bSynchro)
{
	CHECKF(m_pMagic);
	CHECKF(!IsWeaponMagic(m_pMagic->GetInt(MAGICDATA_TYPE)));

	int	nNeedExp = m_pMagic->GetInt(MAGICDATA_NEED_EXP);

	if(nNeedExp <= 0)
		return false;
	if(m_pMagic->GetInt(MAGICDATA_EXP) < nNeedExp)
		return false;

	int	nNewLevel = m_pMagic->GetInt(MAGICDATA_LEVEL) + 1;
	m_pMagic->SetInt(MAGICDATA_EXP, 0);
	m_pMagic->SetInt(MAGICDATA_LEVEL, nNewLevel);
	m_pMagic->Update();

	if(bSynchro)
	{
		if((m_pMagic->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
		{
			CMsgMagicInfo msg;
			IF_OK(msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), nNewLevel, 0))
				m_pOwner->SendMsg(&msg);
		}

		if(m_pOwner && m_pOwner->IsAlive())
		{
			CUser* pUser = NULL;
			if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
			{
				if(pUser->IsNewTraining())
				{	CMsgTrain msgAttack;
					IF_OK(msgAttack.Create(MSG_TRAIN_ATTACK, pUser->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pUser->GetTrainTargetId()))
						pUser->BroadcastRoomMsg(&msgAttack, true);
				}
			}
			else
			{
				CEudemon* pEudemon = NULL;
				if(m_pOwner->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->IsPart29() && pEudemon->IsAlive() && pEudemon->IsPart12())
				{
					CMsgTrain msgAttack;
					IF_OK(msgAttack.Create(MSG_TRAIN_ATTACK, pEudemon->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), pEudemon->GetTrainTargetId()))
						pEudemon->BroadcastRoomMsg(&msgAttack, true);				}	}	}	}

	return true;
}

bool CMagic::ProcessGroupAttack(int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive)
{
	bool	bRet = false;
	CUser* pUser = NULL;
	if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		switch(m_pMagic->GetInt(MAGICDATA_GROUP_TYPE))
		{
		case 1:
			bRet = UnionIntone(pUser, nType);
			break;
		case 2:
			bRet = UnionIntonePos(pUser, nType);
			break;
		case 3:
			bRet = UnionAttackRandom(pUser, nType);
			break;
		case 4:
			bRet = UnionAttackTarget(pUser, nType, idTarget, x, y, ucAutoActive);
			break;
		case 7:
			bRet = UnionAttackEach(pUser, nType);
			break;
		}
	}
	return bRet;
}

bool CMagic::UnionIntone(CUser* pUser, int nType)
{
	vector<OBJID>	setEudemon;
	for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
		{
			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			if(pMagic && pMagic->FindMagic(nType))
			{
				pMagic->AbortMagic(true);
				setEudemon.push_back(pEudemon->GetID());
			}
		}
	}
	if(setEudemon.size() == 0)
		return true;

	CMsgMagicIntone	msg;
	IMagicData* pData = m_pMagic;
	if(!msg.Create(pUser->GetID(), 1, pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL), pUser->QueryRole()->GetPosX(), pUser->QueryRole()->GetPosY(), pUser->QueryRole()->GetDir()))
		return false;
	for(int j = 0; j < setEudemon.size(); j++)
	{
		EudemonPos_ST	info;
		info.idEudemon	= setEudemon[j];
		info.usPosX		= 0;
		info.usPosY		= 0;
		msg.Append(info);
	}
	pUser->QueryRole()->BroadcastRoomMsg(&msg, true);
	return true;
}

bool CMagic::UnionIntonePos(CUser* pUser, int nType)
{
	m_setUnionPos.clear();
	vector<EudemonPos_ST>	setInfo;
	int index = 0;
	for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
		{
			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			if(pMagic && pMagic->FindMagic(nType))
			{
				pMagic->AbortMagic(true);
				DWORD dwInfo = m_pMagic->GetInt((MAGICDATA)(MAGICDATA_GROUP_MEMBER1_POS + index));
				CHECKF(index <= 3 && dwInfo != 0);
				POINT pos = DecodeUnionPos(dwInfo);
				EudemonPos_ST	info;
				info.idEudemon	= pEudemon->GetID();
				info.usPosX		= pos.x;
				info.usPosY		= pos.y;
				setInfo.push_back(info);
				index++;
			}
		}
	}
	if(setInfo.size() == 0)
		return true;

	CMsgMagicIntone	msg;
	IMagicData* pData = m_pMagic;
	if(!msg.Create(pUser->GetID(), 2, pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL), pUser->QueryRole()->GetPosX(), pUser->QueryRole()->GetPosY(), pUser->QueryRole()->GetDir()))
		return false;
	for(int j = 0; j < setInfo.size(); j++)
	{
		msg.Append(setInfo[j]);
		m_setUnionPos.push_back(setInfo[j]);
	}
	pUser->QueryRole()->BroadcastRoomMsg(&msg, true);
	return true;
}

POINT CMagic::DecodeUnionPos(DWORD dwInfo)
{
	POINT pos;
	pos.x	= (dwInfo % 100000) / 1000;
	pos.y	= dwInfo % 100;
	if((dwInfo % 1000000) / 100000)
		pos.x	= -pos.x;
	if((dwInfo % 1000) / 100)
		pos.y	= -pos.y;
	return pos;
}

bool CMagic::UnionAttackRandom(CUser* pUser, int nType)
{
	POINT pos;
	pos.x	= pUser->QueryRole()->GetPosX();
	pos.y	= pUser->QueryRole()->GetPosY();
	ROLE_SET	setRole;
	if(!CollectTargetSet_Bomb6(setRole, pos))
		return true;

	for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
		{
			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			if(pMagic && pMagic->FindMagic(nType))
			{
				pMagic->AbortMagic(true);
				IRole* pTarget = setRole[::RandGet(setRole.size())];
				CHECKF(pTarget);
				pMagic->MagicAttack(nType, pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), 0, 0, false);
			}
		}
	}
	return true;
}

IRole* CMagic::GetUnionRandomTarget(POINT& pos)
{
	ROLE_SET	setRole;
	if(!CollectTargetSet_Bomb6(setRole, pos))
		return NULL;

	IRole* pTarget = setRole[::RandGet(setRole.size())];
	CHECKF(pTarget);
	return pTarget;
}

bool CMagic::UnionAttackEach(CUser* pUser, int nType)
{
	for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
		{
			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			if(pMagic && pMagic->FindMagic(nType))
			{
				pMagic->AbortMagic(true);
				POINT pos;
				pos.x	= pEudemon->QueryRole()->GetPosX();
				pos.y	= pEudemon->QueryRole()->GetPosY();
				IRole* pTarget = GetUnionRandomTarget(pos);
				if(pTarget)
				{
					int nTargetY = pTarget->GetPosY();
					int nTargetX = pTarget->GetPosX();
					pEudemon->QueryRole()->SetDir(::GetDirByPos(pos.x, pos.y, nTargetX, nTargetY));
					pMagic->MagicAttack(nType, pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), 0, 0, false);
				}
			}
		}
	}
	return true;
}

bool CMagic::UnionAttackTarget(CUser* pUser, int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive)
{
	for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
		{
			if(pUser->QueryRole()->QueryStatus(150) && !pEudemon->QueryRole()->QueryStatus(150))
				continue;

			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			if(pMagic && pMagic->FindMagic(nType))
			{
				int nPosY = pEudemon->QueryRole()->GetPosY();
				int nPosX = pEudemon->QueryRole()->GetPosX();
				pEudemon->QueryRole()->SetDir(::GetDirByPos(nPosX, nPosY, x, y));
				pMagic->MagicAttack(nType, idTarget, x, y, ucAutoActive, 0, false);
			}
		}
	}
	return true;
}

static bool CheckUnionMagic(int nIndex, CUnionInfoSet* pSet, CMyStack<UNION_MAGIC_INFO>* pStack, int& nCallDepath)
{
	const int	MAX_COUNT	= 8;
	DEBUG_TRY
	CHECKF(pSet);
	CHECKF(pStack);

	IF_NOT(nCallDepath<MAX_COUNT)
		return false;

	if(nIndex < 0)
		return false;
	if(nIndex >= pSet->m_set.size())
		return true;

	UNION_INFO* pInfo = pSet->m_set.at(nIndex);
	CHECKF(pInfo);
	nCallDepath++;
	int nLoop = 0;
	for(int i = 0; i < pInfo->setEudemonIndex.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 10)
		bool bUsed = false;	const CMyStack<UNION_MAGIC_INFO>& setStack = *pStack;
		int nLoop2 = 0;
		for(int j = 0; j < pStack->size(); j++)
		{
			DEAD_LOOP_BREAK(nLoop2, 10)
			if(setStack[j].nEudemonIndex == pInfo->setEudemonIndex[i])
			{
				bUsed = true;
				break;
			}
		}
		if(bUsed)
			continue;

		UNION_MAGIC_INFO	info;
		info.idMagicType	= pInfo->idMagicType;
		info.nEudemonIndex	= pInfo->setEudemonIndex[i];
		pStack->push(info);
		if(CheckUnionMagic(nIndex+1, pSet, pStack, nCallDepath))
			return true;
		pStack->pop();
	}
	nCallDepath--;
	return false;
	DEBUG_CATCH("CheckUnionMagic Error")
	return false;
}

static bool IsUnionRecursiveGroup(int nGroupType)
{
	return nGroupType == 5;
}

bool CMagic::UnionMagicAttack(CUser* pUser, int nType, int nMagic1, int nMagic2, int nMagic3, OBJID idTarget, int x, int y, bool bLaunch)
{
	DEBUG_TRY
	IRole* pRole = pUser->QueryRole();
	if(!pRole->QueryMagic() || nType <= 0)
		return false;
	IMagicData* pData = pRole->QueryMagic()->FindMagic(nType);
	if(!pData)
		return false;

	int nGroupType = pData->GetInt(MAGICDATA_GROUP_TYPE);
	if(IsUnionRecursiveGroup(nGroupType))
	{
		ASSERT(!"recursive call MagicType");
		::LogSave("recursive call MagicType=%d", nGroupType);
		return false;
	}

	CUnionInfoSet	setInfo;
	vector<int>		setEudemon;
	vector<int>		setMagic;
	vector<int>		setUnused1, setUnused2, setUnused3;
	if(nMagic1 > 0)
		setMagic.push_back(nMagic1);
	if(nMagic2 > 0)
		setMagic.push_back(nMagic2);
	if(nMagic3 > 0)
		setMagic.push_back(nMagic3);

	int nLoop = 0;
	for(int i = 0; i < pUser->GetEudemonAmount(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 8)
		CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryRole()->IsAlive() && pEudemon->IsPart12())
			setEudemon.push_back(i);
	}

	if(setMagic.size() == 0)
	{
		if(!bLaunch)
			return true;
		return pRole->MagicAttack(nType, idTarget, x, y);
	}

	if(setMagic.size() > setEudemon.size())
		return false;

	nLoop = 0;
	for(int i = 0; i < setMagic.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 8)
		UNION_INFO* pInfo = new UNION_INFO;
		IF_NOT(pInfo)
			return false;
		pInfo->idMagicType	= setMagic[i];
		setInfo.m_set.push_back(pInfo);
	}

	int nLoop2 = 0;
	for(int i = 0; i < setEudemon.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop2, 8)
		CEudemon* pEudemon = pUser->QueryEudemonByIndex(setEudemon[i]);
		if(pEudemon && pEudemon->QueryRole()->QueryMagic())
		{
			CMagic* pMagic = pEudemon->QueryRole()->QueryMagic();
			int nLoop3 = 0;
			for(int j = 0; j < setInfo.m_set.size(); j++)
			{
				DEAD_LOOP_BREAK(nLoop3, 8)
				UNION_INFO* pInfo = setInfo.m_set[j];
				IF_NOT(pInfo)
					continue;
				if(pMagic->FindMagic(pInfo->idMagicType))
					pInfo->setEudemonIndex.push_back(setEudemon[i]);
			}
		}
	}

	CMyStack<UNION_MAGIC_INFO>	setStack;
	int nCallDepath = 0;
	if(!CheckUnionMagic(0, &setInfo, &setStack, nCallDepath))
		return false;
	if(!bLaunch)
		return true;

	vector<UNION_LEVEL_INFO>	setLevel;
	UNION_LEVEL_INFO	level;
	level.idMagicType	= pData->GetInt(MAGICDATA_TYPE);
	level.nLevel		= pData->GetInt(MAGICDATA_LEVEL);
	setLevel.push_back(level);
	nLoop = 0;
	for(int i = 0; i < setStack.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 8)
		UNION_MAGIC_INFO	Info = setStack[i];
		IF_OK(Info.nEudemonIndex>=0 && Info.nEudemonIndex<pUser->GetEudemonAmount())
		{
			CEudemon* pEudemon = pUser->QueryEudemonByIndex(Info.nEudemonIndex);
			if(pEudemon && pEudemon->QueryRole()->QueryMagic())
			{
				IMagicData* pTmpData = pEudemon->QueryRole()->QueryMagic()->FindMagic(Info.idMagicType);
				IF_NOT(pTmpData)
					continue;
				UNION_LEVEL_INFO	lev;
				lev.idMagicType	= Info.idMagicType;
				lev.nLevel		= pTmpData->GetInt(MAGICDATA_LEVEL);
				setLevel.push_back(lev);
			}
		}
	}

	int nOldLevel = pData->GetInt(MAGICDATA_LEVEL);
	DEBUG_TRY
	int nLevel = CalcUnionLevel(pData->GetInt(MAGICDATA_TYPE), setLevel);
	int nMaxLevel = GetMaxMagicLevel(pData->GetInt(MAGICDATA_TYPE));
	if(nMaxLevel < nLevel)
		nLevel = nMaxLevel;
	pData->SetInt(MAGICDATA_LEVEL, nLevel);
	pRole->MagicAttack(nType, idTarget, x, y);
	DEBUG_CATCH("UnionMagicAttack Error1")
	pData->SetInt(MAGICDATA_LEVEL, nOldLevel);

	nLoop = 0;
	while(setStack.size() > 0)
	{
		DEAD_LOOP_BREAK(nLoop, 8)
		UNION_MAGIC_INFO	Info = setStack.pop();
		IF_OK(Info.nEudemonIndex>=0 && Info.nEudemonIndex<pUser->GetEudemonAmount())
		{
			CEudemon* pEudemon = pUser->QueryEudemonByIndex(Info.nEudemonIndex);
			if(pEudemon && pEudemon->QueryRole()->QueryMagic())
			{
				IMagicData* pTmpData = pEudemon->QueryRole()->QueryMagic()->FindMagic(Info.idMagicType);
				IF_NOT(pTmpData)
					continue;
				int nOldTmpLevel = pTmpData->GetInt(MAGICDATA_LEVEL);
				DEBUG_TRY
				int nTmpLevel = CalcUnionLevel(pTmpData->GetInt(MAGICDATA_TYPE), setLevel);
				int nMaxTmpLevel = GetMaxMagicLevel(pTmpData->GetInt(MAGICDATA_TYPE));
				if(nMaxTmpLevel < nTmpLevel)
					nTmpLevel = nMaxTmpLevel;
				pTmpData->SetInt(MAGICDATA_LEVEL, nTmpLevel);
				pEudemon->QueryRole()->QueryMagic()->MagicAttack(Info.idMagicType, idTarget, x, y, 0, 1, false);
				DEBUG_CATCH("UnionMagicAttack Error0")
				pTmpData->SetInt(MAGICDATA_LEVEL, nOldTmpLevel);
			}
		}
	}
	return true;
	DEBUG_CATCH("UnionMagicAttack Error")
	return true;
}

bool CMagic::MagicAttack(int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive , BOOL bByOwnerUser , bool bTemp )
{
	switch (m_nMagicState)
	{
	case MAGICSTATE_INTONE:
		{
#ifdef ZLONG_DEBUG
			m_pOwner->SendSysMsg("Debug: chant interrupted! Preparing a new spell.");
#endif
			AbortMagic(true);
		}
		break;
	case MAGICSTATE_LAUNCH:
		{
#ifdef ZLONG_DEBUG
			m_pOwner->SendSysMsg("Debug: a spell is being cast. Unable to cast another.");
#endif
			return false;
		}
		break;
	case MAGICSTATE_DELAY:
		{
#ifdef ZLONG_DEBUG
			m_pOwner->SendSysMsg("Debug: the spell delay is not over. Unable to cast another.");
#endif
			return false;
		}
		break;
	}

	m_bTargetLocked	= false;

	IMagicData* pData = NULL;
	if(bTemp)	{ m_bTempMagic = true; pData = FindTempMagic(nType); }
	else
		pData = FindMagic(nType);
	if(!pData)
	{
		LOGCHEAT("invalid magic type: %d, user[%s][%d]", nType, m_pOwner->GetName(), m_pOwner->GetID());
		AbortMagic(true);
		return false;
	}
	if(ucAutoActive && !(pData->GetInt(MAGICDATA_AUTO_ACTIVE) & ucAutoActive))
	{
		AbortMagic(true);
		return false;
	}

	bool bCheck = false;
	DEBUG_TRY
	bCheck = CheckCondition(pData, idTarget, x, y);
	DEBUG_CATCH("CheckCondition")
	if(!bCheck)
	{
		if(pData->GetInt(MAGICDATA_SORT) == MAGICSORT_COLLIDE)
		{
			ProcessCollideFail(x, y, idTarget);
		}
		else if(pData->GetInt(MAGICDATA_SORT) == MAGICSORT_JUMPATTACK)
		{
			IF_NOT(m_pOwner->GetDistance(x, y) <= GetMgcAtkDistance(pData))
			{
				m_pOwner->SendSysMsg(STR_INVALID_MSG);
				CUser* pUser = NULL;
				if (m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
					UserManager()->KickOutSocket(pUser->GetSocketID(), "JUMPATTACK too far!");
				return false;
			}
			m_pMagic		= pData;
			ProcessJumpAttackFaild(x, y);
		}
		else if(pData->GetInt(MAGICDATA_SORT) == 69 || pData->GetInt(MAGICDATA_SORT) == 71 || pData->GetInt(MAGICDATA_SORT) == 72
				|| pData->GetInt(MAGICDATA_SORT) == 73 || pData->GetInt(MAGICDATA_SORT) == 75 || pData->GetInt(MAGICDATA_SORT) == 76)
		{
			CMsgMagicEffect	msg;
			IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL), idTarget, 0, m_pOwner->GetDir()))
				m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
		AbortMagic(true);
		return false;
	}

	m_pMagic		= pData;
	m_idTarget		= idTarget;
	if(pData->GetInt(MAGICDATA_GROUND))
		m_idTarget	= ID_NONE;

	m_bAutoAttack	= true;

	if (MAGICSORT_COLLIDE == pData->GetInt(MAGICDATA_SORT))
		m_nData	= (int)idTarget;

	m_pos.x			= x;
	m_pos.y			= y;
	m_nMagicState	= MAGICSTATE_INTONE;
	m_tIntone.Startup(m_pMagic->GetInt(MAGICDATA_INTONE));
#ifdef ZLONG_DEBUG
	m_pOwner->SendSysMsg("Debug: chant started...");
#endif

	IRole* pRole = RoleManager()->QueryRole(m_idTarget);
	CGameMap* pBattleMap = m_pOwner->GetMap();
	CHECKF(pBattleMap);
	if(!((pBattleMap->GetType() & 0x8000) != 0 || pBattleMap->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) || (pBattleMap->GetType() & 0x200) != 0))
	{
		int nUseMP			= m_pMagic->GetInt(MAGICDATA_USE_MP);
		int nUseEP			= m_pMagic->GetInt(MAGICDATA_USE_EP);
		int nUsePotential	= m_pMagic->GetInt(MAGICDATA_USE_POTENTIAL);
		int nUseSoul		= m_pMagic->GetInt(MAGICDATA_USE_SOUL);
		IStatus* pStatus = m_pOwner->QueryStatus(70);
		if(pStatus)
		{
			int nAdjust = CRole::AdjustDataEx(nUseMP, pStatus->GetPower(), 0);
			nUseMP	= nAdjust > 0 ? nAdjust : 0;		nAdjust = CRole::AdjustDataEx(nUseEP, pStatus->GetPower(), 0);
			nUseEP	= nAdjust > 0 ? nAdjust : 0;
		}
		pStatus = m_pOwner->QueryStatus(183);
		if(pStatus)
		{
			nUseMP		= MulDiv(nUseMP, pStatus->GetPower() + 100, 100);
			nUseEP		= MulDiv(nUseEP, pStatus->GetPower() + 100, 100);
			nUseSoul	= MulDiv(nUseSoul, pStatus->GetPower() + 100, 100);
		}
		if(m_pMagic->GetInt(MAGICDATA_USE_MP) > 0)
			m_pOwner->AddAttrib(_USERATTRIB_MANA, -1*nUseMP, SYNCHRO_TRUE);
		if(m_pMagic->GetInt(MAGICDATA_USE_EP) > 0)
			m_pOwner->AddAttrib(_USERATTRIB_ENERGY, -1*nUseEP, SYNCHRO_TRUE);
		if(pData->GetInt(MAGICDATA_USE_ITEM) && pData->GetInt(MAGICDATA_ITEM_NUM) > 0)
			m_pOwner->SpendEquipItem(pData->GetInt(MAGICDATA_USE_ITEM), pData->GetInt(MAGICDATA_ITEM_NUM), SYNCHRO_TRUE);
		if (m_pMagic->GetInt(MAGICDATA_USE_POTENTIAL) > 0)
			m_pOwner->AddAttrib(_USERATTRIB_POTENTIAL, -1*nUsePotential, SYNCHRO_TRUE);
		if (m_pMagic->GetInt(MAGICDATA_USE_SOUL) > 0)
			m_pOwner->AddAttrib(44, -1*nUseSoul, SYNCHRO_TRUE);
	}

	if (pRole && pData->GetInt(MAGICDATA_NEXT_MAGIC) == pData->GetInt(MAGICDATA_TYPE))
	{
		CUser* pTargetUser = NULL;
		if (pRole->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
			m_bAutoAttack	= false;
	}

	if(!IsWeaponMagic(m_pMagic->GetInt(MAGICDATA_TYPE)))
	{
		CMsgInteract	msg;
		CMonster* pMonster = NULL;
		if(bByOwnerUser && m_pOwner->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		{
			CUser* pOwnerUser = pMonster->QueryOwnerUser();
			if(pOwnerUser)
			{
				IF_OK(msg.Create(INTERACT_MAGICATTACK, m_pOwner->GetID(), idTarget, x, y, m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL)))
					pOwnerUser->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			}
		}
		else
		{
			IF_OK(msg.Create(INTERACT_MAGICATTACK, m_pOwner->GetID(), idTarget, x, y, m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL)))
				m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}

	if (m_pMagic->GetInt(MAGICDATA_USE_MP) != 0)
	{
		if(!((pBattleMap->GetType() & 0x8000) != 0 || pBattleMap->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) || (pBattleMap->GetType() & 0x200) != 0))
			m_pOwner->DecEquipmentDurability(ATTACK_TIME, HitByMagic() != 0, m_pMagic->GetInt(MAGICDATA_DURABILITY));

		if (::RandGet(10) == 7)
			m_pOwner->SendGemEffect();
	}

	DEBUG_TRY
	ProcessGroupAttack(nType, idTarget, x, y, ucAutoActive);
	DEBUG_CATCH("ProcessGroupAttack")

	if(m_pMagic->GetInt(MAGICDATA_INTONE) <= 0)
	{
		m_tIntone.Clear();
#ifdef ZLONG_DEBUG
		m_pOwner->SendSysMsg("Debug: chant ended at once, casting the spell...");
#endif
		m_nMagicState	= MAGICSTATE_LAUNCH;
		m_nApplyTimes	= __max(1, m_pMagic->GetSTrackAmount());
		bool bLaunch = false;
		DEBUG_TRY
		bLaunch = (Launch() != 0);
		DEBUG_CATCH("Launch")
		if (bLaunch)
		{
			m_tApply.Startup(m_pMagic->GetApplyMS());
			CUser* pUser = NULL;
			if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
				pUser->ProcessMagicLaunch();
		}
		else
		{
			LockTarget(false);
			m_tApply.Clear();
			ResetDelay();
		}
		return true;
	}

	return true;
}

void CMagic::BreakAutoAttack()
{
	m_bAutoAttack	= false;
}

bool CMagic::AbortMagic(bool bSynchro)
{
	if (m_nMagicState == MAGICSTATE_NONE)
		return true;

	if (m_nMagicState == MAGICSTATE_LAUNCH)
	{
#ifdef ZLONG_DEBUG
		m_pOwner->SendSysMsg("Debug: the spell is being cast and cannot be stopped!");
#endif
		return false;
	}

	BreakAutoAttack();
	if (m_nMagicState == MAGICSTATE_DELAY)
	{
#ifdef ZLONG_DEBUG
		m_pOwner->SendSysMsg("Debug: spell delay.");
#endif
		return false;
	}
	
	if (m_nMagicState == MAGICSTATE_INTONE)
	{
		m_tIntone.Clear();

#ifdef ZLONG_DEBUG
		m_pOwner->SendSysMsg("Debug: chant stopped!");
#endif
	}
	m_pMagic = NULL;

	m_nMagicState	= MAGICSTATE_NONE;
	if(bSynchro && m_pOwner)
	{
		CMsgAction msg;
		if (msg.Create(m_pOwner->GetID(), 0, 0, 0, actionAbordMagic, 0))
			m_pOwner->SendMsg(&msg);
	}

	return true;
}

void CMagic::ShowMiss()
{
	CHECK(m_pMagic);

	CMsgMagicEffect	msg;
	if(m_pMagic->GetInt(MAGICDATA_GROUND))
		msg.CreateByPos(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_pos.x, m_pos.y, m_pOwner->GetDir());
	else
		msg.Create(m_pOwner->GetID(), m_pMagic->GetInt(MAGICDATA_TYPE), m_pMagic->GetInt(MAGICDATA_LEVEL), m_idTarget, 0, m_pOwner->GetDir());
	CMonster* pMonster = NULL;
	CUser* pOwnerUser = NULL;
	if(m_pOwner->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && (pOwnerUser = pMonster->QueryOwnerUser()) != NULL && pOwnerUser->IsPart61())
		pOwnerUser->BroadcastRoomMsg(&msg, true);
	else
		m_pOwner->BroadcastRoomMsg(&msg, true);
}

bool CMagic::IsAreaMagic(IMagicData* pData)
{
	if(pData)
	{
		switch(pData->GetInt(MAGICDATA_SORT))
		{
		case MAGICSORT_CROSS:
		case MAGICSORT_FAN:
		case MAGICSORT_BOMB:
		case MAGICSORT_SQUARE:
		case MAGICSORT_BOMB_LOCKALL:
			return true;
		}
	}
	return false;
}

bool CMagic::CheckCondition(IMagicData* pData, OBJID idTarget, int x, int y)
{
	CHECKF(m_pOwner);

	int nSort = pData->GetInt(MAGICDATA_SORT);
	CUser* pOwnerUser = m_pOwner->QueryOwnerUser();
	if(pOwnerUser && pOwnerUser->QueryRole()->QueryStatus(164) && pData->GetInt(MAGICDATA_SORT) != 67)
		return false;

	CUser* pUser = NULL;
	if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)) && pUser->IsMounted())
	{
		int nMagicMask = 0;
		if(pData)
			nMagicMask = GetMagicKindMask(pData->GetInt(MAGICDATA_USE_XP), pData->GetInt(MAGICDATA_TRACK_ID));
		CConfigData* pConfig = ConfigSet()->QueryConfig(1100);
		if(!pConfig || !(nMagicMask & pConfig->GetInt(CONFIGDATA_DATA1)))
			pUser->Dismount(2);
	}

	if(nSort == 77)
	{
		if(pUser && pUser->IsPart62())
			return true;
		return false;
	}
	if(IsMagicFlag(pData, 5) && pUser && (pUser->GetProfession() % 1000) / 10 == 3)
	{
		if(!pUser->QueryEudemonOfficial() || !pUser->QueryEudemonOfficial()->IsOfficialRank(10))
			return false;
	}
	if(IsMagicFlag(pData, 6) && pUser && (pUser->GetProfession() % 1000) / 10 == 3)
	{
		if(!pUser->QueryEudemonOfficial() || !pUser->QueryEudemonOfficial()->IsOfficialRank(11))
			return false;
	}
	if(m_pOwner->QueryStatus(150) && !IsMagicFlag(pData, 1) && !IsMagicFlag(pData, 2))
		return false;

	if(!m_tDelay.IsTimeOut(m_nDelay) && MAGICSORT_COLLIDE != pData->GetInt(MAGICDATA_SORT)
		|| !pData->IsReady()
		|| (nSort == MAGICSORT_REBORN || nSort == 70 || nSort == 71) && !(::TimeGet(TIME_SECOND) > VariableSet()->GetCoolDown(m_pOwner->GetID(), nSort == MAGICSORT_REBORN ? 10 : (nSort == 70 ? 11 : 12))))
	{
		if(pUser)
			pUser->SendSysMsg("The skill needs to cool down!");
		return false;
	}
	if(nSort == MAGICSORT_REBORN)
	{
		if(m_pOwner->GetMap()->IsPkGameMap() && !m_pOwner->GetMap()->IsFamilyMap())
			return false;
	}
	else if(nSort == 70)
	{
		if(m_pOwner->GetMap()->IsPkGameMap() || m_pOwner->GetMap()->IsSynMap() || m_pOwner->GetMap()->IsFamilyMap())
			return false;
	}

	if (!((pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_KILL)==AUTOACTIVE_KILL
		|| (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_RANDOM)==AUTOACTIVE_RANDOM))
	{
		if (::RandGet(100) >= pData->GetInt(MAGICDATA_PERCENT))
			return false;
	}

	int nNeedGemType = pData->GetInt(MAGICDATA_NEED_GEMTYPE);
	if(nNeedGemType)
	{
		IF_NOT(m_pOwner->IsEmbedGemType(nNeedGemType))
			return false;		
	}

	IRole* pTarget = RoleManager()->QueryRole(idTarget);
	CUser* pTargetUser = NULL;
	if(pTarget)
		pTargetUser = pTarget->QueryOwnerUser();
	if(pData->GetInt(MAGICDATA_SORT) == 69 && pTarget->QueryStatus(171))
		return false;

	CGameMap* pBattleMap = m_pOwner->GetMap();
	CHECKF(pBattleMap);
	if(pBattleMap->IsInRegionType(8, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
	{
		if(pData->GetInt(MAGICDATA_GROUND))
		{
			if(pData->GetInt(MAGICDATA_CRIME))
				return false;
		}
		else
		{
			if(pTarget && pTarget->QueryOwnerUser() && pData->GetInt(MAGICDATA_CRIME))
				return false;
		}
	}

	if(pUser)
	{
		if(pData->GetInt(MAGICDATA_USE_XP) == TYPE_XPSKILL)
		{
			if(pUser->GetXpMagicType() != pData->GetInt(MAGICDATA_TYPE))
				return false;
			if(!pUser->QueryRole()->QueryStatus(STATUS_XPFULL))
				return false;
		}
		if(pUser->QueryRole()->QueryStatus(160) && pUser->QueryRole()->GetMap() && pUser->QueryRole()->GetMap()->IsPkGameMap() && pTargetUser)
			return false;
	}
	if(m_pOwner->IsObjType(OBJ_EUDEMON) && m_pOwner->GetMap()->IsSynMap() && IsAreaMagic(pData))
		return false;

	if(pTargetUser && pUser)
	{
		if(pData && pUser->IsMate(pTargetUser) && !pUser->QueryRole()->GetMap()->IsPkField()
				&& !pUser->QueryRole()->GetMap()->IsInRegionType(0x10, pUser->QueryRole()->GetPosX(), pUser->QueryRole()->GetPosY())
				&& !pUser->QueryRole()->GetMap()->IsPkGameMap()
				&& !pUser->QueryRole()->GetMap()->IsInRegionType(0x20, pUser->QueryRole()->GetPosX(), pUser->QueryRole()->GetPosY())
				&& !pUser->IsPkAllowed(pTarget) && pData->GetInt(MAGICDATA_CRIME))
			return false;
	}
	if(pUser)
	{
		CGameMap* pMap = pUser->QueryRole()->GetMap();
		if((pMap->GetID() == 1000 || pMap->GetID() == 2000 || pMap->GetID() == 3000 || pMap->GetID() == 2010)
				&& !pUser->QueryRole()->QueryStatus(159) && pTargetUser && pTargetUser->QueryRole()->GetLev() <= 30 && pData->GetInt(MAGICDATA_CRIME))
		{
			if(pUser->GetPk() >= 101 && pTargetUser->GetPk() < 21)
			{
				pUser->QueryRole()->SendSysMsg("Attacking newbies angers gods and men alike!");
				CGameMap* pUserMap = pUser->QueryRole()->GetMap();
				if(pUserMap && !pTargetUser->QueryRole()->IsEvil() && !pUserMap->IsDeadIsland()
						&& !pUserMap->IsInRegionType(0x4000, pUser->QueryRole()->GetPosX(), pUser->QueryRole()->GetPosY())
						&& !pUserMap->IsPkGameMap() && !pUserMap->IsSynMap() && !pUser->QueryRole()->QueryStatus(STATUS_CRIME))
					pUser->SetCrimeStatus(STATUS_CRIME, 30);
				pUser->GotoJail();
				return false;
			}
			if(pUser->QueryRole()->GetLev() >= 31)
			{
				pUser->QueryRole()->SendSysMsg("You may not attack newbies of level 35 or below.");
				return false;
			}
			if(pUser->QueryRole()->GetLev() <= 30)
			{
				pUser->QueryRole()->SendSysMsg("No PK at level 35 or below.");
				return false;
			}
		}
	}

	if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if(pUser->QueryRole()->GetEquipItemByPos(9))
			return false;
		if(!((pBattleMap->GetType() & 0x8000) != 0 || pBattleMap->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) || (pBattleMap->GetType() & 0x200) != 0))
		{
			int nUseMP		= pData->GetInt(MAGICDATA_USE_MP);
			int nUseEP		= pData->GetInt(MAGICDATA_USE_EP);
			int nUseSoul	= pData->GetInt(MAGICDATA_USE_SOUL);
			IStatus* pStatus = m_pOwner->QueryStatus(183);
			if(pStatus)
			{
				nUseMP		= MulDiv(nUseMP, pStatus->GetPower() + 100, 100);
				nUseEP		= MulDiv(nUseEP, pStatus->GetPower() + 100, 100);
				nUseSoul	= MulDiv(nUseSoul, pStatus->GetPower() + 100, 100);
			}
			if(m_pOwner->GetMana() < (DWORD)nUseMP)
				return false;
			if((int)m_pOwner->GetInfoWord14A() < nUseEP)
				return false;
			if(m_pOwner->GetEnergy() < (DWORD)nUseSoul)
				return false;
		}
		if(pData->GetInt(MAGICDATA_USE_XP) == 3 && !m_pOwner->QueryStatus(120))
			return false;

		if(pData->GetInt(MAGICDATA_WEAPON_SUBTYPE))
		{
			if(!m_pOwner->CheckWeaponSubType(pData->GetInt(MAGICDATA_WEAPON_SUBTYPE)))
			return false;
		}
	}
	if(!((pBattleMap->GetType() & 0x8000) != 0 || pBattleMap->IsInRegionType(0x2000, m_pOwner->GetPosX(), m_pOwner->GetPosY()) || (pBattleMap->GetType() & 0x200) != 0))
	{
		if(pData->GetInt(MAGICDATA_USE_ITEM))
		{
			if(!m_pOwner->CheckWeaponSubType(pData->GetInt(MAGICDATA_USE_ITEM), pData->GetInt(MAGICDATA_ITEM_NUM)))
				return false;
		}
		if (m_pOwner->GetPotential() < (DWORD)pData->GetInt(MAGICDATA_USE_POTENTIAL))
		{
			m_pOwner->SendSysMsg(STR_NOT_ENOUGH_POTENTIAL);
			return false;
		}
	}

	if(nSort == MAGICSORT_ATTACHSTATUS)
	{
		CNpc* pNpc = NULL;
		if(pData->GetInt(MAGICDATA_STATUS) == STATUS_HIDDEN && pTarget && pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		{
			if(pNpc->GetType() == _SYNFLAG_NPC || pNpc->GetType() == 124 || pNpc->GetType() == _ROLE_CITY_GATE_NPC)
				return false;
		}
		if(pData->GetInt(MAGICDATA_STATUS) == 153)
		{
			DWORD dwNow = ::TimeGet(TIME_SECOND);
			DWORD dwPass = dwNow - m_dwAcupointTime;
			if(m_pOwner->QueryStatus(152))
			{
				if(dwPass <= 30)
					return false;
			}
			else
			{
				if(dwPass <= 60)
					return false;
			}
			m_dwAcupointTime = dwNow;
			CUser* pTargetUser = UserManager()->GetUser(idTarget);
			if(!pTargetUser)
				return false;
			IRole* pTargetRole = pTargetUser->QueryRole();
			if(pTargetRole->QueryStatus(153))
			{
				m_pOwner->SendSysMsg("The target's vital point is already stricken. Unable to use the skill again!");
				return false;
			}
			int nDeltaLev = m_pOwner->GetLevTotal(0) - pTargetRole->GetLevTotal(0);
			CDisdainData* pDisdain = DisdainDataSet()->QueryDisdain(0, nDeltaLev);
			if(!pDisdain)
				return false;
			pTargetRole->SendSysMsg("%s struck your vital point, trying to keep you from talking for a while!", m_pOwner->GetName());
			if(!(::RandGet(100) < pDisdain->GetInt(DISDAINDATA_ESTOPPEL)))
			{
				m_pOwner->SendSysMsg("The silencing failed. %s was not affected!", pTargetRole->GetName());
				return false;
			}
		}
	}
	else if(nSort == MAGICSORT_CALLTEAMMEMBER || nSort == MAGICSORT_RECORDTRANSSPELL)
	{
		if(pBattleMap->IsFlyToDisable())
			return false;
		if(pBattleMap->IsInRegionType(0x800, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
			return false;
		if(nSort == MAGICSORT_RECORDTRANSSPELL && pBattleMap->IsInRegionType(1, m_pOwner->GetPosX(), m_pOwner->GetPosY()))
			return false;
	}
	if(m_pOwner->IsWing() && nSort == MAGICSORT_TRANSFORM)
	{
		return false;
	}
	if(m_pOwner->QueryTransformation() && nSort != MAGICSORT_TRANSFORM)
	{
		return false;
	}

	IRole* pRole = NULL;
	if (!pData->GetInt(MAGICDATA_GROUND))
	{
		pRole = m_pOwner->FindAroundRole(idTarget);
		if (!pRole)
			return false;

		if (!pRole->IsAlive() && nSort != MAGICSORT_DETACHSTATUS && nSort != MAGICSORT_SORB_SOUL && nSort != 63 && nSort != 70 && nSort != MAGICSORT_REBORN)
			return false;

		if (nSort == MAGICSORT_ESCAPE)
		{
			if (pRole->GetLife()*100/pRole->GetMaxLife(1) >= MAGIC_ESCAPE_LIFE_PERCENT)
				return false;
		}
		else if (nSort == MAGICSORT_SORB_SOUL)
		{
			CMonster* pMonster = NULL;
			if (!pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
				return false;
			if ((pMonster->GetMaskData() & MASK_DISABLE_SORB_SOUL) == MASK_DISABLE_SORB_SOUL)
				return false;
		}
		else if (nSort == MAGICSORT_STEAL_MONEY)
		{
			CMonster* pMonster = NULL;
			if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			{
				if ((pMonster->GetMaskData() & MASK_DISABLE_STEAL_MONEY) == MASK_DISABLE_STEAL_MONEY)
					return false;
			}
		}
		else if (nSort == 65)
		{
			IStatus* pStatus = pRole->QueryStatus(137);
			if(pStatus && pStatus->GetPower() != m_pOwner->GetID())
				return false;
		}

		x = pRole->GetPosX();
		y = pRole->GetPosY();
	}
	if(m_pOwner->GetDistance(x, y) > GetMgcAtkDistance(pData))
	{
		m_pOwner->SendSysMsg("The target is out of range!");
		return false;
	}

	CNpc* pNpc = NULL;
	if(pRole)
	{
		if(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		{
			if(!pNpc->IsBeAtkable(0))
				return false;
			if (pNpc->IsNpcKindA() && m_pOwner->GetLev() < pNpc->GetLev())
				return false;
			if (pNpc->GetType() != _MAGICGOAL_NPC && pNpc->GetType() != _SYNFLAG_NPC && pNpc->GetType() != 124 && pNpc->GetType() != _ROLE_CITY_GATE_NPC)
				return false;
		}

		if(nSort == MAGICSORT_RECRUIT)
		{
			if(pNpc && !pNpc->IsNpcKindA())
				return false;
			if(!m_pOwner->IsObjType(OBJ_MONSTER) && pRole->IsObjType(OBJ_MONSTER))
				return false;
		}
	}

	return true;
}

bool CMagic::CheckCrime(IRole* pRole)
{
	CHECKF(m_pMagic);
	CHECKF(pRole);

	if(!m_pMagic->GetInt(MAGICDATA_CRIME))
		return false;

	return m_pOwner->CheckCrime(pRole);
}

bool CMagic::CheckCrime(const vector<IRole*>* pSet)
{
	CHECKF(m_pMagic);

	if(!m_pMagic->GetInt(MAGICDATA_CRIME))
		return false;

	for(int i = 0; i < pSet->size(); i++)
	{
		if(m_pOwner->CheckCrime(pSet->at(i)))
			return true;
	}
	return false;
}

void CMagic::OwnerUpLevel(int nOwnerLev)
{

	m_tDelay.SetInterval(m_nRawDelay);
	m_nDelay	= m_nRawDelay;

	if (m_setData->GetAmount() == 0)
		return;

	DWORD	dwProf = m_pOwner->GetProfession();
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_NEED_EXP) == AUTOLEVELUP_EXP
				&& pData->GetInt(MAGICDATA_USE_XP) != TYPE_KONGFU
				&& nOwnerLev >= pData->GetInt(MAGICDATA_NEED_LEVEL)
				&& this->CheckProfession(dwProf, pData->GetInt(MAGICDATA_NEED_PROFMASK))
				&& !IsWeaponMagic(pData->GetInt(MAGICDATA_TYPE))
			)
		{
			int nNewLevel = pData->GetInt(MAGICDATA_LEVEL) + 1;

			pData->SetInt(MAGICDATA_LEVEL, nNewLevel);
			pData->Update();

			if ((pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
			{
				CMsgMagicInfo	msg;
				IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(MAGICDATA_TYPE), nNewLevel, 0))
					m_pOwner->SendMsg(&msg);
			}
		}
	}
}

bool CMagic::UserKillTarget(IRole* pTarget)
{
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if( pData && (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_KILL)
				&& !m_pOwner->QueryTransformation()
				&& (!pData->GetInt(MAGICDATA_WEAPON_SUBTYPE) || m_pOwner->CheckWeaponSubType(pData->GetInt(MAGICDATA_WEAPON_SUBTYPE)))
				&& ::RandGet(100) < pData->GetInt(MAGICDATA_PERCENT) )
		{
			IMagicData*	pMagic		= m_pMagic;
			OBJID		idTarget	= m_idTarget;
			POINT		pos;
			pos.x			= m_pos.x;
			pos.y			= m_pos.y;

			switch(pData->GetInt(MAGICDATA_SORT))
			{
			case	MAGICSORT_RECRUIT:
				{
					m_pMagic		= pData;
					m_idTarget		= m_pOwner->GetID();
					m_pos.x			= m_pOwner->GetPosX();
					m_pos.y			= m_pOwner->GetPosY();
					ProcessRecruit();
				}
				break;
			case	MAGICSORT_SERIALCUT:
				{
					m_pMagic		= pData;
					m_idTarget		= pTarget->GetID();
					m_pos.x			= pTarget->GetPosX();
					m_pos.y			= pTarget->GetPosY();
					ProcessSerialCut();
				}
				break;
			}

			m_pMagic		= pMagic;
			m_idTarget		= idTarget;
			m_pos.x			= pos.x;
			m_pos.y			= pos.y;

			return true;
		}
	}

	return true;
}

bool CMagic::AutoAttackTarget(IRole* pTarget, bool bAutoActive20)
{
	int nPercentAdjust = 100;

	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(!bAutoActive20)
		{
			if( pData && (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_RANDOM)
					&& !m_pOwner->QueryTransformation()
					&& (!pData->GetInt(MAGICDATA_WEAPON_SUBTYPE)
						|| m_pOwner->CheckWeaponSubType(pData->GetInt(MAGICDATA_WEAPON_SUBTYPE))
						|| (pData->GetInt(MAGICDATA_SORT) == MAGICSORT_KO
							&& pTarget->GetLife()*100/pTarget->GetMaxLife(1)<=MAGIC_KO_LIFE_PERCENT))
					&& ::RandGet(100) < (nPercentAdjust*pData->GetInt(MAGICDATA_PERCENT)/100))
			{

				return MagicAttack(pData->GetInt(MAGICDATA_TYPE), pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), AUTOACTIVE_RANDOM);
			}
		}
		else
		{
			if( pData && (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & 0x20)
					&& !m_pOwner->QueryTransformation()
					&& (!pData->GetInt(MAGICDATA_WEAPON_SUBTYPE)
						|| m_pOwner->CheckWeaponSubType(pData->GetInt(MAGICDATA_WEAPON_SUBTYPE))
						|| (pData->GetInt(MAGICDATA_SORT) == MAGICSORT_KO
							&& pTarget->GetLife()*100/pTarget->GetMaxLife(1)<=MAGIC_KO_LIFE_PERCENT))
					&& ::RandGet(100) < (nPercentAdjust*pData->GetInt(MAGICDATA_PERCENT)/100))
			{
				return MagicAttack(pData->GetInt(MAGICDATA_TYPE), pTarget->GetID(), pTarget->GetPosX(), pTarget->GetPosY(), 0x20);
			}
		}
	}

	return false;
}

void CMagic::OnTimer(DWORD tCurr)
{
	if (!m_pMagic)
		return;
	switch (m_nMagicState)
	{
	case MAGICSTATE_INTONE:
		{
			if (!m_tIntone.IsActive() || m_tIntone.TimeOver())
			{
#ifdef ZLONG_DEBUG
				m_pOwner->SendSysMsg("DEBUG: chant ended");
#endif
				if (!Launch())
				{
					LockTarget(false);
					m_tApply.Clear();
					ResetDelay();
					break;
				}

				m_nMagicState	= MAGICSTATE_LAUNCH;
				m_nApplyTimes	= __max(1, m_pMagic->GetSTrackAmount());
				m_tApply.Startup(m_pMagic->GetApplyMS());
			}
		}
		break;
	case MAGICSTATE_LAUNCH:
		{
			if (!m_tApply.IsActive() || m_tApply.IsTimeOut())
			{
#ifdef ZLONG_DEBUG
				m_pOwner->SendSysMsg("Debug: casting ended");
#endif
				if (m_pMagic->GetInt(MAGICDATA_SORT) == MAGICSORT_ATTACK
					&& m_idTarget != ID_NONE)
				{
					IRole* pTarget = RoleManager()->QueryRole(m_idTarget);
					if(pTarget && !pTarget->IsAlive() && !pTarget->IsDead())
					{
						m_pOwner->Kill(pTarget, GetDieMode());
					}
				}

				LockTarget(false);

				ResetDelay();
			}
			else
			{
				break;
			}
		}
	case MAGICSTATE_DELAY:
		{
			if (!m_tDelay.IsActive())
			{
				m_nMagicState	= MAGICSTATE_NONE;
				break;
			}
			if(!m_bTempMagic
				&& m_bAutoAttack
				&& m_pMagic->GetInt(MAGICDATA_NEXT_MAGIC) != ID_NONE)
			{
				if (m_tDelay.IsActive() && !m_tDelay.TimeOver())
					break;
#ifdef ZLONG_DEBUG
				m_pOwner->SendSysMsg("Debug: running the next spell.");
#endif
				if(!FindMagic(m_pMagic->GetInt(MAGICDATA_NEXT_MAGIC)))
				{
					ASSERT(EquipWeaponMagic(SpawnMagicID(), m_pMagic->GetInt(MAGICDATA_NEXT_MAGIC), 0));
					m_tDelay.Clear();
					break;
				}
				m_nMagicState	= MAGICSTATE_NONE;
				MagicAttack(m_pMagic->GetInt(MAGICDATA_NEXT_MAGIC), m_idTarget, m_pos.x, m_pos.y);
				break;
			}
			if (m_tDelay.IsActive() && m_tDelay.TimeOver())
			{
#ifdef ZLONG_DEBUG
				m_pOwner->SendSysMsg("Debug: spell delay ended");
#endif
				m_nMagicState	= MAGICSTATE_NONE;
			}
		}
		break;
	case MAGICSTATE_NONE:
		if(m_bTempMagic)
		{
			DelTempMagic(m_pMagic->GetInt(MAGICDATA_TYPE));
			m_bTempMagic	= false;
		}
		break;
	}
}

bool CMagic::CheckType(int nType)
{
	return FindMagic(nType) != NULL;
}

bool CMagic::CheckLevel(int nType, int nLevel)
{
	IMagicData* pData = FindMagic(nType);
	if(pData && pData->GetInt(MAGICDATA_LEVEL) == nLevel)
		return true;
	return false;
}

bool CMagic::UpLevelByTask(int nType)
{
	IMagicData* pData = FindMagic(nType);
	if(!pData)
		return false;
	CHECKF(!IsWeaponMagic(pData->GetInt(MAGICDATA_TYPE)));

	int	nNewLevel = pData->GetInt(MAGICDATA_LEVEL) + 1;
	CHECKF(CMagic::FindMagicType(nType, nNewLevel));

	pData->SetInt(MAGICDATA_EXP, 0);
	pData->SetInt(MAGICDATA_LEVEL, nNewLevel);
	pData->Update();

	if ((pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0)
	{
		CMsgMagicInfo msg;
		IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(MAGICDATA_TYPE), nNewLevel, 0))
			m_pOwner->SendMsg(&msg);
	}

	return true;
}

IMagicData* CMagic::FindTempMagic(int nType)
{
	for(int i = 0; i < m_setTempMagic->GetAmount(); i++)
	{
		IMagicData* pData = m_setTempMagic->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_TYPE) == nType)
			return pData;
	}
	return NULL;
}

OBJID CMagic::AddTempMagic(int nType, int nLevel)
{
	if(!CMagic::FindMagicType(nType, nLevel))
	{
		::DataLogSave("Magic type not found: Type[%u] Level[%u].", nType, nLevel);
		return ID_NONE;
	}

	if(FindMagic(nType) || FindTempMagic(nType))
		return ID_NONE;

	IMagicData* pData = CMagicTempData::CreateNew();
	CHECKF(pData);
	ST_MAGIC_DATA data;
	memset(&data, 0L, sizeof(ST_MAGIC_DATA));
	data.idMagic	= CMagic::SpawnMagicID();
	IF_NOT(pData->Create(&data))
		return ID_NONE;
	OBJID idMagic	= data.idMagic;

	pData->SetInt(MAGICDATA_OWNERID, m_pOwner->GetID());
	pData->SetInt(MAGICDATA_TYPE, nType);
	pData->SetInt(MAGICDATA_LEVEL, nLevel);
	pData->SetInt(MAGICDATA_EXP, 0);
	pData->SetInt(MAGICDATA_UNLEARN, false);
	pData->FindType();
	pData->SetDelay(0);

	m_setTempMagic->AddObj(pData);
	return idMagic;
}

bool CMagic::DelTempMagic(int nType)
{
	IMagicData* pData = FindTempMagic(nType);
	if(!pData)
		return false;

	if(m_pMagic && m_pMagic->GetID() == pData->GetID())
		m_pMagic = NULL;
	m_setData->DelObj(pData->GetID());
	return true;
}

OBJID CMagic::LearnMagic(int nType, int nLevel , bool bSaveMagic , bool bSynchro )
{
	if(!CMagic::FindMagicType(nType, nLevel))
	{
		::DataLogSave("Magic type not found: Type[%u] Level[%u].", nType, nLevel);
		return ID_NONE;
	}

	if(FindMagic(nType))
	{
		return ID_NONE;
	}

	DWORD	dwExp	= 0;
	OBJID	idMagic	= ID_NONE;

	IMagicData* pData = NULL;
	if (bSaveMagic)
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "SELECT id FROM %s WHERE ownerid=%u && type=%d", _TBL_MAGIC, m_pOwner->GetID(), nType);
		CAutoPtr<IRecordset> pRes = _Database(PID)->CreateNewRecordset(szSQL);
		if(pRes)
			idMagic = pRes->GetInt(0);

		pData = CMagicData::CreateNew();
		CHECKF(pData);
		IF_NOT(pData->Create(GameDataDefault()->GetMagicData(), idMagic))
			return ID_NONE;
	}
	else
	{
		pData = CMagicTempData::CreateNew();
		CHECKF (pData);
		ST_MAGIC_DATA data;
		memset(&data, 0L, sizeof(ST_MAGIC_DATA));
		data.idMagic	= CMagic::SpawnMagicID();
		IF_NOT (pData->Create(&data))
			return ID_NONE;
		idMagic	= data.idMagic;
	}

	pData->SetInt(MAGICDATA_OWNERID, m_pOwner->GetID());
	pData->SetInt(MAGICDATA_TYPE, nType);
	pData->SetInt(MAGICDATA_LEVEL, nLevel);
	pData->SetInt(MAGICDATA_EXP, dwExp);
	pData->SetInt(MAGICDATA_UNLEARN, false);
	if(idMagic != ID_NONE)
	{
		pData->Update();
	}
	else
	{
		pData->SetInt(MAGICDATA_OLD_LEVEL, 0);
		idMagic = pData->InsertRecord();
	}
	pData->FindType();
	pData->SetDelay(0);

	if ((pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_HIDDEN) == 0 && bSynchro)
	{
		CMsgMagicInfo msg;
		IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL), pData->GetInt(MAGICDATA_EXP)))
			m_pOwner->SendMsg(&msg);
	}

	m_setData->AddObj(pData);
	return idMagic;
}

bool CMagic::UnlearnMagic(int nType, bool bDrop, bool bSynchro )
{
	IMagicData* pData = FindMagic(nType);
	if(!pData)
		return false;

	if(bDrop)
	{
		ASSERT(pData->DeleteRecord());
	}
	else
	{
		pData->SetInt(MAGICDATA_OLD_LEVEL, pData->GetInt(MAGICDATA_LEVEL));
		pData->SetInt(MAGICDATA_UNLEARN, true);
		pData->Update();
	}

	if(m_pMagic && m_pMagic->GetID() == pData->GetID())
	{
		m_nMagicState	= MAGICSTATE_NONE;
		m_pMagic = NULL;
	}
	m_setData->DelObj(pData->GetID());

	if(bSynchro)
	{
		CMsgAction	msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_pOwner->GetDir(), actionDropMagic, nType))
			m_pOwner->SendMsg(&msg);
	}

	NewTrainMgr()->OnUnlearnMagic(m_pOwner, nType);
	return true;
}

bool CMagic::EquipWeaponMagic(OBJID idMagic, int nType, int nLevel)
{

	CMagicTypeData* pType = CMagic::FindMagicType(nType, nLevel);
	CHECKF(pType);

	DWORD	dwExp = 0;

	IMagicData* pData = CMagicData::CreateNew();
	CHECKF(pData);
	IF_NOT(pData->Create(GameDataDefault()->GetMagicData(), idMagic))
		return false;

	pData->SetInt(MAGICDATA_ID_, idMagic);
	pData->SetInt(MAGICDATA_OWNERID, m_pOwner->GetID());
	pData->SetInt(MAGICDATA_TYPE, nType);
	pData->SetInt(MAGICDATA_LEVEL, nLevel);
	pData->SetInt(MAGICDATA_EXP, dwExp);
	pData->ClearUpdateFlags();
	pData->FindType();

	m_setData->DelObj(idMagic);
	m_setData->AddObj(pData);

	return true;
}

bool CMagic::UnequipWeaponMagic(OBJID idMagic)
{
	if(m_pMagic && m_pMagic->GetID() == idMagic)
	{
		m_pMagic		= NULL;
		m_bAutoAttack	= false;
	}
	return m_setData->DelObj(idMagic);
}

int	CMagic::GetExtendAtkRange	(CItem* pWeaponR, CItem* pWeaponL)
{
	CHECKF(m_pOwner);

	int nRange = 0;
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if (pData
				&& (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & AUTOACTIVE_FOREVER)
				&& MAGICSORT_ATKRANGE == pData->GetInt(MAGICDATA_SORT))
		{
			int nWeaponRequired = pData->GetInt(MAGICDATA_WEAPON_SUBTYPE);
			if (0 == nWeaponRequired
					|| (pWeaponR && pWeaponR->GetItemSubType() == nWeaponRequired)
					|| (pWeaponL && pWeaponL->GetItemSubType() == nWeaponRequired))
			{
				nRange += GetPower();
			}
		}
	}

	return nRange;
}

int CMagic::HitByMagic()
{
	CHECKF(m_pMagic);

	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_MAGIC)
	{
		if (m_pMagic->GetInt(MAGICDATA_USE_XP) == TYPE_XPSKILL)
			return MAGICTYPE_XPSKILL;
		else if (m_pMagic->GetInt(MAGICDATA_USE_XP) == 3)
			return 3;
	}
	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_MAGIC)
		return MAGICTYPE_NORMAL;

	CItem* pItem = m_pOwner->GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_ITEM && pItem && pItem->GetMgcMinAtk() > 0)
	{
		if (m_pMagic->GetInt(MAGICDATA_USE_XP) == TYPE_XPSKILL)
			return MAGICTYPE_XPSKILL;
		else
			return (m_pMagic->GetInt(MAGICDATA_USE_XP) == 3) ? 3 : MAGICTYPE_NORMAL;
	}

	return MAGICTYPE_NONE;
}

DAMAGE_INFO* CMagic::GetDmgInfo(DAMAGE_INFO* pInfo)
{
	CHECKF(pInfo);
	memset(pInfo, 0, sizeof(DAMAGE_INFO));
	if(m_pMagic->GetInt(MAGICDATA_USE_XP) == TYPE_XPSKILL)
		pInfo->ucXpSkill	= 1;
	if(m_pMagic->GetInt(MAGICDATA_SORT) == MAGICSORT_ATTACK && m_pMagic->GetSTrackAmount() > 0)
		pInfo->ucBiteFlag	= 1;
	pInfo->usType	= DAMAGETYPE_PHYSICAL;
	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_MAGIC)
		pInfo->usType	= DAMAGETYPE_MAGIC;
	CItem* pItem = m_pOwner->GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_ITEM && pItem && pItem->GetMgcMinAtk() > 0)
		pInfo->usType	= DAMAGETYPE_MAGIC;
	return pInfo;
}

bool CMagic::HitByWeapon()
{
	CHECKF(m_pMagic);

	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_WEAPON)
		return true;

	CItem* pItem = m_pOwner->GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(m_pMagic->GetInt(MAGICDATA_WEAPON_HIT) == HIT_BY_ITEM && pItem && pItem->GetMgcMinAtk() <= 0)
		return true;

	return false;
}

void CMagic::ResetDelay()
{
	CHECK(m_pMagic && m_pOwner);

	int nSort = m_pMagic->GetInt(MAGICDATA_SORT);
	int nAddDelay = 0;
	CUser* pUser = m_pOwner->QueryOwnerUser();
	if(pUser)
	{
		CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
		if(pOfficial)
		{
			if(nSort == MAGICSORT_REBORN)
				nAddDelay = pOfficial->GetPart14() * 1000;
			else if(nSort == 70)
				nAddDelay = pOfficial->GetPart48() * 1000;
			else if(nSort == 71)
				nAddDelay = pOfficial->GetPart51() * 1000;
		}
	}

	m_nDelay	= m_nRawDelay;
	m_nMagicState	= MAGICSTATE_DELAY;
	m_tDelay.Update();
	if (m_pMagic)
	{
		m_pMagic->SetDelay(nAddDelay);
		m_pMagic->StartDelay();
	}
}

bool CMagic::AdjustPosByTrack(int nStepIndex, bool bAtkerPenetrable , bool bTargetPenetrable )
{
	CHECKF(m_pOwner);
	CHECKF(m_pMagic);

	CMapPtr pMap = m_pOwner->GetMap();
	if (!pMap)
		return false;

	int	nTargetPosX = m_pOwner->GetPosX();
	int nTargetPosY = m_pOwner->GetPosY();
	IRole*	pTarget	= RoleManager()->QueryRole(m_idTarget);
	if (pTarget)
	{
		nTargetPosX	= pTarget->GetPosX();
		nTargetPosY	= pTarget->GetPosY();
	}

	if (nStepIndex >= 0 && nStepIndex < m_pMagic->GetTTrackAmount())
	{
		const ST_TRACK& track = m_pMagic->GetTTrackByIndex(nStepIndex);
		for (int i=0; i<m_setTargetLocked.size(); i++)
		{
			DEBUG_TRY
			OBJID idTarget	= m_setTargetLocked[i];
			if (idTarget == ID_NONE)
				continue;

			IRole*	pTarget	= m_pOwner->FindAroundRole(idTarget);
			if (!pTarget)
				continue;

			int nNewX	= pTarget->GetPosX();
			int nNewY	= pTarget->GetPosY();

			UCHAR ucAtkDir = ::GetDirByPos(m_pOwner->GetPosX(), m_pOwner->GetPosY(), pTarget->GetPosX(), pTarget->GetPosY());

			int nMoveDir = (ucAtkDir + track.ucDir) % 8;

			CUser* pTargetUser = NULL;
			pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser));
			for (int i=0; i<track.ucStep; i++)
			{
				int nTmpX = (nNewX + _DELTA_X[nMoveDir]);
				int nTmpY = (nNewY + _DELTA_Y[nMoveDir]);
				if (pTargetUser && pTargetUser->QueryRole()->QueryStatus(159) && !pTargetUser->IsTrackEnable(pTargetUser->GetMapID(), nTmpX, nTmpY))
					continue;
				if (pMap->IsMoveEnable(nNewX, nNewY, nTmpX, nTmpY, track.ucAlt)
					|| (bTargetPenetrable && pMap->IsStandEnable(nTmpX, nTmpY)))
				{
					nNewX	= nTmpX;
					nNewY	= nTmpY;
				}
			}

			{
#ifdef _DEBUG
				if (pTargetUser)
				{

					pTargetUser->SendSysMsg("Debug: track step [%d], move from [%d, %d] to [%d, %d]",
						nStepIndex, pTargetUser->GetPosX(), pTargetUser->GetPosY(), nNewX, nNewY);
				}
#endif
				pTarget->ProcessOnMove(MOVEMODE_TRACK);
				pTarget->SyncTrackTo(nNewX, nNewY, (nMoveDir+4)%8, track.idAction);

			}
			DEBUG_CATCH("Process adjust target track error.")
		}
	}

	if (nStepIndex >= 0 && nStepIndex < m_pMagic->GetSTrackAmount())
	{
		int nNewX	= m_pOwner->GetPosX();
		int nNewY	= m_pOwner->GetPosY();

		UCHAR ucAtkDir = m_pOwner->GetDir();
		if (pTarget)
			ucAtkDir = ::GetDirByPos(m_pOwner->GetPosX(), m_pOwner->GetPosY(), nTargetPosX, nTargetPosY);

		const ST_TRACK& track	= m_pMagic->GetSTrackByIndex(nStepIndex);
		int nMoveDir = (ucAtkDir + track.ucDir) % 8;

		CUser* pUser = NULL;
		m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser));
		for (int i=0; i<track.ucStep; i++)
		{
			int nTmpX = (nNewX + _DELTA_X[nMoveDir]);
			int nTmpY = (nNewY + _DELTA_Y[nMoveDir]);
			if (pUser && pUser->QueryRole()->QueryStatus(159) && !pUser->IsTrackEnable(pUser->GetMapID(), nTmpX, nTmpY))
				continue;
			if (pMap->IsMoveEnable(nNewX, nNewY, nTmpX, nTmpY, track.ucAlt)
				|| (bAtkerPenetrable && pMap->IsStandEnable(nTmpX, nTmpY)))
			{
				nNewX	= nTmpX;
				nNewY	= nTmpY;
			}
		}

		{
#ifdef _DEBUG

			m_pOwner->SendSysMsg("Debug: track step [%d], move from [%d, %d] to [%d, %d]",
				nStepIndex, m_pOwner->GetPosX(), m_pOwner->GetPosY(), nNewX, nNewY);
#endif
			m_pOwner->ProcessOnMove(MOVEMODE_TRACK);
			m_pOwner->SyncTrackTo(nNewX, nNewY, nMoveDir, track.idAction);
		}
	}

	return true;
}

bool CMagic::LockTarget(bool bLock)
{
	if (m_bTargetLocked == bLock)
		return true;

	int nAction = actionLockUser;
	if (!bLock)
		nAction	= actionUnlockUser;

	int nLockSecs	= m_pMagic->GetLockSecs();
	CMsgAction	msg;
	if (msg.Create(m_pOwner->GetID(), m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_pOwner->GetDir(), nAction))
		m_pOwner->BroadcastRoomMsg(&msg, true);
	if (bLock)
	{
		m_pOwner->AttachStatus(STATUS_LOCK, 0, nLockSecs, 0, 0, 0, 0);
		m_pOwner->AttachStatus(137, 0, nLockSecs, 0, 0, 0, 0);
	}
	else
		m_pOwner->DetachStatus(STATUS_LOCK);

	vector<OBJID>::iterator	it = m_setTargetLocked.begin();
	for (; it!=m_setTargetLocked.end(); it++)
	{
		IRole* pRole = RoleManager()->QueryRole(*it);
		if (pRole)
		{
			CMsgAction msg;
			if (msg.Create(pRole->GetID(), pRole->GetPosX(), pRole->GetPosY(), pRole->GetDir(), nAction))
			{
				pRole->BroadcastRoomMsg(&msg, true);
			}
			if (bLock)
				pRole->AttachStatus(STATUS_LOCK, 0, nLockSecs, 0, 0, 0, 0);
			else
				pRole->DetachStatus(STATUS_LOCK);
		}
	}
	m_bTargetLocked	= bLock;
	return true;
}

void CMagic::SetTraceTarget(IRole* pTarget)
{
	CHECK(m_pMagic && m_pOwner && pTarget);
	m_pOwner->AttachStatus(137, pTarget->GetID(), m_pMagic->GetLockSecs(), 0, 0, 0, 0);
}

int CMagic::GetPower(int nStepIndex )
{
	CHECKF(m_pMagic);

	CUser* pUser = NULL;
	int nCount = 0;
	if(m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if(m_pMagic->GetInt(MAGICDATA_GROUP_TYPE) == 1)
		{
			for(int i = 0; i < pUser->GetEudemonAmount(); i++)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
				if(pEudemon && pEudemon->QueryRole()->QueryMagic() && pEudemon->QueryRole()->QueryMagic()->FindMagic(m_pMagic->GetInt(MAGICDATA_TYPE)))
					nCount++;
			}
		}
		else if(m_pMagic->GetInt(MAGICDATA_GROUP_TYPE) == 2)
		{
			for(int i = 0; i < m_setUnionPos.size(); i++)
			{
				EudemonPos_ST	info = m_setUnionPos[i];
				CEudemon* pEudemon = pUser->QueryEudemonByID(info.idEudemon);
				if(pEudemon && pEudemon->QueryRole()->QueryMagic() && pEudemon->QueryRole()->QueryMagic()->FindMagic(m_pMagic->GetInt(MAGICDATA_TYPE)))
				{
					if(pUser->QueryRole()->GetPosX() + info.usPosX == pEudemon->QueryRole()->GetPosX()
							&& pUser->QueryRole()->GetPosY() + info.usPosY == pEudemon->QueryRole()->GetPosY())
						nCount++;
				}
			}
		}
	}

	int nUnionLevel = 0;
	if(nCount > 0)
		nUnionLevel = nCount;
	bool bFlag1 = IsMagicFlag(m_pMagic, 1);
	if(IsMagicFlag(m_pMagic, 3) || IsMagicFlag(m_pMagic, 7))
	{
		nUnionLevel = -1;
		int nType = m_pMagic->GetInt(MAGICDATA_TYPE);
		CUser* pOwnerUser = m_pOwner->QueryOwnerUser();
		if(pOwnerUser && pOwnerUser->QueryRole()->QueryMagic()->FindMagic(nType))
		{
			nUnionLevel = 0;
			for(int i = 0; i < pOwnerUser->QueryEudemonPackage()->Size(); i++)
			{
				CEudemon* pEudemon = pOwnerUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
				if(pEudemon && pEudemon->IsPart12() && pEudemon->QueryRole()->IsAlive() && pEudemon->QueryRole()->QueryMagic())
				{
					if(bFlag1 && !pEudemon->QueryRole()->QueryStatus(150))
						continue;
					if(pEudemon->QueryRole()->QueryMagic()->FindMagic(nType))
						nUnionLevel++;
				}
			}
		}
	}

	if(nUnionLevel > m_pMagic->GetInt(MAGICDATA_LEVEL))
	{
		ST_MAGIC_DATA	data;
		memset(&data, 0L, sizeof(ST_MAGIC_DATA));
		data.idOwner	= m_pOwner->GetID();
		data.usType		= m_pMagic->GetInt(MAGICDATA_TYPE);
		data.usLevel	= nUnionLevel;
		data.idMagic	= 1;
		int nPower = 0;
		IMagicData* pData = CMagicTempData::CreateNew();
		if(pData->Create(&data))
		{
			if(!pData->FindType())
			{
				LOGWARNING("magictype:Type[%u] Level[%u] not found when getpower.", data.usType, data.usLevel);
				return 0;
			}
			if (nStepIndex >= 0 && nStepIndex < pData->GetSTrackAmount())
			{
				nPower = pData->GetSTrackByIndex(nStepIndex).nPower;
				pData->ReleaseByOwner();
				return nPower;
			}
			nPower = pData->GetInt(MAGICDATA_POWER);
		}
		pData->ReleaseByOwner();
		return nPower;
	}

	if (nStepIndex >= 0 && nStepIndex < m_pMagic->GetSTrackAmount())
	{
		const ST_TRACK&	track = m_pMagic->GetSTrackByIndex(nStepIndex);
		return track.nPower;
	}

	return m_pMagic->GetInt(MAGICDATA_POWER);
}

BOOL CMagic::HaveXpMagic()
{
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICDATA_USE_XP) == TYPE_XPSKILL)
			return true;
	}
	return false;
}

bool CMagic::AutoLearnMagic()
{
	const int	MAX_AUTO_LEARN_RAND = 10000;
	bool bLearnMagic = false;
	DWORD	dwProf = m_pOwner->GetProfession();
	for(int i = 0; i < AutoMagicTypeSet()->GetAmount(); i++)
	{
		CMagicTypeData* pData = AutoMagicTypeSet()->GetObjByIndex(i);
		if(pData && pData->GetInt(MAGICTYPEDATA_AUTO_LEARN)
			&& m_pOwner->GetLev() >= pData->GetInt(MAGICTYPEDATA_LEARN_LEVEL)
			&& CheckProfession(dwProf, pData->GetInt(MAGICTYPEDATA_NEED_PROFMASK))
			&& ::RandGet(MAX_AUTO_LEARN_RAND) < pData->GetInt(MAGICTYPEDATA_AUTO_LEARN_PROB)
			&& FindMagic(pData->GetInt(MAGICTYPEDATA_TYPE)) == NULL)
		{
			m_pOwner->MagicTypeAction(pData->GetInt(MAGICTYPEDATA_TYPE), pData->GetInt(MAGICTYPEDATA_LEVEL), 1, 1);
			bLearnMagic = true;
		}
	}

	return bLearnMagic;
}

bool CMagic::CheckProfession(DWORD dwProf, DWORD dwNeedProf)
{
	DWORD dwProfMask = Prof2Mask(dwProf);
	if (dwProfMask != 0)
	{
		const DWORD		PROF_MASK_USER		= 0x0000003F;
		if ((dwNeedProf&PROF_MASK_USER) == 0 || (dwProfMask & dwNeedProf) != 0)
			return true;
	}
	else
	{
		const DWORD		PROF_MASK_EVOLVE0	= 0x00003FC0;
		const DWORD		PROF_MASK_EVOLVE1	= 0x0000C000;
		const DWORD		PROF_MASK_EVOLVE2	= 0x00FF0000;

		dwProfMask = 0;
		DWORD dwProf1 = dwProf/100;
		if (dwProf1 > 0)
			dwProfMask = 1 << (dwProf1 - 1 + MAX_USER_PROFS);
		if ((dwNeedProf & PROF_MASK_EVOLVE0)!= 0 && (dwNeedProf & dwProfMask) == 0)
			return false;

		dwProfMask = 0;
		DWORD dwProf2 = dwProf/10 % 10;
		if (dwProf2 > 0)
			dwProfMask = 1 << (dwProf2 - 1 + MAX_USER_PROFS+8);
		if ((dwNeedProf & PROF_MASK_EVOLVE1)!= 0 && (dwNeedProf & dwProfMask) == 0)
			return false;

		dwProfMask = 0;
		DWORD dwProf3 = dwProf%10;
		if (dwProf3 > 0)
			dwProfMask = 1 << (dwProf3 - 1 + MAX_USER_PROFS+8+2);
		if ((dwNeedProf & PROF_MASK_EVOLVE2)!= 0 && (dwNeedProf & dwProfMask) == 0)
			return false;

		return true;
	}

	return false;
}

int CMagic::GetMgcAtkDistance(IMagicData* pData)
{
	CHECKF(pData && m_pOwner);
	int nDistance = pData->GetInt(MAGICDATA_DISTANCE);
	IStatus* pStatus = m_pOwner->QueryStatus(71);
	if(pStatus)
	{
		int nAdjust = CRole::AdjustDataEx(nDistance, pStatus->GetPower(), 0);
		nDistance	= nAdjust > 0 ? nAdjust : 0;
	}
	return nDistance;
}

bool CMagic::IsMagicFlag(IMagicData* pData, int nIndex)
{
	switch(nIndex)
	{
	case 1:
		return (pData->GetInt(MAGICDATA_FLAG) & 1) != 0;
	case 2:
		return ((pData->GetInt(MAGICDATA_FLAG) >> 1) & 1) != 0;
	case 3:
		return pData->GetInt(MAGICDATA_GROUP_TYPE) == 4;
	case 4:
		return ((pData->GetInt(MAGICDATA_FLAG) >> 2) & 1) != 0;
	case 5:
		return ((pData->GetInt(MAGICDATA_FLAG) >> 3) & 1) != 0;
	case 6:
		return ((pData->GetInt(MAGICDATA_FLAG) >> 4) & 1) != 0;
	case 7:
		return pData->GetInt(MAGICDATA_GROUP_TYPE) == 7;
	}
	return false;
}

bool CMagic::HaveFlag1Magic()
{
	for(int i = 0; i < m_setData->GetAmount(); i++)
	{
		IMagicData* pData = m_setData->GetObjByIndex(i);
		if(pData && (pData->GetInt(MAGICDATA_FLAG) & 1))
			return true;
	}
	return false;
}

int CMagic::GetMagicKindMask(int nUseXp, int nTrackID)
{
	if(nUseXp == 1)
	{
		if(nTrackID == 0)
			return 2;
		if(nTrackID > 0)
			return 4;
	}
	else if(nUseXp == 0)
	{
		if(nTrackID == 0)
			return 8;
		if(nTrackID > 0)
			return 16;
	}
	return 0;
}

int CMagic::GetLevDiffPercent(CUser* pUser, IRole* pTarget)
{
	if(!pUser || !pTarget)
		return 0;

	int nTargetLev = 0;
	if(pTarget->IsObjType(OBJ_MONSTER))
		nTargetLev = pTarget->GetLevAddition(0) + pTarget->GetLevTotal(0);
	else if(pTarget->IsObjType(OBJ_USER))
		nTargetLev = pTarget->GetLevTotal(0);

	int nDiff = nTargetLev - (int)pUser->QueryRole()->GetLevTotal(0);
	if(nDiff >= 200)
		return 20;
	if(nDiff >= 100)
		return 25;
	if(nDiff >= 50)
		return 35;
	if(nDiff >= 30)
		return 40;
	if(nDiff >= 20)
		return 45;
	if(nDiff >= 10)
		return 50;
	if(nDiff >= 5)
		return 55;
	if(nDiff >= 3)
		return 60;
	if(nDiff >= 2)
		return 65;
	if(nDiff >= 1)
		return 70;
	return 90;
}
