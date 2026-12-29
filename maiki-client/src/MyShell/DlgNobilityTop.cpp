#include "stdafx.h"
#include "myshell.h"
#include "DlgNobilityTop.h"

#include "Hero.h"
#include "Shop.h"
#include "Nobility.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgNobilityTop::CDlgNobilityTop(CWnd* pParent )
	: CMyDialog(CDlgNobilityTop::IDD, pParent)
{
	m_pStaPos[0] = &m_StaPos1 ;
	m_pStaPos[1] = &m_StaPos2 ;
	m_pStaPos[2] = &m_StaPos3 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pImgChaw[0] = &m_ImgChaw1 ;
	m_pImgChaw[1] = &m_ImgChaw2 ;
	m_pImgChaw[2] = &m_ImgChaw3 ;
	m_pStaPos[4] = &m_StaPos5 ;
	m_pImgChaw[3] = &m_ImgChaw4 ;
	m_pImgChaw[4] = &m_ImgChaw5 ;
	m_pStaPos[3] = &m_StaPos4 ;
	m_pStaMoney[0] = &m_StaMoney1 ;
	m_pStaMoney[1] = &m_StaMoney2 ;
	m_pStaMoney[2] = &m_StaMoney3 ;
	m_pStaMoney[4] = &m_StaMoney5 ;
	m_pStaMoney[3] = &m_StaMoney4 ;
}


void CDlgNobilityTop::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3233, m_StaMoney5);
	DDX_Control(pDX, 3232, m_StaMoney4);
	DDX_Control(pDX, 3234, m_StaMoney3);
	DDX_Control(pDX, 3235, m_StaMoney2);
	DDX_Control(pDX, 3236, m_StaMoney1);
	DDX_Control(pDX, 1393, m_StaName5);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1464, m_StaPos5);
	DDX_Control(pDX, 1463, m_StaPos4);
	DDX_Control(pDX, 1462, m_StaPos3);
	DDX_Control(pDX, 1461, m_StaPos2);
	DDX_Control(pDX, 2361, m_StaPos1);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 3054, m_ImgChaw5);
	DDX_Control(pDX, 3053, m_ImgChaw4);
	DDX_Control(pDX, 3052, m_ImgChaw3);
	DDX_Control(pDX, 3051, m_ImgChaw2);
	DDX_Control(pDX, 3050, m_ImgChaw1);
	DDX_Control(pDX, 3038, m_BtnMore);
}


BEGIN_MESSAGE_MAP(CDlgNobilityTop, CMyDialog)
	ON_BN_CLICKED(3038, OnBtnMore)
END_MESSAGE_MAP()

BOOL CDlgNobilityTop::Show()
{
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnMore.IsWindowEnabled () )
		m_BtnMore.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < NOBILITYTOP_LINES; i++ )
	{
		m_pStaPos[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pImgChaw[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaMoney[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgNobilityTop::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnMore.Init(rect.left, rect.top, "kni_but_gd", 0, 0, "NULL", 2);
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 161043 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFFFFFF ;
	for ( int i = 0; i < NOBILITYTOP_LINES; i++ )
	{
		m_pStaPos[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaPos[i]->SetFontColor ( dwColor ) ;
		m_pImgChaw[i]->Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaName[i]->SetFontColor ( dwColor ) ;
		m_pStaMoney[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaMoney[i]->SetFontColor ( dwColor ) ;
	}
	m_strBg = "kni_jxphb" ;
	return TRUE;
}

void CDlgNobilityTop::ClearList()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < NOBILITYTOP_LINES; i++ )
	{
		m_pStaPos[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaMoney[i]->SetWindowText ( NULL ) ;
		m_pImgChaw[i]->RemoveImage () ;
	}
	m_BtnMore.EnableWindow ( false ) ;
}

void CDlgNobilityTop::Refresh()
{
	this->ClearList () ;
	int nAmount = g_objHero.QueryNobility ()->GetRankAmount () ;
	for ( int i = 0; i < nAmount && i < NOBILITYTOP_LINES; i++ )
	{
		NobilityRankInfo* pInfo = g_objHero.QueryNobility ()->GetRankByIndex ( i ) ;
		if ( pInfo == NULL )
			continue ;
		char szText[256] = "" ;
		sprintf ( szText, "%d", i + 1 ) ;
		m_pStaPos[i]->SetWindowText ( szText ) ;
		m_pStaName[i]->SetWindowText ( pInfo->strName.c_str () ) ;
		const ChawDetailInfo* pChaw = RoleDataQueryEx ()->GetChawDetail ( ( int )pInfo->dwData20 ) ;
		if ( pChaw == NULL )
			continue ;
		m_pImgChaw[i]->InsertImage ( ( char * )pChaw->strText2[1].c_str (), 0, 0, false, 0xFF ) ;
		char szMoney[128] = "" ;
		sprintf ( szMoney, GameDataSetQuery()->GetStr ( 190047 ) ) ;
		char szValue[128] = "" ;
		sprintf ( szValue, "%I64d", pInfo->i64Data ) ;
		InsertComma ( szValue ) ;
		strcat ( szMoney, szValue ) ;
		m_pStaMoney[i]->SetWindowText ( szMoney ) ;
	}
	if ( nAmount > NOBILITYTOP_LINES )
		m_BtnMore.EnableWindow ( true ) ;
}

void CDlgNobilityTop::OnBtnMore()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 501, 0 ) ;
	this->EnableWindow ( false ) ;
}
