#if !defined(AFX_SYSTIP_H__INCLUDED_)
#define AFX_SYSTIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <string>
#include <vector>

class CSysTip
{
public:
	CSysTip();
	~CSysTip();

	static CSysTip*	GetInstance();

public:
	virtual void		SetText			(const std::string& str);
	virtual BOOL		IsNewText		();
	virtual BOOL		IsShow			();
	virtual void		ShowAni			(int nPosX, int nPosY, int nType);
	virtual void		ShowText		();
	virtual void		SetBeginTime	(DWORD dwTime);
	virtual void		Reset			();

private:
	std::string					m_strText;
	BOOL						m_bNewText;
	BOOL						m_bShow;
	DWORD						m_dwBeginTime;
	std::vector<std::string>	m_setLine;
};

CSysTip*	SysTipQuery	();

#endif
