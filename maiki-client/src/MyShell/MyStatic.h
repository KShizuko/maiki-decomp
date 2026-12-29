#if !defined(AFX_MYSTATIC_H__3ED7AB8A_9887_4F49_9ED6_3EBCB0568423__INCLUDED_)
#define AFX_MYSTATIC_H__3ED7AB8A_9887_4F49_9ED6_3EBCB0568423__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "SecretText.h"

class CMyStatic : public CStatic
{
public:
	CMyStatic();
	CPoint		m_IntPoint ;
private:
	int			m_nFontType;
	int			m_nStaticPosType;
	DWORD		m_dwFontColor ;
	BYTE		m_btType ;
	BOOL		m_bImageLoad ;
	char		m_strPictureID[64] ;
	char		m_szBkAni[64] ;
	int			m_nNum ;
	int			m_nLightType ;
	UINT		m_uFrame ;
	CPoint		m_ptBkSrc ;
	int			m_nBkWidth ;
	int			m_nBkHeight ;
	BYTE		m_bBkStretch ;
	CPoint		m_ptBkOffset ;
	char		m_szFontName[32] ;
	int			m_nLineHeight ;
	DWORD		m_dwBlinkColor ;
	int			m_nBlinkType ;
	BOOL		m_bWindowText ;
	SECRET_TEXT*	m_pSecret ;
	int			m_nSecretField ;
	WORD		m_wIconWidth ;
	WORD		m_wIconHeight ;
	BOOL		m_bEmotion ;
	CMySize		m_sizeFont ;
public:

	public:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	int  m_nStaticWidth;
	void SetFontType(int nType )	{m_nFontType = nType;}
	void SetStaticPosType(int nType) {m_nStaticPosType=nType;}
	void SetBkOffset ( int x, int y )	{ m_ptBkOffset.x = x ; m_ptBkOffset.y = y ; }
	void ShowMultiline(int nStartX, int nStartY);
	void RemoveImage();
	void InsertImage ( );
	void SetFontColor ( DWORD dwColor );
	void Show ( int x, int y );
	BOOL Init ( int xPos, int yPos, BYTE nType = 0, char *PictureID = NULL, char *pszBkAni = "NULL", BYTE bBkStretch = 0 );
	void SetFontName ( int nType );
	void SetPictureID ( const char* pszID );
	void SetIconSize ( WORD wWidth, WORD wHeight );
	void SetFontSize ( int nWidth, int nHeight );
	void SetBkAni ( const char* pszBkAni );
	void SetSecret ( const SECRET_TEXT* pSecret, int nField );
	void SetLineHeight ( int nHeight );
	void SetBlink ( int nType, DWORD dwColor );
	void ShowSecret ( int nStartX, int nStartY );
	BOOL IsMouseFocus ();
	virtual ~CMyStatic();

protected:
	afx_msg void OnMove(int x, int y);

	DECLARE_MESSAGE_MAP()
	friend struct MyStaticProbe;
};

#endif
