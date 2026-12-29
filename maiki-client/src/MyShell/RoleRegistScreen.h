#if !defined(MK_ROLEREGISTSCREEN_H__INCLUDED_)
#define MK_ROLEREGISTSCREEN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "FlashStandIn.h"
#include "RoleRegistData.h"
#include "MyButton.h"
#include "MyEdit.h"

class CRoleRegistScreen : public CWnd, public IFlashScreen
{
public:
	CRoleRegistScreen ( CFlashStandIn* pStandIn ) ;
	virtual ~CRoleRegistScreen () ;
	BOOL	Create ( CWnd* pOwner, UINT nID, const RECT& rect ) ;

public:
	virtual void	OnVariable	( const char* pszName, const char* pszValue ) ;
	virtual void	Play		() ;
	virtual void	Stop		() ;
	virtual void	MoveScreen	( int x, int y, int nWidth, int nHeight ) ;
	virtual void	Show		() ;
	virtual void	Release		() ;

protected:
	virtual BOOL	OnCommand ( WPARAM wParam, LPARAM lParam ) ;
	virtual LRESULT	WindowProc ( UINT message, WPARAM wParam, LPARAM lParam ) ;

	enum
	{
		IDC_RRS_CREATE = 1113,
		IDC_RRS_RESELECT = 1114,
		IDC_RRS_NAME = 1115,
		IDC_RRS_FACE_RIGHT = 1128,
		IDC_RRS_FACE_LEFT = 1686,
		IDC_RRS_READY_OK = 5001,
		IDC_RRS_READY_NO = 5002,
		IDC_RRS_ERROR_OK = 5003,
		IDC_RRS_EXIT_OK = 5004,
		IDC_RRS_EXIT_NO = 5005,
	} ;
	enum { RRS_BUTTON_AMOUNT = 9 } ;
	enum { WM_RRS_REGISTER = WM_USER + 0x169 } ;

	void	ResetRole ( int nRoleType ) ;
	void	SetPanel ( int nPanel ) ;
	void	SetExitPanel ( BOOL bShow ) ;
	void	UpdateButtons () ;
	void	UpdateFocus () ;
	void	PlayRegistSound ( int nSound ) ;
	void	OnCreateChr () ;
	void	RaiseCommand ( const char* pszCommand, const char* pszArgs ) ;

	BOOL	CreateButton ( CMyButton& btn, UINT nID, const RECT& rect, char* pszImage, BOOL bVisible ) ;
	void	ShowAni ( const char* pszAniFile, const char* pszTitle, UINT uFrame, int x, int y ) ;
	void	ShowAniStretched ( const char* pszAniFile, const char* pszTitle, UINT uFrame, const RECT& rect ) ;
	void	ShowText ( int x, int y, const char* pszText, const CRegistFont& font ) ;
	void	ShowTextCentred ( const RECT& rect, const char* pszText, const CRegistFont& font ) ;
	void	ShowFace ( int nItem, const RECT& rect ) ;
	void	ShowMain () ;
	void	ShowPanel () ;
	void	ShowExitPanel () ;
	void	ProcessHover () ;

	BOOL	GetButtonRect ( int nButton, UINT nID, RECT& rect ) ;
	void	ShowMovie () ;
	void	ShowMovieMain () ;
	void	ShowMoviePanel () ;
	void	ShowMovieExit () ;
	void	ShowMovieButton ( CMyButton& btn, int nButton, BOOL bActive ) ;
	void	ShowMovieText ( int nText, const char* pszText, const CRegistFont& font ) ;
	void	ShowFaceShown ( int nItem, const RECT& rcFace, const RECT& rcShown ) ;

private:
	CFlashStandIn*		m_pStandIn ;
	CSelectPlayIni		m_objIni ;
	CRoleRegistLayout	m_objLayout ;
	int					m_nRoleType ;
	int					m_nItem ;
	std::vector<std::string>	m_setFile ;
	std::vector<std::string>	m_setID ;
	int					m_nPanel ;
	BOOL				m_bExit ;
	BOOL				m_bRegisterPending ;
	char				m_szError[256] ;
	char				m_szUserName[RRS_NAME_LIMIT + 1] ;
	CPoint				m_ptOrigin ;
	BOOL				m_bMovieArt ;

	CMyButton			m_btnCreate ;
	CMyButton			m_btnReselect ;
	CMyButton			m_btnFaceLeft ;
	CMyButton			m_btnFaceRight ;
	CMyButton			m_btnReadyOk ;
	CMyButton			m_btnReadyNo ;
	CMyButton			m_btnErrorOk ;
	CMyButton			m_btnExitOk ;
	CMyButton			m_btnExitNo ;
	CMyEdit				m_edtName ;
	BOOL				m_bHover[RRS_BUTTON_AMOUNT] ;
} ;

#endif
