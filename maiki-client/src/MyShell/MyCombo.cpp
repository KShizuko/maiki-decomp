#include "stdafx.h"
#include "MyShell.h"
#include "MyCombo.h"
#include <mmsystem.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include <imm.h>

CMyCombo::CMyCombo()
{
	m_CobPar.m_btRightLeft = 5 ;
	m_CobPar.m_btEndCharPos = 10 ;
	m_CobPar.m_bBorder = false ;
	m_CobPar.m_bChinese = true;
	m_bClearOnInput = 0 ;
}

CMyCombo::~CMyCombo()
{
}


BEGIN_MESSAGE_MAP(CMyCombo, CEdit)
	ON_WM_KEYDOWN()
	ON_WM_CHAR()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyCombo::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		if ( m_CobPar.m_bBorder )
			sprintf ( szTitle, "ComboBack=[%s]", m_CobPar.m_strBmpID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_CobPar.m_Pnt.x = m_CobPar.m_IntPnt.x + x ;
	m_CobPar.m_Pnt.y = m_CobPar.m_IntPnt.y + y ;

	if ( m_CobPar.m_bBorder
		 && strcmp ( m_CobPar.m_strBmpID, "NULL" ) != 0 )
	{
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_CobPar.m_strBmpID, EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
			pAni->Show ( 0, m_CobPar.m_Pnt.x - 2, m_CobPar.m_Pnt.y - 4 ) ;
	}

	CMyCombo::ShowChar();
}

void CMyCombo::ShowChar()
{
	char strChar[512] = "";
	memset(strChar, 0L, sizeof(strChar));
	if ( 0 >= CMyCombo::GetLine ( 0, strChar, sizeof( strChar ) - 1 ) )
	{
		if ( ::timeGetTime() / 500 % 2 == 0 && this->GetFocus() == this )
		{
			CMyBitmap::ShowBlock ( m_CobPar.m_Pnt.x,
								   m_CobPar.m_Pnt.y,
								   m_CobPar.m_Pnt.x + 2,
								   m_CobPar.m_Pnt.y + CMyBitmap::GetFontSize() + 4,
							       0xffffffff );
		}
		return;
	}

	int nSelStart = 0, nSelEnd = 0;
	CMyCombo::GetSel( nSelStart, nSelEnd );
	m_CobPar.m_nSelNum = nSelEnd - nSelStart;
	if ( nSelStart == nSelEnd )
		m_CobPar.m_nLastSelEnd = nSelEnd;
	int nCursor = nSelStart;
	CPoint pntCursor = this->PosFromChar( nSelStart );
	if ( pntCursor.x < 0 && pntCursor.x != -1 )
	{
		nCursor = nSelEnd;
		pntCursor = this->PosFromChar( nSelEnd );
	}
	else if ( pntCursor.x > 0 && nSelEnd > m_CobPar.m_nLastSelEnd )
	{
		nCursor = nSelEnd;
		pntCursor = this->PosFromChar( nSelEnd );
	}

	if ( nSelEnd <= m_CobPar.m_nLastSelEnd )
		m_CobPar.m_nLastSelEnd = nSelEnd;

	int nTotalNum = strlen( strChar );
	int nCharNum = 0;
	int nStart = 0;
	if ( pntCursor.x == -1 )
	{
		if ( nTotalNum < m_CobFnt.m_nCharNum )
		{
			int nLast = nTotalNum - 1 ;
			int nLastX = 0 ;
			if ( nLast >= 0 && ( nLastX = this->PosFromChar ( nLast ).x ) > 0 )
			{
				nStart = nLast - nLastX / ( CMyBitmap::GetFontSize() / 2 ) ;
				if ( nStart < 0 )
					nStart = 0 ;
				nCharNum = nTotalNum - nStart ;
			}
			else
			{
				nStart = 0;
				nCharNum = nTotalNum;
			}
		}
		else
		{
			nStart = nCursor - m_CobFnt.m_nCharNum + 1;
			nCharNum = m_CobFnt.m_nCharNum;
		}
	}
	else
	{
		nStart = nCursor - pntCursor.x / ( CMyBitmap::GetFontSize() / 2 );
		if ( nStart < 0 )
			nStart = 0 ;
		nCharNum = ( ( nTotalNum - nStart ) > m_CobFnt.m_nCharNum ) ? m_CobFnt.m_nCharNum : nTotalNum - nStart;
	}

	if ( nCharNum > 0
		 && nCharNum < 512 )
	{
		char strNorChar [512] = "";
		memset(strNorChar, 0L, sizeof(strNorChar));

		if ( IsHalfChar ( strChar, nStart ) )
		{
			strNorChar[0] = ' ' ;
			strcpy( strNorChar + 1, strChar + nStart + 1 );
		}
		else
			strcpy( strNorChar, strChar + nStart );
		strNorChar[nCharNum] = '\0';

		CMyBitmap::ShowString ( m_CobPar.m_Pnt.x,
								m_CobPar.m_Pnt.y,
								m_CobFnt.m_dwFontColor,
								strNorChar ) ;

		if ( m_CobPar.m_nSelNum > 0
			 && m_CobPar.m_nSelNum < 512 )
		{
			char strSelChar [512] = "";
			memset(strSelChar, 0L, sizeof(strSelChar));

			if ( nSelStart < nStart )
			{
				m_CobPar.m_nSelNum -= nStart - nSelStart;
				nSelStart = nStart ;
			}
			strncpy ( strSelChar,
					  strNorChar + ( nSelStart - nStart ),
					  m_CobPar.m_nSelNum );
			strSelChar[m_CobPar.m_nSelNum] = 0;

			if (m_CobPar.m_nWidth > (( nSelStart - nStart + m_CobPar.m_nSelNum ) * ( CMyBitmap::GetFontSize() / 2 )))
				CMyBitmap::ShowBlock( m_CobPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
									  m_CobPar.m_Pnt.y,
									  m_CobPar.m_Pnt.x + ( nSelStart - nStart + m_CobPar.m_nSelNum ) * ( CMyBitmap::GetFontSize() / 2 ),
									  m_CobPar.m_Pnt.y + CMyBitmap::GetFontSize() + 4,
									  0xffffffff );
			else
				CMyBitmap::ShowBlock( m_CobPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
									  m_CobPar.m_Pnt.y,
									  m_CobPar.m_Pnt.x + m_CobPar.m_nWidth,
									  m_CobPar.m_Pnt.y + CMyBitmap::GetFontSize() + 4,
									  0xffffffff );

			CMyBitmap::ShowString( m_CobPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
								   m_CobPar.m_Pnt.y,
								   m_CobFnt.m_dwBackColor,
								   strSelChar );
		}

		if ( ::timeGetTime() / 500 % 2 == 0 && this->GetFocus() == this )
		{
			CMyBitmap::ShowBlock ( m_CobPar.m_Pnt.x + ( nCursor - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
								   m_CobPar.m_Pnt.y,
								   m_CobPar.m_Pnt.x + ( nCursor - nStart ) * ( CMyBitmap::GetFontSize() / 2 ) + 2,
								   m_CobPar.m_Pnt.y + CMyBitmap::GetFontSize() + 4,
							       0xffffffff ) ;
		}
	}
}

void CMyCombo::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BOOL CMyCombo::Init(int xPos, int yPos, char *FileName, DWORD dwFontColor, DWORD dwBackColor )
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
 	CMyCombo::SetLimitText ( 511 ) ;
	CRect rect;
	CMyCombo::GetWindowRect ( rect ) ;
	m_CobPar.m_IntPnt.x = rect.left - xPos ;
	m_CobPar.m_IntPnt.y = rect.top - yPos ;
	m_CobPar.m_nWidth = rect.right - rect.left ;
	m_CobPar.m_nHeight = rect.bottom - rect.top ;
	m_CobFnt.m_btFontWidth = CMyBitmap::GetFontSize ( ) / 2 + 2;
	m_CobFnt.m_nCharNum = m_CobPar.m_nWidth / ( CMyBitmap::GetFontSize () / 2 );

	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
		m_CobPar.m_bChinese = false ;

	m_CobFnt.m_dwFontColor = dwFontColor ;
	m_CobFnt.m_dwBackColor = dwBackColor ;

	if ( m_EditRect.m_hWnd == NULL )
	{
		this->MoveWindow( m_CobPar.m_IntPnt.x, m_CobPar.m_IntPnt.y, 0, 0 );
		CRect EditRect = CRect( m_CobPar.m_IntPnt.x,
								m_CobPar.m_IntPnt.y,
								m_CobPar.m_IntPnt.x + rect.Width(),
								m_CobPar.m_IntPnt.y + rect.Height() );
		m_EditRect.Create( "",
						   WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_OWNERDRAW,
						   EditRect,
						   this->GetParent(),
						   0 );
		m_EditRect.Init( this );
	}

	if ( FileName )
	{
		strcpy ( m_CobPar.m_strBmpID, FileName ) ;
		m_CobPar.m_bBorder = true ;
		return true ;
	}
	return true ;
}

LRESULT CMyCombo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
	return CEdit::WindowProc(message, wParam, lParam);
}

void CMyCombo::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	int nSelStart = 0, nSelEnd = 0 ;
	CMyCombo::GetSel ( nSelStart, nSelEnd ) ;
	CPoint pntCaret = this->PosFromChar ( nSelEnd ) ;
	if ( pntCaret.x == -1 )
	{
		nSelEnd-- ;
		if ( nSelEnd < 0 )
			nSelEnd = 0 ;
		pntCaret = this->PosFromChar ( nSelEnd ) ;
	}
	HIMC hImc = ::ImmGetContext ( m_hWnd ) ;
	COMPOSITIONFORM cf ;
	cf.dwStyle = CFS_RECT ;
	cf.ptCurrentPos.x = pntCaret.x ;
	cf.ptCurrentPos.y = 0 ;
	cf.rcArea.left = pntCaret.x ;
	cf.rcArea.top = 0 ;
	cf.rcArea.right = pntCaret.x + 300 ;
	cf.rcArea.bottom = 100 ;
	::ImmSetCompositionWindow ( hImc, &cf ) ;
	switch ( nChar )
	{
	case 38:
		CMyCombo::GetParent()->PostMessage ( WM_VSCROLL, SB_LINEUP ) ;
		return ;
	case 40:
		CMyCombo::GetParent()->PostMessage ( WM_VSCROLL, SB_LINEDOWN ) ;
		return ;
	}
	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}

void CMyCombo::OnMove(int x, int y)
{
	CEdit::OnMove ( x, y ) ;
	m_CobPar.m_IntPnt.x = x ;
	m_CobPar.m_IntPnt.y = y ;
}

void CMyCombo::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	if ( nFlags == 0 && !m_CobPar.m_bChinese )
		return;

	if ( m_bClearOnInput )
	{
		m_bClearOnInput = 0 ;
		CMyCombo::SetWindowText ( "" ) ;
	}
	CEdit::OnChar(nChar, nRepCnt, nFlags);
}

BOOL CMyCombo::IsHalfChar(char* pszString, int nIndex)
{
	if ( nIndex < 0 )
		return true ;
	int i = 0 ;
	while ( i != nIndex )
	{
		if ( pszString[i] < 0 )
			i++ ;
		i++ ;
		if ( i > nIndex )
			return true ;
	}
	return false ;
}

void CMyCombo::SetClearOnInput(BYTE btClear)
{
	m_bClearOnInput = btClear ;
}

void CMyCombo::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bClearOnInput )
	{
		m_bClearOnInput = 0 ;
		CMyCombo::SetWindowText ( "" ) ;
	}
	CEdit::OnLButtonDown(nFlags, point);
}
