#include "stdafx.h"
#include "myshell.h"
#include "DlgTotemCue.h"
#include "Hero.h"
#include "SynTotem.h"
#include "Player.h"
#include "Item.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTotemCue::CDlgTotemCue(CWnd* pParent )
	: CMyDialog(CDlgTotemCue::IDD, pParent)
{
}


void CDlgTotemCue::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaInfo);
	DDX_Control(pDX, 1140, m_BtnCancel);
	DDX_Control(pDX, 1139, m_BtnAgree);
}


BEGIN_MESSAGE_MAP(CDlgTotemCue, CMyDialog)
	ON_BN_CLICKED(1139, OnBtnAgree)
	ON_BN_CLICKED(1140, OnBtnCancel)
END_MESSAGE_MAP()

LRESULT CDlgTotemCue::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
		m_idItem = 0 ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTotemCue::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnAgree.Init(rect.left, rect.top, "TotemConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "TotemCancel");

	m_StaInfo.Init(rect.left, rect.top, 2);
	m_StaInfo.SetFontType(2);
	m_StaInfo.SetFontColor(strtol(GameDataSetQuery()->GetStr(127201), NULL, 16));
	int nFontSize = strtol(GameDataSetQuery()->GetStr(127202), NULL, 16);
	if ( nFontSize == 0 )
		nFontSize = 9 ;
	m_StaInfo.SetFontSize(nFontSize, nFontSize + nFontSize);
	int nExtra = nFontSize - 7 ;
	if ( nExtra <= 0 )
		nExtra = 0 ;
	m_StaInfo.SetLineHeight(nExtra + nExtra + 22);

	m_strBg = "TotemCueBG";
	return TRUE;
}

void CDlgTotemCue::OnBtnAgree()
{
	if ( m_idItem != 0 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 1421, m_idItem ) ;
	EnableWindow ( false ) ;
}

void CDlgTotemCue::OnCancel()
{
	g_objHero.QuerySynTotem ()->SetDataE4 ( 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgTotemCue::OnBtnCancel()
{
	this->OnCancel();
}

BOOL CDlgTotemCue::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_BtnAgree.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}
