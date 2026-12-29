#include "stdafx.h"
#include "MyShell.h"
#include "DlgFriend.h"

#include "Friend.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const int	FRD_ON_FRIEND_ADD	= 0x45 ;
const int	FRD_ON_FRIEND_LEAVE	= 0x47 ;

BEGIN_MESSAGE_MAP(CDlgFriend, CMyDialog)
	ON_BN_CLICKED(1154, OnFriendBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1152, OnFriendBtnAdd)
	ON_BN_CLICKED(1155, OnFriendBtnResume)
	ON_BN_CLICKED(1116, OnBtnMsg1)
	ON_BN_CLICKED(1118, OnBtnMsg2)
	ON_BN_CLICKED(1120, OnBtnMsg3)
	ON_BN_CLICKED(1114, OnBtnSort)
	ON_BN_CLICKED(1115, OnBtnRight)
	ON_BN_CLICKED(1463, OnBtnLeft)
	ON_BN_CLICKED(1117, OnBtnDel1)
	ON_BN_CLICKED(1119, OnBtnDel2)
	ON_BN_CLICKED(1121, OnBtnDel3)
	ON_BN_CLICKED(1156, OnBtnSortonline)
END_MESSAGE_MAP()

void CDlgFriend::OnFriendBtnClose()
{
	CMyDialog::EnableWindow( false ) ;
}

void CDlgFriend::OnBtnHelp()
{
}

void CDlgFriend::OnFriendBtnAdd()
{
	CDlgFriend::GetParent ()->PostMessage ( WM_MY_MESSAGE, FRD_ON_FRIEND_ADD ) ;
}

void CDlgFriend::SetFriendList()
{
	CDlgFriend::ClearFriendList() ;
	int i = 0 ;
	int nAmount = ( g_objHero.GetFriendAmount( 0 ) > m_nCurIndex + 3 ) ? m_nCurIndex + 3 : g_objHero.GetFriendAmount( 0 ) ;
	switch ( m_btSortType )
	{
	case 0:
		for ( i = m_nCurIndex; i < nAmount; i++ )
		{
			CFriend *pFriend = g_objHero.GetFriendByIndex( i, 0 ) ;
			if ( pFriend != NULL )
			{
				CDlgFriend::InsertFriendInfo( i - m_nCurIndex, pFriend ) ;
			}
		}
		break ;
	case 1:
		{
			m_nOnlineAmount = 0 ;
			int nInsertNum = 0 ;
			for ( i = 0; i < g_objHero.GetFriendAmount( 0 ); i++ )
			{
				CFriend *pFriend = g_objHero.GetFriendByIndex( i, 0 ) ;
				if ( pFriend != NULL && pFriend->IsOnline() )
				{
					if ( m_nOnlineAmount >= m_nCurIndex )
					{
						CDlgFriend::InsertFriendInfo( m_nOnlineAmount - m_nCurIndex, pFriend ) ;
						nInsertNum++ ;
						if ( nInsertNum == 3 )
						{
							return ;
						}
					}
					m_nOnlineAmount++ ;
				}
			}

			int nSortIndex = m_nOnlineAmount ;
			for ( i = 0; i < g_objHero.GetFriendAmount( 0 ); i++ )
			{
				CFriend *pFriend = g_objHero.GetFriendByIndex( i, 0 ) ;
				if ( pFriend != NULL && !pFriend->IsOnline() )
				{
					if ( nSortIndex >= m_nCurIndex )
					{
						CDlgFriend::InsertFriendInfo( nSortIndex - m_nCurIndex, pFriend ) ;
						nInsertNum++ ;
						if ( nInsertNum == 3 )
						{
							return ;
						}
					}
					nSortIndex++ ;
				}
			}
		}
		break ;
	default:
		break ;
	}
}

void CDlgFriend::OnFriendBtnResume()
{
}

void CDlgFriend::OnBtnMsg1()
{
	if ( m_StaName1.GetWindowTextLength() > 0 )
	{
		char *strName = new char[32] ;
		m_StaName1.GetWindowText( strName, 32 ) ;
		CDlgFriend::GetParent()->PostMessage( WM_MY_MESSAGE, FRD_ON_FRIEND_LEAVE, (LPARAM)strName ) ;
	}
}

void CDlgFriend::OnBtnMsg2()
{
	if ( m_StaName2.GetWindowTextLength() > 0 )
	{
		char *strName = new char[32] ;
		m_StaName2.GetWindowText( strName, 32 ) ;
		CDlgFriend::GetParent()->PostMessage( WM_MY_MESSAGE, FRD_ON_FRIEND_LEAVE, (LPARAM)strName ) ;
	}
}

void CDlgFriend::OnBtnMsg3()
{
	if ( m_StaName3.GetWindowTextLength() > 0 )
	{
		char *strName = new char[32] ;
		m_StaName3.GetWindowText( strName, 32 ) ;
		CDlgFriend::GetParent()->PostMessage( WM_MY_MESSAGE, FRD_ON_FRIEND_LEAVE, (LPARAM)strName ) ;
	}
}

void CDlgFriend::OnBtnSort()
{
	if ( m_BtnSortOnline.IsWindowEnabled() )
	{
		m_BtnSortOnline.EnableWindow( false ) ;
	}
	else
	{
		m_BtnSortOnline.EnableWindow() ;
	}
}

void CDlgFriend::OnBtnRight()
{
	if ( g_objHero.GetFriendAmount( 0 ) > m_nCurIndex + 3 )
	{
		m_nCurIndex += 3 ;
		CDlgFriend::SetFriendList() ;
	}
}

void CDlgFriend::OnBtnLeft()
{
	if ( m_nCurIndex > 0 )
	{
		m_nCurIndex -= 3 ;
		CDlgFriend::SetFriendList() ;
	}
}

void CDlgFriend::OnBtnDel1()
{
	if ( m_StaName1.GetWindowTextLength() > 0 )
	{
		char strName[32] ;
		m_StaName1.GetWindowText( strName, 32 ) ;
		CFriend *pFriend = g_objHero.GetFriendByName( strName, 0 ) ;
		if ( pFriend != NULL )
		{
			g_objHero.BreakOffFriend( pFriend->GetID(), 0 ) ;
		}
	}
}

void CDlgFriend::OnBtnDel2()
{
	if ( m_StaName2.GetWindowTextLength() > 0 )
	{
		char strName[32] ;
		m_StaName2.GetWindowText( strName, 32 ) ;
		CFriend *pFriend = g_objHero.GetFriendByName( strName, 0 ) ;
		if ( pFriend != NULL )
		{
			g_objHero.BreakOffFriend( pFriend->GetID(), 0 ) ;
		}
	}
}

void CDlgFriend::OnBtnDel3()
{
	if ( m_StaName3.GetWindowTextLength() > 0 )
	{
		char strName[32] ;
		m_StaName3.GetWindowText( strName, 32 ) ;
		CFriend *pFriend = g_objHero.GetFriendByName( strName, 0 ) ;
		if ( pFriend != NULL )
		{
			g_objHero.BreakOffFriend( pFriend->GetID(), 0 ) ;
		}
	}
}

void CDlgFriend::ClearFriendList()
{
	m_ImgHead1.RemoveImage() ;
	m_StaStirps1.SetWindowText( NULL ) ;
	m_StaSex1.SetWindowText( NULL ) ;
	m_StaPro1.SetWindowText( NULL ) ;
	m_StaName1.SetWindowText( NULL ) ;
	m_StaLev1.SetWindowText( NULL ) ;

	m_ImgHead2.RemoveImage() ;
	m_StaStirps2.SetWindowText( NULL ) ;
	m_StaSex2.SetWindowText( NULL ) ;
	m_StaPro2.SetWindowText( NULL ) ;
	m_StaName2.SetWindowText( NULL ) ;
	m_StaLev2.SetWindowText( NULL ) ;

	m_ImgHead3.RemoveImage() ;
	m_StaStirps3.SetWindowText( NULL ) ;
	m_StaSex3.SetWindowText( NULL ) ;
	m_StaPro3.SetWindowText( NULL ) ;
	m_StaName3.SetWindowText( NULL ) ;
	m_StaLev3.SetWindowText( NULL ) ;
}

void CDlgFriend::OnBtnSortonline()
{
	m_btSortType = 1 ;
	CDlgFriend::SetFriendList() ;
}

void CDlgFriend::InsertFriendInfo(int nIndex, CFriend *pFriend)
{
	char strText[256] ;
	switch ( nIndex )
	{
	case 0:
		m_StaName1.SetWindowText( pFriend->GetName() ) ;

		if ( pFriend->IsOnline() )
		{
			if ( m_BtnMsg1.IsWindowEnabled() )
			{
				m_BtnMsg1.EnableWindow( false ) ;
			}

			m_ImgHead1.InsertImage( NULL, pFriend->GetFace(), pFriend->GetLook(), false ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10520 + pFriend->GetRace() - 1 ) ) ;
			m_StaStirps1.SetWindowText( strText ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10030 + pFriend->GetLook() % 2 ) ) ;
			m_StaSex1.SetWindowText( strText ) ;

			m_StaPro1.SetWindowText( pFriend->GetProfessionalName() ) ;

			itoa( pFriend->GetLevel(), strText, 10 ) ;
			m_StaLev1.SetWindowText( strText ) ;
		}
		else
		{
			if ( !m_BtnMsg1.IsWindowEnabled() )
			{
				m_BtnMsg1.EnableWindow() ;
			}
		}
		break ;
	case 1:
		m_StaName2.SetWindowText( pFriend->GetName() ) ;

		if ( pFriend->IsOnline() )
		{
			if ( m_BtnMsg2.IsWindowEnabled() )
			{
				m_BtnMsg2.EnableWindow( false ) ;
			}

			m_ImgHead2.InsertImage( NULL, pFriend->GetFace(), pFriend->GetLook(), false ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10520 + pFriend->GetRace() - 1 ) ) ;
			m_StaStirps2.SetWindowText( strText ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10030 + pFriend->GetLook() % 2 ) ) ;
			m_StaSex2.SetWindowText( strText ) ;

			m_StaPro2.SetWindowText( pFriend->GetProfessionalName() ) ;

			itoa( pFriend->GetLevel(), strText, 10 ) ;
			m_StaLev2.SetWindowText( strText ) ;
		}
		else
		{
			if ( !m_BtnMsg2.IsWindowEnabled() )
			{
				m_BtnMsg2.EnableWindow() ;
			}
		}
		break ;
	case 2:
		m_StaName3.SetWindowText( pFriend->GetName() ) ;

		if ( pFriend->IsOnline() )
		{
			if ( m_BtnMsg3.IsWindowEnabled() )
			{
				m_BtnMsg3.EnableWindow( false ) ;
			}

			m_ImgHead3.InsertImage( NULL, pFriend->GetFace(), pFriend->GetLook(), false ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10520 + pFriend->GetRace() - 1 ) ) ;
			m_StaStirps3.SetWindowText( strText ) ;

			sprintf ( strText, GameDataSetQuery()->GetStr( 10030 + pFriend->GetLook() % 2 ) ) ;
			m_StaSex3.SetWindowText( strText ) ;

			m_StaPro3.SetWindowText( pFriend->GetProfessionalName() ) ;

			itoa( pFriend->GetLevel(), strText, 10 ) ;
			m_StaLev3.SetWindowText( strText ) ;
		}
		else
		{
			if ( !m_BtnMsg3.IsWindowEnabled() )
			{
				m_BtnMsg3.EnableWindow() ;
			}
		}
		break ;
	default:
		break ;
	}
}
