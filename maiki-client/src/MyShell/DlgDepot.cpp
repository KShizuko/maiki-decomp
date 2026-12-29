#include "stdafx.h"
#include "MyShell.h"
#include "DlgDepot.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Shop.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const int	DEP_NPCBUY_CLOSE	= 0x1A ;
const int	DEP_ICON_DROP		= 0x13 ;
const int	DEP_DLG_ALL			= 0x3A ;
const int	DEP_DLG_DEPOT		= 0x19 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

static void DepPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

extern CFont*	g_pGameFont ;

CDlgDepot::CDlgDepot(CWnd* pParent )
	: CMyDialog(CDlgDepot::IDD, pParent)
{
	m_nCurPage = 0 ;
	m_bMoneyPage = true ;
}


void CDlgDepot::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1162, m_StaPwdTip);
	DDX_Control(pDX, 1705, m_StaName);
	DDX_Control(pDX, 1160, m_DepotBtnU);
	DDX_Control(pDX, 1161, m_DepotBtnD);
	DDX_Control(pDX, 1474, m_StaMoney);
	DDX_Control(pDX, 1706, m_StaSaved);
	DDX_Control(pDX, 1159, m_BtnHelp);
	DDX_Control(pDX, 1029, m_ChkMoney);
	DDX_Control(pDX, 1030, m_ChkItem);
	DDX_Control(pDX, 1704, m_StaFaction);
	DDX_Control(pDX, 1157, m_DepotCloseB);
	DDX_Control(pDX, 1154, m_DepotBtnAdd ) ;
	DDX_Control(pDX, 1028, m_DepotBtnGet ) ;
	DDX_Control(pDX, 1093, m_DepotEdtMoney ) ;
	DDX_Control(pDX, 1156, m_DepotStaLay ) ;
	DDX_Control(pDX, 1158, m_DepotGriLay ) ;
}

BEGIN_MESSAGE_MAP(CDlgDepot, CMyDialog)
	ON_BN_CLICKED(1028, OnDepotBtnGet)
	ON_BN_CLICKED(1154, OnDepotBtnAdd)
	ON_BN_CLICKED(1157, OnDepotCloseb)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(1159, OnBtnHelp)
	ON_BN_CLICKED(1029, OnChkMoney)
	ON_BN_CLICKED(1030, OnChkItem)
	ON_BN_CLICKED(1161, OnDepotBtnD)
	ON_BN_CLICKED(1160, OnDepotBtnU)
	ON_BN_CLICKED(1155, OnDepotClose)
	ON_EN_CHANGE(1093, OnChangeDepotEdtMoney)
END_MESSAGE_MAP()

LRESULT CDlgDepot::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			m_DepotGriLay.RemoveIcon ( 0, 0, true ) ;
		}
		else
		{
			m_nChange = 0 ;
			m_bMoneyPage = false ;
			m_DepotBtnAdd.EnableWindow ( false ) ;
			m_DepotBtnGet.EnableWindow ( false ) ;
			m_DepotEdtMoney.EnableWindow ( false ) ;
			m_DepotStaLay.EnableWindow ( false ) ;
			m_StaPwdTip.EnableWindow ( false ) ;
			m_StaSaved.EnableWindow ( false ) ;
			m_StaMoney.EnableWindow ( false ) ;
			m_StaName.EnableWindow ( true ) ;
			m_nCurPage = 0 ;
			m_DepotGriLay.EnableWindow ( false ) ;
			m_DepotGriLay.EnableWindow ( true ) ;
			m_DepotBtnU.EnableWindow ( true ) ;
			m_DepotBtnD.EnableWindow ( true ) ;
			m_ChkItem.SetCheckValue ( 1 ) ;
			m_ChkMoney.SetCheckValue ( 0 ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgDepot::OnDepotClose () ;
			return true ;
		}

	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgDepot::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	CMyDialog::AddKeyDlg ( this ) ;

	m_DepotBtnAdd.Init( rect.left, rect.top, "SaveMoney" );
	m_DepotBtnGet.Init( rect.left, rect.top, "DrawMoney" );
	m_DepotCloseB.Init( rect.left, rect.top, "PublicBtnClose" );
	m_BtnHelp.Init( rect.left, rect.top, "PublicBtnHelp" );

	m_ChkMoney.Init ( rect.left, rect.top, "BankSaveMoney", 2 ) ;
	m_ChkMoney.SetCheckValue ( 1 ) ;
	m_ChkItem.Init ( rect.left, rect.top, "BankSaveItem", 2 ) ;

	m_DepotEdtMoney.Init ( rect.left, rect.top, false, "PublicSashName", 0x000000, 0xffffff );
	m_DepotEdtMoney.SetOffset ( CPoint ( 4, 3 ) ) ;
	m_DepotEdtMoney.SetLimitText ( 13 ) ;

	m_DepotStaLay.Init ( rect.left, rect.top, 0, NULL, "PublicSashName" );
	m_StaFaction.Init(rect.left, rect.top, 3);
	m_StaFaction.SetWindowText(GameDataSetQuery()->GetStr(61001));
	m_StaFaction.SetFontType(2);
	m_StaPwdTip.Init ( rect.left, rect.top, 2 ) ;
	m_StaPwdTip.SetFontSize ( 7, 14 ) ;
	m_StaPwdTip.SetFontName ( 0 ) ;
	m_StaPwdTip.SetFontColor ( 0xff0000 ) ;
	m_StaPwdTip.SetWindowText ( GameDataSetQuery()->GetStr ( 143514 ) ) ;
	m_StaMoney.Init(rect.left, rect.top, 3);
	m_StaMoney.SetWindowText(GameDataSetQuery()->GetStr(61026));
	m_StaSaved.Init(rect.left, rect.top, 3);
	m_StaSaved.SetWindowText(GameDataSetQuery()->GetStr(61027));
	m_StaName.Init(rect.left, rect.top, 3);
	m_DepotGriLay.Init( rect.left, rect.top, 4, 5, DEP_DLG_DEPOT );
	m_DepotGriLay.ReSetGridSpace ( 2, 2 ) ;
	m_DepotGriLay.SetShowType ( 1 ) ;
	m_DepotBtnU.Init( rect.left, rect.top, "PublicBtnPageU" );
	m_DepotBtnD.Init( rect.left, rect.top, "PublicBtnPageD" );

	m_strBg = "BankBG" ;
	return TRUE;
}

BOOL CDlgDepot::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
						   m_Pnt.x ,
						   m_Pnt.y  );
		}
		else
			return FALSE ;

		m_DepotCloseB.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaFaction.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkMoney.Show( m_Pnt.x, m_Pnt.y ) ;
		m_ChkItem.Show( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bMoneyPage )
		{
			m_DepotBtnAdd.Show( m_Pnt.x, m_Pnt.y ) ;
			m_DepotBtnGet.Show( m_Pnt.x, m_Pnt.y ) ;

			m_DepotEdtMoney.Show ( m_Pnt.x, m_Pnt.y ) ;

			m_DepotStaLay.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaSaved.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_StaPwdTip.CWnd::IsWindowEnabled () )
				m_StaPwdTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
		{
			m_DepotGriLay.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_DepotBtnD.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_DepotBtnU.Show ( m_Pnt.x, m_Pnt.y ) ;
			g_objHero.GetPackageItemAmount () ;
			char strText[64] = "" ;
			sprintf ( strText, "%d/%d", m_nCurPage < DEPOT_PAGE_MAX ? m_nCurPage + 1 : DEPOT_PAGE_MAX, DEPOT_PAGE_MAX ) ;
			m_StaName.SetWindowText ( strText ) ;
			m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return TRUE ;
}

void CDlgDepot::OnDepotClose()
{
	CloseDepot() ;
	CDlgDepot::GetParent ()->PostMessage ( WM_MY_MESSAGE, DEP_NPCBUY_CLOSE ) ;
	CDlgDepot::EnableWindow( false ) ;
}

BOOL CDlgDepot::OpenDepot(OBJID DepotID)
{
	SetDepotVip ( g_objHero.GetData1C64 () ? 1 : 0 ) ;
	g_objHero.OpenBank ( DepotID ) ;
	g_objHero.OpenPackage ( DepotID, PACKAGE_STORAGE, -1, 0 ) ;
	m_DepotEdtMoney.SetWindowText ("0") ;
	m_nCurPage = 0 ;
	return true ;
}

void CDlgDepot::SetMoney()
{
	__int64 i64Money = g_objHero.GetSavedMoney ( ) ;
	char strMoney[32] ;
	sprintf ( strMoney, "%I64d", i64Money ) ;
	InsertComma ( strMoney ) ;
	m_DepotStaLay.SetWindowText ( strMoney ) ;
	if ( i64Money >= 50000000 && g_objHero.GetData630C () == 0 && g_objHero.IsPwdTipCompatible () )
		m_StaPwdTip.EnableWindow ( 1 ) ;
	else
		m_StaPwdTip.EnableWindow ( 0 ) ;
}

void CDlgDepot::SetItem()
{
	g_objHero.ShowPwdProtectTip ( 1 ) ;
	m_DepotGriLay.RemoveIcon ( 0, 0, true ) ;
	int dwItemAmount = g_objHero.GetPackageItemAmount() ;

	dwItemAmount = ( dwItemAmount > ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT ) ? ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT : dwItemAmount ;
	if ( dwItemAmount > 0 )
	{
		for ( int i = m_nCurPage * DEPOT_PAGE_AMOUNT; i < dwItemAmount; i++ )
		{
			CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
			if ( pItem != NULL )
			{
				OBJID ItemTypeID = pItem->GetTypeID () ;
				m_DepotGriLay.InsertIcon( 1, 1, ItemTypeID, i, ICON_TYPE_DEPOT ) ;
			}
		}
	}
}

void CDlgDepot::CloseDepot()
{
	g_objHero.CloseBank () ;
	g_objHero.ResetPackage () ;
}
void CDlgDepot::OnDepotBtnGet()
{
	char strMoney[64] = "" ;
	m_DepotEdtMoney.GetWindowText ( strMoney, 64 ) ;
	RemoveChar ( strMoney, ',' ) ;
	__int64 i64Money = _atoi64 ( strMoney ) ;
	if ( i64Money > 2000000000 )
	{
		g_objGameMsg.AddMsg( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr( 120166 ) ) ;
	}
	else if ( i64Money > 0 && i64Money <= g_objHero.GetSavedMoney() )
	{
		if ( (__int64)4000000000 - i64Money >= (__int64)g_objHero.GetMoney () )
			g_objHero.DrawMoney( (DWORD)i64Money ) ;
		else
			g_objGameMsg.AddMsg( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr( 120167 ) ) ;
	}
	else
	{
		g_objGameMsg.AddMsg( GameDataSetQuery()->GetStr( 10028 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
	}

	if ( gpDlgShell )
		DepPlaySoundEvent ( 10100 ) ;
	m_DepotEdtMoney.SetWindowText ( "0" ) ;
	m_DepotEdtMoney.SetFocus () ;

}

void CDlgDepot::OnDepotBtnAdd()
{
	char strMoney[64] = "" ;
	m_DepotEdtMoney.GetWindowText ( strMoney, 64 ) ;
	RemoveChar ( strMoney, ',' ) ;
	DWORD dwMoney = atoi ( strMoney ) ;
	if ( ( strlen ( strMoney ) == 10 && strMoney[0] >= '4' ) || strlen ( strMoney ) > 10 || dwMoney > 2000000000 )
	{
		g_objGameMsg.AddMsg( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr( 120168 ) ) ;
	}
	else if ( dwMoney > 0 && dwMoney <= g_objHero.GetMoney () )
	{
		g_objHero.SaveMoney ( dwMoney ) ;
	}
	else if ( dwMoney == 0 )
	{
		g_objGameMsg.AddMsg( GameDataSetQuery()->GetStr( 10028 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
	}
	else
	{
		g_objGameMsg.AddMsg( GameDataSetQuery()->GetStr( 129001 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
	}
	if ( gpDlgShell )
		DepPlaySoundEvent ( 10101 ) ;
	m_DepotEdtMoney.SetWindowText ( "0" ) ;
	m_DepotEdtMoney.SetFocus () ;
}

void CDlgDepot::OnDepotCloseb()
{
	CloseDepot() ;
	CDlgDepot::GetParent ()->PostMessage ( WM_MY_MESSAGE, DEP_NPCBUY_CLOSE ) ;
	CDlgDepot::EnableWindow( false ) ;
}





void CDlgDepot::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgDepot::GetParent()->PostMessage(WM_MY_MESSAGE,DEP_ICON_DROP,DEP_DLG_ALL);
	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgDepot::OnBtnHelp()
{
}

void CDlgDepot::OnChkMoney()
{
	if ( !m_bMoneyPage )
	{
		m_bMoneyPage = true ;
		m_DepotBtnAdd.EnableWindow ( true ) ;
		m_DepotBtnGet.EnableWindow ( true ) ;
		m_DepotEdtMoney.EnableWindow ( true ) ;
		m_DepotStaLay.EnableWindow ( true ) ;
		m_StaSaved.EnableWindow ( true ) ;
		m_StaMoney.EnableWindow ( true ) ;
		m_DepotGriLay.EnableWindow ( false ) ;
		m_DepotBtnU.EnableWindow ( false ) ;
		m_DepotBtnD.EnableWindow ( false ) ;
		m_ChkItem.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkMoney.SetCheckValue ( 1 ) ;
}

void CDlgDepot::OnChkItem()
{
	if ( m_bMoneyPage )
	{
		m_bMoneyPage = false ;
		m_DepotBtnAdd.EnableWindow ( false ) ;
		m_DepotBtnGet.EnableWindow ( false ) ;
		m_DepotEdtMoney.EnableWindow ( false ) ;
		m_DepotStaLay.EnableWindow ( false ) ;
		m_StaSaved.EnableWindow ( false ) ;
		m_StaMoney.EnableWindow ( false ) ;
		m_DepotGriLay.EnableWindow ( true ) ;
		m_DepotBtnU.EnableWindow ( true ) ;
		m_DepotBtnD.EnableWindow ( true ) ;
		m_ChkMoney.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkItem.SetCheckValue ( 1 ) ;
}

void CDlgDepot::OnDepotBtnD()
{
	g_objHero.GetPackageItemAmount () ;
	int nPage = m_nCurPage + 1 ;
	if ( nPage == DEPOT_PAGE_MAX )
		return ;
	m_nCurPage = nPage ;
	m_DepotGriLay.RemoveIcon ( 0, 0, true ) ;
	int dwItemAmount = g_objHero.GetPackageItemAmount() ;
	dwItemAmount = ( dwItemAmount > ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT ) ? ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT : dwItemAmount ;
	for ( int i = m_nCurPage * DEPOT_PAGE_AMOUNT; i < dwItemAmount; i++ )
	{
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pItem != NULL )
			m_DepotGriLay.InsertIcon( 1, 1, pItem->GetTypeID (), i, ICON_TYPE_DEPOT ) ;
	}
}

void CDlgDepot::OnDepotBtnU()
{
	if ( m_nCurPage >= 1 )
	{
		m_nCurPage-- ;
		m_DepotGriLay.RemoveIcon ( 0, 0, true ) ;
		int dwItemAmount = g_objHero.GetPackageItemAmount() ;
		dwItemAmount = ( dwItemAmount > ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT ) ? ( m_nCurPage + 1 ) * DEPOT_PAGE_AMOUNT : dwItemAmount ;
		for ( int i = m_nCurPage * DEPOT_PAGE_AMOUNT; i < dwItemAmount; i++ )
		{
			CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
			if ( pItem != NULL )
				m_DepotGriLay.InsertIcon( 1, 1, pItem->GetTypeID (), i, ICON_TYPE_DEPOT ) ;
		}
	}
}

void CDlgDepot::OnChangeDepotEdtMoney()
{
	char strMoney[64] ;
	m_DepotEdtMoney.GetWindowText ( strMoney, 64 ) ;
	if ( m_DepotEdtMoney.GetWindowTextLength () > 0 )
	{
		if ( strMoney[0] == '0' && strlen ( strMoney ) > 1 )
		{
			m_DepotEdtMoney.SetWindowText ( strMoney + 1 ) ;
			return ;
		}
		m_nChange++ ;
		if ( m_nChange % 2 == 0 )
			return ;
		RemoveChar ( strMoney, ',' ) ;
		InsertComma ( strMoney ) ;
		m_DepotEdtMoney.SetWindowText ( strMoney ) ;
		int nEnd = m_DepotEdtMoney.GetWindowTextLength () ;
		int nStart = m_DepotEdtMoney.GetWindowTextLength () ;
		m_DepotEdtMoney.SetSel ( nStart, nEnd ) ;
	}
}

void CDlgDepot::AfterCreate()
{
	m_DepotEdtMoney.SetFont ( g_pGameFont ) ;
}

void CDlgDepot::SetDepotVip ( BOOL bVip )
{
	if ( !bVip )
	{
		m_strBankBg = "BankBG" ;
		m_ChkMoney.ChangeImage ( "BankSaveMoney" ) ;
		m_ChkItem.ChangeImage ( "BankSaveItem" ) ;
		m_DepotBtnAdd.ChangeImage ( "SaveMoney" ) ;
		m_DepotBtnGet.ChangeImage ( "DrawMoney" ) ;
		m_DepotGriLay.SetShowType ( 1 ) ;
	}
	else
	{
		m_strBankBg = "BankBG-vip" ;
		m_ChkMoney.ChangeImage ( "BankSaveMoney-vip" ) ;
		m_ChkItem.ChangeImage ( "BankSaveItem-vip" ) ;
		m_DepotBtnAdd.ChangeImage ( "SaveMoney-vip" ) ;
		m_DepotBtnGet.ChangeImage ( "DrawMoney-vip" ) ;
		m_DepotGriLay.SetShowType ( 3 ) ;
	}
}

BOOL CDlgDepot::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_DepotEdtMoney )
		return true ;
	return false ;
}
