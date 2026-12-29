#ifndef ROLE3D_FAKES_H
#define ROLE3D_FAKES_H

#include "3DRolePart.h"
#include "3DEffect.h"

namespace Fakes
{
	class Mesh : public I3DObj
	{
	public:
		int		nMove, nPhyAsked, nChangeTexture, nChangeMix, nSetMaterial, nDrawType, nDraw, nSetFrame;
		DWORD	dwPhyAmount;
		BOOL	bHidden;
		int		nKnownIndex;
		I3DTexture*	pLastTexture;
		I3DTexture*	pLastMix;
		D3DXMATRIXA16	matrixPhy;
		D3DXVECTOR3	vBoxMin, vBoxMax;
		D3DXMATRIXA16	matrixLocal, matrixWorld, matrixFinal;
		D3DXVECTOR3*	pLight;
		float		fAlpha;
		int			nLastDrawType;
		int			nSetMotion;
		I3DMotion*	pSetMotion;
		C3Motion*	pMotion;

		Mesh() { Reset(); }
		void Reset()
		{
			nMove = nPhyAsked = nChangeTexture = nChangeMix = nSetMaterial = nDrawType = nDraw = nSetFrame = 0;
			dwPhyAmount = 0; bHidden = FALSE; nKnownIndex = -1; pLastTexture = pLastMix = NULL;
			pLight = NULL; fAlpha = 0; nLastDrawType = -1; nSetMotion = 0; pSetMotion = NULL; pMotion = NULL;
			D3DXMatrixIdentity(&matrixPhy);
			vBoxMin = D3DXVECTOR3(-1, -1, -1); vBoxMax = D3DXVECTOR3(1, 1, 1);
		}
		virtual DWORD	Release	( void ) { return 0; }
		virtual bool	IsValid ( void ) { return true; }
		virtual BOOL	IsPhyHidden ( DWORD ) { return bHidden; }
		virtual BOOL	Create	( char* ) { return TRUE; }
		virtual void	Destroy () {}
		virtual void	Move ( float, float, float ) { nMove++; }
		virtual void	Rotate	( float, float, float ) {}
		virtual void	Scale	( float, float, float ) {}
		virtual void	Muliply ( D3DXMATRIXA16* ) {}
		virtual void	SetARGB ( float, float, float, float ) {}
		virtual int		GetIndexByName ( char* ) { return nKnownIndex; }
		virtual char*	GetPhyName ( DWORD ) { return NULL; }
		virtual DWORD	GetPhyAmount ( void ) { nPhyAsked++; return dwPhyAmount; }
		virtual void	GetBoundingBox ( DWORD, D3DXVECTOR3* lpMin, D3DXVECTOR3* lpMax ) { *lpMin = vBoxMin; *lpMax = vBoxMax; }
		virtual void	SetMotion ( I3DMotion* p ) { nSetMotion++; pSetMotion = p; }
		virtual void	SetBlendMotion ( I3DMotion*, float ) {}
		virtual C3Motion*	GetMotion ( DWORD dwIndex ) { return pMotion ? pMotion : (C3Motion*) (size_t) (0x1000 + dwIndex); }
		virtual C3Motion*	GetBlendMotion ( DWORD ) { return NULL; }

		virtual D3DXMATRIXA16*	GetPhyMatrix ( DWORD ) { return &matrixPhy; }
		virtual void	NextFrame ( int ) {}
		virtual void	SetFrame ( DWORD ) { nSetFrame++; }
		virtual void	SetBlendFrame ( DWORD ) {}
		virtual void	Draw ( int, D3DXVECTOR3* p, float a, int, int ) { nDraw++; pLight = p; fAlpha = a; }
		virtual void	ChangeTexture ( I3DTexture* p, char* ) { nChangeTexture++; pLastTexture = p; }
		virtual void	ChangeMixTexture ( I3DTexture* p, char* ) { nChangeMix++; pLastMix = p; }
		virtual void	SetDrawType ( int n ) { nDrawType++; nLastDrawType = n; }
		virtual void	SetMaterial ( D3DMATERIAL8* ) { nSetMaterial++; }
		virtual void	ClearMatrix ( void ) {}
		virtual void	SetPhyMatrix ( D3DXMATRIXA16* pLocal, D3DXMATRIXA16* pWorld, D3DXMATRIXA16* pFinal ) { matrixLocal = *pLocal; matrixWorld = *pWorld; matrixFinal = *pFinal; }
		virtual void	SetPhyHidden ( DWORD, BOOL ) {}
	};

	class Effect : public I3DEffect
	{
	public:
		float	fRotateZ;
		DWORD	dwColor;
		int		nDraw;
		I3DObj*	pBoundObj;
		D3DXMATRIXA16	matrixBound;
		DWORD	dwStepCount;

		Effect() { Reset(); }
		void Reset() { fRotateZ = -1.0f; dwColor = 0; nDraw = 0; pBoundObj = NULL; D3DXMatrixIdentity(&matrixBound); dwStepCount = 0xFFFFFFFF; }
		virtual DWORD	Release ( void ) { return 0; }
		virtual BOOL	Load ( char* ) { return TRUE; }
		virtual void	Unload ( void ) {}
		virtual void	Bind ( I3DObj* pObj, D3DXMATRIXA16* pMatrix ) { pBoundObj = pObj; if (pMatrix) matrixBound = *pMatrix; }
		virtual void	Draw ( BOOL, int, int, DWORD dw ) { nDraw++; dwStepCount = dw; }
		virtual void	SetTexture ( I3DTexture* ) {}
		virtual void	ResetShape ( void ) {}
		virtual void	Move ( float, float, float ) {}
		virtual void	Rotate ( float, float, float z ) { if (z != 0.0f) fRotateZ = z; }
		virtual void	Scale ( float, float, float ) {}
		virtual void	BindMatrix ( D3DXMATRIXA16* pMatrix ) { pBoundObj = NULL; matrixBound = *pMatrix; }
		virtual void	SetColor ( DWORD dw ) { dwColor = dw; }
		virtual DWORD	GetPtclAmount () { return 0; }
		virtual void	SetPtclCurFrame ( DWORD, DWORD ) {}
		virtual DWORD	GetPtclFrames ( DWORD ) { return 0; }
		virtual DWORD	GetPhyAmount () { return 0; }
		virtual void	SetPhyCurFrame ( DWORD, DWORD ) {}
		virtual DWORD	GetPhyFrames ( DWORD ) { return 0; }
		virtual DWORD	GetFrames () { return 1000; }
		virtual void	SetFrames ( DWORD ) {}
		virtual DWORD	GetShapeAmount () { return 0; }
		virtual ShapeBackupInfo*	CreateShapeInfo	(void) { return NULL; }
		virtual void	BackupShapeInfo		(ShapeBackupInfo*) {}
		virtual void	RestoreShapeInfo	(ShapeBackupInfo*) {}
		virtual PTCL_INFO*	CreatePtclInfo	(void) { return NULL; }
		virtual void	SetPtclInfo			(PTCL_INFO*) {}
	};

	class Texture : public I3DTexture
	{
	public:
		virtual DWORD		Release	( void ) { return 0; }
		virtual BOOL		Create	( const char*, DWORD, DWORD ) { return TRUE; }
		virtual void		Destroy	( void ) {}
		virtual int			GetTextureID ( void ) { return 0; }
		virtual C3Texture*	GetTexture	( void ) { return (C3Texture*) (size_t) 0x9000; }
		virtual bool		ResetSize	( DWORD, DWORD, bool& ) { return true; }
	};

	extern Mesh		g_mesh;
	extern Mesh		g_mesh3;
	extern C3DObjInfo*	g_pObjInfo;
	extern Effect	g_effect;
	extern I3DTexture* const g_pTexture7;
	extern I3DTexture* const g_pTexture8;
	void ResetAll();
}

#endif
