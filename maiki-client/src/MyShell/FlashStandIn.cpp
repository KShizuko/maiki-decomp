#include "stdafx.h"
#include "FlashStandIn.h"
#include <afxpriv2.h>
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

int GetFlashScreenKind ( const char* pszMovie )
{
	if ( pszMovie == NULL )
		return FLASHSCREEN_NONE ;
	const char* pszName = pszMovie ;
	for ( const char* p = pszMovie; *p != 0; p++ )
	{
		if ( *p == '/' || *p == '\\' )
			pszName = p + 1 ;
	}
	if ( _stricmp ( pszName, "RoleRegist.dat" ) == 0 )
		return FLASHSCREEN_ROLEREGIST ;
	if ( _stricmp ( pszName, "Login.dat" ) == 0 )
		return FLASHSCREEN_LOGIN ;
	return FLASHSCREEN_NONE ;
}

std::vector<CFlashStandIn*>	CFlashStandIn::s_setStandIn ;

CFlashStandIn::CFlashStandIn()
{
	m_pOwner = NULL ;
	m_nID = 0 ;
	m_rect.SetRectEmpty () ;
	m_pScreen = NULL ;
	s_setStandIn.push_back ( this ) ;
}

CFlashStandIn::~CFlashStandIn()
{
	std::vector<CFlashStandIn*>::iterator it = std::find ( s_setStandIn.begin (), s_setStandIn.end (), this ) ;
	if ( it != s_setStandIn.end () )
		s_setStandIn.erase ( it ) ;
	if ( m_pScreen != NULL )
	{
		m_pScreen->Release () ;
		m_pScreen = NULL ;
	}
}

void CFlashStandIn::Create ( CWnd* pParentWnd, UINT nID, const RECT& rect )
{
	m_pOwner = pParentWnd ;
	m_nID = nID ;
	m_rect = rect ;
}

void CFlashStandIn::MoveWindow ( int x, int y, int nWidth, int nHeight, BOOL bRepaint )
{
	m_rect.SetRect ( x, y, x + nWidth, y + nHeight ) ;
	if ( m_pScreen != NULL )
		m_pScreen->MoveScreen ( x, y, nWidth, nHeight ) ;
}

void CFlashStandIn::SetMovie ( LPCTSTR lpszNewValue )
{
	if ( m_pScreen != NULL || m_pOwner == NULL )
		return ;
	int nKind = ::GetFlashScreenKind ( lpszNewValue ) ;
	if ( nKind == FLASHSCREEN_NONE )
		return ;
	m_pScreen = ::CreateFlashScreen ( this, nKind ) ;
}

void CFlashStandIn::Play ()
{
	if ( m_pScreen != NULL )
		m_pScreen->Play () ;
}

void CFlashStandIn::Stop ()
{
	if ( m_pScreen != NULL )
		m_pScreen->Stop () ;
}

void CFlashStandIn::SetVariable ( LPCTSTR name, LPCTSTR value )
{
	if ( name == NULL )
		return ;
	m_setVariable[name] = ( value != NULL ) ? value : "" ;
	if ( m_pScreen != NULL )
		m_pScreen->OnVariable ( name, m_setVariable[name].c_str () ) ;
}

void CFlashStandIn::SetMovieVariable ( LPCTSTR name, LPCTSTR value )
{
	if ( name == NULL )
		return ;
	m_setVariable[name] = ( value != NULL ) ? value : "" ;
}

CString CFlashStandIn::GetVariable ( LPCTSTR name )
{
	if ( name == NULL )
		return CString () ;
	std::map<std::string, std::string>::const_iterator it = m_setVariable.find ( name ) ;
	if ( it == m_setVariable.end () )
		return CString () ;
	return CString ( it->second.c_str () ) ;
}

BOOL CFlashStandIn::FSCommand ( LPCTSTR command, LPCTSTR args )
{
	if ( m_pOwner == NULL )
		return false ;

	CString strCommand = ( command != NULL ) ? command : "" ;
	CString strArgs = ( args != NULL ) ? args : "" ;
	VARIANT varArgs[2] ;
	::VariantInit ( &varArgs[0] ) ;
	varArgs[0].vt = VT_BSTR ;
	varArgs[0].bstrVal = strArgs.AllocSysString () ;
	::VariantInit ( &varArgs[1] ) ;
	varArgs[1].vt = VT_BSTR ;
	varArgs[1].bstrVal = strCommand.AllocSysString () ;
	DISPPARAMS dispparams = { varArgs, NULL, 2, 0 } ;

	AFX_EVENT event ( AFX_EVENT::event, DISPID_FSCOMMAND, &dispparams ) ;
	BOOL bHandled = m_pOwner->OnCmdMsg ( m_nID, CN_EVENT, &event, NULL ) ;

	::VariantClear ( &varArgs[0] ) ;
	::VariantClear ( &varArgs[1] ) ;
	return bHandled ;
}

void CFlashStandIn::ShowScreens ()
{
	std::vector<CFlashStandIn*> setStandIn = s_setStandIn ;
	for ( size_t i = 0; i < setStandIn.size (); i++ )
	{
		if ( std::find ( s_setStandIn.begin (), s_setStandIn.end (), setStandIn[i] ) == s_setStandIn.end () )
			continue ;
		if ( setStandIn[i]->m_pScreen != NULL )
			setStandIn[i]->m_pScreen->Show () ;
	}
}
