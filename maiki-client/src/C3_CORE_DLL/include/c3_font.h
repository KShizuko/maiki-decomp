#ifndef _c3_font_h_
#define _c3_font_h_

#include "c3_main.h"
#include "c3_common.h"
#include <vector>

#define FONT_VERTEX ( D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1 )
struct FontVertex
{
	float x, y;
	float z;
	float rhw;
	DWORD color;
	float u, v;
};

struct	C3Char
{
	char					Char[2];
	short					nTexture;
	float					fLeft, fTop;
	float					fRight, fBottom;
};

C3_CORE_DLL_API
void Char_Clear ( C3Char *lpChar );

struct	C3Font
{
    DWORD		*lpBuffer;
	HDC			hDC;
	HFONT		font;
	HBITMAP		bitmap;
	char		szName[256];
	int			nSize;

	C3Char		*lpChar[256][256];
	std::vector<LPDIRECT3DTEXTURE9>	vecTexture;
	int			nTexX;
	int			nTexY;
};

C3_CORE_DLL_API
void Font_Clear ( C3Font *lpFont );

C3_CORE_DLL_API
BOOL Font_Create ( C3Font **lpFont, LPCSTR lpFontName, int nSize );

C3_CORE_DLL_API
void Font_Release ( C3Font **lpFont );

C3_CORE_DLL_API
void Font_Prepare ( void );

C3_CORE_DLL_API
BOOL Font_CheckPixel ( C3Font *lpFont, LPCSTR lpChar, DWORD dwCount );

C3_CORE_DLL_API
BOOL Font_Draw ( C3Font *lpFont,
				 float fX,
				 float fY,
				 D3DCOLOR color,
				 LPCSTR lpChar );

C3_CORE_DLL_API
void Font_DrawBegin ( void );
C3_CORE_DLL_API
bool Font_DrawEnd ( void );

C3_CORE_DLL_API
bool Font_SaveFontTexture ( void );

#endif
