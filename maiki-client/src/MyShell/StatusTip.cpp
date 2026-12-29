#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "StatusTip.h"
#include "MyButton.h"
#include "ND_Bitmap.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "GameDataSet.h"
#include "GameDataSetProvisional.h"
#include <algorithm>
#include <cstdlib>

extern CMyShellDlg* gpDlgShell ;

CStatusTip::CStatusTip()
	: m_rc ( 0, 0, 0, 0 ), m_dwTime ( 0 ), m_fData1C ( 0 ), m_bFlash ( false )
{
}

CStatusTip::~CStatusTip()
{
}

void CStatusTip::ShowEffect()
{
	CMyPos posWorld, posBg ;
	g_objGameMap.Screen2World ( m_rc.left, m_rc.top, posWorld.x, posWorld.y ) ;
	g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
}

void CStatusTip::AddEffect(const char* pszIndex)
{
	if ( !m_objEffect.TestEffect ( pszIndex ) )
		m_objEffect.Add ( pszIndex, 0, 0, 0, 0 ) ;
}

void CStatusTip::UpdateFlash()
{
	switch ( m_info.nType )
	{
	case 1:
		m_bFlash = ( m_dwTime <= 15000 ) ;
		break ;
	case 2:
		m_bFlash = ( m_dwTime <= 60 ) ;
		break ;
	}
}

void CStatusTip::Show()
{
	this->ShowIcon () ;
}

void CStatusTip::ShowIcon()
{
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
	{
		int nAmount = pAni->GetFrameAmount () ;
		pAni->Show ( ( ::TimeGet () / 100 ) % ( DWORD )nAmount, m_rc.left, m_rc.top, 0, 0 ) ;
	}
}

void CStatusTip::ShowIconFlash()
{
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
	{
		UINT uFrame ;
		if ( m_bFlash )
		{
			int nAmount = pAni->GetFrameAmount () ;
			uFrame = ( ::TimeGet () / 100 ) % ( DWORD )nAmount ;
		}
		else
			uFrame = 0 ;
		pAni->Show ( uFrame, m_rc.left, m_rc.top, 0, 0 ) ;
	}
}

void CStatusTip::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	if ( !m_info.setNote.empty () )
		SplitText ( m_info.setNote[0], m_setTip ) ;
}

void CStatusTip::ShowTip()
{
	if ( !this->IsMouseOver () )
		return ;
	m_setTip.erase ( m_setTip.begin (), m_setTip.end () ) ;
	this->BuildTip () ;

	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nLineHeight = sizeFont.iHeight + 2 ;
	int nHeight = ( int )m_setTip.size () * nLineHeight + 8 ;
	int nPosX = m_rc.right + 2 ;
	int nPosY = m_rc.bottom + 4 ;
	UINT uMaxLen = 0 ;
	for ( UINT i = 0; i < m_setTip.size (); i++ )
	{
		if ( uMaxLen <= m_setTip[i].size () )
			uMaxLen = m_setTip[i].size () ;
	}
	CStatusTip::ShowBack ( nPosX - 5, nPosY - 2, sizeFont.iWidth * uMaxLen + 10, nHeight ) ;
	for ( UINT i = 0; i < m_setTip.size (); i++ )
	{
		DWORD dwColor = 0xFFFFFFFF ;
		std::string::size_type nBegin = m_setTip[i].find ( "</" ) ;
		std::string::size_type nEnd = m_setTip[i].find ( ">" ) ;
		if ( nBegin != std::string::npos && nEnd != std::string::npos )
		{
			std::string strColor = m_setTip[i].substr ( nBegin + 2, nEnd - nBegin - 2 ) ;
			dwColor = ( DWORD )strtol ( strColor.c_str (), NULL, 16 ) ;
			m_setTip[i].erase ( nBegin, nEnd - nBegin + 1 ) ;
		}
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, m_setTip[i].c_str (), NULL, 12, false ) ;
		if ( ( m_info.nType == 1 || m_info.nType == 2 ) && m_bFlash && i == 1 )
			CMyBitmap::ShowString ( nPosX, nPosY, 0xFFFF8888, m_setTip[1].c_str (), NULL, 12, false ) ;
		nPosY += nLineHeight ;
	}
}

void CStatusTip::AddTimeTip()
{
	char szTip[255] = "" ;
	switch ( m_info.nType )
	{
	case 1:
		sprintf ( szTip, m_info.strNum.c_str (), m_dwTime / 1000 / 60, m_dwTime / 1000 % 60 ) ;
		break ;
	case 2:
		sprintf ( szTip, m_info.strNum.c_str (), m_dwTime / 1000000, m_dwTime / 10000 % 100, m_dwTime / 100 % 100, m_dwTime % 100 ) ;
		break ;
	case 3:
		sprintf ( szTip, m_info.strNum.c_str (), ( double )m_fData1C ) ;
		break ;
	}
	if ( m_info.nType != 4 )
		m_setTip.push_back ( std::string ( szTip ) ) ;
}

BOOL CStatusTip::IsMouseOver()
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( gpDlgShell->m_hWnd, &pt ) ;
	return ::PtInRect ( &m_rc, pt ) != 0 ;
}

void CStatusTip::ShowBack(int nX, int nY, int nWidth, int nHeight)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE, 30000 ) ;
	if ( pAni == NULL )
		return ;
	CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
	if ( pFrame == NULL )
		return ;
	int nFrameHeight = pFrame->GetHeight () ;
	int nFrameWidth = pFrame->GetWidth () ;
	CRect rect ( 0, 0, nFrameWidth, nFrameHeight ) ;
	pAni->ShowEx ( 0, nX, nY, &rect, nWidth, nHeight, 0, 0 ) ;
}

bool CStatusTip::LessPriority(CStatusTip* pTip1, CStatusTip* pTip2)
{
	return pTip1->m_info.nPriorityLevel < pTip2->m_info.nPriorityLevel ;
}

bool CStatusTip::LessTypeTime(CStatusTip* pTip1, CStatusTip* pTip2)
{
	if ( pTip1->m_info.nType != pTip2->m_info.nType )
		return false ;
	return pTip1->m_dwTime < pTip2->m_dwTime ;
}

CStatusTips::CStatusTips(int nType, const char* pszName)
	: m_strName ( pszName ), m_nType ( nType ), m_pBtn ( NULL )
{
	m_pBtn = new CMyButton ;
}

CStatusTips::~CStatusTips()
{
	if ( m_pBtn )
		delete m_pBtn ;
	m_pBtn = NULL ;
	this->Clear () ;
}

void CStatusTips::MoveButton(int nX, int nY)
{
	if ( m_pBtn )
	{
		CRect rc ;
		::GetWindowRect ( m_pBtn->m_hWnd, &rc ) ;
		m_pBtn->MoveWindow ( nX, nY, rc.right - rc.left, rc.bottom - rc.top, false ) ;
	}
}

BOOL CStatusTips::GetButtonPos(CPoint* pPos)
{
	if ( m_pBtn == NULL || m_pBtn->m_hWnd == NULL )
		return false ;
	CRect rc ;
	::GetWindowRect ( m_pBtn->m_hWnd, &rc ) ;
	gpDlgShell->ScreenToClient ( &rc ) ;
	pPos->x = rc.left ;
	pPos->y = rc.top ;
	return true ;
}

void CStatusTips::Process()
{
	this->Show () ;
	this->CheckHeroStatus () ;
	this->UpdateTips () ;
	this->ShowButton () ;
}

void CStatusTips::ShowButton()
{
	if ( m_pBtn == NULL )
		return ;
	if ( m_pBtn->m_hWnd == NULL )
	{
		CRect rc ;
		::GetWindowRect ( gpDlgShell->m_hWnd, &rc ) ;
		m_pBtn->Create ( "", 0x5000800B, rc, gpDlgShell, m_nType ) ;
		m_pBtn->ShowWindow ( SW_SHOW ) ;
		m_pBtn->EnableWindow ( true ) ;
		m_pBtn->Init ( rc.left, rc.top, ( char* )m_strName.c_str (), 0, 0, "NULL", 0 ) ;
		m_pBtn->m_bLink = false ;
		::SetWindowPos ( m_pBtn->m_hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE ) ;
		::SetWindowLong ( m_pBtn->m_hWnd, GWL_USERDATA, ( LONG )( LONG_PTR )this ) ;
		m_pOldProc = ( WNDPROC )( LONG_PTR )::SetWindowLong ( m_pBtn->m_hWnd, GWL_WNDPROC, ( LONG )( LONG_PTR )CStatusTips::BtnProc ) ;
		this->ArrangeTips () ;
		return ;
	}
	if ( m_pBtn->IsWindowEnabled () )
	{
		m_pBtn->Show ( 0, 0 ) ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		CRect rc ;
		::GetWindowRect ( m_pBtn->m_hWnd, &rc ) ;
		if ( ::PtInRect ( &rc, pt ) )
		{
			gpDlgShell->ScreenToClient ( &rc ) ;
			CStatusTip::ShowBack ( rc.left - 2, rc.bottom - 2, 76, 28 ) ;
			CMyBitmap::ShowString ( rc.left, rc.bottom, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141428 ) ) ;
			CMyBitmap::ShowString ( rc.left, rc.bottom + 12, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141429 ) ) ;
		}
	}
	if ( ( int )m_setTip.size () > 5 )
	{
		if ( !m_pBtn->IsWindowEnabled () )
			m_pBtn->EnableWindow ( true ) ;
	}
	else if ( m_pBtn->IsWindowEnabled () )
		m_pBtn->EnableWindow ( false ) ;
	if ( m_bOpen && ::TimeGet () - m_dwOpenTime > 20000 )
		this->SetOpen ( false ) ;
}

LRESULT CALLBACK CStatusTips::BtnProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	CStatusTips* pOwner = ( CStatusTips* )( LONG_PTR )::GetWindowLong ( hWnd, GWL_USERDATA ) ;
	switch ( uMsg )
	{
	case WM_DESTROY:
		::SetWindowLong ( hWnd, GWL_WNDPROC, ( LONG )( LONG_PTR )pOwner->m_pOldProc ) ;
		break ;
	case WM_LBUTTONDOWN:
		pOwner->SetOpen ( pOwner->IsOpen () == 0 ) ;
		break ;
	}
	return ::CallWindowProc ( pOwner->m_pOldProc, hWnd, uMsg, wParam, lParam ) ;
}

void CStatusTips::SetOpen(BOOL bOpen)
{
	m_bOpen = bOpen ;
	if ( bOpen )
	{
		m_pBtn->ChangeImage ( "PublicSelectU" ) ;
		m_dwOpenTime = ::TimeGet () ;
	}
	else
		m_pBtn->ChangeImage ( "PublicSelectD" ) ;
}

CStatusTip* CStatusTips::GetTip(__int64 i64Flag)
{
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		if ( ( *it )->m_info.i64Flag == i64Flag )
			return *it ;
	}
	return NULL ;
}

void CStatusTips::Show()
{
	if ( m_bOpen && m_pBtn != NULL && m_pBtn->m_hWnd != NULL )
	{
		CRect rc ;
		::GetWindowRect ( m_pBtn->m_hWnd, &rc ) ;
		::OffsetRect ( &rc, rc.right - rc.left, -3 ) ;
		gpDlgShell->ScreenToClient ( &rc ) ;
		CStatusTip::ShowBack ( rc.left, rc.top, 120, ( int )( ( ( m_setTip.size () - 1 ) / 5 + 1 ) * 24 ) ) ;
	}
	int i = 0 ;
	std::vector<CStatusTip*>::iterator it ;
	for ( it = m_setTip.begin (); it != m_setTip.end (); it++, i++ )
	{
		CStatusTip* pTip = *it ;
		if ( !m_bOpen && i >= 5 )
		{
			pTip->Process () ;
			continue ;
		}
		pTip->Show () ;
		pTip->Process () ;
		pTip->ShowEffect () ;
		pTip->UpdateFlash () ;
		if ( m_bOpen && pTip->IsMouseOver () )
			m_dwOpenTime = ::TimeGet () ;
	}
	i = 0 ;
	for ( it = m_setTip.begin (); it != m_setTip.end (); it++, i++ )
	{
		if ( !m_bOpen && i >= 5 )
			break ;
		( *it )->ShowTip () ;
	}
}

void CStatusTips::ArrangeTips()
{
	if ( m_pBtn == NULL || m_pBtn->m_hWnd == NULL )
		return ;
	CRect rc ;
	::GetWindowRect ( m_pBtn->m_hWnd, &rc ) ;
	::OffsetRect ( &rc, rc.right - rc.left, -3 ) ;
	gpDlgShell->ScreenToClient ( &rc ) ;
	int nCol = 0 ;
	int nOffY = 0 ;
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		if ( nCol != 0 && nCol % 5 == 0 )
		{
			nCol = 0 ;
			nOffY += 24 ;
		}
		CStatusTip* pTip = *it ;
		pTip->m_rc.left = rc.left + nCol * 24 ;
		pTip->m_rc.top = rc.top + nOffY ;
		pTip->m_rc.right = rc.left + nCol * 24 + 24 ;
		pTip->m_rc.bottom = rc.top + nOffY + 24 ;
		nCol++ ;
	}
}

void CStatusTips::RemoveTip(__int64 i64Flag)
{
	std::vector<CStatusTip*>::iterator it = m_setTip.begin () ;
	while ( it != m_setTip.end () )
	{
		CStatusTip* pTip = *it ;
		if ( pTip->m_info.i64Flag == i64Flag )
		{
			if ( pTip )
				delete pTip ;
			it = m_setTip.erase ( it ) ;
		}
		else
			it++ ;
	}
}

void CStatusTips::Clear()
{
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		CStatusTip* pTip = *it ;
		if ( pTip )
			delete pTip ;
	}
	m_setTip.clear () ;
}

BOOL CStatusTips::HasTip(__int64 i64Flag)
{
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		if ( ( *it )->m_info.i64Flag == i64Flag )
			return true ;
	}
	return false ;
}

BOOL CStatusTips::ProcessClick()
{
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		if ( ( *it )->IsMouseOver () )
		{
			( *it )->OnClick () ;
			return true ;
		}
	}
	return false ;
}

void CStatusTips::SortTips()
{
	if ( ( int )m_setTip.size () <= 1 )
		return ;
	std::sort ( m_setTip.begin (), m_setTip.end (), CStatusTip::LessTypeTime ) ;
	std::sort ( m_setTip.begin (), m_setTip.end (), CStatusTip::LessPriority ) ;
}
