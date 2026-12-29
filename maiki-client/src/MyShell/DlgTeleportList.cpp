#include "stdafx.h"
#include "myshell.h"
#include "DlgTeleportList.h"

#include "Hero.h"
#include "Friend.h"
#include "Enemy.h"
#include "SchoolMember.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdlib.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeleportList::CDlgTeleportList(CWnd* pParent )
	: CMyDialog(CDlgTeleportList::IDD, pParent)
{
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_dwKind = 0 ;
	m_nPage = 0 ;
	m_nPageMax = 0 ;
	m_bMore = 0 ;
	m_pStaName[4] = &m_StaName5 ;
}


void CDlgTeleportList::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1393, m_StaName5);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 1115, m_BtnPageDown);
	DDX_Control(pDX, 1463, m_BtnPageUp);
}


BEGIN_MESSAGE_MAP(CDlgTeleportList, CMyDialog)
	ON_BN_CLICKED(1463, OnBtnPageUp)
	ON_BN_CLICKED(1115, OnBtnPageDown)
END_MESSAGE_MAP()

LRESULT CDlgTeleportList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgTeleportList::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontColor ( strtoul ( GameDataSetQuery()->GetStr ( 145954 ), NULL, 16 ) ) ;
	for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "goodstrunupbtn", 0, 0, "NULL", 0 ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "goodstrundownbtn", 0, 0, "NULL", 0 ) ;
	m_strBg = "immcarimmcardi2" ;
	return TRUE ;
}

BOOL CDlgTeleportList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			if ( m_pStaName[i]->IsWindowEnabled () )
				m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

void CDlgTeleportList::OnBtnPageUp()
{
	m_nPage -- ;
	if ( m_nPage < 0 )
		m_nPage = 0 ;
	this->Refresh () ;
}

void CDlgTeleportList::OnBtnPageDown()
{
	if ( !m_bMore )
		return ;
	m_nPage ++ ;
	if ( m_nPage > m_nPageMax )
		m_nPage = m_nPageMax ;
	int nKind = ( int )m_dwKind ;
	if ( nKind < 0 )
		return ;
	if ( nKind <= 4 )
	{
		this->Refresh () ;
		return ;
	}
	if ( nKind != 5 )
		return ;
	int nTotal = ( int )g_objHero.m_dwData6460 ;
	int nNeed = m_nPage * 5 / 8 ;
	int nLoaded = g_objHero.GetSynMemberAmount () ;
	if ( nTotal > nNeed + 8 )
		nNeed = nNeed + 8 ;
	if ( nLoaded > nNeed )
		return ;
	DWORD dwIndex = 0 ;
	SynMemberInfo* pMember = g_objHero.GetSynMemberByIndex ( nNeed - 1 ) ;
	if ( pMember )
		dwIndex = pMember->bOnLine ;
	g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), dwIndex, TRUE ) ;
}

void CDlgTeleportList::Open(DWORD dwKind)
{
	EnableWindow ( true ) ;
	m_dwKind = dwKind ;
	switch ( dwKind )
	{
	case 0:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145946 ) ) ;
		break ;
	case 1:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145947 ) ) ;
		break ;
	case 2:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145948 ) ) ;
		break ;
	case 3:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145949 ) ) ;
		break ;
	case 4:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145950 ) ) ;
		break ;
	case 5:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 145951 ) ) ;
		break ;
	}
	this->Refresh () ;
}

void CDlgTeleportList::Refresh()
{
	int nAmount = 0 ;
	switch ( m_dwKind )
	{
	case 0:	nAmount = g_objHero.GetFriendAmount ( 0 ) ;	break ;
	case 1:	nAmount = g_objHero.GetEnemyAmount () ;		break ;
	case 2:	nAmount = g_objHero.GetSchoolMemberAmount () ;	break ;
	case 3:	nAmount = g_objHero.GetFriendAmount ( 1 ) ;	break ;
	case 4:	nAmount = g_objHero.GetRecord14ACAmount () ;	break ;
	case 5:	nAmount = ( int )g_objHero.m_dwData6460 ;	break ;
	}
	if ( nAmount != 0 )
		m_nPageMax = ( nAmount - 1 ) / 5 ;
	else
		m_nPageMax = 0 ;
	if ( m_nPage > m_nPageMax )
		m_nPage = m_nPageMax ;
	int nRow = 0 ;
	for ( int nIndex = m_nPage * 5 ; nIndex < nAmount ; nIndex ++ )
	{
		if ( nRow >= ROW_AMOUNT )
			break ;
		switch ( m_dwKind )
		{
		case 0:
		case 3:
			{
				CFriend* pFriend = g_objHero.GetFriendByIndex ( nIndex, m_dwKind == 0 ? 0 : 1 ) ;
				if ( pFriend && pFriend->IsOnline () )
				{
					m_pStaName[nRow]->SetWindowText ( pFriend->GetName () ) ;
					nRow ++ ;
				}
			}
			break ;
		case 1:
			{
				CEnemy* pEnemy = g_objHero.GetEnemyByIndex ( nIndex ) ;
				if ( pEnemy && pEnemy->IsOnline () )
				{
					m_pStaName[nRow]->SetWindowText ( pEnemy->GetName () ) ;
					nRow ++ ;
				}
			}
			break ;
		case 2:
			{
				CSchoolMember* pMember = g_objHero.GetSchoolMemberByIndex ( nIndex ) ;
				if ( pMember && pMember->GetStatus () )
				{
					m_pStaName[nRow]->SetWindowText ( pMember->GetName () ) ;
					nRow ++ ;
				}
			}
			break ;
		case 4:
			{
				HeroRecord14AC* pRecord = g_objHero.GetRecord14ACByIndex ( nIndex ) ;
				if ( pRecord && pRecord->bData18 )
				{
					if ( strcmp ( pRecord->szName, g_objHero.GetName () ) != 0 )
					{
						m_pStaName[nRow]->SetWindowText ( pRecord->szName ) ;
						nRow ++ ;
					}
				}
			}
			break ;
		case 5:
			{
				SynMemberInfo* pMember = g_objHero.GetSynMemberByIndex ( nIndex ) ;
				if ( pMember && pMember->bOnLine )
				{
					if ( strcmp ( pMember->szName, g_objHero.GetName () ) != 0 )
					{
						m_pStaName[nRow]->SetWindowText ( pMember->szName ) ;
						nRow ++ ;
					}
				}
			}
			break ;
		}
	}
	m_bMore = 1 ;
	for ( ; nRow < ROW_AMOUNT ; nRow ++ )
	{
		m_bMore = 0 ;
		m_pStaName[nRow]->SetWindowText ( NULL ) ;
	}
}

BOOL CDlgTeleportList::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			if ( m_pStaName[i]->IsMouseFocus () )
			{
				CString strName ;
				m_pStaName[i]->GetWindowText ( strName ) ;
				if ( strName.GetLength () > 0 )
				{
					FeatureHubQuery ()->SetStr58 ( strName ) ;
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x257, 1 ) ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}
