#include "stdafx.h"
#include "myshell.h"
#include "DlgNorMsg.h"

#include "GameMsg.h"
#include "MyShellDlg.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int MSGFONT_HEIGHT = 14;
const int	NMS_PACKBTN_MOVE	= 0xAC ;
const int	NMS_CHANNEL_SHOW	= 0xCC ;
static int s_nThumbEndLine = 0 ;

CDlgNorMsg::CDlgNorMsg(CWnd* pParent )
	: CMyDialog(CDlgNorMsg::IDD, pParent)
{
	m_bChannelShow = false ;
	m_nThumbPos = 0 ;
	m_bDrag = false ;
	m_nThumbTime = 0 ;
	m_bThumbSet = false ;
	m_bThumbMoved = false ;
	m_bShowBk = false ;
}


void CDlgNorMsg::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2066, m_btnUp);
	DDX_Control(pDX, 2065, m_btnThumb);
	DDX_Control(pDX, 2063, m_btnChannel);
	DDX_Control(pDX, 2064, m_btnDown);
	DDX_Control(pDX, IDC_BUTTON_CHANGESIZE, m_btnChange);
}

BEGIN_MESSAGE_MAP(CDlgNorMsg, CMyDialog)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(2063, OnBtnChannel)
	ON_BN_CLICKED(2066, OnBtnUp)
	ON_BN_CLICKED(2064, OnBtnDown)
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()

BOOL CDlgNorMsg::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgNorMsg::GetDlgRect(rect);
	m_bShow=true;
	m_nMsgUpDown=0;

	m_btnChange.Init(rect.left,rect.top,"ChatInfoBtn01");
	m_btnUp.Init(rect.left,rect.top,"PublicSelectU");
	m_btnThumb.Init(rect.left,rect.top,"PublicBtnDrag");
	m_btnChannel.Init(rect.left,rect.top,"ChatInfoBtn02");
	m_btnDown.Init(rect.left,rect.top,"PublicSelectD");
	m_strBg = "DialogNorMsg" ;

	return TRUE;
}

void CDlgNorMsg::SetShowBk ( bool bShow )
{
	m_bShowBk = bShow ;
}

void CDlgNorMsg::UpdateThumb ()
{
	if ( !m_btnThumb.IsWindowEnabled () )
		return ;
	m_bThumbSet = true ;
	int nRange = g_objGameMsg.GetCurChannelMsgAmount () - ( int )g_objGameMsg.GetShowLines () ;
	if ( nRange <= 0 )
		return ;
	CRect rcDlg, rc ;
	CDlgNorMsg::GetDlgRect ( rcDlg ) ;
	m_nThumbPos = ( int )( ( double )g_objGameMsg.m_nShowOffset / nRange * m_nTrackLength + m_nTrackBase ) ;
	m_btnUp.GetWindowRect ( rc ) ;
	if ( rcDlg.bottom - rc.bottom < m_nThumbPos )
		m_nThumbPos = rcDlg.bottom - rc.bottom ;
	m_btnDown.GetWindowRect ( rc ) ;
	int nLow = rcDlg.bottom - rc.top ;
	if ( nLow > m_nThumbPos )
	{
		m_btnThumb.GetWindowRect ( rc ) ;
		m_nThumbPos = nLow - rc.top + rc.bottom ;
	}
}

BOOL CDlgNorMsg::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if ( m_bShowBk )
		{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			RECT rect = {0,0,64,64};
			CRect Drect;
			CDlgNorMsg::GetDlgRect(&Drect);
			ShowAni->ShowEx ( 0,
				m_Pnt.x ,
				m_Pnt.y + 10 ,
				&rect,
				g_objGameMsg.GetNorAreaWidth(),
				Drect.Height() - 10) ;
		}
		}
		m_btnChange.Show(m_Pnt.x,m_Pnt.y);

		if ( m_btnUp.IsWindowEnabled () )
			m_btnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_btnDown.IsWindowEnabled () )
			m_btnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bThumbMoved || m_bThumbSet )
		{
			m_nThumbTime = ( int )( TimeGet () + 500.0 ) ;
			CRect rcDlg, rcThumb ;
			CDlgNorMsg::GetDlgRect ( rcDlg ) ;
			m_btnThumb.GetWindowRect ( rcThumb ) ;
			m_btnThumb.MoveWindow ( rcThumb.left - rcDlg.left, rcDlg.bottom - m_nThumbPos - rcDlg.top,
									rcThumb.Width (), rcThumb.Height (), false ) ;
			m_btnThumb.ReInit ( rcDlg.left, rcDlg.top ) ;
			int nPos = m_nThumbPos - m_nTrackBase ;
			if ( !m_bThumbSet )
			{
				s_nThumbEndLine = 0 ;
				int nOffset = ( int )( ( double )g_objGameMsg.GetCurChannelMsgAmount () * nPos / m_nTrackLength ) ;
				if ( nOffset < 0 || nPos < 3 )
					nOffset = 0 ;
				else
				{
					UINT uLimit = g_objGameMsg.GetShowExtraLines () - g_objGameMsg.GetShowLines () + g_objGameMsg.GetCurChannelMsgAmount () ;
					if ( ( UINT )nOffset >= uLimit )
					{
						nOffset = g_objGameMsg.GetCurChannelMsgAmount () - g_objGameMsg.GetShowLines () + g_objGameMsg.GetShowExtraLines () - 1 ;
						if ( nPos == m_nTrackLength )
						{
							UINT uLast = g_objGameMsg.GetShowLines () + nOffset - g_objGameMsg.GetShowExtraLines () ;
							if ( ( UINT )( g_objGameMsg.GetCurChannelMsgAmount () - 1 ) >= uLast )
								s_nThumbEndLine = 1 ;
						}
					}
				}
				nOffset += s_nThumbEndLine ;
				if ( nOffset >= 0 )
					g_objGameMsg.m_nShowOffset = nOffset ;
			}
			m_bThumbSet = false ;
			m_bThumbMoved = false ;
		}
		if ( m_btnThumb.IsWindowEnabled () )
			m_btnThumb.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_btnChannel.Show ( m_Pnt.x, m_Pnt.y ) ;

		CRect rcBtn ;
		m_btnChannel.GetWindowRect ( rcBtn ) ;
		CPoint ptMouse ;
		::GetCursorPos ( &ptMouse ) ;
		if ( ::PtInRect ( rcBtn, ptMouse ) )
		{
			char szTip[256] ;
			if ( !m_bChannelShow )
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 120109 ) ) ;
			else
				strcpy ( szTip, GameDataSetQuery()->GetStr ( 120110 ) ) ;
			CMySize sizeFont ;
			CMyBitmap::GetFontSize ( sizeFont ) ;
			CDlgNorMsg::GetDlgRect ( rcBtn ) ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pAni )
			{
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				if ( pBmp )
				{
					int nHeight = pBmp->GetHeight () ;
					int nWidth = pBmp->GetWidth () ;
					CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
					pAni->ShowEx ( 0, m_Pnt.x - 2, 0x25B, &rcSrc, strlen ( szTip ) * sizeFont.iWidth + 4, sizeFont.iHeight + 4 ) ;
				}
			}
			CMyBitmap::ShowString ( m_Pnt.x, 0x25D, 0xffffffff, szTip ) ;
		}
	}
	return true ;
}

LRESULT CDlgNorMsg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_SHOWWINDOW)
	{
		if (wParam)
		{
			CRect rcDlg, rc ;
			CDlgNorMsg::GetDlgRect ( rcDlg ) ;
			m_nTrackBase = rcDlg.bottom ;
			m_btnDown.GetWindowRect ( rc ) ;
			m_nTrackBase -= rc.top ;
			m_btnThumb.GetWindowRect ( rc ) ;
			m_nTrackBase += rc.bottom - rc.top ;
			m_btnUp.GetWindowRect ( rc ) ;
			m_nTrackLength = rcDlg.bottom - m_nTrackBase - rc.bottom ;
		}
	}
	else if (message == WM_MY_MESSAGE)
	{
		if (wParam == NMS_PACKBTN_MOVE)
		{
			g_objGameMsg.m_szHoverName[0] = 0 ;
			::PostCmd ( CMD_NORMAL + 230, -1 ) ;
			ResetDlgRect();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}
void CDlgNorMsg::ResetDlgRect()
{
	CPoint point = m_btnChange.GetMovePos();
	if (point.x == 0 && point.y == 0)
		return;

	int nBeforLine = g_objGameMsg.GetShowLines();

	int nAddLine  = point.y/(MSGFONT_HEIGHT+2);
	MSGAREA_INFO* pInfo = g_objGameMsg.GetAreaInfo ( 2 ) ;
	if ( pInfo )
		nAddLine = point.y / ( pInfo->wFontHeight + 2 ) ;

	if (( nBeforLine - nAddLine) > 20 )
	{
		g_objGameMsg.SetShowLines(20);
	}
	else if (nBeforLine - nAddLine < 0)
	{
		g_objGameMsg.SetShowLines(0);
	}
	else
		g_objGameMsg.SetShowLines(nBeforLine - nAddLine);

	CRect rect;
	CDlgNorMsg::GetDlgRect(rect);

	int nHeight = 0x29B - g_objGameMsg.GetNorAeroTop() ;
	int dTop = g_objGameMsg.GetNorAeroTop();
	CDlgNorMsg::MoveWindow(0, dTop - _MSGDLG_SETRECT, rect.Width(),nHeight,false);

	CDlgNorMsg::LayoutButtons ( 2 ) ;
	CRect rcUp, rc ;
	m_btnUp.GetWindowRect ( rcUp ) ;
	m_btnDown.GetWindowRect ( rc ) ;
	if ( rc.top < rcUp.bottom )
		m_btnDown.EnableWindow ( false ) ;
	else if ( !m_btnDown.IsWindowEnabled () )
		m_btnDown.EnableWindow ( true ) ;
	CRect rcThumb ;
	m_btnThumb.GetWindowRect ( rcThumb ) ;
	if ( rc.top < rcThumb.bottom )
		m_btnThumb.EnableWindow ( false ) ;
	else if ( !m_btnThumb.IsWindowEnabled () )
		m_btnThumb.EnableWindow ( true ) ;
	m_btnChannel.GetWindowRect ( rc ) ;
	if ( rc.top < rcUp.bottom )
		m_btnUp.EnableWindow ( false ) ;
	else if ( !m_btnUp.IsWindowEnabled () )
		m_btnUp.EnableWindow ( true ) ;
}

void CDlgNorMsg::LayoutButtons ( BYTE btMode )
{
	CRect rcDlg, rc ;
	CDlgNorMsg::GetDlgRect ( rcDlg ) ;
	m_btnChannel.GetWindowRect ( rc ) ;
	int nChannelHeight = rc.Height () ;
	m_btnChannel.MoveWindow ( rc.left - rcDlg.left, rcDlg.bottom - rcDlg.top - nChannelHeight, rc.Width (), nChannelHeight, false ) ;
	m_btnChannel.ReInit ( rcDlg.left, rcDlg.top ) ;
	m_btnUp.GetWindowRect ( rc ) ;
	m_nTrackLength = rcDlg.bottom - m_nTrackBase - rc.bottom ;
	m_btnDown.GetWindowRect ( rc ) ;
	m_btnDown.MoveWindow ( rc.left - rcDlg.left, rc.top - rc.bottom - rcDlg.top - nChannelHeight + rcDlg.bottom,
						   rc.Width (), rc.Height (), false ) ;
	m_btnDown.ReInit ( rcDlg.left, rcDlg.top ) ;
	switch ( btMode )
	{
	case 1:
		{
			m_nThumbPos = nChannelHeight + rc.Height () * 2 ;
			CRect rcThumb ;
			m_btnThumb.GetWindowRect ( rcThumb ) ;
			m_nThumbPos += rcThumb.Height () ;
			m_btnThumb.MoveWindow ( rcThumb.left - rcDlg.left, rcDlg.bottom - m_nThumbPos - rcDlg.top,
									rcThumb.Width (), rcThumb.Height (), false ) ;
			m_btnThumb.ReInit ( rcDlg.left, rcDlg.top ) ;
		}
		break ;
	case 2:
		{
			CRect rcThumb, rcUp ;
			m_btnThumb.GetWindowRect ( rcThumb ) ;
			m_btnUp.GetWindowRect ( rcUp ) ;
			int nPos = rcDlg.bottom - rcUp.bottom ;
			if ( nPos > m_nThumbPos )
				nPos = m_nThumbPos ;
			m_btnThumb.MoveWindow ( rcThumb.left - rcDlg.left, rcDlg.bottom - nPos - rcDlg.top,
									rcThumb.Width (), rcThumb.Height (), false ) ;
			m_btnThumb.ReInit ( rcDlg.left, rcDlg.top ) ;
		}
		break ;
	}
}

void CDlgNorMsg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CRect rect;
	m_btnChange.GetWindowRect(&rect);
	if (! rect.PtInRect( point ) )
	{
		LPARAM lParam ;
		lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
		GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, lParam ) ;
	}

	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgNorMsg::OnLButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnLButtonUp(nFlags, point);
}

void CDlgNorMsg::OnRButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgNorMsg::OnRButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	GetParent()->PostMessage( WM_RBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnRButtonUp(nFlags, point);
}

void CDlgNorMsg::OnBtnChannel()
{
	GetParent()->PostMessage( WM_MY_MESSAGE, NMS_CHANNEL_SHOW ) ;
}

void CDlgNorMsg::OnBtnUp()
{
	int nOffset = g_objGameMsg.m_nShowOffset ;
	UINT uShown = g_objGameMsg.GetShowLines () - g_objGameMsg.GetShowExtraLines () ;
	if ( ( UINT )( g_objGameMsg.GetCurChannelMsgAmount () - nOffset ) >= uShown )
	{
		nOffset = g_objGameMsg.m_nShowOffset + 1 ;
		if ( nOffset >= 0 )
			g_objGameMsg.m_nShowOffset = nOffset ;
		CDlgNorMsg::UpdateThumb () ;
	}
}

void CDlgNorMsg::OnBtnDown()
{
	if ( g_objGameMsg.m_nShowOffset > 0 )
	{
		int nOffset = g_objGameMsg.m_nShowOffset - 1 ;
		if ( nOffset >= 0 )
			g_objGameMsg.m_nShowOffset = nOffset ;
		CDlgNorMsg::UpdateThumb () ;
	}
}

BOOL CDlgNorMsg::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_MOUSEMOVE:
		if ( m_bDrag )
		{
			CRect rcDlg, rcThumb, rc ;
			CDlgNorMsg::GetDlgRect ( rcDlg ) ;
			m_btnThumb.GetWindowRect ( rcThumb ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			m_nThumbPos = rcDlg.bottom - ( pt.y - m_nDragOffset ) ;
			m_btnUp.GetWindowRect ( rc ) ;
			if ( rcDlg.bottom - rc.bottom < m_nThumbPos )
				m_nThumbPos = rcDlg.bottom - rc.bottom ;
			m_btnDown.GetWindowRect ( rc ) ;
			int nLow = rcThumb.bottom - rcThumb.top - rc.top + rcDlg.bottom ;
			if ( nLow > m_nThumbPos )
				m_nThumbPos = nLow ;
			m_bThumbMoved = true ;
		}
		break ;
	case WM_LBUTTONDOWN:
		{
			CRect rcThumb ;
			m_btnThumb.GetWindowRect ( rcThumb ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			if ( ::PtInRect ( rcThumb, pt ) && m_btnThumb.IsWindowEnabled () )
			{
				m_bDrag = true ;
				m_nDragOffset = pt.y - rcThumb.top ;
			}
		}
		break ;
	case WM_LBUTTONUP:
		if ( m_bDrag )
			m_bDrag = false ;
		break ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

BOOL CDlgNorMsg::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	return ( BOOL )Default () ;
}
