#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterBook.h"

#include "BitIdSet.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "SayHello.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MBK_MSG_BF			= 0xBF ;
const int	MBK_MSG_OPENED		= 0x12B ;
const int	MBK_DLG_BOOK		= 0x73 ;
const int	MBK_MSG_EUDBOOK		= 0x127 ;
const UINT	MBK_BUTTON_MOUSEIN	= WM_USER + 107 ;

CDlgMonsterBook::CDlgMonsterBook(CWnd* pParent )
	: CMyDialog(CDlgMonsterBook::IDD, pParent)
{
	m_nPage = 0 ;
	m_nPageAmount = 0 ;
	m_nKind = 0 ;
	m_pImgIcon[0] = &m_ImgIcon1 ;
	m_pImgIcon[1] = &m_ImgIcon2 ;
	m_pImgIcon[2] = &m_ImgIcon3 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaSubject[0] = &m_StaSubject1 ;
	m_pStaSubject[1] = &m_StaSubject2 ;
	m_pStaSubject[2] = &m_StaSubject3 ;
	m_pStaSubject[3] = &m_StaSubject4 ;
	m_pStaCount[0] = &m_StaCount1 ;
	m_pStaCount[1] = &m_StaCount2 ;
	m_pStaCount[2] = &m_StaCount3 ;
	m_pStaCount[3] = &m_StaCount4 ;
	m_pImgBack[0] = &m_ImgBack1 ;
	m_pImgBack[1] = &m_ImgBack2 ;
	m_pImgBack[2] = &m_ImgBack3 ;
	m_pImgBack[3] = &m_ImgBack4 ;
	m_pImgIcon[3] = &m_ImgIcon4 ;
}


void CDlgMonsterBook::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2329, m_ChkEncyclopedia);
	DDX_Control(pDX, 2328, m_ChkEudBook);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2326, m_BtnShell);
	DDX_Control(pDX, 2318, m_BtnPrev);
	DDX_Control(pDX, 2321, m_BtnLeft);
	DDX_Control(pDX, 2317, m_ImgIcon4);
	DDX_Control(pDX, 2313, m_ImgIcon3);
	DDX_Control(pDX, 2309, m_ImgIcon2);
	DDX_Control(pDX, 2305, m_ImgIcon1);
	DDX_Control(pDX, 2320, m_StaPage);
	DDX_Control(pDX, 2325, m_BtnOre);
	DDX_Control(pDX, 2319, m_BtnNext);
	DDX_Control(pDX, 2322, m_BtnRight);
	DDX_Control(pDX, 2315, m_StaSubject4);
	DDX_Control(pDX, 2311, m_StaSubject3);
	DDX_Control(pDX, 2307, m_StaSubject2);
	DDX_Control(pDX, 2303, m_StaSubject1);
	DDX_Control(pDX, 2314, m_StaName4);
	DDX_Control(pDX, 2310, m_StaName3);
	DDX_Control(pDX, 2306, m_StaName2);
	DDX_Control(pDX, 2302, m_StaName1);
	DDX_Control(pDX, 2323, m_BtnHerb);
	DDX_Control(pDX, 2316, m_StaCount4);
	DDX_Control(pDX, 2312, m_StaCount3);
	DDX_Control(pDX, 2308, m_StaCount2);
	DDX_Control(pDX, 2304, m_StaCount1);
	DDX_Control(pDX, 2327, m_BtnFish);
	DDX_Control(pDX, 2324, m_BtnButterfly);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2052, m_ImgBack4);
	DDX_Control(pDX, 2050, m_ImgBack3);
	DDX_Control(pDX, 2049, m_ImgBack2);
	DDX_Control(pDX, 2048, m_ImgBack1);
}

BEGIN_MESSAGE_MAP(CDlgMonsterBook, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2324, OnBtnButterfly)
	ON_BN_CLICKED(2327, OnBtnFish)
	ON_BN_CLICKED(2323, OnBtnHerb)
	ON_BN_CLICKED(2322, OnBtnRight)
	ON_BN_CLICKED(2319, OnBtnNext)
	ON_BN_CLICKED(2325, OnBtnOre)
	ON_BN_CLICKED(2321, OnBtnLeft)
	ON_BN_CLICKED(2318, OnBtnPrev)
	ON_BN_CLICKED(2326, OnBtnShell)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2329, OnChkEncyclopedia)
	ON_BN_CLICKED(2328, OnChkEudBook)
END_MESSAGE_MAP()

LRESULT CDlgMonsterBook::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam == 0 )
			::PostMessage ( CDlgMonsterBook::GetParent ()->m_hWnd, WM_MY_MESSAGE, MBK_MSG_BF, MBK_DLG_BOOK ) ;
		else
			::PostMessage ( CDlgMonsterBook::GetParent ()->m_hWnd, WM_MY_MESSAGE, MBK_MSG_OPENED, MBK_DLG_BOOK ) ;
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
			return wParam ;
		else if ( wParam == 2 )
		{
			OnBtnClose () ;
			return true ;
		}
		break ;
	case MBK_BUTTON_MOUSEIN:
		if ( !m_BtnButterfly.IsMouseFocus () && !m_BtnOre.IsMouseFocus () && !m_BtnFish.IsMouseFocus () && !m_BtnShell.IsMouseFocus () )
			m_BtnHerb.IsMouseFocus () ;
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterBook::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMonsterBook::GetDlgRect ( rect ) ;
	m_BtnClose.Init ( rect.left, rect.top, "Close02", 0, 0, "NULL", 2 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Help02", 0, 0, "NULL", 2 ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaTitle.SetFontColor ( strtol ( GameDataSetQuery()->GetStr ( 142013 ), NULL, 16 ) ) ;
	m_BtnNext.Init ( rect.left, rect.top, "nextpage", 0, 0, "NULL", 2 ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "uppage", 0, 0, "NULL", 2 ) ;
	m_BtnLeft.Init ( rect.left, rect.top, "Leftpage", 0, 0, "NULL", 2 ) ;
	m_BtnRight.Init ( rect.left, rect.top, "Rightpage", 0, 0, "NULL", 2 ) ;
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_ImgBack4.Init ( rect.left, rect.top, "smallbook", 2 ) ;
	m_ImgBack3.Init ( rect.left, rect.top, "smallbook", 2 ) ;
	m_ImgBack2.Init ( rect.left, rect.top, "smallbook", 2 ) ;
	m_ImgBack1.Init ( rect.left, rect.top, "smallbook", 2 ) ;
	m_ImgIcon1.Init ( rect.left, rect.top, NULL, 21 ) ;
	m_ImgIcon2.Init ( rect.left, rect.top, NULL, 21 ) ;
	m_ImgIcon3.Init ( rect.left, rect.top, NULL, 21 ) ;
	m_ImgIcon4.Init ( rect.left, rect.top, NULL, 21 ) ;
	m_StaSubject4.Init ( rect.left, rect.top, 3 ) ;
	m_StaSubject3.Init ( rect.left, rect.top, 3 ) ;
	m_StaSubject2.Init ( rect.left, rect.top, 3 ) ;
	m_StaSubject1.Init ( rect.left, rect.top, 3 ) ;
	m_StaName4.Init ( rect.left, rect.top, 3 ) ;
	m_StaName3.Init ( rect.left, rect.top, 3 ) ;
	m_StaName2.Init ( rect.left, rect.top, 3 ) ;
	m_StaName1.Init ( rect.left, rect.top, 3 ) ;
	m_StaCount4.Init ( rect.left, rect.top, 3 ) ;
	m_StaCount3.Init ( rect.left, rect.top, 3 ) ;
	m_StaCount2.Init ( rect.left, rect.top, 3 ) ;
	m_StaCount1.Init ( rect.left, rect.top, 3 ) ;
	m_BtnHerb.Init ( rect.left, rect.top, "Herbal", 0, 0, "NULL", 2 ) ;
	m_BtnOre.Init ( rect.left, rect.top, "Ore", 0, 0, "NULL", 2 ) ;
	m_BtnFish.Init ( rect.left, rect.top, "fish", 0, 0, "NULL", 2 ) ;
	m_BtnShell.Init ( rect.left, rect.top, "shell", 0, 0, "NULL", 2 ) ;
	m_BtnButterfly.Init ( rect.left, rect.top, "Butterfly", 0, 0, "NULL", 2 ) ;
	m_ChkEudBook.Init ( rect.left, rect.top, "EudBook", 2 ) ;
	m_ChkEncyclopedia.Init ( rect.left, rect.top, "Encyclopedia", 2 ) ;
	CDlgMonsterBook::ClearPage () ;
	m_strBg = "book" ;
	return TRUE;
}

void CDlgMonsterBook::ClearPage()
{
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	m_StaCount1.SetWindowText ( NULL ) ;
	m_StaCount2.SetWindowText ( NULL ) ;
	m_StaCount3.SetWindowText ( NULL ) ;
	m_StaCount4.SetWindowText ( NULL ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 142014 ), NULL, 16 ) ;
	m_StaPage.SetFontColor ( dwColor ) ;
	for ( int i = 0; i < 4; i++ )
	{
		m_pStaName[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 140001 ) ) ;
		m_pStaSubject[i]->SetWindowText ( GameDataSetQuery()->GetStr ( 140001 ) ) ;
		m_pStaName[i]->SetFontColor ( dwColor ) ;
		m_pStaSubject[i]->SetFontColor ( dwColor ) ;
		m_pStaCount[i]->SetFontColor ( dwColor ) ;
		m_pImgIcon[i]->InsertImage ( "NULL", 0, m_nKind, true ) ;
	}
	char szPage[10] = "" ;
	sprintf ( szPage, "%d / %d", 1, 1 ) ;
	m_StaPage.SetWindowText ( szPage ) ;
}

void CDlgMonsterBook::Open()
{
	EnableWindow ( true ) ;
	m_ChkEncyclopedia.SetCheckValue ( 1 ) ;
	m_ChkEudBook.SetCheckValue ( 0 ) ;
}

BOOL CDlgMonsterBook::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return false ;
	pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	pAni->Show ( 1, m_Pnt.x + 256, m_Pnt.y ) ;
	pAni->Show ( 2, m_Pnt.x + 512, m_Pnt.y ) ;
	pAni->Show ( 3, m_Pnt.x, m_Pnt.y + 256 ) ;
	pAni->Show ( 4, m_Pnt.x + 256, m_Pnt.y + 256 ) ;
	pAni->Show ( 5, m_Pnt.x + 512, m_Pnt.y + 256 ) ;
	int i ;
	for ( i = 0; i < 4; i++ )
	{
		m_pImgBack[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pImgIcon[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaSubject[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaCount[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnHerb.ShowEffect () ;
	m_BtnFish.ShowEffect () ;
	m_BtnOre.ShowEffect () ;
	m_BtnShell.ShowEffect () ;
	m_BtnButterfly.ShowEffect () ;
	m_BtnHerb.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnFish.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnButterfly.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOre.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnShell.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkEudBook.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ChkEncyclopedia.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( i = 0; i < 4; i++ )
	{
		if ( m_pImgIcon[i]->IsMouseFocus () )
		{
			CRect rect ;
			m_pImgIcon[i]->GetWindowRect ( rect ) ;
			CDlgMonsterBook::ScreenToClient ( rect ) ;
			CPoint point ;
			point.x = rect.left + m_Pnt.x - 192 ;
			point.y = m_Pnt.y + rect.top ;
			CDlgMonsterBook::ShowMonsterTip ( m_pImgIcon[i]->GetImageTypeID (), &point ) ;
		}
	}
	return true ;
}

void CDlgMonsterBook::OnBtnNext()
{
	if ( m_nPageAmount == 0 )
		return ;
	m_nPage = ( m_nPage + 1 ) % m_nPageAmount ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnPrev()
{
	if ( m_nPageAmount == 0 )
		return ;
	if ( m_nPage == 0 )
		m_nPage = m_nPageAmount - 1 ;
	else
		m_nPage-- ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnShell()
{
	m_nKind = 2 ;
	m_nPage = 0 ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142003 ) ) ;
	m_BtnShell.AddEffect ( "monsterbook02", false ) ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnButterfly()
{
	m_nKind = 0 ;
	m_nPage = 0 ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142001 ) ) ;
	m_BtnButterfly.AddEffect ( "monsterbook02", false ) ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnFish()
{
	m_nKind = 1 ;
	m_nPage = 0 ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142002 ) ) ;
	m_BtnFish.AddEffect ( "monsterbook02", false ) ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnHerb()
{
	m_nKind = 3 ;
	m_nPage = 0 ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142004 ) ) ;
	m_BtnHerb.AddEffect ( "monsterbook02", false ) ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnOre()
{
	m_nKind = 4 ;
	m_nPage = 0 ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142005 ) ) ;
	m_BtnOre.AddEffect ( "monsterbook02", false ) ;
	CDlgMonsterBook::SetPage () ;
}

void CDlgMonsterBook::OnBtnRight()
{
}

void CDlgMonsterBook::OnBtnLeft()
{
}

void CDlgMonsterBook::OnBtnHelp()
{
}

void CDlgMonsterBook::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgMonsterBook::OnChkEncyclopedia()
{
	m_ChkEncyclopedia.SetCheckValue ( 1 ) ;
}

void CDlgMonsterBook::OnChkEudBook()
{
	::PostMessage ( CDlgMonsterBook::GetParent ()->m_hWnd, WM_MY_MESSAGE, MBK_MSG_EUDBOOK, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgMonsterBook::SetPage()
{
	char szPage[255] = "" ;
	int nAmount = g_objBitIdSet.GetAmount ( m_nKind ) ;
	int nPages = ( nAmount - 1 ) / 4 + 1 ;
	if ( nPages >= 1 )
		nPages = 1 ;
	m_nPageAmount = nPages ;
	sprintf ( szPage, "%d / %d", m_nPage + 1, nPages ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	int nSlot = 0 ;
	for ( int i = m_nPage * 4; i < ( m_nPage * 4 + 4 < nAmount ? m_nPage * 4 + 4 : nAmount ); i++ )
	{
		int nIndex = i % 4 ;
		DWORD idMonster = g_objBitIdSet.GetByIndex ( i, m_nKind ) ;
		m_pImgIcon[nIndex]->InsertImage ( "NULL", 0, idMonster, false ) ;
		MonsterBookInfo* pInfo = RoleDataQuery()->GetMonsterBookInfo ( idMonster ) ;
		if ( pInfo != NULL )
		{
			m_pStaCount[nIndex]->SetWindowText ( NULL ) ;
			m_pStaName[nIndex]->SetWindowText ( pInfo->strName.c_str () ) ;
			m_pStaSubject[nIndex]->SetWindowText ( pInfo->strSubject.c_str () ) ;
		}
		nSlot++ ;
	}
	for ( ; nSlot < 4; nSlot++ )
	{
		m_pStaCount[nSlot]->SetWindowText ( NULL ) ;
		m_pStaName[nSlot]->SetWindowText ( GameDataSetQuery()->GetStr ( 140001 ) ) ;
		m_pStaSubject[nSlot]->SetWindowText ( GameDataSetQuery()->GetStr ( 140001 ) ) ;
		m_pImgIcon[nSlot]->InsertImage ( "NULL", 0, m_nKind, true ) ;
	}
}

void CDlgMonsterBook::ShowMonsterTip(DWORD idMonster, CPoint* pPos)
{
	MonsterBookInfo* pInfo = RoleDataQuery()->GetMonsterBookInfo ( idMonster ) ;
	std::vector<std::string> setLine ;
	if ( pInfo == NULL )
		return ;
	CutText ( std::string ( pInfo->strInfomation ), 12, &setLine ) ;
	int nX = pPos->x + 25 ;
	int nY = pPos->y + 20 ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	char szText[255] = "" ;
	int nLineHeight = sizeFont.iHeight * 3 / 2 ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "iteminfo", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
	{
		pAni->Show ( 0, pPos->x, pPos->y ) ;
		CMyBitmap* pFrame = pAni->GetFrame ( 1 ) ;
		if ( pFrame == NULL )
			return ;
		int nWidth, nHeight ;
		pFrame->GetSize ( nWidth, nHeight ) ;
		CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
		int nMidHeight = ( (int)setLine.size () - 3 ) * nLineHeight + nHeight ;
		pAni->ShowEx ( 1, pPos->x, pPos->y + 64, rcSrc, nWidth, nMidHeight ) ;
		pAni->Show ( 2, pPos->x, pPos->y + nMidHeight + 64 ) ;
	}
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 142009 ), NULL, 16 ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 142006 ) ) ;
	CMyBitmap::ShowString ( nX + 55, nY, dwColor, szText, NULL, 20 ) ;
	dwColor = strtol ( GameDataSetQuery()->GetStr ( 142010 ), NULL, 16 ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 142007 ) ) ;
	int nLineY = nLineHeight + nY ;
	CMyBitmap::ShowString ( nX, nLineY, 0, szText, NULL, 18 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 142012 ), pInfo->strName.c_str () ) ;
	CMyBitmap::ShowString ( nX, nLineY, dwColor, szText, NULL, 18 ) ;
	dwColor = strtol ( GameDataSetQuery()->GetStr ( 142011 ), NULL, 16 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 142008 ), pInfo->strSubject.c_str () ) ;
	nLineY = nY + nLineHeight * 2 ;
	CMyBitmap::ShowString ( nX, nLineY, dwColor, szText, NULL, 18 ) ;
	for ( UINT i = 0; i < setLine.size (); i++ )
	{
		nLineY += nLineHeight ;
		strcpy ( szText, setLine[i].c_str () ) ;
		CMyBitmap::ShowString ( nX, nLineY, 0, szText, NULL, 18 ) ;
	}
}
