#include "stdafx.h"
#include "myshell.h"
#include "DlgReviveChoice.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "GameMsg.h"
#include "CorpsWar.h"
#include "3DGameMap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const WPARAM	REVIVECHOICE_POST_REVIVE	= 574 ;
const WPARAM	REVIVECHOICE_POST_CLOSE		= 576 ;

CDlgReviveChoice::CDlgReviveChoice(CWnd* pParent )
	: CMyDialog(CDlgReviveChoice::IDD, pParent)
{
	m_nState = REVIVECHOICE_HERO ;
	m_idSubstitute = 0 ;
}


void CDlgReviveChoice::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2577, m_StaTip);
	DDX_Control(pDX, 2556, m_BtnRevive);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2557, m_BtnWait);
}


BEGIN_MESSAGE_MAP(CDlgReviveChoice, CMyDialog)
	ON_BN_CLICKED(2557, OnBtnWait)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2556, OnBtnRevive)
END_MESSAGE_MAP()

BOOL CDlgReviveChoice::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRevive.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnWait.IsWindowEnabled () )
		m_BtnWait.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgReviveChoice::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip.SetFontSize ( 7, 14 ) ;
	m_StaTip.SetFontColor ( 0xFFFFFF ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetStaticPosType ( 0 ) ;
	m_BtnRevive.Init(rect.left, rect.top, "New_pet_but_syfhy", 0, 0, "NULL", 2);
	m_BtnWait.Init(rect.left, rect.top, "New_pet_but_dd20m", 0, 0, "NULL", 2);
	m_BtnClose.Init(rect.left, rect.top, "New_pet_but_gb", 0, 0, "NULL", 2);
	m_strBg = "PublicQuitBG" ;
	this->ResetInfo () ;
	return TRUE;
}

void CDlgReviveChoice::ResetInfo()
{
	if ( !m_bCreated )
		return ;
	m_idSubstitute = 0 ;
	m_idDeadPet = 0 ;
	m_BtnWait.EnableWindow ( false ) ;
	m_StaTip.SetWindowText ( NULL ) ;
}

void CDlgReviveChoice::Open(int nState, OBJID idItem)
{
	this->ResetInfo () ;
	char szText[256] = "" ;
	m_nState = nState ;
	if ( nState == REVIVECHOICE_HERO )
	{
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160749 ) ) ;
		m_BtnRevive.ChangeImage ( "New_pet_but_syfhy" ) ;
	}
	else if ( nState == REVIVECHOICE_PET )
	{
		m_idDeadPet = idItem ;
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem == NULL )
			return ;
		OBJID idSubstitute = 0 ;
		if ( this->FindSubstitute ( &idSubstitute ) )
		{
			m_idSubstitute = idSubstitute ;
			CItem* pSubstitute = g_objHero.GetItem ( idSubstitute, true ) ;
			if ( pSubstitute )
			{
				char* pszSubName = pSubstitute->GetMonsterName () ;
				char* pszName = pItem->GetMonsterName () ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 160747 ), pszName, pszSubName ) ;
				m_BtnWait.EnableWindow ( true ) ;
			}
		}
		else
		{
			char* pszName = pItem->GetMonsterName () ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 160748 ), pszName ) ;
		}
		m_BtnRevive.ChangeImage ( "New_pet_but_fhhs" ) ;
		m_BtnWait.ChangeImage ( "New_pet_but_tbhs" ) ;
	}
	m_StaTip.SetWindowText ( szText ) ;
}

bool CDlgReviveChoice::FindSubstitute(OBJID* pidItem)
{
	*pidItem = 0 ;
	bool bFound = false ;
	int nBest = 0 ;
	for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
		if ( pPet == NULL )
			continue ;
		if ( g_objHero.GetPetRole ( pPet->GetID () ) )
			continue ;
		if ( g_objHero.HasPetItem ( pPet->GetItemID () ) )
			continue ;
		CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
		if ( pItem == NULL )
			continue ;
		if ( bFound && nBest >= ( int )pItem->GetData2B0 () )
			continue ;
		if ( pItem->IsMonsterDie () && pItem->GetWarGhostExp () == 0 )
			continue ;
		if ( pItem->GetAmount () < 50 )
			continue ;
		if ( pItem->GetAmountLimit () >= g_objHero.GetLev () + 10 )
			continue ;
		int nCall = g_objHero.GetCallPetAmount () ;
		int nMax = ( int )g_objHero.m_dwMaxPetCall ;
		if ( g_objHero.GetPetItemAmount () + nCall >= nMax
			&& !g_objHero.HasPetItem ( m_idDeadPet ) )
			continue ;
		if ( g_objHero.GetLev () < pItem->GetLevelRequired () )
			continue ;
		if ( pItem->GetProfessionRequired () && g_objHero.GetProfession () != pItem->GetProfessionRequired () )
			continue ;
		bFound = true ;
		*pidItem = pItem->GetID () ;
		nBest = ( int )pItem->GetData2B0 () ;
	}
	return bFound ;
}

bool CDlgReviveChoice::FindReviveItem(OBJID* pidItem)
{
	*pidItem = 0 ;
	for ( int i = 0; i < g_objHero.GetItemAmount ( 0 ); i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, 0 ) ;
		if ( pItem && pItem->IsSynWarRebornItem () )
		{
			*pidItem = pItem->GetID () ;
			return true ;
		}
	}
	return false ;
}

void CDlgReviveChoice::OnBtnWait()
{
	if ( m_nState == REVIVECHOICE_HERO )
	{
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, REVIVECHOICE_POST_CLOSE, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	if ( m_nState != REVIVECHOICE_PET )
		return ;
	if ( g_objHero.GetItem ( m_idDeadPet, true ) )
		g_objHero.KillEudenmon ( m_idDeadPet ) ;
	CItem* pSubstitute = g_objHero.GetItem ( m_idSubstitute, true ) ;
	if ( pSubstitute )
	{
		g_objHero.CallEudenmon ( m_idSubstitute, 0 ) ;
		if ( !g_objHero.HasPetItem ( m_idSubstitute )
			&& pSubstitute->TestData270 ( 1 )
			&& g_objHero.GetLev () >= 10 )
			g_objHero.AttachEudemon ( m_idSubstitute ) ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, REVIVECHOICE_POST_CLOSE, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgReviveChoice::OnBtnClose()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, REVIVECHOICE_POST_CLOSE, 0 ) ;
	this->EnableWindow ( false ) ;
}

void CDlgReviveChoice::OnBtnRevive()
{
	if ( m_nState == REVIVECHOICE_HERO )
	{
		if ( g_objHero.IsDead () )
		{
			OBJID idItem = 0 ;
			if ( this->FindReviveItem ( &idItem ) )
			{
				CorpsWarQuery ()->AnswerA ( 0, 0 ) ;
				this->EnableWindow ( false ) ;
				return ;
			}
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, REVIVECHOICE_POST_REVIVE, 0 ) ;
			this->EnableWindow ( false ) ;
			return ;
		}
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145901 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	}
	else if ( m_nState == REVIVECHOICE_PET )
	{
		CItem* pItem = g_objHero.GetItemBySource ( m_idDeadPet, 0 ) ;
		if ( pItem && pItem->IsMonsterDie () )
		{
			OBJID idItem = 0 ;
			if ( this->FindReviveItem ( &idItem ) )
			{
				if ( g_objGameMap.GetType () & 0x80 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161055 ), 2000, 0xFF0000FF, 0x10, 0, 1 ) ;
					CorpsWarQuery ()->StartRevive ( m_idDeadPet, 0, 0 ) ;
					this->EnableWindow ( false ) ;
					return ;
				}
			}
			else
			{
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, REVIVECHOICE_POST_REVIVE, 1 ) ;
				this->EnableWindow ( false ) ;
				return ;
			}
		}
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145902 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	}
	this->EnableWindow ( false ) ;
}
