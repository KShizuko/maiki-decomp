#include "stdafx.h"
#include "myshell.h"
#include "DlgBoothTarget.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BOOTHTARGET_ROWS		= 10 ;
const int	BOOTHTARGET_ROW_HEIGHT	= 32 ;

static DWORD s_dwBoothTargetClick = 0 ;

CDlgBoothTarget::CDlgBoothTarget(CWnd* pParent )
	: CMyDialog(CDlgBoothTarget::IDD, pParent)
{
	m_nPage = 0 ;
	m_dwData12C = 0 ;
	m_bPressed = FALSE ;
}


void CDlgBoothTarget::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1115, m_BtnNext);
	DDX_Control(pDX, 1463, m_BtnPrev);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2400, m_ImgList);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgBoothTarget, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1463, OnBtnPrev)
	ON_BN_CLICKED(1115, OnBtnNext)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_CAPTURECHANGED()
END_MESSAGE_MAP()

LRESULT CDlgBoothTarget::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_nPage = 0 ;
		this->Refresh () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgBoothTarget::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 2 ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CPoint pt ( rect.left, rect.top ) ;
	::ScreenToClient ( CDlgBoothTarget::GetParent ()->GetSafeHwnd (), &pt ) ;
	pt.y += g_objHero.GetData5F48 () ;
	MoveWindow ( pt.x, pt.y, rect.right - rect.left, rect.bottom - rect.top, true ) ;
	CRect rcDlg;
	CMyDialog::GetDlgRect(rcDlg);

	m_StaTitle.Init(rcDlg.left, rcDlg.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(143485));
	m_BtnHelp.Init(rcDlg.left, rcDlg.top, "PublicBtnHelp");
	m_BtnClose.Init(rcDlg.left, rcDlg.top, "PublicBtnClose");
	m_BtnNext.Init(rcDlg.left, rcDlg.top, "CoatPageR");
	m_BtnPrev.Init(rcDlg.left, rcDlg.top, "CoatPageL");

	m_strBg = "BoothBG";
	m_ImgList.Init(rcDlg.left, rcDlg.top, NULL, 2, -1, "NULL");
	return TRUE;
}

BOOL CDlgBoothTarget::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		this->ShowList () ;
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgBoothTarget::Refresh()
{
	USHORT usAmount = ( USHORT ) FeatureHubQuery ()->GetEntry08Amount () ;
	if ( usAmount )
		m_nLastPage = ( usAmount - 1 ) / BOOTHTARGET_ROWS ;
	else
		m_nLastPage = 0 ;
	if ( m_nPage > m_nLastPage )
		m_nPage = m_nLastPage ;
	m_setTarget.erase ( m_setTarget.begin (), m_setTarget.end () ) ;
	for ( int i = m_nPage * BOOTHTARGET_ROWS ; i < usAmount && i < ( m_nPage + 1 ) * BOOTHTARGET_ROWS ; i++ )
	{
		FEATUREHUB_ENTRY08* pEntry = FeatureHubQuery ()->GetEntry08ByIndex ( i ) ;
		if ( pEntry )
		{
			const MarketTargetInfo* pInfo = RoleDataQueryEx ()->GetMarketTarget ( pEntry->id ) ;
			if ( pInfo )
			{
				BOOTH_TARGET target ;
				target.pEntry = pEntry ;
				target.pInfo = pInfo ;
				m_setTarget.push_back ( target ) ;
			}
		}
	}
}

void CDlgBoothTarget::OnBtnPrev()
{
	if ( --m_nPage < 0 )
		m_nPage = m_nLastPage ;
	this->Refresh () ;
}

void CDlgBoothTarget::OnBtnNext()
{
	if ( ++m_nPage > m_nLastPage )
		m_nPage = 0 ;
	this->Refresh () ;
}

void CDlgBoothTarget::ShowList()
{
	CRect rect ;
	::GetWindowRect ( m_ImgList.m_hWnd, rect ) ;
	CDlgBoothTarget::ScreenToClient ( rect ) ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni )
		pShowAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top - 32 ) ;

	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	CRect rcRow ( rect.left, rect.top, rect.left + ( rect.right - rect.left ), rect.top + BOOTHTARGET_ROW_HEIGHT ) ;
	CRect rcFirst = rcRow ;
	for ( int i = 0 ; i < BOOTHTARGET_ROWS ; i++ )
	{
		int nFrame = 0 ;
		if ( ::PtInRect ( rcRow, pt ) && i < BOOTHTARGET_ROWS )
		{
			nFrame = 1 ;
			if ( m_bPressed )
				nFrame = 2 ;
		}
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Booth_target", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( nFrame, m_Pnt.x + rcRow.left, m_Pnt.y + rcRow.top ) ;
		::OffsetRect ( rcRow, 0, BOOTHTARGET_ROW_HEIGHT ) ;
	}

	rcRow = rcFirst ;
	for ( UINT j = 0 ; j < m_setTarget.size () ; j++ )
	{
		BOOTH_TARGET& target = m_setTarget[j] ;
		BOOL bFlag = target.pEntry->bData8 ;
		char szText[256] = "" ;
		int nStrId = 143486 ;
		switch ( target.pEntry->dwData4 )
		{
		case 1:
			nStrId = bFlag ? 143483 : 143486 ;
			break ;
		case 2:
			nStrId = 143487 ;
			break ;
		case 3:
			if ( bFlag )
				nStrId = ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 ) ? 143483 : 143488 ;
			else
				nStrId = 143488 ;
			break ;
		}
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszName = target.pInfo->strName.c_str () ;
		sprintf ( szText, "%s%s", pszName, pDataSet->GetStr ( nStrId ) ) ;
		CMyBitmap::ShowString ( m_Pnt.x + rcRow.left + 35, m_Pnt.y + rcRow.top + 10, 0xFFFFFF, szText ) ;
		if ( m_bPressed && ::PtInRect ( rcRow, pt ) && ::TimeGet () - s_dwBoothTargetClick > 500 )
		{
			m_nPosX = target.pInfo->nPosX ;
			m_nPosY = target.pInfo->nPosY ;
			m_strName = target.pInfo->strName ;
			CDlgBoothTarget::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x14C, 1 ) ;
			s_dwBoothTargetClick = ::TimeGet () ;
		}
		::OffsetRect ( rcRow, 0, BOOTHTARGET_ROW_HEIGHT ) ;
	}
}

void CDlgBoothTarget::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgBoothTarget::OnLButtonDown(UINT nFlags, CPoint point)
{
	CDlgBoothTarget::SetCapture () ;
	m_bPressed = TRUE ;
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgBoothTarget::OnLButtonUp(UINT nFlags, CPoint point)
{
	m_bPressed = FALSE ;
	::ReleaseCapture () ;
	CMyDialog::OnLButtonUp ( nFlags, point ) ;
}

void CDlgBoothTarget::OnCaptureChanged(CWnd* pWnd)
{
	m_bPressed = FALSE ;
	CMyDialog::OnCaptureChanged ( pWnd ) ;
}
