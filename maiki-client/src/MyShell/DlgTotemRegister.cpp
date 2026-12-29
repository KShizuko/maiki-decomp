#include "stdafx.h"
#include "myshell.h"
#include "DlgTotemRegister.h"
#include "Hero.h"
#include "SynTotem.h"
#include "Item.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTotemRegister::CDlgTotemRegister(CWnd* pParent )
	: CMyDialog(CDlgTotemRegister::IDD, pParent)
{
}


void CDlgTotemRegister::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2468, m_BtnSecret);
	DDX_Control(pDX, 2426, m_StaErase);
	DDX_Control(pDX, 2432, m_StaPetName);
	DDX_Control(pDX, 2425, m_StaRefused);
	DDX_Control(pDX, 2424, m_StaRegistered);
	DDX_Control(pDX, 2423, m_StaTotemType);
	DDX_Control(pDX, 2422, m_StaStar);
	DDX_Control(pDX, 2421, m_StaChoose);
	DDX_Control(pDX, 1259, m_BtnCancel2);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1456, m_ImgPet);
	DDX_Control(pDX, 1116, m_BtnClose);
	DDX_Control(pDX, 1115, m_BtnHelp);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgTotemRegister, CMyDialog)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1115, OnBtnHelp)
	ON_BN_CLICKED(1116, OnBtnClose)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1259, OnBtnCancel)
	ON_WM_TIMER()
	ON_BN_CLICKED(2468, OnBtnSecret)
END_MESSAGE_MAP()

LRESULT CDlgTotemRegister::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgTotemRegister::OnBtnOk()
{
	if ( m_idItem == 0 )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
	if ( pItem && pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127310 ) ;
		EnableWindow ( false ) ;
		return ;
	}
	if ( m_ucMode == 5 )
	{
		::PostCmd ( CMD_NORMAL + 423, m_idItem ) ;
		return ;
	}
	if ( m_ucMode == 2 )
	{
		g_objHero.QuerySynTotem ()->SendDataArrayCB ( m_idItem ) ;
		g_objHero.SendAction2671 () ;
		g_objHero.QuerySynTotem ()->SetDataE4 ( 0 ) ;
		m_BtnOk.EnableWindow ( false ) ;
	}
}

void CDlgTotemRegister::OnBtnHelp()
{
}

void CDlgTotemRegister::OnBtnClose()
{
	g_objHero.QuerySynTotem ()->SetDataE4 ( 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgTotemRegister::OnBtnCancel()
{
	this->OnBtnClose () ;
}

BOOL CDlgTotemRegister::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 0 ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaName.Init(rect.left, rect.top, 0, NULL, "PublicSashName", 0);
	m_StaName.SetStaticPosType(1);
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129282));
	m_StaChoose.Init(rect.left, rect.top, 3);
	m_StaChoose.SetFontType(2);
	m_StaChoose.SetStaticPosType(0);
	m_StaChoose.SetWindowText(GameDataSetQuery()->GetStr(129305));
	m_StaStar.Init(rect.left, rect.top, 3);
	m_StaStar.SetFontType(2);
	m_StaStar.SetStaticPosType(0);
	m_StaPetName.Init(rect.left, rect.top, 3);
	m_StaPetName.SetFontType(2);
	m_StaPetName.SetStaticPosType(0);
	m_StaTotemType.Init(rect.left, rect.top, 3);
	m_StaTotemType.SetFontType(2);
	m_StaTotemType.SetStaticPosType(0);
	m_StaTotemType.SetWindowText(GameDataSetQuery()->GetStr(129309));
	m_StaRegistered.Init(rect.left, rect.top, 2);
	m_StaRegistered.SetFontType(2);
	m_StaRegistered.SetFontColor(0xC69608);
	m_StaRegistered.SetFontSize(7, 14);
	m_StaRegistered.SetLineHeight(22);
	m_StaRefused.Init(rect.left, rect.top, 2);
	m_StaRefused.SetFontType(2);
	m_StaRefused.SetFontColor(0xFF0000);
	m_StaRefused.SetFontSize(7, 14);
	m_StaRefused.SetLineHeight(22);
	m_StaErase.Init(rect.left, rect.top, 2);
	m_StaErase.SetFontType(2);
	m_StaErase.SetFontColor(0xFF0000);
	m_StaErase.SetFontSize(7, 14);
	m_StaErase.SetLineHeight(22);

	m_ImgPet.Init(rect.left, rect.top, "PetVrBg", 2, -1, "NULL");
	CRect rcPet;
	::GetWindowRect(m_ImgPet.m_hWnd, &rcPet);
	m_nRoleX = rcPet.left - rect.left;
	m_nRoleY = rcPet.top - rect.top;

	m_BtnOk.Init(rect.left, rect.top, "PublicAgree");
	m_BtnCancel.Init(rect.left, rect.top, "PublicClose");
	m_BtnCancel2.Init(rect.left, rect.top, "PublicClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnSecret.Init(rect.left, rect.top, "SynProMyRegPet");

	m_strBg = "PublicBG03";
	return TRUE;
}

BOOL CDlgTotemRegister::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgPet.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_idItem && g_objHero.GetPetByItemID ( m_idItem ) )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		if ( pItem )
		{
			CMyPos posRole ;
			posRole.x = m_nRoleX + m_Pnt.x ;
			posRole.y = m_nRoleY + m_Pnt.y ;
			m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posRole, 0, 0, 0, 1.0f ) ;
		}
	}
	switch ( m_ucMode )
	{
	case 1:
		m_StaChoose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel2.Show ( m_Pnt.x, m_Pnt.y ) ;
		return true ;
	case 2:
		if ( m_BtnOk.IsWindowEnabled () )
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaStar.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTotemType.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPetName.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case 3:
		m_StaRegistered.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel2.Show ( m_Pnt.x, m_Pnt.y ) ;
		return true ;
	case 4:
		m_StaRefused.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel2.Show ( m_Pnt.x, m_Pnt.y ) ;
		return true ;
	case 5:
		if ( m_BtnOk.IsWindowEnabled () )
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaErase.Show ( m_Pnt.x, m_Pnt.y ) ;
		return true ;
	}
	return true ;
}

void CDlgTotemRegister::Open ()
{
	EnableWindow ( true ) ;
	this->Reset () ;
}

void CDlgTotemRegister::Reset ()
{
	if ( !m_bCreated )
		return ;
	m_idIcon = 0 ;
	m_idItem = 0 ;
	m_SimpleRole.Reset () ;
	m_StaName.SetWindowText ( "" ) ;
	this->SetMode ( 1 ) ;
}

void CDlgTotemRegister::SetMode ( BYTE ucMode )
{
	if ( !m_bCreated )
		return ;
	m_BtnCancel2.EnableWindow ( false ) ;
	m_BtnOk.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_ucMode = ucMode ;
	char szMsg[512] = "" ;
	switch ( ucMode )
	{
	case 1:
		break ;
	case 2:
		{
			m_BtnOk.EnableWindow ( true ) ;
			m_BtnCancel.EnableWindow ( true ) ;
			CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
			if ( pItem )
			{
				DWORD dwStar = pItem->GetData2B0 () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				sprintf ( szMsg, pDataSet->GetStr ( 129308 ), dwStar ) ;
				m_StaStar.SetWindowText ( szMsg ) ;
				m_StaPetName.SetWindowText ( pItem->GetName () ) ;
			}
			else
			{
				m_StaStar.SetWindowText ( "" ) ;
				m_StaPetName.SetWindowText ( "" ) ;
			}
		}
		return ;
	case 3:
		{
			CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
			if ( pItem )
			{
				ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
				ISynTotem* pTotem2 = g_objHero.QuerySynTotem () ;
				char* pszName = pItem->GetName () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				DWORD dwData8 = pTotem->GetData9C ()->dwData8 ;
				DWORD dwData4 = pTotem2->GetData9C ()->dwData4 ;
				sprintf ( szMsg, pDataSet->GetStr ( 129306 ), pszName, dwData4, dwData8 ) ;
				CMyShellApp::StringChange ( szMsg, 0 ) ;
				m_StaRegistered.SetWindowText ( szMsg ) ;
			}
		}
		break ;
	case 4:
		{
			CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
			if ( pItem )
			{
				ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
				char* pszName = pItem->GetName () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				DWORD dwData4 = pTotem->GetData9C ()->dwData4 ;
				sprintf ( szMsg, pDataSet->GetStr ( 129307 ), pszName, dwData4 ) ;
				CMyShellApp::StringChange ( szMsg, 0 ) ;
				m_StaRefused.SetWindowText ( szMsg ) ;
			}
		}
		break ;
	case 5:
		{
			m_BtnOk.EnableWindow ( true ) ;
			m_BtnCancel.EnableWindow ( true ) ;
			CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
			if ( pItem )
			{
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129321 ) ) ;
				m_StaErase.SetWindowText ( szMsg ) ;
			}
			else
			{
				m_StaErase.SetWindowText ( "" ) ;
			}
		}
		return ;
	default:
		return ;
	}
	m_BtnCancel2.EnableWindow ( true ) ;
}

void CDlgTotemRegister::PutForward ( OBJID idItem )
{
	if ( !m_bCreated )
		return ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem && pItem->GetData05 () )
	{
		pItem->SetData05 ( 0 ) ;
		::PostCmd ( CMD_NORMAL + 3, 1 ) ;
	}
	if ( g_objHero.GetLev () < 70 )
	{
		g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129316 ) ) ;
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		return ;
	}
	pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem == NULL )
		return ;
	if ( pItem->IsMonsterDie () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129310 ) ) ;
		return ;
	}
	if ( pItem->GetData28 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129311 ) ) ;
		return ;
	}
	if ( ( int )pItem->GetData2B0 () < 500 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129312 ) ) ;
		return ;
	}
	m_idItem = idItem ;
	if ( !g_objHero.CallPetItem ( idItem ) )
	{
		::SetTimer ( m_hWnd, 1, 200, NULL ) ;
		return ;
	}
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	if ( pItem->GetData28 () )
		this->SetMode ( 5 ) ;
	else
		this->SetMode ( 2 ) ;
}

void CDlgTotemRegister::SetIconID ( OBJID idIcon )
{
	m_idIcon = idIcon ;
}

BOOL CDlgTotemRegister::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		if ( m_idIcon != 0 )
		{
			BOOL bOutside = true ;
			CRect rc ;
			::GetWindowRect ( m_BtnOk.m_hWnd, &rc ) ;
			if ( ::PtInRect ( &rc, pt ) )
				bOutside = false ;
			::GetWindowRect ( m_BtnHelp.m_hWnd, &rc ) ;
			if ( ::PtInRect ( &rc, pt ) )
				bOutside = false ;
			::GetWindowRect ( m_BtnClose.m_hWnd, &rc ) ;
			if ( ::PtInRect ( &rc, pt ) )
				bOutside = false ;
			::GetWindowRect ( m_BtnCancel.m_hWnd, &rc ) ;
			if ( !::PtInRect ( &rc, pt ) && bOutside )
			{
				m_idIcon = 0 ;
				GetParent ()->PostMessage ( WM_MY_MESSAGE, 19, 147 ) ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgTotemRegister::OnTimer(UINT_PTR nIDEvent)
{
	if ( g_objHero.GetPetByItemID ( m_idItem ) )
	{
		CItem* pItem = g_objHero.GetItem ( m_idItem, true ) ;
		if ( pItem )
			m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
		if ( pItem->GetData28 () )
			this->SetMode ( 5 ) ;
		else
			this->SetMode ( 2 ) ;
		::KillTimer ( m_hWnd, 1 ) ;
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgTotemRegister::OnBtnSecret()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 544, 0 ) ;
	EnableWindow ( false ) ;
}
