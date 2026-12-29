#include "stdafx.h"
#include "MyShell.h"
#include "MyEdit.h"

#include "ND_Bitmap.h"
#include <mmsystem.h>
#include <imm.h>
#include "MySlider.h"
#include "SayHello.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyEdit::CMyEdit()
{
	m_EdtPar.m_nSelNum = 0 ;
	m_EdtPar.m_btRightLeft = 5 ;
	m_EdtPar.m_btEndCharPos = 7 ;
	m_EdtPar.m_uFrame = 0 ;
	m_EdtFnt.m_OffsetPoint = CPoint ( 1, 3 ) ;
	m_EdtFnt.m_bPassword = false ;
	m_EdtPar.m_strEditID[0] = 0 ;
	m_EdtPar.m_bMultiLine = false ;
	m_EdtPar.m_bChinese = true;
	m_EdtPar.m_nLastSelEnd = 0;
	m_EdtPar.m_bNumber = false ;
	m_EdtPar.m_pScrollUp = NULL ;
	m_EdtPar.m_pScrollDown = NULL ;
	m_EdtPar.m_bScroll = false ;
	m_EdtPar.m_pSlider = NULL ;
	m_bClearOnInput = 0 ;
}

CMyEdit::~CMyEdit()
{
}


BEGIN_MESSAGE_MAP(CMyEdit, CEdit)
	ON_WM_DRAWITEM()
	ON_WM_LBUTTONDOWN()
	ON_WM_CHAR()
	ON_WM_ENABLE()
	ON_WM_KILLFOCUS()
	ON_WM_SETFOCUS()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyEdit::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	CEdit::OnDrawItem(nIDCtl, lpDrawItemStruct);
}

void CMyEdit::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && m_EditRect.GetSafeHwnd () != NULL && m_EditRect.GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		if ( m_EdtPar.m_strEditID[0] != 0 )
			sprintf ( szTitle, "Edit=[%s];", m_EdtPar.m_strEditID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_EdtPar.m_Pnt.x = m_EdtPar.m_IntPnt.x + x ;
	m_EdtPar.m_Pnt.y = m_EdtPar.m_IntPnt.y + y ;

	if ( m_EdtPar.m_strEditID[0] != 0
		 && strcmp ( m_EdtPar.m_strEditID, "NULL" ) != 0 )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_EdtPar.m_strEditID,
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( m_EdtPar.m_uFrame,
							m_EdtPar.m_Pnt.x -2,
							m_EdtPar.m_Pnt.y - 4 );
	}
	switch ( m_EdtPar.m_bMultiLine )
	{
	case 1:
	case 2:
		CMyEdit::ShowMultiLine();
		break ;
	case 0:
		CMyEdit::ShowChar() ;
		break ;
	}
}

void CMyEdit::SetClearOnInput(BYTE btClear)
{
	m_bClearOnInput = btClear ;
}

void CMyEdit::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_bClearOnInput )
	{
		m_bClearOnInput = 0 ;
		CMyEdit::SetWindowText ( "" ) ;
	}
	CMyEdit::SetFocus () ;
	CEdit::OnLButtonDown(nFlags, point);
}

void CMyEdit::ShowChar()
{
	char strChar[1024] = "";
	memset(strChar, 0L, sizeof(strChar));

	int nSelStart = 0, nSelEnd = 0;
	CMyEdit::GetSel( nSelStart, nSelEnd );
	m_EdtPar.m_nSelNum = nSelEnd - nSelStart;
	if ( 0 >= this->GetWindowText( strChar, sizeof( strChar ) - 1 ) && m_EdtPar.m_nSelNum == 0 )
	{
		if ( ::timeGetTime() / 500 % 2 == 0 && this->GetFocus() == this )
		{
			CMyBitmap::ShowBlock ( m_EdtPar.m_Pnt.x,
								   m_EdtPar.m_Pnt.y,
								   m_EdtPar.m_Pnt.x + 2,
								   m_EdtPar.m_Pnt.y + CMyBitmap::GetFontSize() + 2,
							       0xffffffff );
		}
		return;
	}


	if ( nSelStart == nSelEnd )
		m_EdtPar.m_nLastSelEnd = nSelEnd;
	int nCursor = nSelStart;
	CPoint pntCursor = this->PosFromChar( nSelStart );
	if ( pntCursor.x < 0 && pntCursor.x != -1 )
	{
		nCursor = nSelEnd;
		pntCursor = this->PosFromChar( nSelEnd );
	}
	else if ( pntCursor.x > 0 && nSelEnd > m_EdtPar.m_nLastSelEnd )
	{
		nCursor = nSelEnd;
		pntCursor = this->PosFromChar( nSelEnd );
	}

	if ( nSelEnd <= m_EdtPar.m_nLastSelEnd )
		m_EdtPar.m_nLastSelEnd = nSelEnd;

	int nTotalNum = strlen( strChar );
	int nCharNum = 0;
	int nStart = 0;
	if ( pntCursor.x == -1 )
	{
		if ( nTotalNum < m_EdtFnt.m_nCharNum )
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
			nStart = nCursor - m_EdtFnt.m_nCharNum;
			nCharNum = m_EdtFnt.m_nCharNum;
		}
	}
	else
	{
		nStart = nCursor - pntCursor.x / ( CMyBitmap::GetFontSize() / 2 );
		nCharNum = ( ( nTotalNum - nStart ) > m_EdtFnt.m_nCharNum ) ? m_EdtFnt.m_nCharNum : nTotalNum - nStart;
	}

	if ( nCharNum > 0
		 && nCharNum < 1024 )
	{
		char strNorChar [1024] = "";
		memset(strNorChar, 0L, sizeof(strNorChar));

		if ( m_EdtFnt.m_bPassword )
		{
			for ( int i = 0; i < nCharNum; i++ )
				strNorChar[i] = '*' ;
		}
		else
		{
			if ( IsHalfChar ( strChar, nStart ) )
			{
				strNorChar[0] = ' ' ;
				strncpy( strNorChar + 1, strChar + nStart + 1, sizeof( strNorChar ) - 1 );
			}
			else
				strncpy( strNorChar, strChar + nStart, sizeof( strNorChar ) );
		}
		strNorChar[nCharNum] = '\0';

		CMyBitmap::ShowString ( m_EdtPar.m_Pnt.x,
								m_EdtPar.m_Pnt.y,
								m_EdtFnt.m_dwFontColor,
								strNorChar ) ;

		if ( ::timeGetTime() / 500 % 2 == 0 && this->GetFocus() == this )
		{
			CMyBitmap::ShowBlock ( m_EdtPar.m_Pnt.x + ( nCursor - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
				m_EdtPar.m_Pnt.y,
				m_EdtPar.m_Pnt.x + ( nCursor - nStart ) * ( CMyBitmap::GetFontSize() / 2 ) + 2,
				m_EdtPar.m_Pnt.y + CMyBitmap::GetFontSize() + 2,
				0xffffffff ) ;
		}

		if ( m_EdtPar.m_nSelNum > 0
			 && m_EdtPar.m_nSelNum < 1024 )
		{
			char strSelChar [1024] = "";
			memset(strSelChar, 0L, sizeof(strSelChar));

			if ( nSelStart < nStart )
			{
				m_EdtPar.m_nSelNum -= nStart - nSelStart;
				nSelStart = nStart ;
			}
			strncpy ( strSelChar,
					  strNorChar + ( nSelStart - nStart ),
					  m_EdtPar.m_nSelNum );
			strSelChar[m_EdtPar.m_nSelNum] = 0;

			if (m_EdtPar.m_nWidth > (( nSelStart - nStart + m_EdtPar.m_nSelNum ) * ( CMyBitmap::GetFontSize() / 2 )))
				CMyBitmap::ShowBlock( m_EdtPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
				m_EdtPar.m_Pnt.y,
				m_EdtPar.m_Pnt.x + ( nSelStart - nStart + m_EdtPar.m_nSelNum ) * ( CMyBitmap::GetFontSize() / 2 ),
				m_EdtPar.m_Pnt.y + CMyBitmap::GetFontSize() + 2,
				0xffffffff );
			else
				CMyBitmap::ShowBlock( m_EdtPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
				m_EdtPar.m_Pnt.y,
				m_EdtPar.m_Pnt.x + m_EdtPar.m_nWidth,
				m_EdtPar.m_Pnt.y + CMyBitmap::GetFontSize() + 2,
				0xffffffff );

			CMyBitmap::ShowString( m_EdtPar.m_Pnt.x + ( nSelStart - nStart ) * ( CMyBitmap::GetFontSize() / 2 ),
								   m_EdtPar.m_Pnt.y,
								   m_EdtFnt.m_dwBackColor,
								   strSelChar );
		}

	}
}

BOOL CMyEdit::Init(int xPos, int yPos, BOOL bMultiLine, char *EditID, DWORD dwBkColor, DWORD dwFontColor)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	CMyEdit::SetLimitText ( 1023 ) ;
	CRect rect;
	CMyEdit::GetWindowRect ( rect ) ;
	m_EdtPar.m_bMultiLine = bMultiLine ;
	m_EdtPar.m_IntPnt.x = rect.left - xPos ;
	m_EdtPar.m_IntPnt.y = rect.top - yPos ;
	m_EdtPar.m_nWidth = rect.right - rect.left;
	m_EdtPar.m_nHeight = rect.bottom - rect.top ;
	m_EdtFnt.m_btFontWidth = CMyBitmap::GetFontSize () / 2 ;
	m_EdtFnt.m_nCharNum = m_EdtPar.m_nWidth / ( CMyBitmap::GetFontSize () / 2 );

	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
		m_EdtPar.m_bChinese = false ;

	m_EdtFnt.m_dwBackColor = dwBkColor ;
	m_EdtFnt.m_dwFontColor = dwFontColor ;

	if ( EditID )
	{
		strcpy ( m_EdtPar.m_strEditID, EditID ) ;
	}

	if ( m_EditRect.m_hWnd == NULL )
	{
		this->MoveWindow( m_EdtPar.m_IntPnt.x, m_EdtPar.m_IntPnt.y, 0, 0 );
		CRect EditRect = CRect( m_EdtPar.m_IntPnt.x,
								m_EdtPar.m_IntPnt.y,
								m_EdtPar.m_IntPnt.x + rect.Width(),
								m_EdtPar.m_IntPnt.y + rect.Height() );
		m_EditRect.Create( "",
						   WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_OWNERDRAW,
						   EditRect,
						   this->GetParent(),
						   0 );
		m_EditRect.Init( this );
	}
	CMyEdit::PostMessage ( WM_MYEDIT_SETRECT ) ;
	return true ;
}

void CMyEdit::SetScroll(CMyScrollButton* pScrollUp, CMyScrollButton* pScrollDown, CMySlider* pSlider)
{
	m_EdtPar.m_pScrollUp = pScrollUp ;
	m_EdtPar.m_pScrollDown = pScrollDown ;
	m_EdtPar.m_pSlider = pSlider ;
	m_EdtPar.m_bScroll = true ;
}

void CMyEdit::SetFontColor(DWORD dwColor)
{
	m_EdtFnt.m_dwFontColor = dwColor ;
}

void CMyEdit::SetOffset(CPoint offsetPnt)
{
	m_EdtFnt.m_OffsetPoint = offsetPnt ;
}

void CMyEdit::SetPasswordType(BOOL bPassword)
{
	m_EdtFnt.m_bPassword = bPassword ;
}

void CMyEdit::OnChar(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	CMyEdit::UpdateSlider () ;

	if ( m_EdtPar.m_bNumber && nChar != VK_BACK )
	{
		char strChar[1024] = "";
		CMyEdit::GetWindowText ( strChar, sizeof( strChar ) - 1 ) ;
		if ( strlen ( strChar ) == 0 && nChar == '0' )
		{
			if ( !m_EdtPar.m_bZeroFirst )
				return ;
		}
		else if ( nChar < '0' || nChar > '9' )
			return ;
	}

	if ( nFlags == 0 && !m_EdtPar.m_bChinese )
		return;

	int nLineCount = CMyEdit::GetLineCount () ;
	int nLines = m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () ;
	if ( nChar == VK_BACK )
	{
		int nS, nE ;
		CMyEdit::GetSel ( nS, nE ) ;
		if ( nE == nS && nS >= 3 )
		{
			char strChar[1024] = "";
			CMyEdit::GetWindowText ( strChar, sizeof( strChar ) - 1 ) ;
			if ( strChar[nS - 1] >= '0' && strChar[nS - 1] <= '9'
				 && strChar[nS - 2] >= '0' && strChar[nS - 2] <= '9'
				 && strChar[nS - 3] == '#' )
			{
				CEdit::OnChar(nChar, nRepCnt, nFlags);
				CEdit::OnChar(nChar, nRepCnt, nFlags);
			}
		}
	}
	else if ( nChar == 13 )
	{
		if ( nLineCount >= nLines )
			return ;
	}

	CEdit::OnChar(nChar, nRepCnt, nFlags);

	CMyEdit::TrimLines () ;
}

void CMyEdit::TrimLines()
{
	int nCount = CMyEdit::GetLineCount () ;
	int nLines = m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () ;
	if ( m_EdtPar.m_pSlider == NULL
		 && ( m_EdtPar.m_bMultiLine == 1 || m_EdtPar.m_bMultiLine == 2 )
		 && nLines < nCount )
	{
		char strChar[512];
		CMyEdit::GetWindowText ( strChar, 256 ) ;
		int nS, nE ;
		CMyEdit::GetSel ( nS, nE ) ;
		int nIndex = CMyEdit::LineIndex ( nCount - 1 ) ;
		if ( nIndex >= 0 )
			strChar[nIndex] = 0 ;
		int nLen = strlen ( strChar ) ;
		if ( strChar[nLen - 1] == '\n' && strChar[nLen - 2] == '\r' )
			strChar[nLen - 2] = 0 ;
		CMyEdit::SetWindowText ( strChar ) ;
		CMyEdit::SetSel ( nS, nE ) ;
	}
}

void CMyEdit::SetWindowText(LPCTSTR lpszString)
{
	CEdit::SetWindowText ( lpszString ) ;
	CMyEdit::TrimLines () ;
}

void CMyEdit::OnEnable(BOOL bEnable)
{
	CEdit::OnEnable(bEnable);

	if ( !m_EdtPar.m_bMultiLine && m_EditRect.m_hWnd != NULL )
	{
		if ( bEnable )
			m_EditRect.EnableWindow();
		else
			m_EditRect.EnableWindow( false );
	}
}

void CMyEdit::ReInit(int xPos, int yPos)
{
	CRect rect;
	CMyEdit::GetWindowRect ( rect );
	m_EdtPar.m_IntPnt.x = rect.left - xPos;
	m_EdtPar.m_IntPnt.y = rect.top - yPos;
}

void CMyEdit::SetEditBkID(char *EditID)
{
	if ( EditID )
	{
		strcpy ( m_EdtPar.m_strEditID, EditID ) ;
	}
}

void CMyEdit::UpdateSlider()
{
	if ( m_EdtPar.m_pSlider != NULL )
	{
		int nCount = CMyEdit::GetLineCount () ;
		int nMax = nCount - m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () ;
		if ( nMax <= 1 )
			nMax = 1 ;
		m_EdtPar.m_pSlider->SetMaxValue ( nMax ) ;
		int nFirst = CMyEdit::GetFirstVisibleLine () ;
		if ( nFirst != m_EdtPar.m_pSlider->GetSliderValue () )
			m_EdtPar.m_pSlider->SetSliderValue ( nFirst, true ) ;
	}
}

void CMyEdit::ShowMultiLine()
{
	if ( m_EdtPar.m_bMultiLine == 1 || m_EdtPar.m_bMultiLine == 2 )
	{
		CMyEdit::UpdateSlider () ;
		int nSelStart, nSelEnd ;
		CMyEdit::GetSel ( nSelStart, nSelEnd ) ;
		int nLineCount = CMyEdit::GetLineCount () ;
		char strChar[1024] = "";
		char strShowChar[1024] = "" ;
		int nLineOffset = 0 ;
		CMyEdit::GetWindowText ( strChar, sizeof( strChar ) - 1 ) ;
		int nFirst = CMyEdit::GetFirstVisibleLine () ;
		int nLines = m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () ;
		if ( nLines >= nLineCount )
			nLines = nLineCount ;
		VECTOR_FEATUREHUB_RUN vecRun ; FeatureHubQuery()->ParseRuns ( strChar, &vecRun, m_EdtFnt.m_dwFontColor ) ;
		int nCharIndex = 0 ;
		for ( int i = nFirst; i < nFirst + nLines; i++ )
		{
			char strSelChar[256] = "" ;
			int nLineIndex = CMyEdit::LineIndex ( i ) ;
			strcpy ( strShowChar, strChar + nLineIndex ) ;
			int nNextIndex = CMyEdit::LineIndex ( i + 1 ) ;
			if ( nNextIndex != -1 )
				strShowChar [ nNextIndex - nLineIndex ] = '\0' ;
			if ( m_EdtPar.m_bMultiLine == 1 )
			{
				ShowEmotionText ( m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x,
					m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + nLineOffset,
					m_EdtFnt.m_dwFontColor,
					strShowChar, NULL, 18, 16, NULL, 12, 1 ) ;
			}
			else if ( m_EdtPar.m_bMultiLine == 2 )
			{
				ShowColorRuns ( &vecRun, strShowChar, m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x, m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + nLineOffset, nCharIndex ) ;
				nCharIndex += strlen ( strShowChar ) ;
			}

			if ( nSelEnd != nSelStart )
			{
				if (  nSelEnd > nLineIndex && ( nSelStart < nNextIndex || nNextIndex == -1 ) )
				{
					int nStart = ( nSelStart > nLineIndex ) ? nSelStart - nLineIndex : 0 ;
					strcpy ( strSelChar, strShowChar + nStart ) ;
					int nEnd = ( nSelEnd > nNextIndex ) ? 0 : nSelEnd - nLineIndex - nStart ;
					if ( nNextIndex == -1 )
						nEnd = nSelEnd - nLineIndex - nStart ;
					if ( 0 != nEnd )
						strSelChar [nEnd] = '\0' ;
					int nPosX = CMyEdit::PosFromChar ( nStart + nLineIndex ).x ;
					int nLen = strlen ( strSelChar ) ;
					if ( strSelChar[nLen - 1] == '\n' )
						nLen -= 2 ;
					int nX = m_EdtPar.m_Pnt.x + m_EdtFnt.m_OffsetPoint.x + nPosX ;
					int nY = m_EdtPar.m_Pnt.y + m_EdtFnt.m_OffsetPoint.y + nLineOffset ;
					CMyBitmap::ShowBlock ( nX,
						nY,
						nX + CMyBitmap::GetFontSize () / 2 * nLen,
						nY + CMyBitmap::GetFontSize () + 2,
						0xffffffff ) ;
					ShowEmotionText ( nX, nY, 0, strSelChar, NULL, 18, 16, NULL, 12, 1 ) ;
				}
			}
			nLineOffset += CMyBitmap::GetFontSize() ;
		}
		if ( ::timeGetTime() / 500 % 2 == 0 && this->GetFocus() == this )
		{
			int nFontSize = CMyBitmap::GetFontSize () ;
			int nLine = CMyEdit::LineFromChar ( nSelStart ) ;
			if ( nLine >= nFirst
				 && nLine <= nFirst + m_EdtPar.m_nHeight / CMyBitmap::GetFontSize () )
			{
				int nColumn = nSelStart - CMyEdit::LineIndex ( nLine ) ;
				int nCaretX = nColumn * ( nFontSize / 2 ) ;
				int nCaretY = ( nLine - nFirst + 1 ) * nFontSize ;
				CMyBitmap::ShowBlock ( m_EdtPar.m_Pnt.x + nCaretX + 2,
					m_EdtPar.m_Pnt.y + nCaretY - nFontSize + 4,
					m_EdtPar.m_Pnt.x + nCaretX + 4,
					m_EdtPar.m_Pnt.y + nCaretY + 2,
					0xffffffff ) ;
			}
		}
	}
}

void CMyEdit::OnKillFocus(CWnd* pNewWnd)
{
	CEdit::OnKillFocus(pNewWnd);
}

void CMyEdit::OnSetFocus(CWnd* pOldWnd)
{
	CEdit::OnSetFocus(pOldWnd);
}

BOOL CMyEdit::IsHalfChar(char* pszString, int nIndex)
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

void CMyEdit::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( !m_EdtPar.m_bNumber )
		CEdit::OnRButtonDown(nFlags, point);
}

void CMyEdit::OnMove(int x, int y)
{
	CEdit::OnMove ( x, y ) ;
	m_EdtPar.m_IntPnt.x = x ;
	m_EdtPar.m_IntPnt.y = y ;
}

LRESULT CMyEdit::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_KEYDOWN:
		{
			int nSelStart = 0, nSelEnd = 0 ;
			CMyEdit::GetSel ( nSelStart, nSelEnd ) ;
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
			cf.ptCurrentPos.y = pntCaret.y ;
			cf.rcArea.left = pntCaret.x ;
			cf.rcArea.top = pntCaret.y ;
			cf.rcArea.right = pntCaret.x + 300 ;
			cf.rcArea.bottom = 100 ;
			::ImmSetCompositionWindow ( hImc, &cf ) ;
			if ( wParam == VK_LEFT || wParam == VK_UP || wParam == VK_RIGHT || wParam == VK_DOWN )
				CMyEdit::UpdateSlider () ;
		}
		break ;
	case WM_VSCROLL:
		if ( wParam == 100 )
		{
			int nValue = m_EdtPar.m_pSlider->GetSliderValue () ;
			CMyEdit::LineScroll ( nValue - CMyEdit::GetFirstVisibleLine () ) ;
		}
		else if ( wParam != 102 )
		{
			if ( m_EdtPar.m_pSlider != NULL )
				m_EdtPar.m_pSlider->SetSliderValue ( CMyEdit::GetFirstVisibleLine (), true ) ;
		}
		break ;
	case WM_MYEDIT_SETRECT:
		{
			CRect rect ;
			::GetClientRect ( m_EditRect.m_hWnd, &rect ) ;
			::SendMessage ( m_hWnd, EM_SETRECT, 0, ( LPARAM )&rect ) ;
		}
		break ;
	}
	return CEdit::WindowProc(message, wParam, lParam);
}

BYTE CMyEdit::IsClearOnInput()
{
	return m_bClearOnInput ;
}
