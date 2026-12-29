#include "stdafx.h"
#include "myshell.h"
#include "DlgVip.h"
#include "Hero.h"
#include "Instruct.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgVip::CDlgVip(CWnd* pParent )
	: CMyDialog(CDlgVip::IDD, pParent)
{
}


void CDlgVip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2418, m_BtnLottery);
	DDX_Control(pDX, 2417, m_BtnValueGoods);
	DDX_Control(pDX, 2416, m_BtnWebLink);
	DDX_Control(pDX, 2415, m_BtnHatch3);
	DDX_Control(pDX, 2414, m_BtnHatch2);
	DDX_Control(pDX, 2413, m_BtnHatch1);
	DDX_Control(pDX, 2412, m_BtnHatch0);
	DDX_Control(pDX, 2411, m_BtnQuery);
	DDX_Control(pDX, 2410, m_BtnSpecialRepair);
	DDX_Control(pDX, 1118, m_ImgHatchery);
	DDX_Control(pDX, 1117, m_ImgEudDepot);
	DDX_Control(pDX, 2409, m_BtnEudDepotEx);
	DDX_Control(pDX, 2408, m_BtnRepair);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1116, m_ImgFunction);
	DDX_Control(pDX, 2407, m_BtnDepot7);
	DDX_Control(pDX, 2406, m_BtnDepot6);
	DDX_Control(pDX, 2405, m_BtnDepot5);
	DDX_Control(pDX, 2404, m_BtnDepot4);
	DDX_Control(pDX, 2403, m_BtnDepot3);
	DDX_Control(pDX, 2402, m_BtnDepot2);
	DDX_Control(pDX, 2401, m_BtnDepot1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2400, m_BtnDepot0);
}


BEGIN_MESSAGE_MAP(CDlgVip, CMyDialog)
	ON_BN_CLICKED(2400, OnBtnDepot0)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2401, OnBtnDepot1)
	ON_BN_CLICKED(2402, OnBtnDepot2)
	ON_BN_CLICKED(2403, OnBtnDepot3)
	ON_BN_CLICKED(2404, OnBtnDepot4)
	ON_BN_CLICKED(2405, OnBtnDepot5)
	ON_BN_CLICKED(2406, OnBtnDepot6)
	ON_BN_CLICKED(2407, OnBtnDepot7)
	ON_BN_CLICKED(2408, OnBtnRepair)
	ON_BN_CLICKED(2409, OnBtnEudDepotEx)
	ON_BN_CLICKED(2410, OnBtnSpecialRepair)
	ON_BN_CLICKED(2411, OnBtnQuery)
	ON_BN_CLICKED(2412, OnBtnHatch0)
	ON_BN_CLICKED(2413, OnBtnHatch1)
	ON_BN_CLICKED(2414, OnBtnHatch2)
	ON_BN_CLICKED(2415, OnBtnHatch3)
	ON_BN_CLICKED(2416, OnBtnWebLink)
	ON_BN_CLICKED(2417, OnBtnValueGoods)
	ON_BN_CLICKED(2418, OnBtnLottery)
END_MESSAGE_MAP()

void CDlgVip::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgVip::OnBtnHelp()
{
}

void CDlgVip::OnBtnDepot0()
{
	if ( !g_objGameMap.IsNotMapTypeFlag100000 () )
	{
		::PostCmd ( CMD_NORMAL + 197, 129357 ) ;
		return ;
	}
	DWORD idVip = RoleDataQueryEx()->GetVip ( 1 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 104, 0 ) ;
		this->OnBtnClose () ;
	}
}

BOOL CDlgVip::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	m_nSlideFrom = 0 ;
	CMyDialog::GetDlgRect(rect);

	m_BtnDepot0.Init(rect.left, rect.top, "vipgn_wpck");
	m_BtnHelp.Init(rect.left, rect.top, "vipbz");
	m_BtnClose.Init(rect.left, rect.top, "vipgb");
	m_BtnDepot1.Init(rect.left, rect.top, "lmjyh1_hsck");
	m_BtnDepot2.Init(rect.left, rect.top, "lmjyh2_hsck");
	m_BtnDepot3.Init(rect.left, rect.top, "lfgb_hsck");
	m_BtnDepot4.Init(rect.left, rect.top, "vipgn_dhjf");
	m_BtnDepot5.Init(rect.left, rect.top, "vipspecial");
	m_BtnDepot6.Init(rect.left, rect.top, "sxc_hsck");
	m_BtnDepot7.Init(rect.left, rect.top, "knsc_hsck");
	m_BtnRepair.Init(rect.left, rect.top, "vipgn_zbxl");

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129210));

	m_ImgFunction.Init(rect.left, rect.top, "vipgnfunction", 2);
	m_ImgHatchery.Init(rect.left, rect.top, "viphatchery", 2);
	m_ImgEudDepot.Init(rect.left, rect.top, "vipeuddepot", 2);

	m_BtnEudDepotEx.Init(rect.left, rect.top, "vipgn_gjhsck");
	m_BtnHatch3.Init(rect.left, rect.top, "sxc_hsck");
	m_BtnHatch2.Init(rect.left, rect.top, "lmjyh2_hsck");
	m_BtnHatch1.Init(rect.left, rect.top, "lmjyh1_hsck");
	m_BtnHatch0.Init(rect.left, rect.top, "knsc_hsck");
	m_BtnQuery.Init(rect.left, rect.top, "vipinquire");
	m_BtnSpecialRepair.Init(rect.left, rect.top, "vipgn_txzb");
	m_BtnWebLink.Init(rect.left, rect.top, "vip_weblink");

	m_BtnValueGoods.Init(rect.left, rect.top, "VIPshopBtn");
	m_BtnLottery.Init(rect.left, rect.top, "VIPAwardBtn", 0, 0, "NULL", 2);
	m_strBg = "vipgn_bg";
	return TRUE;
}

BOOL CDlgVip::Show()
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

	m_BtnDepot0.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot7.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot6.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot5.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot4.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnDepot1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRepair.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgFunction.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgHatchery.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgEudDepot.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHatch3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHatch2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHatch1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHatch0.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnQuery.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSpecialRepair.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnWebLink.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnEudDepotEx.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnValueGoods.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLottery.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

static BOOL IsDepotRefused ()
{
	if ( !( g_objGameMap.GetType () & 0x100000 ) )
		return FALSE ;
	::PostCmd ( CMD_NORMAL + 197, 129357 ) ;
	return TRUE ;
}

void CDlgVip::OnBtnDepot1()
{
	if ( IsDepotRefused () )
		return ;
	DWORD idVip = RoleDataQueryEx()->GetVip ( 4 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 113, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot2()
{
	if ( IsDepotRefused () )
		return ;
	DWORD idVip = RoleDataQueryEx()->GetVip ( 5 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 113, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot3()
{
	if ( IsDepotRefused () )
		return ;
	DWORD idVip = RoleDataQueryEx()->GetVip ( 7 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 113, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot4()
{
	DWORD idVip = RoleDataQueryEx()->GetVip ( 2 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 226, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot5()
{
	DWORD idVip = RoleDataQueryEx()->GetVip ( 8 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 415, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot6()
{
	if ( IsDepotRefused () )
		return ;
	DWORD idVip = RoleDataQueryEx()->GetVip ( 6 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 113, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnDepot7()
{
	if ( IsDepotRefused () )
		return ;
	DWORD idVip = RoleDataQueryEx()->GetVip ( 3 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 113, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnRepair()
{
	if ( ( int )g_objHero.GetData6298 ()->GetData () >= 4 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 28, 20 ) ;
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129271 ) ) ;
}

void CDlgVip::OnBtnEudDepotEx()
{
	if ( IsDepotRefused () )
		return ;
	if ( ( int )g_objHero.GetData6298 ()->GetData () < 5 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 424, 0 ) ;
		return ;
	}
	DWORD idVip = RoleDataQueryEx()->GetVip ( 10 ) ;
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 428, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnSpecialRepair()
{
	if ( ( int )g_objHero.GetData6298 ()->GetData () >= 4 )
		::PostCmd ( CMD_NORMAL + 193, 0 ) ;
	else
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 129271 ) ) ;
}

void CDlgVip::OnBtnQuery()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 519, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgVip::OpenHatch ( DWORD idVip )
{
	if ( ( int )g_objHero.GetData6298 ()->GetData () < 5 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127232 ) ) ;
		return ;
	}
	if ( idVip )
	{
		g_objHero.SetData1C60 ( idVip, 1 ) ;
		::PostCmd ( CMD_NORMAL + 110, 0 ) ;
		this->OnBtnClose () ;
	}
}

void CDlgVip::OnBtnHatch0()	{ this->OpenHatch ( RoleDataQueryEx()->GetVip ( 3 ) ) ; }
void CDlgVip::OnBtnHatch1()	{ this->OpenHatch ( RoleDataQueryEx()->GetVip ( 4 ) ) ; }
void CDlgVip::OnBtnHatch2()	{ this->OpenHatch ( RoleDataQueryEx()->GetVip ( 5 ) ) ; }
void CDlgVip::OnBtnHatch3()	{ this->OpenHatch ( RoleDataQueryEx()->GetVip ( 6 ) ) ; }

void CDlgVip::OnBtnWebLink()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 565, 0 ) ;
}

void CDlgVip::OnBtnValueGoods()
{
	::PostCmd ( CMD_NORMAL + 495, 0 ) ;
}

void CDlgVip::OnBtnLottery()
{
	if ( ( int )g_objHero.GetData6298 ()->GetData () < 4 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161637 ) ;
		return ;
	}
	if ( g_objHero.QueryInstruct ()->GetLotteryLeft () <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161638 ) ;
		return ;
	}
	int nRoom = g_objHero.GetPackageLimit ( 0 ) ;
	nRoom -= g_objHero.GetItemAmount ( 0 ) ;
	if ( nRoom < 1 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161639 ) ;
		return ;
	}
	if ( g_objHero.GetEmoney () < 28 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161628 ) ;
		return ;
	}
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 731, 0 ) ;
	this->EnableWindow ( false ) ;
}

CDlgVipInfo::CDlgVipInfo(CWnd* pParent )
	: CMyDialog(CDlgVipInfo::IDD, pParent)
{
}


void CDlgVipInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnReturn);
}


BEGIN_MESSAGE_MAP(CDlgVipInfo, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnReturn)
END_MESSAGE_MAP()

BOOL CDlgVipInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnReturn.Init(rect.left, rect.top, "VipInfoReturn", 0, 0, "NULL", 2);
	m_StaTitle.Init(rect.left, rect.top, 2);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetFontColor(0xC69608);
	m_StaTitle.SetFontSize(8, 16);

	m_strBg = "VipInfoBG";
	return TRUE;
}

void CDlgVipInfo::OnBtnReturn()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 519, 1 ) ;
}

BOOL CDlgVipInfo::Show()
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

	m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgVipInfo::SetVipLevel ( int nLevel )
{
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( nLevel + 128199 ) ) ;
	m_StaTitle.SetWindowText ( szText ) ;
}
