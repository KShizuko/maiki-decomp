#include "stdafx.h"
#include "myshell.h"
#include "DlgBigmap.h"

#include "3dGameMap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgBigmap::CDlgBigmap(CWnd* pParent )
	: CMyDialog(CDlgBigmap::IDD, pParent)
{
}


void CDlgBigmap::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgBigmap, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

void CDlgBigmap::OnBtnClose()
{
	CDlgBigmap::EnableWindow(false);
}

BOOL CDlgBigmap::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top,"MapBtnClose");

	m_strBg = "BigMap" ;
	return TRUE;
}

BOOL CDlgBigmap::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		CMyPos posMap;
		posMap.x = m_Pnt.x + 13;
		posMap.y = m_Pnt.y + 10;
		CMySize sizeDlg;
		sizeDlg.iWidth = 520;
		sizeDlg.iHeight = 332;
		g_objGameMap.m_objRadar.ShowBigMap(posMap,g_objGameMap.GetIDDoc(),sizeDlg);

		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;

		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y + 2 ) ;
			ShowAni->Show( 1, m_Pnt.x + 64, m_Pnt.y + 4 ) ;
			ShowAni->Show( 2, m_Pnt.x + 192, m_Pnt.y + 2 ) ;
			ShowAni->Show( 3, m_Pnt.x + 320, m_Pnt.y + 2 ) ;
			ShowAni->Show( 4, m_Pnt.x + 440, m_Pnt.y ) ;
			ShowAni->Show( 5, m_Pnt.x + 11, m_Pnt.y + 130 ) ;
			ShowAni->Show( 5, m_Pnt.x + 524, m_Pnt.y + 129 ) ;
			ShowAni->Show( 6, m_Pnt.x, m_Pnt.y + 258 ) ;
			ShowAni->Show( 7, m_Pnt.x + 64, m_Pnt.y + 335 ) ;
			ShowAni->Show( 7, m_Pnt.x + 192, m_Pnt.y + 335 ) ;
			ShowAni->Show( 7, m_Pnt.x + 320, m_Pnt.y + 335 ) ;
			ShowAni->Show( 8, m_Pnt.x + 440, m_Pnt.y + 258 ) ;
		}
		else
			return FALSE ;

		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		g_objGameMap.m_objRadar.ShowTip();
	}
	return TRUE;
}

LRESULT CDlgBigmap::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if(wParam)
			RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, CDlgBigmap::IDD, "SoundOpen" ), 0, 0, 0, 0, 100 ) ;
		else
			RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, CDlgBigmap::IDD, "SoundClose" ), 0, 0, 0, 0, 100 ) ;
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if (wParam == 2)
		{
			CDlgBigmap::OnBtnClose();
			return true;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}
