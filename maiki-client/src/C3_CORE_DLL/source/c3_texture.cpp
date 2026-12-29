#pragma warning(disable:4786)
#include "c3_texture.h"
#include "c3_main.h"
#include "c3_datafile.h"

C3_CORE_DLL_API DWORD		g_dwTexCount = 0;
C3_CORE_DLL_API C3Texture	*g_lpTex[TEX_MAX];

static CRITICAL_SECTION		g_CriticalSection;
static struct CriticalSectionInit
{
	CriticalSectionInit ()	{ InitializeCriticalSection ( &g_CriticalSection ); }
	~CriticalSectionInit ()	{ DeleteCriticalSection ( &g_CriticalSection ); }
} g_CriticalSectionInit;

struct CTextureLock
{
	CRITICAL_SECTION*	m_pSection;
	CTextureLock ()		{ m_pSection = &g_CriticalSection; EnterCriticalSection ( m_pSection ); }
	~CTextureLock ()	{ LeaveCriticalSection ( m_pSection ); }
};

C3_CORE_DLL_API
void Texture_Clear ( C3Texture *lpTex )
{
	lpTex->nID = -1;
	lpTex->nDupCount = 0;
	lpTex->lpName = 0;
	lpTex->lpTex = 0;
	ZeroMemory ( &lpTex->Info, sizeof ( D3DXIMAGE_INFO ) );
}
C3_CORE_DLL_API
int Texture_Load ( C3Texture **lpTex,
				   const char *lpName,
				   DWORD dwMipLevels,
				   D3DPOOL pool,
				   BOOL bDuplicate,
				   D3DCOLOR colorkey,
				   DWORD dwFilter,
				   int nWidth,
				   int nHeight )
{
	CTextureLock lock;

	if ( bDuplicate )
	{
		DWORD add = 0;
		for ( int t = 0; t < TEX_MAX; t++ )
		{
			if ( add >= g_dwTexCount )
				break;
			if ( 0 != g_lpTex[t] )
			{
				if ( stricmp ( g_lpTex[t]->lpName, lpName ) == 0 )
				{
					g_lpTex[t]->nDupCount++;
					*lpTex = g_lpTex[t];

					return t;
				}
				add++;
			}
		}
	}
	
	*lpTex = new C3Texture;
	Texture_Clear ( *lpTex );
	DWORD dwSize = 0;
	void* pBuf = NULL;
	BOOL bUnpack = DataFile_UnpackSearch ( lpName );
	if ( !bUnpack )
	{
		if ( !DataFile_Load ( lpName, pBuf, dwSize ) )
		{
			return -1;
		}
	}

	if ( !bUnpack )
	{
		if ( FAILED ( D3DXCreateTextureFromFileInMemoryEx ( g_D3DDevice,
															pBuf,
															dwSize,
															nWidth,
															nHeight,
															dwMipLevels,
															0,
															D3DFMT_UNKNOWN,
															pool,
															dwFilter,
															dwFilter,
															colorkey,
															&( *lpTex )->Info,
															NULL,
															&( *lpTex )->lpTex ) ) )
		{
			DataFile_Free ( pBuf );
			return -1;
		}
		DataFile_Free ( pBuf );
		D3DSURFACE_DESC desc;
		( *lpTex )->lpTex->GetLevelDesc ( 0, &desc );
		( *lpTex )->Info.Format = desc.Format;

		( *lpTex )->lpName = new char[strlen ( lpName ) + 1];
		strcpy ( ( *lpTex )->lpName, lpName );

		( *lpTex )->nDupCount = 1;
		g_dwTexCount++;

		for ( int t = 0; t < TEX_MAX; t++ )
		{
			if ( g_lpTex[t] == 0 )
			{
				g_lpTex[t] = *lpTex;
				g_lpTex[t]->nID = t;
				return t;
			}
		}
	}
	else
	{
		if ( FAILED ( D3DXCreateTextureFromFileEx ( g_D3DDevice,
													lpName,
													nWidth,
													nHeight,
													dwMipLevels,
													0,
													D3DFMT_UNKNOWN,
													pool,
													dwFilter,
													dwFilter,
													colorkey,
													&( *lpTex )->Info,
													NULL,
													&( *lpTex )->lpTex ) ) )
		{
			return -1;
		}

		D3DSURFACE_DESC desc;
		( *lpTex )->lpTex->GetLevelDesc ( 0, &desc );
		( *lpTex )->Info.Format = desc.Format;

		( *lpTex )->lpName = new char[strlen ( lpName ) + 1];
		strcpy ( ( *lpTex )->lpName, lpName );

		( *lpTex )->nDupCount = 1;
		g_dwTexCount++;

		for ( int t = 0; t < TEX_MAX; t++ )
		{
			if ( g_lpTex[t] == 0 )
			{
				g_lpTex[t] = *lpTex;
				g_lpTex[t]->nID = t;
				return t;
			}
		}
	}
	return -1;
}

C3_CORE_DLL_API
void Texture_Unload ( C3Texture **lpTex )
{
	if ( --( *lpTex )->nDupCount <= 0 )
	{
		CTextureLock lock;

		g_lpTex[( *lpTex )->nID] = 0;

		SafeDeleteEx ( ( *lpTex )->lpName );
		SafeRelease ( ( *lpTex )->lpTex );
		SafeDelete ( *lpTex );

		g_dwTexCount--;

	}
}

C3_CORE_DLL_API
bool Texture_Reload ( C3Texture *lpTex, DWORD dwMipLevels, D3DPOOL pool, D3DCOLOR colorkey, DWORD dwFilter )
{
	CTextureLock lock;

	LPDIRECT3DTEXTURE9 lpNew = 0;
	if ( !DataFile_UnpackSearch ( lpTex->lpName ) )
	{
		void *pBuf = 0;
		DWORD dwSize = 0;
		if ( !DataFile_Load ( lpTex->lpName, pBuf, dwSize ) )
			return false;
		if ( FAILED ( D3DXCreateTextureFromFileInMemoryEx ( g_D3DDevice,
															pBuf,
															dwSize,
															D3DX_DEFAULT,
															D3DX_DEFAULT,
															dwMipLevels,
															0,
															D3DFMT_UNKNOWN,
															pool,
															dwFilter,
															dwFilter,
															colorkey,
															&lpTex->Info,
															NULL,
															&lpNew ) ) )
		{
			DataFile_Free ( pBuf );
			return false;
		}
		DataFile_Free ( pBuf );
	}
	else
	{
		if ( FAILED ( D3DXCreateTextureFromFileEx ( g_D3DDevice,
													lpTex->lpName,
													D3DX_DEFAULT,
													D3DX_DEFAULT,
													dwMipLevels,
													0,
													D3DFMT_UNKNOWN,
													pool,
													dwFilter,
													dwFilter,
													colorkey,
													&lpTex->Info,
													NULL,
													&lpNew ) ) )
			return false;
	}

	LPDIRECT3DTEXTURE9 lpOld = lpTex->lpTex;
	lpTex->lpTex = lpNew;
	if ( lpOld )
		lpOld->Release ();

	D3DSURFACE_DESC desc;
	lpTex->lpTex->GetLevelDesc ( 0, &desc );
	lpTex->Info.Format = desc.Format;
	return true;
}

C3_CORE_DLL_API
BOOL Texture_Update ( C3Texture *lpSrcTex, C3Texture *lpDestTex )
{
	if ( FAILED ( g_D3DDevice->UpdateTexture ( lpSrcTex->lpTex, lpDestTex->lpTex ) ) )
		return false;
	return true;
}
C3_CORE_DLL_API
BOOL Texture_Create ( C3Texture **lpTex,
					  DWORD dwWidth,
					  DWORD dwHeight,
					  DWORD dwMipLevels,
					  D3DFORMAT format,
					  D3DPOOL pool,
					  DWORD dwUsage,
					  BOOL bAdd )
{
	*lpTex = new C3Texture;
	Texture_Clear ( *lpTex );

	if ( FAILED ( D3DXCreateTexture ( g_D3DDevice,
									  dwWidth,
									  dwHeight,
									  dwMipLevels,
									  dwUsage,
									  format,
									  pool,
									  &( *lpTex )->lpTex ) ) )
		return false;

	( *lpTex )->Info.Width = dwWidth;
	( *lpTex )->Info.Height = dwHeight;
	( *lpTex )->Info.Format = format;

	if ( bAdd )
	{
		int t;
		for ( t = 0; t < TEX_MAX; t++ )
		{
			if ( g_lpTex[t] == 0 )
			{
				g_lpTex[t] = *lpTex;
				( *lpTex )->nID = t;
				break;
			}
		}
		if ( t == TEX_MAX )
			return false;
	}

	return true;
}

C3_CORE_DLL_API
bool Texture_ChangeSize ( C3Texture *lpTex, DWORD dwWidth, DWORD dwHeight )
{
	if ( !lpTex || !lpTex->lpTex )
		return false;

	D3DSURFACE_DESC desc;
	lpTex->lpTex->GetLevelDesc ( 0, &desc );

	LPDIRECT3DSURFACE9 lpSrc = 0;
	lpTex->lpTex->GetSurfaceLevel ( 0, &lpSrc );
	if ( !lpSrc )
		return false;

	LPDIRECT3DTEXTURE9 lpNew = 0;
	if ( FAILED ( D3DXCreateTexture ( g_D3DDevice,
									  dwWidth,
									  dwHeight,
									  8,
									  0,
									  desc.Format,
									  D3DPOOL_MANAGED,
									  &lpNew ) ) )
		return false;

	LPDIRECT3DSURFACE9 lpDest = 0;
	lpNew->GetSurfaceLevel ( 0, &lpDest );
	if ( !lpDest )
	{
		SafeRelease ( lpSrc );
		SafeRelease ( lpNew );
		return false;
	}

	HRESULT hr = D3DXLoadSurfaceFromSurface ( lpDest, NULL, NULL, lpSrc, NULL, NULL, D3DX_DEFAULT, 0 );
	SafeRelease ( lpSrc );
	SafeRelease ( lpDest );
	if ( FAILED ( hr ) )
	{
		SafeRelease ( lpNew );
		return true;
	}

	SafeRelease ( lpTex->lpTex );
	lpTex->lpTex = lpNew;
	lpTex->Info.Height = dwHeight;
	lpTex->Info.Width = dwWidth;
	return true;
}
