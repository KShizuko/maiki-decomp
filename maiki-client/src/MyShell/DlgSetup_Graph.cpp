#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Graph.h"

#include "Hero.h"
#include "Role.h"
#include "3DGamemap.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GRA_ON_SETUP_SHIFT	= 0x72 ;

CDlgSetup_Graph::CDlgSetup_Graph(CWnd* pParent )
	: CMyDialog(CDlgSetup_Graph::IDD, pParent)
{
}


void CDlgSetup_Graph::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1915, m_ImgGraph);
	DDX_Control(pDX, 1581, m_ChkSimpleShadow);
	DDX_Control(pDX, 1582, m_ChkNoShadow);
	DDX_Control(pDX, IDC_CHK_WEATHER, m_ChkWeather);
	DDX_Control(pDX, IDC_CHK_SHADOW, m_ChkShadow);
	DDX_Control(pDX, IDC_CHK_ROLENAME, m_ChkRoleName);
}

BEGIN_MESSAGE_MAP(CDlgSetup_Graph, CMyDialog)
	ON_BN_CLICKED(IDC_CHK_ROLENAME, OnChkRolename)
	ON_BN_CLICKED(IDC_CHK_SHADOW, OnChkShadow)
	ON_BN_CLICKED(IDC_CHK_WEATHER, OnChkWeather)
	ON_BN_CLICKED(1581, OnChkSimpleShadow)
	ON_BN_CLICKED(1582, OnChkNoShadow)
END_MESSAGE_MAP()

LRESULT CDlgSetup_Graph::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSetup_Graph::ResetChecks()
{
	m_ChkRoleName.SetCheckValue(1);
	m_ChkShadow.SetCheckValue(1);
	m_ChkWeather.SetCheckValue(1);
	m_ChkSimpleShadow.SetCheckValue(0);
}

BOOL CDlgSetup_Graph::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSetup_Graph::GetDlgRect ( rect ) ;
	m_ChkRoleName.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkWeather.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkShadow.Init(rect.left,rect.top,"RealShadow",2);
	m_ChkShadow.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 61144 ), 0xffffff ) ;
	m_ChkSimpleShadow.Init(rect.left,rect.top,"SimplyShadow",2);
	m_ChkSimpleShadow.SetTipShow ( (char*)GameDataSetQuery()->GetStr ( 61145 ), 0xffffff ) ;
	m_ImgGraph.Init ( rect.left, rect.top, "DialogSetGraph", 2 ) ;
	return TRUE;
}

void CDlgSetup_Graph::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_ChkRoleName.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ChkShadow.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ChkWeather.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ChkSimpleShadow.Show(m_Pnt.x+x,m_Pnt.y+y);
		m_ImgGraph.Show(m_Pnt.x+x,m_Pnt.y+y);
	}
}

void CDlgSetup_Graph::OnChkRolename()
{
	if ( m_ChkRoleName.GetCheckValue () )
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61146 ), GameDataSetQuery()->GetStr ( 61147 ) ) ;
	else
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61146 ), GameDataSetQuery()->GetStr ( 61148 ) ) ;
	g_objGameMap.SetShowMapObjInfoFlag(m_ChkRoleName.GetCheckValue());
	CDlgSetup_Graph::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRA_ON_SETUP_SHIFT, m_ChkRoleName.GetCheckValue() ) ;
}

void CDlgSetup_Graph::OnChkShadow()
{
	if ( CRole::s_nShadowType == CRole::SHADOW_REAL )
	{
		m_ChkShadow.SetCheckValue ( 1 ) ;
	}
	else
	{
		CRole::s_nShadowType = CRole::SHADOW_REAL ;
		m_ChkSimpleShadow.SetCheckValue ( 0 ) ;
	}
}

void CDlgSetup_Graph::OnChkWeather()
{
	if ( m_ChkWeather.GetCheckValue () )
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61149 ), GameDataSetQuery()->GetStr ( 61147 ) ) ;
	else
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61149 ), GameDataSetQuery()->GetStr ( 61148 ) ) ;
}

void CDlgSetup_Graph::OnChkSimpleShadow()
{
	if ( CRole::s_nShadowType == CRole::SHADOW_SIMPLE )
	{
		m_ChkSimpleShadow.SetCheckValue ( 1 ) ;
	}
	else
	{
		CRole::s_nShadowType = CRole::SHADOW_SIMPLE ;
		m_ChkShadow.SetCheckValue ( 0 ) ;
	}
}

void CDlgSetup_Graph::OnChkNoShadow()
{
}
