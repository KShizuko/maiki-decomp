#if !defined(AFX_IMAGESTRING_H__DC21F97B_4D4E_418B_B86A_9DC845158E28__INCLUDED_)
#define AFX_IMAGESTRING_H__DC21F97B_4D4E_418B_B86A_9DC845158E28__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "basefunc.h"
#include <vector>

struct ImageDigitInfo
{
	UCHAR	ucDigit;
	double	dPos;
	double	dStep;
};

class CImageString
{
	friend struct ImageStringProbe;
public:
	CImageString();
	virtual ~CImageString();

	void	SetScalePercent (DWORD dwPercent)			{m_dwScalePercent = dwPercent;}
	void	SetShowPos		(CMyPos posShow)			{m_posShow = posShow;}
	void	SetColor		(DWORD dwColor, DWORD dwAlpha)	{m_dwColor = dwColor; m_dwAlpha = dwAlpha;}
	void	SetTimer		(DWORD dwTimeBegin, DWORD dwDuration)	{m_dwTimeBegin = dwTimeBegin; m_dwDuration = dwDuration;}
	DWORD	GetDuration		(void) const				{return m_dwDuration;}
	DWORD	GetTimeBegin	(void) const				{return m_dwTimeBegin;}
	void	SetDuration		(DWORD dwDuration)			{m_dwDuration = dwDuration;}
	void	SetTimeBegin	(DWORD dwTimeBegin)			{m_dwTimeBegin = dwTimeBegin;}
	CMyPos	GetShowPos		(void) const				{return m_posShow;}
	void	AddAlpha		(int nAdd)					{m_dwAlpha += nAdd;}
	void	SetStyle		(UCHAR ucStyle, UCHAR ucSub);
	void	LeakDigits		()	{if(!m_setDigit.empty()) new std::vector<ImageDigitInfo>(std::move(m_setDigit)); m_setDigit.clear();}
	void	SetString		(const char* pszString);
	void	Show			(void);
	void	AddDigit		(double dPos, double dStep, UCHAR ucIndex = 0x80);
	ImageDigitInfo*	GetDigit(UCHAR ucIndex);

private:
	void	ShowStatic		(int nLen);
	void	ShowGrow		(int nLen);
	void	ShowScrollUp	(int nLen);
	void	ShowScrollDown	(int nLen);
	void	ShowRoll		(int nLen);

	DWORD	m_dwDuration;
	DWORD	m_dwTimeBegin;
	std::vector<ImageDigitInfo>	m_setDigit;
	char	m_szString[16];
	CMyPos	m_posShow;
	DWORD	m_dwColor;
	DWORD	m_dwAlpha;
	DWORD	m_dwScalePercent;
	UCHAR	m_ucSub;
	UCHAR	m_ucStyle;
};

#endif
