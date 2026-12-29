#include "stdafx.h"
#include "myshell.h"
#include "DlgOther.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	OTH_OTHER_DELNPC	= 0x6C ;

CDlgOther::CDlgOther(CWnd* pParent )
	: CMyDialog(CDlgOther::IDD, pParent)
{
}


void CDlgOther::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_OTHER_BTN_LAY, m_OtherBtnLay);
	DDX_Control(pDX, 1337, m_OtherBtnDel);
	DDX_Control(pDX, IDC_BTN_CLOSEB, m_BtnCloseB);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
}

BEGIN_MESSAGE_MAP(CDlgOther, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSEB, OnBtnCloseb)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(IDC_OTHER_BTN_LAY, OnOtherBtnLay)
	ON_BN_CLICKED(1337, OnOtherBtnDel)
END_MESSAGE_MAP()

LRESULT CDlgOther::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgOther::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgOther::GetDlgRect ( rect ) ;

	m_OtherBtnLay.Init ( rect.left, rect.top, "Button401" ) ;
	m_OtherBtnDel.Init ( rect.left, rect.top, "Button402" ) ;
	m_BtnCloseB.Init ( rect.left, rect.top, "Button3" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "Button5" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "Button4" ) ;
	m_strBg = "Dialog40" ;

	return TRUE;
}

BOOL CDlgOther::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni == NULL )
			return false ;

		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_OtherBtnLay.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_OtherBtnDel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgOther::OnBtnCloseb()
{
	CDlgOther::ShowWindow ( SW_HIDE ) ;
}

void CDlgOther::OnBtnClose()
{
	CDlgOther::ShowWindow ( SW_HIDE ) ;
}

void CDlgOther::OnBtnHelp()
{
}

void CDlgOther::OnOtherBtnLay()
{
}

void CDlgOther::OnOtherBtnDel()
{
	CDlgOther::GetParent ()->PostMessage ( WM_MY_MESSAGE, OTH_OTHER_DELNPC ) ;
}
