#include "stdafx.h"
#include "myshell.h"
#include "DlgContribute.h"
#include "Hero.h"
#include "Player.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgContribute::CDlgContribute(CWnd* pParent )
	: CMyDialog(CDlgContribute::IDD, pParent)
{
	m_nType = -1 ;
	m_nMode = -1 ;
}


void CDlgContribute::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2530, m_StaData8);
	DDX_Control(pDX, 2531, m_StaTitle8);
	DDX_Control(pDX, 2532, m_BtnDetail8);
	DDX_Control(pDX, 2528, m_BtnDetail6);
	DDX_Control(pDX, 2529, m_BtnDetail7);
	DDX_Control(pDX, 2527, m_StaData7);
	DDX_Control(pDX, 2525, m_StaTitle7);
	DDX_Control(pDX, 2526, m_StaData6);
	DDX_Control(pDX, 2524, m_StaTitle6);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2510, m_BtnDetail1);
	DDX_Control(pDX, 2520, m_BtnDetail2);
	DDX_Control(pDX, 2522, m_BtnDetail4);
	DDX_Control(pDX, 2521, m_BtnDetail3);
	DDX_Control(pDX, 2523, m_BtnDetail5);
	DDX_Control(pDX, 2515, m_StaData1);
	DDX_Control(pDX, 2506, m_StaTitle1);
	DDX_Control(pDX, 2516, m_StaData2);
	DDX_Control(pDX, 2507, m_StaTitle2);
	DDX_Control(pDX, 2518, m_StaData4);
	DDX_Control(pDX, 2509, m_StaTitle4);
	DDX_Control(pDX, 2517, m_StaData3);
	DDX_Control(pDX, 2508, m_StaTitle3);
	DDX_Control(pDX, 2519, m_StaData5);
	DDX_Control(pDX, 2514, m_StaTitle5);
	DDX_Control(pDX, 2505, m_StaTitle);
}


BEGIN_MESSAGE_MAP(CDlgContribute, CMyDialog)
	ON_BN_CLICKED(2523, OnBtnDetail5)
	ON_BN_CLICKED(2521, OnBtnDetail3)
	ON_BN_CLICKED(2522, OnBtnDetail4)
	ON_BN_CLICKED(2520, OnBtnDetail2)
	ON_BN_CLICKED(2510, OnBtnDetail1)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2528, OnBtnDetail6)
	ON_BN_CLICKED(2529, OnBtnDetail7)
	ON_BN_CLICKED(2532, OnBtnDetail8)
END_MESSAGE_MAP()

BOOL CDlgContribute::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		CRect rect ;
		CMyDialog::GetDlgRect ( rect ) ;
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle8.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaData8.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail8.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail6.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail7.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgContribute::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText("");

	m_StaTitle1.Init(rect.left, rect.top, 0);
	m_StaTitle1.SetWindowText(GameDataSetQuery()->GetStr(160631));
	m_StaTitle1.SetFontColor(0xAEAFB1);
	m_StaData1.Init(rect.left, rect.top, 3);
	m_StaData1.SetStaticPosType(2);

	m_StaTitle2.Init(rect.left, rect.top, 0);
	m_StaTitle2.SetWindowText(GameDataSetQuery()->GetStr(160632));
	m_StaTitle2.SetFontColor(0xAEAFB1);
	m_StaData2.Init(rect.left, rect.top, 3);
	m_StaData2.SetStaticPosType(2);

	m_StaTitle3.Init(rect.left, rect.top, 0);
	m_StaTitle3.SetFontColor(0xAEAFB1);
	m_StaTitle3.SetWindowText(GameDataSetQuery()->GetStr(160634));
	m_StaData3.Init(rect.left, rect.top, 3);
	m_StaData3.SetStaticPosType(2);

	m_StaTitle4.Init(rect.left, rect.top, 0);
	m_StaTitle4.SetFontColor(0xAEAFB1);
	m_StaTitle4.SetWindowText(GameDataSetQuery()->GetStr(160633));
	m_StaData4.Init(rect.left, rect.top, 3);
	m_StaData4.SetStaticPosType(2);

	m_StaTitle5.Init(rect.left, rect.top, 0);
	m_StaTitle5.SetFontColor(0xAEAFB1);
	m_StaTitle5.SetWindowText(GameDataSetQuery()->GetStr(160635));
	m_StaData5.Init(rect.left, rect.top, 3);
	m_StaData5.SetStaticPosType(2);

	m_StaTitle8.Init(rect.left, rect.top, 0);
	m_StaTitle8.SetFontColor(0xAEAFB1);
	m_StaTitle8.SetWindowText(GameDataSetQuery()->GetStr(190000));
	m_StaData8.Init(rect.left, rect.top, 3);
	m_StaData8.SetStaticPosType(2);

	m_BtnDetail1.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnDetail2.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnDetail4.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnDetail3.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnDetail5.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnDetail8.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);

	m_StaTitle6.Init(rect.left, rect.top, 0);
	m_StaTitle6.SetFontColor(0xAEAFB1);
	m_StaTitle6.SetWindowText(GameDataSetQuery()->GetStr(160730));
	m_StaData6.Init(rect.left, rect.top, 0);
	m_StaData6.SetWindowText("");
	m_BtnDetail6.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);

	m_StaTitle7.Init(rect.left, rect.top, 0);
	m_StaTitle7.SetFontColor(0xAEAFB1);
	m_StaTitle7.SetWindowText(GameDataSetQuery()->GetStr(160731));
	m_StaData7.Init(rect.left, rect.top, 0);
	m_StaData7.SetWindowText("");
	m_BtnDetail7.Init(rect.left, rect.top, "Particular_SM", 0, 0, "NULL", 2);
	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");

	this->ClearTexts () ;
	m_strBg = "NSContributeBG" ;
	return TRUE;
}

void CDlgContribute::ClearTexts()
{
	if ( !m_bCreated )
		return ;
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaData1.SetWindowText ( NULL ) ;
	m_StaData2.SetWindowText ( NULL ) ;
	m_StaData3.SetWindowText ( NULL ) ;
	m_StaData4.SetWindowText ( NULL ) ;
	m_StaData5.SetWindowText ( NULL ) ;
	m_StaData8.SetWindowText ( NULL ) ;
}

void CDlgContribute::SetMode(int nMode)
{
	this->ClearTexts () ;
	m_nMode = nMode ;
	char szText[256] = "" ;
	UCHAR ucType = g_objHero.GetDataEBC () ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szText, pDataSet->GetStr ( 160678 ), pszRank ) ;
	m_StaTitle.SetWindowText ( szText ) ;
	_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
	m_StaData1.SetWindowText ( szText ) ;
	_itoa ( ( int )g_objHero.GetData2768 (), szText, 10 ) ;
	m_StaData2.SetWindowText ( szText ) ;
	_itoa ( ( int )g_objHero.GetData276C (), szText, 10 ) ;
	m_StaData4.SetWindowText ( szText ) ;
	_itoa ( ( int )g_objHero.GetData2770 (), szText, 10 ) ;
	m_StaData3.SetWindowText ( szText ) ;
	_itoa ( ( int )g_objHero.GetData2774 (), szText, 10 ) ;
	m_StaData5.SetWindowText ( szText ) ;
	_itoa ( ( int )g_objHero.GetProfferEmoney (), szText, 10 ) ;
	m_StaData8.SetWindowText ( szText ) ;
}

void CDlgContribute::QueryContribute()
{
	g_objHero.ClearRecord2780 () ;
	if ( m_nMode == 0 )
	{
		g_objHero.SendName106 ( m_nType, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	if ( m_nMode == 1 )
	{
		g_objHero.QuerySynAttr ( g_objHero.m_idData6360 ) ;
		g_objHero.SendName111 ( ( USHORT )m_nType, g_objHero.m_idData6360, 0 ) ;
	}
	this->EnableWindow ( false ) ;
}

void CDlgContribute::OnBtnDetail5()
{
	m_nType = 3 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail3()
{
	m_nType = 5 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail4()
{
	m_nType = 4 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail2()
{
	m_nType = 2 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail1()
{
	m_nType = 1 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail6()
{
	m_nType = 7 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail7()
{
	m_nType = 8 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnDetail8()
{
	m_nType = 6 ;
	this->QueryContribute () ;
}

void CDlgContribute::OnBtnClose()
{
	this->EnableWindow(false);
}
