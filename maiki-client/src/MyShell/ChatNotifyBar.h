#if !defined(AFX_CHATNOTIFYBAR_H__INCLUDED_)
#define AFX_CHATNOTIFYBAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include <list>
#include <string>
#include "../Chat/IChatInfoManager.h"

class CMyButton ;

class CChatNotice
{
public:
	CChatNotice ( const char* pszName, DWORD dwLook, int nChannel, int nKind ) ;
	~CChatNotice () ;

	virtual void	Show () ;
	virtual BOOL	OnClick () ;

	const char*	GetSessionName () ;
	void	SetRect ( const RECT* pRect ) ;
	void	SetBlink ( BOOL bBlink ) ;
	int		GetChannel () ;
	int		GetKind () ;
	BOOL	IsMouseIn () ;

private:
	BOOL		m_bBlink ;
	BOOL		m_bMoveLeft ;
	int			m_nClick ;
	DWORD		m_dwClickTime ;
	BOOL		m_bFlip ;
	DWORD		m_dwLook ;
	std::string	m_strName ;
	std::string	m_strSession ;
	RECT		m_rect ;
	int			m_nChannel ;
	int			m_nKind ;

	friend struct ChatNotifyBarProbe ;
};

class CChatNotifyBar : public IChatNotify
{
public:
	CChatNotifyBar () ;
	~CChatNotifyBar () ;

	virtual void	OnChatNotify ( int nType, DWORD dwData, DWORD dwParam ) ;

	BOOL	ProcessClick () ;
	void	ShowFrame () ;
	void	Show () ;
	const char*	GetBlackName () ;
	const char*	GetTalkName () ;
	void	SetTalkName ( const char* pszName ) ;
	void	AddNotice ( const char* pszName, DWORD dwLook, int nChannel, int nKind ) ;
	void	DelNotice ( const char* pszName, int nChannel, int nKind ) ;
	void	ClearNotices () ;

protected:
	void	ShowNotices () ;
	CChatNotice*	FindNotice ( const char* pszSession, int nChannel, int nKind ) ;
	void	ArrangeNotices () ;
	void	ShowButtons () ;
	static LRESULT CALLBACK	ConcealProc ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam ) ;
	static LRESULT CALLBACK	MoreProc ( HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam ) ;

private:
	BOOL		m_bShow ;
	CMyButton*	m_pBtnConceal ;
	CMyButton*	m_pBtnMore ;
	int			m_nMaxShow ;
	std::list<CChatNotice*>	m_setNotice ;
	WNDPROC		m_pfnConcealProc ;
	WNDPROC		m_pfnMoreProc ;
	std::string	m_strTalkName ;
	std::string	m_strBlackName ;
	RECT		m_rcFrame ;
	BOOL		m_bShowFrame ;

	friend struct ChatNotifyBarProbe ;
};

void	OpenChatSession ( const char* pszName, DWORD dwLook, int nChannel ) ;

extern CChatNotifyBar	g_objChatNotifyBar ;

#endif
