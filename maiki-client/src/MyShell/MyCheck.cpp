#include "stdafx.h"
#include "MyShell.h"
#include "MyCheck.h"
#include "3DRoleData.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MY_CHECK_TWOMODE	2
#define MY_CHECK_THREEMODE	3
#define MY_CHECK_FOURMODE	4

CMyCheck::CMyCheck()
{
	memset ( ( void* )&m_ChkPar, 0, sizeof ( m_ChkPar ) ) ;
	m_bEnable = 0 ;
	m_ChkPar.m_btType = 2 ;
	m_ChkPar.m_btCurrent = 0 ;
	m_ChkPar.m_uFrame = 0 ;
	m_ChkPar.m_bStaticMode = false;
	m_ChkPar.m_dwStaticColor = 0xffffff;
	m_pszTip = NULL ;
	m_dwTipColor = 0XFFFFFF;
	m_btEffectType = 0 ;
	m_dwEffectTime = 0 ;
	m_dwInTime = 0 ;
}

CMyCheck::~CMyCheck()
{
	if ( m_pszTip != NULL )
	{
		delete [] m_pszTip ;
		m_pszTip = NULL ;
	}
}


BEGIN_MESSAGE_MAP(CMyCheck, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_MOVE()
	ON_WM_KEYDOWN()
END_MESSAGE_MAP()

BOOL CMyCheck::Init(int xPos, int yPos, char *CheckID, BYTE btType, char* pszBkImage)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	if ( CheckID != NULL && strlen ( CheckID ) != 0 )
		g_objFontScale.WriteAni ( this, GetDlgCtrlID (), CheckID ) ;
	CRect rect ;
	CMyCheck::GetWindowRect ( rect ) ;
	m_ChkPar.m_IntPoint.x = rect.left - xPos ;
	m_ChkPar.m_IntPoint.y = rect.top - yPos ;
	m_ChkPar.m_btType = btType ;
	m_ChkPar.m_nWidth = rect.right - rect.left ;
	m_ChkPar.m_nHeight = rect.bottom - rect.top ;

	strcpy ( m_ChkPar.m_szBkImage, pszBkImage ) ;
	strcpy ( m_ChkPar.m_strCheckID, CheckID ) ;
	m_bEnable = true ;
	m_ChkPar.m_ShowRect.left = 0 ;
	m_ChkPar.m_ShowRect.top = 0 ;
	CMySize Size = { 0, 0 } ;
	IAni* pSizeAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, CheckID, EXIGENCE_IMMEDIATE ) ;
	if ( pSizeAni != NULL )
	{
		Size = pSizeAni->GetSize ( m_ChkPar.m_uFrame ) ;
		m_ChkPar.m_ShowRect.right = Size.iWidth ;
		m_ChkPar.m_ShowRect.bottom = Size.iHeight ;
	}
	return true ;
}

void CMyCheck::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		if ( strcmp ( m_ChkPar.m_szBkImage, "NULL" ) != 0 )
			sprintf ( szTitle, "All=[Back=%s; Check=%s]", m_ChkPar.m_szBkImage, m_ChkPar.m_strCheckID ) ;
		else
			sprintf ( szTitle, "Check=[%s]", m_ChkPar.m_strCheckID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	if ( strcmp ( m_ChkPar.m_szBkImage, "NULL" ) != 0 )
	{
		IAni* pBkAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													  m_ChkPar.m_szBkImage,
													  EXIGENCE_IMMEDIATE ) ;
		if ( pBkAni != NULL )
			pBkAni->Show ( 0,
						   m_ChkPar.m_IntPoint.x + x,
						   m_ChkPar.m_IntPoint.y + y ) ;
	}
	if (strlen(m_ChkPar.m_strCheckID)>0
		&& strcmp ( m_ChkPar.m_strCheckID, "NULL" ) != 0 )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													  m_ChkPar.m_strCheckID,
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			UINT uFrame = m_ChkPar.m_uFrame ;
			if ( ShowAni->GetFrameAmount () == 3 && CMyCheck::IsMouseFocus () && m_ChkPar.m_uFrame == 0 )
				uFrame = 2 ;
			ShowAni->Show ( uFrame,
							m_ChkPar.m_IntPoint.x + x,
							m_ChkPar.m_IntPoint.y + y ) ;
		}
	}

	if (m_ChkPar.m_bStaticMode)
	{
		char strCheck[64]="";
		CMyCheck::GetWindowText(strCheck,64);
		int nLen = strlen(strCheck);
		CMySize FontSize;
		CMyBitmap::GetFontSize(FontSize);
		int nPosX = (m_ChkPar.m_nWidth - nLen*FontSize.iWidth)/2;
		int nPosY = (m_ChkPar.m_nHeight - FontSize.iHeight)/2;
		if (m_ChkPar.m_uFrame == 1)
		{
			CMyBitmap::ShowBlock(m_ChkPar.m_IntPoint.x +x + nPosX,
				m_ChkPar.m_IntPoint.y + y + nPosY,m_ChkPar.m_IntPoint.x +x + nPosX + nLen*FontSize.iWidth,
				m_ChkPar.m_IntPoint.y + y + nPosY + FontSize.iHeight,0xc00000ff);
		}
		CMyBitmap::ShowString(m_ChkPar.m_IntPoint.x +x + nPosX,m_ChkPar.m_IntPoint.y + y + nPosY,
			m_ChkPar.m_dwStaticColor,strCheck);
	}

	CMyCheck::ShowTip(x, y);
	CMyCheck::EmptyCall(x, y);
}

void CMyCheck::OnLButtonDown(UINT nFlags, CPoint point)
{
	const char* pszSound = g_objFontScale.GetString ( this, GetDlgCtrlID (), "Sound" ) ;
	if ( pszSound != NULL && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	if ( m_bEnable )
	{
		m_bInJustNow = true;
		m_ChkPar.m_btCurrent = ( m_ChkPar.m_btCurrent >= m_ChkPar.m_btType - 1 ) ? 0 : m_ChkPar.m_btCurrent + 1 ;
		m_ChkPar.m_uFrame = m_ChkPar.m_btCurrent ;
	}

	CButton::OnLButtonDown(nFlags, point);
}

void CMyCheck::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BYTE CMyCheck::GetCheckValue()
{
	return m_ChkPar.m_btCurrent ;
}

void CMyCheck::SetCheckValue(BYTE btValue)
{
	if ( btValue < m_ChkPar.m_btType )
	{
		m_ChkPar.m_btCurrent = btValue ;
		m_ChkPar.m_uFrame = btValue ;
	}
}

void CMyCheck::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG ( point.x + m_ChkPar.m_IntPoint.x, point.y + m_ChkPar.m_IntPoint.y) ;
	CMyCheck::GetParent ()->PostMessage ( WM_MOUSEMOVE, nFlags, lParam ) ;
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
}

void CMyCheck::SetStaticMode(BOOL bStatic ,DWORD dwColor )
{
	m_ChkPar.m_bStaticMode = bStatic;
	m_ChkPar.m_dwStaticColor = dwColor;
}

BOOL CMyCheck::IsMouseFocus()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyCheck::GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
		return false;
	return true;
}

void CMyCheck::SetTipShow(char *szTip, DWORD dwColor)
{
	if (szTip && strlen(szTip) > 0)
	{
		if ( m_pszTip != NULL && strlen ( m_pszTip ) < strlen ( szTip ) )
		{
			delete [] m_pszTip ;
			m_pszTip = NULL ;
		}
		if ( m_pszTip == NULL )
			m_pszTip = new char [ strlen ( szTip ) + 1 ] ;
		strcpy(m_pszTip,szTip);
		m_dwTipColor = dwColor;
	}
}

void CMyCheck::ShowTip(int x, int y)
{
	if (CMyCheck::IsMouseFocus ())
	{
		if (m_bInJustNow)
		{
			if ( m_pszTip != NULL && strlen ( m_pszTip ) != 0 )
				m_dwInTime = TimeGet();
			m_dwEffectTime = TimeGet () + 3000 ;
			m_bInJustNow = false;

			return;
		}

		if ( m_dwEffectTime != 0 && m_dwEffectTime <= TimeGet () )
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
		if ( m_pszTip == NULL )
			return ;

		CMySize FontSize;
		CMyBitmap::GetFontSize (FontSize);

		int nOffsetX = 0 ;
		int nOffsetY = 0 ;
		CString s(m_pszTip);
		int nIndex;

		if (-1 != (nIndex = s.Find('#')))
		{
			CString strLeft = s.Left(nIndex);
			CString strRight = s.Right(s.GetLength() - nIndex - 1);

			INT nTipLen = strLeft.GetLength();
			nOffsetX = (m_ChkPar.m_nWidth - nTipLen * FontSize.iWidth)/2;
			if ( m_ChkPar.m_IntPoint.x + x + nOffsetX + nTipLen * FontSize.iWidth > CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_ChkPar.m_IntPoint.x + x + nTipLen * FontSize.iWidth ;
			}
			if (m_ChkPar.m_IntPoint.y + y - FontSize.iHeight < 0)
			{
				nOffsetY = FontSize.iHeight - m_ChkPar.m_IntPoint.y + y ;
			}
			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, m_ChkPar.m_IntPoint.x + x + nOffsetX -5,
						m_ChkPar.m_IntPoint.y + y - FontSize.iHeight*2 + nOffsetY - 10,
						rect,
						nTipLen*FontSize.iWidth + 10,
						FontSize.iHeight * 2 + 10, 0, 0 ) ;
				}
			}

			CMyBitmap::ShowString ( m_ChkPar.m_IntPoint.x + x + nOffsetX,
				m_ChkPar.m_IntPoint.y + y  - FontSize.iHeight*2 + nOffsetY - 5,
				m_dwTipColor,
				strLeft) ;
			CMyBitmap::ShowString ( m_ChkPar.m_IntPoint.x + x + nOffsetX,
				m_ChkPar.m_IntPoint.y + y + nOffsetY - 5- FontSize.iHeight,
				m_dwTipColor,
				strRight) ;
		}

		else if (-1 != (nIndex = s.Find('$')))
		{
			CString strLeft = s.Left(nIndex);
			CString strRight = s.Right(s.GetLength() - nIndex - 1);

			INT nTipLen = strLeft.GetLength();
			nOffsetX = (m_ChkPar.m_nWidth - nTipLen * FontSize.iWidth)/2;
			if ( m_ChkPar.m_IntPoint.x + x + nOffsetX + nTipLen * FontSize.iWidth > CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_ChkPar.m_IntPoint.x + x + nTipLen * FontSize.iWidth ;
			}
			if (m_ChkPar.m_IntPoint.y + y - FontSize.iHeight < 0)
			{
				nOffsetY = FontSize.iHeight - m_ChkPar.m_IntPoint.y + y ;
			}
			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, m_ChkPar.m_IntPoint.x + x + nOffsetX -5,
						m_ChkPar.m_IntPoint.y + y - FontSize.iHeight*2 + nOffsetY - 10,
						rect,
						nTipLen*FontSize.iWidth + 10,
						FontSize.iHeight * 2 + 10, 0, 0 ) ;
				}
			}

			CMyBitmap::ShowString ( m_ChkPar.m_IntPoint.x + x + nOffsetX,
				m_ChkPar.m_IntPoint.y + y  - FontSize.iHeight*2 + nOffsetY - 5,
				m_dwTipColor,
				strLeft) ;

			nTipLen = strRight.GetLength();
			nOffsetX = (m_ChkPar.m_nWidth - nTipLen * FontSize.iWidth)/2;
			if ( m_ChkPar.m_IntPoint.x + x + nOffsetX + nTipLen * FontSize.iWidth > CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_ChkPar.m_IntPoint.x + x + nTipLen * FontSize.iWidth ;
			}

			CMyBitmap::ShowString ( m_ChkPar.m_IntPoint.x + x + nOffsetX,
				m_ChkPar.m_IntPoint.y + y + nOffsetY - 5- FontSize.iHeight,
				0xFFFF00,
				strRight) ;
		}

		else
		{
			INT nTipLen = strlen (m_pszTip);
			nOffsetX = (m_ChkPar.m_nWidth - nTipLen * FontSize.iWidth)/2;
			if ( m_ChkPar.m_IntPoint.x + x + nOffsetX + nTipLen * FontSize.iWidth + 10> CMyBitmap::GetScreenWidth () )
			{
				nOffsetX = CMyBitmap::GetScreenWidth () - m_ChkPar.m_IntPoint.x + x + nTipLen * FontSize.iWidth - 10;
			}
			if (m_ChkPar.m_IntPoint.y + y - FontSize.iHeight < 0)
			{
				nOffsetY = FontSize.iHeight - m_ChkPar.m_IntPoint.y + y ;
			}
			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, m_ChkPar.m_IntPoint.x + x + nOffsetX -5,
						m_ChkPar.m_IntPoint.y + y - FontSize.iHeight + nOffsetY - 10,
						rect,
						nTipLen*FontSize.iWidth + 10,
						FontSize.iHeight + 10, 0, 0 ) ;
				}
			}

			CMyBitmap::ShowString ( m_ChkPar.m_IntPoint.x + x + nOffsetX,
				m_ChkPar.m_IntPoint.y + y  - FontSize.iHeight + nOffsetY - 5,
				m_dwTipColor,
				m_pszTip) ;
		}
	}

	else
	{
		m_bInJustNow = true;
	}
}

void CMyCheck::SetEnable(bool bEnable)
{
	m_bEnable = bEnable ;
	if ( bEnable )
		m_ChkPar.m_uFrame = m_ChkPar.m_btCurrent ;
	else if ( m_ChkPar.m_btType > 2 )
		m_ChkPar.m_uFrame = 2 ;
}

void CMyCheck::ChangeImage(char* CheckID)
{
	strcpy ( m_ChkPar.m_strCheckID, CheckID ) ;
	m_bEnable = true ;
	m_ChkPar.m_ShowRect.left = 0 ;
	m_ChkPar.m_ShowRect.top = 0 ;
	CMySize Size = { 0, 0 } ;
	IAni* pSizeAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, CheckID, EXIGENCE_IMMEDIATE ) ;
	if ( pSizeAni != NULL )
	{
		Size = pSizeAni->GetSize ( m_ChkPar.m_uFrame ) ;
		m_ChkPar.m_ShowRect.right = Size.iWidth ;
		m_ChkPar.m_ShowRect.bottom = Size.iHeight ;
	}
}

void CMyCheck::SetEffectType(BYTE btType)
{
	m_btEffectType = btType ;
}

void CMyCheck::AddEffect(const char* pszIndex, bool bEverPlay)
{
	if ( pszIndex == NULL )
		return ;
	if ( !m_objEffect.TestEffect ( pszIndex ) )
		m_objEffect.Add ( pszIndex, false, 0, 0, false ) ;
	if ( bEverPlay )
		m_objEffect.EverPlay () ;
}

void CMyCheck::EmptyCall(int x, int y)
{
}

void CMyCheck::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_ChkPar.m_IntPoint.x = x ;
	m_ChkPar.m_IntPoint.y = y ;
}

LRESULT CMyCheck::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
	return CButton::WindowProc(message, wParam, lParam);
}

void CMyCheck::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ( nChar != VK_SPACE )
		CButton::OnKeyDown ( nChar, nRepCnt, nFlags ) ;
}
