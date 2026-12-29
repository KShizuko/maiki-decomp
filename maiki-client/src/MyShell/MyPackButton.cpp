#include "stdafx.h"
#include "myshell.h"
#include "MyPackButton.h"
#include "3DRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	PACKBTN_MOVE	= 0xAC ;

CMyPackButton::CMyPackButton()
{
}

CMyPackButton::~CMyPackButton()
{
}


BEGIN_MESSAGE_MAP(CMyPackButton, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

void CMyPackButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "Sound" ) ;
	if ( pszSound != NULL && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	m_uFrame = 1 ;

	CPoint posMouse;
	GetCursorPos(&posMouse);

	m_MoveInitPos.x = posMouse.x;
	m_MoveInitPos.y = posMouse.y;

	CButton::OnLButtonDown(nFlags, point);
}

void CMyPackButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "SoundUp" ) ;
	if ( pszSound != NULL && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	if ( 1== m_uFrame )
	{
		m_uFrame = 0 ;

		CPoint posMouse;
		GetCursorPos(&posMouse);

		m_MovePos.x = posMouse.x - m_MoveInitPos.x;
		m_MovePos.y = posMouse.y - m_MoveInitPos.y;

		CMyPackButton::GetParent()->PostMessage(WM_MY_MESSAGE,PACKBTN_MOVE,NULL);
	}
	CButton::OnLButtonUp(nFlags, point);
}

CPoint CMyPackButton::GetMovePos()
{
	return m_MovePos;
}

void CMyPackButton::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "PackButton=[%s]", m_pszImage ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	{
		m_BtnPnt.x = m_IntPnt.x  + x ;
		m_BtnPnt.y = m_IntPnt.y  + y ;
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
			m_pszImage,
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( m_uFrame,
			m_BtnPnt.x,
			m_BtnPnt.y ) ;
	}
}

LRESULT CMyPackButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	default:
		break ;
	}
	return CMyButton::WindowProc(message, wParam, lParam);
}
