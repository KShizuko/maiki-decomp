#include "BitIdSet.h"
#include <stdlib.h>
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include "Hero.h"

CBitIdSet	g_objBitIdSet;

CBitIdSet::CBitIdSet()
{
}

CBitIdSet::~CBitIdSet()
{
}

std::vector<DWORD>* CBitIdSet::GetList(int nIndex)
{
	if ((unsigned int)nIndex > 4)
		return NULL;
	return &m_setId[nIndex];
}

void CBitIdSet::ClearAll(void)
{
	for (int i = 0; i < 5; i++)
		m_setId[i].clear();
	m_setTrainSkill.clear();
}

BOOL CBitIdSet::SetMask(DWORD dwLow, DWORD dwHigh, int nIndex)
{
	std::vector<DWORD>* pList = this->GetList(nIndex);
	if (!pList)
		return false;
	pList->clear();

	DWORD dwBase;
	switch (nIndex)
	{
	case 0:	dwBase = 41000;	break;
	case 1:	dwBase = 42000;	break;
	case 2:	dwBase = 43000;	break;
	case 3:	dwBase = 44000;	break;
	case 4:	dwBase = 45000;	break;
	default:
		return false;
	}

	unsigned __int64 i64Mask = ((unsigned __int64)dwHigh << 32) | dwLow;
	for (int i = 0; i < 64; i++)
	{
		if (i64Mask & ((unsigned __int64)1 << i))
			pList->push_back(dwBase + i*10);
	}
	return true;
}

int CBitIdSet::GetAmount(int nIndex)
{
	std::vector<DWORD>* pList = this->GetList(nIndex);
	if (!pList)
		return 0;
	return (int)pList->size();
}

DWORD CBitIdSet::GetByIndex(int nPos, int nIndex)
{
	std::vector<DWORD>* pList = this->GetList(nIndex);
	if (!pList)
		return 0;
	if ((unsigned int)nPos >= pList->size())
		return 0;
	return (*pList)[nPos];
}

IAni* CBitIdSet::GetIcon(DWORD idType, int nExigence)
{
	char szTitle[256];
	_ltoa(idType, szTitle, 10);
	char szAni[20] = "ani/MonsterBook.Ani";
	return GameDataSetQuery()->GetDataAni(szAni, szTitle, nExigence);
}

void CBitIdSet::SetTrainSkillExp(DWORD idType, DWORD dwExp)
{
	for (UINT i = 0; i < m_setTrainSkill.size(); i++)
	{
		if (m_setTrainSkill[i].idType == idType)
		{
			m_setTrainSkill[i].dwExp = dwExp;
			return;
		}
	}
}

void CBitIdSet::SetTrainSkill(DWORD idType, DWORD dwLevel, DWORD dwExp, UCHAR ucFlag)
{
	for (UINT i = 0; i < m_setTrainSkill.size(); i++)
	{
		if (m_setTrainSkill[i].idType == idType)
		{
			if (m_setTrainSkill[i].dwLevel != dwLevel)
				g_objHero.m_objEffect.Add("trainskilluplev", false, 0, g_objHero.GetLook());
			m_setTrainSkill[i].dwLevel = dwLevel;
			m_setTrainSkill[i].ucFlag = ucFlag;
			return;
		}
	}
	TrainSkillInfo info;
	info.idType = idType;
	info.dwLevel = dwLevel;
	info.dwExp = dwExp;
	info.ucFlag = ucFlag;
	g_objHero.m_objEffect.Add("trainskilluplev", false, 0, g_objHero.GetLook());
	m_setTrainSkill.push_back(info);
}

TrainSkillInfo* CBitIdSet::GetTrainSkillByData(DWORD dwData)
{
	for (UINT i = 0; i < m_setTrainSkill.size(); i++)
	{
		if (m_setTrainSkill[i].idType - 500 == (dwData / 10) % 100)
			return &m_setTrainSkill[i];
	}
	return NULL;
}

void CBitIdSet::ClearFlag8(void)
{
	for (UINT i = 0; i < m_setTrainSkill.size(); i++)
		m_setTrainSkill[i].ucFlag &= 0xF7;
}

TrainSkillInfo* CBitIdSet::GetTrainSkill(DWORD idType)
{
	for (UINT i = 0; i < m_setTrainSkill.size(); i++)
	{
		if (m_setTrainSkill[i].idType == idType)
			return &m_setTrainSkill[i];
	}
	return NULL;
}

int CBitIdSet::GetEudBookExpData(int nIndex)
{
	int nData = 0;
	RoleDataQueryEx()->GetEudBookExpData(nIndex + 1, &nData);
	return nData;
}

int CBitIdSet::GetMonsterPlantSortAmount(void)
{
	return RoleDataQueryEx()->GetMonsterPlantSortAmount();
}

const char* CBitIdSet::GetMonsterPlantSortTitle(int nIndex)
{
	return RoleDataQueryEx()->GetMonsterPlantSortTitle(nIndex);
}

const char* CBitIdSet::GetMonsterPlantSortName(const char* pszTitle)
{
	return RoleDataQueryEx()->GetMonsterPlantSortName(pszTitle);
}

int CBitIdSet::GetMonsterPlantAmount(const char* pszTitle)
{
	return RoleDataQueryEx()->GetMonsterPlantAmount(pszTitle);
}

const char* CBitIdSet::GetEudBookDes(DWORD idDes, int nValue)
{
	return RoleDataQueryEx()->GetEudBookDes(idDes, nValue);
}

const char* CBitIdSet::GetMonsterPlantText(const char* pszTitle, UINT nIndex)
{
	return RoleDataQueryEx()->GetMonsterPlantText(pszTitle, nIndex);
}

int CBitIdSet::GetMonsterPlantId(const char* pszTitle, UINT nIndex)
{
	return RoleDataQueryEx()->GetMonsterPlantId(pszTitle, nIndex);
}
