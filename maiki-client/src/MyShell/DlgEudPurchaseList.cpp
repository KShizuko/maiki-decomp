#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchaseList.h"

#include "Hero.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <string.h>
#include <string>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudPurchaseList::CDlgEudPurchaseList(CWnd* pParent )
	: CMyDialog(CDlgEudPurchaseList::IDD, pParent)
{
}


void CDlgEudPurchaseList::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2344, m_StaAttr);
	DDX_Control(pDX, 2354, m_StaKind);
	DDX_Control(pDX, 1534, m_BtnPageLeft);
	DDX_Control(pDX, 1458, m_StaHead);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2342, m_StaLine6);
	DDX_Control(pDX, 2341, m_StaLine5);
	DDX_Control(pDX, 2340, m_StaLine4);
	DDX_Control(pDX, 2339, m_StaLine3);
	DDX_Control(pDX, 2338, m_StaLine2);
	DDX_Control(pDX, 2337, m_StaLine1);
	DDX_Control(pDX, 1535, m_BtnPageRight);
	DDX_Control(pDX, 1114, m_BtnOK);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1533, m_BtnDetail6);
	DDX_Control(pDX, 1532, m_BtnDetail5);
	DDX_Control(pDX, 1531, m_BtnDetail4);
	DDX_Control(pDX, 1530, m_BtnDetail3);
	DDX_Control(pDX, 1529, m_BtnDetail2);
	DDX_Control(pDX, 1528, m_BtnDetail1);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchaseList, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1528, OnBtnDetail1)
	ON_BN_CLICKED(1529, OnBtnDetail2)
	ON_BN_CLICKED(1530, OnBtnDetail3)
	ON_BN_CLICKED(1531, OnBtnDetail4)
	ON_BN_CLICKED(1532, OnBtnDetail5)
	ON_BN_CLICKED(1533, OnBtnDetail6)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1534, OnBtnPageLeft)
	ON_BN_CLICKED(1114, OnBtnOK)
	ON_BN_CLICKED(1535, OnBtnPageRight)
END_MESSAGE_MAP()

BOOL CDlgEudPurchaseList::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 0 ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129082 ) ) ;
	m_StaLine6.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine6.SetFontType ( 1 ) ;
	m_StaLine6.SetStaticPosType ( 0 ) ;
	m_StaLine5.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine5.SetFontType ( 1 ) ;
	m_StaLine5.SetStaticPosType ( 0 ) ;
	m_StaLine4.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine4.SetFontType ( 1 ) ;
	m_StaLine4.SetStaticPosType ( 0 ) ;
	m_StaLine3.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine3.SetFontType ( 1 ) ;
	m_StaLine3.SetStaticPosType ( 0 ) ;
	m_StaLine2.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine2.SetFontType ( 1 ) ;
	m_StaLine2.SetStaticPosType ( 0 ) ;
	m_StaLine1.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLine1.SetFontType ( 1 ) ;
	m_StaLine1.SetStaticPosType ( 0 ) ;
	m_StaHead.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaHead.SetFontSize ( 7, 14 ) ;
	m_StaHead.SetFontColor ( 0xFFC69608 ) ;
	m_StaHead.SetFontName ( 1 ) ;
	m_StaKind.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaKind.SetFontType ( 1 ) ;
	m_StaKind.SetStaticPosType ( 0 ) ;
	m_StaKind.SetFontColor ( 0xFFFF0000 ) ;
	m_StaAttr.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaAttr.SetFontType ( 1 ) ;
	m_StaAttr.SetStaticPosType ( 0 ) ;
	m_StaAttr.SetFontColor ( 0xFFFF0000 ) ;
	m_pStaLine[0] = &m_StaLine1 ;
	m_pStaLine[1] = &m_StaLine2 ;
	m_pStaLine[2] = &m_StaLine3 ;
	m_pStaLine[3] = &m_StaLine4 ;
	m_pStaLine[4] = &m_StaLine5 ;
	m_pStaLine[5] = &m_StaLine6 ;
	m_BtnPageRight.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnOK.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_BtnPageLeft.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_pBtnDetail[5] = &m_BtnDetail6 ;
	m_pBtnDetail[3] = &m_BtnDetail4 ;
	m_pBtnDetail[4] = &m_BtnDetail5 ;
	m_pBtnDetail[2] = &m_BtnDetail3 ;
	m_pBtnDetail[1] = &m_BtnDetail2 ;
	m_pBtnDetail[0] = &m_BtnDetail1 ;
	for ( int i = 0 ; i < 6 ; i++ )
		m_pBtnDetail[i]->Init ( rect.left, rect.top, "PetDetail", 0, 0, "NULL", 0 ) ;
	m_strBg = "PublicBG03" ;
	return TRUE ;
}

void CDlgEudPurchaseList::ShowList( int nListType )
{
	if ( !m_bCreated )
		return ;
	this->SetListType ( nListType ) ;
	m_StaHead.SetWindowText ( "" ) ;
	m_StaAttr.SetWindowText ( "" ) ;
	m_StaKind.SetWindowText ( "" ) ;
	m_StaAttr.EnableWindow ( false ) ;
	m_StaKind.EnableWindow ( false ) ;
	m_nHeadRow = 0 ;
	for ( int k = 0 ; k < 6 ; k++ )
		m_pBtnDetail[k]->EnableWindow ( false ) ;
	if ( g_objHero.GetEudPurchaseAmount () <= 0 )
	{
		if ( m_nPageEnd <= 6 )
			m_StaHead.SetWindowText ( GameDataSetQuery()->GetStr ( 129090 ) ) ;
		return ;
	}
	if ( m_nListType % 10 == 1 )
	{
		m_StaHead.SetWindowText ( GameDataSetQuery()->GetStr ( 129088 ) ) ;
		m_nHeadRow = 0 ;
	}
	else
	{
		m_StaAttr.EnableWindow ( true ) ;
		m_StaKind.EnableWindow ( true ) ;
		std::string str = GameDataSetQuery()->GetStr ( 129098 ) ;
		CMyShellApp::StringChange ( str.c_str (), 0 ) ;
		m_StaHead.SetWindowText ( str.c_str () ) ;
		m_nHeadRow = 1 ;
	}
	for ( int i = 0 ; i < g_objHero.GetEudPurchaseAmount () && i < 6 - m_nHeadRow ; i++ )
	{
		char szText[256] = "" ;
		HeroEudPurchase* pInfo = g_objHero.GetEudPurchaseByIndex ( i ) ;
		if ( pInfo == NULL )
			continue ;
		const EudPurchaseTypeInfo* pKind = RoleDataQueryEx()->GetEudPurchaseType ( pInfo->nData4, 0 ) ;
		if ( pKind != NULL )
		{
			if ( m_nListType % 10 == 1 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 129089 ), m_nPageEnd + i - 5, pKind->szName + 2 ) ;
			else
			{
				sprintf ( szText, "      %s", pKind->szName + 2 ) ;
				m_StaKind.SetWindowText ( pKind->szName + 2 ) ;
			}
		}
		const EudPurchaseTypeInfo* pAttr = RoleDataQueryEx()->GetEudPurchaseType ( pInfo->nData8, 1 ) ;
		if ( pAttr != NULL )
		{
			if ( m_nListType % 10 == 1 )
				strcat ( szText, pAttr->szName + 2 ) ;
			else
			{
				char szValue[64] = "" ;
				if ( pAttr->dwData[0] == 1 )
					sprintf ( szValue, "%14d", pInfo->dwData0C / 1000 ) ;
				else
					sprintf ( szValue, "%14.3f", ( double )( __int64 )pInfo->dwData0C * ( double )0.001f ) ;
				strcat ( szText, szValue ) ;
				m_StaAttr.SetWindowText ( pAttr->szName + 2 ) ;
			}
		}
		m_pBtnDetail[m_nHeadRow + i]->EnableWindow ( true ) ;
		m_pStaLine[m_nHeadRow + i]->SetWindowText ( szText ) ;
	}
}

BOOL CDlgEudPurchaseList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni == NULL )
			return FALSE ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
		m_BtnPageLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOK.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaAttr.IsWindowEnabled () )
			m_StaAttr.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaKind.IsWindowEnabled () )
			m_StaKind.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < 6 ; i++ )
		{
			if ( m_pBtnDetail[i]->IsWindowEnabled () )
			{
				m_pBtnDetail[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pStaLine[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			}
		}
	}
	return TRUE ;
}

void CDlgEudPurchaseList::OnBtnDetail1()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 0 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnDetail2()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 1 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnDetail3()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 2 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnDetail4()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 3 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnDetail5()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 4 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnDetail6()
{
	CDlgEudPurchaseList::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x12E, 5 - m_nHeadRow ) ;
}

void CDlgEudPurchaseList::OnBtnPageLeft()
{
	if ( m_nPageEnd <= 6 )
		return ;
	if ( m_nListType % 10 == 1 )
		g_objHero.QueryEudPurchase ( 1, 0, m_nPageEnd / 6 - 1 ) ;
	else
		g_objHero.QueryEudPurchase ( 1, m_nListType / 10, m_nPageEnd / 6 - 1 ) ;
}

void CDlgEudPurchaseList::SetListType( int nListType )
{
	m_nListType = nListType ;
}

void CDlgEudPurchaseList::SetPage( int nPage )
{
	m_nPageEnd = nPage * 6 ;
}

int CDlgEudPurchaseList::GetListType()
{
	return m_nListType ;
}

void CDlgEudPurchaseList::OnBtnPageRight()
{
	int nAmount = g_objHero.GetEudPurchaseAmount () ;
	if ( 6 - m_nHeadRow > nAmount )
		return ;
	if ( m_nListType % 10 == 1 )
		g_objHero.QueryEudPurchase ( 1, 0, m_nPageEnd / 6 + 1 ) ;
	else
		g_objHero.QueryEudPurchase ( 1, m_nListType / 10, m_nPageEnd / 6 + 1 ) ;
}

LRESULT CDlgEudPurchaseList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		m_nListType = 0 ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgEudPurchaseList::OnBtnOK()
{
	this->OnBtnClose () ;
}

void CDlgEudPurchaseList::OnBtnHelp()
{
}

void CDlgEudPurchaseList::OnBtnClose()
{
	this->EnableWindow(false);
}
