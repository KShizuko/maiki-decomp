#ifndef _STATUSTIP_H
#define _STATUSTIP_H

#include <vector>
#include <string>
#include "3DRoleData.h"
#include "RoleEffect.h"

class CMyButton;

class CStatusTip
{
public:
	CStatusTip();
	virtual void	Show			();
	virtual void	ShowTip			();
	virtual void	Process			()	{}
	virtual void	BuildTip		();
	virtual void	AddTimeTip		();
	virtual void	OnClick			()	{}
	virtual void	UpdateFlash		();
	virtual void	SetData			(CStatusTip* pOld)	{}
	virtual void	AddEffect		(const char* pszIndex);
	virtual void	ShowEffect		();
	virtual ~CStatusTip();

	void			ShowIcon		();
	void			ShowIconFlash	();
	BOOL			IsMouseOver		();
	static void		ShowBack		(int nX, int nY, int nWidth, int nHeight);

	static bool		LessTypeTime	(CStatusTip* pTip1, CStatusTip* pTip2);
	static bool		LessPriority	(CStatusTip* pTip1, CStatusTip* pTip2);

public:
	CRect						m_rc;
	DWORD						m_dwTime;
	float						m_fData1C;
	StatusTipsInfo				m_info;
	std::vector<std::string>	m_setTip;
	CRoleEffect					m_objEffect;
	BOOL						m_bFlash;
};

class CStatusTips
{
public:
	CStatusTips(int nType, const char* pszName);

	virtual void	Process			();
	virtual void	Show			();
	virtual void	UpdateTips		()	{}
	virtual void	CheckHeroStatus	()	{}
	virtual BOOL	HasTip			(__int64 i64Flag);
	virtual ~CStatusTips();
	virtual void	RemoveTip		(__int64 i64Flag);

	BOOL			ProcessClick	();
	void			Clear			();
	void			SetOpen			(BOOL bOpen);
	BOOL			IsOpen			()	{ return m_bOpen; }
	void			MoveButton		(int nX, int nY);
	BOOL			GetButtonPos	(CPoint* pPos);
	CStatusTip*		GetTip			(__int64 i64Flag);

	void			ShowButton		();
	void			SortTips		();
	void			ArrangeTips		();
	static LRESULT CALLBACK BtnProc	(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

public:
	std::string		m_strName;
	int				m_nType;
	std::vector<CStatusTip*>	m_setTip;
	CMyButton*		m_pBtn;
	BOOL			m_bOpen;
	DWORD			m_dwOpenTime;
	WNDPROC			m_pOldProc;
};

#endif
