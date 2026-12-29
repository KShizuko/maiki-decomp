#include "stdafx.h"
#include "myshell.h"
#include "DlgEPClaim.h"

#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEPClaim::CDlgEPClaim(CWnd* pParent )
	: CMyDialog(CDlgEPClaim::IDD, pParent)
{
}


void CDlgEPClaim::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaText);
	DDX_Control(pDX, 2234, m_BtnConfirm);
}


BEGIN_MESSAGE_MAP(CDlgEPClaim, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnConfirm)
END_MESSAGE_MAP()

BOOL CDlgEPClaim::Show()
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
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

LRESULT CDlgEPClaim::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgEPClaim::SetInfo()
{
	DWORD dwFlag = 0 ;
	DWORD dwPoint ;
	DWORD dwData ;
	FeatureHubQuery ()->GetDataE8 ( &dwFlag, &dwPoint, &dwData ) ;
	char szText[256] = "" ;
	if ( dwFlag == 1 )
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161256 ), dwPoint ) ;
	m_StaText.SetWindowText ( szText ) ;
}

BOOL CDlgEPClaim::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontSize ( 7, 14 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_strBg = "rec_lqms_d1" ;
	return TRUE;
}

void CDlgEPClaim::OnBtnConfirm()
{
	EnableWindow ( false ) ;
}
