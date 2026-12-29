#if !defined(AFX_IMGNUMCOUNTER_H__82CC27B5_6D53_4F12_9107_176944BCD986__INCLUDED_)
#define AFX_IMGNUMCOUNTER_H__82CC27B5_6D53_4F12_9107_176944BCD986__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "ImageString.h"

class CImgNumCounter
{
	friend struct ImgNumCounterProbe;
public:
	CImgNumCounter();
	virtual ~CImgNumCounter();

	void	Start		(int nNumber, int nStep=-1, DWORD dwInterval=1000, int nData5C=-1);
	void	Scale		(int nPercent)		{ m_objImgString.SetScalePercent(nPercent); }
	void	SetShowPos	(CMyPos posShow)	{ m_objImgString.SetShowPos(posShow); }
	BOOL	Show		(void);
	void	End			(void);
	bool	IsData5CZero(void);

private:
	int		m_nNumber;
	int		m_nCurrent;
	int		m_nStep;
	DWORD	m_dwBeginTime;
	DWORD	m_dwInterval;

	CImageString	m_objImgString;
	int				m_nData5C;
};

extern CImgNumCounter g_objImgNumCounter;

#endif
