#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleTaskBar.h"

#include "Hero.h"
#include "CastleManager.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const UINT	CASTLETASKBAR_AMOUNT	= 10 ;

CDlgCastleTaskBar::CDlgCastleTaskBar(CWnd* pParent )
	: CMyDialog(CDlgCastleTaskBar::IDD, pParent)
{
	m_pImgObj[0] = &m_ImgObj1 ;
	m_pImgObj[1] = &m_ImgObj2 ;
	m_pImgObj[2] = &m_ImgObj3 ;
	m_pImgObj[3] = &m_ImgObj4 ;
	m_pImgObj[4] = &m_ImgObj5 ;
	m_pImgObj[5] = &m_ImgObj6 ;
	m_pImgObj[6] = &m_ImgObj7 ;
	m_pImgObj[7] = &m_ImgObj8 ;
	m_pImgObj[8] = &m_ImgObj9 ;
	m_pImgObj[9] = &m_ImgObj10 ;
	m_pBtnPlace[0] = &m_BtnPlace1 ;
	m_pBtnPlace[1] = &m_BtnPlace2 ;
	m_pBtnPlace[2] = &m_BtnPlace3 ;
	m_pBtnPlace[3] = &m_BtnPlace4 ;
	m_pBtnPlace[4] = &m_BtnPlace5 ;
	m_pBtnPlace[5] = &m_BtnPlace6 ;
	m_pBtnPlace[6] = &m_BtnPlace7 ;
	m_pBtnPlace[7] = &m_BtnPlace8 ;
	m_pBtnPlace[8] = &m_BtnPlace9 ;
	m_pBtnPlace[9] = &m_BtnPlace10 ;
	m_pImgRemoveObj[0] = &m_ImgRemoveObj1 ;
	m_pImgRemoveObj[1] = &m_ImgRemoveObj2 ;
	m_pImgRemoveObj[2] = &m_ImgRemoveObj3 ;
	m_pImgRemoveObj[3] = &m_ImgRemoveObj4 ;
	m_pImgRemoveObj[4] = &m_ImgRemoveObj5 ;
	m_pImgRemoveObj[5] = &m_ImgRemoveObj6 ;
	m_pImgRemoveObj[6] = &m_ImgRemoveObj7 ;
	m_pImgRemoveObj[7] = &m_ImgRemoveObj8 ;
	m_pImgRemoveObj[8] = &m_ImgRemoveObj9 ;
	m_pImgRemoveObj[9] = &m_ImgRemoveObj10 ;
	m_pBtnRemove[0] = &m_BtnRemove1 ;
	m_pBtnRemove[1] = &m_BtnRemove2 ;
	m_pBtnRemove[2] = &m_BtnRemove3 ;
	m_pBtnRemove[3] = &m_BtnRemove4 ;
	m_pBtnRemove[4] = &m_BtnRemove5 ;
	m_pBtnRemove[5] = &m_BtnRemove6 ;
	m_pBtnRemove[9] = &m_BtnRemove10 ;
	m_pBtnRemove[6] = &m_BtnRemove7 ;
	m_pBtnRemove[7] = &m_BtnRemove8 ;
	m_pBtnRemove[8] = &m_BtnRemove9 ;
}


void CDlgCastleTaskBar::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2541, m_BtnRemoveBg);
	DDX_Control(pDX, 2552, m_BtnRemove10);
	DDX_Control(pDX, 2550, m_BtnRemove9);
	DDX_Control(pDX, 2548, m_BtnRemove8);
	DDX_Control(pDX, 2546, m_BtnRemove7);
	DDX_Control(pDX, 2544, m_BtnRemove6);
	DDX_Control(pDX, 2540, m_BtnRemove5);
	DDX_Control(pDX, 2538, m_BtnRemove4);
	DDX_Control(pDX, 2536, m_BtnRemove3);
	DDX_Control(pDX, 2534, m_BtnRemove2);
	DDX_Control(pDX, 2532, m_BtnRemove1);
	DDX_Control(pDX, 2551, m_ImgRemoveObj10);
	DDX_Control(pDX, 2549, m_ImgRemoveObj9);
	DDX_Control(pDX, 2547, m_ImgRemoveObj8);
	DDX_Control(pDX, 2545, m_ImgRemoveObj7);
	DDX_Control(pDX, 2543, m_ImgRemoveObj6);
	DDX_Control(pDX, 2539, m_ImgRemoveObj5);
	DDX_Control(pDX, 2537, m_ImgRemoveObj4);
	DDX_Control(pDX, 2535, m_ImgRemoveObj3);
	DDX_Control(pDX, 2533, m_ImgRemoveObj2);
	DDX_Control(pDX, 2531, m_ImgRemoveObj1);
	DDX_Control(pDX, 2530, m_BtnPlace10);
	DDX_Control(pDX, 2528, m_BtnPlace9);
	DDX_Control(pDX, 2526, m_BtnPlace8);
	DDX_Control(pDX, 2524, m_BtnPlace7);
	DDX_Control(pDX, 2522, m_BtnPlace6);
	DDX_Control(pDX, 2520, m_BtnPlace5);
	DDX_Control(pDX, 2518, m_BtnPlace4);
	DDX_Control(pDX, 2516, m_BtnPlace3);
	DDX_Control(pDX, 2514, m_BtnPlace2);
	DDX_Control(pDX, 2512, m_BtnPlace1);
	DDX_Control(pDX, 2529, m_ImgObj10);
	DDX_Control(pDX, 2527, m_ImgObj9);
	DDX_Control(pDX, 2525, m_ImgObj8);
	DDX_Control(pDX, 2523, m_ImgObj7);
	DDX_Control(pDX, 2521, m_ImgObj6);
	DDX_Control(pDX, 2519, m_ImgObj5);
	DDX_Control(pDX, 2517, m_ImgObj4);
	DDX_Control(pDX, 2515, m_ImgObj3);
	DDX_Control(pDX, 2513, m_ImgObj2);
	DDX_Control(pDX, 2511, m_ImgObj1);
}


BEGIN_MESSAGE_MAP(CDlgCastleTaskBar, CMyDialog)
END_MESSAGE_MAP()

BOOL CDlgCastleTaskBar::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 3 ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	UINT i;
	for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
	{
		m_pImgObj[i]->Init(rect.left, rect.top, NULL, 0x17, -1, "");
		m_pBtnPlace[i]->Init(rect.left, rect.top, "alc_but_fz", 0, 0, NULL, 2);
	}
	for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
	{
		m_pImgRemoveObj[i]->Init(rect.left, rect.top, NULL, 0x17, -1, "");
		m_pBtnRemove[i]->Init(rect.left, rect.top, "alc_but_cq", 0, 0, NULL, 2);
	}
	m_BtnRemoveBg.Init(rect.left, rect.top, "", 0, 0, "NULL", 0);
	m_strBg = "alc_sightGB" ;
	return TRUE;
}

LRESULT CDlgCastleTaskBar::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		if ( wParam )
			this->Refresh () ;
	}
	else if ( message == WM_COMMAND && HIWORD ( wParam ) == 0 )
		this->OnClickButton ( LOWORD ( wParam ) ) ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgCastleTaskBar::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONUP )
		this->OnRButtonUpWnd ( pMsg->hwnd ) ;
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgCastleTaskBar::OnClickButton(UINT nID)
{
	if ( g_objHero.HasMousePlayer () )
		return ;
	UINT i;
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		if ( m_pBtnPlace[i]->GetDlgCtrlID () == ( int )nID )
		{
			CASTLE_TASK* pTask = CastleManagerQuery ()->GetTaskByIndex ( i ) ;
			if ( pTask && pTask->dwState == 0 )
			{
				g_objHero.CreateMouseCastleObj ( pTask ) ;
				CastleManagerQuery ()->CancelTask ( pTask->id ) ;
			}
			return ;
		}
	}
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetRemoveTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		if ( m_pBtnRemove[i]->GetDlgCtrlID () == ( int )nID )
		{
			CASTLE_TASK* pTask = CastleManagerQuery ()->GetRemoveTaskByIndex ( i ) ;
			if ( pTask && pTask->dwState == 0 )
				CastleManagerQuery ()->ApplyRemove ( pTask->id ) ;
			return ;
		}
	}
}

void CDlgCastleTaskBar::OnRButtonUpWnd(HWND hWnd)
{
	if ( g_objHero.HasMousePlayer () )
		return ;
	UINT i;
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		if ( m_pImgObj[i]->GetSafeHwnd () != hWnd )
			continue ;
		CASTLE_TASK* pTask = CastleManagerQuery ()->GetTaskByIndex ( i ) ;
		if ( pTask && pTask->dwState == 0 )
		{
			CastleManagerQuery ()->UndoTask ( pTask->id ) ;
			return ;
		}
	}
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetRemoveTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		if ( m_pImgRemoveObj[i]->GetSafeHwnd () != hWnd )
			continue ;
		CASTLE_TASK* pTask = CastleManagerQuery ()->GetRemoveTaskByIndex ( i ) ;
		if ( pTask && pTask->dwState == 0 )
		{
			CastleManagerQuery ()->RestoreRemoveTask ( i ) ;
			return ;
		}
	}
}

BOOL CDlgCastleTaskBar::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		CRect rect ;
		::GetWindowRect ( m_BtnRemoveBg.m_hWnd, rect ) ;
		CDlgCastleTaskBar::ScreenToClient ( rect ) ;
		pShowAni->Show ( 0, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
		UINT i;
		for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
		{
			m_pImgObj[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pBtnPlace[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
		{
			m_pImgRemoveObj[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pBtnRemove[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

void CDlgCastleTaskBar::Refresh()
{
	if ( !m_bCreated )
		return ;
	UINT i;
	for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
		m_pImgObj[i]->RemoveImage () ;
	for ( i = 0; i < CASTLETASKBAR_AMOUNT; i++ )
		m_pImgRemoveObj[i]->RemoveImage () ;
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		CASTLE_TASK* pTask = CastleManagerQuery ()->GetTaskByIndex ( i ) ;
		if ( pTask )
			m_pImgObj[i]->InsertImage ( "", pTask->idType, pTask->dwState ? 0x80 : 0xFF, 0, 0xFF ) ;
	}
	for ( i = 0; i < ( USHORT )CastleManagerQuery ()->GetRemoveTaskAmount (); i++ )
	{
		if ( i >= CASTLETASKBAR_AMOUNT )
			break ;
		CASTLE_TASK* pTask = CastleManagerQuery ()->GetRemoveTaskByIndex ( i ) ;
		if ( pTask )
			m_pImgRemoveObj[i]->InsertImage ( "", pTask->idType, pTask->dwState ? 0x80 : 0xFF, 0, 0xFF ) ;
	}
}
