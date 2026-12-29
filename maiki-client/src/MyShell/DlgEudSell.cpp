#include "stdafx.h"
#include "myshell.h"
#include "DlgEudSell.h"

#include "Hero.h"
#include "Counsellor.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudSell::CDlgEudSell(CWnd* pParent )
	: CMyDialog(CDlgEudSell::IDD, pParent)
{
}


void CDlgEudSell::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1477, m_StaMoney4);
	DDX_Control(pDX, 1476, m_StaMoney3);
	DDX_Control(pDX, 1475, m_StaMoney2);
	DDX_Control(pDX, 1474, m_StaMoney1);
	DDX_Control(pDX, 1292, m_ImgMoney3);
	DDX_Control(pDX, 1290, m_ImgMoney2);
	DDX_Control(pDX, 1116, m_ImgMoney1);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1695, m_StaInfo);
	DDX_Control(pDX, 1864, m_StaPortrait);
	DDX_Control(pDX, 1528, m_ImgCrown);
	DDX_Control(pDX, 1115, m_BtnTurnR);
	DDX_Control(pDX, 1114, m_BtnOK);
	DDX_Control(pDX, 1463, m_BtnTurnL);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgEudSell, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnOK)
END_MESSAGE_MAP()

LRESULT CDlgEudSell::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudSell::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	m_nSlideFrom = 0 ;
	CMyDialog::GetDlgRect(rect);
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129075 ) ) ;
	m_StaName.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontType ( 2 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;
	m_StaInfo.SetFontSize ( 7, 14 ) ;
	m_StaInfo.SetLineHeight ( 22 ) ;
	m_StaPortrait.Init ( rect.left, rect.top, 1, "PetVrBg", "NULL", 0 ) ;
	m_StaPortrait.InsertImage () ;
	CRect rcPortrait ;
	::GetWindowRect ( m_StaPortrait.m_hWnd, rcPortrait ) ;
	m_nPetX = rcPortrait.left - rect.left ;
	m_nPetY = rcPortrait.top - rect.top ;
	m_ImgCrown.Init ( rect.left, rect.top, "PetStyle01", 2, -1, "NULL" ) ;
	m_BtnTurnR.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnOK.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnTurnL.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_StaMoney4.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaMoney3.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaMoney2.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaMoney1.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_ImgMoney3.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgMoney2.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_ImgMoney1.Init ( rect.left, rect.top, NULL, 2, -1, "NULL" ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgEudSell::Reset()
{
	if ( !m_bCreated )
		return ;
	m_btMode = 0 ;
	m_bQueried = 0 ;
	m_nAngle = 0 ;
	m_btTurn = 0 ;
	m_idIcon = 0 ;
	m_idEudemon = 0 ;
	m_SimpleRole.Reset () ;
	m_BtnTurnR.EnableWindow ( false ) ;
	m_BtnTurnL.EnableWindow ( false ) ;
	m_StaName.SetWindowText ( "" ) ;
	std::string str = GameDataSetQuery()->GetStr ( 129091 ) ;
	CMyShellApp::StringChange ( str.c_str (), 0 ) ;
	m_StaInfo.SetWindowText ( str.c_str () ) ;
}

void CDlgEudSell::SetMode(BYTE btMode)
{
	if ( !m_bCreated )
		return ;
	if ( btMode == 0 )
	{
		m_btMode = 0 ;
		std::string str = GameDataSetQuery()->GetStr ( 129092 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
	}
	else if ( btMode == 1 )
	{
		m_btMode = 2 ;
		std::string str = GameDataSetQuery()->GetStr ( 129093 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
	}
	else if ( btMode == 2 )
	{
		m_btMode = 1 ;
		char szText[128] = "" ;
		m_StaName.GetWindowText ( szText, 128 ) ;
		sprintf ( szText, "%u", g_objHero.GetData624C ()[5] ) ;
		m_StaMoney2.SetWindowText ( szText ) ;
		CItem* pItem = g_objHero.GetItem ( m_idEudemon, true ) ;
		m_StaMoney1.SetWindowText ( pItem ? pItem->GetMonsterName () : szText ) ;
		std::string str = GameDataSetQuery()->GetStr ( 129094 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
		DWORD dwFee ;
		if ( g_objHero.GetData624C ()[4] == 1 )
		{
			m_ImgMoney3.InsertImage ( "PublicBtnMoney04", 0, 0, 0, 0xFF ) ;
			m_ImgMoney2.InsertImage ( "PublicBtnMoney04", 0, 0, 0, 0xFF ) ;
			m_ImgMoney1.InsertImage ( "PublicBtnMoney04", 0, 0, 0, 0xFF ) ;
			dwFee = g_objHero.GetData624C ()[5] / 100 * 3 > 3 ? g_objHero.GetData624C ()[5] / 100 * 3 : 3 ;
		}
		else
		{
			m_ImgMoney3.InsertImage ( "PublicBtnMoney01", 0, 0, 0, 0xFF ) ;
			m_ImgMoney2.InsertImage ( "PublicBtnMoney01", 0, 0, 0, 0xFF ) ;
			m_ImgMoney1.InsertImage ( "PublicBtnMoney01", 0, 0, 0, 0xFF ) ;
			dwFee = g_objHero.GetData624C ()[5] / 100 * 3 > 24000 ? g_objHero.GetData624C ()[5] / 100 * 3 : 24000 ;
		}
		sprintf ( szText, "%d", dwFee ) ;
		m_StaMoney3.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", g_objHero.GetData624C ()[5] - dwFee ) ;
		m_StaMoney4.SetWindowText ( szText ) ;
	}
}

void CDlgEudSell::OnBtnOK()
{
	if ( m_btMode == 0 )
	{
		CItem* pItem = g_objHero.GetItem ( m_idEudemon, true ) ;
		if ( !pItem )
			return ;
		if ( g_objHero.HasIdData1A30 ( pItem ) )
		{
			::PostCmd ( CMD_NORMAL + 197, 127313 ) ;
			this->EnableWindow ( false ) ;
			return ;
		}
		g_objHero.SendDataArray63 ( m_idEudemon, 1 ) ;
		return ;
	}
	if ( m_btMode == 1 )
	{
		CItem* pItem = g_objHero.GetItem ( m_idEudemon, true ) ;
		if ( pItem && ( pItem->GetData2E4 ( 7 ) & 8 ) )
		{
			::PostMessage ( CDlgEudSell::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x17A, 0 ) ;
			this->Reset () ;
			return ;
		}
		if ( g_objHero.HasIdData1A30 ( pItem ) )
		{
			::PostCmd ( CMD_NORMAL + 197, 127313 ) ;
			this->EnableWindow ( false ) ;
			this->Reset () ;
			return ;
		}
		if ( !m_bQueried )
		{
			m_bQueried = 1 ;
			g_objHero.SendDataArray65 () ;
		}
	}
	this->Reset () ;
}

void CDlgEudSell::InsertEudemon(OBJID idItem)
{
	if ( !m_bCreated )
		return ;
	if ( m_idEudemon && m_btMode )
		return ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( !pItem )
		return ;
	if ( pItem->GetData28 () > 0 )
	{
		std::string str = GameDataSetQuery()->GetStr ( 143201 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
		return ;
	}
	CCounsellor* pCounsellor = CounsellorQuery () ;
	COUNSELLOR_INFO* pInfo = pCounsellor->GetActive ( pItem->GetID () ) ;
	if ( pInfo )
	{
		::PostMessage ( CDlgEudSell::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x284, pInfo->nType / 10 ) ;
		return ;
	}
	if ( g_objHero.GetMoney () < 10000 )
	{
		std::string str = GameDataSetQuery()->GetStr ( 129095 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
		return ;
	}
	if ( pItem->GetData2E4 ( 7 ) & 8 )
	{
		::PostMessage ( CDlgEudSell::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x17A, 0 ) ;
		return ;
	}
	if ( pItem->GetOriginalAmountLimit () == 0 )
	{
		std::string str = GameDataSetQuery()->GetStr ( 160163 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaInfo.SetWindowText ( str.c_str () ) ;
		m_idEudemon = 0 ;
		return ;
	}
	m_bQueried = 0 ;
	m_idEudemon = idItem ;
	m_StaName.SetWindowText ( pItem->GetName () ) ;
	m_ImgCrown.SetCurFrame ( pItem->GetGem1 () - 1 ) ;
	m_BtnTurnR.EnableWindow ( true ) ;
	m_BtnTurnL.EnableWindow ( true ) ;
	std::string str = GameDataSetQuery()->GetStr ( 129096 ) ;
	CMyShellApp::StringChange ( str.c_str (), 0 ) ;
	m_StaInfo.SetWindowText ( str.c_str () ) ;
}

BOOL CDlgEudSell::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	m_StaPortrait.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_idEudemon )
	{
		CItem* pItem = g_objHero.GetItem ( m_idEudemon, true ) ;
		if ( pItem )
		{
			if ( m_btTurn == 1 )
				m_nAngle = ( m_nAngle - 10 ) % 360 ;
			else if ( m_btTurn == 2 )
				m_nAngle = ( m_nAngle + 10 ) % 360 ;
			CMyPos posPet ;
			posPet.x = m_nPetX + m_Pnt.x ;
			posPet.y = m_nPetY + m_Pnt.y ;
			m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, m_nAngle, 0, 0, 1.0f ) ;
			m_BtnTurnR.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnTurnL.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_ImgCrown.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnOK.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_btMode == 1 )
	{
		m_StaMoney4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMoney3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMoney2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMoney1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMoney1.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

BOOL CDlgEudSell::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		m_btTurn = 0 ;
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	if ( pMsg->message != WM_LBUTTONDOWN )
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	CRect rc ;
	if ( m_idIcon )
	{
		BOOL bOutside = TRUE ;
		::GetWindowRect ( m_BtnTurnR.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			bOutside = FALSE ;
		::GetWindowRect ( m_BtnOK.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			bOutside = FALSE ;
		::GetWindowRect ( m_BtnTurnL.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			bOutside = FALSE ;
		::GetWindowRect ( m_BtnHelp.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			bOutside = FALSE ;
		::GetWindowRect ( m_BtnClose.m_hWnd, rc ) ;
		if ( ::PtInRect ( rc, pt ) )
			bOutside = FALSE ;
		::GetWindowRect ( m_BtnCancel.m_hWnd, rc ) ;
		if ( !::PtInRect ( rc, pt ) && bOutside )
		{
			m_idIcon = 0 ;
			::PostMessage ( CDlgEudSell::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x13, 0x7C ) ;
		}
	}
	::GetWindowRect ( m_BtnTurnL.m_hWnd, rc ) ;
	if ( ::PtInRect ( rc, pt ) )
	{
		m_btTurn = 1 ;
		return CMyDialog::PreTranslateMessage ( pMsg ) ;
	}
	::GetWindowRect ( m_BtnTurnR.m_hWnd, rc ) ;
	if ( ::PtInRect ( rc, pt ) )
		m_btTurn = 2 ;
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudSell::OnCancel()
{
	this->OnBtnClose () ;
}

void CDlgEudSell::OnBtnCancel()
{
	this->OnCancel () ;
}

void CDlgEudSell::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEudSell::OnBtnHelp()
{
}
