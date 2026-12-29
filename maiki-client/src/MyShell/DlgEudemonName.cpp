#include "stdafx.h"
#include "myshell.h"
#include "DlgEudemonName.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "Item.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;
extern CFont*	g_pGameFont ;

CDlgEudemonName::CDlgEudemonName(CWnd* pParent )
	: CMyDialog(CDlgEudemonName::IDD, pParent)
{
	m_dwPetType = 0 ;
	m_dwMsgTime = 0 ;
	m_dwHideTime = 0 ;
	m_nResult[0] = 0 ;
	m_nResult[1] = 0 ;
	m_nMsgType = 0 ;
}


void CDlgEudemonName::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3300, m_StaTitle);
	DDX_Control(pDX, 2344, m_StaTip);
	DDX_Control(pDX, 2343, m_StaMsg);
	DDX_Control(pDX, 3303, m_ImgEud2);
	DDX_Control(pDX, 3302, m_ImgEud1);
	DDX_Control(pDX, 2230, m_ImgBg);
	DDX_Control(pDX, 1094, m_EdtName2);
	DDX_Control(pDX, 1093, m_EdtName1);
	DDX_Control(pDX, 1114, m_BtnConfirm);
	DDX_Control(pDX, 3301, m_BtnNoName);
}


BEGIN_MESSAGE_MAP(CDlgEudemonName, CMyDialog)
	ON_BN_CLICKED(1114, OnBtnConfirm)
	ON_BN_CLICKED(3301, OnBtnNoName)
END_MESSAGE_MAP()

BOOL CDlgEudemonName::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CMyDialog::AddTopDlg ( this ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	this->MoveWindow ( 0, 0, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), true ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 2 ) ;
	m_StaTitle.SetFontName ( 1 ) ;
	m_StaTitle.SetFontColor ( 0xFF00FF00 ) ;
	m_StaMsg.Init ( rect.left, rect.top, 2 ) ;
	m_StaMsg.SetFontName ( 1 ) ;
	m_StaMsg.SetFontColor ( 0xFFFF0000 ) ;
	m_StaTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontColor ( 0xFFFFFF00 ) ;
	m_ImgEud2.Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
	m_ImgEud1.Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
	m_ImgBg.Init ( rect.left, rect.top, "pet_kirsen_BG", 2, -1, "NULL" ) ;
	m_EdtName2.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtName2.m_hWnd, EM_LIMITTEXT, 15, 0 ) ;
	m_EdtName2.SetFontColor ( 0xFFFFFF00 ) ;
	m_EdtName1.Init ( rect.left, rect.top, 0, NULL, 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtName1.m_hWnd, EM_LIMITTEXT, 15, 0 ) ;
	m_EdtName1.SetFontColor ( 0xFFFFFF00 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "pet_kirsen_confirm", 0, 0, "NULL", 2 ) ;
	m_BtnNoName.Init ( rect.left, rect.top, "pet_kirsen_bqmzzjks", 0, 0, "NULL", 2 ) ;

	m_strBg = "xrbg";
	return TRUE;
}

BOOL CDlgEudemonName::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	if ( m_dwHideTime > 0 )
	{
		DWORD dwElapsed = TimeGet () - m_dwHideTime ;
		if ( dwElapsed <= 2000 )
		{
			int nAlpha = ( int )( ( 1.0f - ( double )dwElapsed * 0.0005f ) * 255.0f ) ;
			if ( nAlpha == 0 )
				return true ;
			this->ShowBg ( 0, 0, nAlpha ) ;
			return true ;
		}
		m_dwHideTime = 0 ;
		::PostCmd ( CMD_NORMAL + 488, 0 ) ;
		return true ;
	}
	this->ShowBg ( 0, 0, 0 ) ;
	m_ImgBg.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgEud2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgEud1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_dwMsgTime > 0 )
	{
		if ( TimeGet () - m_dwMsgTime < 2500 )
		{
			m_dwMsgColor += 0x600 ;
			if ( m_dwMsgColor > 0xFFFFA000 )
				m_dwMsgColor = 0xFFFF0000 ;
			m_StaMsg.SetFontColor ( m_dwMsgColor ) ;
		}
		else
		{
			m_StaMsg.SetFontColor ( 0xFFFF0000 ) ;
			m_dwMsgTime = 0 ;
		}
	}
	m_StaMsg.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtName2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtName1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnNoName.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rcEud1 ;
	::GetWindowRect ( m_ImgEud1.m_hWnd, rcEud1 ) ;
	this->ScreenToClient ( rcEud1 ) ;
	CMyPos posPet ;
	posPet.x = m_Pnt.x + rcEud1.left ;
	posPet.y = m_Pnt.y + rcEud1.top ;
	m_SimpleRole.ShowPet ( m_dwPetType % 10000, posPet, 0, 0, 0, 1.0f ) ;
	CRect rcEud2 ;
	::GetWindowRect ( m_ImgEud2.m_hWnd, rcEud2 ) ;
	this->ScreenToClient ( rcEud2 ) ;
	posPet.x = m_Pnt.x + rcEud2.left ;
	posPet.y = m_Pnt.y + rcEud2.top ;
	m_SimpleRole.ShowPet ( m_dwPetType % 10000, posPet, 0, 0, 0, 1.0f ) ;

	if ( m_ImgEud1.IsMouseFocus () )
	{
		CItem* pItem = g_objHero.GetListItem ( 1, 0 ) ;
		if ( pItem != NULL )
			gpDlgShell->ShowMonsterMsg ( pItem, m_Pnt.x + rcEud1.left, m_Pnt.y + rcEud1.top ) ;
	}
	if ( m_ImgEud2.IsMouseFocus () )
	{
		CItem* pItem = g_objHero.GetListItem ( 0, 0 ) ;
		if ( pItem != NULL )
			gpDlgShell->ShowMonsterMsg ( pItem, m_Pnt.x + rcEud2.right + 279, m_Pnt.y + rcEud2.top ) ;
	}
	return true ;
}

void CDlgEudemonName::AfterCreate()
{
	if ( g_pGameFont )
	{
		::SendMessage ( m_EdtName1.m_hWnd, WM_SETFONT, ( WPARAM )g_pGameFont->GetSafeHandle (), 1 ) ;
		::SendMessage ( m_EdtName2.m_hWnd, WM_SETFONT, ( WPARAM )g_pGameFont->GetSafeHandle (), 1 ) ;
	}
}

BOOL CDlgEudemonName::IsCaptureKey()
{
	if ( m_bShow )
	{
		if ( CWnd::FromHandle ( ::GetFocus () ) == &m_EdtName1 )
			return true ;
		if ( CWnd::FromHandle ( ::GetFocus () ) == &m_EdtName2 )
			return true ;
	}
	return false ;
}

LRESULT CDlgEudemonName::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
			this->Reset () ;
		else
			m_SimpleRole.Reset () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgEudemonName::Reset()
{
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127703 ) ) ;
	m_StaMsg.SetWindowText ( "" ) ;
	m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 127704 ) ) ;
	m_EdtName2.SetWindowText ( GameDataSetQuery()->GetStr ( 127705 ) ) ;
	m_EdtName2.SetClearOnInput ( 1 ) ;
	m_EdtName1.SetWindowText ( GameDataSetQuery()->GetStr ( 127705 ) ) ;
	m_EdtName1.SetClearOnInput ( 1 ) ;
	m_EdtName2.SetFocus () ;
	CItem* pItem = g_objHero.GetListItem ( 0, 0 ) ;
	if ( pItem != NULL )
		m_dwPetType = pItem->GetTypeID () ;
	m_dwMsgTime = 0 ;
	m_dwHideTime = 0 ;
	m_nResult[0] = 0 ;
	m_nResult[1] = 0 ;
	m_nMsgType = 0 ;
	m_dwMsgColor = 0xFFFF0000 ;
	m_EdtName1.EnableWindow ( true ) ;
	m_EdtName2.EnableWindow ( true ) ;
	m_BtnNoName.EnableWindow ( true ) ;
	m_BtnConfirm.EnableWindow ( true ) ;
}

void CDlgEudemonName::SetMsg(const char* pszMsg, int nType)
{
	if ( m_nMsgType == nType && nType != 0 )
	{
		if ( nType == 1 )
		{
			CString str ( "" ) ;
			m_StaMsg.GetWindowText ( str ) ;
			str += "\n" ;
			str += pszMsg ;
			m_StaMsg.SetWindowText ( str ) ;
		}
	}
	else
	{
		m_StaMsg.SetWindowText ( pszMsg ) ;
		m_nMsgType = nType ;
	}
	m_dwMsgTime = TimeGet () ;
}

void CDlgEudemonName::OnBtnConfirm()
{
	m_StaMsg.SetWindowText ( "" ) ;
	char szName1[256] = "" ;
	char szName2[256] = "" ;
	m_nMsgType = 0 ;
	m_nResult[0] = 0 ;
	m_nResult[1] = 0 ;
	m_EdtName1.GetWindowText ( szName1, 256 ) ;
	m_EdtName2.GetWindowText ( szName2, 256 ) ;
	if ( !StringCheck ( szName1 ) || !StringCheck ( szName2 ) )
	{
		this->SetMsg ( GameDataSetQuery()->GetStr ( 10802 ), 0 ) ;
		return ;
	}
	bool bName1 = ( !m_EdtName1.IsClearOnInput () && strlen ( szName1 ) != 0 ) ;
	bool bName2 = ( !m_EdtName2.IsClearOnInput () && strlen ( szName2 ) != 0 ) ;
	if ( !bName1 )
	{
		if ( !bName2 )
		{
			this->SetMsg ( GameDataSetQuery()->GetStr ( 127709 ), 0 ) ;
			return ;
		}
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127943 ), 1 ) ;
		this->SetMsg ( szMsg, 1 ) ;
	}
	else
	{
		CItem* pItem = g_objHero.GetListItem ( 1, 0 ) ;
		if ( pItem != NULL )
			g_objHero.RenameEudenmon ( pItem->GetID (), szName1 ) ;
	}
	if ( bName2 )
	{
		CItem* pItem = g_objHero.GetListItem ( 0, 0 ) ;
		if ( pItem == NULL )
			return ;
		g_objHero.RenameEudenmon ( pItem->GetID (), szName2 ) ;
	}
	else
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127943 ), 2 ) ;
		this->SetMsg ( szMsg, 1 ) ;
	}
}

void CDlgEudemonName::OnBtnNoName()
{
	::PostCmd ( CMD_NORMAL + 488, -1 ) ;
}

void CDlgEudemonName::HideNames()
{
	m_EdtName1.EnableWindow ( false ) ;
	m_EdtName2.EnableWindow ( false ) ;
	m_BtnNoName.EnableWindow ( false ) ;
	m_BtnConfirm.EnableWindow ( false ) ;
	m_dwHideTime = TimeGet () ;
}

void CDlgEudemonName::ShowBg(int x, int y, int nAlpha)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pAni == NULL )
		return ;
	CRect rcStrip ( 0, 0, 32, 32 ) ;
	CRect rcBlock ( 0, 0, 512, 512 ) ;
	pAni->ShowEx ( 2, 0, 0, rcStrip, 1024, 128, nAlpha, 0 ) ;
	pAni->ShowEx ( 0, 0, 128, rcBlock, 512, 512, nAlpha, 0 ) ;
	pAni->ShowEx ( 1, 512, 128, rcBlock, 512, 512, nAlpha, 0 ) ;
	pAni->ShowEx ( 2, 0, 640, rcStrip, 1024, 128, nAlpha, 0 ) ;
}

void CDlgEudemonName::SetResult(int nIndex, int nResult)
{
	if ( nIndex > 1 || nIndex < 0 )
		return ;
	m_nResult[nIndex] = nResult ;
	if ( nResult != 0 )
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 127942 ), nIndex + 1 ) ;
		this->SetMsg ( szMsg, 1 ) ;
	}
	if ( m_nResult[0] != 0 && m_nResult[1] != 0 )
		::PostCmd ( CMD_NORMAL + 488, -1 ) ;
}
