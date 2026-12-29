#include "stdafx.h"
#include "myshell.h"
#include "DlgMercenary.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgMercenary::CDlgMercenary(CWnd* pParent )
	: CMyDialog(CDlgMercenary::IDD, pParent)
{
}


void CDlgMercenary::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2016, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1187, m_BtnAll);
	DDX_Control(pDX, 2018, m_BtnGradeA);
	DDX_Control(pDX, 2019, m_BtnGradeB);
	DDX_Control(pDX, 2020, m_BtnGradeC);
	DDX_Control(pDX, 2021, m_BtnGradeD);
	DDX_Control(pDX, 1615, m_BtnGradeS);
	DDX_Control(pDX, 1616, m_BtnTaskName);
	DDX_Control(pDX, 1617, m_BtnPublisher);
	DDX_Control(pDX, 1618, m_BtnTaskLevel);
	DDX_Control(pDX, 1599, m_LstTask);
	DDX_Control(pDX, 1619, m_BtnPageUp);
	DDX_Control(pDX, 1860, m_StaPage);
	DDX_Control(pDX, 1748, m_BtnPageDown);
	DDX_Control(pDX, 1622, m_BtnInfo);
	DDX_Control(pDX, 1623, m_BtnAccept);
}

BEGIN_MESSAGE_MAP(CDlgMercenary, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1187, OnBtnAll)
	ON_BN_CLICKED(2018, OnBtnGradeA)
	ON_BN_CLICKED(2019, OnBtnGradeB)
	ON_BN_CLICKED(2020, OnBtnGradeC)
	ON_BN_CLICKED(2021, OnBtnGradeD)
	ON_BN_CLICKED(1615, OnBtnGradeS)
	ON_BN_CLICKED(1616, OnBtnTaskName)
	ON_BN_CLICKED(1617, OnBtnPublisher)
	ON_BN_CLICKED(1618, OnBtnTaskLevel)
	ON_BN_CLICKED(1619, OnBtnPageUp)
	ON_BN_CLICKED(1748, OnBtnPageDown)
	ON_BN_CLICKED(1622, OnBtnInfo)
	ON_BN_CLICKED(1623, OnBtnAccept)
END_MESSAGE_MAP()

LRESULT CDlgMercenary::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMercenary::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMercenary::GetDlgRect ( rect ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61134 ) ) ;
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaPage.SetFontType ( 2 ) ;
	m_StaPage.SetWindowText ( "1/2" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnAll.Init ( rect.left, rect.top, "TaskLogBtn12" ) ;
	m_BtnAll.SetEffectType ( 2 ) ;
	m_BtnGradeA.Init ( rect.left, rect.top, "TaskLogBtn13" ) ;
	m_BtnGradeA.SetEffectType ( 2 ) ;
	m_BtnGradeB.Init ( rect.left, rect.top, "TaskLogBtn14" ) ;
	m_BtnGradeB.SetEffectType ( 2 ) ;
	m_BtnGradeC.Init ( rect.left, rect.top, "TaskLogBtn15" ) ;
	m_BtnGradeC.SetEffectType ( 2 ) ;
	m_BtnGradeD.Init ( rect.left, rect.top, "TaskLogBtn16" ) ;
	m_BtnGradeD.SetEffectType ( 2 ) ;
	m_BtnGradeS.Init ( rect.left, rect.top, "TaskLogBtn17" ) ;
	m_BtnGradeS.SetEffectType ( 2 ) ;
	m_BtnTaskName.Init ( rect.left, rect.top, "TaskLogBtn11" ) ;
	m_BtnTaskName.SetEffectType ( 4 ) ;
	m_BtnPublisher.Init ( rect.left, rect.top, "Promulgator" ) ;
	m_BtnPublisher.SetEffectType ( 3 ) ;
	m_BtnTaskLevel.Init ( rect.left, rect.top, "TaskLogBtn09" ) ;
	m_BtnTaskLevel.SetEffectType ( 4 ) ;
	m_LstTask.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_LstTask.SetParentCob ( this ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPageUp.SetEffectType ( 1 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnPageDown.SetEffectType ( 1 ) ;
	m_BtnInfo.Init ( rect.left, rect.top, "TaskInfo" ) ;
	m_BtnInfo.SetEffectType ( 2 ) ;
	m_BtnAccept.Init ( rect.left, rect.top, "TaskAccept" ) ;
	m_BtnAccept.SetEffectType ( 2 ) ;
	m_strBg = "PetBG" ;

	return TRUE;
}

BOOL CDlgMercenary::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnAll.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnGradeA.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnGradeB.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnGradeC.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnGradeD.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnGradeS.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnTaskName.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPublisher.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnTaskLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_LstTask.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnAccept.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
			return false ;
	}
	return true ;
}

void CDlgMercenary::FillTestTasks()
{
	m_LstTask.SendMessage ( LB_RESETCONTENT ) ;
	char szTask[128] = "" ;
	sprintf ( szTask, "%-14s%-14s%-14s", "测试任务1", "温亦库", "A" ) ;
	m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szTask ) ;
	sprintf ( szTask, "%-14s%-14s%-14s", "测试任务2", "陈宏展", "B" ) ;
	m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szTask ) ;
}

void CDlgMercenary::OnBtnTaskName()
{
	CDlgMercenary::FillTestTasks () ;
}

void CDlgMercenary::OnBtnClose()
{
	CDlgMercenary::EnableWindow ( false ) ;
}

void CDlgMercenary::OnBtnHelp()
{
}

void CDlgMercenary::OnBtnAll()
{
}

void CDlgMercenary::OnBtnGradeA()
{
}

void CDlgMercenary::OnBtnGradeB()
{
}

void CDlgMercenary::OnBtnGradeC()
{
}

void CDlgMercenary::OnBtnGradeD()
{
}

void CDlgMercenary::OnBtnGradeS()
{
}

void CDlgMercenary::OnBtnPublisher()
{
}

void CDlgMercenary::OnBtnTaskLevel()
{
}

void CDlgMercenary::OnBtnPageUp()
{
}

void CDlgMercenary::OnBtnPageDown()
{
}

void CDlgMercenary::OnBtnInfo()
{
}

void CDlgMercenary::OnBtnAccept()
{
}
