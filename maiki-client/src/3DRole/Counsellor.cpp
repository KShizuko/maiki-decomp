#include "Counsellor.h"
#include "AllMsg.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

extern char	g_strControlAni[32];

static CCounsellor*	s_pCounsellor	=NULL;

static const COUNSELLOR_DATA*	CounsellorData(int nType, int nLevel, int* pOut)
{
	return MyGameDataImpQuery()->GetOfficialType(nType, nLevel, pOut);
}
static const char*	CounsellorTypeName(int nStar, DWORD dwData8, unsigned char ucData10)
{
	return MyGameDataImpQuery()->GetOfficialTypeName(nStar, dwData8, ucData10);
}

CCounsellor::CCounsellor()
{
}

CCounsellor::~CCounsellor()
{
	this->ClearActive();
}

CCounsellor* CCounsellor::GetInstance()
{
	if (!s_pCounsellor)
		s_pCounsellor	=new (std::nothrow) CCounsellor;
	return s_pCounsellor;
}

CCounsellor* CounsellorQuery()
{
	return CCounsellor::GetInstance();
}

void CCounsellor::Destroy()
{
	delete s_pCounsellor;
	s_pCounsellor	=NULL;
}

void CounsellorDestroy()
{
	CCounsellor::Destroy();
}

void CCounsellor::Init()
{
	m_nMirrorTimes	=0;
	m_nTimes		=0;
	m_dwJumpTime	=::TimeGet();
	memset(m_nLimit, 0, sizeof(m_nLimit));
	sscanf(GameDataSetQuery()->GetStr(127600), "%d %d %d %d %d %d %d %d %d %d %d",
		&m_nLimit[0], &m_nLimit[1], &m_nLimit[2], &m_nLimit[3], &m_nLimit[4], &m_nLimit[5],
		&m_nLimit[6], &m_nLimit[7], &m_nLimit[8], &m_nLimit[9], &m_nLimit[10]);

	m_idName[0]		=127391;
	m_idName[1]		=127392;
	m_idName[2]		=127393;
	m_idName[3]		=127394;
	m_idName[4]		=127395;
	m_idName[5]		=127396;
	m_idName[6]		=127397;
	m_idName[7]		=127398;
	m_idName[8]		=127399;
	m_idName[9]		=127661;
	m_idName[10]	=127671;
	m_idLabel[0]	=127431;
	m_idLabel[1]	=127432;
	m_idLabel[2]	=127433;
	m_idLabel[3]	=127434;
	m_idLabel[4]	=127435;
	m_idLabel[5]	=127436;
	m_idLabel[6]	=127437;
	m_idLabel[7]	=127438;
	m_idLabel[8]	=127439;
	m_idLabel[9]	=127663;
	m_idLabel[10]	=127673;
	m_idOffset[0]	=127441;
	m_idOffset[1]	=127442;
	m_idOffset[2]	=127443;
	m_idOffset[3]	=127444;
	m_idOffset[4]	=127445;
	m_idOffset[5]	=127446;
	m_idOffset[6]	=127447;
	m_idOffset[7]	=127448;
	m_idOffset[8]	=127449;
	m_idOffset[9]	=127667;
	m_idOffset[10]	=127677;
}

int CCounsellor::GetState(int nKind, std::string& strTip)
{
	if (this->GetLimit(nKind) == 0)
		return STATE_NONE;
	int nLev = (int)g_objHero.GetLev();

	char szTip[256];
	COUNSELLOR_INFO* pInfo = NULL;
	switch (nKind)
	{
	case 1:
		{
			if (nLev < 10)
				return STATE_LOCKED;
			if (nLev < 20)
			{
				strTip	=GameDataSetQuery()->GetStr(127411);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(1);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(127412);
				return STATE_FREE;
			}
			memset(szTip, 0, sizeof(szTip));
			int nLevel = pInfo->nStar;
			if (pInfo->nStar < 100)
				nLevel = (pInfo->ucLevel >= 100) ? 99 : pInfo->ucLevel;
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
			float fValue;
			if (!pData)
				fValue	=0.001f;
			else
				fValue	=pData->nData8 * 0.1f;
			const char* pszType = CounsellorTypeName(pInfo->nStar, pInfo->dwData8, pInfo->ucData10);
			sprintf(szTip, GameDataSetQuery()->GetStr(127413), pInfo->strName.c_str(), pszType, (double)fValue);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 2:
		{
			if (nLev < 20)
				return STATE_LOCKED;
			if (nLev < 30)
			{
				strTip	=GameDataSetQuery()->GetStr(146000);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(2);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(146001);
				return STATE_FREE;
			}
			int nLevel = (pInfo->nType == 20) ? pInfo->ucLevel : pInfo->nStar;
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
			if (!pData)
				return STATE_ACTIVE;
			memset(szTip, 0, sizeof(szTip));
			if (g_objHero.m_nMirrorLook)
			{
				if (pInfo->nType == 20)
					sprintf(szTip, GameDataSetQuery()->GetStr(146021), pInfo->strName.c_str(), pInfo->nStar / 100, pData->nData8);
				else if (pData->nData0C >= 1000)
					sprintf(szTip, GameDataSetQuery()->GetStr(146023), pInfo->nStar / 100, pData->nData8);
				else
					sprintf(szTip, GameDataSetQuery()->GetStr(146022), pInfo->nStar / 100, pData->nData8, pData->nData0C);
			}
			else
				sprintf(szTip, GameDataSetQuery()->GetStr(146002), pInfo->nStar / 100, pData->nData8);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 3:
		{
			if (nLev < 60)
				return STATE_LOCKED;
			if (nLev < 70)
			{
				strTip	=GameDataSetQuery()->GetStr(161259);
				return STATE_TIP;
			}
			if (g_objHero.GetNobilityRank() == 0)
			{
				strTip	=GameDataSetQuery()->GetStr(161260);
				return STATE_TIP;
			}
			if ((int)g_objHero.GetNobilityRank() <= 0)
				return STATE_LOCKED;
			if ((int)g_objHero.GetNobilityRank() > 7)
				return STATE_LOCKED;
			pInfo = this->GetActiveByKind(3);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(161261);
				return STATE_FREE;
			}
			int nOut = 0;
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, &nOut);
			if (!pData)
				return STATE_LOCKED;
			memset(szTip, 0, sizeof(szTip));
			sprintf(szTip, GameDataSetQuery()->GetStr(161262), pInfo->strName.c_str(), pInfo->nStar / 100, pData->nData8);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 4:
		{
			pInfo = this->GetActiveByKind(4);
			if (pInfo)
			{
				memset(szTip, 0, sizeof(szTip));
				int nOut = 0;
				const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, &nOut);
				if (pData)
				{
					sprintf(szTip, GameDataSetQuery()->GetStr(161264), pInfo->strName.c_str(), pInfo->nStar / 100, pData->nData8);
					strTip	=szTip;
					return STATE_ACTIVE;
				}
			}
			if (nLev < 70)
				return STATE_LOCKED;
			if (nLev >= 80
				&& (int)g_objHero.GetNobilityRank() > 0
				&& (int)g_objHero.GetNobilityRank() <= 6)
			{
				pInfo = this->GetActiveByKind(4);
				if (!pInfo)
				{
					strTip	=GameDataSetQuery()->GetStr(161263);
					return STATE_FREE;
				}
				memset(szTip, 0, sizeof(szTip));
				int nOut = 0;
				const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, &nOut);
				if (pData)
				{
					sprintf(szTip, GameDataSetQuery()->GetStr(161264), pInfo->strName.c_str(), pInfo->nStar / 100, pData->nData8);
					strTip	=szTip;
					return STATE_ACTIVE;
				}
			}
			strTip	=GameDataSetQuery()->GetStr(161265);
			return STATE_TIP;
		}
	case 5:
		{
			pInfo = this->GetActiveByKind(5);
			if (pInfo)
			{
				const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
				if (pData)
				{
					memset(szTip, 0, sizeof(szTip));
					sprintf(szTip, GameDataSetQuery()->GetStr(146024), pInfo->strName.c_str(), pInfo->nStar / 100, pData->nData8);
					strTip	=szTip;
					return STATE_ACTIVE;
				}
			}
			if (nLev <= 90)
				return STATE_LOCKED;
			int nRank = (int)g_objHero.GetNobilityRank();
			if (nLev >= 101 && nRank > 0 && nRank <= 5)
			{
				strTip	=GameDataSetQuery()->GetStr(146025);
				return STATE_FREE;
			}
			strTip	=GameDataSetQuery()->GetStr(146043);
			return STATE_TIP;
		}
	case 6:
		{
			if (nLev < 80)
				return STATE_LOCKED;
			if (nLev < 90)
			{
				strTip	=GameDataSetQuery()->GetStr(161266);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(6);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(161268);
				return STATE_FREE;
			}
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
			{
				strTip	=GameDataSetQuery()->GetStr(161280);
				return STATE_TIP;
			}
			memset(szTip, 0, sizeof(szTip));
			sprintf(szTip, GameDataSetQuery()->GetStr(161267), pInfo->strName.c_str(), pInfo->nStar / 100,
				pData->nData8 * (double)0.1f);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 7:
		{
			if (nLev < 80)
				return STATE_LOCKED;
			if (nLev < 90)
			{
				strTip	=GameDataSetQuery()->GetStr(146026);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(7);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(146027);
				return STATE_FREE;
			}
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return STATE_FREE;
			memset(szTip, 0, sizeof(szTip));
			sprintf(szTip, GameDataSetQuery()->GetStr(146028), pInfo->nStar / 100,
				pData->nData8 * (double)0.1f);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 8:
		{
			if (nLev < 100)
				return STATE_LOCKED;
			if (nLev < 105)
			{
				strTip	=GameDataSetQuery()->GetStr(127420);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(8);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(127421);
				return STATE_FREE;
			}
			memset(szTip, 0, sizeof(szTip));
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return STATE_LOCKED;
			const char* pszType = CounsellorTypeName(pInfo->nStar, pInfo->dwData8, pInfo->ucData10);
			sprintf(szTip, GameDataSetQuery()->GetStr(127422), pInfo->strName.c_str(), pszType, pData->nData8);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 9:
		{
			if (nLev < 80)
				return STATE_LOCKED;
			if (nLev < 90)
			{
				strTip	=GameDataSetQuery()->GetStr(127486);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(9);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(127487);
				return STATE_FREE;
			}
			memset(szTip, 0, sizeof(szTip));
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return STATE_LOCKED;
			float fValue = pData->nData8 * 0.1f;
			const char* pszType = CounsellorTypeName(pInfo->nStar, pInfo->dwData8, pInfo->ucData10);
			sprintf(szTip, GameDataSetQuery()->GetStr(127488), pInfo->strName.c_str(), pszType, (double)fValue);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 10:
		{
			if (g_objHero.GetProfession() != 30)
				return STATE_NONE;
			if (nLev < 10)
				return STATE_LOCKED;
			if (nLev < 20)
			{
				strTip	=GameDataSetQuery()->GetStr(127670);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(10);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(127668);
				return STATE_FREE;
			}
			memset(szTip, 0, sizeof(szTip));
			const char* pszType = CounsellorTypeName(pInfo->nStar, pInfo->dwData8, pInfo->ucData10);
			sprintf(szTip, GameDataSetQuery()->GetStr(127666), pInfo->strName.c_str(), pszType, pInfo->nStar / 100);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	case 11:
		{
			if (g_objHero.GetProfession() != 30)
				return STATE_NONE;
			if (nLev < 10)
				return STATE_LOCKED;
			if (nLev < 20)
			{
				strTip	=GameDataSetQuery()->GetStr(127680);
				return STATE_TIP;
			}
			pInfo = this->GetActiveByKind(11);
			if (!pInfo)
			{
				strTip	=GameDataSetQuery()->GetStr(127678);
				return STATE_FREE;
			}
			memset(szTip, 0, sizeof(szTip));
			const char* pszType = CounsellorTypeName(pInfo->nStar, pInfo->dwData8, pInfo->ucData10);
			sprintf(szTip, GameDataSetQuery()->GetStr(127676), pInfo->strName.c_str(), pszType, pInfo->nStar / 100);
			strTip	=szTip;
			return STATE_ACTIVE;
		}
	default:
		break;
	}
	return STATE_LOCKED;
}

void CCounsellor::AddInfo(COUNSELLOR_INFO* pInfo)
{
	if (pInfo)
		m_setInfo.push_back(pInfo);
}

void CCounsellor::DelInfo(OBJID idEudemon)
{
	for (VECTOR_COUNSELLOR::iterator it = m_setInfo.begin(); it != m_setInfo.end(); it++)
	{
		COUNSELLOR_INFO* pInfo = *it;
		if (pInfo->idEudemon == idEudemon)
		{
			delete pInfo;
			m_setInfo.erase(it);
			return;
		}
	}
}

COUNSELLOR_INFO* CCounsellor::GetInfo(OBJID idEudemon)
{
	for (VECTOR_COUNSELLOR::iterator it = m_setInfo.begin(); it != m_setInfo.end(); it++)
	{
		if ((*it)->idEudemon == idEudemon)
			return *it;
	}
	return NULL;
}

COUNSELLOR_INFO* CCounsellor::GetInfoByIndex(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	if (m_setInfo.empty())
		return NULL;
	if ((DWORD)nIndex >= m_setInfo.size())
		return NULL;
	return m_setInfo[nIndex];
}

void CCounsellor::ClearInfo()
{
	for (VECTOR_COUNSELLOR::iterator it = m_setInfo.begin(); it != m_setInfo.end(); it++)
	{
		COUNSELLOR_INFO* pInfo = *it;
		if (pInfo)
			delete pInfo;
	}
	m_setInfo.clear();
}

void CCounsellor::SetInfo(COUNSELLOR_INFO* pInfo)
{
	if (!pInfo)
		return;
	COUNSELLOR_INFO* volatile pNull = NULL;
	COUNSELLOR_INFO* pFound = this->GetInfo(pNull->idEudemon);
	if (!pFound)
	{
		m_setInfo.push_back(pInfo);
	}
	else
	{
		pFound->nType		=pInfo->nType;
		pFound->idEudemon	=pInfo->idEudemon;
		pFound->dwData8		=pInfo->dwData8;
		pFound->dwData0C	=pInfo->dwData0C;
		pFound->nStar		=pInfo->nStar;
		pFound->ucLevel		=pInfo->ucLevel;
		pFound->strName		=pInfo->strName;
		pFound->ucData10	=pInfo->ucData10;
		pFound->dwTime		=pInfo->dwTime;
		delete pInfo;
	}
	::PostCmd(CMD_NORMAL + 468, -2);
}

void CCounsellor::AddActive(COUNSELLOR_INFO* pInfo)
{
	if (pInfo)
		m_setActive.push_back(pInfo);
}

void CCounsellor::DelActive(OBJID idEudemon)
{
	for (VECTOR_COUNSELLOR::iterator it = m_setActive.begin(); it != m_setActive.end(); it++)
	{
		COUNSELLOR_INFO* pInfo = *it;
		if (pInfo->idEudemon == idEudemon)
		{
			delete pInfo;
			m_setActive.erase(it);
			return;
		}
	}
}

void CCounsellor::ClearActive()
{
	for (VECTOR_COUNSELLOR::iterator it = m_setActive.begin(); it != m_setActive.end(); it++)
	{
		COUNSELLOR_INFO* pInfo = *it;
		if (pInfo)
			delete pInfo;
	}
	m_setActive.clear();
}

COUNSELLOR_INFO* CCounsellor::GetActive(OBJID idEudemon)
{
	for (VECTOR_COUNSELLOR::iterator it = m_setActive.begin(); it != m_setActive.end(); it++)
	{
		if ((*it)->idEudemon == idEudemon)
			return *it;
	}
	return NULL;
}

COUNSELLOR_INFO* CCounsellor::GetActiveByKind(int nKind)
{
	for (VECTOR_COUNSELLOR::iterator it = m_setActive.begin(); it != m_setActive.end(); it++)
	{
		if ((*it)->nType / 10 == nKind)
			return *it;
	}
	return NULL;
}

void CCounsellor::SetActive(COUNSELLOR_INFO* pInfo)
{
	if (!pInfo)
		return;
	int nKind = pInfo->nType / 10;
	COUNSELLOR_INFO* pFound = this->GetActiveByKind(nKind);
	if (!pFound)
	{
		m_setActive.push_back(pInfo);
		this->GetActiveByKind(nKind);
		return;
	}
	pFound->nType		=pInfo->nType;
	pFound->idEudemon	=pInfo->idEudemon;
	pFound->dwData8		=pInfo->dwData8;
	pFound->dwData0C	=pInfo->dwData0C;
	pFound->nStar		=pInfo->nStar;
	pFound->ucLevel		=pInfo->ucLevel;
	pFound->strName		=pInfo->strName;
	pFound->ucData10	=pInfo->ucData10;
	pFound->dwTime		=pInfo->dwTime;
	delete pInfo;
}

BOOL CCounsellor::IsSpecialRegion(int nPosX, int nPosY)
{
	BOOL bRegion = false;
	CMyPos posCell = {nPosX, nPosY};
	if (g_objGameMap.TestRegionType(posCell, 0x20)
		|| g_objGameMap.TestRegionType(posCell, 0x80))
		bRegion	=true;
	if ((g_objGameMap.GetType() & 0x1000)
		|| (g_objGameMap.GetType() & 0x10)
		|| (g_objGameMap.GetType() & 0x80)
		|| (g_objGameMap.GetType() & 0x400))
		return true;
	return bRegion;
}

BOOL CCounsellor::IsMarket(int nPosX, int nPosY)
{
	CMyPos posCell = {nPosX, nPosY};
	if (g_objGameMap.TestRegionType(posCell, 0x80))
		return true;
	return (g_objGameMap.GetType() >> 4) & 1;
}

BOOL CCounsellor::Jump(int nPosX, int nPosY)
{
	if (g_objHero.TestStatus(USERSTATUS_XPFULL) && g_objHero.GetProfession() == 30)
		return true;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if (!this->IsMarket(posHero.x, posHero.y)
		&& this->IsMarket(nPosX, nPosY))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146046));
		return false;
	}
	COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActiveByKind(2);
	if (!pInfo)
		return false;
	int nLevel = (pInfo->nType == 20) ? pInfo->ucLevel : pInfo->nStar;
	const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
	if (!pData)
		return false;
	BOOL bSpecial = this->IsSpecialRegion(posHero.x, posHero.y);
	if (pInfo->nType == 20)
	{
		if (g_objHero.m_nMirrorLook)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146030));
			return false;
		}
		if (bSpecial)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146029));
			return false;
		}
	}
	else
	{
		if (g_objHero.m_nMirrorLook && m_nMirrorTimes >= pData->nData0C)
		{
			char szMsg[256];
			sprintf(szMsg, GameDataSetQuery()->GetStr(146033), pInfo->nStar / 100, pData->nData0C);
			g_objGameMsg.AddMsg(szMsg);
			return false;
		}
		if (bSpecial)
		{
			if (pData->nData10 == 0)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146031));
				return false;
			}
			if (pData->nData14 != 1000 && m_nTimes >= pData->nData14)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146032));
				return false;
			}
		}
	}
	if (g_objHero.GetPhysicalForce() < (DWORD)pData->nData8)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(146034));
		return false;
	}
	g_objHero.Jump(nPosX, nPosY);
	return true;
}

void CCounsellor::SetJumpTimes(int nMirrorTimes, int nTimes)
{
	m_nMirrorTimes	=nMirrorTimes;
	m_nTimes		=nTimes;
	if (nTimes == 0)
		m_dwJumpTime	=::TimeGet();
}

void CCounsellor::GetJumpTimes(int* pnTimes, int* pnMaxTimes)
{
	COUNSELLOR_INFO* pInfo = this->GetActiveByKind(2);
	if (!pInfo)
		return;
	int nLevel = (pInfo->nType == 20) ? pInfo->ucLevel : pInfo->nStar;
	const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
	if (!pData)
		return;
	*pnTimes	=m_nTimes;
	*pnMaxTimes	=pData->nData14;
}

void CCounsellor::ShowJump()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if (!CounsellorQuery()->GetActiveByKind(2))
		return;
	if (!this->IsSpecialRegion(posHero.x, posHero.y))
		return;

	int nClockX = atol(GameDataSetQuery()->GetStr(146035));
	int nClockY = atol(GameDataSetQuery()->GetStr(146036));
	IAni* pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, "counsellor-clock", EXIGENCE_IMMEDIATE, 30*1000);
	if (pAni)
	{
		float fAmount = (float)pAni->GetFrameAmount();
		float fStep = 180000.0f / fAmount;
		double dFrame;
		if ((double)(DWORD)(::TimeGet() - m_dwJumpTime) / fStep < fAmount)
			dFrame	=(double)(DWORD)(::TimeGet() - m_dwJumpTime) / fStep;
		else
			dFrame	=fAmount;
		pAni->Show((int)dFrame, nClockX, nClockY);
	}

	int nNumX = atol(GameDataSetQuery()->GetStr(146037));
	int nNumY = atol(GameDataSetQuery()->GetStr(146038));
	int nNumStep = atol(GameDataSetQuery()->GetStr(146041));
	int nTimes = 0, nMaxTimes = 0;
	this->GetJumpTimes(&nTimes, &nMaxTimes);
	if (nMaxTimes >= 1000)
	{
		nTimes		=99;
		nMaxTimes	=99;
	}
	pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, "counsellor-clocknum", EXIGENCE_IMMEDIATE, 30*1000);
	if (!pAni)
		return;

	char szNum[256];
	sprintf(szNum, "%02d", nMaxTimes - nTimes);
	int nPosX = nNumX;
	int i = 0;
	for (i = 0; i < (int)strlen(szNum); i++)
	{
		char szDigit[2];
		szDigit[0]	=szNum[i];
		szDigit[1]	=0;
		int nDigit = atoi(szDigit);
		pAni->Show(nDigit % pAni->GetFrameAmount(), nPosX, nNumY);
		nPosX	+=nNumStep;
	}
	IAni* pSlash = GameDataSetQuery()->GetDataAni(g_strControlAni, "counsellor-slash", EXIGENCE_IMMEDIATE, 30*1000);
	if (pSlash)
		pSlash->Show(0, nNumX + i * nNumStep, nNumY);

	sprintf(szNum, "%02d", nMaxTimes);
	nPosX = (i + 1) * nNumStep + nNumX;
	for (int j = 0; j < (int)strlen(szNum); j++)
	{
		char szDigit[2];
		szDigit[0]	=szNum[j];
		szDigit[1]	=0;
		int nDigit = atoi(szDigit);
		pAni->Show(nDigit % pAni->GetFrameAmount(), nPosX, nNumY);
		nPosX	+=nNumStep;
	}
}

const char* CCounsellor::GetKindName(int nKind)
{
	if (nKind > 0 && nKind <= KIND_AMOUNT)
		return GameDataSetQuery()->GetStr(m_idName[nKind - 1]);
	return GameDataSetQuery()->GetStr(127390);
}

void CCounsellor::ShowKind(int nKind, int nPosX, int nPosY, int nMode)
{
	COUNSELLOR_INFO* pInfo = this->GetActiveByKind(nKind);
	if (!pInfo)
		return;
	int nInfoKind = pInfo->nType / 10;
	if (nInfoKind != 10 && nInfoKind != 11)
	{
		COUNSELLOR_SHOW show;
		show.nPosX		=0;
		show.nPosY		=0;
		show.nOffsetX	=0;
		show.fValue		=0;
		show.bFloat		=false;
		show.bPercent	=false;
		this->GetShow(pInfo, &show, nMode);
		show.nPosX	=nPosX;
		show.nPosY	=nPosY;
		this->ShowValue(nKind, &show, nMode);
		return;
	}

	int nNumX = atoi(GameDataSetQuery()->GetStr(127682));
	int nNumY = atoi(GameDataSetQuery()->GetStr(127683));
	int nNumStep = atoi(GameDataSetQuery()->GetStr(127684));
	IAni* pAni = NULL;
	if (pInfo->nType / 10 == 10)
		pAni	=GameDataSetQuery()->GetDataAni(g_strControlAni, "counsellor-rosiness", EXIGENCE_IMMEDIATE, 30*1000);
	else if (pInfo->nType / 10 == 11)
		pAni	=GameDataSetQuery()->GetDataAni(g_strControlAni, "counsellor-blackly", EXIGENCE_IMMEDIATE, 30*1000);
	if (pAni)
		pAni->Show(0, nPosX, nPosY - nNumY);

	char szStar[16] = {0};
	_itoa(pInfo->nStar / 100, szStar, 10);
	int nLen = (int)strlen(szStar);
	if (nLen <= 0)
		return;
	nPosX	=nPosX + nNumX - nLen * nNumStep;
	for (int i = 0; i < nLen; i++)
	{
		char szAni[64] = {0};
		sprintf(szAni, "counsellor-num%d", szStar[i] - '0');
		pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, szAni, EXIGENCE_IMMEDIATE, 30*1000);
		if (!pAni)
			return;
		pAni->Show(0, nPosX, nPosY - nNumY + 2);
		nPosX	+=nNumStep;
	}
}

void CCounsellor::ShowValue(int nKind, COUNSELLOR_SHOW* pShow, int nMode)
{
	if (nKind == 10 || nKind == 11)
		return;
	int nPosX = pShow->nPosX;
	int nPosY = pShow->nPosY;
	IAni* pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, pShow->strAni.c_str(), EXIGENCE_IMMEDIATE, 30*1000);
	if (!pAni)
		return;
	pAni->Show(0, nPosX, nPosY);
	nPosX	+=pShow->nOffsetX;

	int nSignY = 0, nNumY = 0, nStep = 0;
	if (nMode == 0)
	{
		nSignY	=atoi(GameDataSetQuery()->GetStr(127601));
		nNumY	=atoi(GameDataSetQuery()->GetStr(127602));
		nStep	=atoi(GameDataSetQuery()->GetStr(127456));
	}
	else if (nMode == 1)
	{
		nSignY	=atoi(GameDataSetQuery()->GetStr(127457));
		nNumY	=atoi(GameDataSetQuery()->GetStr(127458));
		nStep	=atoi(GameDataSetQuery()->GetStr(127459));
	}
	else if (nMode == 2)
	{
		nSignY	=atoi(GameDataSetQuery()->GetStr(127483));
		nNumY	=atoi(GameDataSetQuery()->GetStr(127484));
		nStep	=atoi(GameDataSetQuery()->GetStr(127485));
	}

	float fValue = pShow->fValue;
	if (0.0f == fValue)
		return;
	char szSign[64] = {0};
	if (fValue > 1e-6f)
	{
		if (nMode == 0)
			strcpy(szSign, "counsellor-sign4");
		else if (nMode == 1)
			strcpy(szSign, "counsellor-bigsign3");
		else if (nMode == 2)
			strcpy(szSign, "counsellor-offersign3");
	}
	else if (fValue < 1e-6f)
	{
		if (nMode == 0)
			strcpy(szSign, "counsellor-sign2");
		else if (nMode == 1)
			strcpy(szSign, "counsellor-bigsign2");
		else if (nMode == 2)
			strcpy(szSign, "counsellor-offersign2");
	}
	pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, szSign, EXIGENCE_IMMEDIATE, 30*1000);
	if (!pAni)
		return;
	pAni->Show(0, nPosX, nPosY + nSignY);
	nPosX	+=nStep;

	double dValue = fValue;
	if (dValue <= 0.0)
		dValue	=-dValue;
	char szNum[16] = {0};
	if (pShow->bFloat)
		sprintf(szNum, "%.1f", dValue);
	else
		_itoa((int)dValue, szNum, 10);
	int nLen = (int)strlen(szNum);
	if (nLen <= 0)
		return;
	for (int i = 0; i < nLen; i++)
	{
		char szAni[64] = {0};
		char c = szNum[i];
		if (c != '.')
		{
			if (nMode == 0)
				sprintf(szAni, "counsellor-num%d", c - '0');
			else if (nMode == 1)
				sprintf(szAni, "counsellor-bignum%d", c - '0');
			else if (nMode == 2)
				sprintf(szAni, "counsellor-offer%d", c - '0');
		}
		else
		{
			if (nMode == 0)
				strcpy(szAni, "counsellor-point");
			else if (nMode == 1)
				strcpy(szAni, "counsellor-bigpoint");
			else if (nMode == 2)
				strcpy(szAni, "counsellor-offerpoint");
		}
		pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, szAni, EXIGENCE_IMMEDIATE, 30*1000);
		if (!pAni)
			return;
		pAni->Show(0, nPosX, nPosY + nNumY);
		nPosX	+=nStep;
	}
	if (!pShow->bPercent)
		return;
	char szPercent[256] = {0};
	if (nMode == 0)
		strcpy(szPercent, "counsellor-sign1");
	else if (nMode == 1)
		strcpy(szPercent, "counsellor-bigsign1");
	else if (nMode == 2)
		strcpy(szPercent, "counsellor-offersign1");
	pAni = GameDataSetQuery()->GetDataAni(g_strControlAni, szPercent, EXIGENCE_IMMEDIATE, 30*1000);
	if (pAni)
		pAni->Show(0, nPosX, nPosY + 3);
}

BOOL CCounsellor::GetShow(COUNSELLOR_INFO* pInfo, COUNSELLOR_SHOW* pShow, int nMode)
{
	int nKind = pInfo->nType / 10;
	int nOffsetX = 0;
	if (nMode == 0 || nMode == 1)
		nOffsetX	=atoi(GameDataSetQuery()->GetStr(m_idOffset[nKind - 1]));
	pShow->nOffsetX	=nOffsetX;

	switch (nKind)
	{
	case 1:
		{
			int nLevel = pInfo->nStar;
			if (pInfo->nStar < 100)
				nLevel = (pInfo->ucLevel >= 100) ? 99 : pInfo->ucLevel;
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
			if (!pData)
				pShow->fValue	=0.001f;
			else
				pShow->fValue	=pData->nData8 * 0.1f;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-EXP";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offerexp";
			pShow->bFloat	=true;
			pShow->bPercent	=true;
			return true;
		}
	case 2:
		{
			int nLevel = (pInfo->nType == 20) ? pInfo->ucLevel : pInfo->nStar;
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, nLevel, NULL);
			if (!pData)
				return true;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-jump-c";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offerjump";
			pShow->fValue	=0;
			pShow->bFloat	=false;
			pShow->bPercent	=false;
			return true;
		}
	case 3:
	case 4:
	case 5:
		{
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return true;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-battle";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offerbattle";
			pShow->fValue	=(float)pData->nData8;
			pShow->bFloat	=false;
			pShow->bPercent	=false;
			return true;
		}
	case 6:
	case 7:
		{
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return true;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-hurt";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offerhurt";
			if (nKind == 6)
				pShow->fValue	=(float)(pData->nData8 / -10);
			else
				pShow->fValue	=(float)(pData->nData8 / 10);
			pShow->bFloat	=true;
			pShow->bPercent	=true;
			return true;
		}
	case 8:
		{
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				return true;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-tili";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offertili";
			pShow->fValue	=(float)pData->nData8;
			pShow->bFloat	=false;
			pShow->bPercent	=false;
			return true;
		}
	case 9:
		{
			const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, NULL);
			if (!pData)
				pShow->fValue	=0.001f;
			else
				pShow->fValue	=pData->nData8 * 0.1f;
			if (nMode == 0 || nMode == 1)
				pShow->strAni	="counsellor-life";
			else if (nMode == 2)
				pShow->strAni	="counsellor-offerlife";
			pShow->bFloat	=true;
			pShow->bPercent	=true;
			return true;
		}
	case 10:
	case 11:
		{
			pShow->fValue	=(float)(pInfo->nStar / 100);
			if (nMode == 0 || nMode == 1 || nMode == 2)
				pShow->strAni	=(nKind == 10) ? "counsellor-rosiness" : "counsellor-blackly";
			pShow->bFloat	=false;
			pShow->bPercent	=false;
			return true;
		}
	default:
		break;
	}
	return true;
}

const char* CCounsellor::GetTip(COUNSELLOR_INFO* pInfo)
{
	if (!pInfo)
		return NULL;
	if (pInfo->nType == 0)
		return NULL;
	m_strTip	="";
	int nKind = pInfo->nType / 10;
	if (nKind == 10)
	{
		char szTip[256] = {0};
		sprintf(szTip, GameDataSetQuery()->GetStr(127663), pInfo->nStar / 100);
		m_strTip	=szTip;
		return m_strTip.c_str();
	}
	if (nKind == 11)
	{
		char szTip[256] = {0};
		sprintf(szTip, GameDataSetQuery()->GetStr(127673), pInfo->nStar / 100);
		m_strTip	=szTip;
		return m_strTip.c_str();
	}

	COUNSELLOR_SHOW show;
	show.nPosX		=0;
	show.nPosY		=0;
	show.nOffsetX	=0;
	show.fValue		=0;
	show.bFloat		=false;
	show.bPercent	=false;
	if (this->GetShow(pInfo, &show, 0))
	{
		m_strTip	=GameDataSetQuery()->GetStr(m_idLabel[nKind - 1]);
		if (0.0f != show.fValue)
		{
			if (show.fValue > 0.0f)
				m_strTip	+="+";
			else
				m_strTip	+="-";
			double dValue = show.fValue;
			if (dValue <= 0.0)
				dValue	=-dValue;
			char szNum[256] = {0};
			if (show.bFloat)
				sprintf(szNum, "%.1f", dValue);
			else
				sprintf(szNum, "%d", (int)dValue);
			m_strTip	+=szNum;
			if (show.bPercent)
				m_strTip	+="%";
		}
	}
	return m_strTip.c_str();
}

void CCounsellor::CountState(int* pnActive, int* pnOpen)
{
	*pnOpen		=0;
	*pnActive	=0;
	int setKind[KIND_AMOUNT] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
	for (int i = 0; i < KIND_AMOUNT; i++)
	{
		std::string strTip;
		if (this->GetState(setKind[i], strTip) == STATE_ACTIVE)
		{
			(*pnActive)++;
			(*pnOpen)++;
		}
		else if (this->GetState(setKind[i], strTip) == STATE_FREE)
			(*pnOpen)++;
	}
}

void CCounsellor::GetPotencyData(std::vector<std::pair<int, int> >& setData)
{
	setData.clear();
	int setKind[3] = {3, 4, 5};
	for (int i = 0; i < 3; i++)
	{
		std::pair<int, int> data(0, 0);
		std::string strTip;
		int nKind = setKind[i];
		if (this->GetState(nKind, strTip) == STATE_ACTIVE)
		{
			COUNSELLOR_INFO* pInfo = this->GetActiveByKind(nKind);
			if (pInfo)
			{
				int nOut = 0;
				data.first	=pInfo->nStar / 100;
				const COUNSELLOR_DATA* pData = CounsellorData(pInfo->nType, pInfo->nStar, &nOut);
				if (pData)
					data.second	=pData->nData8;
			}
		}
		else
			data.first	=-1;
		setData.push_back(data);
	}
}

int CCounsellor::GetPotency()
{
	int nActive = 0, nOpen = 0;
	this->CountState(&nActive, &nOpen);
	int nPotency = nActive;
	std::string strTip;
	if (this->GetState(10, strTip) == STATE_ACTIVE)
		nPotency--;
	if (this->GetState(11, strTip) == STATE_ACTIVE)
		nPotency--;
	std::vector<std::pair<int, int> > setData;
	this->GetPotencyData(setData);
	for (int i = 0; i < (int)setData.size(); i++)
	{
		if (setData[i].first != -1)
			nPotency	+=setData[i].second;
	}
	return nPotency;
}

bool CCounsellor::IsKind(COUNSELLOR_INFO* pInfo, int nKind)
{
	if (!pInfo)
		return false;
	return nKind == pInfo->nType / 10;
}

bool CCounsellor::CanAppoint(int nKind)
{
	std::string strTip;
	int nState = CounsellorQuery()->GetState(nKind, strTip);
	if (nState != STATE_FREE && nState != STATE_ACTIVE)
		return false;
	if (nKind == 5)
	{
		if (CounsellorQuery()->GetState(3, strTip) == STATE_ACTIVE
			&& CounsellorQuery()->GetState(4, strTip) == STATE_ACTIVE)
			return true;
		return false;
	}
	if (nKind == 4)
	{
		if (CounsellorQuery()->GetState(3, strTip) == STATE_ACTIVE)
			return true;
		return false;
	}
	return true;
}

bool CCounsellor::IsAllAppointed()
{
	std::string strTip;
	for (int nKind = 1; nKind <= KIND_AMOUNT; nKind++)
	{
		if (CounsellorQuery()->GetState(nKind, strTip) == STATE_FREE)
			return false;
	}
	return true;
}

int CCounsellor::GetLimit(int nKind)
{
	return m_nLimit[nKind - 1];
}
