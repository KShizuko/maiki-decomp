#include "c3_camera.h"
#include "c3_main.h"

C3_CORE_DLL_API
void Camera_Clear ( C3Camera *lpCamera )
{
	lpCamera->lpName = 0;
	lpCamera->lpFrom = 0;
	lpCamera->lpTo = 0;
	lpCamera->fNear = 10;
	lpCamera->fFar = 10000;
	lpCamera->fFov = D3DXToRadian ( 45 );

	lpCamera->dwFrameCount = 0;
	lpCamera->nFrame = 0;
}

C3_CORE_DLL_API
BOOL Camera_Load ( C3Camera **lpCamera,
				   char *lpName,
				   DWORD dwIndex )
{
	FILE *file = fopen ( lpName, "rb" );
	if ( !file )
		return false;

	char version[64];
	fread ( version, sizeof ( char ), 16, file );
	version[16] = '\0';
	if ( strcmp ( version, C3_VERSION ) != 0 )
	{
		MessageBox ( g_hWnd, "phy version error", "error", MB_OK );
		return false;
	}

	ChunkHeader chunk;
	DWORD add = 0;

	while ( 1 )
	{
		fread ( &chunk, sizeof ( ChunkHeader ), 1, file );
		if ( feof ( file ) )
		{
			fclose ( file );
			return false;
		}
		if ( chunk.byChunkID[0] == 'C' &&
			 chunk.byChunkID[1] == 'A' &&
			 chunk.byChunkID[2] == 'M' &&
			 chunk.byChunkID[3] == 'E' )
		{
			if ( add < dwIndex )
			{
				add++;
				fseek ( file, chunk.dwChunkSize, SEEK_CUR );
				continue;
			}

			*lpCamera = new C3Camera;
			Camera_Clear ( *lpCamera );

			DWORD temp;
			fread ( &temp, sizeof ( DWORD ), 1, file );
			( *lpCamera )->lpName = new char[temp + 1];
			fread ( ( *lpCamera )->lpName, 1, temp, file );
			( *lpCamera )->lpName[temp] = '\0';
			fseek ( file, sizeof ( float ), SEEK_CUR );
			fread ( &( *lpCamera )->dwFrameCount, sizeof ( DWORD ), 1, file );
			( *lpCamera )->lpFrom = new D3DXVECTOR3[( *lpCamera )->dwFrameCount];
			fread ( ( *lpCamera )->lpFrom,
					sizeof ( D3DXVECTOR3 ),
					( *lpCamera )->dwFrameCount,
					file );
			( *lpCamera )->lpTo = new D3DXVECTOR3[( *lpCamera )->dwFrameCount];
			fread ( ( *lpCamera )->lpTo,
					sizeof ( D3DXVECTOR3 ),
					( *lpCamera )->dwFrameCount,
					file );
			break;
		}
		else
			fseek ( file, chunk.dwChunkSize, SEEK_CUR );
	};
	fclose ( file );
	return true;
}
C3_CORE_DLL_API
void Camera_Unload ( C3Camera **lpCamera )
{
	SafeDeleteEx ( ( *lpCamera )->lpName );
	SafeDelete ( *lpCamera );
}
C3_CORE_DLL_API
BOOL Camera_BuildView ( C3Camera *lpCamera, BOOL bSet )
{
	D3DXVECTOR3	up ( 0.0f, 0.0f, -1.0f );
	D3DXMatrixLookAtLH ( &g_ViewMatrix,
						 &lpCamera->lpFrom[lpCamera->nFrame],
						 &lpCamera->lpTo[lpCamera->nFrame],
						 &up );
	D3DXMatrixInverse ( &g_InvViewMatrix, 0, &g_ViewMatrix );

	if ( bSet )
		g_D3DDevice->SetTransform ( D3DTS_VIEW, &g_ViewMatrix );
	return true;
}
C3_CORE_DLL_API
BOOL Camera_BuildProject ( C3Camera *lpCamera, BOOL bSet )
{
	if ( FAILED ( D3DXMatrixPerspectiveFovLH ( &g_ProjectMatrix,
											   lpCamera->fFov,
											   ( float )( ( float )g_DisplayMode.Width / ( float )g_DisplayMode.Height ),
											   lpCamera->fNear,
											   lpCamera->fFar ) ) )
		return false;
	
	if ( bSet )
	{
		if ( FAILED ( g_D3DDevice->SetTransform ( D3DTS_PROJECTION,
												  &g_ProjectMatrix ) ) )
			return false;
	}
	return true;
}
C3_CORE_DLL_API
BOOL Camera_BuildOrtho ( C3Camera *lpCamera,
						 float fWidth,
						 float fHeight,
						 BOOL bSet )
{
	if ( FAILED ( D3DXMatrixOrthoLH ( &g_ProjectMatrix,
									  fWidth,
									  fHeight,
									  lpCamera->fNear,
									  lpCamera->fFar ) ) )
		return false;
	
	if ( bSet )
	{
		if ( FAILED ( g_D3DDevice->SetTransform ( D3DTS_PROJECTION,
												  &g_ProjectMatrix ) ) )
			return false;
	}
	return true;
}
