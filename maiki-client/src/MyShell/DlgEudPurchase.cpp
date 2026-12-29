#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchase.h"

#include "Hero.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudPurchase::CDlgEudPurchase(CWnd* pParent )
	: CMyDialog(CDlgEudPurchase::IDD, pParent)
{
}


void CDlgEudPurchase::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1118, m_BtnClose2);
	DDX_Control(pDX, 1117, m_BtnReturn);
	DDX_Control(pDX, 1116, m_BtnAutoPost);
	DDX_Control(pDX, 1115, m_BtnManualPost);
	DDX_Control(pDX, 1114, m_BtnBuyInfo);
	DDX_Control(pDX, 1258, m_BtnSaleEud);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1695, m_StaInfo);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1259, m_BtnLookInfo);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchase, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnSaleEud)
	ON_BN_CLICKED(1259, OnBtnLookInfo)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnBuyInfo)
	ON_BN_CLICKED(1115, OnBtnManualPost)
	ON_BN_CLICKED(1116, OnBtnAutoPost)
	ON_BN_CLICKED(1117, OnBtnReturn)
	ON_BN_CLICKED(1118, OnBtnClose2)
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()

void CDlgEudPurchase::OnBtnSaleEud()
{
	::PostCmd ( CMD_NORMAL + 408, 0 ) ;
}

void CDlgEudPurchase::OnBtnLookInfo()
{
	g_objHero.QueryEudPurchase ( 1, 0, 1 ) ;
}

void CDlgEudPurchase::OnBtnBuyInfo()
{
	this->ChangeState ( 1 ) ;
}

LRESULT CDlgEudPurchase::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudPurchase::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

BOOL CDlgEudPurchase::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	m_nSlideFrom = 0 ;
	CMyDialog::GetDlgRect(rect);
	m_BtnBuyInfo.Init ( rect.left, rect.top, "buyinfo", 0, 0, "NULL", 0 ) ;
	m_BtnSaleEud.Init ( rect.left, rect.top, "saleeud", 0, 0, "NULL", 0 ) ;
	m_BtnLookInfo.Init ( rect.left, rect.top, "lookinfo", 0, 0, "NULL", 0 ) ;
	m_BtnClose2.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "return", 0, 0, "NULL", 0 ) ;
	m_BtnAutoPost.Init ( rect.left, rect.top, "zd_compositor", 0, 0, "NULL", 0 ) ;
	m_BtnManualPost.Init ( rect.left, rect.top, "SD_issuance", 0, 0, "NULL", 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	CRect rcInfo ;
	::GetWindowRect ( m_StaInfo.m_hWnd, rcInfo ) ;
	m_nPetX = rcInfo.left - rect.left ;
	m_nPetY = rcInfo.top - rect.top ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_strBg = "begbuyBG01" ;
	return TRUE;
}

void CDlgEudPurchase::ChangeState(BYTE btState)
{
	if ( !m_bCreated )
		return ;
	this->SetEudemonID ( 0 ) ;
	this->SetState ( btState ) ;
	if ( m_btState == 1 )
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129081 ) ) ;
	else if ( m_btState == 0 )
	{
		m_idEudemon = 0 ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129076 ) ) ;
	}
	m_BtnBuyInfo.EnableWindow ( m_btState == 0 ) ;
	m_BtnSaleEud.EnableWindow ( m_btState == 0 ) ;
	m_BtnLookInfo.EnableWindow ( m_btState == 0 ) ;
	m_BtnClose2.EnableWindow ( m_btState == 1 ) ;
	m_BtnReturn.EnableWindow ( m_btState == 1 ) ;
	m_BtnAutoPost.EnableWindow ( m_btState == 1 ) ;
	m_BtnManualPost.EnableWindow ( m_btState == 1 ) ;
}

BOOL CDlgEudPurchase::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( pShowAni )
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	char szAni[64] = "" ;
	strcpy ( szAni, m_btState == 1 ? "eud_buyinfo" : "eud_traderoof" ) ;
	pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szAni, EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x + 17, m_Pnt.y + 40, 0, 0 ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_btState == 1 )
	{
		m_BtnClose2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnAutoPost.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnManualPost.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_idEudemon )
		{
			CItem* pItem = g_objHero.GetItem ( m_idEudemon, true ) ;
			if ( pItem )
			{
				CMyPos posPet ;
				posPet.x = m_nPetX + m_Pnt.x ;
				posPet.y = m_nPetY + m_Pnt.y ;
				m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, 0, 0, 0, 1.0f ) ;
			}
		}
	}
	else if ( m_btState == 0 )
	{
		m_BtnBuyInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnSaleEud.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLookInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgEudPurchase::SetState(BYTE btState)
{
	m_btState = btState ;
}

void CDlgEudPurchase::OnBtnManualPost()
{
	::PostMessage ( CDlgEudPurchase::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x12F, 0 ) ;
}

void CDlgEudPurchase::OnBtnAutoPost()
{
	if ( m_idEudemon == 0 )
	{
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129099 ) ) ;
		return ;
	}
	if ( g_objHero.GetLev () < 100 && g_objHero.GetMoney () < 10000 )
	{
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129100 ) ) ;
		return ;
	}
	::PostMessage ( CDlgEudPurchase::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x12F, m_idEudemon ) ;
	g_objHero.SendPetAction2638 ( m_idEudemon ) ;
}

void CDlgEudPurchase::OnBtnReturn()
{
	this->ChangeState ( 0 ) ;
}

void CDlgEudPurchase::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_idIcon && m_btState == 1 )
	{
		m_idIcon = 0 ;
		::PostMessage ( CDlgEudPurchase::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x13, 0x83 ) ;
	}
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgEudPurchase::SetIconID(OBJID idIcon)
{
	if ( m_btState == 1 )
		m_idIcon = idIcon ;
}

void CDlgEudPurchase::OnBtnClose2()
{
	this->OnBtnClose () ;
}

void CDlgEudPurchase::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEudPurchase::OnBtnHelp()
{
}
