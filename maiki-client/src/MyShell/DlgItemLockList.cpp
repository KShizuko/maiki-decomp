#include "stdafx.h"
#include "myshell.h"
#include "DlgItemLockList.h"

#include "Hero.h"
#include "Item.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgItemLockList::CDlgItemLockList(CWnd* pParent )
	: CMyDialog(CDlgItemLockList::IDD, pParent)
{
	m_nPage			= 0 ;
	m_nLeftUpX		= 0 ;
	m_nLeftUpY		= 0 ;
	m_nRightUpX		= 0 ;
	m_nRightUpY		= 0 ;
	m_nLeftDownX	= 0 ;
	m_pImgItem[0] = &m_ImgItem1 ;	m_pImgItem[1] = &m_ImgItem2 ;	m_pImgItem[2] = &m_ImgItem3 ;	m_pImgItem[3] = &m_ImgItem4 ;
	m_pImgItem[4] = &m_ImgItem5 ;	m_pImgItem[5] = &m_ImgItem6 ;	m_pImgItem[6] = &m_ImgItem7 ;	m_pImgItem[7] = &m_ImgItem8 ;
	m_pImgItem[8] = &m_ImgItem9 ;	m_pImgItem[9] = &m_ImgItem10 ;
	m_pBtnLock[0] = &m_BtnLock1 ;	m_pBtnLock[1] = &m_BtnLock2 ;	m_pBtnLock[2] = &m_BtnLock3 ;	m_pBtnLock[3] = &m_BtnLock4 ;
	m_pBtnLock[4] = &m_BtnLock5 ;	m_pBtnLock[5] = &m_BtnLock6 ;	m_pBtnLock[6] = &m_BtnLock7 ;	m_pBtnLock[7] = &m_BtnLock8 ;
	m_pBtnLock[8] = &m_BtnLock9 ;	m_pBtnLock[9] = &m_BtnLock10 ;
	m_pStaItemName[0] = &m_StaItemName1 ;	m_pStaItemName[1] = &m_StaItemName2 ;	m_pStaItemName[2] = &m_StaItemName3 ;
	m_pStaItemName[3] = &m_StaItemName4 ;	m_pStaItemName[4] = &m_StaItemName5 ;	m_pStaItemName[5] = &m_StaItemName6 ;
	m_pStaItemName[6] = &m_StaItemName7 ;	m_pStaItemName[7] = &m_StaItemName8 ;
	m_nLeftDownY	= 0 ;
	m_nRightDownX	= 0 ;
	m_nRightDownY	= 0 ;
	m_nRightOffset	= 0 ;
	m_pStaItemName[8] = &m_StaItemName9 ;
	m_pStaItemName[9] = &m_StaItemName10 ;
}


void CDlgItemLockList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaTip);
	DDX_Control(pDX, 2640, m_StaPageNum);
	DDX_Control(pDX, 2312, m_StaItemName10);
	DDX_Control(pDX, 2311, m_StaItemName9);
	DDX_Control(pDX, 2310, m_StaItemName8);
	DDX_Control(pDX, 2309, m_StaItemName7);
	DDX_Control(pDX, 2308, m_StaItemName6);
	DDX_Control(pDX, 2307, m_StaItemName5);
	DDX_Control(pDX, 2306, m_StaItemName4);
	DDX_Control(pDX, 2305, m_StaItemName3);
	DDX_Control(pDX, 2304, m_StaItemName2);
	DDX_Control(pDX, 2303, m_StaItemName1);
	DDX_Control(pDX, 2498, m_ImgItem10);
	DDX_Control(pDX, 2497, m_ImgItem9);
	DDX_Control(pDX, 2496, m_ImgItem8);
	DDX_Control(pDX, 2495, m_ImgItem7);
	DDX_Control(pDX, 2494, m_ImgItem6);
	DDX_Control(pDX, 2493, m_ImgItem5);
	DDX_Control(pDX, 2492, m_ImgItem4);
	DDX_Control(pDX, 2491, m_ImgItem3);
	DDX_Control(pDX, 2490, m_ImgItem2);
	DDX_Control(pDX, 2489, m_ImgItem1);
	DDX_Control(pDX, 2487, m_BtnPrev);
	DDX_Control(pDX, 2488, m_BtnNext);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 3374, m_BtnLockAll);
	DDX_Control(pDX, 3384, m_BtnLock10);
	DDX_Control(pDX, 3383, m_BtnLock9);
	DDX_Control(pDX, 3382, m_BtnLock8);
	DDX_Control(pDX, 3381, m_BtnLock7);
	DDX_Control(pDX, 3380, m_BtnLock6);
	DDX_Control(pDX, 3379, m_BtnLock5);
	DDX_Control(pDX, 3378, m_BtnLock4);
	DDX_Control(pDX, 3377, m_BtnLock3);
	DDX_Control(pDX, 3376, m_BtnLock2);
	DDX_Control(pDX, 3375, m_BtnLock1);
}


BEGIN_MESSAGE_MAP(CDlgItemLockList, CMyDialog)
	ON_BN_CLICKED(3374, OnBtnLockAll)
	ON_BN_CLICKED(2488, OnBtnNext)
	ON_BN_CLICKED(2487, OnBtnPrev)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgItemLockList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pLeftUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftup1", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightUp = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightup1", EXIGENCE_IMMEDIATE ) ;
		IAni* pLeftDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-leftdown1", EXIGENCE_IMMEDIATE ) ;
		IAni* pRightDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-rightdown1", EXIGENCE_IMMEDIATE ) ;
		IAni* pBg = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-interfaceBG", EXIGENCE_IMMEDIATE ) ;
		IAni* pMiddleDown = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "locklock-middledown", EXIGENCE_IMMEDIATE ) ;
		if ( !pLeftUp || !pRightUp || !pLeftDown || !pRightDown || !pBg || !pMiddleDown )
			return false ;
		pBg->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		pLeftUp->Show ( 0, m_Pnt.x - m_nLeftUpX, m_Pnt.y - m_nLeftUpY ) ;
		pRightUp->Show ( 0, m_Pnt.x - m_nRightUpX - m_nRightOffset + 256, m_Pnt.y - m_nRightUpY ) ;
		pLeftDown->Show ( 0, m_Pnt.x - m_nLeftDownX, m_Pnt.y - m_nLeftDownY + 512 ) ;
		pRightDown->Show ( 0, m_Pnt.x - m_nRightDownX - m_nRightOffset + 256, m_Pnt.y - m_nRightDownY + 512 ) ;

		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnNext.CWnd::IsWindowEnabled () )
			m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPrev.CWnd::IsWindowEnabled () )
			m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnLockAll.CWnd::IsWindowEnabled () )
			m_BtnLockAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < ITEMLOCKLIST_ROWS; i++ )
		{
			if ( m_pImgItem[i]->CWnd::IsWindowEnabled () )
				m_pImgItem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnLock[i]->CWnd::IsWindowEnabled () )
				m_pBtnLock[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaItemName[i]->CWnd::IsWindowEnabled () )
				m_pStaItemName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

BOOL CDlgItemLockList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	for ( int i = 0; i < ITEMLOCKLIST_ROWS; i++ )
	{
		m_pImgItem[i]->Init(rect.left, rect.top, "", ITEM26_IMAGE, -1, "locklock-goods");
		m_pImgItem[i]->SetBkOffset(3, 0);
		m_pImgItem[i]->SetImgZoom(true);
		m_pImgItem[i]->SetMiniSize(0x20);
		m_pImgItem[i]->SetItemPos(0xdc);
		m_pBtnLock[i]->Init(rect.left, rect.top, "locklock-lock");
		m_pStaItemName[i]->Init(rect.left, rect.top);
	}

	DWORD dwColor = strtoul(GameDataSetQuery()->GetStr(161527), NULL, 16);
	if ( dwColor == 0 )
		dwColor = 0xff00 ;
	m_StaTip.Init(rect.left, rect.top, 2);
	m_StaTip.SetFontSize(6, 12);
	m_StaTip.SetFontName(1);
	char szTip[256] = { 0 } ;
	strcpy(szTip, GameDataSetQuery()->GetStr(161524));
	CMyShellApp::StringChange(szTip, 0);
	m_StaTip.SetWindowText(szTip);
	m_StaTip.SetFontColor(dwColor);
	m_StaPageNum.Init(rect.left, rect.top, 3);
	m_BtnNext.Init(rect.left, rect.top, "PublicBtnPageR");
	m_BtnPrev.Init(rect.left, rect.top, "PublicBtnPageL");
	m_BtnLockAll.Init(rect.left, rect.top, "locklock-lockall1");
	m_BtnClose.Init(rect.left, rect.top, "code-close");

	m_nRightUpY = strtol(GameDataSetQuery()->GetStr(161501), NULL, 10);
	if ( m_nRightUpY == 0 )
		m_nRightUpY = 20 ;
	m_nRightOffset = strtol(GameDataSetQuery()->GetStr(161502), NULL, 10);
	if ( m_nRightOffset == 0 )
		m_nRightOffset = 55 ;
	m_nLeftDownX = strtol(GameDataSetQuery()->GetStr(161503), NULL, 10);
	if ( m_nLeftDownX == 0 )
		m_nLeftDownX = 20 ;
	m_nLeftDownY = strtol(GameDataSetQuery()->GetStr(161504), NULL, 10);
	if ( m_nLeftDownY == 0 )
		m_nLeftDownY = 5 ;
	m_nRightDownX = strtol(GameDataSetQuery()->GetStr(161505), NULL, 10);
	if ( m_nRightDownX == 0 )
		m_nRightDownX = 20 ;
	m_nRightDownY = strtol(GameDataSetQuery()->GetStr(161506), NULL, 10);
	if ( m_nRightDownY == 0 )
		m_nRightDownY = 20 ;
	m_nRightUpX = strtol(GameDataSetQuery()->GetStr(161500), NULL, 10);
	if ( m_nRightUpX == 0 )
		m_nRightUpX = 20 ;
	m_nLeftUpX = strtol(GameDataSetQuery()->GetStr(161498), NULL, 10);
	if ( m_nLeftUpX == 0 )
		m_nLeftUpX = 20 ;
	m_nLeftUpY = strtol(GameDataSetQuery()->GetStr(161499), NULL, 10);
	if ( m_nLeftUpY == 0 )
		m_nLeftUpY = 20 ;
	return TRUE;
}

void CDlgItemLockList::Reset()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < ITEMLOCKLIST_ROWS; i++ )
	{
		m_pStaItemName[i]->SetWindowText ( NULL ) ;
		m_pImgItem[i]->EnableWindow ( false ) ;
		m_pBtnLock[i]->EnableWindow ( false ) ;
	}
	m_BtnPrev.EnableWindow ( false ) ;
	m_BtnNext.EnableWindow ( false ) ;
	m_BtnLockAll.EnableWindow ( false ) ;
	m_StaPageNum.SetWindowText ( NULL ) ;
	this->MoveWindow ( ( _SCR_WIDTH - 220 ) / 2, ( _SCR_HEIGHT - 545 ) / 2, 220, 545, false ) ;
}

void CDlgItemLockList::Refresh()
{
	if ( !m_bCreated )
		return ;
	this->Reset () ;
	int nAmount = FeatureHubQuery ()->GetEntry2F8Amount () ;
	int nStart = m_nPage * ITEMLOCKLIST_ROWS ;
	int nEnd ;
	if ( nAmount - nStart > ITEMLOCKLIST_ROWS )
		nEnd = nStart + ITEMLOCKLIST_ROWS ;
	else
		nEnd = nAmount ;
	for ( int i = nStart; i < nEnd; i++ )
	{
		OBJID idItem = FeatureHubQuery ()->GetEntry2F8ByIndex ( i ) ;
		CItem* pItem = g_objHero.GetItem ( idItem, false ) ;
		if ( pItem && pItem->IsRecommendEquipment () )
		{
			int nRow = i % ITEMLOCKLIST_ROWS ;
			m_pImgItem[nRow]->InsertImage ( NULL, idItem, pItem->GetTypeID (), true, 0xff ) ;
			m_pStaItemName[nRow]->SetWindowText ( pItem->GetName () ) ;
			m_pImgItem[nRow]->EnableWindow ( true ) ;
			m_pStaItemName[nRow]->EnableWindow ( true ) ;
			m_pBtnLock[nRow]->EnableWindow ( true ) ;
			if ( !m_BtnLockAll.CWnd::IsWindowEnabled () )
				m_BtnLockAll.EnableWindow ( true ) ;
		}
	}
	if ( m_nPage > 0 )
		m_BtnPrev.EnableWindow ( true ) ;
	int nPages ;
	if ( nAmount % ITEMLOCKLIST_ROWS == 0 )
		nPages = nAmount / ITEMLOCKLIST_ROWS ;
	else
		nPages = nAmount / ITEMLOCKLIST_ROWS + 1 ;
	if ( m_nPage + 1 < nPages )
		m_BtnNext.EnableWindow ( true ) ;
	if ( nPages > 1 )
	{
		char szPage[256] = { 0 } ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
		m_StaPageNum.SetWindowText ( szPage ) ;
	}
}

BOOL CDlgItemLockList::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ITEMLOCKLIST_ROWS; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pBtnLock[i]->m_hWnd, rect ) ;
			if ( m_pBtnLock[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			{
				OBJID idItem = FeatureHubQuery ()->GetEntry2F8ByIndex ( m_nPage * ITEMLOCKLIST_ROWS + i ) ;
				CItem* pItem = g_objHero.GetItem ( idItem, false ) ;
				if ( pItem && pItem->IsRecommendEquipment () )
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 709, pItem->GetID () ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

LRESULT CDlgItemLockList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( !wParam )
			FeatureHubQuery ()->ClearEntry2F8 () ;
		else
			m_nPage = 0 ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case 0x0C:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0C, 0 ) ;
			break ;
		case 0x0D:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0D, lParam ) ;
			break ;
		case 0x0F:
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x0B, 0xDC ) ;
			break ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgItemLockList::OnBtnLockAll()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 710, 0 ) ;
}

void CDlgItemLockList::OnBtnNext()
{
	int nAmount = FeatureHubQuery ()->GetEntry2F8Amount () ;
	int nPages ;
	if ( nAmount % ITEMLOCKLIST_ROWS == 0 )
		nPages = nAmount / ITEMLOCKLIST_ROWS ;
	else
		nPages = nAmount / ITEMLOCKLIST_ROWS + 1 ;
	if ( m_nPage + 1 < nPages )
	{
		m_nPage = m_nPage + 1 ;
		this->Refresh () ;
	}
}

void CDlgItemLockList::OnBtnPrev()
{
	if ( m_nPage > 0 )
	{
		m_nPage = m_nPage - 1 ;
		this->Refresh () ;
	}
}

OBJID CDlgItemLockList::GetFocusItemID()
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	for ( int i = 0; i < ITEMLOCKLIST_ROWS; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_pImgItem[i]->m_hWnd, rect ) ;
		if ( m_pImgItem[i]->CWnd::IsWindowEnabled () && ::PtInRect ( rect, pt ) )
			return m_pImgItem[i]->GetImageRealID () ;
	}
	return 0 ;
}

void CDlgItemLockList::OnBtnClose()
{
	this->EnableWindow(false);
}
