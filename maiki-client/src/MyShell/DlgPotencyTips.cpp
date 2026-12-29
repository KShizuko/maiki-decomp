#include "stdafx.h"
#include "myshell.h"
#include "DlgPotencyTips.h"

#include "Hero.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	PT_MSG_0CD			= 0x0CD ;
const int	PT_MSG_1CC			= 0x1CC ;
const int	PT_MSG_1F4			= 0x1F4 ;
const int	PT_MSG_288			= 0x288 ;
const int	PT_MSG_289			= 0x289 ;
const int	PT_MSG_28A			= 0x28A ;

CDlgPotencyTips::CDlgPotencyTips(CWnd* pParent )
	: CMyDialog(CDlgPotencyTips::IDD, pParent)
{
	m_nMode			= 0 ;
	m_nPageLines	= 0 ;
	m_dwColorHead	= 0xAA9648 ;
	m_dwColorText	= 0xFFB400 ;
	m_nTopic		= -1 ;
	m_pStaRow[0] = &m_StaEquip ;
	m_pStaRow[1] = &m_StaPetOut ;
	m_pStaRow[2] = &m_StaCounsellor ;
	m_pStaRow[3] = &m_StaMentor ;
	m_pStaRow[4] = &m_StaNobility ;
	m_pStaRow[5] = &m_StaFamily ;
	m_pStaRow[6] = &m_StaLegionRow ;
	m_pStaRow[7] = &m_StaCastle ;
	m_pStaRow[8] = &m_StaDomain ;
	m_pStaRow[9] = &m_StaOther ;
	m_pBtnRow[0] = &m_BtnDetail1 ;
	m_pBtnRow[1] = &m_BtnDetail2 ;
	m_pBtnRow[2] = &m_BtnDetail3 ;
	m_pBtnRow[3] = &m_BtnDetail4 ;
	m_pBtnRow[4] = &m_BtnDetail5 ;
	m_pBtnRow[5] = &m_BtnDetail6 ;
	m_pBtnRow[6] = &m_BtnDetail7 ;
	m_pBtnRow[7] = &m_BtnDetail10 ;
	m_pBtnRow[8] = &m_BtnDetail8 ;
	m_pBtnRow[9] = &m_BtnDetail9 ;
}


void CDlgPotencyTips::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3261, m_StaCastle);
	DDX_Control(pDX, 3048, m_BtnDetail10);
	DDX_Control(pDX, 1541, m_BtnAnchor);
	DDX_Control(pDX, 1537, m_BtnTotem);
	DDX_Control(pDX, 1540, m_BtnContribute);
	DDX_Control(pDX, 1539, m_BtnLegion);
	DDX_Control(pDX, 3259, m_StaPage);
	DDX_Control(pDX, 3260, m_BtnPageL);
	DDX_Control(pDX, 3258, m_BtnPageR);
	DDX_Control(pDX, 1538, m_BtnReturn);
	DDX_Control(pDX, 1193, m_BtnFunction);
	DDX_Control(pDX, 3252, m_StaMentor);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 3255, m_StaLegionRow);
	DDX_Control(pDX, 3257, m_StaOther);
	DDX_Control(pDX, 3253, m_StaNobility);
	DDX_Control(pDX, 3256, m_StaDomain);
	DDX_Control(pDX, 3254, m_StaFamily);
	DDX_Control(pDX, 3251, m_StaCounsellor);
	DDX_Control(pDX, 3249, m_StaEquip);
	DDX_Control(pDX, 3250, m_StaPetOut);
	DDX_Control(pDX, 3247, m_StaBaseText);
	DDX_Control(pDX, 3246, m_StaBase);
	DDX_Control(pDX, 3248, m_StaChange);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1536, m_BtnDetail9);
	DDX_Control(pDX, 1535, m_BtnDetail8);
	DDX_Control(pDX, 1534, m_BtnDetail7);
	DDX_Control(pDX, 1533, m_BtnDetail6);
	DDX_Control(pDX, 1532, m_BtnDetail5);
	DDX_Control(pDX, 1531, m_BtnDetail4);
	DDX_Control(pDX, 1530, m_BtnDetail3);
	DDX_Control(pDX, 1529, m_BtnDetail2);
	DDX_Control(pDX, 1528, m_BtnDetail1);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgPotencyTips, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1193, OnBtnFunction)
	ON_BN_CLICKED(3258, OnBtnPageR)
	ON_BN_CLICKED(3260, OnBtnPageL)
	ON_BN_CLICKED(1538, OnBtnReturn)
	ON_BN_CLICKED(1539, OnBtnLegion)
	ON_BN_CLICKED(1537, OnBtnTotem)
	ON_BN_CLICKED(1540, OnBtnContribute)
END_MESSAGE_MAP()

BOOL CDlgPotencyTips::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161318 ) ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;

	m_StaBase.Init ( rect.left, rect.top ) ;
	m_StaBase.SetFontColor ( m_dwColorHead ) ;
	m_StaBase.SetWindowText ( GameDataSetQuery()->GetStr ( 161319 ) ) ;
	m_StaBaseText.Init ( rect.left, rect.top ) ;
	m_StaBaseText.SetFontColor ( m_dwColorText ) ;
	m_StaBaseText.SetWindowText ( GameDataSetQuery()->GetStr ( 161320 ) ) ;
	m_StaChange.Init ( rect.left, rect.top ) ;
	m_StaChange.SetFontColor ( m_dwColorHead ) ;
	m_StaChange.SetWindowText ( GameDataSetQuery()->GetStr ( 161321 ) ) ;

	int nRowStr[POTENCYTIPS_ROWS] = { 161322, 161323, 161324, 161325, 161326, 161327, 161328, 161366, 161329, 161330 } ;
	for ( int i = 0 ; i < POTENCYTIPS_ROWS ; i++ )
	{
		m_pStaRow[i]->Init ( rect.left, rect.top ) ;
		m_pStaRow[i]->SetFontColor ( m_dwColorText ) ;
		m_pStaRow[i]->SetWindowText ( GameDataSetQuery()->GetStr ( nRowStr[i] ) ) ;
		m_pBtnRow[i]->Init ( rect.left, rect.top, "PetDetail" ) ;
	}
	m_BtnAnchor.Init ( rect.left, rect.top, "" ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "return" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnFunction.Init ( rect.left, rect.top, "" ) ;
	m_StaPage.Init ( rect.left, rect.top ) ;
	m_BtnTotem.Init ( rect.left, rect.top, "bat_totempetbtn" ) ;
	m_BtnLegion.Init ( rect.left, rect.top, "PetDetail" ) ;
	m_BtnContribute.Init ( rect.left, rect.top, "bat_contributeBtn" ) ;

	m_nPageLines = strtol ( GameDataSetQuery()->GetStr ( 161331 ), NULL, 10 ) ;
	if ( m_nPageLines == 0 )
		m_nPageLines = 15 ;

	m_strBg = "EudBattleLev";
	return TRUE;
}

BOOL CDlgPotencyTips::Show()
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

		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaBase.IsWindowEnabled () )
			m_StaBase.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaBaseText.IsWindowEnabled () )
			m_StaBaseText.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaChange.IsWindowEnabled () )
			m_StaChange.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageL.IsWindowEnabled () )
			m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageR.IsWindowEnabled () )
			m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAnchor.IsWindowEnabled () )
			m_BtnAnchor.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnReturn.IsWindowEnabled () )
			m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnFunction.IsWindowEnabled () )
			m_BtnFunction.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnTotem.IsWindowEnabled () )
			m_BtnTotem.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnLegion.IsWindowEnabled () )
			m_BtnLegion.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnContribute.IsWindowEnabled () )
			m_BtnContribute.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < POTENCYTIPS_ROWS ; i++ )
		{
			if ( m_pStaRow[i]->IsWindowEnabled () )
				m_pStaRow[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnRow[i]->IsWindowEnabled () )
				m_pBtnRow[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_nMode == 1 && m_nTopic >= 0 && m_nTopic <= 9 )
		{
			CRect rcAnchor ;
			m_BtnAnchor.GetWindowRect ( rcAnchor ) ;
			CDlgPotencyTips::ScreenToClient ( rcAnchor ) ;
			this->ShowLines ( m_Pnt.x + rcAnchor.left, m_Pnt.y + rcAnchor.top ) ;
		}
	}
	return true ;
}

LRESULT CDlgPotencyTips::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		m_nPage = 0 ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgPotencyTips::Refresh()
{
	if ( !m_bCreated )
		return ;
	m_StaPage.SetWindowText ( NULL ) ;
	BOOL bOverview = ( m_nMode == 0 ) ;
	BOOL bTopic = ( m_nMode == 1 ) ;
	for ( int i = 0 ; i < POTENCYTIPS_ROWS ; i++ )
	{
		m_pBtnRow[i]->EnableWindow ( bOverview ) ;
		m_pStaRow[i]->EnableWindow ( bOverview ) ;
		m_StaBase.EnableWindow ( bOverview ) ;
		m_StaBaseText.EnableWindow ( bOverview ) ;
		m_StaChange.EnableWindow ( bOverview ) ;
	}
	m_BtnAnchor.EnableWindow ( bTopic ) ;
	m_BtnReturn.EnableWindow ( bTopic ) ;
	m_BtnPageR.EnableWindow ( false ) ;
	m_BtnPageL.EnableWindow ( false ) ;
	m_BtnTotem.EnableWindow ( false ) ;
	m_BtnLegion.EnableWindow ( false ) ;
	m_BtnContribute.EnableWindow ( false ) ;

	if ( m_nMode == 0 )
	{
		m_BtnFunction.ChangeImage ( "bat_assessbtn" ) ;
		m_BtnFunction.EnableWindow ( true ) ;
	}
	else if ( m_nMode == 1 && m_nTopic >= 0 && m_nTopic <= 9 )
	{
		std::string strBtn[POTENCYTIPS_ROWS] = { "bat_armattributeBtn", "bat_leavepetbtn", "bat_counsellorpetbtn", "null",
			"bat_chevaliBtn", "bat_familyinfoBtn", "bat_corpsinfobtn", "null", "null", "null" } ;
		if ( strBtn[m_nTopic] != "null" && strBtn[m_nTopic].size () > 0 )
		{
			std::string strName = strBtn[m_nTopic] ;
			m_BtnFunction.ChangeImage ( ( char * )strName.c_str () ) ;
			m_BtnFunction.EnableWindow ( true ) ;
		}
		else
			m_BtnFunction.EnableWindow ( false ) ;
		if ( m_nTopic == 6 && m_nPage == 0 )
		{
			m_BtnTotem.EnableWindow ( true ) ;
			m_BtnLegion.EnableWindow ( true ) ;
		}
		if ( m_nTopic == 4 && m_nPage == 0 )
			m_BtnContribute.EnableWindow ( true ) ;
	}
	m_BtnTotem.SetCurFrame ( 0 ) ;
	m_BtnReturn.SetCurFrame ( 0 ) ;
	m_BtnFunction.SetCurFrame ( 0 ) ;
	for ( int j = 0 ; j < POTENCYTIPS_ROWS ; j++ )
		m_pBtnRow[j]->SetCurFrame ( 0 ) ;
}

void CDlgPotencyTips::Set( int nMode, int nTopic )
{
	if ( nMode != 0 && nMode != 1 )
		return ;
	if ( nTopic < -1 || nTopic > 9 )
		return ;
	if ( nTopic != m_nTopic )
		m_nPage = 0 ;
	m_nMode = nMode ;
	m_nTopic = nTopic ;
	this->Refresh () ;
	if ( m_nMode == 0 )
		return ;
	if ( m_nMode == 1 )
	{
		DEQUE_MYGAMEDATA_STRING setLine ;
		if ( m_nTopic == 6 )
		{
			if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, g_objHero.GetDataEBC () ) )
				return ;
		}
		else
		{
			if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, 1 ) )
				return ;
		}
		int nAmount = setLine.size () ;
		int nPages ;
		if ( nAmount % m_nPageLines == 0 )
			nPages = nAmount / m_nPageLines ;
		else
			nPages = nAmount / m_nPageLines + 1 ;
		if ( m_nPage + 1 > 1 )
			m_BtnPageL.EnableWindow ( true ) ;
		if ( m_nPage + 1 < nPages )
			m_BtnPageR.EnableWindow ( true ) ;
		if ( nPages > 1 )
		{
			char szPage[128] = { 0 } ;
			sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
			m_StaPage.SetWindowText ( szPage ) ;
		}
	}
}

void CDlgPotencyTips::ShowLines( int x, int y )
{
	DEQUE_MYGAMEDATA_STRING setLine ;
	if ( m_nTopic == 6 )
	{
		if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, g_objHero.GetDataEBC () ) )
			return ;
	}
	else
	{
		if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, 1 ) )
			return ;
	}
	int nGap = atoi ( GameDataSetQuery()->GetStr ( 127481 ) ) ;
	if ( nGap == 0 )
		nGap = 3 ;
	int nSize = atoi ( GameDataSetQuery()->GetStr ( 127480 ) ) ;
	if ( nSize == 0 )
		nSize = 14 ;
	int nStart = m_nPage * m_nPageLines ;
	int nEnd ;
	if ( ( int )setLine.size () - nStart > m_nPageLines )
		nEnd = m_nPageLines + nStart ;
	else
		nEnd = setLine.size () ;
	for ( int i = nStart ; i < nEnd ; i++ )
	{
		char szLine[256] = "" ;
		strncpy ( szLine, setLine[i].c_str (), setLine[i].size () ) ;
		ShowColorText ( x, y, szLine, GameDataSetQuery()->GetStr ( 50000 ), nSize, 0 ) ;
		y += nSize + nGap ;
	}
}

BOOL CDlgPotencyTips::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0 ; i < POTENCYTIPS_ROWS ; i++ )
		{
			if ( m_pBtnRow[i]->IsWindowEnabled () && m_pBtnRow[i]->IsMouseFocus () )
			{
				m_nPage = 0 ;
				this->Set ( 1, i ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgPotencyTips::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgPotencyTips::OnBtnHelp()
{
}

void CDlgPotencyTips::OnBtnFunction()
{
	if ( m_nMode == 0 )
	{
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_0CD, 0x10001 ) ;
	}
	else if ( m_nMode == 1 )
	{
		if ( m_nTopic == 0 )
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_288, 0 ) ;
		else if ( m_nTopic == 1 )
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_289, 0 ) ;
		else if ( m_nTopic == 2 )
			::PostCmd ( CMD_NORMAL + 467, 0 ) ;
		else if ( m_nTopic == 4 )
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_1F4, 0 ) ;
		else if ( m_nTopic == 5 )
		{
			if ( g_objHero.GetDataDD8 ()->idLink == 0 )
			{
				::PostCmd ( CMD_NORMAL + 197, 161369 ) ;
				return ;
			}
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_28A, 0 ) ;
		}
		else if ( m_nTopic == 6 )
		{
			if ( g_objHero.GetSydicateID () == ID_NONE )
			{
				::PostCmd ( CMD_NORMAL + 197, 161332 ) ;
				return ;
			}
			g_objHero.SendAction2671 () ;
			::PostCmd ( CMD_NORMAL + 834, 0 ) ;
		}
	}
	this->EnableWindow ( false ) ;
}

void CDlgPotencyTips::OnBtnPageR()
{
	DEQUE_MYGAMEDATA_STRING setLine ;
	if ( m_nTopic == 6 )
	{
		if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, g_objHero.GetDataEBC () ) )
			return ;
	}
	else
	{
		if ( !MyGameDataImpQuery ()->GetBattleTutorial ( m_nTopic, setLine, 1 ) )
			return ;
	}
	int nAmount = setLine.size () ;
	int nPages ;
	if ( nAmount % m_nPageLines == 0 )
		nPages = nAmount / m_nPageLines ;
	else
		nPages = nAmount / m_nPageLines + 1 ;
	if ( m_nPage + 1 < nPages )
	{
		m_nPage = m_nPage + 1 ;
		this->Set ( m_nMode, m_nTopic ) ;
	}
}

void CDlgPotencyTips::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nPage-- ;
		this->Set ( m_nMode, m_nTopic ) ;
	}
}

void CDlgPotencyTips::OnBtnReturn()
{
	this->Set ( 0, -1 ) ;
}

void CDlgPotencyTips::OnBtnLegion()
{
	if ( g_objHero.GetSydicateID () == ID_NONE )
	{
		::PostCmd ( CMD_NORMAL + 197, 161333 ) ;
		return ;
	}
	g_objHero.ClearRecord2780 () ;
	g_objHero.SendName106 ( 1, 0 ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_1CC, 1 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgPotencyTips::OnBtnTotem()
{
	if ( g_objHero.GetSydicateID () == ID_NONE )
	{
		::PostCmd ( CMD_NORMAL + 197, 161334 ) ;
		return ;
	}
	::PostCmd ( CMD_NORMAL + 421, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgPotencyTips::OnBtnContribute()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, PT_MSG_1F4, 0 ) ;
}
