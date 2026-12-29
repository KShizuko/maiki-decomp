#include "stdafx.h"
#include "ScrollText.h"
#include "ND_Bitmap.h"
#include "SayHello.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CScrollText::CScrollText()
{
	m_nWidth	= 200;
	m_nShowTime	= 7000;
	m_nFontSize	= 12;
	m_nPosX		= 200;
	m_dwDelay	= 2000;
	m_nStep		= 4;
	m_bRun		= 0;
	m_bShowing	= 0;
	m_bDone		= 0;
}

void CScrollText::Create(const char* pszText, int nPosX, int nPosY, int nWidth, int nShowTime, DWORD dwDelay, DWORD dwColor, int nFontSize,
					const char* pszFont, int nLoop)
{
	m_nWidth	= nWidth;
	m_nPosY		= nPosY;
	m_nPosX		= nPosX;
	m_dwColor	= dwColor;
	m_pszFont	= pszFont;
	m_bRun		= 0;
	m_nStep		= nFontSize / 3;
	m_dwDelay	= dwDelay;
	m_nFontSize	= nFontSize;
	m_nShowTime	= nShowTime;
	this->AddText(pszText);
}

void CScrollText::AddText(const char* pszText)
{
	if (pszText == NULL)
		return;
	m_strText = pszText;
	int nFontSize = m_nFontSize;
	if (nFontSize == 0)
		nFontSize = 1;
	std::vector<std::string> setLine;
	m_nLineChars = m_nWidth * 2 / nFontSize;
	CutText ( std::string ( m_strText ), m_nLineChars / 2, &setLine ) ;
	m_setLine.clear();
	for (int i = 0; i < setLine.size(); i++)
	{
		ScrollLine line;
		line.nWidth = setLine[i].size();
		line.nOffset = (i % 2 == 0) ? setLine[i].size() : 0;
		line.bHead = (i % 2 == 0);
		line.szShow[0] = 0;
		strcpy(line.szText, setLine[i].c_str());
		m_setLine.push_back(line);
	}
}

void CScrollText::Clear()
{
	m_setLine.clear();
}

BOOL CScrollText::IsDone()
{
	if (!m_bDone)
		return false;
	for (unsigned int i = 0; i < m_setLine.size(); i++)
	{
		if (m_setLine[i].bHead)
		{
			if (m_setLine[i].nPosX < m_nPosX + m_nWidth)
				return false;
		}
		else if (strlen(m_setLine[i].szShow) != 0)
			return false;
	}
	return true;
}

BOOL CScrollText::IsAllIn()
{
	for (unsigned int i = 0; i < m_setLine.size(); i++)
	{
		if (m_setLine[i].bHead)
		{
			if (m_setLine[i].nOffset != 0)
				return false;
		}
		else if (m_setLine[i].nPosX > m_nPosX)
			return false;
	}
	return true;
}

void CScrollText::Process()
{
	if (m_bRun == 0)
	{
		if (m_nLoop != 999)
		{
			if (m_nLoop-- == 0)
				return;
		}
		m_bRun		= 1;
		m_bShowing	= 0;
		m_bDone		= 0;
		for (unsigned int i = 0; i < m_setLine.size(); i++)
		{
			m_setLine[i].dwTime = ::TimeGet();
			if (m_setLine[i].bHead)
			{
				m_setLine[i].nPosX = m_nPosX;
				m_setLine[i].nOffset = m_setLine[i].nWidth;
			}
			else
			{
				m_setLine[i].nPosX = m_nPosX + m_nWidth;
				m_setLine[i].nOffset = 0;
			}
		}
	}
}

void CScrollText::ResetTime()
{
	for (unsigned int i = 0; i < m_setLine.size(); i++)
		m_setLine[i].dwTime = ::TimeGet();
}

void CScrollText::CutHalfChar(char* pszText)
{
	int nLen = strlen(pszText);
	if (::IsDBCSLeadByte(pszText, nLen - 1))
		pszText[nLen - 1] = 0;
}

void CScrollText::Show()
{
	int nPosX = m_nPosX;
	int nRight = m_nPosX + m_nWidth;
	int nCharWidth = m_nFontSize / 2;
	int nStep = m_nWidth / 20;
	DWORD dwNow = ::TimeGet();
	if (!m_bShowing)
	{
		for (unsigned int i = 0; i < m_setLine.size(); i++)
		{
			if (m_setLine[i].bHead)
			{
				if (m_bDone || m_setLine[i].nOffset != 0)
					m_setLine[i].nPosX = (int)((double)(dwNow - m_setLine[i].dwTime) / (m_nShowTime / 20) * nStep) + nPosX;
			}
			else
			{
				int nMove = (int)((double)(dwNow - m_setLine[i].dwTime) / (m_nShowTime / 20) * nStep);
				if (m_bDone)
					m_setLine[i].nPosX = nPosX - nMove;
				else
					m_setLine[i].nPosX = nRight - nMove;
				if (!m_bDone && m_setLine[i].nPosX < nPosX)
					m_setLine[i].nPosX = nPosX;
			}
		}
		m_dwRestTime = dwNow;
	}
	else if (dwNow - m_dwRestTime >= m_dwDelay)
	{
		m_bShowing = 0;
		m_bDone = 1;
		this->ResetTime();
	}

	for (unsigned int j = 0; j < m_setLine.size(); j++)
	{
		char* pszText = m_setLine[j].szText;
		if (m_setLine[j].bHead)
		{
			int nDist = m_setLine[j].nPosX - nPosX;
			if (nDist >= nCharWidth && m_setLine[j].nOffset > 0)
			{
				if (!::IsDBCSLeadByte(pszText, m_setLine[j].nOffset - 2))
				{
					m_setLine[j].nPosX = nPosX;
					m_setLine[j].dwTime = dwNow;
					m_setLine[j].nOffset--;
					int nLen = __max(0, __min(m_nLineChars, m_setLine[j].nWidth - m_setLine[j].nOffset));
					strncpy(m_setLine[j].szShow, pszText + m_setLine[j].nOffset, nLen);
					m_setLine[j].szShow[nLen] = 0;
					this->CutHalfChar(m_setLine[j].szShow);
				}
				else if (nDist >= nCharWidth * 2)
				{
					m_setLine[j].nPosX = nPosX;
					m_setLine[j].dwTime = dwNow;
					m_setLine[j].nOffset -= 2;
					int nLen = __max(0, __min(m_nLineChars, m_setLine[j].nWidth - m_setLine[j].nOffset));
					strncpy(m_setLine[j].szShow, pszText + m_setLine[j].nOffset, nLen);
					m_setLine[j].szShow[nLen] = 0;
					this->CutHalfChar(m_setLine[j].szShow);
				}
			}
		}
		else
		{
			int nChars = (nRight - m_setLine[j].nPosX) / nCharWidth;
			if (nChars - m_setLine[j].nOffset >= 1 && m_setLine[j].nOffset < m_setLine[j].nWidth)
			{
				if (!::IsDBCSLeadByte(pszText, m_setLine[j].nOffset))
				{
					m_setLine[j].nOffset++;
					int nLen = __max(0, __min(m_nLineChars, m_setLine[j].nOffset));
					strncpy(m_setLine[j].szShow, pszText, nLen);
					m_setLine[j].szShow[nLen] = 0;
					this->CutHalfChar(m_setLine[j].szShow);
				}
				else if (nChars - m_setLine[j].nOffset >= 2)
				{
					m_setLine[j].nOffset += 2;
					int nLen = __max(0, __min(m_nLineChars, m_setLine[j].nOffset));
					strncpy(m_setLine[j].szShow, pszText, nLen);
					m_setLine[j].szShow[nLen] = 0;
					this->CutHalfChar(m_setLine[j].szShow);
				}
			}
		}
	}

	if (this->IsAllIn() && !m_bShowing && !m_bDone)
	{
		for (unsigned int k = 0; k < m_setLine.size(); k++)
			m_setLine[k].nPosX = nPosX;
		m_bShowing = 1;
	}

	for (unsigned int n = 0; n < m_setLine.size(); n++)
	{
		int nLen = strlen(m_setLine[n].szShow);
		if (m_setLine[n].bHead)
		{
			int nOver = nLen * nCharWidth - nRight + m_setLine[n].nPosX;
			if (nOver >= nCharWidth && nLen > 0)
			{
				if (!::IsDBCSLeadByte(m_setLine[n].szShow, nLen - 2))
					m_setLine[n].szShow[nLen - 1] = 0;
				else if (nOver >= nCharWidth * 2)
					m_setLine[n].szShow[nLen - 2] = 0;
			}
		}
		else
		{
			int nOver = nPosX - m_setLine[n].nPosX;
			if (nOver >= nCharWidth && nLen > 0)
			{
				if (!::IsDBCSLeadByte(m_setLine[n].szShow, 0))
				{
					m_setLine[n].nPosX = nPosX;
					m_setLine[n].dwTime = dwNow;
					char szTemp[255] = "";
					strcpy(szTemp, m_setLine[n].szShow);
					memmove(m_setLine[n].szShow, szTemp + 1, nLen - 1);
					m_setLine[n].szShow[nLen - 1] = 0;
				}
				else if (nOver >= nCharWidth * 2)
				{
					m_setLine[n].nPosX = nPosX;
					m_setLine[n].dwTime = dwNow;
					char szTemp[255] = "";
					strcpy(szTemp, m_setLine[n].szShow);
					memmove(m_setLine[n].szShow, szTemp + 2, nLen - 2);
					m_setLine[n].szShow[nLen - 2] = 0;
				}
			}
		}
	}

	if (m_nLoop && this->IsDone())
		m_bRun = 0;

	int nLineHeight = (m_nStep / 2 + nCharWidth) * 2;
	int nOffsetY = 0;
	for (unsigned int m = 0; m < m_setLine.size(); m++)
	{
		const char* pszShow = m_setLine[m].szShow;
		if (pszShow)
			CMyBitmap::ShowString(m_setLine[m].nPosX, m_nPosY + nOffsetY, m_dwColor, pszShow, m_pszFont, m_nFontSize);
		nOffsetY += nLineHeight;
	}
}
