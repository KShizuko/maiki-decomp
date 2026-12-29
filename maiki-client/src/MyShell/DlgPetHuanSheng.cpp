#include "stdafx.h"
#include "myshell.h"
#include "DlgPetHuanSheng.h"
#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgPetHuanSheng::CDlgPetHuanSheng(CWnd* pParent )
	: CMyDialog(CDlgPetHuanSheng::IDD, pParent)
{
	m_nHeadX = 0 ;
	m_nHeadY = 0 ;
	m_bPet = 0 ;
	m_nType = 0 ;
	m_idType = 0 ;
	m_idItem = 0 ;
	m_bCanDrop = 1 ;
}


void CDlgPetHuanSheng::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2508, m_StaDesc3);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2502, m_StaStarOld);
	DDX_Control(pDX, 2503, m_StaStarNew);
	DDX_Control(pDX, 1542, m_StaName);
	DDX_Control(pDX, 2504, m_StaTimesAdd);
	DDX_Control(pDX, 2505, m_StaTimesLeft);
	DDX_Control(pDX, 2063, m_BtnHead);
	DDX_Control(pDX, 2507, m_StaDesc2);
	DDX_Control(pDX, 2506, m_StaDesc1);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgPetHuanSheng, CMyDialog)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2063, OnBtnHead)
	ON_BN_CLICKED(1258, OnBtnClose)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgPetHuanSheng::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		m_SimpleRole.SetIndex ( -1 ) ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgPetHuanSheng::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnCancel.Init(rect.left, rect.top, "PublicClose");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(140011));
	m_StaName.Init(rect.left, rect.top, 0, NULL, "PublicSashName");
	m_BtnHead.Init(rect.left, rect.top, "PetVrBg");
	m_StaStarOld.Init(rect.left, rect.top, 3);
	m_StaStarNew.Init(rect.left, rect.top, 3);
	m_StaTimesAdd.Init(rect.left, rect.top, 3);
	m_StaTimesLeft.Init(rect.left, rect.top, 3);
	m_StaDesc1.Init(rect.left, rect.top, 3);
	m_StaDesc2.Init(rect.left, rect.top, 3);
	m_StaDesc1.SetStaticPosType(1);
	m_StaDesc2.SetStaticPosType(1);
	m_StaDesc3.Init(rect.left, rect.top, 2);
	m_StaDesc3.SetWindowText("");
	m_StaDesc3.SetFontSize(7, 14);
	m_StaDesc3.SetFontColor(0xFFC69608);
	m_StaDesc3.SetFontName(1);
	m_StaDesc3.SetLineHeight(22);

	RECT rcHead ;
	::GetWindowRect ( m_BtnHead.m_hWnd, &rcHead ) ;
	m_nHeadX = rcHead.left - rect.left ;
	m_nHeadY = rcHead.top - rect.top ;

	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(143450));
	m_StaTimesAdd.SetWindowText(GameDataSetQuery()->GetStr(143453));
	m_StaDesc1.SetWindowText(GameDataSetQuery()->GetStr(143456));
	m_StaDesc2.SetWindowText(GameDataSetQuery()->GetStr(143457));
	m_StaDesc3.SetWindowText(GameDataSetQuery()->GetStr(143465));
	m_strBg = "PublicBG03";
	return TRUE;
}

BOOL CDlgPetHuanSheng::Show()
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

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnOk.IsWindowEnabled () )
			m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStarOld.IsWindowEnabled () )
			m_StaStarOld.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaStarNew.IsWindowEnabled () )
			m_StaStarNew.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTimesAdd.IsWindowEnabled () )
			m_StaTimesAdd.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTimesLeft.IsWindowEnabled () )
			m_StaTimesLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bPet )
		{
			CMyPos posHead = { m_nHeadX + m_Pnt.x, m_nHeadY + m_Pnt.y } ;
			m_SimpleRole.ShowPet ( m_idType % 10000, posHead, 0, 0, 0, 1.0f ) ;
		}
	}
	return true ;
}

void CDlgPetHuanSheng::OnBtnHead()
{
	if ( g_bPickUp && m_bCanDrop )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x13, 0x60 ) ;
}

void CDlgPetHuanSheng::OnBtnOk()
{
	if ( m_bPet && m_bCanDrop )
	{
		if ( g_objHero.TestEmoney ( 380, true ) == 0 )
		{
			::PostCmd ( CMD_NORMAL + 197, 143460 ) ;
			return ;
		}
		g_objHero.SendAction267E ( m_idItem ) ;
		FeatureHubQuery ()->SetData204 ( m_idItem ) ;
		m_bCanDrop = 0 ;
	}
}

void CDlgPetHuanSheng::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgPetHuanSheng::EnableDrop()
{
	m_bCanDrop = 1 ;
}

void CDlgPetHuanSheng::Open( int nType )
{
	this->EnableWindow ( true ) ;
	m_nType = nType ;
	if ( nType == 0 )
	{
		this->Reset () ;
		m_StaStarOld.EnableWindow ( false ) ;
		m_StaStarNew.EnableWindow ( false ) ;
		m_StaTimesAdd.EnableWindow ( false ) ;
		m_StaTimesLeft.EnableWindow ( false ) ;
		m_StaDesc1.EnableWindow ( false ) ;
		m_StaDesc2.EnableWindow ( false ) ;
		m_BtnOk.EnableWindow ( true ) ;
		m_StaDesc3.EnableWindow ( true ) ;
	}
	else
	{
		m_StaStarOld.EnableWindow ( false ) ;
		m_StaStarNew.EnableWindow ( false ) ;
		m_StaTimesAdd.EnableWindow ( false ) ;
		m_StaTimesLeft.EnableWindow ( false ) ;
		m_BtnOk.EnableWindow ( false ) ;
		m_StaDesc3.EnableWindow ( false ) ;
		m_StaDesc1.EnableWindow ( true ) ;
		m_StaDesc2.EnableWindow ( true ) ;
	}
}

void CDlgPetHuanSheng::Reset()
{
	m_StaStarOld.SetWindowText ( NULL ) ;
	m_StaStarNew.SetWindowText ( NULL ) ;
	m_StaName.SetWindowText ( NULL ) ;
	m_StaTimesLeft.SetWindowText ( NULL ) ;
	m_bPet = 0 ;
	m_nType = 0 ;
	m_idType = 0 ;
	m_idItem = 0 ;
	m_bCanDrop = 1 ;
}

void CDlgPetHuanSheng::SetPet( OBJID idItem )
{
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( pItem == NULL )
	{
		pItem = g_objHero.GetPackageItem ( idItem ) ;
		if ( pItem == NULL )
			return ;
	}
	if ( pItem->IsMonsterDie () || pItem->GetWarGhostExp () <= 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143462 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false, false ) ;
		return ;
	}
	if ( ( int )pItem->GetData2B0 () / 100 < 30 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143461 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false, false ) ;
		return ;
	}
	if ( g_objHero.HasPetItem ( pItem->GetID () ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 143464 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false, false ) ;
		return ;
	}
	if ( pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_ucData04 == 2 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161379 ) ;
		return ;
	}
	OBJID idType = pItem->GetTypeID () ;
	IRoleDataEx* pRoleData = RoleDataQueryEx () ;
	DWORD dwData14 = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
	int nLeft = pRoleData->GetMergeInfo ( idType ) + dwData14 - pItem->GetData274 () ;
	if ( nLeft < 10 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161413 ) ;
		return ;
	}
	m_StaStarOld.EnableWindow ( true ) ;
	m_StaStarNew.EnableWindow ( true ) ;
	m_StaTimesAdd.EnableWindow ( true ) ;
	m_StaTimesLeft.EnableWindow ( true ) ;
	m_BtnOk.EnableWindow ( true ) ;
	m_StaDesc1.EnableWindow ( false ) ;
	m_StaDesc2.EnableWindow ( false ) ;
	m_StaDesc3.EnableWindow ( false ) ;
	m_BtnOk.EnableWindow ( true ) ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;

	char szText[256] = "" ;
	char szNum[256] = "" ;
	int nStar = pItem->GetData2B0 () ;
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszNum = _itoa ( nStar, szNum, 10 ) ;
		sprintf ( szText, pDataSet->GetStr ( 143451 ), pszNum ) ;
		m_StaStarOld.SetWindowText ( szText ) ;
	}
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszNum = _itoa ( nStar + 10, szNum, 10 ) ;
		sprintf ( szText, pDataSet->GetStr ( 143452 ), pszNum ) ;
		m_StaStarNew.SetWindowText ( szText ) ;
	}
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszNum = _itoa ( nLeft, szNum, 10 ) ;
		sprintf ( szText, pDataSet->GetStr ( 143454 ), pszNum ) ;
		m_StaTimesLeft.SetWindowText ( szText ) ;
	}
	m_idType = pItem->GetTypeID () ;
	m_idItem = pItem->GetID () ;
	m_bPet = 1 ;
}
