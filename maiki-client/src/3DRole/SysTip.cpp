#include "SysTip.h"
#include "SayHello.h"
#include "GameDataSet.h"
#include "ND_Bitmap.h"
#include <stdlib.h>
#include <string.h>

CSysTip* SysTipQuery()
{
	return CSysTip::GetInstance();
}

CSysTip* CSysTip::GetInstance()
{
	static CSysTip s_objSysTip;
	return &s_objSysTip;
}

CSysTip::CSysTip()
	: m_bNewText(FALSE), m_bShow(FALSE), m_dwBeginTime(0)
{
	m_strText	="";
	m_setLine.clear();
}

CSysTip::~CSysTip()
{
}

void CSysTip::SetText(const std::string& str)
{
	m_strText	="";
	m_setLine.clear();
	m_strText	=str;

	CutText(m_strText, strtol(GameDataSetQuery()->GetStr(160193), NULL, 10), &m_setLine);

	m_bShow		=TRUE;
	m_bNewText	=TRUE;
}

BOOL CSysTip::IsNewText()
{
	return m_bNewText;
}

BOOL CSysTip::IsShow()
{
	return m_bShow;
}

void CSysTip::ShowAni(int nPosX, int nPosY, int nType)
{
	IAni* pAni = NULL;
	DWORD dwShowTime = 0;
	if (nType == 0)
	{
		pAni = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "Sys_Message1", EXIGENCE_IMMEDIATE, 30000);
		dwShowTime = 5000;
	}
	else if (nType == 1)
	{
		pAni = GameDataSetQuery()->GetDataAni("ani/Control.Ani", "Sys_Message2", EXIGENCE_IMMEDIATE, 30000);
		dwShowTime = 20000;
	}
	else
		return;

	if (pAni && ::TimeGet() - m_dwBeginTime <= dwShowTime)
	{
		UINT uFrameAmount = (UINT)pAni->GetFrameAmount();
		pAni->Show((::TimeGet() / 200) % uFrameAmount, nPosX, nPosY, 0, 0);
	}
}

void CSysTip::ShowText()
{
	m_bNewText	=FALSE;

	int nPosX		=strtol(GameDataSetQuery()->GetStr(160194), NULL, 10);
	int nPosY		=strtol(GameDataSetQuery()->GetStr(160195), NULL, 10);
	int nFontSize	=strtol(GameDataSetQuery()->GetStr(160197), NULL, 10);
	DWORD dwColor	=strtol(GameDataSetQuery()->GetStr(160199), NULL, 16);

	char szFont[64] = "";
	strcpy(szFont, GameDataSetQuery()->GetStr(160196));

	CMySize infoSize;
	CMyBitmap::GetFontSize(infoSize);
	int nLineHeight = infoSize.iHeight * 3 / 2;

	if (::TimeGet() - m_dwBeginTime <= 20000)
	{
		for (UINT i = 0; i < m_setLine.size(); i++)
		{
			CMyBitmap::ShowString(nPosX, nPosY, dwColor, m_setLine[i].c_str(), szFont, nFontSize, 0);
			nPosY += nLineHeight;
		}
	}
	else
	{
		DWORD dwPass = ::TimeGet() - m_dwBeginTime - 20000;
		if (dwPass <= 3000)
		{
			for (UINT i = 0; i < m_setLine.size(); i++)
			{
				int nAlpha = (int)((1.0 - (double)dwPass * (double)(1.0f / 3000)) * 255.0);
				DWORD dwShowColor = ((DWORD)nAlpha << 24) | dwColor;
				CMyBitmap::ShowString(nPosX, nPosY, dwShowColor, m_setLine[i].c_str(), szFont, nFontSize, 1);
				nPosY += nLineHeight;
			}
		}
		else
			m_bShow	=FALSE;
	}
}

void CSysTip::SetBeginTime(DWORD dwTime)
{
	m_dwBeginTime	=dwTime;
}

void CSysTip::Reset()
{
	m_strText		="";
	m_dwBeginTime	=0;
	m_bNewText		=FALSE;
	m_bShow			=FALSE;
	m_setLine.clear();
}
