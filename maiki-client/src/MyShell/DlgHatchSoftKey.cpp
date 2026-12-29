#include "stdafx.h"
#include "myshell.h"
#include "DlgHatchSoftKey.h"

#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const WPARAM	SOFTKEY_DIGIT		= 0x20B ;

CDlgHatchSoftKey::CDlgHatchSoftKey(CWnd* pParent )
	: CMyDialog(CDlgHatchSoftKey::IDD, pParent)
{
}


void CDlgHatchSoftKey::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2029, m_BtnKey0);
	DDX_Control(pDX, 2030, m_BtnKey1);
	DDX_Control(pDX, 2031, m_BtnKey2);
	DDX_Control(pDX, 2032, m_BtnKey3);
	DDX_Control(pDX, 2033, m_BtnKey4);
	DDX_Control(pDX, 2034, m_BtnKey5);
	DDX_Control(pDX, 2035, m_BtnKey6);
	DDX_Control(pDX, 2036, m_BtnKey7);
	DDX_Control(pDX, 2037, m_BtnKey8);
	DDX_Control(pDX, 2038, m_BtnKey9);
	DDX_Control(pDX, 2040, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgHatchSoftKey, CMyDialog)
	ON_BN_CLICKED(2040, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgHatchSoftKey::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	m_BtnKey0.Init ( rect.left, rect.top, "hat_sof_0", 0, 0, "NULL", 0 ) ;
	m_BtnKey1.Init ( rect.left, rect.top, "hat_sof_1", 0, 0, "NULL", 0 ) ;
	m_BtnKey2.Init ( rect.left, rect.top, "hat_sof_2", 0, 0, "NULL", 0 ) ;
	m_BtnKey3.Init ( rect.left, rect.top, "hat_sof_3", 0, 0, "NULL", 0 ) ;
	m_BtnKey4.Init ( rect.left, rect.top, "hat_sof_4", 0, 0, "NULL", 0 ) ;
	m_BtnKey5.Init ( rect.left, rect.top, "hat_sof_5", 0, 0, "NULL", 0 ) ;
	m_BtnKey6.Init ( rect.left, rect.top, "hat_sof_6", 0, 0, "NULL", 0 ) ;
	m_BtnKey7.Init ( rect.left, rect.top, "hat_sof_7", 0, 0, "NULL", 0 ) ;
	m_BtnKey8.Init ( rect.left, rect.top, "hat_sof_8", 0, 0, "NULL", 0 ) ;
	m_BtnKey9.Init ( rect.left, rect.top, "hat_sof_9", 0, 0, "NULL", 0 ) ;
	m_pBtnKey[0] = &m_BtnKey0 ;
	m_pBtnKey[1] = &m_BtnKey1 ;
	m_pBtnKey[2] = &m_BtnKey2 ;
	m_pBtnKey[3] = &m_BtnKey3 ;
	m_pBtnKey[4] = &m_BtnKey4 ;
	m_pBtnKey[5] = &m_BtnKey5 ;
	m_pBtnKey[6] = &m_BtnKey6 ;
	m_pBtnKey[7] = &m_BtnKey7 ;
	m_pBtnKey[8] = &m_BtnKey8 ;
	m_pBtnKey[9] = &m_BtnKey9 ;
	m_BtnClose.Init ( rect.left, rect.top, "hat_sof_close", 0, 0, "NULL", 0 ) ;
	m_strBg = "hat_sof_BG" ;
	return TRUE;
}

void CDlgHatchSoftKey::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return ;
	pShowAni->Show ( 0, m_Pnt.x + x, m_Pnt.y + y, 0, 0 ) ;
	for ( int i = 0; i < 10; i++ )
		m_pBtnKey[i]->Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnClose.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
}

BOOL CDlgHatchSoftKey::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < 10; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pBtnKey[i]->m_hWnd, rc ) ;
			if ( ::PtInRect ( rc, pt ) )
			{
				::PostMessage ( CDlgHatchSoftKey::GetParent ()->m_hWnd, WM_MY_MESSAGE, SOFTKEY_DIGIT, i ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgHatchSoftKey::OnBtnClose()
{
	this->EnableWindow(false);
}
