#ifndef _MYBITMAPX_H
#define _MYBITMAPX_H

#include "ND_Bitmap.h"
#include "AlphaMask.h"
#include <new>

class CMyBitmapX : public CMyBitmap
{
public:
	CMyBitmapX();
	virtual ~CMyBitmapX();

	BOOL	Load	( char *pszBmpFile, DWORD dwWidth, DWORD dwHeight );
	void	Destroy ( void );

	virtual DWORD	Release	( void );
	virtual void	Show	( int x, int y, int alpha, DWORD dwShowWay );
	virtual void	ShowEx	( int x, int y, RECT *lpSrc, DWORD dwWidth, DWORD dwHeight, int alpha, DWORD dwShowWay, int nRotateAngle );
	virtual void	GetSize ( int& nWidth, int& nHeight );
	virtual DWORD	GetSize ( void );
	virtual int		GetWidth	( void );
	virtual int		GetHeight	( void );
	virtual void	SetColor	( BYTE a, BYTE r, BYTE g, BYTE b );
	virtual int		IsbTransparentFormat();
	virtual BOOL	IsTransparent(CMyPos posPoint);
	virtual BOOL	Compose ( CMyBitmap* pColor, CMyBitmap* pAlpha, RECT rcColor );
	virtual BOOL	Reload	( CMyBitmap* pBmp );
	virtual BOOL	GetPixels ( DWORD** ppData );

public:
	 C3Sprite	*m_sprite;
	 CAlphaMask *m_pMask;
};

#endif
