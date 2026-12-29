#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskLog.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TKL_MSG_BF			= 0xBF ;
const int	TKL_CLOSE			= 0xB2 ;

static void TklPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

static CHero::TaskInfo* TklGetTaskByIndex(int nIndex)
{
	if ( nIndex < 0 )
		return NULL ;
	return g_objHero.m_setTask[nIndex] ;
}

CDlgTaskLog::CDlgTaskLog(CWnd* pParent )
	: CMyDialog(CDlgTaskLog::IDD, pParent)
{
	m_nMode = 0;
	m_nKind = 0;
	m_nCurIndex = -1;
	m_btNewTask = 0;
	m_dwFlashTime = 0;
	m_bFlash = false;
}


void CDlgTaskLog::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1927, m_BtnPrev);
	DDX_Control(pDX, 1928, m_BtnNext);
	DDX_Control(pDX, 1926, m_BtnHelp);
	DDX_Control(pDX, 1221, m_BtnClose);
	DDX_Control(pDX, 1618, m_ChkLegend);
	DDX_Control(pDX, 1616, m_ChkNormal);
	DDX_Control(pDX, 1615, m_ChkAll);
	DDX_Control(pDX, 1617, m_ChkMercenary);
	DDX_Control(pDX, 1619, m_ChkRoyal);
	DDX_Control(pDX, 1925, m_ChkPotential);
	DDX_Control(pDX, 1923, m_ChkCurrent);
	DDX_Control(pDX, 1924, m_ChkComplete);
	DDX_Control(pDX, 1094, m_EdtInfo);
	DDX_Control(pDX, 1916, m_LstTask);
	DDX_Control(pDX, 1920, m_BtnLevel);
	DDX_Control(pDX, 1921, m_BtnName);
	DDX_Control(pDX, 1922, m_BtnDifficulty);
}


BEGIN_MESSAGE_MAP(CDlgTaskLog, CMyDialog)
	ON_BN_CLICKED(1923, OnChkCurrent)
	ON_BN_CLICKED(1924, OnChkComplete)
	ON_BN_CLICKED(1925, OnChkPotential)
	ON_BN_CLICKED(1615, OnChkAll)
	ON_BN_CLICKED(1616, OnChkNormal)
	ON_BN_CLICKED(1617, OnChkMercenary)
	ON_BN_CLICKED(1618, OnChkLegend)
	ON_BN_CLICKED(1619, OnChkRoyal)
	ON_BN_CLICKED(1221, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgTaskLog::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			TklPlayLayoutSound ( this, CDlgTaskLog::IDD, "SoundOpen" ) ;
			if ( m_nCurIndex != -1 || g_objHero.m_idCurTask != 0 )
				CDlgTaskLog::SetListFlash ( 0, true ) ;
		}
		else
			CDlgTaskLog::GetParent()->PostMessage ( WM_MY_MESSAGE, TKL_MSG_BF, 0xC8 ) ;
	}
	else if ( message == LB_SETSEL )
	{
		if ( wParam == 2 && lParam != -1 )
			CDlgTaskLog::SelectTask ( lParam ) ;
		if ( lParam == 0 )
		{
			if ( g_objHero.m_idCurTask != 0 )
			{
				g_objHero.m_idCurTask = lParam ;
				m_objEffect.Add ( "TaskComplete", 0, 0, 0, 0 ) ;
				m_LstTask.SendMessage ( LB_DELETESTRING, lParam, lParam ) ;
			}
			m_LstTask.SetItemFlash ( 0, 0 ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgTaskLog::ShowEffect()
{
	CMyPos posWorld, posShow ;
	g_objGameMap.Screen2World ( m_Pnt.x, m_Pnt.y, posWorld.x, posWorld.y ) ;
	g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posShow.x, posShow.y ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( posShow.x, posShow.y, NULL ) ;
}

void CDlgTaskLog::SetCurIndex(int nIndex)
{
	m_nCurIndex = nIndex ;
}

BOOL CDlgTaskLog::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgTaskLog::GetDlgRect ( rect ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61153 ) ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_ChkCurrent.Init ( rect.left, rect.top, "TaskLogBtn01", 2 ) ;
	m_ChkComplete.Init ( rect.left, rect.top, "TaskLogBtn02", 2 ) ;
	m_ChkPotential.Init ( rect.left, rect.top, "TaskLogBtn03", 2 ) ;
	m_BtnLevel.Init ( rect.left, rect.top, "TaskLogBtn09" ) ;
	m_BtnName.Init ( rect.left, rect.top, "TaskLogBtn11" ) ;
	m_BtnDifficulty.Init ( rect.left, rect.top, "TaskLogBtn10" ) ;
	m_ChkAll.Init ( rect.left, rect.top, "TaskLogBtn04", 2 ) ;
	m_ChkNormal.Init ( rect.left, rect.top, "TaskLogBtn05", 2 ) ;
	m_ChkMercenary.Init ( rect.left, rect.top, "TaskLogBtn06", 2 ) ;
	m_ChkLegend.Init ( rect.left, rect.top, "TaskLogBtn07", 2 ) ;
	m_ChkRoyal.Init ( rect.left, rect.top, "TaskLogBtn08", 2 ) ;
	m_EdtInfo.Init ( rect.left, rect.top, true, "TaskLogBG03", 2 ) ;
	m_LstTask.Init ( rect.left, rect.top, NULL, 2, 0, 1 ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "PublicSelectL" ) ;
	m_BtnNext.Init ( rect.left, rect.top, "PublicSelectR" ) ;
	m_LstTask.SetParentCob ( this ) ;
	m_ChkCurrent.SetCheckValue ( 0 ) ;
	m_ChkComplete.SetCheckValue ( 1 ) ;
	m_ChkPotential.SetCheckValue ( 1 ) ;
	m_LstTask.SendMessage ( LB_RESETCONTENT, 0, 0 ) ;
	CDlgTaskLog::SetKindCheck ( 0 ) ;
	m_strBg = "PetBG" ;

	return TRUE;
}

BOOL CDlgTaskLog::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		IAni* ListAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  "TaskLogBG02",
														  EXIGENCE_IMMEDIATE ) ;
		if ( ListAni != NULL )
			ListAni->Show ( 0, m_Pnt.x + 20, m_Pnt.y + 150 ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkCurrent.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkComplete.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkPotential.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnDifficulty.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkNormal.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkMercenary.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkLegend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRoyal.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EdtInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstTask.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		CDlgTaskLog::ShowEffect () ;
	}
	return true ;
}

void CDlgTaskLog::SetListFlash(int nIndex, bool bFlag)
{
	m_LstTask.SetItemFlash ( nIndex, bFlag ) ;
	m_nCurIndex = -1 ;
}

void CDlgTaskLog::UpdateTaskList()
{
	if ( !m_bCreated )
		return ;
	m_LstTask.SendMessage ( LB_RESETCONTENT, 0, 0 ) ;
	m_setTaskIndex.erase ( m_setTaskIndex.begin (), m_setTaskIndex.end () ) ;
	switch ( m_nMode )
	{
	case 0:
		{
			char szText[128] ;
			if ( g_objHero.m_idCurTask != 0 )
			{
				sprintf ( szText, "%-14d%-14s%-14d", g_objHero.m_dwCurTaskData50C8, g_objHero.m_strCurTask.c_str (), g_objHero.m_dwCurTaskData ) ;
				m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szText ) ;
				m_setTaskIndex.push_back ( g_objHero.m_idCurTask ) ;
			}
			else if ( m_nCurIndex != -1 )
			{
				CHero::TaskInfo* pTask = g_objHero.GetTaskByStateIndex ( m_nCurIndex ) ;
				if ( pTask )
				{
					sprintf ( szText, "%-14d%-14s%-14d", pTask->text.head.dwData3C, pTask->str28.c_str (), pTask->head.dwData0C ) ;
					m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szText ) ;
					m_setTaskIndex.push_back ( pTask->head.id ) ;
				}
			}
			for ( int i = 0; i < ( int )g_objHero.m_setTaskState.size (); i++ )
			{
				CHero::TaskInfo* pTask = g_objHero.GetTaskByStateIndex ( i ) ;
				if ( !pTask )
					continue ;
				if ( i == m_nCurIndex )
					continue ;
				if ( m_nKind != 0 && pTask->head.dwData8 != ( DWORD )m_nKind )
					continue ;
				if ( pTask->head.dwData10[0] == 0 )
					continue ;
				sprintf ( szText, "%-14d%-14s%-14d", pTask->text.head.dwData3C, pTask->str28.c_str (), pTask->head.dwData0C ) ;
				m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szText ) ;
				m_setTaskIndex.push_back ( pTask->head.id ) ;
			}
		}
		break ;
	case 1:
		{
			char szText[104] ;
			for ( int i = 0; i < ( int )g_objHero.m_setTaskId.size (); i++ )
			{
				CHero::TaskInfo* pTask = g_objHero.GetTaskByIdIndex ( i ) ;
				if ( !pTask )
					continue ;
				if ( m_nKind != 0 && pTask->head.dwData8 != ( DWORD )m_nKind )
					continue ;
				if ( pTask->head.dwData10[2] == 0 )
					continue ;
				sprintf ( szText, "%-14d%-14s%-14d", pTask->text.head.dwData3C, pTask->str28.c_str (), pTask->head.dwData0C ) ;
				m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szText ) ;
				m_setTaskIndex.push_back ( pTask->head.id ) ;
			}
		}
		break ;
	case 2:
		CDlgTaskLog::OnChkPotential () ;
		break ;
	}
}

void CDlgTaskLog::SelectTask(int nIndex)
{
	m_nMode = 3 ;
	if ( nIndex != -1 )
	{
		g_objHero.m_dwTaskData5080 = 0 ;
		g_objHero.m_dwTaskData5088 = 0 ;
		g_objHero.m_dwTaskData5084 = 0 ;
		::PostCmd ( CMD_NORMAL + 174, 0 ) ;
		g_objHero.SendTaskAction5 ( m_setTaskIndex[nIndex] ) ;
	}
}

void CDlgTaskLog::OnChkCurrent()
{
	m_nMode = 0 ;
	g_objHero.ClearTaskState () ;
	g_objHero.SendMsg2046Action1 () ;
	m_ChkCurrent.SetCheckValue ( 0 ) ;
	m_ChkComplete.SetCheckValue ( 1 ) ;
	m_ChkPotential.SetCheckValue ( 1 ) ;
}

void CDlgTaskLog::OnChkComplete()
{
	m_nMode = 1 ;
	g_objHero.m_setTaskId.erase ( g_objHero.m_setTaskId.begin (), g_objHero.m_setTaskId.end () ) ;
	g_objHero.SendTaskAction3 () ;
	m_ChkCurrent.SetCheckValue ( 1 ) ;
	m_ChkComplete.SetCheckValue ( 0 ) ;
	m_ChkPotential.SetCheckValue ( 1 ) ;
}

void CDlgTaskLog::OnChkPotential()
{
	char szText[104] ;
	m_nMode = 2 ;
	m_LstTask.SendMessage ( LB_RESETCONTENT, 0, 0 ) ;
	m_setTaskIndex.erase ( m_setTaskIndex.begin (), m_setTaskIndex.end () ) ;
	int nAmount = g_objHero.m_setTask.size () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CHero::TaskInfo* pTask = TklGetTaskByIndex ( i ) ;
		int nStates = g_objHero.m_setTaskState.size () ;
		int j ;
		for ( j = 0; j < nStates; j++ )
		{
			CHero::TaskInfo* pState = g_objHero.GetTaskByStateIndex ( j ) ;
			if ( !pState )
				break ;
			if ( pState->head.id == pTask->head.id )
				break ;
		}
		if ( j != nStates )
			continue ;
		int nIds = g_objHero.m_setTaskId.size () ;
		for ( j = 0; j < nIds; j++ )
		{
			CHero::TaskInfo* pDone = g_objHero.GetTaskByIdIndex ( j ) ;
			if ( pDone && pDone->head.id == pTask->head.id )
				break ;
		}
		if ( j != nIds )
			continue ;
		if ( m_nKind != 0 && pTask->head.dwData8 != ( DWORD )m_nKind )
			continue ;
		if ( pTask->text.head.dwData0 == 0 )
			continue ;
		sprintf ( szText, "%-14d%-14s%-14d", pTask->text.head.dwData3C, pTask->str28.c_str (), pTask->head.dwData0C ) ;
		m_LstTask.SendMessage ( LB_ADDSTRING, 0, ( LPARAM )szText ) ;
		m_setTaskIndex.push_back ( pTask->head.id ) ;
	}
	m_ChkCurrent.SetCheckValue ( 1 ) ;
	m_ChkComplete.SetCheckValue ( 1 ) ;
	m_ChkPotential.SetCheckValue ( 0 ) ;
}

void CDlgTaskLog::SetKindCheck(int nKind)
{
	m_ChkAll.SetCheckValue ( 1 ) ;
	m_ChkNormal.SetCheckValue ( 1 ) ;
	m_ChkLegend.SetCheckValue ( 1 ) ;
	m_ChkRoyal.SetCheckValue ( 1 ) ;
	m_ChkMercenary.SetCheckValue ( 1 ) ;
	switch ( nKind )
	{
	case 0:
		m_ChkAll.SetCheckValue ( 0 ) ;
		break ;
	case 1:
		m_ChkNormal.SetCheckValue ( 0 ) ;
		break ;
	case 2:
		m_ChkMercenary.SetCheckValue ( 0 ) ;
		break ;
	case 3:
		m_ChkLegend.SetCheckValue ( 0 ) ;
		break ;
	case 4:
		m_ChkRoyal.SetCheckValue ( 0 ) ;
		break ;
	}
}

void CDlgTaskLog::OnChkAll()
{
	CDlgTaskLog::SetKindCheck ( 0 ) ;
	m_nKind = 0 ;
	::PostCmd ( CMD_NORMAL + 174, 0 ) ;
}

bool CDlgTaskLog::SwitchFlash()
{
	m_bFlash = ( m_bFlash != 1 ) ;
	return m_bFlash ;
}

void CDlgTaskLog::OnChkNormal()
{
	CDlgTaskLog::SetKindCheck ( 1 ) ;
	m_nKind = 1 ;
	::PostCmd ( CMD_NORMAL + 174, 0 ) ;
}

void CDlgTaskLog::OnChkMercenary()
{
	CDlgTaskLog::SetKindCheck ( 2 ) ;
	m_nKind = 2 ;
	::PostCmd ( CMD_NORMAL + 174, 0 ) ;
}

void CDlgTaskLog::OnChkLegend()
{
	CDlgTaskLog::SetKindCheck ( 3 ) ;
	m_nKind = 3 ;
	::PostCmd ( CMD_NORMAL + 174, 0 ) ;
}

void CDlgTaskLog::OnChkRoyal()
{
	CDlgTaskLog::SetKindCheck ( 4 ) ;
	m_nKind = 4 ;
	::PostCmd ( CMD_NORMAL + 174, 0 ) ;
}

void CDlgTaskLog::OnBtnClose()
{
	TklPlayLayoutSound ( this, CDlgTaskLog::IDD, "SoundClose" ) ;
	CDlgTaskLog::GetParent()->PostMessage ( WM_MY_MESSAGE, TKL_CLOSE, 0 ) ;
}
