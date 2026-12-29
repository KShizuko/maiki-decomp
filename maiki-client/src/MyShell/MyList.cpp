#include "stdafx.h"
#include "MyShell.h"
#include "MyList.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "MySlider.h"

#define		MY_LISTBOX	0
#define		MY_COMBOBOX 1

const int _MAX_LINE = 4;
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	LST_DEL_LISTITEM	= 0x9C ;

CMyList::CMyList()
{
	m_LstFnt.m_dwFontColor = 0x000000 ;
	m_LstPar.m_OffsetPoint= CPoint ( 0, 0 ) ;
	m_LstPar.m_bVShow = false ;
	m_LstPar.m_btListCount = 0 ;
	m_LstPar.m_nLastClkIndex = -1 ;
	m_LstPar.m_ParentCob = NULL ;
	m_bShowBack = false;
	m_LstPar.m_nLine = 1;
	for ( int i = 0; i < 64; i++ )
	{
		m_LstPar.m_strListID[i] = 0 ;
		m_LstPar.m_nListRealIndex[i] = -1 ;
		m_LstPar.m_bIsFlash[i] = FALSE;
		m_LstPar.m_dwShowTime[i] = 0;
	}
	m_LstPar.m_bLButtonDown = FALSE ;
	m_pSlider = NULL ;
	m_nColumn[0] = 0 ;
	m_nColumn[1] = 0x0A ;
	m_nColumn[2] = 0x14 ;
	m_nColumn[3] = 0x1E ;
	strcpy ( m_LstPar.m_strSelAni, "HotkeySetSelect" ) ;
	m_bShowFocus = false ;
}

void CMyList::SetSelAni(const char* pszAni)
{
	if ( pszAni )
		strcpy ( m_LstPar.m_strSelAni, pszAni ) ;
}

void CMyList::SetShowFocus(bool bFlag)
{
	m_bShowFocus = bFlag ;
}

BYTE CMyList::GetTopLine()
{
	return ( BYTE ) m_LstPar.m_nTopIndex ;
}

BYTE CMyList::GetShowLineNum()
{
	return m_LstPar.m_btShowLineNum ;
}

CPoint CMyList::GetListPoint()
{
	return m_LstPar.m_ListPoint ;
}

CPoint CMyList::GetIntPoint()
{
	return m_LstPar.m_IntPoint ;
}

int CMyList::GetCurIndex()
{
	return m_LstPar.m_nCurIndex ;
}

void CMyList::SetLastClkIndex(int nIndex)
{
	m_LstPar.m_nLastClkIndex = nIndex ;
}

CMyList::~CMyList()
{
}


BEGIN_MESSAGE_MAP(CMyList, CListBox)
	ON_WM_VSCROLL()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_CTLCOLOR()
	ON_WM_RBUTTONDOWN()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyList::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "List=[%s]", m_LstPar.m_strListID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_LstPar.m_ListPoint.x = m_LstPar.m_IntPoint.x + x ;
	m_LstPar.m_ListPoint.y = m_LstPar.m_IntPoint.y + y ;

	if ( m_LstPar.m_strListID [0] != 0 && strcmp ( m_LstPar.m_strListID, "NULL" ) != 0 )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
													  m_LstPar.m_strListID,
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
							  m_LstPar.m_ListPoint.x + m_LstPar.m_OffsetPoint.x,
							  m_LstPar.m_ListPoint.y + m_LstPar.m_OffsetPoint.y) ;
	}
	else if (m_bShowBack)
	{
		CMyBitmap::ShowBlock(m_LstPar.m_ListPoint.x + m_LstPar.m_OffsetPoint.x,
							m_LstPar.m_ListPoint.y + m_LstPar.m_OffsetPoint.y,
							m_LstPar.m_ListPoint.x + m_LstPar.m_nWidth,
							m_LstPar.m_ListPoint.y + m_LstPar.m_nHeight,
							0xff000000);
	}
	if ( m_LstPar.m_btListCount  > 0 )
	{
		ShowSel() ;
		ShowChar () ;
	}
	if ( m_LstPar.m_bVShow )
	{
		if ( m_LstScr.m_ScrUpBtn.GetScrBtnType () != MYSCROLL_PAGEUP || this->GetCurPage () > 1 )
			m_LstScr.m_ScrUpBtn.Show ( m_LstPar.m_ListPoint.x,
									   m_LstPar.m_ListPoint.y ) ;
		if ( m_LstScr.m_ScrDoBtn.GetScrBtnType () != MYSCROLL_PAGEDOWN || this->GetCurPage () < this->GetPageAmount () )
			m_LstScr.m_ScrDoBtn.Show ( m_LstPar.m_ListPoint.x,
									   m_LstPar.m_ListPoint.y ) ;
	}
}

void CMyList::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

void CMyList::ShowSel()
{
	m_LstPar.m_nTopIndex = CMyList::GetTopIndex () ;
	m_LstPar.m_nCurIndex = CMyList::GetCurSel () ;
	if ( m_LstPar.m_nCurIndex >= m_LstPar.m_nTopIndex
		 && m_LstPar.m_nCurIndex < m_LstPar.m_nTopIndex + m_LstPar.m_btListLineNum )
	{
		CMyList::GetItemRect ( m_LstPar.m_nCurIndex, m_LstPar.m_SelRect ) ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, m_LstPar.m_strSelAni, EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
		{
			CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
			if ( pFrame != NULL )
			{
				int nFrameWidth = pFrame->GetWidth () ;
				if ( nFrameWidth > m_LstPar.m_SelRect.right - m_LstPar.m_SelRect.left )
					pAni->Show ( 0, m_LstPar.m_ListPoint.x, m_LstPar.m_ListPoint.y + m_LstPar.m_SelRect.top ) ;
				else
					pAni->Show ( 0, m_LstPar.m_ListPoint.x - ( m_LstPar.m_SelRect.left - m_LstPar.m_SelRect.right + nFrameWidth ) / 2,
								 m_LstPar.m_ListPoint.y + m_LstPar.m_SelRect.top ) ;
			}
		}
	}
	if ( m_bShowFocus )
	{
		CPoint MousePnt ;
		GetCursorPos ( &MousePnt ) ;
		BOOL bOutside = true ;
		int nIndex = CMyList::ItemFromPoint ( MousePnt, bOutside ) ;
		CRect rect ;
		CMyList::GetItemRect ( nIndex, rect ) ;
		rect.OffsetRect ( m_LstPar.m_ListPoint.x, m_LstPar.m_ListPoint.y ) ;
		if ( rect.PtInRect ( MousePnt ) )
		{
			CRect rectItem ;
			CMyList::GetItemRect ( nIndex, rectItem ) ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, m_LstPar.m_strSelAni, EXIGENCE_IMMEDIATE ) ;
			if ( pAni != NULL )
			{
				CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					int nFrameWidth = pFrame->GetWidth () ;
					if ( nFrameWidth > rectItem.right - rectItem.left )
						pAni->Show ( 0, m_LstPar.m_ListPoint.x, m_LstPar.m_ListPoint.y + rectItem.top ) ;
					else
						pAni->Show ( 0, m_LstPar.m_ListPoint.x - ( rectItem.left - rectItem.right + nFrameWidth ) / 2,
									 m_LstPar.m_ListPoint.y + rectItem.top ) ;
				}
			}
		}
	}
}

void CMyList::ShowChar()
{
	char strChar [1024] ;
	int i ;
	for ( i = m_LstPar.m_nTopIndex;
		  i< m_LstPar.m_nTopIndex + m_LstPar.m_btShowLineNum;
		  i++ )
	{
		CMyList::GetText ( i, strChar ) ;
		CMyList::GetItemRect ( i, m_LstPar.m_ItemRect ) ;
		strChar [m_LstFnt.m_btCharNum] = 0 ;
		if ( m_LstPar.m_btType == COMPLEX_LIST )
		{
			if (m_LstPar.m_bIsFlash[i] == TRUE)
			{
				DWORD colorString;
				DWORD dwTime = ::TimeGet();
				if (m_LstPar.m_dwShowTime[i] == 0)
				{
					m_LstPar.m_dwShowTime[i] = dwTime;
				}
				else if (dwTime - m_LstPar.m_dwShowTime[i] <= 500
					&& dwTime - m_LstPar.m_dwShowTime[i] > 0)
				{
					colorString = 0xff0000;
				}
				else if (dwTime - m_LstPar.m_dwShowTime[i] > 500
					&& dwTime - m_LstPar.m_dwShowTime[i] <= 1000)
				{
					colorString = 0xffffff;
					m_LstPar.m_dwShowTime[i] = 0;
				}
				else if (dwTime - m_LstPar.m_dwShowTime[i] > 1000)
					m_LstPar.m_dwShowTime[i] = 0;
				CMyList::ShowMLine( m_LstPar.m_ListPoint.x,
					m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
					colorString,
					strChar ) ;
			}
			else
			{
				if ( m_LstPar.m_nListRealIndex [i] == 1 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xffffff,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == -1 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xff0000,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 2 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xffff00,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 3 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0x00ff00,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 4 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xc69608,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 5 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xfe5968,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 6 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0x7d7dfe,
											strChar ) ;
				else if ( m_LstPar.m_nListRealIndex [i] == 7 )
					CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
											m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
											0xffa304,
											strChar ) ;
			}
		}
		else
			CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
									m_LstPar.m_ListPoint.y + m_LstPar.m_ItemRect.top,
									m_LstFnt.m_dwFontColor,
									strChar ) ;
	}
	if ( m_LstPar.m_nCurIndex >= m_LstPar.m_nTopIndex && m_LstPar.m_nCurIndex < i )
	{
		CMyList::GetText ( m_LstPar.m_nCurIndex, strChar ) ;
		strChar [m_LstFnt.m_btCharNum] = 0 ;
		CMyList::ShowMLine ( m_LstPar.m_ListPoint.x,
			                    m_LstPar.m_ListPoint.y + m_LstPar.m_SelRect.top,
								0xffffff,
								strChar ) ;
	}
}

void CMyList::ShowVScroll()
{
}


void CMyList::SetFontColor(DWORD dwColor)
{
	m_LstFnt.m_dwFontColor = dwColor ;
}

BYTE CMyList::GetPageAmount()
{
	BYTE btPage = m_LstPar.m_btListCount / m_LstPar.m_btListLineNum ;
	if ( m_LstPar.m_btListCount % m_LstPar.m_btListLineNum )
		btPage++ ;
	if ( btPage > 0 )
		return btPage ;
	return 1 ;
}

BYTE CMyList::GetCurPage()
{
	BYTE btPage = m_LstPar.m_nTopIndex / m_LstPar.m_btListLineNum + 1 ;
	if ( m_LstPar.m_nTopIndex % m_LstPar.m_btListLineNum )
		btPage++ ;
	if ( btPage < this->GetPageAmount () )
		return btPage ;
	return this->GetPageAmount () ;
}



void CMyList::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CListBox::OnVScroll(nSBCode, nPos, pScrollBar);
}

BOOL CMyList::Init(int xPos, int yPos, char *ListID, BYTE btType, BYTE btUpType, BYTE btDownType, CMySlider* pSlider, DWORD dwData)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	CRect rect;
	CRgn rgn ;
	CMyList::GetWindowRect ( rect ) ;
	m_LstPar.m_IntPoint.x = rect.left - xPos ;
	m_LstPar.m_IntPoint.y = rect.top - yPos ;
	m_LstPar.m_nHeight = rect.bottom - rect.top ;
	m_LstPar.m_nWidth = rect.right - rect.left ;
	m_LstFnt.m_btFontHeight = CMyBitmap::GetFontSize () + 4 ;
	m_LstFnt.m_btCharNum = m_LstPar.m_nWidth / ( CMyBitmap::GetFontSize () / 2 ) ;
	m_LstPar.m_btListLineNum = ( m_LstPar.m_nHeight ) / m_LstFnt.m_btFontHeight ;
	m_LstPar.m_btType = btType ;
	m_LstPar.m_dwInitData = dwData ;

	if ( ListID )
	{
		strcpy ( m_LstPar.m_strListID, ListID ) ;
	}

	rgn.CreateRectRgn ( 0, 0, m_LstPar.m_nWidth - 17, m_LstPar.m_nHeight  ) ;
	CMyList::SetWindowRgn ( rgn, true ) ;

	m_LstScr.m_ScrUpRect = CRect ( m_LstPar.m_IntPoint.x + m_LstPar.m_nWidth - 16,
								   m_LstPar.m_IntPoint.y,
								   m_LstPar.m_IntPoint.x + m_LstPar.m_nWidth,
								   m_LstPar.m_IntPoint.y + 16 ) ;
	m_LstScr.m_ScrDoRect = CRect ( m_LstPar.m_IntPoint.x + m_LstPar.m_nWidth - 16,
								   m_LstPar.m_IntPoint.y + m_LstPar.m_nHeight - 19,
								   m_LstPar.m_IntPoint.x + m_LstPar.m_nWidth,
								   m_LstPar.m_IntPoint.y + m_LstPar.m_nHeight - 3) ;

	m_LstScr.m_ScrUpBtn.Create ( "",
								 WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_OWNERDRAW,
								 m_LstScr.m_ScrUpRect,
								 CMyList::GetParent (),
								 1 );
	m_LstScr.m_ScrUpBtn.Init( this, btUpType, rect.left, rect.top ) ;
	m_LstScr.m_ScrDoBtn.Create ( "",
								 WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON|BS_OWNERDRAW,
								 m_LstScr.m_ScrDoRect,
								 CMyList::GetParent (),
								 2 );
	m_LstScr.m_ScrDoBtn.Init( this, btDownType, rect.left, rect.top ) ;
	m_LstScr.m_ScrUpBtn.Load ( "PublicBtnPageU" ) ;
	m_LstScr.m_ScrDoBtn.Load ( "PublicBtnPageD" ) ;

	m_pSlider = pSlider ;
	if ( pSlider )
	{
		m_pSlider->SetMaxValue ( 100 ) ;
		m_pSlider->SetSliderValue ( 0, TRUE ) ;
	}

	return true ;
}

void CMyList::SetOffset(CPoint XandY)
{
	m_LstPar.m_OffsetPoint.x = XandY.x ;
	m_LstPar.m_OffsetPoint.y = XandY.y ;
}

LRESULT CMyList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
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
	case WM_VSCROLL:
		if ( wParam == 0x65 || wParam == 0x64 || wParam == 0x66 )
		{
			if ( m_pSlider )
			{
				int nValue = m_pSlider->GetSliderValue () ;
				int nMax = m_pSlider->GetMaxValue () ;
				int nTop = 0 ;
				int nCount = ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) ;
				if ( nCount != m_LstPar.m_btShowLineNum )
					nTop = ( int ) ( ( double ) nValue / nMax * ( ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) - m_LstPar.m_btShowLineNum ) ) ;
				::SendMessage ( m_hWnd, LB_SETTOPINDEX, nTop, 0 ) ;
			}
		}
		else
			this->UpdateSlider () ;
		break ;
	case LB_ADDSTRING:
	case LB_INSERTSTRING:
	case LB_DELETESTRING:
	case LB_RESETCONTENT:
		{
			LRESULT result = CListBox::WindowProc ( message, wParam, lParam ) ;
			SetParameter() ;
			return result ;
		}
	case WM_MOUSEMOVE:
		if ( m_LstPar.m_bLButtonDown )
			this->UpdateSlider () ;
		break ;
	case WM_MOUSEWHEEL:
		if ( m_pSlider )
			this->UpdateSlider () ;
		break ;
	default:
		break ;
	}
	return CListBox::WindowProc(message, wParam, lParam);
}

void CMyList::SetParameter()
{
	m_LstPar.m_nLastClkIndex = -1 ;
	m_LstPar.m_btListCount = CMyList::GetCount () ;
	if ( m_LstPar.m_btListLineNum >= m_LstPar.m_btListCount )
	{
		m_LstPar.m_btShowLineNum = m_LstPar.m_btListCount ;
		m_LstPar.m_bVShow = false;
	}
	else
	{
		m_LstPar.m_btShowLineNum = m_LstPar.m_btListLineNum ;
		m_LstPar.m_bVShow = true ;
	}
}

void CMyList::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	if ( m_LstPar.m_btType == SIMPLE_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
			m_LstPar.m_ParentCob->PostMessage ( CB_GETITEMDATA,
												true,
												nCurIndex ) ;
	}
	else if ( m_LstPar.m_btType == COMPLEX_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
			if ( m_LstPar.m_nListRealIndex[nCurIndex] != -1 )
				m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
													1,
													nCurIndex ) ;
			else
				m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
													2,
													nCurIndex ) ;

	}
	CListBox::OnLButtonDblClk(nFlags, point);
}

void CMyList::OnLButtonDown(UINT nFlags, CPoint point)
{
	RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, GetDlgCtrlID (), "Sound" ), 0, 0, 0, 0, 100 ) ;
	CListBox::OnLButtonDown ( nFlags, point) ;
	if ( m_LstPar.m_btType == SIMPLE_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
			m_LstPar.m_ParentCob->PostMessage ( CB_GETITEMDATA,
												NULL,
												nCurIndex ) ;
	}
	else if ( m_LstPar.m_btType == COMPLEX_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
		{
			if ( m_LstPar.m_nLastClkIndex != nCurIndex )
			{
				if ( m_LstPar.m_nListRealIndex[nCurIndex] != -1 )
				{
					m_LstPar.m_nLastClkIndex = nCurIndex ;
					m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
														0,
														nCurIndex ) ;
				}
				else
				{
					m_LstPar.m_nLastClkIndex = nCurIndex ;
					m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
														-1,
														nCurIndex ) ;
				}
			}
			else
			{
				static int bDouble = false ;
				if ( bDouble )
				{
					if ( m_LstPar.m_nListRealIndex[nCurIndex] != -1 )
					{
						m_LstPar.m_nLastClkIndex = nCurIndex ;
						m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
															0,
															nCurIndex ) ;
					}
					else
					{
						m_LstPar.m_nLastClkIndex = nCurIndex ;
						m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
															-1,
															nCurIndex ) ;
					}
				}
				else
				{
					m_LstPar.m_nLastClkIndex = nCurIndex ;
					m_LstPar.m_ParentCob->PostMessage ( LB_SETSEL,
														-1,
														-1 ) ;
				}
				bDouble = !bDouble ;
			}
		}
	}
	CMyList::GetParent ()->PostMessage ( WM_LBUTTONDOWN, 0, 0 ) ;
	m_LstPar.m_bLButtonDown = TRUE ;
	SetCapture () ;
}

void CMyList::OnLButtonUp(UINT nFlags, CPoint point)
{
	CListBox::OnLButtonUp ( nFlags, point ) ;
	m_LstPar.m_bLButtonDown = FALSE ;
	::ReleaseCapture () ;
}

void CMyList::SetParentCob(CWnd *ParentCob)
{
	m_LstPar.m_ParentCob = ParentCob ;
}

void CMyList::SetListRealIndex(int nIndex, int nRealIndex)
{
	if ( nIndex < 64 )
		m_LstPar.m_nListRealIndex [nIndex] = nRealIndex ;
}

int CMyList::GetListRealIndex(int nIndex)
{
	if ( nIndex < 64 )
		return m_LstPar.m_nListRealIndex [nIndex] ;
	return -1 ;
}



HBRUSH CMyList::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	pDC->SetBkMode(TRANSPARENT);
	return g_StockBrush;
}

void CMyList::SetShowBack(bool bFlag)
{
	m_bShowBack = bFlag;
}

void CMyList::SetItemFlash(int nIndex,BOOL bFlag)
{
	if ( m_LstPar.m_btListCount > nIndex )
		m_LstPar.m_bIsFlash[nIndex] = bFlag;
}

void CMyList::SetListLine(int nLine)
{
	if (nLine >= 1 && nLine <= _MAX_LINE)
		m_LstPar.m_nLine = nLine;
	else
		m_LstPar.m_nLine = 1;
}

void CMyList::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( m_LstPar.m_btType == SIMPLE_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
			m_LstPar.m_ParentCob->PostMessage ( WM_MY_MESSAGE,
												LST_DEL_LISTITEM,
												nCurIndex ) ;
	}
	else if ( m_LstPar.m_btType == COMPLEX_LIST )
	{
		int nCurIndex = CMyList::GetCurSel () ;
		if ( nCurIndex != -1 && m_LstPar.m_ParentCob != NULL )
			if ( m_LstPar.m_nListRealIndex[nCurIndex] != -1 )
				m_LstPar.m_ParentCob->PostMessage ( WM_MY_MESSAGE,
				LST_DEL_LISTITEM,
				nCurIndex ) ;
			else
				m_LstPar.m_ParentCob->PostMessage ( WM_MY_MESSAGE,
				LST_DEL_LISTITEM,
				nCurIndex ) ;

	}
	CListBox::OnRButtonDown(nFlags, point);
}

void CMyList::ShowMLine(int x , int y, DWORD dwColor, char* szText)
{
	if(szText && strlen(szText) > 0)
	{
		char szLine[_MAX_LINE][20];
		switch(m_LstPar.m_nLine)
		{
		case 1:
			CMyBitmap::ShowString(x, y, dwColor,szText);
			break;
		case 2:
			{
				int nResult = sscanf(szText, "%s %s", szLine[0], szLine[1]);
				if (nResult != 2)
					return;

				CMyBitmap::ShowString(x, y, dwColor,szLine[0]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[1], y, dwColor, szLine[1]);
			}
			break;
		case 3:
			{
				int nResult = sscanf(szText, "%s %s %s", szLine[0], szLine[1] ,szLine[2]);
				if (nResult != 3)
					return;

				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[0], y, dwColor,szLine[0]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[1], y, dwColor, szLine[1]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[2], y, dwColor, szLine[2]);
			}
			break;
		case 4:
			{
				int nResult = sscanf(szText, "%s %s %s %s", szLine[0], szLine[1] ,szLine[2] , szLine[3]);
				if (nResult != 4)
					return;

				CMyBitmap::ShowString(x, y, dwColor,szLine[0]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[1], y, dwColor, szLine[1]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[2], y, dwColor, szLine[2]);
				CMyBitmap::ShowString(x + CMyBitmap::GetFontSize()*m_nColumn[3], y, dwColor, szLine[3]);
			}
			break;
		default:
			break;
		}
	}
}

void CMyList::OnMove(int x, int y)
{
	CListBox::OnMove ( x, y ) ;
	m_LstPar.m_IntPoint.x = x ;
	m_LstPar.m_IntPoint.y = y ;
}

void CMyList::SetColumn(int nCol0, int nCol1, int nCol2, int nCol3)
{
	m_nColumn[0] = nCol0 ;
	m_nColumn[1] = nCol1 ;
	m_nColumn[2] = nCol2 ;
	m_nColumn[3] = nCol3 ;
}

void CMyList::UpdateSlider()
{
	if ( m_pSlider )
	{
		int nTop = ( int ) ::SendMessage ( m_hWnd, LB_GETTOPINDEX, 0, 0 ) ;
		int nCount = ( int ) ::SendMessage ( m_hWnd, LB_GETCOUNT, 0, 0 ) ;
		int nMax = m_pSlider->GetMaxValue () ;
		double dRate = 0.0f ;
		if ( nCount != m_LstPar.m_btShowLineNum )
			dRate = ( double ) nTop / ( nCount - m_LstPar.m_btShowLineNum ) ;
		int nValue = ( int ) ( nMax * dRate ) ;
		if ( m_pSlider->GetSliderValue () != nValue )
			m_pSlider->SetSliderValue ( nValue, FALSE ) ;
	}
}

void CMyList::SetListSize(int nWidth, int nHeight)
{
	CRect rect ;
	::GetWindowRect ( m_hWnd, rect ) ;
	if ( nWidth )
		m_LstPar.m_nWidth = nWidth ;
	else
		m_LstPar.m_nWidth = rect.right - rect.left ;
	if ( nHeight == 0 )
		nHeight = rect.bottom - rect.top ;
	m_LstPar.m_nHeight = nHeight ;
	m_LstFnt.m_btCharNum = m_LstPar.m_nWidth / ( CMyBitmap::GetFontSize () / 2 ) ;
	m_LstPar.m_btListLineNum = ( m_LstPar.m_nHeight ) / m_LstFnt.m_btFontHeight ;
	this->SetParameter () ;
}