#if !defined(AFX_SCROLLTEXT_H__INCLUDED_)
#define AFX_SCROLLTEXT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "BaseFunc.h"

struct ScrollLine
{
	int		nPosX;
	int		nOffset;
	int		nWidth;
	char	szText[255];
	char	szShow[256];
	DWORD	dwTime;
	BOOL	bHead;
};

class CScrollText
{
public:
	CScrollText();

	void	Create(const char* pszText, int nPosX, int nPosY, int nWidth, int nShowTime, DWORD dwDelay, DWORD dwColor, int nFontSize,
					const char* pszFont, int nLoop);
	void	SetStep(int nStep)	{ m_nStep = nStep; }
	BOOL	IsShowing()	{ return m_bShowing; }
	void	Clear();
	void	Process();
	void	AddText(const char* pszText);
	void	Show();

private:
	BOOL	IsDone();
	BOOL	IsAllIn();
	void	ResetTime();
	void	CutHalfChar(char* pszText);

private:
	int			m_nWidth;
	int			m_nShowTime;
	int			m_nFontSize;
	int			m_nLineChars;
	int			m_nPosX;
	int			m_nPosY;
	int			m_n18;
	DWORD		m_dwDelay;
	DWORD		m_dwRestTime;
	std::string	m_strText;
	const char*	m_pszFont;
	int			m_nStep;
	DWORD		m_dwColor;
	BOOL		m_bRun;
	BOOL		m_bShowing;
	BOOL		m_bDone;
	int			m_nLoop;
	std::vector<ScrollLine>	m_setLine;
};

#endif
