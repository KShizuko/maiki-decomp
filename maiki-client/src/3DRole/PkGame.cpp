#include "PkGame.h"
#include "AllMsg.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "MyGameDataImp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

extern char	g_strControlAni[32];

struct PKGAME_TEXT
{
	int				nPosX;
	int				nPosY;
	DWORD			dwColor;
	std::string		strText;
};
typedef std::vector<PKGAME_TEXT>	VECTOR_PKGAMETEXT;

struct PKGAME_TIMECOLOR
{
	int		nTime;
	DWORD	dwColor;
};
static const PKGAME_TIMECOLOR s_setTimeColor[3] =
{
	{ 2349, 0xFFFFFF00 },
	{ 2354, 0xFF0000FF },
	{ 2358, 0xFFFF0000 },
};

struct PKGAME_FIELDTIME
{
	int		nBegin;
	int		nEnd;
};
static const PKGAME_FIELDTIME s_setFieldTime[5] =
{
	{ 2115, 2120 },
	{ 2125, 2130 },
	{ 2135, 2145 },
	{ 2145, 2150 },
	{ 0x64323025, 0x3230253A },
};

IPkGame* PkGameQuery()
{
	return CPkGame::GetInstance();
}

IPkGame* CPkGame::GetInstance()
{
	static CPkGame s_objPkGame;
	return &s_objPkGame;
}

CPkGame::CPkGame()
{
	this->CPkGame::Reset();
}

CPkGame::~CPkGame()
{
}

void CPkGame::AddKill()
{
	m_usKillCount++;
}

void CPkGame::ChangeField()
{
	OBJID idDoc = g_objGameMap.GetIDDoc();
	if (idDoc == m_idDoc)
		return;
	if (!(g_objGameMap.GetType() & 0x1000))
		return;
	if (this->CanJoin())
		return;
	if (m_nField < 4)
	{
		m_idDoc		=idDoc;
		m_nField++;
	}
}

__time32_t CPkGame::GetTodayTime(const struct tm* pTm, int nHour, int nMin, int nSec)
{
	return MakeTime(pTm->tm_year + 1900, pTm->tm_mon + 1, pTm->tm_mday, nHour, nMin, nSec);
}

void CPkGame::SetSurvival(const DWORD* pdwSurvival, const DWORD* pdwGhost)
{
	m_dwSurvival	=*pdwSurvival;
	m_dwGhost		=*pdwGhost;
}

BOOL CPkGame::CanJoin()
{
	struct tm* pTm = ::ServerTime();
	return pTm->tm_min + pTm->tm_hour * 100 < 2104;
}

void CPkGame::Join()
{
	if (g_objHero.IsDead())
		return;
	if (g_objGameMap.GetType() & 0x100)
		return;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if (g_objGameMap.TestRegionType(posHero, 0x8000))
		return;
	CMsg1031 msg;
	if (msg.Create(2))
		msg.Send();
}

void CPkGame::ShowLeaveMsg(const char* pszName, int nRank)
{
	std::vector<std::string> setStr;
	if (nRank <= 3)
	{
		for (int i = 0; i < 6; i++)
			setStr.push_back(GameDataSetQuery()->GetStr(142430 + i));
	}
	else if (nRank <= 10)
	{
		for (int i = 0; i < 5; i++)
			setStr.push_back(GameDataSetQuery()->GetStr(142440 + i));
	}
	else
	{
		for (int i = 0; i < 5; i++)
			setStr.push_back(GameDataSetQuery()->GetStr(142450 + i));
	}
	int nIndex = ::RandBetween(0, setStr.size() - 1);
	char szMsg[255] = "";
	sprintf(szMsg, setStr[nIndex].c_str(), pszName);
	g_objGameMsg.AddMsg(szMsg);
}

void CPkGame::Show(int nPosX, int nPosY)
{
	if (!m_bActive)
		return;
	if (!(g_objGameMap.GetType() & 0x1000))
		return;
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	int nLineHeight = sizeFont.iHeight * 2;
	int nTextY = nPosY + 8;
	struct tm* pTm = ::ServerTime();
	int nNow = pTm->tm_min + pTm->tm_hour * 100;
	DWORD dwColor = 0xFFFFFFFF;
	char szText[1024];
	int nLeft = this->GetTodayTime(pTm, 23, 59, 0) - ::ServerSecond();
	if (nLeft <= 0)
		nLeft = 0;
	if (nLeft > 0 && !m_bOver)
	{
		sprintf(szText, "%02d:%02d:%02d", nLeft / 3600 % 60, nLeft / 60 % 60, nLeft % 60);
		if (nNow >= s_setTimeColor[0].nTime)
		{
			if (!((::TimeGet() / 200) & 1))
			{
				for (int i = 0; i < 3; i++)
				{
					if (nNow >= s_setTimeColor[i].nTime)
						dwColor	=s_setTimeColor[i].dwColor;
				}
			}
		}
	}
	else
	{
		m_bOver	=true;
		dwColor	=0xFFFF0000;
		strcpy(szText, GameDataSetQuery()->GetStr(142415));
	}
	VECTOR_PKGAMETEXT setText;
	const char* pszLabel = GameDataSetQuery()->GetStr(142406);
	{
		PKGAME_TEXT info;
		info.nPosX		=nPosX + 10;
		info.nPosY		=nTextY;
		info.dwColor	=0xFFFFFFFF;
		info.strText	=pszLabel;
		setText.push_back(info);
	}
	{
		PKGAME_TEXT info;
		info.nPosX		=nPosX + 10 + strlen(pszLabel) * 12 / 2;
		info.nPosY		=nTextY;
		info.dwColor	=dwColor;
		info.strText	=szText;
		setText.push_back(info);
	}
	nTextY += nLineHeight;
	sprintf(szText, GameDataSetQuery()->GetStr(142407), m_dwSurvival, m_dwGhost);
	{
		PKGAME_TEXT info;
		info.nPosX		=nPosX + 10;
		info.nPosY		=nTextY;
		info.dwColor	=0xFFFFFFFF;
		info.strText	=szText;
		setText.push_back(info);
	}
	nTextY += nLineHeight;
	if (nNow >= s_setFieldTime[m_nField].nEnd)
	{
		const char* pszDeadline = GameDataSetQuery()->GetStr(142408);
		strcpy(szText, GameDataSetQuery()->GetStr(142409));
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10;
			info.nPosY		=nTextY;
			info.dwColor	=0xFFFFFFFF;
			info.strText	=pszDeadline;
			setText.push_back(info);
		}
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10 + strlen(pszDeadline) * 12 / 2;
			info.nPosY		=nTextY;
			info.dwColor	=0xFFFF0000;
			info.strText	=szText;
			setText.push_back(info);
		}
		nTextY += nLineHeight;
	}
	else if (nNow >= s_setFieldTime[m_nField].nBegin)
	{
		const char* pszDeadline = GameDataSetQuery()->GetStr(142408);
		int nEnd = s_setFieldTime[m_nField].nEnd;
		int nRest = this->GetTodayTime(pTm, nEnd / 100, nEnd % 100, 0) - ::ServerSecond();
		sprintf(szText, "%02d:%02d:%02d", nRest / 3600 % 60, nRest / 60 % 60, nRest % 60);
		if (nRest < 60)
			dwColor	=((::TimeGet() / 200) & 1) ? 0xFFFFFFFF : 0xFFFF0000;
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10;
			info.nPosY		=nTextY;
			info.dwColor	=0xFFFFFFFF;
			info.strText	=pszDeadline;
			setText.push_back(info);
		}
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10 + strlen(pszDeadline) * 12 / 2;
			info.nPosY		=nTextY;
			info.dwColor	=dwColor;
			info.strText	=szText;
			setText.push_back(info);
		}
		nTextY += nLineHeight;
	}
	sprintf(szText, GameDataSetQuery()->GetStr(142416), m_usKillCount);
	{
		PKGAME_TEXT info;
		info.nPosX		=nPosX + 10;
		info.nPosY		=nTextY;
		info.dwColor	=0xFFFFFFFF;
		info.strText	=szText;
		setText.push_back(info);
	}
	nTextY += nLineHeight;
	if (m_setRank[0].dwData != 0)
	{
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10;
			info.nPosY		=nTextY;
			info.dwColor	=0xFFFFFFFF;
			info.strText	=GameDataSetQuery()->GetStr(142410);
			setText.push_back(info);
		}
		nTextY += nLineHeight;
	}
	for (int i = 0; i < 3; i++)
	{
		if (m_setRank[i].dwData == 0)
			break;
		sprintf(szText, GameDataSetQuery()->GetStr(142411), m_setRank[i].strName.c_str(), m_setRank[i].dwData);
		{
			PKGAME_TEXT info;
			info.nPosX		=nPosX + 10;
			info.nPosY		=nTextY;
			info.dwColor	=0xFFFFFFFF;
			info.strText	=szText;
			setText.push_back(info);
		}
		nTextY += nLineHeight;
	}

	int nHeight = (nTextY - nPosY) / nLineHeight * nLineHeight + 10;
	IAni* pBack = GameDataSetQuery()->GetDataAni(g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE);
	if (pBack)
	{
		CMyBitmap* pBmp = pBack->GetFrame(0);
		if (pBmp)
		{
			RECT rcSrc;
			rcSrc.left		=0;
			rcSrc.top		=0;
			rcSrc.right		=rcSrc.left + pBmp->GetWidth();
			rcSrc.bottom	=rcSrc.top + pBmp->GetHeight();
			pBack->ShowEx(0, nPosX, nPosY, &rcSrc, 200, nHeight);
		}
	}
	for (VECTOR_PKGAMETEXT::iterator it = setText.begin(); it != setText.end(); it++)
		CMyBitmap::ShowString(it->nPosX, it->nPosY, it->dwColor, it->strText.c_str(), NULL, 12);
}

void CPkGame::Begin()
{
	g_objHero.Ping(true);
	m_bActive		=true;
	m_idDoc			=0;
	m_usKillCount	=0;
}

void CPkGame::End()
{
	m_bActive	=false;
	m_bOver		=false;
}

void CPkGame::Reset()
{
	m_nField	=0;
	m_dwKill	=0;
	m_i64Exp	=0;
	for (int i = 0; i < 3; i++)
	{
		m_setRank[i].strName	="";
		m_setRank[i].dwData		=0;
	}
	m_dwSurvival	=0;
	m_dwGhost		=0;
	m_idDoc			=0;
	m_usKillCount	=0;
}

void CPkGame::SetRank(int nIndex, const char* pszName, DWORD dwData)
{
	MYASSERT(nIndex >=0 && nIndex < 3 && pszName != NULL);
	m_setRank[nIndex].dwData	=dwData;
	m_setRank[nIndex].strName	=pszName;
}

void CPkGame::SetResult(const DWORD* pdwKill, const __int64* pi64Exp)
{
	m_dwKill	=*pdwKill;
	m_i64Exp	=*pi64Exp;
}

void CPkGame::GetResult(int* pnField, DWORD* pdwKill, __int64* pi64Exp)
{
	*pnField	=m_nField + 1;
	*pdwKill	=m_dwKill;
	*pi64Exp	=m_i64Exp;
}

bool CPkGame::IsActive()
{
	return m_bActive;
}
