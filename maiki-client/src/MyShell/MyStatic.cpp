#include "stdafx.h"
#include "MyShell.h"
#include "MyStatic.h"
#include "SayHello.h"
#include <new>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define MY_STATIC		0
#define MY_PICTURE		1
#define MY_MULTILINE	2
#define MY_TITLE		3

const int POS_LEFT	 = 0;
const int POS_MIDDLE = 1;
const int POS_RIGHT  = 2;

CMyStatic::CMyStatic()
{
	m_dwFontColor = 0xffffff ;
	m_bImageLoad = false ;
	m_nLightType = -1 ;
	m_uFrame = 0 ;
	m_nStaticWidth = 0;
	m_nFontType = 0;
	m_nStaticPosType = POS_LEFT;
	m_bBkStretch = 0 ;
	m_bEmotion = false ;
	m_szFontName[0] = 0 ;
	m_ptBkOffset.x = 2;
	m_ptBkOffset.y = 2;
	m_IntPoint.x = 0 ;
	m_IntPoint.y = 0 ;
	m_ptBkSrc.x = 0 ;
	m_ptBkSrc.y = 0 ;
	m_nBkWidth = 0 ;
	m_nBkHeight = 0 ;
	m_btType = 0 ;
	m_nNum = 0 ;
	m_nLineHeight = 0 ;
	m_dwBlinkColor = 0x80FF0000 ;
	m_nBlinkType = 0 ;
	m_wIconWidth = 0 ;
	m_wIconHeight = 0 ;
	m_sizeFont.iWidth = 0 ;
	m_sizeFont.iHeight = 0 ;
	m_pSecret = NULL ;
	m_bWindowText = TRUE ;
	m_nSecretField = 0 ;
	memset ( m_szBkAni, 0, sizeof ( m_szBkAni ) ) ;
	memset ( m_strPictureID, 0, sizeof ( m_strPictureID ) ) ;
	memset ( m_szFontName, 0, sizeof ( m_szFontName ) ) ;
}

CMyStatic::~CMyStatic()
{
}

BEGIN_MESSAGE_MAP(CMyStatic, CStatic)
	ON_WM_MOVE()
END_MESSAGE_MAP()

BOOL CMyStatic::Init(int xPos, int yPos, BYTE nType, char *PictureID, char *pszBkAni, BYTE bBkStretch)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	if ( PictureID != NULL && strlen ( PictureID ) != 0 )
		g_objFontScale.WriteAni ( this, GetDlgCtrlID (), PictureID ) ;
	CRect rect ;
	CMyStatic::GetWindowRect ( rect ) ;
	m_IntPoint.x = rect.left - xPos ;
	m_IntPoint.y = rect.top - yPos ;
	strcpy ( m_szBkAni, pszBkAni ) ;
	m_nStaticWidth = rect.Width();
	m_ptBkSrc.x = 0 ;
	m_ptBkSrc.y = 0 ;
	m_nBkWidth = rect.Width () ;
	m_nBkHeight = rect.Height () ;

	m_nNum = ( float ) ( rect.right - rect.left ) * 0.13333334f;

	m_bBkStretch = bBkStretch ;
	m_btType = nType ;
	m_bEmotion = false ;
	m_nLineHeight = 0 ;
	m_bWindowText = TRUE ;
	CMyBitmap::GetFontSize ( m_sizeFont ) ;
	if ( nType == MY_PICTURE )
	{
		if ( PictureID != NULL )
		{
			strcpy ( m_strPictureID, PictureID ) ;
			m_bImageLoad = true ;
		}
	}
	else if ( nType == MY_TITLE )
	{
		m_dwFontColor = 0xC69608 ;
		m_nFontType = 1 ;
		m_nStaticPosType = POS_MIDDLE ;
		strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 50000 ) ) ;
		CMyStatic::ShowWindow ( SW_HIDE ) ;
		return true ;
	}
	else if ( nType == MY_MULTILINE )
	{
		strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 50000 ) ) ;
		CMyStatic::ShowWindow ( SW_HIDE ) ;
		return true ;
	}
	strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 10049 ) ) ;
	CMyStatic::ShowWindow ( SW_HIDE ) ;
	return true ;
}

void CMyStatic::Show(int x, int y)
{
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char szTitle[256] = "" ;
		sprintf ( szTitle, "Static=[%s]", m_szBkAni ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = szTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	if ( strcmp ( m_szBkAni, "NULL" ) != 0 )
	{
		IAni* pBkAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														m_szBkAni,
														EXIGENCE_IMMEDIATE ) ;
		if ( pBkAni != NULL )
		{
			if ( !m_bBkStretch )
				pBkAni->Show ( 0,
							   m_IntPoint.x + x - m_ptBkOffset.x,
							   m_IntPoint.y + y - m_ptBkOffset.y ) ;
			else
			{
				CMyBitmap* pFrame = pBkAni->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBkAni->ShowEx ( 0,
									 m_IntPoint.x + x - m_ptBkOffset.x,
									 m_IntPoint.y + y - m_ptBkOffset.y,
									 rect, m_nBkWidth, m_nBkHeight, 0, 0 ) ;
				}
			}
		}
	}

	switch ( m_btType )
	{
	case MY_STATIC:
	case MY_TITLE:
		{
			char Static[1024] = "" ;
			int nCount = 0 ;
			if ( m_bWindowText )
			{
				CMyStatic::GetWindowText ( Static, 1024 ) ;
				nCount = strlen ( Static ) ;
			}
			else if ( m_pSecret != NULL )
				nCount = m_pSecret->GetLength ( m_nSecretField ) ;

			int posBX = 0;

			CMySize psizeFont;
			CMyBitmap::GetFontSize(psizeFont);

			switch(m_nStaticPosType)
			{
			case POS_LEFT:
				posBX = 0;
				break;
			case POS_MIDDLE:
				{
					int nFontType = m_nFontType ;
					if ( nFontType == 3 )
						nFontType = 1 ;
					int nLength = (psizeFont.iWidth+nFontType)*nCount;
					posBX = (m_nStaticWidth - nLength)/2;
				}
				break;
			case POS_RIGHT:
				{
					int nFontType = m_nFontType ;
					if ( nFontType == 3 )
						nFontType = 1 ;
					int nLength = (psizeFont.iWidth+nFontType)*nCount;
					posBX = m_nStaticWidth - nLength;
				}
				break;
			default:
				break;
			}
			int nFontSize = 14 ;
			switch(m_nFontType)
			{
			case 0:
				nFontSize = 12 ;
				break;
			case 1:
				nFontSize = 14 ;
				break;
			case 2:
				nFontSize = 18 ;
				break;
			case 3:
				nFontSize = 16 ;
				break;
			default:
				break;
			}
			if ( !m_bEmotion )
			{
				int nX = m_IntPoint.x + posBX + x ;
				int nY = m_IntPoint.y + y ;
				if ( m_bWindowText )
					CMyBitmap::ShowString ( nX,
						nY,
						m_dwFontColor,
						Static, m_szFontName, nFontSize, false ) ;
				else
				{
					if ( nCount <= 0 )
						goto LIGHT ;
					for ( int k = 0 ; k < nCount ; k++ )
					{
						char szChar[3] = "" ;
						BYTE c = m_pSecret->GetChar ( m_nSecretField, k ) ;
						szChar[0] = c ;
						if ( c >= 0x80 )
						{
							k++ ;
							szChar[1] = m_pSecret->GetChar ( m_nSecretField, k ) ;
						}
						else if ( c == '~' && strcmp ( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
							szChar[0] = ' ' ;
						CMyBitmap::ShowString ( nX, nY, m_dwFontColor, szChar, m_szFontName, nFontSize, false ) ;
						nX += strlen ( szChar ) * ( nFontSize / 2 ) ;
					}
				}
				if ( nCount > 0 && ( TimeGet () / 200 ) % 2 != 0 )
				{
					switch ( m_nBlinkType )
					{
					case 1:
						{
							char szChar[16] = { 0 } ;
							szChar[0] = Static[0] ;
							int nBlank = 0 ;
							char szFont[32] = "" ;
							strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
							if ( ( szChar[0] & 0x80 ) == 0 && !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
								nBlank = 1 ;
							szChar[0] = Static[nCount - 1] ;
							if ( ( szChar[0] & 0x80 ) == 0 && !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
								nBlank |= 2 ;
							if ( nBlank & 1 )
								CMyBitmap::ShowBlock ( nX, nY, nX + nFontSize / 2, nY + nFontSize, m_dwBlinkColor ) ;
							if ( nBlank & 2 )
								CMyBitmap::ShowBlock ( nX + ( nCount - 1 ) * nFontSize / 2, nY,
									nX + nFontSize / 2 + ( nCount - 1 ) * nFontSize / 2, nY + nFontSize, m_dwBlinkColor ) ;
						}
						break ;
					case 2:
						CMyBitmap::ShowBlock ( nX, nY, nX + m_nBkWidth, nY + m_nBkHeight, m_dwBlinkColor ) ;
						break ;
					}
				}
			}
			else if ( m_bWindowText )
				ShowEmotionText ( m_IntPoint.x + posBX + x,
					m_IntPoint.y + y,
					m_dwFontColor,
					Static, GameDataSetQuery()->QueryInterface ( 0 ), m_wIconWidth, m_wIconHeight,
					GameDataSetQuery()->GetStr ( 50000 ), nFontSize, 1 ) ;
LIGHT:
			if ( m_nLightType != -1 )
			{
				char strLight[32] ;
				sprintf ( strLight, "Light%d", m_nLightType ) ;
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
															  strLight,
															  EXIGENCE_IMMEDIATE ) ;
				if ( ShowAni != NULL )
					ShowAni->Show ( m_uFrame,
									m_IntPoint.x + x - 30,
									m_IntPoint.y + y - 6) ;
			}
		}
		break ;
	case MY_MULTILINE:
		if ( m_bWindowText )
			ShowMultiline(m_IntPoint.x + x,m_IntPoint.y + y);
		else
			ShowSecret ( m_IntPoint.x + x, m_IntPoint.y + y ) ;
		break;
	case MY_PICTURE:
		{
			IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														m_strPictureID,
														EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni != NULL )
			{
					if (m_bImageLoad )
						ShowAni->Show ( m_uFrame,
										m_IntPoint.x + x,
										m_IntPoint.y + y);
			}
		}
		break ;
	}
	if ( g_objFontScale.m_bEnableFocus && IsMouseFocus () )
		g_objFontScale.m_hFocusWnd = m_hWnd ;
}

void CMyStatic::SetPictureID(const char* pszID)
{
	if ( pszID != NULL )
	{
		strcpy ( m_strPictureID, pszID ) ;
		m_bImageLoad = true ;
	}
}

void CMyStatic::SetFontName(int nType)
{
	if ( nType == 0 )
		strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 50000 ) ) ;
	else if ( nType == 1 )
		strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 10049 ) ) ;
	else if ( nType == 2 )
		strcpy ( m_szFontName, GameDataSetQuery()->GetStr ( 160023 ) ) ;
}

void CMyStatic::SetIconSize(WORD wWidth, WORD wHeight)
{
	m_wIconWidth = wWidth ;
	m_wIconHeight = wHeight ;
	m_sizeFont.iHeight = 14 ;
	m_sizeFont.iWidth = 7 ;
	m_bEmotion = true ;
}

void CMyStatic::SetFontSize(int nWidth, int nHeight)
{
	m_sizeFont.iHeight = nHeight ;
	m_sizeFont.iWidth = nWidth ;
	if ( nWidth == 0 || nHeight == 0 )
		CMyBitmap::GetFontSize ( m_sizeFont ) ;
}

void CMyStatic::SetBkAni(const char* pszBkAni)
{
	strcpy ( m_szBkAni, pszBkAni ) ;
}

void CMyStatic::SetFontColor(DWORD dwColor)
{
	m_dwFontColor = dwColor ;
}

void CMyStatic::InsertImage()
{
	m_bImageLoad = true ;
}

void CMyStatic::RemoveImage()
{
	m_bImageLoad = false ;
}

void CMyStatic::ShowMultiline(int nStartX,int nStartY)
{
	char Static[1024] = "" ;
	if ( !m_bWindowText )
		return ;
	CMyStatic::GetWindowText ( Static, 1024 ) ;

	int nLen = strlen ( Static ) ;
	if(!Static || nLen==0)
		return;

	int nFontHeight = m_sizeFont.iHeight ;
	int nMaxLen = m_nStaticWidth / m_sizeFont.iWidth;
	if ( nMaxLen % 2 != 0 )
		nMaxLen-- ;

	int nDescLine = 0 ;
	int nCharIndex[64];
	nCharIndex[0] = 0;

	int nSingle = 0;
	int nLineNum = 0;
	int i ;
	for ( i = 0; i < nLen && nDescLine < 63; i++ )
	{
		if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
		{
			nLineNum += 2;
			i++;
		}
		else
		{
			nSingle++;
			nLineNum++;
		}
		if ( nLineNum >= nMaxLen || Static[i] == '\n' )
		{
			if ( nLineNum >= nMaxLen && strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
			{
				for ( int j = i; j > nCharIndex[nDescLine]; j-- )
				{
					if ( Static[j] == ' ' )
					{
						i = j;
						break;
					}
				}
			}
			int nEnd ;
			if ( nLineNum >= nMaxLen && nSingle % 2 != 0 )
				nEnd = i - nLineNum + nMaxLen + 2 ;
			else
				nEnd = i + 1 ;
			if ( m_bEmotion == 1 )
			{
				char c = Static[nEnd - 1] ;
				if ( c == '#' )
				{
					if ( nEnd + 1 < nLen && Static[nEnd] >= '0' && Static[nEnd] <= '9'
						&& Static[nEnd + 1] >= '0' && Static[nEnd + 1] <= '9' )
						nEnd-- ;
				}
				else if ( c >= '0' && c <= '9' )
				{
					if ( Static[nEnd - 2] >= '0' && Static[nEnd - 2] <= '9' && Static[nEnd - 3] == '#' )
						nEnd -= 3 ;
					else if ( nEnd < nLen && Static[nEnd - 2] == '#' && Static[nEnd] >= '0' && Static[nEnd] <= '9' )
						nEnd -= 2 ;
				}
			}
			nDescLine++;
			nCharIndex[nDescLine] = nEnd ;
			nSingle = 0;
			nLineNum = 0;
		}
	}
	if ( nLineNum < nMaxLen && nLineNum != 0 )
	{
		nDescLine++ ;
		nCharIndex[nDescLine] = i;
	}

	int nPosX  = nStartX;
	int nPosY  = nStartY;
	char strTemp[256] = "" ;
	int nOffset = 0;
	for (i = 0; i < nDescLine; i++ )
	{
		strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
		strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';
		if ( strTemp[nCharIndex[i + 1] - nCharIndex[i] - 2] == '\r' && strTemp[nCharIndex[i + 1] - nCharIndex[i] - 1] == '\n' )
			strTemp[nCharIndex[i + 1] - nCharIndex[i] - 2] = 0 ;

		int nStep ;
		if ( !m_bEmotion )
		{
			CMyBitmap::ShowString (nPosX,
				nPosY + nOffset,
				m_dwFontColor,
				CMyShellApp::StringChange ( strTemp, 1 ), m_szFontName, nFontHeight, false ) ;
			nStep = nFontHeight + 2;
		}
		else
		{
			ShowEmotionText ( nPosX,
				nPosY + nOffset,
				m_dwFontColor,
				CMyShellApp::StringChange ( strTemp, 1 ), GameDataSetQuery()->QueryInterface ( 0 ), m_wIconWidth, m_wIconHeight,
				m_szFontName, m_sizeFont.iHeight, 1 ) ;
			if ( m_sizeFont.iHeight > m_wIconHeight )
				nStep = nFontHeight + 2 ;
			else
				nStep = m_wIconHeight + 2 ;
		}
		if ( nStep <= m_nLineHeight )
			nStep = m_nLineHeight ;
		nOffset += nStep ;
	}
}

void CMyStatic::SetSecret(const SECRET_TEXT* pSecret, int nField)
{
	m_nSecretField = nField ;
	m_bWindowText = FALSE ;
	if ( m_pSecret == NULL )
	{
#pragma push_macro("new")
#undef new
		m_pSecret = new ( std::nothrow ) SECRET_TEXT ;
#pragma pop_macro("new")
	}
	*m_pSecret = *pSecret ;
}

void CMyStatic::SetLineHeight(int nHeight)
{
	m_nLineHeight = nHeight ;
}

void CMyStatic::SetBlink(int nType, DWORD dwColor)
{
	m_nBlinkType = nType ;
	m_dwBlinkColor = dwColor ;
}

void CMyStatic::ShowSecret(int nStartX, int nStartY)
{
	SECRET_TEXT* pSecret = m_pSecret ;
	if ( pSecret == NULL )
		return ;
	int nCount = pSecret->GetLength ( m_nSecretField ) ;
	if ( nCount == 0 )
		return ;
	int nCellWidth = m_sizeFont.iWidth ;
	int nCellHeight = m_sizeFont.iHeight ;
	int nMaxLen = m_nStaticWidth / m_sizeFont.iWidth ;
	if ( nMaxLen % 2 != 0 )
		nMaxLen-- ;
	int nX = nStartX ;
	int nY = nStartY ;
	int nLineLen = 0 ;
	if ( m_nSecretField == 0 )
	{
		char szNumber[64] = "" ;
		sprintf ( szNumber, "%d.", m_pSecret->nNumber ) ;
		CMyBitmap::ShowString ( nStartX, nStartY, m_dwFontColor, szNumber, m_szFontName, nCellHeight, false ) ;
		nLineLen = strlen ( szNumber ) ;
		nX = nLineLen * nCellWidth + nStartX ;
	}
	for ( int k = 0 ; k < nCount ; k++ )
	{
		char szChar[3] = "" ;
		BYTE c = m_pSecret->GetChar ( m_nSecretField, k ) ;
		szChar[0] = c ;
		if ( c >= 0x80 )
		{
			nLineLen += 2 ;
			k++ ;
			szChar[1] = m_pSecret->GetChar ( m_nSecretField, k ) ;
		}
		else
		{
			if ( c == '~' && strcmp ( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
				szChar[0] = ' ' ;
			nLineLen++ ;
		}
		CMyBitmap::ShowString ( nX, nY, m_dwFontColor, szChar, m_szFontName, nCellHeight, false ) ;
		nX += strlen ( szChar ) * nCellWidth ;
		if ( nLineLen >= nMaxLen || szChar[0] == '\n' )
		{
			nX = nStartX ;
			nLineLen = 0 ;
			int nStep = nCellHeight + 2 ;
			if ( nStep <= m_nLineHeight )
				nStep = m_nLineHeight ;
			nY += nStep ;
		}
	}
}

void CMyStatic::OnMove(int x, int y)
{
	CStatic::OnMove ( x, y ) ;
	m_IntPoint.x = x ;
	m_IntPoint.y = y ;
	CRect rect ;
	CMyStatic::GetWindowRect ( rect ) ;
	m_nStaticWidth = rect.right - rect.left ;
}

LRESULT CMyStatic::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	}
	return CStatic::WindowProc ( message, wParam, lParam ) ;
}

BOOL CMyStatic::IsMouseFocus()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyStatic::GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
		return false;
	return true;
}
