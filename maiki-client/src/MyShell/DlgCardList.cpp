#include "stdafx.h"
#include "myshell.h"
#include "DlgCardList.h"
#include "MyShellDlg.h"
#include "DlgCardShow.h"

#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgCardList::CDlgCardList(CWnd* pParent )
	: CMyDialog(CDlgCardList::IDD, pParent)
{
	m_nPage = 0 ;
	m_n1BBC = 0 ;
	m_pStaCard[0] = &m_StaCard1 ;
	m_pStaCard[1] = &m_StaCard2 ;
	m_pStaCard[2] = &m_StaCard3 ;
	m_pStaCard[3] = &m_StaCard4 ;
	m_pStaCard[4] = &m_StaCard5 ;
	m_pStaCard[5] = &m_StaCard6 ;
	m_pStaCard[6] = &m_StaCard7 ;
	m_pStaCard[7] = &m_StaCard8 ;
}


void CDlgCardList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2334, m_StaNumberNew);
	DDX_Control(pDX, 2333, m_StaNumber);
	DDX_Control(pDX, 3237, m_StaText);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 3238, m_StaCard1);
	DDX_Control(pDX, 3239, m_StaCard2);
	DDX_Control(pDX, 3240, m_StaCard3);
	DDX_Control(pDX, 3241, m_StaCard4);
	DDX_Control(pDX, 3242, m_StaCard5);
	DDX_Control(pDX, 3243, m_StaCard6);
	DDX_Control(pDX, 3244, m_StaCard7);
	DDX_Control(pDX, 3245, m_StaCard8);
	DDX_Control(pDX, 3236, m_ImgCard);
	DDX_Control(pDX, 2521, m_BtnPageL);
	DDX_Control(pDX, 2522, m_BtnPageR);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCardList, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2522, OnBtnPageR)
	ON_BN_CLICKED(2521, OnBtnPageL)
END_MESSAGE_MAP()

BOOL CDlgCardList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_ImgCard.Init ( rect.left, rect.top, ( char * )"", 2 ) ;
	m_StaText.Init ( rect.left, rect.top, 2 ) ;
	m_StaText.SetFontName ( 1 ) ;
	m_StaNumber.Init ( rect.left, rect.top ) ;
	m_StaNumber.SetFontColor ( 0xFF0000 ) ;
	m_StaNumberNew.Init ( rect.left, rect.top ) ;
	m_StaNumberNew.SetFontColor ( 0xFF0000 ) ;
	m_StaPage.Init ( rect.left, rect.top ) ;
	for ( int i = 0; i < CARDLIST_ROWS; i++ )
	{
		m_pStaCard[i]->Init ( rect.left, rect.top, 2 ) ;
		m_pStaCard[i]->SetFontName ( 1 ) ;
		m_pStaCard[i]->SetStaticPosType ( 0 ) ;
	}

	m_strBg = "Card_BG";
	return TRUE;
}

BOOL CDlgCardList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgCard.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNumber.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNumberNew.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageR.IsWindowEnabled () )
			m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageL.IsWindowEnabled () )
			m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < CARDLIST_ROWS; i++ )
		{
			if ( m_pStaCard[i]->IsWindowEnabled () )
				m_pStaCard[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		this->ShowSelect () ;
	}
	return true ;
}

void CDlgCardList::ClearPage()
{
	if ( m_bCreated )
	{
		m_BtnPageR.EnableWindow ( false ) ;
		m_BtnPageL.EnableWindow ( false ) ;
		m_StaPage.SetWindowText ( NULL ) ;
		m_ImgCard.EnableWindow ( false ) ;
		m_ImgCard.RemoveImage () ;
		m_StaText.SetWindowText ( NULL ) ;
		m_StaNumber.SetWindowText ( NULL ) ;
		m_StaNumberNew.SetWindowText ( NULL ) ;
		for ( int i = 0; i < CARDLIST_ROWS; i++ )
		{
			m_pStaCard[i]->EnableWindow ( false ) ;
			m_pStaCard[i]->SetWindowText ( NULL ) ;
		}
	}
}

void CDlgCardList::ShowCard()
{
	int i ;
	for ( i = 0; i < CARDLIST_ROWS; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_pStaCard[i]->m_hWnd, rect ) ;
		if ( m_pStaCard[i]->IsWindowEnabled () && m_bCardSel[i] )
			break ;
	}
	if ( i >= CARDLIST_ROWS )
		return ;
	FEATUREHUB_ENTRY328* pEntry = FeatureHubQuery ()->GetEntry328ByIndex ( i + m_nPage * CARDLIST_ROWS ) ;
	CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( pEntry->dwData0 ) ;
	if ( pInfo != NULL && pEntry != NULL )
	{
		m_ImgCard.InsertImage ( ( char * )pInfo->strAni.c_str (), 0, 0, false, 0xFF ) ;
		char szText[512] = "" ;
		if ( pEntry->dwData4 != 0 && pInfo->strName.find ( "%d" ) != std::string::npos )
		{
			char szFormat[512] = "" ;
			sprintf ( szFormat, pInfo->strText.c_str (), pEntry->dwData4 ) ;
			strncpy ( szText, szFormat, 511 ) ;
		}
		else
			strncpy ( szText, pInfo->strText.c_str (), 511 ) ;
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_StaText.SetWindowText ( szText ) ;
		if ( pEntry->dwData4 != 0 )
		{
			char szNumber[256] = "" ;
			sprintf ( szNumber, "%d", CardNumberLow ( pEntry->dwData4 ) ) ;
			m_StaNumber.SetWindowText ( szNumber ) ;
			memset ( szNumber, 0, sizeof ( szNumber ) ) ;
			sprintf ( szNumber, "%d", CardNumberHigh ( pEntry->dwData4 ) ) ;
			m_StaNumberNew.SetWindowText ( szNumber ) ;
			CRect rcCard ;
			::GetWindowRect ( m_ImgCard.m_hWnd, rcCard ) ;
			this->ScreenToClient ( rcCard ) ;
			CRect rcNumber ;
			::GetWindowRect ( m_StaNumber.m_hWnd, rcNumber ) ;
			m_StaNumber.MoveWindow ( pInfo->nPosX + rcCard.left, pInfo->nPosY + rcCard.top,
				rcNumber.right - rcNumber.left, rcNumber.bottom - rcNumber.top, true ) ;
			::GetWindowRect ( m_StaNumberNew.m_hWnd, rcNumber ) ;
			m_StaNumberNew.MoveWindow ( pInfo->nPosX2 + rcCard.left, pInfo->nPosY2 + rcCard.top,
				rcNumber.right - rcNumber.left, rcNumber.bottom - rcNumber.top, true ) ;
		}
	}
}

void CDlgCardList::ShowPage()
{
	this->ClearPage () ;
	int nAmount = FeatureHubQuery ()->GetEntry328Amount () ;
	int nBegin = m_nPage * CARDLIST_ROWS ;
	int nEnd ;
	if ( nAmount - nBegin > CARDLIST_ROWS )
		nEnd = nBegin + CARDLIST_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nBegin; i < nEnd; i++ )
	{
		FEATUREHUB_ENTRY328* pEntry = FeatureHubQuery ()->GetEntry328ByIndex ( i ) ;
		CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( pEntry->dwData0 ) ;
		if ( pInfo != NULL && pEntry != NULL )
		{
			int nRow = i % CARDLIST_ROWS ;
			char szText[256] = "" ;
			if ( pEntry->dwData4 != 0 && pInfo->strName.find ( "%d" ) != std::string::npos )
			{
				char szName[256] = "" ;
				if ( ( pEntry->dwData4 & 0xFFFF0000 ) == 0 )
					sprintf ( szName, pInfo->strName.c_str (), pEntry->dwData4 ) ;
				else
					sprintf ( szName, pInfo->strName.c_str (), CardNumberLow ( pEntry->dwData4 ), CardNumberHigh ( pEntry->dwData4 ) ) ;
				sprintf ( szText, "%d. %s", i + 1, szName ) ;
			}
			else
				sprintf ( szText, "%d. %s", i + 1, pInfo->strName.c_str () ) ;
			CMyShellApp::StringChange ( szText, 0 ) ;
			m_pStaCard[nRow]->SetWindowText ( szText ) ;
			m_pStaCard[nRow]->EnableWindow ( true ) ;
		}
	}
	int nPages = ( nAmount % CARDLIST_ROWS == 0 ) ? nAmount / CARDLIST_ROWS : nAmount / CARDLIST_ROWS + 1 ;
	if ( m_nPage + 1 > 1 )
		m_BtnPageL.EnableWindow ( true ) ;
	if ( m_nPage + 1 < nPages )
		m_BtnPageR.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[128] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
		m_StaPage.SetWindowText ( szPage ) ;
	}
	this->ShowCard () ;
}

void CDlgCardList::OnBtnPageR()
{
	int nAmount = FeatureHubQuery ()->GetEntry328Amount () ;
	int nPages = ( nAmount % CARDLIST_ROWS == 0 ) ? nAmount / CARDLIST_ROWS : nAmount / CARDLIST_ROWS + 1 ;
	if ( m_nPage + 1 < nPages )
	{
		memset ( m_bCardSel, 0, sizeof ( m_bCardSel ) ) ;
		m_nPage++ ;
		this->ShowPage () ;
	}
}

void CDlgCardList::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		memset ( m_bCardSel, 0, sizeof ( m_bCardSel ) ) ;
		m_nPage-- ;
		this->ShowPage () ;
	}
}

LRESULT CDlgCardList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nPage = 0 ;
			memset ( m_bCardSel, 0, sizeof ( m_bCardSel ) ) ;
		}
	}
	else if ( message == WM_LBUTTONDOWN )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < CARDLIST_ROWS; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pStaCard[i]->m_hWnd, rect ) ;
			if ( m_pStaCard[i]->IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				m_StaNumber.SetWindowText ( NULL ) ;
				m_StaNumberNew.SetWindowText ( NULL ) ;
				memset ( m_bCardSel, 0, sizeof ( m_bCardSel ) ) ;
				m_bCardSel[i] = true ;
				FEATUREHUB_ENTRY328* pEntry = FeatureHubQuery ()->GetEntry328ByIndex ( i + m_nPage * CARDLIST_ROWS ) ;
				CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( pEntry->dwData0 ) ;
				if ( pInfo != NULL && pEntry != NULL )
				{
					m_ImgCard.InsertImage ( ( char * )pInfo->strAni.c_str (), 0, 0, false, 0xFF ) ;
					char szText[512] = "" ;
					if ( pEntry->dwData4 != 0 && pInfo->strName.find ( "%d" ) != std::string::npos )
					{
						char szFormat[512] = "" ;
						if ( ( pEntry->dwData4 & 0xFFFF0000 ) == 0 )
							sprintf ( szFormat, pInfo->strText.c_str (), pEntry->dwData4 ) ;
						else
							sprintf ( szFormat, pInfo->strText.c_str (), CardNumberLow ( pEntry->dwData4 ), CardNumberHigh ( pEntry->dwData4 ) ) ;
						strncpy ( szText, szFormat, 511 ) ;
					}
					else
						strncpy ( szText, pInfo->strText.c_str (), 511 ) ;
					CMyShellApp::StringChange ( szText, 0 ) ;
					m_StaText.SetWindowText ( szText ) ;
					if ( pEntry->dwData4 != 0 )
					{
						bool bTwo = ( pEntry->dwData4 & 0xFFFF0000 ) != 0 ;
						char szNumber[256] = "" ;
						sprintf ( szNumber, "%d", bTwo ? CardNumberLow ( pEntry->dwData4 ) : ( int )pEntry->dwData4 ) ;
						m_StaNumber.SetWindowText ( szNumber ) ;
						if ( bTwo )
						{
							memset ( szNumber, 0, sizeof ( szNumber ) ) ;
							sprintf ( szNumber, "%d", CardNumberHigh ( pEntry->dwData4 ) ) ;
							m_StaNumberNew.SetWindowText ( szNumber ) ;
						}
						CRect rcCard ;
						::GetWindowRect ( m_ImgCard.m_hWnd, rcCard ) ;
						this->ScreenToClient ( rcCard ) ;
						CRect rcNumber ;
						::GetWindowRect ( m_StaNumber.m_hWnd, rcNumber ) ;
						m_StaNumber.MoveWindow ( pInfo->nPosX + rcCard.left, pInfo->nPosY + rcCard.top,
							rcNumber.right - rcNumber.left, rcNumber.bottom - rcNumber.top, true ) ;
						if ( bTwo )
						{
							::GetWindowRect ( m_StaNumberNew.m_hWnd, rcNumber ) ;
							m_StaNumberNew.MoveWindow ( pInfo->nPosX2 + rcCard.left, pInfo->nPosY2 + rcCard.top,
								rcNumber.right - rcNumber.left, rcNumber.bottom - rcNumber.top, true ) ;
						}
					}
				}
			}
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCardList::ShowSelect()
{
	for ( int i = 0; i < CARDLIST_ROWS; i++ )
	{
		if ( m_bCardSel[i] && m_pStaCard[i]->IsWindowEnabled () )
		{
			CRect rect ;
			::GetWindowRect ( m_pStaCard[i]->m_hWnd, rect ) ;
			gpDlgShell->ScreenToClient ( rect ) ;
			IAni* pSelectAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HotkeySetSelect", EXIGENCE_IMMEDIATE ) ;
			if ( pSelectAni != NULL )
			{
				CMyBitmap* pBmp = pSelectAni->GetFrame ( 0 ) ;
				if ( pBmp != NULL )
				{
					int nWidth = pBmp->GetWidth () ;
					if ( nWidth > rect.right - rect.left )
						pSelectAni->Show ( 0, rect.left, rect.top ) ;
					else
						pSelectAni->Show ( 0, rect.left - ( nWidth - ( rect.right - rect.left ) ) / 2, rect.top ) ;
				}
			}
		}
	}
}

void CDlgCardList::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgCardList::OnBtnHelp()
{
}
