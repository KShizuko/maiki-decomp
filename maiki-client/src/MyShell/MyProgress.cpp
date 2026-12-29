#include "stdafx.h"
#include "MyShell.h"
#include "MyProgress.h"
#include "3DGameMap.h"
#include "Game3DEffectEx.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMyProgress::CMyProgress()
{
	m_PrgPar.m_bBorder = false ;
	m_PrgPar.m_btShowMode = 0 ;
	m_dwMouseMoveMsg = 0 ;
	m_pEffect = NULL ;
	m_EffectPoint.x = 0 ;
	m_EffectPoint.y = 0 ;
}

CMyProgress::~CMyProgress()
{
	if ( m_pEffect )
		m_pEffect->Release () ;
	m_pEffect = NULL ;
}


BEGIN_MESSAGE_MAP(CMyProgress, CProgressCtrl)
	ON_WM_MOUSEMOVE()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyProgress::Show(int x, int y, int nPos, int nCurpos, UCHAR ucAlpha, bool bEffectAtEnd)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "Progress=[%s]", m_PrgPar.m_strProgressID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	if ( nCurpos > m_PrgPar.m_nLower )
		nCurpos = m_PrgPar.m_nLower ;

	if ( nPos > m_PrgPar.m_nLower )
		nPos = m_PrgPar.m_nLower ;
	IAni *ShowAni ;
	switch  ( m_PrgPar.m_btType )
	{
	case MY_PROGRESS_V:
		{
			switch ( m_PrgPar.m_btShowMode )
			{
			case 0:
				{
					if ( nPos <= nCurpos )
					{
						nCurpos = nPos ;
						if ( nCurpos == 0 )
							break ;

						int upleft = m_PrgPar.m_nHeight - ( nPos * m_PrgPar.m_nStep );
						RECT rect = { 0,
									  upleft ,
									  m_PrgPar.m_nWidth,
									  m_PrgPar.m_nHeight } ;

						ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
																m_PrgPar.m_strProgressID,
																EXIGENCE_IMMEDIATE ) ;
						if ( ShowAni != NULL )
							ShowAni->ShowEx ( 0,
											  m_PrgPar.m_IntPoint.x + x,
											  m_PrgPar.m_IntPoint.y + y + upleft,
											  &rect,
											  m_PrgPar.m_nWidth,
											  m_PrgPar.m_nHeight - upleft,
											  ucAlpha) ;
					}
					else
					{
						int upleft = m_PrgPar.m_nHeight - ( nPos * m_PrgPar.m_nStep );
						RECT rect = { 0,
									  upleft ,
									  m_PrgPar.m_nWidth,
									  m_PrgPar.m_nHeight } ;

						ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
																m_PrgPar.m_strProgressID,
																EXIGENCE_IMMEDIATE ) ;
						if ( ShowAni != NULL )
						{
							ShowAni->ShowEx ( 0,
											  m_PrgPar.m_IntPoint.x + x,
											  m_PrgPar.m_IntPoint.y + y + upleft,
											  &rect,
											  m_PrgPar.m_nWidth,
											  nPos * m_PrgPar.m_nStep ,
											  99);
							nCurpos = ( int ) ( m_PrgPar.m_fAddStep / m_PrgPar.m_nStep + nCurpos + 0.5f );
							upleft = m_PrgPar.m_nHeight - ( nCurpos * m_PrgPar.m_nStep );
							rect.top = upleft ;
							ShowAni->ShowEx ( 0,
											  m_PrgPar.m_IntPoint.x + x,
											  m_PrgPar.m_IntPoint.y + y + upleft,
											  &rect,
											  m_PrgPar.m_nWidth,
											  ( int ) ( nCurpos * m_PrgPar.m_nStep + 0.5f ) ,
											  ucAlpha);
						}
					}
				}
				break ;
			case 1:
				{
					if ( nPos <= nCurpos )
					{
						if ( nPos == 0 )
							break ;

						int upleft = m_PrgPar.m_nHeight - ( nPos * m_PrgPar.m_nStep );
						RECT rect = { 0,
									  upleft ,
									  m_PrgPar.m_nHWidth,
									  m_PrgPar.m_nHeight } ;

						ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
																m_PrgPar.m_strProgressID,
																EXIGENCE_IMMEDIATE ) ;
						if ( ShowAni != NULL )
							ShowAni->ShowEx ( 2,
											  m_PrgPar.m_IntPoint.x + x,
											  m_PrgPar.m_IntPoint.y + y + upleft,
											  &rect,
											  m_PrgPar.m_nHWidth,
											  m_PrgPar.m_nHeight - upleft ,
											  ucAlpha);
					}
					else
					{
						int upleft = m_PrgPar.m_nHeight - ( nPos * m_PrgPar.m_nStep );
						RECT rect = { 0,
									  upleft ,
									  m_PrgPar.m_nHWidth,
									  m_PrgPar.m_nHeight } ;

						ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
																m_PrgPar.m_strProgressID,
																EXIGENCE_IMMEDIATE ) ;
						if ( ShowAni != NULL )
						{
							upleft = m_PrgPar.m_nHeight - ( nCurpos * m_PrgPar.m_nStep );
							rect.top = upleft ;
							ShowAni->ShowEx ( 2,
											  m_PrgPar.m_IntPoint.x + x,
											  m_PrgPar.m_IntPoint.y + y + upleft,
											  &rect,
											  m_PrgPar.m_nHWidth,
											  ( int ) ( nCurpos * m_PrgPar.m_nStep + 0.5f ) ,
											  ucAlpha);
						}
					}
				}
				break ;
			case 2:
				{
					ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
															m_PrgPar.m_strProgressID,
															EXIGENCE_IMMEDIATE ) ;

					if ( ShowAni != NULL )
						ShowAni->Show ( 2,
										m_PrgPar.m_IntPoint.x + x,
										m_PrgPar.m_IntPoint.y + y ,
										ucAlpha) ;
				}
			}
		}
		break ;
	case MY_PROGRESS_HLEFT:
		{
			if ( nPos > 0 )
			{
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
															  m_PrgPar.m_strProgressID,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni )
				{
					int left = ( float )nPos * m_PrgPar.m_nStep ;
					left = ( left == 0 ) ? 1 : left ;
					RECT rect = { 0,
								  0,
								  left,
								  m_PrgPar.m_nHeight } ;
					ShowAni->ShowEx ( 0,
					                  m_PrgPar.m_IntPoint.x + x,
									  m_PrgPar.m_IntPoint.y + y,
									  &rect,
									  left,
									  m_PrgPar.m_nHeight ) ;
				}
			}
			else if ( nPos < 0 )
			{
				int left = - ( float )nPos * m_PrgPar.m_nStep ;
				CMyBitmap::ShowBlock ( m_PrgPar.m_IntPoint.x + x,
									   m_PrgPar.m_IntPoint.y + y,
									   m_PrgPar.m_IntPoint.x + x + left,
									   m_PrgPar.m_IntPoint.y + y + m_PrgPar.m_nHeight,
									   0xffff0000) ;
			}

		}
		break ;
	case MY_PROGRESS_HRIGHT:
		{
			if ( nPos > 0 )
			{
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
															  m_PrgPar.m_strProgressID,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni )
				{
					int left = ( float )nPos * m_PrgPar.m_nStep ;
					int nNum = left / MY_PROGRESS_BLOCK ;
					int nLeft = left % MY_PROGRESS_BLOCK ;
					RECT rect = { 0,
								  0,
								  nLeft,
								  m_PrgPar.m_nHeight } ;
					if ( nLeft != 0 )
					{
						ShowAni->ShowEx( 0,
										 m_PrgPar.m_IntPoint.x + x + nNum * MY_PROGRESS_BLOCK,
										 m_PrgPar.m_IntPoint.y + y,
										 &rect,
										 nLeft,
										 m_PrgPar.m_nHeight,
										 ucAlpha ) ;
					}
					for ( int i = 0; i < nNum; i++ )
					{
						ShowAni->Show( 0,
									   m_PrgPar.m_IntPoint.x + x + i * MY_PROGRESS_BLOCK,
									   m_PrgPar.m_IntPoint.y + y,
									   ucAlpha ) ;
					}
					if ( bEffectAtEnd )
						m_EffectPoint.x = m_PrgPar.m_IntPoint.x + x + nNum * MY_PROGRESS_BLOCK ;
				}
			}
		}
		break ;
	}
	if ( m_PrgPar.m_bBorder )
		GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni,
									  m_PrgPar.m_strProgressID,
									  EXIGENCE_NORMAL )->Show ( 1,
																m_PrgPar.m_IntPoint.x + x - m_PrgPar.m_BorderOffset.x,
																m_PrgPar.m_IntPoint.y + y - m_PrgPar.m_BorderOffset.y,
																ucAlpha) ;
	if ( m_pEffect )
	{
		CMyPos posWorld, posBg ;
		g_objGameMap.Screen2World ( m_PrgPar.m_IntPoint.x + x + m_EffectPoint.x,
									m_PrgPar.m_IntPoint.y + y + m_EffectPoint.y,
									posWorld.x, posWorld.y ) ;
		g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
		m_pEffect->Process () ;
		m_pEffect->Show ( posBg, -1 ) ;
	}
}

BOOL CMyProgress::Init(int xPos, int yPos, char *ProgressID, int nLower, int nUpper, BYTE btType, BOOL bBorder, CPoint BorderPnt )
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	if ( ProgressID && strlen ( ProgressID ) )
		g_objFontScale.WriteAni ( this, GetDlgCtrlID (), ProgressID ) ;
	CRect rect ;
	CMyProgress::GetWindowRect ( rect ) ;
	m_PrgPar.m_IntPoint.x = rect.left - xPos ;
	m_PrgPar.m_IntPoint.y = rect.top - yPos ;

	CMyProgress::SetRange ( nLower, nUpper ) ;

	if ( bBorder )
	{
		m_PrgPar.m_bBorder = true ;
		m_PrgPar.m_BorderOffset = BorderPnt ;
	}

	m_PrgPar.m_btType = btType ;
	switch ( btType )
	{
	case MY_PROGRESS_V:
		strcpy ( m_PrgPar.m_strProgressID, ProgressID ) ;
		m_PrgPar.m_nWidth = rect.right - rect.left ;
		m_PrgPar.m_nHeight = rect.bottom - rect.top;
		m_PrgPar.m_nStep = ( float )m_PrgPar.m_nWidth / ( nUpper - nLower ) ;
		break ;
	case MY_PROGRESS_HLEFT:
		strcpy ( m_PrgPar.m_strProgressID, ProgressID ) ;
		m_PrgPar.m_nWidth = rect.right - rect.left ;
		m_PrgPar.m_nHeight = rect.bottom - rect.top;
		m_PrgPar.m_nStep = ( float )m_PrgPar.m_nWidth / ( nUpper - nLower ) ;
		break ;
	case MY_PROGRESS_HRIGHT:
		strcpy ( m_PrgPar.m_strProgressID, ProgressID ) ;
		m_PrgPar.m_nWidth = rect.right - rect.left ;
		m_PrgPar.m_nHeight = rect.bottom - rect.top;
		m_PrgPar.m_nStep = ( float )m_PrgPar.m_nWidth / ( nUpper - nLower ) ;
		break ;
	}
	return true ;
}

void CMyProgress::ResetValue(  int nLower, int nUpper )
{
	CRect rect ;
	CMyProgress::GetWindowRect ( rect ) ;
	CMyProgress::SetRange ( nLower, nUpper ) ;

	switch ( m_PrgPar.m_btType )
	{
	case MY_PROGRESS_V:
		m_PrgPar.m_nStep = 0 ;
		if ( ( nUpper - nLower ) != 0 )
		{
			if ( ( nUpper - nLower ) < 100 )
				m_PrgPar.m_fAddStep = ( float ) m_PrgPar.m_nHeight / ( nUpper - nLower ) ;
			else
				m_PrgPar.m_fAddStep = ( float ) m_PrgPar.m_nHeight * 0.01f ;
			m_PrgPar.m_nStep = ( float )m_PrgPar.m_nHeight / ( nUpper - nLower ) ;
		}
		break ;
	case MY_PROGRESS_HLEFT:
		m_PrgPar.m_nStep = 0 ;
		if ( nUpper - nLower != 0 )
			m_PrgPar.m_nStep = ( float )m_PrgPar.m_nWidth / ( nUpper - nLower ) ;
		break ;
	case MY_PROGRESS_HRIGHT:
		m_PrgPar.m_nStep = 0 ;
		if ( nUpper - nLower != 0 )
			m_PrgPar.m_nStep = ( float )m_PrgPar.m_nWidth / ( nUpper - nLower ) ;
		break ;
	}
}


void CMyProgress::SetRange(int nUpper, int nLower)
{
	m_PrgPar.m_nUpper = nUpper ;
	m_PrgPar.m_nLower = nLower ;
}

void CMyProgress::SetWidthAndHeight(int nWidth, int nHeight, int nHWidth)
{
	m_PrgPar.m_nWidth = nWidth ;
	m_PrgPar.m_nHeight = nHeight ;
	m_PrgPar.m_nHWidth = nHWidth ;
}

void CMyProgress::SetProgressID(char *ProgressID)
{
	if (ProgressID && strlen(ProgressID)>0)
	{
		strcpy(m_PrgPar.m_strProgressID,ProgressID);
	}
}

void CMyProgress::SetIntPoint(int x, int y)
{
	m_PrgPar.m_IntPoint.x = x ;
	m_PrgPar.m_IntPoint.y = y ;
}

void CMyProgress::AddEffect(const char* pszEffect, bool bEverPlay)
{
	if ( strcmp ( pszEffect, "" ) != 0 )
	{
		if ( m_pEffect == NULL )
			m_pEffect = ::Game3DEffectCreate ( NULL ) ;
		if ( m_pEffect && !m_pEffect->TestEffect ( pszEffect ) )
		{
			m_pEffect->Add ( pszEffect, true ) ;
			if ( bEverPlay )
				m_pEffect->EverPlay ( -1 ) ;
		}
	}
}

void CMyProgress::DelEffect(const char* pszEffect)
{
	if ( m_pEffect )
	{
		if ( strcmp ( pszEffect, "" ) == 0 )
			m_pEffect->Clear () ;
		else
			m_pEffect->DeleteByName ( pszEffect ) ;
	}
}

void CMyProgress::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( m_dwMouseMoveMsg != 0 )
		CMyProgress::GetParent ()->PostMessage ( WM_MY_MESSAGE, m_dwMouseMoveMsg, 0 ) ;
	CProgressCtrl::OnMouseMove(nFlags, point);
}

void CMyProgress::OnMove(int x, int y)
{
	CProgressCtrl::OnMove ( x, y ) ;
	m_PrgPar.m_IntPoint.x = x ;
	m_PrgPar.m_IntPoint.y = y ;
}

LRESULT CMyProgress::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	default:
		break ;
	}
	return CProgressCtrl::WindowProc(message, wParam, lParam);
}
