#include "stdafx.h"
#include "myshell.h"
#include "DlgTaskKiller.h"

#include "GameMsg.h"
#include "GameDataSetProvisional.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TKK_TASKSET_OK		= 0x6B ;

CDlgTaskKiller::CDlgTaskKiller(CWnd* pParent )
	: CMyDialog(CDlgTaskKiller::IDD, pParent)
{
}


void CDlgTaskKiller::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_SETOK, m_BtnSetOk);
	DDX_Control(pDX, IDC_BTN_SETCANCEL, m_BtnSetCancel);
	DDX_Control(pDX, IDC_EDIT_KILLNAME, m_EditKillName);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTaskKiller, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_SETCANCEL, OnBtnSetcancel)
	ON_BN_CLICKED(IDC_BTN_SETOK, OnBtnSetok)
END_MESSAGE_MAP()

BOOL CDlgTaskKiller::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni != NULL )
		{
			pShowAni->Show(0,m_Pnt.x,m_Pnt.y);
		}
		m_BtnClose.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetOk.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetCancel.Show(m_Pnt.x,m_Pnt.y);

		m_EditKillName.Show(m_Pnt.x,m_Pnt.y);
	}
	return true ;
}

void CDlgTaskKiller::OnBtnClose()
{
	CDlgTaskKiller::EnableWindow(false);
}

LRESULT CDlgTaskKiller::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if (wParam)
		{
			m_EditKillName.SetFocus();
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgTaskKiller::OnBtnSetcancel();
			return true ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTaskKiller::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgTaskKiller::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_BtnClose.Init(rect.left,rect.top,"Button540");
	m_BtnSetOk.Init(rect.left,rect.top,"Button76");
	m_BtnSetCancel.Init(rect.left,rect.top,"Button77");

	m_EditKillName.Init(rect.left,rect.top);
	m_EditKillName.SetLimitText(_MAX_NAMESIZE);
	m_strBg = "Dialog72" ;
	return TRUE;
}

void CDlgTaskKiller::ReSetDlg()
{
	m_bSetOk = FALSE;
	m_EditKillName.SetWindowText("");
	strcpy(m_szWantKiller,"");
}

void CDlgTaskKiller::OnBtnSetcancel()
{
	CDlgTaskKiller::EnableWindow(false);
}

void CDlgTaskKiller::OnBtnSetok()
{
	m_EditKillName.GetWindowText(m_szWantKiller,16);
	if (m_szWantKiller && strlen(m_szWantKiller)>0)
	{
		m_bSetOk = true;
		CDlgTaskKiller::GetParent()->PostMessage(WM_MY_MESSAGE,TKK_TASKSET_OK,1);
		CDlgTaskKiller::EnableWindow(false);
	}
	else
	{
		g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10624));
	}
}

char* CDlgTaskKiller::GetWantKiller()
{
	return m_szWantKiller;
}

BOOL CDlgTaskKiller::IsSetOk()
{
	return m_bSetOk;
}

void CDlgTaskKiller::AfterCreate()
{
	if ( g_pGameFont )
		m_EditKillName.SetFont ( g_pGameFont ) ;
}

BOOL CDlgTaskKiller::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditKillName )
		return true ;
	return false ;
}
