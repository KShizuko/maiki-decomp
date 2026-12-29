#include "stdafx.h"
#include "myshell.h"
#include "DlgCardShow.h"
#include "MyShellDlg.h"

#include "MyGameDataImp.h"
#include "3DGameMap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgCardShow::CDlgCardShow(CWnd* pParent )
	: CMyDialog(CDlgCardShow::IDD, pParent)
{
	m_nStepNear = 0 ;
	m_nStepFar = 0 ;
	m_nWidthNear = 0 ;
	m_dwElapse = 0 ;
	m_dwShowDelay = 0 ;
	m_nCardWidth = 0 ;
	m_nCardHeight = 0 ;
	m_nPosX = 0 ;
	m_nPosY = 0 ;
	m_dwLife = 0 ;
	m_mapTimer.clear () ;
	m_setCard.clear () ;
	memset ( m_ptAppearEffect, 0, sizeof ( m_ptAppearEffect ) ) ;
	memset ( m_setOrder, 0, sizeof ( m_setOrder ) ) ;
	m_pImgCard[0] = &m_ImgCard1 ;
	m_pImgCard[1] = &m_ImgCard2 ;
	m_pImgCard[2] = &m_ImgCard3 ;
	m_uTimerId = 900 ;
}


void CDlgCardShow::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3239, m_StaDataNew);
	DDX_Control(pDX, 3238, m_StaData);
	DDX_Control(pDX, 3236, m_ImgCard3);
	DDX_Control(pDX, 3235, m_ImgCard2);
	DDX_Control(pDX, 3234, m_ImgCard1);
}


BEGIN_MESSAGE_MAP(CDlgCardShow, CMyDialog)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDlgCardShow::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_ImgCard1.Init ( rect.left, rect.top, ( char * )"" ) ;
	m_ImgCard2.Init ( rect.left, rect.top, ( char * )"" ) ;
	m_ImgCard3.Init ( rect.left, rect.top, ( char * )"" ) ;
	m_StaData.Init ( rect.left, rect.top ) ;
	m_StaData.SetFontType ( 2 ) ;
	m_StaData.SetFontColor ( 0xFF0000 ) ;
	m_StaData.SetWindowText ( "" ) ;
	m_StaDataNew.Init ( rect.left, rect.top ) ;
	m_StaDataNew.SetFontType ( 2 ) ;
	m_StaDataNew.SetFontColor ( 0xFF0000 ) ;
	m_StaDataNew.SetWindowText ( "" ) ;

	m_nStepNear = strtol ( GameDataSetQuery()->GetStr ( 161547 ), NULL, 10 ) ;
	if ( m_nStepNear == 0 )
		m_nStepNear = 35 ;
	m_nStepFar = strtol ( GameDataSetQuery()->GetStr ( 161548 ), NULL, 10 ) ;
	if ( m_nStepFar == 0 )
		m_nStepFar = 35 ;
	m_nWidthNear = strtol ( GameDataSetQuery()->GetStr ( 161549 ), NULL, 10 ) ;
	if ( m_nWidthNear == 0 )
		m_nWidthNear = 25 ;
	m_dwElapse = strtol ( GameDataSetQuery()->GetStr ( 161550 ), NULL, 10 ) ;
	if ( m_dwElapse == 0 )
		m_dwElapse = 3 ;
	m_dwShowDelay = strtol ( GameDataSetQuery()->GetStr ( 161563 ), NULL, 10 ) ;
	if ( m_dwShowDelay == 0 )
		m_dwShowDelay = 3 ;
	m_nCardWidth = strtol ( GameDataSetQuery()->GetStr ( 161551 ), NULL, 10 ) ;
	if ( m_nCardWidth == 0 )
		m_nCardWidth = 150 ;
	m_nCardHeight = strtol ( GameDataSetQuery()->GetStr ( 161552 ), NULL, 10 ) ;
	if ( m_nCardHeight == 0 )
		m_nCardHeight = 205 ;
	m_dwLife = strtol ( GameDataSetQuery()->GetStr ( 161553 ), NULL, 10 ) ;
	if ( m_dwLife == 0 )
		m_dwLife = 120000 ;
	m_nPosX = strtol ( GameDataSetQuery()->GetStr ( 161554 ), NULL, 10 ) ;
	if ( m_nPosX == 0 )
		m_nPosX = 200 ;
	m_nPosY = strtol ( GameDataSetQuery()->GetStr ( 161555 ), NULL, 10 ) ;
	if ( m_nPosY == 0 )
		m_nPosY = 200 ;
	return TRUE;
}

BOOL CDlgCardShow::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		this->ShowLeaveEffect () ;
		for ( int k = 0; k < 3; k++ )
		{
			if ( m_setOrder[k].pImg != NULL && m_setOrder[k].nIndex >= 0
				&& ( UINT )m_setOrder[k].nIndex < m_setCard.size () )
			{
				CARDSHOW_ITEM& item = m_setCard[m_setOrder[k].nIndex] ;
				if ( ::TimeGet () > item.dwBegin + m_dwShowDelay )
				{
					if ( m_setOrder[k].pImg->IsWindowEnabled () )
						m_setOrder[k].pImg->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_StaData.Show ( m_Pnt.x, m_Pnt.y ) ;
					m_StaDataNew.Show ( m_Pnt.x, m_Pnt.y ) ;
				}
			}
		}
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		for ( UINT i = 0; i < m_setCard.size () && i < 3; i++ )
		{
			CARDSHOW_ITEM* pItem = &m_setCard[i] ;
			if ( ::TimeGet () > m_dwShowDelay + pItem->dwBegin + m_dwLife )
				pItem->dwFlags |= 2 ;
			CRect rect ;
			::GetWindowRect ( m_pImgCard[i]->m_hWnd, rect ) ;
			gpDlgShell->ScreenToClient ( rect ) ;
			CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( pItem->idCard ) ;
			if ( pInfo == NULL )
				break ;
			if ( pItem->dwFlags & 1 )
			{
				m_objAppearEffect[i].Add ( pInfo->strEffect1.c_str () ) ;
				m_ptAppearEffect[i].x = rect.left ;
				m_ptAppearEffect[i].y = rect.top ;
				pItem->dwFlags &= ~1 ;
			}
			else if ( pItem->dwFlags & 2 )
			{
				m_objLeaveEffect[i].Add ( pInfo->strEffect2.c_str () ) ;
				m_ptLeaveEffect[i].x = m_nPosX ;
				m_ptLeaveEffect[i].y = m_nPosY ;
				pItem->dwFlags &= ~2 ;
			}
			if ( ::TimeGet () > m_dwShowDelay + pItem->dwBegin + m_dwLife )
			{
				UINT uTimer = this->NextTimerId () ;
				FEATUREHUB_ENTRY328 info ;
				info.dwData0 = pItem->idCard ;
				info.dwData4 = pItem->dwNumber ;
				m_mapTimer.insert ( MAP_CARDTIMER::value_type ( uTimer, info ) ) ;
				::SetTimer ( m_hWnd, uTimer, m_dwElapse, NULL ) ;
				m_setCard.erase ( m_setCard.begin () + i ) ;
				this->Layout () ;
			}
		}
		if ( m_setCard.size () != 0 )
		{
			for ( UINT i = 0; i < m_setCard.size () - 1; i++ )
			{
				if ( m_pImgCard[i]->IsWindowEnabled () && m_pImgCard[i]->IsMouseFocus ()
					&& m_pImgCard[i] == CWnd::WindowFromPoint ( pt ) )
				{
					CARDSHOW_ITEM& item = m_setCard[i] ;
					if ( item.nFocus != 1 )
					{
						this->ShowFocus ( i, 1 ) ;
						item.nFocus = 1 ;
					}
				}
				else
				{
					CARDSHOW_ITEM& item = m_setCard[i] ;
					if ( item.nFocus != 0 )
					{
						item.nFocus = 0 ;
						BOOL bFocus = false ;
						for ( UINT j = 0; j < m_setCard.size () - 1; j++ )
						{
							if ( m_setCard[j].nFocus == 1 )
							{
								bFocus = true ;
								break ;
							}
						}
						if ( !bFocus )
							this->Layout () ;
					}
				}
			}
		}
		this->ShowAppearEffect () ;
	}
	return true ;
}

void CDlgCardShow::HideCards()
{
	for ( int i = 0; i < 3; i++ )
		m_pImgCard[i]->EnableWindow ( false ) ;
	m_StaData.SetWindowText ( NULL ) ;
	m_StaData.EnableWindow ( false ) ;
	m_StaDataNew.SetWindowText ( NULL ) ;
	m_StaDataNew.EnableWindow ( false ) ;
}

void CDlgCardShow::AddItem( OBJID idCard, DWORD dwNumber )
{
	if ( m_setCard.size () < 3 )
	{
		CARDSHOW_ITEM item ;
		item.idCard = idCard ;
		item.dwBegin = ::TimeGet () ;
		item.dwFlags = 1 ;
		item.nFocus = 0 ;
		item.dwNumber = dwNumber ;
		m_setCard.push_back ( item ) ;
	}
	else
	{
		UINT uTimer = this->NextTimerId () ;
		FEATUREHUB_ENTRY328 info ;
		info.dwData0 = m_setCard.front ().idCard ;
		info.dwData4 = m_setCard.front ().dwNumber ;
		m_mapTimer.insert ( MAP_CARDTIMER::value_type ( uTimer, info ) ) ;
		::SetTimer ( m_hWnd, uTimer, m_dwElapse, NULL ) ;
		CRect rect ;
		::GetWindowRect ( m_pImgCard[0]->m_hWnd, rect ) ;
		gpDlgShell->ScreenToClient ( rect ) ;
		CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( m_setCard.front ().idCard ) ;
		if ( pInfo != NULL )
		{
			m_objLeaveEffect[0].Add ( pInfo->strEffect2.c_str () ) ;
			m_ptLeaveEffect[0].x = m_nPosX ;
			m_ptLeaveEffect[0].y = m_nPosY ;
		}
		m_setCard.pop_front () ;
		CARDSHOW_ITEM item ;
		item.idCard = idCard ;
		item.dwBegin = ::TimeGet () ;
		item.dwFlags = 1 ;
		item.nFocus = 0 ;
		item.dwNumber = dwNumber ;
		m_setCard.push_back ( item ) ;
	}
}

void CDlgCardShow::AddCard( OBJID idCard, DWORD dwNumber )
{
	if ( MyGameDataImpQuery ()->GetCardShow ( idCard ) != NULL )
	{
		if ( !this->IsWindowEnabled () )
			this->EnableWindow ( true ) ;
		if ( m_bCreated )
		{
			this->AddItem ( idCard, dwNumber ) ;
			this->Layout () ;
		}
	}
}

void CDlgCardShow::ShowFocus( int nIndex, BOOL bFocus )
{
	if ( nIndex < 0 || nIndex >= 3 )
		return ;
	this->HideCards () ;
	if ( ( int )m_setCard.size () <= 0 )
	{
		::SetTimer ( m_hWnd, 101, m_dwElapse, NULL ) ;
		return ;
	}
	for ( UINT i = 0; i < m_setCard.size () && i < 3; i++ )
	{
		::BringWindowToTop ( m_pImgCard[i]->m_hWnd ) ;
		if ( nIndex == ( int )i )
		{
			int nWidth = m_nCardWidth ;
			int nHeight = m_nCardHeight ;
			if ( m_pImgCard[i] != NULL )
			{
				CRect rect ;
				::GetWindowRect ( m_pImgCard[i]->m_hWnd, rect ) ;
				this->ScreenToClient ( rect ) ;
				m_pImgCard[i]->MoveImage ( rect.left, 0, nWidth, nHeight, true ) ;
				CARDSHOW_ITEM* pItem = &m_setCard[i] ;
				CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( pItem->idCard ) ;
				if ( pInfo != NULL )
				{
					m_pImgCard[i]->EnableWindow ( true ) ;
					m_pImgCard[i]->InsertImage ( ( char * )pInfo->strAni.c_str (), 0, 0, true, 0xFF ) ;
					m_pImgCard[i]->SetShowRect ( 0, 0, m_nCardWidth, m_nCardHeight, nWidth, nHeight ) ;
					if ( pItem->dwNumber != 0 )
					{
						if ( ( pItem->dwNumber & 0xFFFF0000 ) == 0 )
						{
							CRect rcData ;
							::GetWindowRect ( m_StaData.m_hWnd, rcData ) ;
							CRect rcCard ;
							::GetWindowRect ( m_pImgCard[i]->m_hWnd, rcCard ) ;
							this->ScreenToClient ( rcCard ) ;
							m_StaData.MoveWindow ( pInfo->nPosX + rcCard.left, pInfo->nPosY + rcCard.top,
								rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
							char szNumber[256] = "" ;
							sprintf ( szNumber, "%d", pItem->dwNumber ) ;
							m_StaData.SetWindowText ( szNumber ) ;
						}
						else
						{
							CRect rcCard ;
							::GetWindowRect ( m_pImgCard[i]->m_hWnd, rcCard ) ;
							this->ScreenToClient ( rcCard ) ;
							CRect rcData ;
							::GetWindowRect ( m_StaData.m_hWnd, rcData ) ;
							m_StaData.MoveWindow ( pInfo->nPosX + rcCard.left, pInfo->nPosY + rcCard.top,
								rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
							char szNumber[256] = "" ;
							sprintf ( szNumber, "%d", CardNumberLow ( pItem->dwNumber ) ) ;
							m_StaData.SetWindowText ( szNumber ) ;
							::GetWindowRect ( m_StaDataNew.m_hWnd, rcData ) ;
							m_StaDataNew.MoveWindow ( pInfo->nPosX2 + rcCard.left, pInfo->nPosY2 + rcCard.top,
								rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
							memset ( szNumber, 0, sizeof ( szNumber ) ) ;
							sprintf ( szNumber, "%d", CardNumberHigh ( pItem->dwNumber ) ) ;
							m_StaDataNew.SetWindowText ( szNumber ) ;
						}
					}
				}
			}
		}
	}
	::BringWindowToTop ( m_pImgCard[nIndex]->m_hWnd ) ;
	this->SetOrder ( nIndex ) ;
}

void CDlgCardShow::Layout()
{
	this->HideCards () ;
	int nAmount = m_setCard.size () ;
	if ( nAmount <= 0 )
	{
		::SetTimer ( m_hWnd, 101, m_dwElapse, NULL ) ;
		return ;
	}
	int nNear = nAmount - 1 ;
	if ( nNear > 1 )
		nNear = 1 ;
	int nFar = nAmount - 2 ;
	nFar = ( nFar < 0 ) ? 0 : nFar ;
	this->MoveWindow ( m_nPosX, m_nPosY, m_nWidthNear * nNear + m_nStepFar * nFar + m_nCardWidth, m_nCardHeight, false ) ;
	int nX = 0 ;
	int nNextX = 0 ;
	for ( UINT i = 0; i < m_setCard.size () && i < 3; i++ )
	{
		int nY, nWidth, nHeight, nAlpha ;
		if ( i + 1 == m_setCard.size () )
		{
			nWidth = m_nCardWidth ;
			nHeight = m_nCardHeight ;
			nY = 0 ;
			nAlpha = 100 ;
		}
		else
		{
			nWidth = m_nCardWidth * 75 / 100 ;
			nHeight = m_nCardHeight * 75 / 100 ;
			if ( i + 2 == m_setCard.size () )
			{
				nNextX += m_nStepNear ;
				nY = m_nCardHeight - nHeight ;
				nAlpha = 80 ;
			}
			else
			{
				nNextX += m_nStepFar ;
				nY = m_nCardHeight - nHeight ;
				nAlpha = 60 ;
			}
		}
		if ( m_pImgCard[i] != NULL )
		{
			m_pImgCard[i]->MoveImage ( nX, nY, nWidth, nHeight, true ) ;
			::BringWindowToTop ( m_pImgCard[i]->m_hWnd ) ;
			CARDSHOW_INFO* pInfo = MyGameDataImpQuery ()->GetCardShow ( m_setCard[i].idCard ) ;
			if ( pInfo != NULL )
			{
				m_pImgCard[i]->EnableWindow ( true ) ;
				m_pImgCard[i]->InsertImage ( ( char * )pInfo->strAni.c_str (), 0, 0, true, nAlpha * 255 / 100 ) ;
				m_pImgCard[i]->SetShowRect ( 0, 0, m_nCardWidth, m_nCardHeight, nWidth, nHeight ) ;
				if ( i + 1 == m_setCard.size () )
				{
					CARDSHOW_ITEM* pItem = &m_setCard[i] ;
					if ( pItem->dwNumber != 0 )
					{
						CARDSHOW_INFO* pInfoNumber = MyGameDataImpQuery ()->GetCardShow ( pItem->idCard ) ;
						if ( pInfoNumber != NULL )
						{
							if ( ( pItem->dwNumber & 0xFFFF0000 ) == 0 )
							{
								CRect rcCard ;
								::GetWindowRect ( m_pImgCard[i]->m_hWnd, rcCard ) ;
								this->ScreenToClient ( rcCard ) ;
								CRect rcData ;
								::GetWindowRect ( m_StaData.m_hWnd, rcData ) ;
								m_StaData.MoveWindow ( pInfoNumber->nPosX + rcCard.left, pInfoNumber->nPosY + rcCard.top,
									rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
								char szNumber[256] = "" ;
								sprintf ( szNumber, "%d", pItem->dwNumber ) ;
								m_StaData.SetWindowText ( szNumber ) ;
							}
							else
							{
								CRect rcCard ;
								::GetWindowRect ( m_pImgCard[i]->m_hWnd, rcCard ) ;
								this->ScreenToClient ( rcCard ) ;
								CRect rcData ;
								::GetWindowRect ( m_StaData.m_hWnd, rcData ) ;
								m_StaData.MoveWindow ( pInfoNumber->nPosX + rcCard.left, pInfoNumber->nPosY + rcCard.top,
									rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
								char szNumber[256] = "" ;
								sprintf ( szNumber, "%d", CardNumberLow ( pItem->dwNumber ) ) ;
								m_StaData.SetWindowText ( szNumber ) ;
								::GetWindowRect ( m_StaDataNew.m_hWnd, rcData ) ;
								m_StaDataNew.MoveWindow ( pInfoNumber->nPosX2 + rcCard.left, pInfoNumber->nPosY2 + rcCard.top,
									rcData.right - rcData.left, rcData.bottom - rcData.top, true ) ;
								memset ( szNumber, 0, sizeof ( szNumber ) ) ;
								sprintf ( szNumber, "%d", CardNumberHigh ( pItem->dwNumber ) ) ;
								m_StaDataNew.SetWindowText ( szNumber ) ;
							}
						}
					}
				}
			}
		}
		nX = nNextX ;
	}
	this->SetOrder ( -1 ) ;
}

LRESULT CDlgCardShow::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_uTimerId = 900 ;
			m_setCard.clear () ;
			m_mapTimer.clear () ;
		}
		else
		{
			this->FlushTimer () ;
			::KillTimer ( m_hWnd, 101 ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCardShow::OnTimer(UINT_PTR nIDEvent)
{
	MAP_CARDTIMER::iterator it = m_mapTimer.find ( nIDEvent ) ;
	if ( it != m_mapTimer.end () )
	{
		FEATUREHUB_ENTRY328 info = ( *it ).second ;
		FeatureHubQuery ()->AddEntry328 ( &info ) ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2B5, ( *it ).second.dwData0 ) ;
		::KillTimer ( m_hWnd, nIDEvent ) ;
		m_mapTimer.erase ( it ) ;
		CMyDialog::OnTimer ( nIDEvent ) ;
		return ;
	}
	if ( nIDEvent == 101 )
	{
		if ( m_setCard.size () > 0 )
			return ;
		this->FlushTimer () ;
		this->EnableWindow ( false ) ;
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgCardShow::ShowAppearEffect()
{
	for ( int i = 0; i < 3; i++ )
	{
		int nWorldX, nWorldY, nBgX, nBgY ;
		g_objGameMap.Screen2World ( m_ptAppearEffect[i].x, m_ptAppearEffect[i].y, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		m_objAppearEffect[i].Process () ;
		m_objAppearEffect[i].Show ( nBgX, nBgY, NULL ) ;
	}
}

void CDlgCardShow::ShowLeaveEffect()
{
	for ( int i = 0; i < 3; i++ )
	{
		int nWorldX, nWorldY, nBgX, nBgY ;
		g_objGameMap.Screen2World ( m_ptLeaveEffect[i].x, m_ptLeaveEffect[i].y, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		m_objLeaveEffect[i].Process () ;
		m_objLeaveEffect[i].Show ( nBgX, nBgY, NULL ) ;
	}
}

void CDlgCardShow::SetShowParam( DWORD dwLife, int nStepNear, int nStepFar, int nWidthNear, DWORD dwData )
{
	m_nStepNear = nStepNear ;
	m_nStepFar = nStepFar ;
	m_nWidthNear = nWidthNear ;
	m_dwLife = dwLife ;
}

void CDlgCardShow::SetOrder( int nIndex )
{
	if ( nIndex < -1 || nIndex >= 3 )
		return ;
	for ( int k = 0; k < 3; k++ )
		memset ( m_setOrder, 0, sizeof ( m_setOrder ) ) ;
	if ( nIndex == -1 )
	{
		m_setOrder[0].pImg = m_pImgCard[0] ;
		m_setOrder[0].nIndex = 0 ;
		m_setOrder[1].pImg = m_pImgCard[1] ;
		m_setOrder[1].nIndex = 1 ;
		m_setOrder[2].pImg = m_pImgCard[2] ;
		m_setOrder[2].nIndex = 2 ;
		return ;
	}
	for ( UINT i = 0; i < m_setCard.size () && i < 3; i++ )
	{
		if ( ( int )i == nIndex )
		{
			m_setOrder[2].nIndex = nIndex ;
			m_setOrder[2].pImg = m_pImgCard[nIndex] ;
		}
		else if ( i + 1 == m_setCard.size () )
		{
			m_setOrder[1].nIndex = i ;
			m_setOrder[1].pImg = m_pImgCard[i] ;
		}
		else
		{
			m_setOrder[0].nIndex = i ;
			m_setOrder[0].pImg = m_pImgCard[i] ;
		}
		if ( !m_pImgCard[i]->IsWindowEnabled () )
			m_pImgCard[i]->EnableWindow ( true ) ;
	}
}

UINT CDlgCardShow::NextTimerId()
{
	return m_uTimerId++ ;
}

void CDlgCardShow::FlushTimer()
{
	MAP_CARDTIMER::iterator it = m_mapTimer.begin () ;
	while ( it != m_mapTimer.end () )
	{
		FEATUREHUB_ENTRY328 info = ( *it ).second ;
		FeatureHubQuery ()->AddEntry328 ( &info ) ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2B5, info.dwData0 ) ;
		::KillTimer ( m_hWnd, ( *it ).first ) ;
		m_mapTimer.erase ( it++ ) ;
	}
}
