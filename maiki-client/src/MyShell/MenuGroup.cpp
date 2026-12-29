#include "stdafx.h"
#include "myshell.h"
#include "MenuGroup.h"

#include "Hero.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static void MgpPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CMenuGroup::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

static void MgpRefuse()
{
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61167 ) ) ;
}

CMenuGroup::CMenuGroup(CWnd* pParent )
	: CMyDialog(CMenuGroup::IDD, pParent)
{
	m_ParentWnd = NULL ;
	m_bCreate = false ;
}


void CMenuGroup::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1926, m_StaOther);
	DDX_Control(pDX, 1098, m_GroupChkOther);
	DDX_Control(pDX, 1923, m_StaGem);
	DDX_Control(pDX, 1922, m_StaMoney);
	DDX_Control(pDX, 1925, m_StaEquip);
	DDX_Control(pDX, 1924, m_StaEudemon);
	DDX_Control(pDX, 1097, m_GroupChkJoin);
	DDX_Control(pDX, 1094, m_GroupChkStop);
	DDX_Control(pDX, 1095, m_GroupChkMoney);
	DDX_Control(pDX, 1096, m_GroupChkItem);
}


BEGIN_MESSAGE_MAP(CMenuGroup, CMyDialog)
	ON_BN_CLICKED(1094, OnGroupChkStop)
	ON_BN_CLICKED(1095, OnGroupChkMoney)
	ON_BN_CLICKED(1096, OnGroupChkItem)
	ON_BN_CLICKED(1097, OnGroupChkJion)
	ON_BN_CLICKED(1098, OnGroupChkOther)
END_MESSAGE_MAP()

LRESULT CMenuGroup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam && m_bCreate )
		{
			MgpPlaySound ( this, "SoundOpen" ) ;
			m_bCreate = false ;
		}
		else
			MgpPlaySound ( this, "SoundClose" ) ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CMenuGroup::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_GroupChkStop.Init ( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_GroupChkMoney.Init ( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_GroupChkItem.Init ( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_GroupChkJoin.Init( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_GroupChkOther.Init( rect.left, rect.top, "PublicBtnChecked", 2 ) ;
	m_StaEudemon.Init ( rect.left, rect.top, 3 ) ;
	m_StaMoney.Init ( rect.left, rect.top, 3 ) ;
	m_StaGem.Init ( rect.left, rect.top, 3 ) ;
	m_StaEquip.Init ( rect.left, rect.top, 3 ) ;
	m_StaOther.Init ( rect.left, rect.top, 3 ) ;
	m_StaEudemon.SetWindowText ( GameDataSetQuery()->GetStr ( 10313 ) ) ;
	m_StaMoney.SetWindowText ( GameDataSetQuery()->GetStr ( 61162 ) ) ;
	m_StaGem.SetWindowText ( GameDataSetQuery()->GetStr ( 61164 ) ) ;
	m_StaEquip.SetWindowText ( GameDataSetQuery()->GetStr ( 61165 ) ) ;
	m_StaOther.SetWindowText ( GameDataSetQuery()->GetStr ( 61166 ) ) ;
	m_strBg = "SynBtnBG" ;

	return TRUE;
}

void CMenuGroup::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return ;
		ShowAni->Show ( 0,
						m_Pnt.x + x,
						m_Pnt.y + y ) ;
		CMyBitmap* pFrame = ShowAni->GetFrame ( 1 ) ;
		if ( pFrame == NULL )
			return ;
		CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
		ShowAni->ShowEx ( 1, m_Pnt.x + x, m_Pnt.y + y + 42, rect, pFrame->GetWidth (), 73 ) ;
		ShowAni->Show ( 2, m_Pnt.x + x, m_Pnt.y + y + 95 ) ;

		m_StaEudemon.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaMoney.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaGem.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaEquip.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaOther.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_GroupChkStop.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_GroupChkMoney.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_GroupChkItem.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_GroupChkJoin.Show( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_GroupChkOther.Show( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
}

void CMenuGroup::SetEnable(bool bEnable)
{
	m_GroupChkJoin.SetEnable ( bEnable ) ;
	m_GroupChkStop.SetEnable ( bEnable ) ;
	m_GroupChkMoney.SetEnable ( bEnable ) ;
	m_GroupChkItem.SetEnable ( bEnable ) ;
	m_GroupChkOther.SetEnable ( bEnable ) ;
}

void CMenuGroup::OnGroupChkStop()
{
	if ( !m_GroupChkStop.GetEnable () )
	{
		MgpRefuse () ;
		return ;
	}
	CMenuGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, MENU_GROUP_CLICK, GEAR_CLICK ) ;
}

void CMenuGroup::OnGroupChkMoney()
{
	if ( !m_GroupChkMoney.GetEnable () )
	{
		MgpRefuse () ;
		return ;
	}
	CMenuGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, MENU_GROUP_CLICK, MONEY_CLICK ) ;
}

void CMenuGroup::OnGroupChkItem()
{
	if ( !m_GroupChkItem.GetEnable () )
	{
		MgpRefuse () ;
		return ;
	}
	CMenuGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, MENU_GROUP_CLICK, ITEM_CLICK ) ;
}

void CMenuGroup::SetParentWnd(CWnd *pParentWnd)
{
	m_ParentWnd = pParentWnd ;
}

void CMenuGroup::OnGroupChkJion()
{
	if ( !m_GroupChkJoin.GetEnable () )
	{
		MgpRefuse () ;
		return ;
	}
	CMenuGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, MENU_GROUP_CLICK, JOIN_CLICK ) ;
}

void CMenuGroup::OnGroupChkOther()
{
	if ( !m_GroupChkOther.GetEnable () )
	{
		MgpRefuse () ;
		return ;
	}
	CMenuGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, MENU_GROUP_CLICK, OTHER_CLICK ) ;
}
