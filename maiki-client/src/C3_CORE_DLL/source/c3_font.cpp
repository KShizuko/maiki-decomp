#include "c3_font.h"

const int SIZE_FONTBASE = 16;

int GetFontsize(int nSize)
{
	if(nSize <= 16)
		return 16;
	if(nSize <= 32)
		return 32;
	if(nSize <= 64)
		return 64;
	return 128;
}

const int FONT_TEXTURE_SIZE = 512;

struct FontTexture
{
	LPDIRECT3DTEXTURE9		lpTex;
	std::vector<FontVertex>	vecVertex;
};
static std::vector<FontTexture>	g_vecFontTexture;
static bool						g_bFontBatch = false;

C3_CORE_DLL_API
void Char_Clear ( C3Char *lpChar )
{
	lpChar->Char[0] = '\0';
	lpChar->Char[1] = '\0';
}

C3_CORE_DLL_API
void Font_Clear ( C3Font *lpFont )
{
	lpFont->lpBuffer = 0;
	lpFont->hDC	= 0;
	lpFont->bitmap = 0;
	lpFont->font = 0;

	lpFont->nSize = 0;
	lpFont->nTexX = 0;
	lpFont->nTexY = 0;

	memset ( lpFont->lpChar, 0, sizeof ( C3Char* ) * 256 * 256 );
}

C3_CORE_DLL_API
BOOL Font_Create ( C3Font **lpFont, LPCSTR lpFontName, int nSize )
{
	HFONT font;
	font = ::CreateFont ( nSize,
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  0,
						  DEFAULT_CHARSET,
						  OUT_DEFAULT_PRECIS,
						  CLIP_DEFAULT_PRECIS,
						  ANTIALIASED_QUALITY,
						  FIXED_PITCH,
						  lpFontName );

	if ( !font )
		return false;

	*lpFont = new (std::nothrow) C3Font;
	if (!(*lpFont))
		return false;

	Font_Clear ( *lpFont );

    BITMAPINFO bi;
    ZeroMemory ( &bi.bmiHeader, sizeof ( BITMAPINFOHEADER ) );
    bi.bmiHeader.biSize		= sizeof ( BITMAPINFOHEADER );
    bi.bmiHeader.biWidth	= GetFontsize(nSize);
    bi.bmiHeader.biHeight	= -GetFontsize(nSize);
    bi.bmiHeader.biPlanes	= 1;
    bi.bmiHeader.biCompression = BI_RGB;
    bi.bmiHeader.biBitCount = 32;

    ( *lpFont )->hDC = CreateCompatibleDC ( NULL );
    ( *lpFont )->bitmap = CreateDIBSection ( ( *lpFont )->hDC,
											 &bi,
											 DIB_RGB_COLORS,
											 ( void** )&( *lpFont )->lpBuffer,
											 0,
											 0 );
	( *lpFont )->font = font;
    SetMapMode ( ( *lpFont )->hDC, MM_TEXT );

    SelectObject ( ( *lpFont )->hDC, ( *lpFont )->bitmap );
    SelectObject ( ( *lpFont )->hDC, font );

    SetTextColor ( ( *lpFont )->hDC, RGB ( 0, 255, 255 ) );
    SetBkColor ( ( *lpFont )->hDC, 0x00000000 );
    SetTextAlign ( ( *lpFont )->hDC, TA_TOP );

	( *lpFont )->nSize = nSize;
	strcpy(( *lpFont )->szName, lpFontName);

	return true;
}

C3_CORE_DLL_API
void Font_Release ( C3Font **lpFont )
{
	if (!lpFont || !(*lpFont))
		return;

	if ((*lpFont)->bitmap)
		::DeleteObject((*lpFont)->bitmap);
	if ((*lpFont)->font)
		::DeleteObject((*lpFont)->font);
	if ((*lpFont)->hDC)
		::DeleteDC((*lpFont)->hDC);

	for (int j=0; j<256; j++)
	{
		for (int i=0; i<256; i++)
		{
			SafeDelete((*lpFont)->lpChar[i][j]);
		}
	}

	for (size_t t=0; t<(*lpFont)->vecTexture.size(); t++)
	{
		if ((*lpFont)->vecTexture[t])
			(*lpFont)->vecTexture[t]->Release();
	}

	SafeDelete(*lpFont);
}

C3_CORE_DLL_API
void Font_Prepare ( void )
{
	SetRenderState ( D3DRS_ALPHABLENDENABLE, true );
	SetRenderState ( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
	SetRenderState ( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
	SetRenderState ( D3DRS_ZENABLE, false );
	SetRenderState ( D3DRS_ZWRITEENABLE, false );
	SetRenderState ( D3DRS_SHADEMODE, D3DSHADE_FLAT );
	SetRenderState ( D3DRS_FILLMODE, D3DFILL_SOLID );
	SetRenderState ( D3DRS_CULLMODE, D3DCULL_NONE );
	SetRenderState ( D3DRS_DITHERENABLE, false );
	SetRenderState ( D3DRS_LIGHTING, false );
	SetRenderState ( D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1 );
	SetRenderState ( D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1 );

	SetTextureStageState ( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_MODULATE );

	SetTextureStageState ( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE );

	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_POINT );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_POINT );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MIPFILTER, D3DTEXF_POINT );

	SetTextureStageState ( 1, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_COLORARG2, D3DTA_CURRENT );
	SetTextureStageState ( 1, D3DTSS_COLOROP, D3DTOP_DISABLE );

	SetTextureStageState ( 1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 1, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 1, D3DTSS_ALPHAOP, D3DTOP_DISABLE );

	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MINFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MAGFILTER, D3DTEXF_NONE );
	g_D3DDevice->SetSamplerState ( 1, D3DSAMP_MIPFILTER, D3DTEXF_NONE );
}

C3_CORE_DLL_API
BOOL Font_CheckPixel ( C3Font *lpFont, LPCSTR lpChar, DWORD dwCount )
{
	int nFontSize = GetFontsize ( lpFont->nSize );
	ZeroMemory ( lpFont->lpBuffer, nFontSize * nFontSize * sizeof ( DWORD ) );

	BOOL bDBCS = IsDBCSLeadByte ( lpChar[0] );
	if ( !bDBCS )
		TextOut ( lpFont->hDC, 0, 0, lpChar, 1 );
	else
		TextOut ( lpFont->hDC, 0, 0, lpChar, 2 );

	DWORD dwPixels = 0;
	int nWidth = bDBCS ? nFontSize : nFontSize / 2;

	for ( int y = 0; y < nFontSize; y++ )
	{
		for ( int x = 0; x < nWidth; x++ )
		{
			if ( ( ( lpFont->lpBuffer[y * nFontSize + x] >> 4 ) & 0xf ) > 0 )
			{
				dwPixels++;
				if ( dwPixels >= dwCount )
					return true;
			}
		}
	}
	return dwPixels > dwCount;
}

static void Font_AddTexture ( LPDIRECT3DTEXTURE9 lpTex )
{
	FontTexture tex;
	tex.lpTex = lpTex;
	g_vecFontTexture.push_back ( tex );

	char szMsg[64];
	sprintf ( szMsg, "%d Font Texture Used!", g_vecFontTexture.size () );
	OutputDebugString ( szMsg );
}

static int Font_FindTexture ( LPDIRECT3DTEXTURE9 lpTex )
{
	for ( size_t t = 0; t < g_vecFontTexture.size (); t++ )
	{
		if ( g_vecFontTexture[t].lpTex == lpTex )
			return t;
	}
	return 0;
}

static LPDIRECT3DTEXTURE9 Font_CreateTexture ( void )
{
	LPDIRECT3DTEXTURE9 lpTex = 0;
	D3DXCreateTexture ( g_D3DDevice,
						FONT_TEXTURE_SIZE,
						FONT_TEXTURE_SIZE,
						1,
						0,
						D3DFMT_A4R4G4B4,
						D3DPOOL_MANAGED,
						&lpTex );
	Font_AddTexture ( lpTex );
	return lpTex;
}

C3_CORE_DLL_API
bool Font_SaveFontTexture ( void )
{
	if ( g_vecFontTexture.size () == 0 )
		return false;

	char szFile[MAX_PATH];
	for ( size_t t = 0; t < g_vecFontTexture.size (); t++ )
	{
		sprintf ( szFile, "C:\\FontTexture%d.bmp", t + 1 );
		D3DXSaveTextureToFile ( szFile, D3DXIFF_BMP, g_vecFontTexture[t].lpTex, NULL );
	}
	return true;
}

static C3Char *Font_AddChar ( C3Font *lpFont, LPCSTR lpChar, BOOL bDBCS )
{
	C3Char *lpNew = new C3Char;
	int nFontSize = GetFontsize ( lpFont->nSize );

	memset ( lpFont->lpBuffer, 0L, 4*nFontSize*nFontSize );

	if ( !bDBCS )
		TextOut ( lpFont->hDC, 0, 0, lpChar, 1 );
	else
		TextOut ( lpFont->hDC, 0, 0, lpChar, 2 );

	if ( lpFont->vecTexture.size () == 0 )
		lpFont->vecTexture.push_back ( Font_CreateTexture () );

	int nWidth = bDBCS ? lpFont->nSize : lpFont->nSize / 2 + 2;

	if ( lpFont->nTexX + nWidth >= FONT_TEXTURE_SIZE )
	{
		lpFont->nTexX = 0;
		lpFont->nTexY += nFontSize + 2;
		if ( lpFont->nTexY + nFontSize >= FONT_TEXTURE_SIZE )
		{
			lpFont->vecTexture.push_back ( Font_CreateTexture () );
			lpFont->nTexY = 0;
		}
	}

	LPDIRECT3DTEXTURE9 lpTex = lpFont->vecTexture.back ();
	RECT rect;
	rect.left = lpFont->nTexX;
	rect.top = lpFont->nTexY;
	rect.right = lpFont->nTexX + nWidth;
	rect.bottom = lpFont->nTexY + nFontSize;

	D3DSURFACE_DESC desc;
	lpTex->GetLevelDesc ( 0, &desc );

	D3DLOCKED_RECT lock;
	if ( SUCCEEDED ( lpTex->LockRect ( 0, &lock, &rect, 0 ) ) )
	{
		BYTE *pDstRow = ( BYTE* )lock.pBits;
		for ( int y = 0; y < nFontSize; y++ )
		{
			for ( int x = 0; x < nWidth; x++ )
			{
				BYTE alpha = ( BYTE )( ( lpFont->lpBuffer[y * nFontSize + x] >> 4 ) & 0x0f );
				if ( desc.Format == D3DFMT_A8R8G8B8 )
				{
					pDstRow[x * 4 + 2] = 0xff;
					pDstRow[x * 4 + 1] = 0xff;
					pDstRow[x * 4 + 0] = 0xff;
					pDstRow[x * 4 + 3] = alpha ? 0xff : 0x00;
				}
				else if ( desc.Format == D3DFMT_A4R4G4B4 )
				{
					pDstRow[x * 2 + 1] = alpha ? 0xff : 0x00;
					pDstRow[x * 2 + 0] = alpha ? 0xff : 0x00;
				}
				else if ( desc.Format == D3DFMT_A1R5G5B5 ||
						  desc.Format == D3DFMT_A8R3G3B2 ||
						  desc.Format == D3DFMT_X1R5G5B5 ||
						  desc.Format == D3DFMT_X4R4G4B4 )
				{
					pDstRow[x * 2 + 1] = alpha ? 0xff : 0x00;
					pDstRow[x * 2 + 0] = alpha ? 0xff : 0x00;
				}
			}
			pDstRow += lock.Pitch;
		}
		lpTex->UnlockRect ( 0 );
	}

	lpNew->nTexture = ( short )Font_FindTexture ( lpTex );
	lpNew->fLeft = ( float )lpFont->nTexX / ( float )FONT_TEXTURE_SIZE;
	lpNew->fTop = ( float )lpFont->nTexY / ( float )FONT_TEXTURE_SIZE;
	lpNew->fRight = ( float )( lpFont->nTexX + nWidth ) / ( float )FONT_TEXTURE_SIZE;
	lpNew->fBottom = ( float )( lpFont->nTexY + nFontSize ) / ( float )FONT_TEXTURE_SIZE;

	lpFont->nTexX += nWidth + 2;
	return lpNew;
}

C3_CORE_DLL_API
BOOL Font_Draw ( C3Font *lpFont,
				 float fX,
				 float fY,
				 D3DCOLOR color,
				 LPCSTR lpChar )
{
	BOOL bDBCS = IsDBCSLeadByte ( lpChar[0] );

	C3Char **lpSlot = bDBCS ?
					  &lpFont->lpChar[( BYTE )lpChar[0]][( BYTE )lpChar[1]] :
					  &lpFont->lpChar[0][( BYTE )lpChar[0]];

	if ( !*lpSlot )
	{
		*lpSlot = Font_AddChar ( lpFont, lpChar, bDBCS );
		if ( !*lpSlot )
			return false;
	}

	int nFontSize = GetFontsize ( lpFont->nSize );
	int nWidth = bDBCS ? lpFont->nSize : lpFont->nSize / 2 + 2;

	static FontVertex vec[6];

	vec[0].x = fX - 0.5f;
	vec[0].y = fY - 0.5f;
	vec[0].z = 0;
	vec[0].rhw = 1.0f;
	vec[0].color = color;
	vec[0].u = ( *lpSlot )->fLeft;
	vec[0].v = ( *lpSlot )->fTop;

	vec[1].x = fX - 0.5f;
	vec[1].y = ( float )nFontSize + fY - 0.5f;
	vec[1].z = 0;
	vec[1].rhw = 1.0f;
	vec[1].color = color;
	vec[1].u = ( *lpSlot )->fLeft;
	vec[1].v = ( *lpSlot )->fBottom;

	vec[2].x = ( float )nWidth + fX - 0.5f;
	vec[2].y = fY - 0.5f;
	vec[2].z = 0;
	vec[2].rhw = 1.0f;
	vec[2].color = color;
	vec[2].u = ( *lpSlot )->fRight;
	vec[2].v = ( *lpSlot )->fTop;

	vec[3].x = ( float )nWidth + fX - 0.5f;
	vec[3].y = ( float )nFontSize + fY - 0.5f;
	vec[3].z = 0;
	vec[3].rhw = 1.0f;
	vec[3].color = color;
	vec[3].u = ( *lpSlot )->fRight;
	vec[3].v = ( *lpSlot )->fBottom;

	vec[4] = vec[1];
	vec[5] = vec[2];

	if ( g_bFontBatch )
	{
		std::vector<FontVertex> &vecVertex = g_vecFontTexture[( *lpSlot )->nTexture].vecVertex;
		vecVertex.insert ( vecVertex.end (), vec, vec + 6 );
		return true;
	}

	g_D3DDevice->SetTexture ( 0, g_vecFontTexture[( *lpSlot )->nTexture].lpTex );

	if ( FAILED ( g_D3DDevice->SetFVF ( FONT_VERTEX ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->DrawPrimitiveUP ( D3DPT_TRIANGLELIST,
											     2,
											     vec,
											     sizeof ( FontVertex ) ) ) )
		return false;

	g_dwTriTotal += 2;
	return true;
}

C3_CORE_DLL_API
void Font_DrawBegin ( void )
{
	if ( !g_bFontBatch )
		g_bFontBatch = true;
}

C3_CORE_DLL_API
bool Font_DrawEnd ( void )
{
	if ( !g_bFontBatch )
		return false;

	g_bFontBatch = false;
	if ( FAILED ( g_D3DDevice->SetFVF ( FONT_VERTEX ) ) )
		return false;

	for ( size_t t = 0; t < g_vecFontTexture.size (); t++ )
	{
		FontTexture &tex = g_vecFontTexture[t];
		if ( tex.vecVertex.size () == 0 )
			continue;

		g_D3DDevice->SetTexture ( 0, tex.lpTex );
		DWORD dwTri = tex.vecVertex.size () / 3;
		g_D3DDevice->DrawPrimitiveUP ( D3DPT_TRIANGLELIST,
									   dwTri,
									   &tex.vecVertex[0],
									   sizeof ( FontVertex ) );
		g_dwTriTotal += dwTri;
		tex.vecVertex.clear ();
	}
	return true;
}
