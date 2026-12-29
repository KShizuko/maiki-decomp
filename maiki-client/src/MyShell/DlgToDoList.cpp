#include "stdafx.h"
#include "myshell.h"
#include "DlgToDoList.h"

#include "Hero.h"
#include "Instruct.h"
#include "MyGameDataImp.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TODOLIST_PAGE_AMOUNT	= 10 ;
const int	TODOLIST_HELP_AMOUNT	= 5 ;
const DWORD	TODOLIST_FLAG_DONE		= 0x02 ;
const DWORD	TODOLIST_FLAG_OPEN		= 0x04 ;
const DWORD	TODOLIST_FLAG_SHUT		= 0x08 ;
const DWORD	TODOLIST_FLAG_MASK10	= 0x10 ;
const DWORD	TODOLIST_FLAG_MASK20	= 0x20 ;
const DWORD	TODOLIST_FLAG_MASK40	= 0x40 ;

CDlgToDoList::CDlgToDoList(CWnd* pParent )
	: CMyDialog(CDlgToDoList::IDD, pParent)
{
	m_dwColorDone = 0 ;
	m_dwColorShut = 0 ;
	m_dwColorOpen = 0 ;
	m_nPage = 0 ;
	m_nHelpPage = 0 ;
	m_nHelpPageAmount = 0 ;
	m_strAutoRun = "" ;

	m_pStaItem[0] = &m_StaItem1 ;
	m_pStaItem[1] = &m_StaItem2 ;
	m_pStaItem[2] = &m_StaItem3 ;
	m_pStaItem[3] = &m_StaItem4 ;
	m_pStaItem[4] = &m_StaItem5 ;
	m_pStaItem[5] = &m_StaItem6 ;
	m_pStaItem[6] = &m_StaItem7 ;
	m_pStaItem[7] = &m_StaItem8 ;
	m_pStaItem[8] = &m_StaItem9 ;
	m_pStaItem[9] = &m_StaItem10 ;

	m_pBtnCheck[0] = &m_BtnCheck1 ;
	m_pBtnCheck[1] = &m_BtnCheck2 ;
	m_pBtnCheck[2] = &m_BtnCheck3 ;
	m_pBtnCheck[3] = &m_BtnCheck4 ;
	m_pBtnCheck[4] = &m_BtnCheck5 ;
	m_pBtnCheck[5] = &m_BtnCheck6 ;
	m_pBtnCheck[6] = &m_BtnCheck7 ;
	m_pBtnCheck[7] = &m_BtnCheck8 ;
	m_pBtnCheck[8] = &m_BtnCheck9 ;
	m_pBtnCheck[9] = &m_BtnCheck10 ;

	m_pBtnAction[0] = &m_BtnAction1 ;
	m_pBtnAction[1] = &m_BtnAction2 ;
	m_pBtnAction[2] = &m_BtnAction3 ;
	m_pBtnAction[3] = &m_BtnAction4 ;
	m_pBtnAction[4] = &m_BtnAction5 ;
	m_pBtnAction[5] = &m_BtnAction6 ;
	m_pBtnAction[6] = &m_BtnAction7 ;
	m_pBtnAction[7] = &m_BtnAction8 ;
	m_pBtnAction[8] = &m_BtnAction9 ;
	m_pBtnAction[9] = &m_BtnAction10 ;

	m_pGrid[0] = &m_GriItem1 ;
	m_pGrid[1] = &m_GriItem2 ;

	m_pStaData10D64[0] = &m_StaData39E0 ;
	m_pStaData10D64[1] = &m_StaData3890 ;

	m_pStaHelp[0] = &m_StaHelp1 ;
	m_pStaHelp[1] = &m_StaHelp2 ;
	m_pStaHelp[2] = &m_StaHelp3 ;
	m_pStaHelp[3] = &m_StaHelp4 ;
	m_pStaHelp[4] = &m_StaHelp5 ;

	m_pBtnLink[0] = &m_BtnLink1 ;
	m_pBtnLink[1] = &m_BtnLink2 ;
	m_pBtnLink[2] = &m_BtnLink3 ;
	m_pBtnLink[3] = &m_BtnLink4 ;
}


void CDlgToDoList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 2333, m_StaHelpPage);
	DDX_Control(pDX, 3053, m_StaHelp5);
	DDX_Control(pDX, 3052, m_StaHelp4);
	DDX_Control(pDX, 3051, m_StaHelp3);
	DDX_Control(pDX, 2236, m_StaHelp2);
	DDX_Control(pDX, 3038, m_StaHelp1);
	DDX_Control(pDX, 2492, m_ImgAdvertisement);
	DDX_Control(pDX, 2502, m_BtnHelpPrev);
	DDX_Control(pDX, 2503, m_BtnHelpNext);
	DDX_Control(pDX, 1196, m_BtnLink4);
	DDX_Control(pDX, 1195, m_BtnLink3);
	DDX_Control(pDX, 1194, m_BtnLink2);
	DDX_Control(pDX, 1193, m_BtnLink1);
	DDX_Control(pDX, 2500, m_BtnAction9);
	DDX_Control(pDX, 2499, m_BtnAction8);
	DDX_Control(pDX, 2498, m_BtnAction7);
	DDX_Control(pDX, 2497, m_BtnAction6);
	DDX_Control(pDX, 2496, m_BtnAction5);
	DDX_Control(pDX, 2495, m_BtnAction4);
	DDX_Control(pDX, 2494, m_BtnAction3);
	DDX_Control(pDX, 2493, m_BtnAction2);
	DDX_Control(pDX, 2501, m_BtnAction10);
	DDX_Control(pDX, 2491, m_BtnAction1);
	DDX_Control(pDX, 1481, m_StaData3890);
	DDX_Control(pDX, 1479, m_StaData39E0);
	DDX_Control(pDX, 3050, m_BtnWeb);
	DDX_Control(pDX, 2490, m_GriItem2);
	DDX_Control(pDX, 2489, m_GriItem1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2487, m_BtnPrev);
	DDX_Control(pDX, 2488, m_BtnNext);
	DDX_Control(pDX, 3036, m_StaItem9);
	DDX_Control(pDX, 3035, m_StaItem8);
	DDX_Control(pDX, 3034, m_StaItem7);
	DDX_Control(pDX, 3033, m_StaItem6);
	DDX_Control(pDX, 3032, m_StaItem5);
	DDX_Control(pDX, 3031, m_StaItem4);
	DDX_Control(pDX, 3030, m_StaItem3);
	DDX_Control(pDX, 3029, m_StaItem2);
	DDX_Control(pDX, 3037, m_StaItem10);
	DDX_Control(pDX, 3028, m_StaItem1);
	DDX_Control(pDX, 3048, m_BtnCheck9);
	DDX_Control(pDX, 3047, m_BtnCheck8);
	DDX_Control(pDX, 3046, m_BtnCheck7);
	DDX_Control(pDX, 3045, m_BtnCheck6);
	DDX_Control(pDX, 3044, m_BtnCheck5);
	DDX_Control(pDX, 3043, m_BtnCheck4);
	DDX_Control(pDX, 3042, m_BtnCheck3);
	DDX_Control(pDX, 3041, m_BtnCheck2);
	DDX_Control(pDX, 3049, m_BtnCheck10);
	DDX_Control(pDX, 3040, m_BtnCheck1);
}


BEGIN_MESSAGE_MAP(CDlgToDoList, CMyDialog)
	ON_BN_CLICKED(2488, OnBtnNext)
	ON_BN_CLICKED(2487, OnBtnPrev)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_WM_WINDOWPOSCHANGED()
	ON_WM_MOVE()
	ON_BN_CLICKED(2503, OnBtnHelpNext)
	ON_BN_CLICKED(2502, OnBtnHelpPrev)
END_MESSAGE_MAP()

BOOL CDlgToDoList::Show()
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
		pShowAni->Show ( 1, m_Pnt.x + 0x200, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPrev.IsWindowEnabled () )
			m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnNext.IsWindowEnabled () )
			m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		int i;
		for ( i = 0; i < TODOLIST_PAGE_AMOUNT; i++ )
		{
			m_pStaItem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnCheck[i]->IsWindowEnabled () )
				m_pBtnCheck[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnAction[i]->IsWindowEnabled () )
				m_pBtnAction[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_ImgAdvertisement.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( i = 0; i < TODOLIST_HELP_AMOUNT; i++ )
			m_pStaHelp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( i = 0; i < 4; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pBtnLink[i]->m_hWnd, rect ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			if ( ::PtInRect ( rect, pt ) )
				m_pBtnLink[i]->EnableWindow ( true ) ;
			else
				m_pBtnLink[i]->EnableWindow ( false ) ;
			if ( m_pBtnLink[i]->IsWindowEnabled () )
				m_pBtnLink[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_BtnHelpPrev.IsWindowEnabled () )
			m_BtnHelpPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHelpNext.IsWindowEnabled () )
			m_BtnHelpNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHelpPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;

		CPoint ptMouse ;
		::GetCursorPos ( &ptMouse ) ;
		for ( i = 0; i < TODOLIST_PAGE_AMOUNT; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pStaItem[i]->m_hWnd, rect ) ;
			if ( !::PtInRect ( rect, ptMouse ) )
				continue ;
			InstructInfo* pInfo = g_objHero.QueryInstruct ()->GetInfoC8ByIndex ( m_nPage * TODOLIST_PAGE_AMOUNT + i ) ;
			if ( pInfo == NULL || pInfo->strDesc.size () <= 0 )
				continue ;
			if ( _stricmp ( pInfo->strDesc.c_str (), "null" ) == 0 )
				continue ;
			CDlgToDoList::ScreenToClient ( rect ) ;
			ShowTipText ( pInfo->strDesc.c_str (), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
		}
	}
	return true ;
}

BOOL CDlgToDoList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "To_but_gb", 0, 0, "NULL", 0);
	m_BtnHelp.Init(rect.left, rect.top, "To_but_wh", 0, 0, "NULL", 0);
	int i;
	for ( i = 0; i < TODOLIST_PAGE_AMOUNT; i++ )
	{
		m_pStaItem[i]->Init(rect.left, rect.top, 2);
		m_pStaItem[i]->SetFontName(1);
		m_pBtnCheck[i]->Init(rect.left, rect.top, "To_but_gxan1", 0, 0, "NULL", 0);
		m_pBtnAction[i]->Init(rect.left, rect.top, NULL, 0, 0, "NULL", 0);
	}
	m_dwColorDone = strtol ( GameDataSetQuery()->GetStr ( 160950 ), NULL, 16 ) ;
	m_dwColorShut = strtol ( GameDataSetQuery()->GetStr ( 160949 ), NULL, 16 ) ;
	m_dwColorOpen = strtol ( GameDataSetQuery()->GetStr ( 160948 ), NULL, 16 ) ;
	m_BtnPrev.Init(rect.left, rect.top, "To_but_fyjts", 0, 0, "NULL", 0);
	m_BtnNext.Init(rect.left, rect.top, "To_but_fyjtx", 0, 0, "NULL", 0);
	m_GriItem1.Init(rect.left, rect.top, 1, 1, 0xC4);
	m_GriItem2.Init(rect.left, rect.top, 1, 1, 0xC5);
	m_StaData39E0.Init(rect.left, rect.top, 2);
	m_StaData3890.Init(rect.left, rect.top, 2);
	m_BtnWeb.Init(rect.left, rect.top, "", 0, 0, "NULL", 0);
	m_ImgAdvertisement.Init(rect.left, rect.top, ( char* )GameDataSetQuery()->GetStr ( 161282 ), 2, -1, "NULL");
	for ( i = 0; i < TODOLIST_HELP_AMOUNT; i++ )
	{
		m_pStaHelp[i]->Init(rect.left, rect.top, 2);
		m_pStaHelp[i]->SetFontName(1);
	}
	int nLinkTip[5] = { 161246, 161247, 161248, 161249, 0 } ;
	for ( i = 0; i < 4; i++ )
	{
		m_pBtnLink[i]->Init(rect.left, rect.top, "To_djyq", 0, 0, "NULL", 0);
		m_pBtnLink[i]->SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( nLinkTip[i] ), 0xFFFFFF ) ;
	}
	m_BtnHelpPrev.Init(rect.left, rect.top, "To_but_fyjts", 0, 0, "NULL", 0);
	m_BtnHelpNext.Init(rect.left, rect.top, "To_but_fyjtx", 0, 0, "NULL", 0);
	m_StaHelpPage.Init(rect.left, rect.top, 0);
	m_StaPage.Init(rect.left, rect.top, 0);
	m_strBg = "To_db_big" ;
	return TRUE;
}

void CDlgToDoList::ResetList()
{
	if ( !m_bCreated )
		return ;
	int i;
	for ( i = 0; i < TODOLIST_PAGE_AMOUNT; i++ )
	{
		m_pStaItem[i]->SetWindowText ( "" ) ;
		m_pBtnCheck[i]->ChangeImage ( "To_but_gx1" ) ;
		m_pBtnCheck[i]->EnableWindow ( false ) ;
		m_pBtnAction[i]->EnableWindow ( false ) ;
	}
	for ( i = 0; i < TODOLIST_HELP_AMOUNT; i++ )
		m_pStaHelp[i]->SetWindowText ( "" ) ;
	for ( i = 0; i < 4; i++ )
		m_pBtnLink[i]->EnableWindow ( false ) ;
	m_StaPage.SetWindowText ( NULL ) ;
	m_StaHelpPage.SetWindowText ( NULL ) ;
	m_BtnNext.EnableWindow ( false ) ;
	m_BtnPrev.EnableWindow ( false ) ;
	m_strAutoRun = "" ;
	m_nHelpPageAmount = 0 ;
}

void CDlgToDoList::Refresh()
{
	this->ResetList () ;
	this->ShowList () ;
	this->ShowHelpLines () ;
}

void CDlgToDoList::ShowHelpLines()
{
	if ( !m_bCreated )
		return ;
	int i;
	for ( i = 0; i < TODOLIST_HELP_AMOUNT; i++ )
		m_pStaHelp[i]->SetWindowText ( "" ) ;
	VECTOR_MYGAMEDATA_STRING setLine ;
	if ( !MyGameDataImpQuery ()->GetTodolistHelp ( setLine ) )
		return ;
	int nAmount = setLine.size () ;
	if ( nAmount <= 0 )
		return ;
	int nBegin = m_nHelpPage * TODOLIST_HELP_AMOUNT ;
	int nEnd = nAmount ;
	if ( nAmount - nBegin > TODOLIST_HELP_AMOUNT )
		nEnd = nBegin + TODOLIST_HELP_AMOUNT ;
	for ( i = nBegin; i < nEnd; i++ )
	{
		int nLine = i % TODOLIST_HELP_AMOUNT ;
		char szLine[256] = "" ;
		sprintf ( szLine, GameDataSetQuery()->GetStr ( 161269 ), m_nHelpPage * TODOLIST_HELP_AMOUNT + nLine + 1, setLine[i].c_str () ) ;
		m_pStaHelp[nLine]->SetWindowText ( szLine ) ;
	}
	if ( nAmount % TODOLIST_HELP_AMOUNT == 0 )
		m_nHelpPageAmount = nAmount / TODOLIST_HELP_AMOUNT ;
	else
		m_nHelpPageAmount = nAmount / TODOLIST_HELP_AMOUNT + 1 ;
	if ( m_nHelpPage == 0 )
		m_BtnHelpPrev.EnableWindow ( false ) ;
	else
		m_BtnHelpPrev.EnableWindow ( true ) ;
	if ( m_nHelpPageAmount > m_nHelpPage + 1 )
		m_BtnHelpNext.EnableWindow ( true ) ;
	else
		m_BtnHelpNext.EnableWindow ( false ) ;
	char szPage[256] = "" ;
	sprintf ( szPage, "%d/%d", m_nHelpPage + 1, m_nHelpPageAmount ) ;
	m_StaHelpPage.SetWindowText ( szPage ) ;
}

void CDlgToDoList::ShowList()
{
	if ( !m_bCreated )
		return ;
	int nBegin = m_nPage * TODOLIST_PAGE_AMOUNT ;
	int nEnd = g_objHero.QueryInstruct ()->GetInfoC8Amount () ;
	if ( nEnd - nBegin > TODOLIST_PAGE_AMOUNT )
		nEnd = nBegin + TODOLIST_PAGE_AMOUNT ;
	for ( int i = nBegin; i < nEnd; i++ )
	{
		int nLine = i % TODOLIST_PAGE_AMOUNT ;
		InstructInfo* pInfo = g_objHero.QueryInstruct ()->GetInfoC8ByIndex ( i ) ;
		if ( pInfo == NULL )
			continue ;
		m_pBtnCheck[i]->EnableWindow ( true ) ;
		const char* pszText = NULL ;
		if ( pInfo->dwFlag & TODOLIST_FLAG_MASK10 )
		{
			if ( ( pInfo->dwFlag & TODOLIST_FLAG_DONE ) && _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
			else if ( ( pInfo->dwFlag & ( TODOLIST_FLAG_OPEN | TODOLIST_FLAG_SHUT ) ) && _stricmp ( pInfo->strFalse.c_str (), "null" ) != 0 )
				pszText = pInfo->strFalse.c_str () ;
		}
		else if ( pInfo->dwFlag & TODOLIST_FLAG_MASK20 )
		{
			if ( _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
		}
		else if ( pInfo->dwFlag & TODOLIST_FLAG_MASK40 )
		{
			if ( _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
		}
		if ( pszText )
			m_pStaItem[nLine]->SetWindowText ( pszText ) ;
		if ( _stricmp ( pInfo->strBtnTitle.c_str (), "null" ) != 0 )
		{
			m_pBtnAction[nLine]->ChangeImage ( ( char* )pInfo->strBtnTitle.c_str () ) ;
			m_pBtnAction[nLine]->EnableWindow ( true ) ;
		}
		if ( pInfo->dwFlag & TODOLIST_FLAG_DONE )
		{
			m_pBtnCheck[nLine]->ChangeImage ( "To_but_gx2" ) ;
			m_pStaItem[nLine]->SetFontColor ( m_dwColorDone ) ;
		}
		else if ( pInfo->dwFlag & TODOLIST_FLAG_OPEN )
			m_pStaItem[nLine]->SetFontColor ( m_dwColorOpen ) ;
		else if ( pInfo->dwFlag & TODOLIST_FLAG_SHUT )
			m_pStaItem[nLine]->SetFontColor ( m_dwColorShut ) ;
	}
	int nAmount = g_objHero.QueryInstruct ()->GetInfoC8Amount () ;
	int nPageAmount ;
	if ( nAmount % TODOLIST_PAGE_AMOUNT == 0 )
		nPageAmount = nAmount / TODOLIST_PAGE_AMOUNT ;
	else
		nPageAmount = nAmount / TODOLIST_PAGE_AMOUNT + 1 ;
	if ( m_nPage == 0 )
		m_BtnPrev.EnableWindow ( false ) ;
	else
		m_BtnPrev.EnableWindow ( true ) ;
	if ( nPageAmount > m_nPage + 1 )
		m_BtnNext.EnableWindow ( true ) ;
	else
		m_BtnNext.EnableWindow ( false ) ;
	char szPage[256] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, nPageAmount ) ;
	m_StaPage.SetWindowText ( szPage ) ;
}

void CDlgToDoList::OnBtnNext()
{
	int nPage = m_nPage + 1 ;
	if ( g_objHero.QueryInstruct ()->GetInfoC8Amount () > nPage * TODOLIST_PAGE_AMOUNT )
	{
		m_nPage = nPage ;
		this->Refresh () ;
	}
}

void CDlgToDoList::OnBtnPrev()
{
	if ( m_nPage != 0 )
	{
		m_nPage-- ;
		this->Refresh () ;
	}
}

LRESULT CDlgToDoList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( m_bShow )
			CDlgToDoList::GetParent()->PostMessage(WM_MY_MESSAGE, 632, 0);
		if ( wParam )
		{
			m_nPage = 0 ;
			m_nHelpPage = 0 ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgToDoList::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		int i;
		for ( i = 0; i < TODOLIST_PAGE_AMOUNT; i++ )
		{
			if ( !m_pBtnAction[i]->IsMouseFocus () )
				continue ;
			InstructInfo* pInfo = g_objHero.QueryInstruct ()->GetInfoC8ByIndex ( m_nPage * TODOLIST_PAGE_AMOUNT + i ) ;
			if ( pInfo == NULL )
				continue ;
			switch ( pInfo->ucBtnActionType )
			{
			case 1:
				this->OpenFeature ( pInfo->usDlgID ) ;
				break ;
			case 2:
				m_strAutoRun.assign ( pInfo->strAutoRunTitle, 0, std::string::npos ) ;
				CDlgToDoList::GetParent()->PostMessage(WM_MY_MESSAGE, 634, 0);
				break ;
			case 3:
				CDlgToDoList::GetParent()->PostMessage(WM_MY_MESSAGE, 695, 0);
				break ;
			default:
				break ;
			}
			return CMyDialog::PreTranslateMessage(pMsg);
		}
		for ( i = 0; i < 4; i++ )
		{
			if ( m_pBtnLink[i]->IsWindowEnabled () && m_pBtnLink[i]->IsMouseFocus () )
			{
				int nLinkPage[4] = { 161250, 161251, 161252, 161253 } ;
				CDlgToDoList::GetParent()->PostMessage(WM_MY_MESSAGE, 633, nLinkPage[i]);
				return CMyDialog::PreTranslateMessage(pMsg);
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgToDoList::OpenFeature(unsigned short usDlgID)
{
	FeatureHubQuery ()->OpenFeatureDialog ( usDlgID ) ;
}

void CDlgToDoList::OnBtnHelpNext()
{
	if ( m_nHelpPage + 1 < m_nHelpPageAmount )
	{
		m_nHelpPage++ ;
		this->ShowHelpLines () ;
	}
}

void CDlgToDoList::OnBtnHelpPrev()
{
	if ( m_nHelpPage > 0 )
	{
		m_nHelpPage-- ;
		this->ShowHelpLines () ;
	}
}

void CDlgToDoList::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgToDoList::OnBtnHelp()
{
}

void CDlgToDoList::OnWindowPosChanged(WINDOWPOS FAR* lpwndpos)
{
	CMyDialog::OnWindowPosChanged(lpwndpos);
}
