#if !defined(MK_FLASHSTANDIN_H__INCLUDED_)
#define MK_FLASHSTANDIN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <map>
#include <string>
#include <vector>

class CFlashStandIn ;

class IFlashScreen
{
public:
	virtual ~IFlashScreen () {}
	virtual void	OnVariable	( const char* pszName, const char* pszValue ) = 0 ;
	virtual void	Play		() = 0 ;
	virtual void	Stop		() = 0 ;
	virtual void	MoveScreen	( int x, int y, int nWidth, int nHeight ) = 0 ;
	virtual void	Show		() = 0 ;
	virtual void	Release		() = 0 ;
} ;

enum { FLASHSCREEN_NONE = 0, FLASHSCREEN_ROLEREGIST = 1, FLASHSCREEN_LOGIN = 2 } ;
int				GetFlashScreenKind	( const char* pszMovie ) ;
IFlashScreen*	CreateFlashScreen	( CFlashStandIn* pStandIn, int nKind ) ;

class CFlashStandIn
{
public:
	CFlashStandIn();
	virtual ~CFlashStandIn();

public:
	CWnd*	GetOwner () const { return m_pOwner ; }
	UINT	GetDlgCtrlID () const { return m_nID ; }
	const CRect&	GetRect () const { return m_rect ; }

public:
	void	Create ( CWnd* pParentWnd, UINT nID, const RECT& rect ) ;
	void	MoveWindow ( int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE ) ;

	void	SetMovie ( LPCTSTR lpszNewValue ) ;
	void	Play () ;
	void	Stop () ;
	void	SetVariable ( LPCTSTR name, LPCTSTR value ) ;
	CString	GetVariable ( LPCTSTR name ) ;
	void	SetMovieVariable ( LPCTSTR name, LPCTSTR value ) ;

	BOOL	FSCommand ( LPCTSTR command, LPCTSTR args ) ;

	enum { DISPID_FSCOMMAND = 150 } ;

	IFlashScreen*	GetScreen () const { return m_pScreen ; }
	static void	ShowScreens () ;

private:
	CWnd*		m_pOwner ;
	UINT		m_nID ;
	CRect		m_rect ;
	std::map<std::string, std::string>	m_setVariable ;
	IFlashScreen*	m_pScreen ;
	static std::vector<CFlashStandIn*>	s_setStandIn ;
};

#endif
