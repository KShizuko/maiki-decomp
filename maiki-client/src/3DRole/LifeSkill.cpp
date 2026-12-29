#include "LifeSkill.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include <new>

VECTOR_LIFESKILLINFO	CLifeSkillData::s_setLifeSkillInfo;
CLifeSkillData			g_objLifeSkillData;

CLifeSkillData::CLifeSkillData()
{
	this->Create();
}

CLifeSkillData::~CLifeSkillData()
{
	this->Destroy();
}

BOOL CLifeSkillData::GetLifeSkillInfo(OBJID idType, DWORD dwLevel, LifeSkillInfo& info)
{
	int nAmount = s_setLifeSkillInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		LifeSkillInfo* pInfo = s_setLifeSkillInfo[i];

		if	(pInfo &&
			(pInfo->idType == idType) &&
			(pInfo->dwLevel == dwLevel))
		{
			info = *pInfo;
			return true;
		}
	}
	return false;
}

void CLifeSkillData::Create()
{
	char szIniFile[] = "ini/LifeSkill.ini";
	DWORD dwData[64];
	memset(dwData, 0, sizeof(dwData));
	char szName[_MAX_NAMESIZE];
	char szDisc[64];
	char szIntoneEffect[64];
	char szIntoneSound[_MAX_PATH];
	char szSenderEffect[64];
	char szSenderSound[_MAX_PATH];
	DWORD dwTargetDelay;
	char szTargetEffect[64];
	char szTargetSound[_MAX_PATH];
	char szGroundEffect[64];
	char szTraceEffect[64];
	char szLine[1024];
	FILE* fp = fopen(szIniFile, "r");
	if(!fp)
		return;

	int nLine = 1;
	while(true)
	{
		int nResult = fscanf(fp, "%u %u %s %u \t\t\t\t\t\t\t\t  %u %u %u %u \t\t\t\t\t\t\t\t  %u %u %u %u \t\t\t\t\t\t\t\t  %u %u %u %u \t\t\t\t\t\t\t\t  "
								"%u %u %u %u \t\t\t\t\t\t\t\t  %u %u %s %s \t\t\t\t\t\t\t\t  %s %s %s %u \t\t\t\t\t\t\t\t  %s %s %s %s \t\t\t\t\t\t\t\t  %u %u %u %u/n",
					&dwData[0], &dwData[1], szName, &dwData[3],
					&dwData[4], &dwData[5], &dwData[6], &dwData[7],
					&dwData[8], &dwData[9], &dwData[10], &dwData[11],
					&dwData[12], &dwData[13], &dwData[14], &dwData[15],
					&dwData[16], &dwData[17], &dwData[18], &dwData[19],
					&dwData[20], &dwData[21], szDisc, szIntoneEffect,
					szIntoneSound, szSenderEffect, szSenderSound, &dwTargetDelay,
					szTargetEffect, szTargetSound, szGroundEffect, szTraceEffect,
					&dwData[32], &dwData[33], &dwData[34], &dwData[35]);
		if(nResult == EOF)
		{
			fclose(fp);
			return;
		}
		if(nResult != 36)
		{
			::LogMsg("error in read ini/LifeSkill.ini in line %d", nLine);
			fscanf(fp, "%s/n", szLine);
			continue;
		}

		LifeSkillInfo* pInfo = new (std::nothrow) LifeSkillInfo;
		MYASSERT(pInfo);

		pInfo->idType = dwData[0];
		pInfo->dwActionSort = dwData[1];
		strcpy(pInfo->szName, szName);
		pInfo->dwData18 = dwData[3];
		pInfo->dwTarget = dwData[4];
		pInfo->dwLevel = dwData[5];
		pInfo->dwData24 = dwData[6];
		pInfo->dwData28 = dwData[7];
		pInfo->dwData2C = dwData[8];
		pInfo->dwData30 = dwData[9];
		pInfo->dwDelay = dwData[10];
		pInfo->dwData34 = dwData[11];
		pInfo->dwData38 = dwData[12];
		pInfo->dwData3C = dwData[13];
		pInfo->dwData40 = dwData[14];
		pInfo->dwData44 = dwData[15];
		pInfo->dwData48 = dwData[16];
		pInfo->dwData4C = dwData[17];
		pInfo->dwData50 = dwData[18];
		pInfo->dwData54 = dwData[19];
		pInfo->dwData58 = dwData[20];
		pInfo->dwData5C = dwData[21];
		pInfo->dwData60 = dwData[22];
		strcpy(pInfo->szDisc, szDisc);
		strcpy(pInfo->szIntoneEffect, szIntoneEffect);
		strcpy(pInfo->szIntoneSound, szIntoneSound);
		strcpy(pInfo->szSenderEffect, szSenderEffect);
		strcpy(pInfo->szSenderSound, szSenderSound);
		pInfo->dwTargetDelay = dwTargetDelay;
		strcpy(pInfo->szTargetEffect, szTargetEffect);
		strcpy(pInfo->szTargetSound, szTargetSound);
		strcpy(pInfo->szGroundEffect, szGroundEffect);
		strcpy(pInfo->szTraceEffect, szTraceEffect);
		pInfo->dwData4F4 = dwData[33];
		pInfo->dwData4F8 = dwData[34];
		pInfo->dwData4FC = dwData[35];
		if(pInfo->dwDelay == 0)
			pInfo->dwDelay = 300;
		s_setLifeSkillInfo.push_back(pInfo);
		nLine ++;
	}
}

void CLifeSkillData::Destroy()
{
	int nAmount = s_setLifeSkillInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		LifeSkillInfo* pInfo = s_setLifeSkillInfo[i];
		SAFE_DELETE(pInfo);
	}
	s_setLifeSkillInfo.clear();
}

BOOL CLifeSkill::Create(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	if(!CLifeSkillData::GetLifeSkillInfo(idType, dwLevel, m_infoLifeSkill))
		return false;

	m_idType = idType;
	m_dwExp = dwExp;
	return true;
}

CLifeSkill* CLifeSkill::CreateNew(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	CLifeSkill* pSkill = new (std::nothrow) CLifeSkill;
	MYASSERT(pSkill);

	if(pSkill->Create(idType, dwLevel, dwExp))
	{
		return pSkill;
	}

	SAFE_DELETE(pSkill);
	return NULL;
}
char* CLifeSkill::GetName()
{
	return m_infoLifeSkill.szName;
}
DWORD CLifeSkill::GetExp()
{
	return m_dwExp;
}
DWORD CLifeSkill::GetLevel()
{
	return m_infoLifeSkill.dwLevel;
}
BOOL CLifeSkill::TestTarget(DWORD dwMask)
{
	return m_infoLifeSkill.dwTarget & dwMask;
}
CLifeSkill::CLifeSkill()
{

}
CLifeSkill::~CLifeSkill()
{

}
CLifeSkillSet::CLifeSkillSet()
{

}
CLifeSkillSet::~CLifeSkillSet()
{

}
void CLifeSkillSet::AddLifeSkill(OBJID idType, DWORD dwLevel, DWORD dwExp)
{
	int nAmount = m_setLifeSkill.size();

	int nInsertIndexAt = 0;
	int nInsertIndexPs = 0;
	for(int i = 0; i < nAmount; i ++)
	{
		CLifeSkill* pSkill = m_setLifeSkill[i];
		if(pSkill && (pSkill->m_infoLifeSkill.idType == idType))
		{
			LifeSkillInfo infoLifeSkill;
			if(CLifeSkillData::GetLifeSkillInfo(idType, dwLevel, infoLifeSkill))
			{
				if (pSkill->m_infoLifeSkill.dwLevel < infoLifeSkill.dwLevel)
				{
					char szMsg[256] ="";
					sprintf(szMsg, GameDataSetQuery()->GetStr(100203), infoLifeSkill.szName);
					g_objGameMsg.AddMsg(szMsg);
					g_objHero.m_objEffect.Add("magicup",false,0,g_objHero.GetLook());
				}
				pSkill->m_infoLifeSkill = infoLifeSkill;
				pSkill->m_dwExp = dwExp;
			}

			return;
		}
		else
		{
			if (pSkill->TestTarget(MAGIC_PASSIVE))
				nInsertIndexPs++;
			else
				nInsertIndexAt++;
		}
	}

	CLifeSkill* pSkill = CLifeSkill::CreateNew(idType, dwLevel, dwExp);
	if(pSkill)
	{
		m_setLifeSkill.insert(m_setLifeSkill.begin() + nInsertIndexPs+nInsertIndexAt, pSkill);
	}
	else
	{
		char szTemp[256];
		sprintf(szTemp, "Not found lifeSkill: id=%d, Lev=%d", idType, dwLevel);
		g_objGameMsg.AddMsg(szTemp);
	}
}
void CLifeSkillSet::Destroy()
{
	int nAmount = m_setLifeSkill.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CLifeSkill* pSkill = m_setLifeSkill[i];
		delete pSkill;
	}
	m_setLifeSkill.clear();
}
int CLifeSkillSet::GetLifeSkillAmount()
{
	return m_setLifeSkill.size();
}
CLifeSkill* CLifeSkillSet::GetLifeSkillByIndex(int nIndex)
{
	if((DWORD)nIndex >= m_setLifeSkill.size())
		return NULL;
	return m_setLifeSkill[nIndex];
}
CLifeSkill* CLifeSkillSet::GetLifeSkill(OBJID idType)
{
	int nAmount = m_setLifeSkill.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CLifeSkill* pSkill = m_setLifeSkill[i];
		if(pSkill->GetIDType() == idType)
			return pSkill;
	}
	return NULL;
}
void CLifeSkillSet::ClearData20()
{
	m_dwData20 = 0;
}
void CLifeSkillSet::EmptyCall(DWORD dwData, OBJID idRole)
{
}
