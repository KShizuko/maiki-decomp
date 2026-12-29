#include "stdafx.h"
#include "myshell.h"
#include "DlgShopChoose.h"

#include "Hero.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgShopChoose::CDlgShopChoose(CWnd* pParent )
	: CMyDialog(CDlgShopChoose::IDD, pParent)
{
}


void CDlgShopChoose::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2416, m_BtnClose);
	DDX_Control(pDX, 1140, m_BtnHairstyle);
	DDX_Control(pDX, 1139, m_BtnHead);
}


BEGIN_MESSAGE_MAP(CDlgShopChoose, CMyDialog)
	ON_BN_CLICKED(1139, OnBtnHead)
	ON_BN_CLICKED(1140, OnBtnHairstyle)
	ON_BN_CLICKED(2416, OnBtnClose)
END_MESSAGE_MAP()

void CDlgShopChoose::OnBtnHead()
{
	g_objHero.SetData1C60 ( 1998, 0 ) ;
	::PostCmd ( CMD_ACTION_OPENSHOP, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgShopChoose::OnBtnHairstyle()
{
	g_objHero.SetData1C60 ( 1997, 0 ) ;
	::PostCmd ( CMD_ACTION_OPENSHOP, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgShopChoose::OnBtnClose()
{
	EnableWindow ( false ) ;
}

BOOL CDlgShopChoose::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnHairstyle.Init ( rect.left, rect.top, "PurHairstyle", 0, 0, "NULL", 0 ) ;
	m_BtnHead.Init ( rect.left, rect.top, "PurHead", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PetHatchClose", 0, 0, "NULL", 0 ) ;
	m_strBg = "PurchaseBG" ;
	return TRUE ;
}

BOOL CDlgShopChoose::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnHairstyle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}
