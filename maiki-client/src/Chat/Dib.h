#if !defined(MK_CHAT_DIB_H)
#define MK_CHAT_DIB_H

#include <windows.h>

class CDib
{
public:
	CDib();
	virtual ~CDib();

	bool	Load(const char* pszFile, bool bTransparent);
	bool	Create(int nWidth, int nHeight, WORD wBpp);
	bool	Clone(CDib* pSrc);
	void	SetTransparent(bool bTransparent);
	HBITMAP	MakeBitmap(HDC hdc);

	void	Blt(CDib* pDst, int xDst, int yDst, int nWidth, int nHeight, int xSrc, int ySrc, DWORD dwTransColor);
	void	Paste(CDib* pDst, int x, int y);
	void	Draw(HDC hdc, int x, int y);
	void	Draw(HDC hdc, RECT* pRect);

	DWORD	GetImageSize();
	BYTE*	GetBits();
	RGBQUAD*	GetPalette();
	int		GetWidth();
	int		GetHeight();
	int		GetBPP();
	BYTE*	GetPixelAddress(int x, int y);
	int		GetLineWidth();
	BITMAPINFO*	GetInfo();

	friend struct CDibProbe;

protected:
	BITMAPINFO*	m_pInfo;
	BYTE*		m_pBits;
	HBITMAP		m_hBitmap;
	int			m_nTransColor;
	bool		m_bTransparent;
};

#endif
