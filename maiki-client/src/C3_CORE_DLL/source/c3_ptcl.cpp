#include "c3_ptcl.h"
#include "c3_datafile.h"
#include "TqPackage.h"

C3_CORE_DLL_API int g_nPtclCount = 0;

C3_CORE_DLL_API
void Ptcl_Clear ( C3Ptcl *lpPtcl )
{
	lpPtcl->lpName = 0;
	lpPtcl->lpVB = 0;
	lpPtcl->lpIB = 0;
	lpPtcl->nTex = -1;
	lpPtcl->lpTexName = 0;
	lpPtcl->dwCount = 0;
	lpPtcl->dwRow = 1;

	lpPtcl->lpPtcl = 0;
	lpPtcl->nFrame = 0;
	lpPtcl->dwFrames = 0;

	D3DXMatrixIdentity ( &lpPtcl->matrix );
}

C3_CORE_DLL_API
BOOL Ptcl_Load ( C3Ptcl **lpPtcl,
				 void *file,
				 BOOL bTex )
{
	*lpPtcl = new C3Ptcl;
	Ptcl_Clear ( *lpPtcl );

	DWORD temp;
	TQFRead ( &temp, sizeof ( unsigned long ), 1, file );
	( *lpPtcl )->lpName = new char[temp + 1];
	TQFRead ( ( *lpPtcl )->lpName, 1, temp, file );
	( *lpPtcl )->lpName[temp] = '\0';

	TQFRead ( &temp, sizeof ( DWORD ), 1, file );
	( *lpPtcl )->lpTexName = new char[temp + 1];
	TQFRead ( ( *lpPtcl )->lpTexName, 1, temp, file );
	( *lpPtcl )->lpTexName[temp] = '\0';
	if ( bTex )
	{
		C3Texture *tex;
		( *lpPtcl )->nTex = Texture_Load ( &tex, ( *lpPtcl )->lpTexName, 1 );
	}

	TQFRead ( &( *lpPtcl )->dwRow, sizeof ( DWORD ), 1, file );

	TQFRead ( &( *lpPtcl )->dwCount, sizeof ( DWORD ) , 1, file );
	( *lpPtcl )->lpVB = new PtclVertex[( *lpPtcl )->dwCount * 4];
	( *lpPtcl )->lpIB = new WORD[( *lpPtcl )->dwCount * 6];

	TQFRead ( &( *lpPtcl )->dwFrames, sizeof ( DWORD ), 1, file );
	( *lpPtcl )->lpPtcl = new PtclFrame[( *lpPtcl )->dwFrames];

	for ( DWORD n = 0; n < ( *lpPtcl )->dwFrames; n++ )
	{
		TQFRead ( &( *lpPtcl )->lpPtcl[n].dwCount, sizeof ( DWORD ), 1, file );

		if ( ( *lpPtcl )->lpPtcl[n].dwCount > 0 )
		{
			( *lpPtcl )->lpPtcl[n].lpPos = new D3DXVECTOR3[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpPos,
					sizeof ( D3DXVECTOR3 ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			( *lpPtcl )->lpPtcl[n].lpAge = new float[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpAge,
					sizeof ( float ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			( *lpPtcl )->lpPtcl[n].lpSize = new float[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpSize,
					sizeof ( float ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			TQFRead ( &( *lpPtcl )->lpPtcl[n].matrix,
					sizeof ( D3DXMATRIX ),
					1,
					file );
		}
		else
		{
			( *lpPtcl )->lpPtcl[n].lpPos = NULL;
			( *lpPtcl )->lpPtcl[n].lpAge = NULL;
			( *lpPtcl )->lpPtcl[n].lpSize = NULL;
		}
	}
	g_nPtclCount++;
	return true;
}
C3_CORE_DLL_API
BOOL Ptcl_Save ( char *lpName, C3Ptcl *lpPtcl, BOOL bNew )
{
	return false;
}
C3_CORE_DLL_API
void Ptcl_Unload ( C3Ptcl **lpPtcl )
{
	int nDel = 0;
	if(( *lpPtcl ))
	{
		int nAmount = ( *lpPtcl )->dwFrames;
		for(int i = 0; i < nAmount; i ++)
		{
			PtclFrame* pFrame = ( *lpPtcl )->lpPtcl + i;
			SafeDeleteEx(pFrame->lpAge);
			SafeDeleteEx(pFrame->lpPos);
			SafeDeleteEx(pFrame->lpSize);
		}
	}
	SafeDeleteEx ( ( *lpPtcl )->lpName );
	SafeDeleteEx ( ( *lpPtcl )->lpVB );
	SafeDeleteEx ( ( *lpPtcl )->lpIB );
	SafeDeleteEx ( ( *lpPtcl )->lpTexName );

	( *lpPtcl )->nTex	=-1;
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpPos);
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpAge);
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpSize);
	
	SafeDeleteEx(( *lpPtcl )->lpPtcl);

	SafeDelete ( *lpPtcl );

	g_nPtclCount--;
}

C3_CORE_DLL_API
void Ptcl_Prepare ( void )
{
	g_D3DDevice->SetSoftwareVertexProcessing ( true );

	SetRenderState ( D3DRS_ZENABLE, true );
	SetRenderState ( D3DRS_ZWRITEENABLE, false );
	SetRenderState ( D3DRS_SHADEMODE, D3DSHADE_GOURAUD );
	SetRenderState ( D3DRS_DITHERENABLE, false );
	SetRenderState ( D3DRS_CULLMODE, D3DCULL_NONE );
	SetRenderState ( D3DRS_LIGHTING, false );
	SetRenderState ( D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR1 );
	SetRenderState ( D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR1 );

	SetTextureStageState ( 0, D3DTSS_COLORARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_COLOROP, D3DTOP_MODULATE );

	SetTextureStageState ( 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE );
	SetTextureStageState ( 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE );
	SetTextureStageState ( 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE );

	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR );
	g_D3DDevice->SetSamplerState ( 0, D3DSAMP_MIPFILTER, D3DTEXF_NONE );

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
BOOL Ptcl_Draw ( C3Ptcl *lpPtcl, DWORD nAsb, DWORD nAdb )
{
	PtclVertex *vertex;
	PtclFrame *frame = &lpPtcl->lpPtcl[lpPtcl->nFrame];

	if ( frame->dwCount == 0 )
		return true;

	if ( lpPtcl->nTex < 0 )
		return true;

	DWORD segcount = lpPtcl->dwRow * lpPtcl->dwRow;
	float segsize = 1.0f / lpPtcl->dwRow;

	D3DXMATRIX inv = frame->matrix;
	D3DXMatrixMultiply ( &inv, &inv, &lpPtcl->matrix );
	D3DXMatrixMultiply ( &inv, &inv, &g_ViewMatrix );

	for ( DWORD n = 0; n < frame->dwCount; n++ )
	{
		DWORD index = ( DWORD )( frame->lpAge[n] * segcount );

		float u = index % lpPtcl->dwRow * segsize;
		float v = index / lpPtcl->dwRow * segsize;

		D3DXVECTOR3 vec = frame->lpPos[n];
		D3DXVec3TransformCoord ( &vec, &vec, &inv );

		vertex = &lpPtcl->lpVB[n * 4];

		vertex->x = vec.x - frame->lpSize[n];
		vertex->y = vec.y - frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u;
		vertex->v = v + segsize;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 1];

		vertex->x = vec.x + frame->lpSize[n];
		vertex->y = vec.y - frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u + segsize;
		vertex->v = v + segsize;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 2];

		vertex->x = vec.x - frame->lpSize[n];
		vertex->y = vec.y + frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u;
		vertex->v = v;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 3];

		vertex->x = vec.x + frame->lpSize[n];
		vertex->y = vec.y + frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u + segsize;
		vertex->v = v;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		lpPtcl->lpIB[n * 6] = ( WORD )( n * 4 );
		lpPtcl->lpIB[n * 6 + 1] = ( WORD )( n * 4 + 1 );
		lpPtcl->lpIB[n * 6 + 2] = ( WORD )( n * 4 + 2 );
		lpPtcl->lpIB[n * 6 + 3] = ( WORD )( n * 4 + 2 );
		lpPtcl->lpIB[n * 6 + 4] = ( WORD )( n * 4 + 1 );
		lpPtcl->lpIB[n * 6 + 5] = ( WORD )( n * 4 + 3 );
	}

	{
		SetRenderState ( D3DRS_ALPHABLENDENABLE, true );
		SetRenderState ( D3DRS_SRCBLEND, nAsb);
		SetRenderState ( D3DRS_DESTBLEND, nAdb);

        SetRenderState ( D3DRS_ALPHATESTENABLE, true );
        SetRenderState ( D3DRS_ALPHAREF, 0x08 );
        SetRenderState ( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );
	}
	if ( FAILED ( g_D3DDevice->SetTexture ( 0, g_lpTex[lpPtcl->nTex]->lpTex ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->SetTransform ( D3DTS_WORLD, &g_InvViewMatrix ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->SetFVF ( PTCL_VERTEX ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->DrawIndexedPrimitiveUP ( D3DPT_TRIANGLELIST,
														0,
														frame->dwCount * 4,
														frame->dwCount * 2,
														lpPtcl->lpIB,
														D3DFMT_INDEX16,
														lpPtcl->lpVB,
														sizeof ( PtclVertex ) ) ) )
		return false;
	return true;
}
C3_CORE_DLL_API
void Ptcl_NextFrame ( C3Ptcl *lpPtcl, int nStep )
{
	lpPtcl->nFrame = ( lpPtcl->nFrame + nStep ) % lpPtcl->dwFrames;
}
C3_CORE_DLL_API
void Ptcl_SetFrame ( C3Ptcl *lpPtcl, DWORD dwFrame )
{
	lpPtcl->nFrame = dwFrame % lpPtcl->dwFrames;
}
C3_CORE_DLL_API
void Ptcl_Muliply ( C3Ptcl *lpPtcl, D3DXMATRIX *matrix )
{
	D3DXMatrixMultiply ( &lpPtcl->matrix,
						 &lpPtcl->matrix,
						 matrix );
}
C3_CORE_DLL_API
void Ptcl_ClearMatrix ( C3Ptcl *lpPtcl )
{
	D3DXMatrixIdentity ( &lpPtcl->matrix );
}
C3_CORE_DLL_API
void Ptcl_ChangeTexture ( C3Ptcl *lpPtcl, int nTexID )
{
	lpPtcl->nTex = nTexID;
}

C3_CORE_DLL_API
void Ptcl_Clear ( C3PtclEx *lpPtcl )
{
	lpPtcl->lpName = 0;
	lpPtcl->lpVB = 0;
	lpPtcl->lpIB = 0;
	lpPtcl->nTex = -1;
	lpPtcl->lpTexName = 0;
	lpPtcl->dwCount = 0;
	lpPtcl->dwRow = 1;

	lpPtcl->lpPtcl = 0;
	lpPtcl->nFrame = 0;
	lpPtcl->dwFrames = 0;

	D3DXMatrixIdentity ( &lpPtcl->matrix );

	lpPtcl->lpInfo = 0;
}

C3_CORE_DLL_API
BOOL Ptcl_Load ( C3PtclEx **lpPtcl,
				 void *file,
				 BOOL bTex )
{
	*lpPtcl = new C3PtclEx;
	Ptcl_Clear ( *lpPtcl );

	DWORD temp;
	TQFRead ( &temp, sizeof ( unsigned long ), 1, file );
	( *lpPtcl )->lpName = new char[temp + 1];
	TQFRead ( ( *lpPtcl )->lpName, 1, temp, file );
	( *lpPtcl )->lpName[temp] = '\0';

	TQFRead ( &temp, sizeof ( DWORD ), 1, file );
	( *lpPtcl )->lpTexName = new char[temp + 1];
	TQFRead ( ( *lpPtcl )->lpTexName, 1, temp, file );
	( *lpPtcl )->lpTexName[temp] = '\0';
	if ( bTex )
	{
		C3Texture *tex;
		( *lpPtcl )->nTex = Texture_Load ( &tex, ( *lpPtcl )->lpTexName, 1 );
		if ( ( *lpPtcl )->nTex == -1 )
			return false;
	}

	TQFRead ( &( *lpPtcl )->dwRow, sizeof ( DWORD ), 1, file );

	TQFRead ( &( *lpPtcl )->dwCount, sizeof ( DWORD ) , 1, file );
	( *lpPtcl )->lpVB = new PtclVertex[( *lpPtcl )->dwCount * 4];
	( *lpPtcl )->lpIB = new WORD[( *lpPtcl )->dwCount * 6];

	TQFRead ( &( *lpPtcl )->dwFrames, sizeof ( DWORD ), 1, file );
	( *lpPtcl )->lpPtcl = new PtclFrameEx[( *lpPtcl )->dwFrames];

	for ( DWORD n = 0; n < ( *lpPtcl )->dwFrames; n++ )
	{
		TQFRead ( &( *lpPtcl )->lpPtcl[n].dwCount, sizeof ( DWORD ), 1, file );

		if ( ( *lpPtcl )->lpPtcl[n].dwCount > 0 )
		{
			( *lpPtcl )->lpPtcl[n].lpID = new WORD[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpID,
					sizeof ( WORD ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			( *lpPtcl )->lpPtcl[n].lpPos = new D3DXVECTOR3[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpPos,
					sizeof ( D3DXVECTOR3 ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			( *lpPtcl )->lpPtcl[n].lpAge = new float[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpAge,
					sizeof ( float ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			( *lpPtcl )->lpPtcl[n].lpSize = new float[( *lpPtcl )->lpPtcl[n].dwCount];
			TQFRead ( ( *lpPtcl )->lpPtcl[n].lpSize,
					sizeof ( float ),
					( *lpPtcl )->lpPtcl[n].dwCount,
					file );

			TQFRead ( &( *lpPtcl )->lpPtcl[n].matrix,
					sizeof ( D3DXMATRIX ),
					1,
					file );
		}
		else
		{
			( *lpPtcl )->lpPtcl[n].lpID = NULL;
			( *lpPtcl )->lpPtcl[n].lpPos = NULL;
			( *lpPtcl )->lpPtcl[n].lpAge = NULL;
			( *lpPtcl )->lpPtcl[n].lpSize = NULL;
		}
	}
	return true;
}

C3_CORE_DLL_API
void Ptcl_Unload ( C3PtclEx **lpPtcl )
{
	if(( *lpPtcl ))
	{
		int nAmount = ( *lpPtcl )->dwFrames;
		for(int i = 0; i < nAmount; i ++)
		{
			PtclFrameEx* pFrame = ( *lpPtcl )->lpPtcl + i;
			SafeDeleteEx(pFrame->lpAge);
			SafeDeleteEx(pFrame->lpPos);
			SafeDeleteEx(pFrame->lpSize);
			SafeDeleteEx(pFrame->lpID);
		}
	}
	SafeDeleteEx ( ( *lpPtcl )->lpName );
	SafeDeleteEx ( ( *lpPtcl )->lpVB );
	SafeDeleteEx ( ( *lpPtcl )->lpIB );
	SafeDeleteEx ( ( *lpPtcl )->lpTexName );

	( *lpPtcl )->nTex	=-1;
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpPos);
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpAge);
	SafeDeleteEx(( *lpPtcl )->lpPtcl->lpSize);

	SafeDeleteEx(( *lpPtcl )->lpPtcl);

	SafeDelete ( *lpPtcl );
}

C3_CORE_DLL_API
BOOL Ptcl_Draw ( C3PtclEx *lpPtcl, DWORD nAsb, DWORD nAdb )
{
	PtclVertex *vertex;
	PtclFrameEx *frame = &lpPtcl->lpPtcl[lpPtcl->nFrame];

	if ( lpPtcl->nTex < 0 )
		return true;

	if ( frame->dwCount == 0 )
	{
		lpPtcl->lpInfo->erase ( lpPtcl->lpInfo->begin (), lpPtcl->lpInfo->end () );
		return true;
	}

	DWORD segcount = lpPtcl->dwRow * lpPtcl->dwRow;
	float segsize = 1.0f / lpPtcl->dwRow;

	D3DXMATRIX inv;
	D3DXMatrixMultiply ( &inv, &frame->matrix, &lpPtcl->matrix );
	D3DXMATRIX matrix = inv;
	D3DXMatrixMultiply ( &inv, &matrix, &g_ViewMatrix );

	for ( DWORD n = 0; n < frame->dwCount; n++ )
	{
		DWORD index = ( DWORD )( frame->lpAge[n] * segcount );

		float u = index % lpPtcl->dwRow * segsize;
		float v = index / lpPtcl->dwRow * segsize;

		D3DXMATRIX mat = inv;
		int id = frame->lpID[n];
		PTCL_INFO::iterator it = lpPtcl->lpInfo->find ( id );
		if ( it != lpPtcl->lpInfo->end () )
		{
			D3DXMatrixMultiply ( &mat, &it->second.matrix, &g_ViewMatrix );
			it->second.bUse = true;
		}
		else
		{
			PTCL_MATRIX info;
			info.matrix = matrix;
			( *lpPtcl->lpInfo )[id] = info;
		}

		D3DXVECTOR3 vec = frame->lpPos[n];
		D3DXVec3TransformCoord ( &vec, &vec, &mat );

		vertex = &lpPtcl->lpVB[n * 4];

		vertex->x = vec.x - frame->lpSize[n];
		vertex->y = vec.y - frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u;
		vertex->v = v + segsize;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 1];

		vertex->x = vec.x + frame->lpSize[n];
		vertex->y = vec.y - frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u + segsize;
		vertex->v = v + segsize;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 2];

		vertex->x = vec.x - frame->lpSize[n];
		vertex->y = vec.y + frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u;
		vertex->v = v;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		vertex = &lpPtcl->lpVB[n * 4 + 3];

		vertex->x = vec.x + frame->lpSize[n];
		vertex->y = vec.y + frame->lpSize[n];
		vertex->z = vec.z;

		vertex->u = u + segsize;
		vertex->v = v;
		vertex->color = D3DCOLOR_RGBA ( 255, 255, 255, 255 );

		lpPtcl->lpIB[n * 6] = ( WORD )( n * 4 );
		lpPtcl->lpIB[n * 6 + 1] = ( WORD )( n * 4 + 1 );
		lpPtcl->lpIB[n * 6 + 2] = ( WORD )( n * 4 + 2 );

		lpPtcl->lpIB[n * 6 + 3] = ( WORD )( n * 4 + 2 );
		lpPtcl->lpIB[n * 6 + 4] = ( WORD )( n * 4 + 1 );
		lpPtcl->lpIB[n * 6 + 5] = ( WORD )( n * 4 + 3 );
	}

	PTCL_INFO::iterator it = lpPtcl->lpInfo->begin ();
	while ( it != lpPtcl->lpInfo->end () )
	{
		if ( !it->second.bUse )
			lpPtcl->lpInfo->erase ( it++ );
		else
		{
			it->second.bUse = false;
			++it;
		}
	}

	SetRenderState ( D3DRS_ALPHABLENDENABLE, true );
	SetRenderState ( D3DRS_SRCBLEND, nAsb);
	SetRenderState ( D3DRS_DESTBLEND, nAdb);

	SetRenderState ( D3DRS_ALPHATESTENABLE, true );
	SetRenderState ( D3DRS_ALPHAREF, 0x08 );
	SetRenderState ( D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL );

	g_D3DDevice->SetRenderState ( D3DRS_LIGHTING, false );

	if ( FAILED ( g_D3DDevice->SetTexture ( 0, g_lpTex[lpPtcl->nTex]->lpTex ) ) )
		return false;

	D3DXMatrixInverse ( &inv, 0, &g_ViewMatrix );

	if ( FAILED ( g_D3DDevice->SetTransform ( D3DTS_WORLD, &inv ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->SetFVF ( PTCL_VERTEX ) ) )
		return false;

	if ( FAILED ( g_D3DDevice->DrawIndexedPrimitiveUP ( D3DPT_TRIANGLELIST,
														0,
														frame->dwCount * 4,
														frame->dwCount * 2,
														lpPtcl->lpIB,
														D3DFMT_INDEX16,
														lpPtcl->lpVB,
														sizeof ( PtclVertex ) ) ) )
		return false;
	return true;
}

C3_CORE_DLL_API
void Ptcl_SetFrame ( C3PtclEx *lpPtcl, DWORD dwFrame )
{
	lpPtcl->nFrame = dwFrame % lpPtcl->dwFrames;
}
C3_CORE_DLL_API
void Ptcl_Muliply ( C3PtclEx *lpPtcl, D3DXMATRIX *matrix )
{
	D3DXMatrixMultiply ( &lpPtcl->matrix,
						 &lpPtcl->matrix,
						 matrix );
}
C3_CORE_DLL_API
void Ptcl_ClearMatrix ( C3PtclEx *lpPtcl )
{
	D3DXMatrixIdentity ( &lpPtcl->matrix );
}
C3_CORE_DLL_API
void Ptcl_ChangeTexture ( C3PtclEx *lpPtcl, int nTexID )
{
	lpPtcl->nTex = nTexID;
}

C3_CORE_DLL_API
PTCL_INFO* Ptcl_CreateInfo ( int nCount )
{
	if ( nCount > 0 )
		return new PTCL_INFO[nCount];
	return 0;
}

C3_CORE_DLL_API
void Ptcl_DestroyInfo ( PTCL_INFO *lpInfo )
{
	if ( lpInfo )
		delete [] lpInfo;
}
