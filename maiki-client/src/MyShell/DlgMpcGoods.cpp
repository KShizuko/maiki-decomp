#include "stdafx.h"
#include "myshell.h"
#include "DlgMpcGoods.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "Shop.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"
#include "IItemPackage.h"
#include <map>
#include <vector>
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	GDS_MSGDLG_GOODS		= 0x0B ;
const int	GDS_MSGDLG_IMAGE		= 0x0F ;
const int	GDS_ICON_DROP			= 0x13 ;
const int	GDS_MPCGOODS_CLOSE		= 0x1D ;
const int	GDS_MPCGOODS_MONEYDROP	= 0x1E ;
const int	GDS_DLG_EQUIP			= 0x33 ;
const int	GDS_DLG_ALL				= 0x3A ;
const int	GDS_RSIDEDLG_OPEN		= 0x8A ;
const int	GDS_RSIDEDLG_CLOSE		= 0x8B ;
const int	GDS_MSG_CLOSE2			= 0xBF ;
const int	GDS_MSG_CLOSE2_PARAM	= 0xC1 ;
const int	GDS_DLG_MPCGOODS		= 0x15 ;

static void GdsPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_MPCGOODS, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

const int		MPCGOODS_PAGE_AMOUNT = 40 ;
const int		GDS_TIDY_SORT13 = 13 ;

static std::map<CItem*, int>	s_mapTidyOrder ;

static bool GdsCompareType(IItem* pItem1, IItem* pItem2)
{
	return ((CItem*)pItem1)->GetTypeID() < ((CItem*)pItem2)->GetTypeID();
}

static bool GdsCompareOrder(IItem* pItem1, IItem* pItem2)
{
	std::map<CItem*, int>::iterator it = s_mapTidyOrder.find ( (CItem*)pItem1 ) ;
	if ( it == s_mapTidyOrder.end () )
		return false ;
	int nOrder1 = it->second ;
	it = s_mapTidyOrder.find ( (CItem*)pItem2 ) ;
	if ( it == s_mapTidyOrder.end () )
		return false ;
	return nOrder1 < it->second ;
}

CDlgMpcGoods::CDlgMpcGoods(CWnd* pParent )
	: CMyDialog(CDlgMpcGoods::IDD, pParent)
{
	m_PickUpMousePnt = CPoint ( 0, 0 );
	m_nPickUpItemID = 0 ;
	m_nPickUpItemPosition = 0 ;
	m_btCurPage = 0 ;
}


void CDlgMpcGoods::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3273, m_StaToken);
	DDX_Control(pDX, 3272, m_BtnToken);
	DDX_Control(pDX, 1139, m_StaWood);
	DDX_Control(pDX, 1121, m_BtnWood);
	DDX_Control(pDX, 1120, m_BtnTidy);
	DDX_Control(pDX, 1119, m_BtnHowToGet);
	DDX_Control(pDX, 1118, m_BtnEmoneyHelp);
	DDX_Control(pDX, 1117, m_BtnPointHelp);
	DDX_Control(pDX, 1136, m_StaEmoney);
	DDX_Control(pDX, 1115, m_BtnEmoney);
	DDX_Control(pDX, 1116, m_BtnPoint);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1131, m_MpcGoodsGri);
	DDX_Control(pDX, 1135, m_MpcGoodsMoneySta);
	DDX_Control(pDX, 1138, m_StaPoint);
	DDX_Control(pDX, 1137, m_MpcGoodsCloseBtn);
	DDX_Control(pDX, 1114, m_MpcGoodsMoneyBtn);
}

BEGIN_MESSAGE_MAP(CDlgMpcGoods, CMyDialog)
	ON_BN_CLICKED(1137, OnMpcgoodsBtnClose)
	ON_BN_CLICKED(1114, OnMpcgoodsBtnMoney)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(1120, OnBtnTidy)
END_MESSAGE_MAP()

LRESULT CDlgMpcGoods::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, GDS_RSIDEDLG_CLOSE ) ;
			CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, GDS_MSG_CLOSE2, GDS_MSG_CLOSE2_PARAM ) ;
			::PostCmd ( 735, 0 ) ;
		}
		else
		{
			GdsPlaySound ( this, "SoundOpen" ) ;
			CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, GDS_RSIDEDLG_OPEN ) ;
			g_objHero.QueryItem6288Count () ;
			CDlgMpcGoods::SetGridContain () ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if (wParam == 2)
		{
			CDlgMpcGoods::OnMpcgoodsBtnClose();
			return true;
		}
	}

	else if ( message == WM_MY_MESSAGE )
	{
		switch ( wParam )
		{
		case GDS_MSGDLG_IMAGE:
			{
				m_nMouseMovePosition = lParam ;
				CDlgMpcGoods::GetParent()->PostMessage( WM_MY_MESSAGE, GDS_MSGDLG_GOODS, GDS_DLG_EQUIP ) ;
			}
			break ;
		default:
			break ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMpcGoods::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_MpcGoodsGri.Init ( rect.left, rect.top, 4, 10, GDS_DLG_MPCGOODS );
	m_MpcGoodsGri.ReSetGridSpace ( 5, 5 ) ;

	m_MpcGoodsMoneySta.Init( rect.left, rect.top );
	m_MpcGoodsMoneySta.SetFontColor( 0xffffff ) ;
	m_StaEmoney.Init ( rect.left, rect.top ) ;
	m_StaEmoney.SetFontColor ( 0xffffff ) ;
	m_StaEmoney.SetWindowText ( "" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10302 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;

	m_MpcGoodsCloseBtn.Init ( rect.left, rect.top, "PublicBtnClose" );
	m_MpcGoodsCloseBtn.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_MpcGoodsMoneyBtn.Init ( rect.left, rect.top, "PublicBtnMoney01" );

	m_MpcGoodsMoneyBtn.SetTipShow ((char*)GameDataSetQuery()->GetStr(10753), 0xffffff);
	m_BtnEmoney.Init ( rect.left, rect.top, "" ) ;
	m_BtnTidy.Init ( rect.left, rect.top, "KitTidy" ) ;
	m_StaPoint.Init ( rect.left, rect.top ) ;
	m_StaPoint.SetFontColor ( 0xffffff ) ;
	m_StaPoint.SetWindowText ( "" ) ;
	m_BtnPoint.Init ( rect.left, rect.top, "" ) ;
	m_BtnPoint.SetEffectType ( 1 ) ;
	m_BtnEmoneyHelp.Init ( rect.left, rect.top, "EmoneyHelp" ) ;
	m_BtnPointHelp.Init ( rect.left, rect.top, "PointHelp" ) ;
	m_BtnHowToGet.Init ( rect.left, rect.top, "HowToGet" ) ;
	m_BtnToken.Init ( rect.left, rect.top, "KitEmoneyIco" ) ;
	m_BtnToken.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 127941 ), 0xffffff ) ;
	m_StaToken.Init ( rect.left, rect.top ) ;
	m_StaToken.SetWindowText ( "" ) ;
	m_BtnWood.Init ( rect.left, rect.top, "" ) ;
	m_StaWood.Init ( rect.left, rect.top ) ;
	m_StaWood.SetWindowText ( "" ) ;

	m_strBg = "alc_d" ;

	return TRUE;
}

BOOL CDlgMpcGoods::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y );
		}
		else
			return FALSE ;

		m_MpcGoodsGri.Show ( m_Pnt.x, m_Pnt.y ) ;
		char szMsg[256] = "";
		sprintf(szMsg, "%u", g_objHero.GetMoney());
		InsertComma ( szMsg ) ;
		m_MpcGoodsMoneySta.SetWindowText (szMsg) ;
		sprintf(szMsg, "%u", g_objHero.GetEmoney());
		InsertComma ( szMsg ) ;
		m_StaEmoney.SetWindowText (szMsg) ;
		sprintf(szMsg, "%u", g_objHero.m_dwData136C);
		m_StaPoint.SetWindowText (szMsg) ;
		sprintf(szMsg, "%u", g_objHero.m_dataData664C.GetValue());
		InsertComma ( szMsg ) ;
		m_StaWood.SetWindowText (szMsg) ;
		sprintf(szMsg, "%u", g_objHero.m_dataData1958.GetValue());
		InsertComma ( szMsg ) ;
		m_StaToken.SetWindowText (szMsg) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcGoodsMoneySta.Show( m_Pnt.x, m_Pnt.y ) ;

		m_MpcGoodsCloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_MpcGoodsMoneyBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPoint.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPoint.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEmoneyHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPointHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHowToGet.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnTidy.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaWood.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnToken.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaToken.Show ( m_Pnt.x, m_Pnt.y ) ;

	}
	return TRUE ;
}

void CDlgMpcGoods::BuildTidyOrder()
{
	g_objHero.SortPackage ( GdsCompareType, PACKAGE_BAG ) ;
	s_mapTidyOrder.clear () ;
	std::vector<CItem*> setTidy ;
	std::vector<CItem*> setOther ;
	int nCrystal = 0, nBall = 0, nFlower = 0, nSort13 = 0 ;
	int nAmount = g_objHero.GetItemAmount ( PACKAGE_BAG ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->IsExpcrystal () )
		{
			setTidy.insert ( setTidy.begin () + nCrystal, pItem ) ;
			nCrystal++ ;
		}
		else if ( pItem->IsExpball () )
		{
			setTidy.insert ( setTidy.begin () + ( nBall + nCrystal ), pItem ) ;
			nBall++ ;
		}
		else if ( pItem->IsFlower () )
		{
			setTidy.insert ( setTidy.begin () + ( nFlower + nBall + nCrystal ), pItem ) ;
			nFlower++ ;
		}
		else if ( pItem->GetSort () == GDS_TIDY_SORT13 )
		{
			setTidy.insert ( setTidy.begin () + ( nSort13 + nFlower + nBall + nCrystal ), pItem ) ;
			nSort13++ ;
		}
		else
			setOther.push_back ( pItem ) ;
	}
	std::sort ( setOther.begin (), setOther.end (), GdsCompareType ) ;
	setTidy.insert ( setTidy.end (), setOther.begin (), setOther.end () ) ;
	int nOrder = 0 ;
	for ( std::vector<CItem*>::iterator it = setTidy.begin (); it != setTidy.end (); it++ )
		s_mapTidyOrder[*it] = nOrder++ ;
}

void CDlgMpcGoods::TidyBag()
{
	CDlgMpcGoods::BuildTidyOrder () ;
	g_objHero.SortPackage ( GdsCompareOrder, PACKAGE_BAG ) ;
}

void CDlgMpcGoods::SetGridContain()
{
	m_MpcGoodsGri.RemoveIcon ( 0, 0, true ) ;

	int nAmount = g_objHero.GetItemAmount(PACKAGE_BAG);
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, PACKAGE_BAG ) ;
		if ( pItem != NULL )
		{
			if ( gpDlgShell && g_bPickUp && gpDlgShell->m_PickUpDlgID == GDS_DLG_MPCGOODS
				&& pItem->GetID () == gpDlgShell->m_IconRealID )
				continue ;
			OBJID ItemTypeId = pItem->GetTypeID() ;
			int nIndex = m_MpcGoodsGri.InsertIcon( 1, 1, ItemTypeId, i, ICON_TYPE_ITEM ) ;
			m_MpcGoodsGri.SetIconRealID( nIndex, pItem->GetID () ) ;
		}
	}
}

void CDlgMpcGoods::OnMpcgoodsBtnClose()
{
	GdsPlaySound ( this, "SoundClose" ) ;
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, GDS_MPCGOODS_CLOSE ) ;
}

void CDlgMpcGoods::OnMpcgoodsBtnMoney()
{
	CDlgMpcGoods::GetParent ()->PostMessage ( WM_MY_MESSAGE, GDS_MPCGOODS_MONEYDROP ) ;
}

void CDlgMpcGoods::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgMpcGoods::GetParent()->PostMessage(WM_MY_MESSAGE,GDS_ICON_DROP,GDS_DLG_ALL);

	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMpcGoods::OnBtnTidy()
{
	this->EnableWindow ( FALSE ) ;
	DLG_TASK* pTask = CMyDialog::CreateTask ( 0, 100 ) ;
	CMyDialog::AddTaskDlg ( pTask, this ) ;
	CMyDialog::QueueTask ( pTask ) ;
	CDlgMpcGoods::TidyBag () ;
	CDlgMpcGoods::SetGridContain () ;
}
