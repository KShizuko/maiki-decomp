#include "stdafx.h"
#include "myshell.h"
#include "DlgTaskNotice.h"

#include "Hero.h"
#include "TaskDialog.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TASKNOTICE_LINE_TYPE	= 8 ;
const int	TASKNOTICE_LINE_AMOUNT	= 8 ;
const UINT	TASKNOTICE_TIMER		= 333 ;
const UINT	TASKNOTICE_TIMER_STEP	= 50 ;

CDlgTaskNotice::CDlgTaskNotice(CWnd* pParent )
	: CMyDialog(CDlgTaskNotice::IDD, pParent)
{
	m_strText = "" ;
	m_nShowLength = 0 ;
}


void CDlgTaskNotice::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3044, m_StaText);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTaskNotice, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDlgTaskNotice::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "rec_gb", 0, 0, "NULL", 2);
	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontName(1);
	m_StaText.SetFontType(0);
	m_strBg = "UA_db2" ;
	return TRUE;
}

BOOL CDlgTaskNotice::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

LRESULT CDlgTaskNotice::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nShowLength = 0 ;
			m_StaText.SetWindowText ( "" ) ;
			this->BuildText () ;
			if ( m_strText.GetLength () > 0 )
			{
				m_StaText.SetWindowText ( m_strText.Left ( m_strText.GetLength () ) ) ;
			}
		}
		else
		{
			::KillTimer ( m_hWnd, TASKNOTICE_TIMER ) ;
			m_nShowLength = 0 ;
			m_StaText.SetWindowText ( "" ) ;
			m_strText = "" ;
			m_bShow = FALSE ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgTaskNotice::OnTimer(UINT nIDEvent)
{
	if ( nIDEvent == TASKNOTICE_TIMER )
	{
		if ( m_nShowLength < m_strText.GetLength () )
		{
			m_nShowLength++ ;
			m_StaText.SetWindowText ( m_strText.Left ( m_nShowLength ) ) ;
		}
		else
		{
			m_StaText.SetWindowText ( m_strText ) ;
			::KillTimer ( m_hWnd, TASKNOTICE_TIMER ) ;
		}
	}
	CMyDialog::OnTimer(nIDEvent);
}

void CDlgTaskNotice::BuildText()
{
	int nAmount = g_objHero.GetTaskDialogLineAmount () ;
	int nCount = 0 ;
	for ( int i = 0; i < nAmount; i++ )
	{
		TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( i ) ;
		if ( pLine->nType == TASKNOTICE_LINE_TYPE && nCount < TASKNOTICE_LINE_AMOUNT )
		{
			m_strText += pLine->szStr ;
			m_strText += "\n" ;
			nCount++ ;
		}
	}
}

void CDlgTaskNotice::OnBtnClose()
{
	this->EnableWindow(false);
}
