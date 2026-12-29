#include "Dib.h"
#include <malloc.h>
#include <olectl.h>

CDib::CDib()
{
	m_pInfo = NULL;
	m_pBits = NULL;
	m_hBitmap = NULL;
	m_bTransparent = true;
	m_nTransColor = -1;
}

CDib::~CDib()
{
	if (m_pInfo)
		free(m_pInfo);
	if (m_hBitmap)
		::DeleteObject(m_hBitmap);
	if (m_pBits)
		free(m_pBits);

	m_hBitmap = NULL;
	m_pInfo = NULL;
	m_pBits = NULL;
}

void CDib::SetTransparent(bool bTransparent)
{
	if (!bTransparent)
	{
		m_nTransColor = -1;
		m_bTransparent = false;
		return;
	}

	m_bTransparent = true;
	if (this->GetBPP() == 8)
	{
		BYTE* pPixel = this->GetPixelAddress(0, 0);
		if (pPixel)
			m_nTransColor = *pPixel;
	}
	else if (this->GetBPP() == 24)
	{
		BYTE* pPixel = this->GetPixelAddress(0, 0);
		if (pPixel)
			m_nTransColor = *(DWORD*)pPixel & 0xFFFFFF;
	}
}

bool CDib::Load(const char* pszFile, bool bTransparent)
{
	bool bRet = false;
	IPicture* pPicture = NULL;

	LPWSTR pwszFile = NULL;
	if (pszFile)
	{
		int nChars = lstrlenA(pszFile) + 1;
		pwszFile = (LPWSTR)_alloca(nChars * 2);
		pwszFile[0] = 0;
		::MultiByteToWideChar(CP_ACP, 0, pszFile, -1, pwszFile, nChars);
	}

	if (FAILED(::OleLoadPicturePath(pwszFile, NULL, 0, 0, IID_IPicture, (LPVOID*)&pPicture)) || !pPicture)
		return false;

	OLE_HANDLE hHandle = 0;
	if (SUCCEEDED(pPicture->get_Handle(&hHandle)) && hHandle)
	{
		BITMAP bm;
		::GetObject((HGDIOBJ)(UINT_PTR)hHandle, sizeof(BITMAP), &bm);
		if (this->Create(bm.bmWidth, bm.bmHeight, 24))
		{
			BITMAPINFOHEADER* pHeader = &m_pInfo->bmiHeader;
			pHeader->biSize = sizeof(BITMAPINFOHEADER);
			pHeader->biWidth = bm.bmWidth;
			pHeader->biHeight = bm.bmHeight;
			pHeader->biPlanes = 1;
			pHeader->biBitCount = 24;
			pHeader->biCompression = BI_RGB;
			pHeader->biSizeImage = ((DWORD)((bm.bmWidth * 3) * 8 + 31) >> 5 << 2) * bm.bmHeight;
			pHeader->biXPelsPerMeter = 0;
			pHeader->biYPelsPerMeter = 0;
			pHeader->biClrUsed = 0;
			pHeader->biClrImportant = 0;

			BYTE* pBits = m_pBits;
			HDC hDC = ::CreateCompatibleDC(NULL);
			::GetDIBits(hDC, (HBITMAP)(UINT_PTR)hHandle, 0, bm.bmHeight, pBits, m_pInfo, DIB_RGB_COLORS);
			pHeader->biClrUsed = 0;
			::DeleteDC(hDC);

			this->SetTransparent(bTransparent);
			bRet = true;
		}
	}
	else
		bRet = false;

	pPicture->Release();
	return bRet;
}

bool CDib::Create(int nWidth, int nHeight, WORD wBpp)
{
	if (m_pInfo)
		free(m_pInfo);
	if (m_hBitmap)
		::DeleteObject(m_hBitmap);
	else if (m_pBits)
		free(m_pBits);

	int nLineWidth = 0;
	if (wBpp == 8)
	{
		m_pInfo = (BITMAPINFO*)malloc(sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD));
		nLineWidth = (nWidth + 3) & ~3;
	}
	else
	{
		m_pInfo = (BITMAPINFO*)malloc(sizeof(BITMAPINFO));
		nLineWidth = ((wBpp * nWidth + 31) & ~31) / 8;
	}
	int nSize = nLineWidth * nHeight;

	if (!m_pInfo)
		return false;

	m_pBits = (BYTE*)malloc(nSize);
	if (!m_pBits)
	{
		free(m_pInfo);
		m_pInfo = NULL;
		return false;
	}

	BITMAPINFOHEADER* pHeader = &m_pInfo->bmiHeader;
	pHeader->biSize = sizeof(BITMAPINFOHEADER);
	pHeader->biWidth = nWidth;
	pHeader->biHeight = nHeight;
	pHeader->biPlanes = 1;
	pHeader->biBitCount = wBpp;
	pHeader->biCompression = 0;
	pHeader->biSizeImage = 0;
	pHeader->biXPelsPerMeter = 0;
	pHeader->biYPelsPerMeter = 0;
	pHeader->biClrUsed = 0;
	pHeader->biClrImportant = 0;

	if (wBpp == 8)
	{
		RGBQUAD* pPalette = this->GetPalette();
		for (int i = 0; i < 256; i++)
		{
			pPalette[i].rgbRed = (BYTE)i;
			pPalette[i].rgbGreen = (BYTE)i;
			pPalette[i].rgbBlue = (BYTE)i;
			pPalette[i].rgbReserved = 0;
		}
	}

	memset(m_pBits, 0xFF, nSize);
	return true;
}

bool CDib::Clone(CDib* pSrc)
{
	if (!pSrc)
		return false;

	if (!this->Create(pSrc->GetWidth(), pSrc->GetHeight(), pSrc->GetBPP()))
		return false;

	m_nTransColor = pSrc->m_nTransColor;
	memcpy(m_pBits, pSrc->GetBits(), this->GetImageSize());
	return true;
}

DWORD CDib::GetImageSize()
{
	if (!m_pInfo)
		return 0;

	int nSize = 0;
	int nWidth = this->GetWidth();
	int nHeight = this->GetHeight();
	WORD wBpp = (WORD)this->GetBPP();
	if (wBpp == 8)
		nSize = ((nWidth + 3) & ~3) * nHeight;
	else if (wBpp == 24)
		nSize = ((nWidth * 24 + 31) & ~31) / 8 * nHeight;

	return nSize;
}

HBITMAP CDib::MakeBitmap(HDC hdc)
{
	if (!m_pBits || !m_pInfo)
		return NULL;

	if (!hdc)
	{
		HDC hMemDC = ::CreateCompatibleDC(hdc);
		void* pBits = NULL;
		HBITMAP hBitmap = ::CreateDIBSection(hMemDC, m_pInfo, DIB_RGB_COLORS, &pBits, NULL, 0);
		if (pBits)
			memcpy(pBits, this->GetBits(), this->GetImageSize());
		::DeleteDC(hMemDC);
		return hBitmap;
	}

	return ::CreateDIBitmap(hdc, &m_pInfo->bmiHeader, CBM_INIT, this->GetBits(), m_pInfo, DIB_RGB_COLORS);
}

BYTE* CDib::GetBits()
{
	return m_pBits;
}

RGBQUAD* CDib::GetPalette()
{
	return (RGBQUAD*)((BYTE*)m_pInfo + sizeof(BITMAPINFOHEADER));
}

int CDib::GetWidth()
{
	return m_pInfo->bmiHeader.biWidth;
}

int CDib::GetHeight()
{
	return m_pInfo->bmiHeader.biHeight;
}

int CDib::GetBPP()
{
	if (!m_pInfo)
		return -1;
	return m_pInfo->bmiHeader.biBitCount;
}

BITMAPINFO* CDib::GetInfo()
{
	return m_pInfo;
}

BYTE* CDib::GetPixelAddress(int x, int y)
{
	if (!m_pInfo || (m_pInfo->bmiHeader.biBitCount != 8 && m_pInfo->bmiHeader.biBitCount != 24))
		return NULL;

	if (x >= this->GetWidth() || y >= this->GetHeight())
		return NULL;

	if (m_pInfo->bmiHeader.biBitCount != 8)
		x *= 3;

	return m_pBits + (this->GetHeight() - y - 1) * this->GetLineWidth() + x;
}

int CDib::GetLineWidth()
{
	if (!m_pInfo)
		return -1;
	return ((m_pInfo->bmiHeader.biBitCount * m_pInfo->bmiHeader.biWidth + 31) & ~31) / 8;
}

void CDib::Blt(CDib* pDst, int xDst, int yDst, int nWidth, int nHeight, int xSrc, int ySrc, DWORD dwTransColor)
{
	if (!pDst || !m_pInfo)
		return;
	if (m_pInfo->bmiHeader.biBitCount != 8 && m_pInfo->bmiHeader.biBitCount != 24)
		return;
	if (xDst < 0 || yDst < 0 || xSrc < 0 || ySrc < 0)
		return;
	if (nWidth == 0 || nHeight == 0)
		return;

	if (xDst + nWidth > pDst->GetWidth())
		nWidth = pDst->GetWidth() - xDst;
	if (yDst + nHeight > pDst->GetHeight())
		nHeight = pDst->GetHeight() - yDst;
	if (xSrc + nWidth > this->GetWidth())
		nWidth = this->GetWidth() - xSrc;
	if (ySrc + nHeight > this->GetHeight())
		nHeight = this->GetHeight() - ySrc;
	if (nWidth <= 0 || nHeight <= 0)
		return;

	BYTE* pDstLine = pDst->GetPixelAddress(xDst, yDst);
	if (!pDstLine)
		return;
	BYTE* pSrcLine = this->GetPixelAddress(xSrc, ySrc);
	if (!pSrcLine)
		return;

	RGBQUAD* pPalette = this->GetPalette();
	int nSrcLineWidth = this->GetLineWidth();
	int nDstLineWidth = pDst->GetLineWidth();

	if (dwTransColor == (DWORD)-1)
	{
		if (pDst->GetBPP() == this->GetBPP())
		{
			int nBytes = this->GetBPP() * nWidth / 8;
			for (int i = 0; i < nHeight; i++)
			{
				memcpy(pDstLine, pSrcLine, nBytes);
				pSrcLine -= nSrcLineWidth;
				pDstLine -= nDstLineWidth;
			}
		}
		else if (this->GetBPP() == 8 && pDst->GetBPP() == 24)
		{
			for (int i = 0; i < nHeight; i++)
			{
				BYTE* pDstPixel = pDstLine;
				for (int x = 0; x < nWidth; x++)
				{
					RGBQUAD* pColor = &pPalette[pSrcLine[x]];
					*(WORD*)pDstPixel = *(WORD*)pColor;
					pDstPixel[2] = pColor->rgbRed;
					pDstPixel += 3;
				}
				pDstLine -= nDstLineWidth;
				pSrcLine -= nSrcLineWidth;
			}
		}
		return;
	}

	if (this->GetBPP() == 8 && pDst->GetBPP() == 8)
	{
		for (int i = 0; i < nHeight; i++)
		{
			for (int x = 0; x < nWidth; x++)
			{
				if (pSrcLine[x] != (BYTE)dwTransColor)
					pDstLine[x] = pSrcLine[x];
			}
			pSrcLine -= nSrcLineWidth;
			pDstLine -= nDstLineWidth;
		}
	}
	else if (this->GetBPP() == 24 && pDst->GetBPP() == 24)
	{
		BYTE byGreen = (BYTE)(dwTransColor >> 8);
		BYTE byRed = (BYTE)(dwTransColor >> 16);
		for (int i = 0; i < nHeight; i++)
		{
			BYTE* pSrcPixel = pSrcLine;
			BYTE* pDstPixel = pDstLine;
			for (int x = 0; x < nWidth; x++)
			{
				if (pSrcPixel[0] != (BYTE)dwTransColor || pSrcPixel[1] != byGreen || pSrcPixel[2] != byRed)
				{
					*(WORD*)pDstPixel = *(WORD*)pSrcPixel;
					pDstPixel[2] = pSrcPixel[2];
				}
				pSrcPixel += 3;
				pDstPixel += 3;
			}
			pDstLine -= nDstLineWidth;
			pSrcLine -= nSrcLineWidth;
		}
	}
	else if (this->GetBPP() == 8 && pDst->GetBPP() == 24)
	{
		for (int i = 0; i < nHeight; i++)
		{
			BYTE* pDstPixel = pDstLine;
			for (int x = 0; x < nWidth; x++)
			{
				BYTE byIndex = pSrcLine[x];
				if (byIndex != (BYTE)dwTransColor)
				{
					RGBQUAD* pColor = &pPalette[byIndex];
					*(WORD*)pDstPixel = *(WORD*)pColor;
					pDstPixel[2] = pColor->rgbRed;
				}
				pDstPixel += 3;
			}
			pSrcLine -= nSrcLineWidth;
			pDstLine -= nDstLineWidth;
		}
	}
}

void CDib::Paste(CDib* pDst, int x, int y)
{
	if (!pDst || !m_pBits || !m_pInfo)
		return;

	RECT rc;
	rc.left = x;
	rc.top = y;
	rc.right = this->GetWidth() + x;
	rc.bottom = this->GetHeight() + y;

	RECT rcDst;
	rcDst.left = 0;
	rcDst.top = 0;
	rcDst.right = pDst->GetWidth();
	rcDst.bottom = pDst->GetHeight();

	if (!::IntersectRect(&rc, &rcDst, &rc))
		return;

	this->Blt(pDst, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, rc.left - x, rc.top - y, m_nTransColor);
}

void CDib::Draw(HDC hdc, int x, int y)
{
	::StretchDIBits(hdc, x, y, this->GetWidth(), this->GetHeight(), 0, 0, this->GetWidth(), this->GetHeight(),
					this->GetBits(), this->GetInfo(), DIB_RGB_COLORS, SRCCOPY);
}

void CDib::Draw(HDC hdc, RECT* pRect)
{
	::StretchDIBits(hdc, pRect->left, pRect->top, pRect->right - pRect->left, pRect->bottom - pRect->top, 0, 0,
					this->GetWidth(), this->GetHeight(), this->GetBits(), this->GetInfo(), DIB_RGB_COLORS, SRCCOPY);
}
