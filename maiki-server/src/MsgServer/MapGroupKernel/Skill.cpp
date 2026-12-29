#include "Skill.h"
#include "User.h"
#include "MapGroup.h"
#include "ItemType.h"
#include "GameConfig.h"
#include "MsgLifeSkillInfo.h"
#include "MsgFlushExp.h"
#include "MsgAction.h"

MYHEAP_IMPLEMENTATION(CSkill,s_heap)

static const DWORD	s_setTrainSkillExp[100] = {
	1, 4, 14, 33, 64, 112, 178, 268, 383, 528, 706, 921, 1175, 1473, 1818, 2213, 2662, 3169, 3736, 4368,
	5069, 5841, 6689, 7615, 8624, 9720, 10905, 12183, 13558, 15034, 16615, 18303, 20103, 22019, 24053, 26210, 28493, 30906, 33452, 36136,
	38961, 41931, 45049, 48320, 51746, 55332, 59081, 62997, 67083, 71345, 75784, 80405, 85212, 90209, 95399, 100785, 106372, 112164, 118164, 124376,
	130803, 137451, 144321, 151418, 158747, 166309, 174111, 182154, 190444, 198983, 207776, 216826, 226137, 235714, 245559, 255677, 266071, 276745, 287703, 298950,
	310488, 322321, 334454, 346890, 359633, 372686, 386055, 399742, 413751, 428086, 442752, 457751, 473088, 488766, 504790, 521163, 537890, 554973, 572417, 590226,
};
CSkill::CSkill(PROCESS_ID idProcess, CUser* pUser)
{
	CHECK(pUser);
	m_pOwner	= pUser;
	m_idProcess	= idProcess;
	m_setSkill	= CSkillSet::CreateNew(true);
	m_nPart75	= 0;
}

CSkill::~CSkill()
{
	SAFE_RELEASE(m_setSkill);
}

bool CSkill::LoadInfo(IRecordset* pRes)
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(m_idProcess));
	CHECKF(m_setSkill);
	CHECKF(m_pOwner);

	CHECKF(m_setSkill->Create(pRes));
	return true;
}

bool CSkill::SendInfo(CUser* pUser)
{
	for(int i = m_setSkill->GetAmount()-1; i >= 0; i--)
	{
		CSkillData* pData = m_setSkill->GetObjByIndex(i);
		if(!pData || !pData->GetInt(SKILLDATA_TYPE))
			continue;

		if(IsTrainSkill(pData->GetInt(SKILLDATA_TYPE)))
		{
			CMsgLifeSkillInfo msg;
			IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(SKILLDATA_TYPE), CalcTrainSkillLev(0, pData->GetInt(SKILLDATA_EXP)), pData->GetInt(SKILLDATA_EXP), pData->GetInt(SKILLDATA_EXP_REWARD) ))
				pUser->SendMsg(&msg);
		}
		else
		{
			if(SkillTypeSet()->GetObj(pData->GetInt(SKILLDATA_TYPE), pData->GetInt(SKILLDATA_LEVEL)))
			{
				CMsgLifeSkillInfo msg;
				IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(SKILLDATA_TYPE), pData->GetInt(SKILLDATA_LEVEL), pData->GetInt(SKILLDATA_EXP)))
					pUser->SendMsg(&msg);
			}
			else
			{
				LOGWARNING("A character learned an illegal skill: [%s][%d].", m_pOwner->GetName(), m_pOwner->GetID());
				m_setSkill->DelObj(pData->GetID());
			}
		}
	}

	return true;
}

void CSkill::SaveInfo()
{
	for(int i = 0; i < m_setSkill->GetAmount(); i++)
	{
		CSkillData* pData = m_setSkill->GetObjByIndex(i);
		IF_OK(pData)
			pData->Update();
	}
}

bool CSkill::CheckSkillLevel(OBJID idSkillType, int nLevel)
{
	CSkillData* pData = QuerySkill(idSkillType);
	return pData && pData->GetInt(SKILLDATA_LEVEL) == nLevel;
}

bool CSkill::UpLevel(OBJID idSkillType)
{
	CSkillData* pData = QuerySkill(idSkillType);
	if(!pData)
		return false;

	int nNewLevel = pData->GetInt(SKILLDATA_LEVEL) + 1;
	CHECKF(SkillTypeSet()->GetObj(idSkillType, nNewLevel));

	pData->SetInt(SKILLDATA_EXP, 0);
	pData->SetInt(SKILLDATA_LEVEL, nNewLevel);
	pData->Update();

	CMsgLifeSkillInfo msg;
	IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(SKILLDATA_TYPE), nNewLevel, 0))
		m_pOwner->SendMsg(&msg);

	return true;
}

CSkillData* CSkill::QueryTrainSkill(DWORD nData, bool bCreate)
{
	OBJID idSkillType = (nData / 10) % 100 + SKILLTYPE_TRAIN_FIRST;
	CSkillData* pData = QuerySkill(idSkillType);
	if(!pData && bCreate)
	{
		AwardSkill(idSkillType, 0, true, true);
		pData = QuerySkill(idSkillType);
	}

	return pData;
}

CSkillData* CSkill::QuerySkill(OBJID idSkillType)
{
	for(int i = 0; i < m_setSkill->GetAmount(); i++)
	{
		CSkillData* pData = m_setSkill->GetObjByIndex(i);
		if(pData && pData->GetInt(SKILLDATA_TYPE) == idSkillType)
			return pData;
	}

	return NULL;
}

bool CSkill::AddExpSub(int nExp)
{
	if(m_pSkill->GetInt(SKILLTYPEDATA_OFFSET + 16) > 0)
	{
		int nAllExp = m_pSkill->GetInt(SKILLDATA_EXP) + nExp;
		m_pSkill->SetInt(SKILLDATA_EXP, nAllExp);

		CMsgFlushExp msg;
		IF_OK(msg.Create(MSGFLUSHEXP_SKILL, m_pSkill->GetInt(SKILLDATA_TYPE), nAllExp))
			m_pOwner->SendMsg(&msg);

		CheckUpLevel(true);
		return true;
	}

	return false;
}

bool CSkill::CheckUpLevel(bool bSend)
{
	CHECKF(m_pSkill);

	int nNeedExp = m_pSkill->GetInt(SKILLTYPEDATA_OFFSET + 16);
	if(nNeedExp > 0 && m_pSkill->GetInt(SKILLDATA_EXP) >= nNeedExp)
	{
		int nNewLevel = m_pSkill->GetInt(SKILLDATA_LEVEL) + 1;
		m_pSkill->SetInt(SKILLDATA_EXP, 0);
		m_pSkill->SetInt(SKILLDATA_LEVEL, nNewLevel);
		m_pSkill->FindType();
		m_pSkill->Update();

		if(bSend)
		{
			CMsgLifeSkillInfo msg;
			IF_OK(msg.Create(m_pOwner->GetID(), m_pSkill->GetInt(SKILLDATA_TYPE), nNewLevel, 0))
				m_pOwner->SendMsg(&msg);
		}
	}

	return true;
}

bool CSkill::AddTrainExp(int nExp)
{
	DWORD dwOldExp = m_pSkill->GetInt(SKILLDATA_EXP);
	if(nExp < 0 && dwOldExp < (DWORD)(-nExp))
		return false;

	DWORD dwAllExp = dwOldExp + nExp;
	if(dwAllExp >= s_setTrainSkillExp[100-1])
		dwAllExp = s_setTrainSkillExp[100-1];
	m_pSkill->SetInt(SKILLDATA_EXP, dwAllExp);

	CMsgFlushExp msg;
	IF_OK(msg.Create(MSGFLUSHEXP_SKILL, m_pSkill->GetInt(SKILLDATA_TYPE), dwAllExp))
		m_pOwner->SendMsg(&msg);

	CItemTypeData* pType = ItemType()->QueryItemType((m_pSkill->GetInt(SKILLDATA_TYPE) + 106600) * 10);
	if(pType && dwAllExp > dwOldExp)
		m_pOwner->SendSysMsg("Congratulations! Your training skill on %s gained %d points.", pType->GetStr(ITEMTYPEDATA_NAME), nExp);

	CheckTrainLev(true);
	return true;
}

bool CSkill::ClaimReward(DWORD nData, int nRewardLev, bool bTest)
{
	CSkillData* pData = QueryTrainSkill(nData, false);
	CHECKF(pData);

	int nLevel = pData->GetInt(SKILLDATA_LEVEL);
	DWORD dwBit = 0;
	switch(nRewardLev)
	{
	case 70:
		dwBit = 1;
		break;
	case 80:
		dwBit = 2;
		break;
	case 100:
		dwBit = 4;
		break;
	case 132:
		dwBit = 8;
		break;
	default:
		::DataLogSave("Eudemon training skill reward record: wrong reward level (%u) in the Action parameter!", nRewardLev);
		return false;
	}

	DWORD dwReward = pData->GetInt(SKILLDATA_EXP_REWARD);
	if(dwBit != 8)
	{
		if(nLevel < nRewardLev - 1)
			return false;
	}
	else
	{
		if(nLevel < TRAINSKILL_LEVEL_MAX || (dwReward & 4) != 4)
			return false;
	}

	bool bClaimed = (dwReward & dwBit) == dwBit;
	if(bTest)
		return !bClaimed;
	if(bClaimed)
		return false;

	pData->SetInt(SKILLDATA_EXP_REWARD, dwReward | dwBit);
	pData->Update();

	CMsgLifeSkillInfo msg;
	IF_OK(msg.Create( m_pOwner->GetID(), pData->GetInt(SKILLDATA_TYPE), pData->GetInt(SKILLDATA_LEVEL), pData->GetInt(SKILLDATA_EXP), pData->GetInt(SKILLDATA_EXP_REWARD) ))
		m_pOwner->SendMsg(&msg);

	return true;
}

void CSkill::ClearReward(DWORD dwMask)
{
	for(int i = 0; i < m_setSkill->GetAmount(); i++)
	{
		CSkillData* pData = m_setSkill->GetObjByIndex(i);
		if(pData)
		{
			pData->SetInt(SKILLDATA_EXP_REWARD, pData->GetInt(SKILLDATA_EXP_REWARD) & ~dwMask);
			pData->Update();
		}
	}
}

int CSkill::CalcTrainSkillLev(int nLev, int nExp)
{
	if(nExp <= 0)
		return 0;

	int nCount = 0;
	for(const DWORD* p = s_setTrainSkillExp; p < s_setTrainSkillExp + 100; p++, nCount++)
	{
		if((DWORD)nExp < *p)
			break;
	}
	if(nCount > 100)
		nCount = 100;

	return nCount - 1;
}

bool CSkill::CheckTrainLev(bool bSend)
{
	CHECKF(m_pSkill);

	int nNewLevel = CalcTrainSkillLev(m_pSkill->GetInt(SKILLDATA_LEVEL), m_pSkill->GetInt(SKILLDATA_EXP));
	int nOldLevel = m_pSkill->GetInt(SKILLDATA_LEVEL);
	if(nOldLevel == nNewLevel)
		return true;

	m_pSkill->SetInt(SKILLDATA_LEVEL, nNewLevel);
	m_pSkill->Update();

	if(bSend)
	{
		CMsgLifeSkillInfo msg;
		IF_OK(msg.Create( m_pOwner->GetID(), m_pSkill->GetInt(SKILLDATA_TYPE), m_pSkill->GetInt(SKILLDATA_LEVEL), 0, m_pSkill->GetInt(SKILLDATA_EXP_REWARD) ))
			m_pOwner->SendMsg(&msg);
	}

	CItemTypeData* pType = ItemType()->QueryItemType((m_pSkill->GetInt(SKILLDATA_TYPE) + 106600) * 10);
	if(!pType)
		return true;

	if(nNewLevel > nOldLevel)
		m_pOwner->SendSysMsg("Congratulations! Your training skill on %s rose by %d level(s).", pType->GetStr(ITEMTYPEDATA_NAME), nNewLevel - nOldLevel);
	if(nNewLevel >= TRAINSKILL_LEVEL_MAX)
		m_pOwner->SendSysMsg("Your training skill on %s has reached the maximum level.", pType->GetStr(ITEMTYPEDATA_NAME));

	return true;
}

bool CSkill::IsTrainSkill(int nType)
{
	return nType >= SKILLTYPE_TRAIN_FIRST && nType < SKILLTYPE_TRAIN_LAST;
}

bool CSkill::AddExp(int nType, int nExp)
{
	CHECKF(m_pOwner);

	CSkillData* pSkill = QuerySkill(nType);
	if(!pSkill)
		return false;

	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = m_pOwner->GetFatigueState();
		if(nFatigue == 1)
			nExp = nExp / 2;
		else if(nFatigue == 2)
			return false;
	}

	CSkillData* pOldSkill = m_pSkill;
	m_pSkill = pSkill;
	bool bRet;
	if(IsTrainSkill(nType))
		bRet = AddTrainExp(nExp);
	else
		bRet = AddExpSub(nExp);
	m_pSkill = pOldSkill;

	return bRet;
}

OBJID CSkill::AwardSkill(OBJID idSkillType, int nLevel, bool bInsert, bool bSend)
{
	if(idSkillType < SKILLTYPE_TRAIN_FIRST || idSkillType >= SKILLTYPE_TRAIN_LAST)
	{
		if(!SkillTypeSet()->GetObj(idSkillType, nLevel))
		{
			::DataLogSave("Skill type not found: Type[%u] Level[%u].", idSkillType, nLevel);
			return ID_NONE;
		}

		if(QuerySkill(idSkillType))
			return ID_NONE;
	}

	CSkillData* pData = NULL;
	if(bInsert)
	{
		pData = CSkillData::CreateNew();
		CHECKF(pData);
		IF_NOT(pData->Create(Database(), ID_NONE))
			return ID_NONE;

		pData->SetInt(SKILLDATA_OWNERID, m_pOwner->GetID());
		pData->SetInt(SKILLDATA_TYPE, idSkillType);
		pData->SetInt(SKILLDATA_LEVEL, nLevel);
		CHECKF(pData->InsertRecord());
	}
	else
	{
		ASSERT(!"Not support now.");
		return ID_NONE;
	}

	pData->FindType();

	if(bSend)
	{
		CMsgLifeSkillInfo msg;
		IF_OK(msg.Create(m_pOwner->GetID(), pData->GetInt(SKILLDATA_TYPE), pData->GetInt(SKILLDATA_LEVEL), pData->GetInt(SKILLDATA_EXP)))
			m_pOwner->SendMsg(&msg);
	}

	m_setSkill->AddObj(pData);
	return idSkillType;
}

bool CSkill::DropSkill(OBJID idSkillType, bool bDelete, bool bSend)
{
	CSkillData* pData = QuerySkill(idSkillType);
	if(!pData)
		return false;

	if(bDelete)
		ASSERT(pData->DeleteRecord());

	if(m_pSkill && m_pSkill->GetID() == pData->GetID())
		m_pSkill = NULL;
	m_setSkill->DelObj(pData->GetID());

	if(bSend)
	{
		CMsgAction msg;
		IF_OK(msg.Create(m_pOwner->GetID(), m_pOwner->GetPosX(), m_pOwner->GetPosY(), m_pOwner->GetDir(), actionDropLifeSkill, idSkillType))
			m_pOwner->SendMsg(&msg);
	}

	return true;
}
