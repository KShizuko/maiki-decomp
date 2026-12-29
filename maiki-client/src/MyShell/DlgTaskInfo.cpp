#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskInfo.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TSI_TASK_ABANDON	= 0xB9 ;

static void TsiPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgTaskInfo::CDlgTaskInfo(CWnd* pParent )
	: CMyDialog(CDlgTaskInfo::IDD, pParent)
{
	m_strUp = "";
	m_strDown = "";
	m_idTask = 0;
}


void CDlgTaskInfo::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1394, m_StaName);
	DDX_Control(pDX, 1392, m_StaInfo1);
	DDX_Control(pDX, 1393, m_StaInfo2);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1934, m_BtnDownNext);
	DDX_Control(pDX, 1931, m_BtnUpNext);
	DDX_Control(pDX, 1932, m_BtnDownPrev);
	DDX_Control(pDX, 1930, m_BtnUpPrev);
	DDX_Control(pDX, 1929, m_SliDown);
	DDX_Control(pDX, 1928, m_SliUp);
	DDX_Control(pDX, 1926, m_BtnHelp);
	DDX_Control(pDX, 1933, m_BtnClose);
	DDX_Control(pDX, 1094, m_EdtDown);
	DDX_Control(pDX, 1093, m_EdtUp);
	DDX_Control(pDX, 1923, m_BtnSynopsis);
	DDX_Control(pDX, 1925, m_BtnAbandon);
	DDX_Control(pDX, 1924, m_BtnDetail);
	DDX_Control(pDX, 1221, m_BtnCloseX);
	DDX_Text(pDX, 1093, m_strUp);
	DDX_Text(pDX, 1094, m_strDown);
}


BEGIN_MESSAGE_MAP(CDlgTaskInfo, CMyDialog)
	ON_BN_CLICKED(1221, OnBtnCloseX)
	ON_BN_CLICKED(1925, OnBtnAbandon)
	ON_BN_CLICKED(1933, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgTaskInfo::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			TsiPlayLayoutSound ( this, CDlgTaskInfo::IDD, "SoundOpen" ) ;
			m_StaName.SetWindowText ( "" ) ;
			char szText[256] = "" ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 61150 ), 0 ) ;
			m_StaInfo2.SetWindowText ( szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 61151 ), 0 ) ;
			m_StaInfo1.SetWindowText ( szText ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61152 ) ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTaskInfo::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SliUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SliDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAbandon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSynopsis.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUpPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDownPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUpNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDownNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgTaskInfo::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgTaskInfo::GetDlgRect ( rect ) ;

	m_BtnCloseX.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose" ) ;
	m_BtnAbandon.Init ( rect.left, rect.top, "TaskAbandon" ) ;
	m_BtnSynopsis.Init ( rect.left, rect.top, "TaskSynopsis" ) ;
	m_BtnDetail.Init ( rect.left, rect.top, "TaskHideInfo" ) ;
	m_EdtUp.Init ( rect.left, rect.top, false, "TaskLogBG04" ) ;
	m_EdtDown.Init ( rect.left, rect.top, false, "TaskLogBG04" ) ;
	m_BtnUpPrev.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnDownPrev.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnUpNext.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnDownNext.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaInfo2.Init ( rect.left, rect.top, 3 ) ;
	m_StaInfo2.SetFontType ( 1 ) ;
	m_StaInfo1.Init ( rect.left, rect.top, 3 ) ;
	m_StaInfo1.SetFontType ( 1 ) ;
	m_StaName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.SetFontType ( 1 ) ;
	m_SliUp.Init ( rect.left, rect.top, "PublicBtnDrag", true, "ShopPageSash" ) ;
	m_SliUp.SetOffset ( 3, 15 ) ;
	m_SliUp.SetSliderWidth ( 93 ) ;
	m_SliUp.SetMaxValue ( 100 ) ;
	m_SliDown.Init ( rect.left, rect.top, "PublicBtnDrag", true, "ShopPageSash" ) ;
	m_SliDown.SetOffset ( 3, 15 ) ;
	m_SliDown.SetSliderWidth ( 93 ) ;
	m_SliDown.SetMaxValue ( 100 ) ;
	m_strBg = "PublicBG01" ;

	return TRUE;
}

void CDlgTaskInfo::OnBtnCloseX()
{
	EnableWindow ( false ) ;
}

void CDlgTaskInfo::OnBtnAbandon()
{
	if ( m_idTask != 0 )
		CDlgTaskInfo::GetParent()->PostMessage ( WM_MY_MESSAGE, TSI_TASK_ABANDON, 10 ) ;
}

void CDlgTaskInfo::SetTaskInfo()
{
	if ( !m_bShow )
		EnableWindow ( true ) ;
	m_strUp = "" ;
	m_strDown = "" ;
	CDlgTaskInfo::UpdateData ( false ) ;
	DWORD* pRecord = &g_objHero.m_dwTaskData5080 ;
	if ( pRecord )
	{
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61150 ), g_objHero.m_dwTaskData5088 ) ;
		m_StaInfo1.SetWindowText ( szText ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 61151 ), g_objHero.m_dwTaskData5084 ) ;
		m_StaInfo2.SetWindowText ( szText ) ;
		m_idTask = g_objHero.m_dwTaskData5080 ;
		CHero::TaskInfo* pTask = g_objHero.GetTask ( g_objHero.m_dwTaskData5080 ) ;
		if ( pTask )
		{
			m_StaName.SetWindowText ( pTask->str28.c_str () ) ;
			m_strUp = pTask->setB[0]->str2.c_str () ;
			m_strDown = pTask->setB[0]->str1.c_str () ;
			CDlgTaskInfo::UpdateData ( false ) ;
		}
	}
}

void CDlgTaskInfo::OnBtnClose()
{
	TsiPlayLayoutSound ( this, CDlgTaskInfo::IDD, "SoundClose" ) ;
	EnableWindow ( false ) ;
}
