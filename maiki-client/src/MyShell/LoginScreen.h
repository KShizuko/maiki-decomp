#if !defined(MK_LOGINSCREEN_H__INCLUDED_)
#define MK_LOGINSCREEN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "FlashStandIn.h"
#include "LoginData.h"

class CLoginScreen : public CWnd, public IFlashScreen
{
public:
	CLoginScreen ( CFlashStandIn* pStandIn ) ;
	virtual ~CLoginScreen () ;
	BOOL	Create ( CWnd* pOwner, UINT nID, const RECT& rect ) ;

public:
	virtual void	OnVariable	( const char* pszName, const char* pszValue ) ;
	virtual void	Play		() ;
	virtual void	Stop		() ;
	virtual void	MoveScreen	( int x, int y, int nWidth, int nHeight ) ;
	virtual void	Show		() ;
	virtual void	Release		() ;

protected:
	virtual LRESULT	WindowProc ( UINT message, WPARAM wParam, LPARAM lParam ) ;

	enum { LGN_TIMER_FRAME = 1, LGN_FRAME_TIME = 30 } ;

	void	ShowFrame () ;
	void	OnGameVariable ( const char* pszName, const char* pszValue ) ;
	void	EndNesting () ;
	void	Start () ;
	void	EnterGroupPanel () ;
	void	EnterServerPanel () ;
	void	EnterAccountPanel () ;

	void	SetRecAccount ( const char* pszRecord ) ;
	void	InitAccountMenu () ;
	void	OnKeyDown ( const char* pszValue ) ;
	void	ShowLoginError ( const char* pszError ) ;
	void	OnEnterGame () ;
	void	OnPress ( int nCtrl ) ;
	void	OnRelease ( int nCtrl ) ;
	void	OnMsgButton ( BOOL bOk ) ;
	void	SetFlashFocus ( int nField, BOOL bSelectAll ) ;
	void	SetVarFocus ( int nFocus ) ;
	void	SetWindowPop ( int nPop ) ;
	void	SetMovieVariable ( const char* pszName, int nValue ) ;
	void	ClampSelection () ;
	void	RaiseCommand ( const char* pszCommand, const char* pszArgs ) ;
	void	RaiseCommand ( const char* pszCommand, int nArgs ) ;
	void	PlayLoginSound ( int nSound ) ;
	void	SetMusic ( BOOL bOn ) ;

	void	CreateSoftKeyboard () ;
	void	SetPasswordFocus () ;
	void	ReleaseKeyboardDrag () ;
	void	OnSoftKeyClick ( const std::string& strKey ) ;
	void	OnSoftKeyRelease ( int nPart ) ;
	void	OnKeyboardShowButton () ;
	void	ProcessKeyboardHover () ;
	void	ShowSoftKeyboard () ;

	BOOL	IsCtrlEnabled ( int nCtrl ) const ;
	int		GetCtrlSound ( int nCtrl, int nEvent ) const ;
	int		GetFieldIndex ( int nField, int x ) const ;
	const std::string&	GetFieldText ( int nField ) const ;
	int		GetPageAmount () const ;

	void	ShowAni ( const char* pszTitle, UINT uFrame, int x, int y ) ;
	void	ShowAniStretched ( const char* pszTitle, UINT uFrame, const RECT& rect ) ;
	void	ShowText ( int x, int y, const char* pszText, DWORD dwColor, const char* pszFont, int nSize ) ;
	void	ShowTextCentred ( const RECT& rect, const char* pszText, DWORD dwColor, const char* pszFont, int nSize ) ;
	void	ShowTextWrapped ( const RECT& rect, const char* pszText, DWORD dwColor, const char* pszFont, int nSize, BOOL bCentred ) ;
	void	ShowButton ( int nCtrl, const char* pszArt, const char* pszLabel ) ;
	void	ShowField ( int nField ) ;
	void	ShowGroupPanel () ;
	void	ShowServerPanel () ;
	void	ShowAccountPanel () ;
	void	ShowMsg () ;
	void	ShowTips () ;
	void	ShowSlot ( int nCtrl ) ;
	int		GetSlotFrame ( int nCtrl ) ;
	void	ProcessHover () ;

private:
	CFlashStandIn*		m_pStandIn ;
	CServerStateIni		m_objState ;
	CLoginServerList	m_objServer ;
	std::string			m_strVersion ;
	BOOL				m_bVersion ;
	std::vector< std::vector<CLoginServerStatus> >	m_setStatus ;
	BOOL				m_bStatus ;
	BOOL				m_bBars ;
	CLoginServerState	m_infoBar[LGN_SERVER_SLOTS] ;
	BOOL				m_bServerOpen[LGN_SERVER_SLOTS] ;

	BOOL				m_bStarted ;
	int					m_nPanel ;
	int					m_nMsg ;
	std::string			m_strError ;
	int					m_nAreaID ;
	int					m_nSevID ;
	int					m_nLastGroup ;
	int					m_nLastServer ;
	int					m_nPage ;
	int					m_nWindowPop ;

	std::string			m_strAccount ;
	std::string			m_strPassword ;
	std::string			m_strUser ;
	std::string			m_strSaveName ;
	std::string			m_strSaveNameMsg ;
	std::string			m_strSaveAllName ;
	int					m_nSaveFocus ;
	double				m_dVersionData ;
	std::vector<std::string>	m_setMenu ;
	BOOL				m_bMenuOpen ;
	int					m_nFlashFocus ;
	int					m_nVarFocus ;
	int					m_nSelectStart ;
	int					m_nSelBegin ;
	int					m_nSelEnd ;
	BOOL				m_bMusic ;

	int					m_nPressed ;
	BOOL				m_bDragging ;
	int					m_nDragAnchor ;
	int					m_nHover ;
	DWORD				m_dwHoverTime ;
	CPoint				m_ptMouse ;
	BOOL				m_bMovieArt ;
	int					m_nSpriteRest ;
	BOOL				m_bSlotOver[LGN_GROUP_SLOTS + LGN_SERVER_SLOTS] ;
	DWORD				m_dwSlotTime[LGN_GROUP_SLOTS + LGN_SERVER_SLOTS] ;
	CLoginSoftKeyboard	m_objKeyboard ;
	int					m_nKbHover ;
	int					m_nKbPressed ;
	BOOL				m_bKbOut ;
	int					m_nDepth ;
	BOOL				m_bDead ;
} ;

#endif
