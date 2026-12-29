#include "stdafx.h"
#include "myshell.h"
#include "DlgBoothAdBar.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "3DGameMap.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	BOOTHAD_ON_SLIDE		= 0x173 ;
const int	BOOTHAD_ON_STATUS		= 0x19A ;
const int	BOOTHAD_ON_PRICE		= 0x212 ;
const int	BOOTHAD_ON_LISTED		= 0x214 ;
const int	BOOTHAD_ON_MYBOOTH		= 0x216 ;
const int	BOOTHAD_ON_28E			= 0x28E ;
const int	BOOTHAD_ON_PICK			= 0x1B ;

CDlgBoothAdBar::CDlgBoothAdBar(CWnd* pParent )
	: CMyDialog(CDlgBoothAdBar::IDD, pParent)
{
	m_nSlide = 0 ;
	m_nHeight = 0 ;
	m_dwQueryTime = 0 ;
	m_bMyBoothEnable = false ;
}


void CDlgBoothAdBar::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2538, m_StaGoto);
	DDX_Control(pDX, 2537, m_BtnMyBooth);
	DDX_Control(pDX, 2536, m_BtnClose);
	DDX_Control(pDX, 2535, m_BtnView);
	DDX_Control(pDX, 2502, m_EdtNum);
	DDX_Control(pDX, 2529, m_StaPrice6);
	DDX_Control(pDX, 2525, m_StaPrice5);
	DDX_Control(pDX, 2521, m_StaPrice4);
	DDX_Control(pDX, 2517, m_StaPrice3);
	DDX_Control(pDX, 2513, m_StaPrice2);
	DDX_Control(pDX, 2509, m_StaPrice1);
	DDX_Control(pDX, 2531, m_StaPage);
	DDX_Control(pDX, 2505, m_StaName);
	DDX_Control(pDX, 2528, m_ImgSign6);
	DDX_Control(pDX, 2524, m_ImgSign5);
	DDX_Control(pDX, 2520, m_ImgSign4);
	DDX_Control(pDX, 2516, m_ImgSign3);
	DDX_Control(pDX, 2512, m_ImgSign2);
	DDX_Control(pDX, 2508, m_ImgSign1);
	DDX_Control(pDX, 2506, m_ImgNum);
	DDX_Control(pDX, 2527, m_ImgItem6);
	DDX_Control(pDX, 2523, m_ImgItem5);
	DDX_Control(pDX, 2519, m_ImgItem4);
	DDX_Control(pDX, 2515, m_ImgItem3);
	DDX_Control(pDX, 2511, m_ImgItem2);
	DDX_Control(pDX, 2507, m_ImgItem1);
	DDX_Control(pDX, 2532, m_BtnPrev);
	DDX_Control(pDX, 2533, m_BtnNext);
	DDX_Control(pDX, 2534, m_BtnNextBooth);
	DDX_Control(pDX, 2530, m_BtnBuy6);
	DDX_Control(pDX, 2526, m_BtnBuy5);
	DDX_Control(pDX, 2522, m_BtnBuy4);
	DDX_Control(pDX, 2518, m_BtnBuy3);
	DDX_Control(pDX, 2514, m_BtnBuy2);
	DDX_Control(pDX, 2510, m_BtnBuy1);
}


BEGIN_MESSAGE_MAP(CDlgBoothAdBar, CMyDialog)
	ON_BN_CLICKED(2534, OnBtnNextBooth)
	ON_BN_CLICKED(2533, OnBtnNextPage)
	ON_BN_CLICKED(2532, OnBtnPrevPage)
	ON_BN_CLICKED(2535, OnBtnView)
	ON_BN_CLICKED(2536, OnBtnClose)
	ON_BN_CLICKED(2537, OnBtnMyBooth)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDlgBoothAdBar::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg(this);

	m_EdtNum.Init(rect.left, rect.top, false, "szsrk", 0, 0xFFFFFF);
	::SendMessage(m_EdtNum.m_hWnd, EM_LIMITTEXT, 2, 0);
	m_EdtNum.SetNumber(true, false);

	m_pBtnBuy[5] = &m_BtnBuy6 ;
	m_pBtnBuy[4] = &m_BtnBuy5 ;
	m_pBtnBuy[3] = &m_BtnBuy4 ;
	m_pBtnBuy[2] = &m_BtnBuy3 ;
	m_pBtnBuy[1] = &m_BtnBuy2 ;
	m_pBtnBuy[0] = &m_BtnBuy1 ;
	m_pImgItem[5] = &m_ImgItem6 ;
	m_pImgItem[4] = &m_ImgItem5 ;
	m_pImgItem[3] = &m_ImgItem4 ;
	m_pImgItem[2] = &m_ImgItem3 ;
	m_pImgItem[1] = &m_ImgItem2 ;
	m_pImgItem[0] = &m_ImgItem1 ;
	m_pImgSign[5] = &m_ImgSign6 ;
	m_pImgSign[4] = &m_ImgSign5 ;
	m_pImgSign[3] = &m_ImgSign4 ;
	m_pImgSign[2] = &m_ImgSign3 ;
	m_pImgSign[1] = &m_ImgSign2 ;
	m_pImgSign[0] = &m_ImgSign1 ;
	m_pStaPrice[5] = &m_StaPrice6 ;
	m_pStaPrice[4] = &m_StaPrice5 ;
	m_pStaPrice[3] = &m_StaPrice4 ;
	m_pStaPrice[2] = &m_StaPrice3 ;
	m_pStaPrice[1] = &m_StaPrice2 ;
	m_pStaPrice[0] = &m_StaPrice1 ;

	for ( int i = 0 ; i < 6 ; i++ )
	{
		m_pImgItem[i]->Init ( rect.left, rect.top, NULL, 8, -1, "PublicSash32" ) ;
		m_pImgItem[i]->SetItemPos ( 0xAD ) ;
		m_pImgSign[i]->Init ( rect.left, rect.top, "PublicBtnMoney01", 2, -1, "NULL" ) ;
		m_pStaPrice[i]->Init ( rect.left, rect.top, 3, NULL, "PublicSashName", 0 ) ;
		m_pBtnBuy[i]->Init ( rect.left, rect.top, "gm", 0, 0, "NULL", 2 ) ;
	}

	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaPage.SetFontColor ( 0 ) ;
	m_StaPage.SetStaticPosType ( 0 ) ;
	m_StaName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.SetFontColor ( 0 ) ;
	m_StaName.SetStaticPosType ( 0 ) ;
	m_StaName.SetFontType ( 3 ) ;
	m_StaName.SetFontName ( 1 ) ;
	m_StaGoto.Init ( rect.left, rect.top, 3 ) ;
	m_StaGoto.SetWindowText ( GameDataSetQuery()->GetStr ( 127260 ) ) ;
	m_StaGoto.SetFontColor ( 0 ) ;
	m_StaGoto.SetStaticPosType ( 0 ) ;

	m_ImgNum.Init ( rect.left, rect.top, "", 2, -1, "NULL" ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "s", 0, 0, "NULL", 2 ) ;
	m_BtnNext.Init ( rect.left, rect.top, "x", 0, 0, "NULL", 2 ) ;
	m_BtnNextBooth.Init ( rect.left, rect.top, "ckxygtw", 0, 0, "NULL", 2 ) ;
	m_BtnView.Init ( rect.left, rect.top, "ck", 0, 0, "NULL", 2 ) ;
	m_BtnMyBooth.Init ( rect.left, rect.top, "wydt", 0, 0, "NULL", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;

	::SetTimer ( m_hWnd, 1000, 26, NULL ) ;
	m_strBg = "d" ;
	return TRUE;
}

BOOL CDlgBoothAdBar::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	CRect rcSrc ( 0, 0, 1024, this->GetHeight () ) ;
	if ( this->GetHeight () >= 1 )
		pShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y, &rcSrc, 1024, this->GetHeight (), 0, 0 ) ;
	if ( this->GetHeightMax () != this->GetHeight () )
		return false ;

	for ( int i = 0 ; i < 6 ; i++ )
	{
		m_pImgItem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pImgSign[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaPrice[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pBtnBuy[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rcNum ;
	::GetWindowRect ( m_ImgNum.m_hWnd, &rcNum ) ;
	CPoint ptNum ( rcNum.left, rcNum.top ) ;
	::ScreenToClient ( this->GetSafeHwnd (), &ptNum ) ;
	int nStep = strtol ( GameDataSetQuery()->GetStr ( 127266 ), NULL, 16 ) ;
	if ( nStep == 0 )
		nStep = 22 ;
	IAni* pNumAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "sz0", EXIGENCE_IMMEDIATE ) ;
	if ( pNumAni && &g_objHero.m_wData5FD0 && g_objHero.m_wData5FD0 > 0 )
	{
		char szNum[64] = "" ;
		sprintf ( szNum, "%u", ( DWORD )g_objHero.m_wData5FD0 ) ;
		int nX = 0 ;
		for ( UINT j = 0 ; j < strlen ( szNum ) ; j++ )
		{
			char szDigit[2] ;
			szDigit[1] = 0 ;
			szDigit[0] = szNum[j] ;
			int nFrames = pNumAni->GetFrameAmount () ;
			int nIndex = atoi ( szDigit ) % nFrames ;
			pNumAni->Show ( nIndex % pNumAni->GetFrameAmount (), nX + m_Pnt.x + ptNum.x, m_Pnt.y + ptNum.y ) ;
			nX += nStep ;
		}
	}

	m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnNextBooth.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMyBooth.IsWindowEnabled () )
		m_BtnMyBooth.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnView.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGoto.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtNum.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgBoothAdBar::ShowBoothName()
{
	if ( g_objHero.m_wData5FD0 == 0 )
	{
		m_StaName.SetWindowText ( "" ) ;
	}
	else
	{
		char szName[256] = "" ;
		const char* pszName = g_objHero.m_strData5FD4.c_str () ;
		sprintf ( szName, GameDataSetQuery()->GetStr ( 127261 ), pszName ) ;
		m_StaName.SetWindowText ( szName ) ;
	}
	if ( g_objHero.m_objBooth2.GetItemAmount () == 0 )
		this->ShowPage () ;
}

void CDlgBoothAdBar::AfterCreate()
{
	if ( g_pGameFont )
		m_EdtNum.SetFont ( g_pGameFont ) ;
}

BOOL CDlgBoothAdBar::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EdtNum )
		return true ;
	return false ;
}

void CDlgBoothAdBar::SetMyBoothEnable(bool bEnable)
{
	m_bMyBoothEnable = bEnable ;
	if ( bEnable )
		m_BtnMyBooth.EnableWindow ( true ) ;
	else
		m_BtnMyBooth.EnableWindow ( false ) ;
}

BOOL CDlgBoothAdBar::PreTranslateMessage(MSG* pMsg)
{
	if ( m_bShow && pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		int i ;
		for ( i = 0 ; i < 6 ; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pBtnBuy[i]->m_hWnd, &rc ) ;
			if ( ::PtInRect ( &rc, pt ) )
				break ;
		}
		if ( i >= 6 )
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		if ( !m_pImgItem[i]->GetImageLoadState () )
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		if ( g_objHero.m_objBoothManager.GetID () && g_objHero.m_objBooth2.GetID () == g_objHero.m_objBoothManager.GetData04 () )
		{
			CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex ( m_nFirst + i ) ;
			if ( pItem == NULL )
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			g_objHero.m_objBoothManager.SendDelItem ( pItem->GetID (), true ) ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		if ( m_bEmoney[i] )
		{
			m_nSelIndex = m_nFirst + i ;
			m_dwSelEmoney = m_dwEmoney[i] ;
			CItem* pItem = g_objHero.m_objBooth2.GetItemByIndex ( m_nFirst + i ) ;
			if ( pItem == NULL )
			{
				m_idSelItem = 0 ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
			this->SetSelItem ( pItem->GetID () ) ;
			if ( pItem->IsListedType () )
				m_bSelListed = true ;
			else
				m_bSelListed = false ;
			GetParent ()->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_PICK, 8 ) ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		this->BuyItem ( m_nFirst + i ) ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

LRESULT CDlgBoothAdBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		m_nFirst = 0 ;
		m_nPage = 0 ;
		this->ShowBoothName () ;
		CMyDialog::ArrangeTop () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgBoothAdBar::OnBtnNextBooth()
{
	m_nFirst = 0 ;
	m_nPage = 0 ;
	m_dwQueryTime = ::TimeGet () ;
	g_objHero.SendItemAction73 () ;
}

void CDlgBoothAdBar::OnBtnNextPage()
{
	int nFirst = m_nFirst + 6 ;
	if ( ( int )g_objHero.m_objBooth2.GetItemAmount () <= nFirst )
		return ;
	m_nFirst = nFirst ;
	m_nPage ++ ;
	if ( ::TimeGet () - m_dwQueryTime > 5000 )
	{
		this->ShowPage () ;
		return ;
	}
	g_objHero.SendItemAction72 ( g_objHero.m_wData5FD0, true ) ;
	m_dwQueryTime = ::TimeGet () ;
}

void CDlgBoothAdBar::OnBtnPrevPage()
{
	if ( m_nFirst <= 0 )
		return ;
	m_nFirst += -6 ;
	m_nPage -- ;
	this->ShowPage () ;
	if ( ::TimeGet () - m_dwQueryTime > 5000 )
	{
		this->ShowPage () ;
		return ;
	}
	g_objHero.SendItemAction72 ( g_objHero.m_wData5FD0, true ) ;
	m_dwQueryTime = ::TimeGet () ;
}

void CDlgBoothAdBar::OnBtnView()
{
	if ( m_EdtNum.GetWindowTextLength () <= 0 )
		return ;
	m_nFirst = 0 ;
	m_nPage = 0 ;
	m_dwQueryTime = ::TimeGet () ;
	char szNum[64] = "" ;
	m_EdtNum.GetWindowText ( szNum, 64 ) ;
	g_objHero.SendItemAction72 ( atol ( szNum ), false ) ;
}

void CDlgBoothAdBar::CloseBar()
{
	this->OnBtnClose () ;
}

void CDlgBoothAdBar::OnBtnClose()
{
	g_objHero.m_objBooth2.Close () ;
	if ( !m_bMyBoothEnable )
	{
		this->SlideClose ( 0 ) ;
		return ;
	}
	gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_MYBOOTH, 1 ) ;
	gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_28E, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgBoothAdBar::OnBtnMyBooth()
{
	gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_MYBOOTH, 0 ) ;
	gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_28E, 0 ) ;
}

void CDlgBoothAdBar::OnTimer(UINT_PTR nIDEvent)
{
	if ( gpDlgShell == NULL )
	{
		CMyDialog::OnTimer ( nIDEvent ) ;
		return ;
	}
	if ( m_bShow )
	{
		CRect rcShell ;
		::GetWindowRect ( gpDlgShell->m_hWnd, &rcShell ) ;
		CRect rect ;
		CMyDialog::GetDlgRect ( rect ) ;
		if ( m_nSlide == 1 )
		{
			if ( this->GetHeightMax () > this->GetHeight () )
			{
				if ( this->GetHeight () + 4 > this->GetHeightMax () )
					this->SetHeight ( this->GetHeightMax () ) ;
				else
					this->SetHeight ( this->GetHeight () + 4 ) ;
				this->MoveWindow ( 0, 0, rect.right - rect.left, this->GetHeight (), false ) ;
				gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_SLIDE, this->GetHeight () ) ;
				CMyDialog::OnTimer ( nIDEvent ) ;
				return ;
			}
		}
		else if ( m_nSlide == 2 )
		{
			if ( this->GetHeight () > 0 )
			{
				if ( this->GetHeight () - 4 < 0 )
					this->SetHeight ( 0 ) ;
				else
					this->SetHeight ( this->GetHeight () - 4 ) ;
				this->MoveWindow ( 0, 0, rect.right - rect.left, this->GetHeight (), false ) ;
				gpDlgShell->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_SLIDE, this->GetHeight () ) ;
				CMyDialog::OnTimer ( nIDEvent ) ;
				return ;
			}
			m_nSlide = 0 ;
			this->EnableWindow ( false ) ;
		}
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgBoothAdBar::ClearItems(BYTE btEnable)
{
	bool bMyBooth = false ;
	if ( g_objHero.m_objBoothManager.GetID () && g_objHero.m_objBooth2.GetID () == g_objHero.m_objBoothManager.GetData04 () )
		bMyBooth = true ;
	for ( int i = 0 ; i < 6 ; i++ )
	{
		m_pImgItem[i]->EnableWindow ( btEnable ) ;
		m_pImgItem[i]->RemoveImage () ;
		m_pImgSign[i]->EnableWindow ( btEnable ) ;
		m_pStaPrice[i]->EnableWindow ( btEnable ) ;
		m_pBtnBuy[i]->EnableWindow ( btEnable ) ;
		if ( bMyBooth )
			m_pBtnBuy[i]->ChangeImage ( "qh" ) ;
		else
			m_pBtnBuy[i]->ChangeImage ( "gm" ) ;
		m_pStaPrice[i]->SetFontColor ( 0xC69608 ) ;
		m_pImgSign[i]->InsertImage ( "PublicBtnMoney01", 0, 2, 0, 0xFF ) ;
		m_pStaPrice[i]->SetWindowText ( "" ) ;
		m_bEmoney[i] = 0 ;
		m_dwEmoney[i] = 0 ;
	}
	m_StaPage.EnableWindow ( btEnable ) ;
	m_StaName.EnableWindow ( btEnable ) ;
	m_ImgNum.EnableWindow ( btEnable ) ;
	m_BtnPrev.EnableWindow ( btEnable ) ;
	m_BtnNext.EnableWindow ( btEnable ) ;
	m_BtnNextBooth.EnableWindow ( btEnable ) ;
}

DWORD CDlgBoothAdBar::GetPriceColor(int nPrice)
{
	if ( nPrice <= 100 )
		return 0xFFFFFFFF ;
	if ( nPrice <= 1000 )
		return 0xFF00F0FF ;
	return nPrice > 10000 ? 0xFFFF2626 : 0xFFFFCC00 ;
}

void CDlgBoothAdBar::ShowPage()
{
	this->ClearItems ( 1 ) ;
	int nAmount = g_objHero.m_objBooth2.GetItemAmount () ;
	int nPages = 1 ;
	if ( g_objHero.m_objBooth2.GetItemAmount () > 0 )
		nPages = ( g_objHero.m_objBooth2.GetItemAmount () - 1 ) / 6 + 1 ;
	char szPage[128] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage < nPages ? m_nPage + 1 : nPages, nPages ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	int i = m_nFirst ;
	if ( nAmount > i + 6 )
		nAmount = i + 6 ;
	for ( ; i < nAmount ; i++ )
	{
		CItem* pItem = g_objHero.m_objBooth2.GetItemByIndex ( i ) ;
		if ( pItem == NULL )
			continue ;
		char szIcon[32] = "" ;
		char szPrice[32] = "" ;
		sprintf ( szIcon, "Item%u", pItem->GetTypeID () ) ;
		bool bEmoney = false ;
		int nEmoney = ( int )pItem->GetBoothSellEmoneyPrice () ;
		if ( nEmoney > 0 )
		{
			_itoa ( nEmoney, szPrice, 10 ) ;
			bEmoney = true ;
			m_bEmoney[i - m_nFirst] = 1 ;
			m_dwEmoney[i - m_nFirst] = nEmoney ;
		}
		else
		{
			_itoa ( ( int )pItem->GetBoothSellPrice (), szPrice, 10 ) ;
			m_bEmoney[i - m_nFirst] = 0 ;
		}
		DWORD dwColor = this->GetPriceColor ( nEmoney ) ;
		InsertComma ( szPrice ) ;
		m_pImgItem[i - m_nFirst]->InsertImage ( szIcon, pItem->GetID (), pItem->GetTypeID (), 1, 0xFF ) ;
		m_pStaPrice[i - m_nFirst]->SetWindowText ( szPrice ) ;
		if ( bEmoney )
		{
			m_pImgSign[i - m_nFirst]->InsertImage ( "PublicBtnMoney04", 0, 2, 0, 0xFF ) ;
			m_pStaPrice[i - m_nFirst]->SetFontColor ( dwColor ) ;
		}
		else
		{
			m_pImgSign[i - m_nFirst]->InsertImage ( "PublicBtnMoney01", 0, 2, 0, 0xFF ) ;
		}
	}
}

int CDlgBoothAdBar::HitTestItem()
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	for ( int i = 0 ; i < 6 ; i++ )
	{
		CRect rc ;
		::GetWindowRect ( m_pImgItem[i]->m_hWnd, &rc ) ;
		if ( ::PtInRect ( &rc, pt ) )
			return m_nFirst + i ;
	}
	return -1 ;
}

void CDlgBoothAdBar::BuySelItem()
{
	if ( m_idSelItem == 0 )
		return ;
	CItem* pItem = g_objHero.m_objBooth2.GetItem ( m_idSelItem ) ;
	if ( !this->TestItemStatus ( pItem ) )
		return ;
	if ( !this->TestSellPrice ( pItem ) )
		return ;
	g_objHero.m_objBooth2.BuyItem ( m_idSelItem, 1 ) ;
}

DWORD CDlgBoothAdBar::GetSelEmoney()
{
	return m_dwSelEmoney ;
}

void CDlgBoothAdBar::OpenBar(BYTE btFull)
{
	if ( g_objGameMap.GetType () & 0x100000 )
	{
		::PostCmd ( 1197, 161655 ) ;
		return ;
	}
	this->EnableWindow ( true ) ;
	this->SetHeightMax ( 100 ) ;
	if ( btFull )
		this->SetHeight ( 0x60 ) ;
	else
		this->SetHeight ( 0 ) ;
	this->SetSlide ( 1 ) ;
	m_dwQueryTime = ::TimeGet () ;
}

void CDlgBoothAdBar::SetHeight(int nHeight)
{
	m_nHeight = nHeight ;
}

int CDlgBoothAdBar::GetHeight()
{
	return m_nHeight ;
}

void CDlgBoothAdBar::SetHeightMax(int nHeight)
{
	m_nHeightMax = nHeight ;
}

int CDlgBoothAdBar::GetHeightMax()
{
	return m_nHeightMax ;
}

void CDlgBoothAdBar::SetSlide(int nSlide)
{
	m_nSlide = nSlide ;
}

void CDlgBoothAdBar::SlideClose(int nData)
{
	this->SetSlide ( 2 ) ;
	if ( nData == 1 )
		this->SetHeight ( 1 ) ;
}

BOOL CDlgBoothAdBar::TestSellPrice(CItem* pItem)
{
	if ( pItem == NULL )
		return true ;
	int nValue = pItem->GetPriceValue () ;
	if ( nValue < 1000 )
		return true ;
	int nPrice = ( int )pItem->GetBoothSellEmoneyPrice () ;
	if ( nPrice <= 0 )
	{
		int nGold = ( int )pItem->GetBoothSellPrice () ;
		nPrice = ( int )RoleDataQueryEx()->GetItemPrice4 ( ( unsigned __int64 )( __int64 )nGold ) ;
	}
	if ( nValue > nPrice * 5 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_PRICE, 0 ) ;
		return false ;
	}
	return true ;
}

void CDlgBoothAdBar::BuyItem(int nIndex)
{
	CItem* pItem = g_objHero.m_objBooth2.GetItemByIndex ( nIndex ) ;
	if ( pItem == NULL )
		return ;
	this->SetSelItem ( pItem->GetID () ) ;
	if ( !this->TestItemStatus ( pItem ) )
		return ;
	if ( !this->TestSellPrice ( pItem ) )
		return ;
	if ( pItem->IsListedType () )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_LISTED, 0 ) ;
		return ;
	}
	g_objHero.m_objBooth2.BuyItem ( pItem->GetID (), 1 ) ;
}

BOOL CDlgBoothAdBar::TestItemStatus(CItem* pItem)
{
	if ( pItem && pItem->TestStatus ( 0x40 ) && !m_bWarned )
	{
		m_bWarned = true ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, BOOTHAD_ON_STATUS, 0 ) ;
		return false ;
	}
	return true ;
}

void CDlgBoothAdBar::SetSelItem(OBJID idItem)
{
	if ( m_idSelItem != idItem )
		m_bWarned = false ;
	m_idSelItem = idItem ;
}
