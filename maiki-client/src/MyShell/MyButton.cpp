#include "stdafx.h"
#include "MyShell.h"
#include "MyButton.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "Shop.h"
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const BYTE	BTN_OWNER_ACT		= 0x1C ;
const BYTE	BTN_OWNER_LEVWORD	= 0x29 ;
const int	BTN_ICON_PICKUP		= 0x12 ;
const int	BTN_ICON_DROP		= 0x13 ;
const int	BTN_ICON_ID			= 0x18 ;
const int	BTN_ICON_PNT		= 0x19 ;
const UINT	WM_BUTTON_MOUSEIN	= WM_USER + 107 ;
const DWORD	CMD_BUTTON_LINK		= 0x44 ;

CMyButton::CMyButton()
{
	m_uFrame = 0 ;
	m_bStaticMode = FALSE;
	m_dwStaticColor = 0xCACA00;
	m_dwTipColor = 0XFFFFFF;
	m_nTipPosX = 0;
	m_nTipPosY = 0;
	m_bInJustNow = true;
	m_btEffectType = 0 ;
	m_dwEffectTime = 0 ;
	m_szCoverImage[0] = 0 ;
	m_bChecked = false ;
	m_nShowType = 0 ;
	m_nState = 0 ;
	m_dwFrameTime = 0 ;
	m_nStaticFontSize = 0 ;
	memset ( m_szImage, 0, sizeof ( m_szImage ) ) ;
	m_ptImageOffset.x = 0 ;
	m_ptImageOffset.y = 0 ;
	m_bMouseIn = false ;
	m_ptBkOffset.x = 0 ;
	m_ptBkOffset.y = 0 ;
	m_BtnPnt.x = 0 ;
	m_BtnPnt.y = 0 ;
	m_IntPnt.x = 0 ;
	m_IntPnt.y = 0 ;
	m_nWidth = 0 ;
	m_nHeight = 0 ;
	m_btOwnerID = 0 ;
	m_nButtonID = 0 ;
	m_dwInTime = 0 ;
	m_bPlaying = false ;
	m_bLink = true ;
	m_pszImage = m_szImage[0] ;
	memset ( m_szBkImage, 0, sizeof ( m_szBkImage ) ) ;
	memset ( m_szCoverImage, 0, sizeof ( m_szCoverImage ) ) ;
}

CMyButton::~CMyButton()
{
	m_objEffect.Clear () ;
}

BEGIN_MESSAGE_MAP(CMyButton, CButton)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOVE()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

void CMyButton::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

void CMyButton::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG ( point.x + m_IntPnt.x, point.y + m_IntPnt.y) ;
	CMyButton::GetParent ()->PostMessage ( WM_MOUSEMOVE, nFlags, lParam ) ;
	switch ( m_btEffectType )
	{
	case 1:
		AddEffect ( "interface007", false ) ;
		break ;
	case 2:
		AddEffect ( "interface008", false ) ;
		break ;
	case 3:
		AddEffect ( "interface009", false ) ;
		break ;
	}
	CButton::OnMouseMove(nFlags, point);
}

void CMyButton::Show( int x, int y )
{
	if ( !CMyButton::IsWindowVisible () )
		return ;
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		if ( strcmp ( m_szBkImage, "NULL" ) != 0 )
			sprintf ( szTitle, "All=[Back=%s; Button=%s]", m_szBkImage, m_pszImage ) ;
		else
			sprintf ( szTitle, "Button=[%s]", m_pszImage ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_BtnPnt.x = m_IntPnt.x  + x ;
	m_BtnPnt.y = m_IntPnt.y  + y ;
	if (m_bStaticMode)
	{
		char szFont[32] = "" ;
		strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
		char strButton[64]="";
		CMyButton::GetWindowText(strButton,64);
		if (m_uFrame == 0)
		{
			CMyBitmap::ShowString(m_BtnPnt.x + 1, m_BtnPnt.y, m_dwStaticColor, strButton, szFont, m_nStaticFontSize, false);
			CMyBitmap::ShowString(m_BtnPnt.x, m_BtnPnt.y, m_dwStaticColor, strButton, szFont, m_nStaticFontSize, false);
		}
		else
			CMyBitmap::ShowString(m_BtnPnt.x, m_BtnPnt.y, m_dwStaticColor, strButton, szFont, m_nStaticFontSize, false);
		return ;
	}
	if ( strcmp ( m_szBkImage, "NULL" ) != 0 )
	{
		IAni* pBkAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
												  m_szBkImage,
												  EXIGENCE_IMMEDIATE ) ;
		if ( pBkAni != NULL )
			pBkAni->Show ( 0,
						   m_ptBkOffset.x + m_ptImageOffset.x + m_BtnPnt.x - 2,
						   m_ptBkOffset.y + m_ptImageOffset.y + m_BtnPnt.y - 2 ) ;
	}
	IAni* ShowAni = NULL ;
	if ( strcmp ( m_pszImage, "NULL" ) != 0 )
		ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
											  m_pszImage,
											  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
	{
		if ( m_nShowType == 1 )
		{
			ShowAni->Show ( m_uFrame, m_BtnPnt.x, m_BtnPnt.y ) ;
			if ( m_bPlaying )
			{
				if ( m_dwFrameTime == 0 )
					m_dwFrameTime = TimeGet () ;
				m_uFrame = ( TimeGet () - m_dwFrameTime ) / 150 ;
				if ( m_uFrame >= ( UINT ) ShowAni->GetFrameAmount () )
				{
					m_uFrame = ShowAni->GetFrameAmount () - 1 ;
					if ( m_nState >= 3 && m_nState <= 4 )
						SetState ( 0 ) ;
					m_bPlaying = false ;
				}
			}
			if ( CMyButton::IsMouseFocus () )
			{
				SetState ( 1 ) ;
				if ( !m_bMouseIn )
					CMyButton::GetParent ()->PostMessage ( WM_BUTTON_MOUSEIN, 0, 0 ) ;
				m_bMouseIn = true ;
			}
			else if ( m_bMouseIn )
			{
				m_bMouseIn = false ;
				SetState ( 4 ) ;
			}
		}
		else
		{
			if (CMyButton::IsWindowEnabled() && CMyButton::IsMouseFocus() && ShowAni->GetFrameAmount()>2 && m_uFrame % ShowAni->GetFrameAmount() == 0)
				ShowAni->Show ( 2, m_BtnPnt.x, m_BtnPnt.y ) ;
			else
			{
				ShowAni->Show ( m_uFrame % ShowAni->GetFrameAmount (),
							m_BtnPnt.x + m_ptImageOffset.x,
							m_BtnPnt.y + m_ptImageOffset.y ) ;
			}
			if ( CMyButton::IsMouseFocus () )
			{
				if ( !m_bMouseIn )
					CMyButton::GetParent ()->PostMessage ( WM_BUTTON_MOUSEIN, 0, 0 ) ;
				m_bMouseIn = true ;
			}
			else if ( m_bMouseIn )
				m_bMouseIn = false ;
		}
		if ( CMyButton::IsMouseFocus () && m_szCoverImage[0] != 0 )
		{
			IAni* pCover = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													 m_szCoverImage,
													 EXIGENCE_IMMEDIATE ) ;
			CRect rect ;
			CMyButton::GetWindowRect ( rect ) ;
			int nWidth = rect.right - rect.left ;
			int nHeight = rect.bottom - rect.top ;
			CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
			pCover->ShowEx ( 0,
							 m_BtnPnt.x + m_ptImageOffset.x,
							 m_BtnPnt.y + m_ptImageOffset.y,
							 rcSrc, nWidth, nHeight, 0, 0 ) ;
		}
	}
	CMyButton::ShowTip();
}

void CMyButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "SoundUp" ) ;
	if ( pszSound != NULL && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	if ( m_bLink )
	{
		int nLink = ::GetWindowLong ( m_hWnd, GWL_USERDATA ) ;
		if ( nLink > 0 )
			PostCmd ( CMD_BUTTON_LINK, nLink ) ;
	}
	if ( m_nShowType != 1 && m_uFrame > 0 )
		m_uFrame = 0 ;
	if ( m_btOwnerID == BTN_OWNER_ACT)
	{
		CMyButton::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, BTN_ICON_DROP, m_btOwnerID ) ;
	}
	CButton::OnLButtonUp(nFlags, point);
}

void CMyButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "Sound" ) ;
	if ( pszSound != NULL && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	m_bInJustNow = true;
	if ( m_nShowType != 1 )
	{
		m_uFrame = 1 ;
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
												  m_pszImage,
												  EXIGENCE_IMMEDIATE ) ;
		if ( m_nShowType == 0 && ShowAni != NULL && ShowAni->GetFrameAmount () > 2 )
			m_uFrame = 2 ;
	}
	if ( m_btOwnerID == BTN_OWNER_ACT )
	{
		LPARAM lParam ;
		CPoint MousePnt ;
		CMyButton::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, BTN_ICON_ID, m_nButtonID ) ;
		GetCursorPos ( &MousePnt ) ;
		lParam = MAKELONG ( MousePnt.x, MousePnt.y ) ;
		CMyButton::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, BTN_ICON_PNT, lParam ) ;
		CMyButton::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, BTN_ICON_PICKUP, m_btOwnerID ) ;
	}
	else if ( m_btOwnerID == BTN_OWNER_LEVWORD )
	{
		if ( nFlags&MK_CONTROL )
		{
			m_uFrame = 0 ;
			return ;
		}
	}
	CButton::OnLButtonDown(nFlags, point);
}

BOOL CMyButton::Init(int xPos, int yPos, char *ButtonID, BYTE btOwnerID, int nButtonID, char* pszBkImage, int nShowType)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	if ( ButtonID != NULL && strlen ( ButtonID ) != 0 )
		g_objFontScale.WriteAni ( this, GetDlgCtrlID (), ButtonID ) ;
	CRect rect;
	CMyButton::GetWindowRect ( rect ) ;
	m_IntPnt.x = rect.left - xPos ;
	m_IntPnt.y = rect.top - yPos ;
	m_nWidth = rect.right - rect.left ;
	m_nHeight = rect.bottom - rect.top ;
	m_btOwnerID = btOwnerID ;
	m_nShowType = nShowType ;
	m_nButtonID = nButtonID ;

	if ( pszBkImage != NULL )
		strcpy ( m_szBkImage, pszBkImage ) ;
	if ( ButtonID != NULL )
	{
		strncpy ( m_szImage[0], ButtonID, 63 ) ;
		m_szImage[0][63] = 0 ;
	}
	m_pszImage = m_szImage[0] ;
	return true ;
}

void CMyButton::SetCurFrame(UINT uFrame)
{
	m_uFrame = uFrame ;
}

LRESULT CMyButton::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_uFrame = 0 ;
		if ( !wParam && strcmp ( m_pszImage, "NULL" ) != 0 )
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, m_pszImage, EXIGENCE_IMMEDIATE ) ;
			if ( pAni != NULL )
				m_uFrame = GetDisabledFrame ( pAni->GetFrameAmount () ) ;
		}
		break ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	}
	return CButton::WindowProc(message, wParam, lParam);
}

void CMyButton::ChangeImage(char *ButtonID)
{
	strcpy ( m_pszImage, ButtonID ) ;
}

void CMyButton::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CButton::OnLButtonDblClk(nFlags, point);
}

void CMyButton::ReInit(int xPos, int yPos)
{
	CRect rect;
	CMyButton::GetWindowRect ( rect ) ;
	m_IntPnt.x = rect.left - xPos ;
	m_IntPnt.y = rect.top - yPos ;
	m_nWidth = rect.right - rect.left ;
	m_nHeight = rect.bottom - rect.top ;
}

BOOL CMyButton::IsMouseFocus()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyButton::GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
		return false;
	return true;
}

void CMyButton::SetTipShow(char *szTip, DWORD dwColor)
{
	if ( _stricmp ( szTip, "null" ) != 0 )
	{
		m_strTip = szTip ;
		m_dwTipColor = dwColor;
	}
}

void CMyButton::SetTipPos(int x, int y)
{
	m_nTipPosX = x;
	m_nTipPosY = y;
}

void CMyButton::ShowTip()
{
	if (CMyButton::IsWindowEnabled() && CMyButton::IsMouseFocus ())
	{
		if (m_bInJustNow)
		{
			if ( m_strTip.length () > 0 )
				m_dwInTime = TimeGet();
			m_dwEffectTime = TimeGet () + 3000 ;
			m_bInJustNow = false;

			return;
		}

		if ( m_dwEffectTime != 0 && m_dwEffectTime == TimeGet () )
		{
			switch ( m_btEffectType )
			{
			case 2:
				AddEffect ( "interface014", false ) ;
				break ;
			case 3:
				AddEffect ( "interface015", false ) ;
				break ;
			}
			m_dwEffectTime = 0 ;
		}

		if (TimeGet() - m_dwInTime < 500)
		{
			return;
		}
		if ( m_strTip.length () == 0 )
			return ;


		CMySize FontSize;
		CMyBitmap::GetFontSize (FontSize);
		int nOffsetX = 0 ;
		int nOffsetY = 0 ;
		CString s(m_strTip.c_str());
		int nIndex;

		if (-1 != (nIndex = s.Find('#')))
		{
			CString strLeft = s.Left(nIndex);
			CString strRight = s.Right(s.GetLength() - nIndex - 1);

			int nTipLen = strLeft.GetLength();
			nOffsetX = (m_nWidth - nTipLen* FontSize.iWidth)/2;
			if ( m_BtnPnt.x + nOffsetX + nTipLen* FontSize.iWidth > CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_BtnPnt.x + nTipLen * FontSize.iWidth ;
			}
			nOffsetY = m_BtnPnt.y - FontSize.iHeight * 2 - 12;

			if (nOffsetY < 0)
			{
				nOffsetY = m_BtnPnt.y + m_nHeight / 2 - FontSize.iHeight;
				nOffsetX = - nTipLen* FontSize.iWidth - 12;

				if (m_BtnPnt.x + nOffsetX < 0)
				{
					nOffsetX = 12;
				}
			}

			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, m_BtnPnt.x + nOffsetX - 5 + m_nTipPosX,
						nOffsetY - 5 + m_nTipPosY,
						rect,
						nTipLen*FontSize.iWidth + 10,
						FontSize.iHeight * 2 + 10, 0, 0 ) ;
				}
			}

			CMyBitmap::ShowString ( m_BtnPnt.x + nOffsetX +((nTipLen-strRight.GetLength()) * FontSize.iWidth/2 ) + m_nTipPosX,
				nOffsetY + m_nTipPosY,
				m_dwTipColor,
				strLeft) ;
			CMyBitmap::ShowString ( m_BtnPnt.x + nOffsetX + m_nTipPosX,
				FontSize.iHeight + nOffsetY + m_nTipPosY,
				m_dwTipColor,
				strRight) ;
		}

		else if (-1 != (nIndex = s.Find('$')))
		{
			CString strLeft = s.Left(nIndex);
			CString strRight = s.Right(s.GetLength() - nIndex - 1);

			int nTipLen = strLeft.GetLength();
			nOffsetX = (m_nWidth - nTipLen* FontSize.iWidth)/2;
			if ( m_BtnPnt.x + nOffsetX + nTipLen* FontSize.iWidth > CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_BtnPnt.x + nTipLen * FontSize.iWidth ;
			}
			nOffsetY = m_BtnPnt.y - FontSize.iHeight * 2 - 12;

			if (nOffsetY < 0)
			{
				nOffsetY = m_BtnPnt.y + m_nHeight / 2 - FontSize.iHeight;
				nOffsetX = -nTipLen* FontSize.iWidth - 12;

				if (m_BtnPnt.x + nOffsetX < 0)
				{
					nOffsetX = 12;
				}
			}

			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, m_BtnPnt.x + nOffsetX - 5 + m_nTipPosX,
						nOffsetY - 5 + m_nTipPosY,
						rect,
						nTipLen*FontSize.iWidth + 10,
						FontSize.iHeight * 2 + 10, 0, 0 ) ;
				}
			}

			CMyBitmap::ShowString ( m_BtnPnt.x + nOffsetX + m_nTipPosX,
				nOffsetY + m_nTipPosY,
				m_dwTipColor,
				strLeft) ;
			CMyBitmap::ShowString ( m_BtnPnt.x + nOffsetX +((nTipLen-strRight.GetLength()) * FontSize.iWidth/2 ) + m_nTipPosX,
				FontSize.iHeight + nOffsetY + m_nTipPosY,
				0xFFFF00,
				strRight) ;
		}

		else
		{
			std::vector<std::string> setLine ;
			SplitText ( m_strTip, setLine ) ;
			CMySize sizeFont ;
			CMyBitmap::GetFontSize ( sizeFont ) ;
			int nLineHeight = sizeFont.iHeight + 1 ;
			int nHeight = ( int ) setLine.size () * nLineHeight + 8 ;
			nOffsetY = m_BtnPnt.y - nHeight ;
			nOffsetX = m_nWidth / 2 + m_BtnPnt.x ;
			UINT uMaxLen = 0 ;
			for ( UINT i = 0 ; i < setLine.size () ; i++ )
			{
				if ( uMaxLen <= setLine[i].length () )
					uMaxLen = setLine[i].length () ;
			}
			int nWidth = sizeFont.iWidth * uMaxLen + 10 ;
			nOffsetX -= nWidth / 2 ;
			if ( nWidth + nOffsetX > CMyBitmap::GetScreenWidth () )
				nOffsetX = CMyBitmap::GetScreenWidth () - nWidth ;
			if ( nOffsetX < 0 )
				nOffsetX = 0 ;
			if ( nOffsetY < 0 )
				nOffsetY += nHeight + nLineHeight ;
			nOffsetY += m_nTipPosY ;
			nOffsetX += m_nTipPosX ;

			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, nOffsetX - 5, nOffsetY - 2, rect, nWidth, nHeight, 0, 0 ) ;
				}
			}
			int nY = nOffsetY + 2 ;
			for ( UINT j = 0 ; j < setLine.size () ; j++ )
			{
				CMyBitmap::ShowString ( nOffsetX, nY, m_dwTipColor, setLine[j].c_str (), NULL, 12, false ) ;
				nY += nLineHeight ;
			}
		}
	}

	else
	{
		m_bInJustNow = true;
	}
}

void CMyButton::SetImages(char* pszNormal, char* pszOver, char* pszLeave, char* pszCheck, char* pszUncheck)
{
	strcpy ( m_szImage[0], pszNormal ) ;
	strcpy ( m_szImage[1], pszOver ) ;
	strcpy ( m_szImage[2], pszCheck ) ;
	strcpy ( m_szImage[3], pszUncheck ) ;
	strcpy ( m_szImage[4], pszLeave ) ;
	m_nShowType = 1 ;
}

void CMyButton::SetState(int nState)
{
	if ( m_nState != 2 && nState == 3 )
		return ;
	if ( m_nState == nState )
		return ;
	switch ( m_nState )
	{
	case 1:
		if ( nState == 1 )
			return ;
		break ;
	case 2:
		if ( nState != 3 )
			return ;
		m_bChecked = true ;
		break ;
	case 3:
		if ( nState != 2 && nState != 0 )
			return ;
		m_bChecked = false ;
		break ;
	}
	m_nState = nState ;
	m_bPlaying = true ;
	m_dwFrameTime = 0 ;
	m_uFrame = 0 ;
	if ( nState >= 0 && nState < 5 )
		m_pszImage = m_szImage[nState] ;
}

void CMyButton::SetCheck(bool bCheck)
{
	m_bChecked = bCheck ;
	SetState ( bCheck ? 2 : 3 ) ;
}

bool CMyButton::GetCheck()
{
	return m_bChecked ;
}

void CMyButton::SetImageOffset(int x, int y)
{
	m_ptImageOffset.x = x ;
	m_ptImageOffset.y = y ;
}

void CMyButton::SetBkOffset(int x, int y)
{
	m_ptBkOffset.x = x ;
	m_ptBkOffset.y = y ;
}

void CMyButton::SetEffectType(BYTE btType)
{
	m_btEffectType = btType ;
}

void CMyButton::AddEffect(const char* pszIndex, bool bEverPlay)
{
	if ( pszIndex == NULL )
		return ;
	if ( !m_objEffect.TestEffect ( pszIndex ) )
		m_objEffect.Add ( pszIndex, false, 0, 0, false ) ;
	if ( bEverPlay )
		m_objEffect.EverPlay () ;
}

void CMyButton::ShowEffect()
{
	CMyPos posWorld, posBg ;
	g_objGameMap.Screen2World ( m_IntPnt.x, m_IntPnt.y, posWorld.x, posWorld.y ) ;
	g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
}

void CMyButton::ShowEffect(int x, int y)
{
	m_objEffect.Process () ;
	m_objEffect.Show ( m_IntPnt.x - x, m_IntPnt.y - y, NULL ) ;
}

void CMyButton::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ( nChar != VK_SPACE )
		CButton::OnKeyDown ( nChar, nRepCnt, nFlags ) ;
}

void CMyButton::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_IntPnt.x = x ;
	m_IntPnt.y = y ;
}
