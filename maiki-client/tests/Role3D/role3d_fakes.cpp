#include <windows.h>
#include <cstring>
#include "role3d_fakes.h"

namespace Fakes
{
	Mesh	g_mesh;
	Mesh	g_mesh3;
	C3DObjInfo*	g_pObjInfo = NULL;
	static Texture	s_texture9;
	Effect	g_effect;
	I3DTexture* const g_pTexture7 = (I3DTexture*) (size_t) 0x7000;
	I3DTexture* const g_pTexture8 = (I3DTexture*) (size_t) 0x8000;

	static D3DMATERIAL8 s_material;

	class DataSet : public IGameDataSet
	{
	public:
		RolePartInfo	infoPart5, infoPart6, infoPart7;
		C3DSimpleObjInfo	infoSimple;
		CMy3DEffectInfo	infoEffect, infoEffect9;

		DataSet()
		{
			memset(&infoPart5, 0, sizeof(infoPart5));
			infoPart5.nPart = 1; infoPart5.idMesh[0] = 1; infoPart5.idTexture[0] = 7; infoPart5.idMixTex[0] = 8; infoPart5.pMaterial[0] = &s_material;
			infoPart5.nAsb[0] = 5; infoPart5.nAdb[0] = 6;
			memset(&infoPart6, 0, sizeof(infoPart6));
			infoPart6.nPart = 1; infoPart6.idMesh[0] = 1; infoPart6.idTexture[0] = 8;
			memset(&infoPart7, 0, sizeof(infoPart7));
			infoPart7.nPart = 1; infoPart7.idMesh[0] = 3; infoPart7.idTexture[0] = 7; infoPart7.nMixOpt[0] = 3;
			memset(&infoSimple, 0, sizeof(infoSimple));
			infoSimple.nParts = 2; infoSimple.idMesh[0] = 1; infoSimple.idMesh[1] = 2; infoSimple.idTexture[0] = 7; infoSimple.idTexture[1] = 8;
			memset(&infoEffect, 0, sizeof(infoEffect));
			infoEffect.nAmount = 1; infoEffect.idEffect[0] = 1; infoEffect.idTexture[0] = 7;
			infoEffect.nASB[0] = 5; infoEffect.nADB[0] = 6;
			infoEffect.nLoopTime = 1000; infoEffect.nFrameInterval = 1000;
			infoEffect9 = infoEffect;
			infoEffect9.idTexture[0] = 9;
			infoEffect9.nOffsetX = 1; infoEffect9.nOffsetY = 2; infoEffect9.nOffsetZ = 4;
		}
		virtual void		Init		( BOOL ) {}
		virtual void		InitStrRes	( void ) {}
		virtual void		Destroy		( void ) {}
		virtual void		Process		( void ) {}
		virtual IAni*		GetDataAni	( const char*, const char*, int, DWORD ) { return NULL; }
		virtual I3DObj*		Get3DObj	( OBJID id, int, DWORD ) { return id == 1 ? &g_mesh : id == 3 ? &g_mesh3 : NULL; }
		virtual I3DTexture*	Get3DTexture( OBJID id, int, DWORD ) { return id == 7 ? g_pTexture7 : id == 8 ? g_pTexture8 : id == 9 ? &s_texture9 : NULL; }
		virtual I3DEffect*	Get3DEffect	( OBJID id, int, DWORD ) { return id == 1 ? &g_effect : NULL; }
		virtual I3DMotion*	Get3DMotion	( const char*, __int64, int, DWORD ) { return NULL; }
		virtual C3DObjInfo*	Get3DObjInfo( OBJID id ) { return id == 1 ? g_pObjInfo : NULL; }
		virtual void*		Slot10		( DWORD ) { return NULL; }
		virtual I3DEffect*	CreateNew3DEffect ( OBJID ) { return NULL; }
		virtual const char*	GetSound	( OBJID ) { return NULL; }
		virtual const char*	GetVersionInfo ( void ) { return NULL; }
		virtual const char*	GetMotionRes ( const char*, OBJID ) { return NULL; }
		virtual const char*	GetStr		( OBJID ) { return NULL; }
		virtual C3DSimpleObjInfo*	Get3DSimpleObjInfo ( OBJID id ) { return id == 9 ? &infoSimple : NULL; }
		virtual CMy3DEffectInfo*	GetMy3DEffectInfo ( const char* pszIndex ) { return 0 == strcmp(pszIndex, "fx") || 0 == strcmp(pszIndex, "fx2") ? &infoEffect : 0 == strcmp(pszIndex, "fx9") ? &infoEffect9 : NULL; }
		virtual CMy3DEffectInfo*	FindMy3DEffectInfo ( const char* ) { return NULL; }
		virtual void		AddMy3DEffectInfo ( CMy3DEffectInfo* ) {}
		virtual RolePartInfo*	GetRolePartInfo ( const char*, OBJID id ) { return id == 5 ? &infoPart5 : id == 6 ? &infoPart6 : id == 7 ? &infoPart7 : NULL; }
		virtual BOOL		IsHiddenPhy	( const char* ) { return FALSE; }
		virtual void*		QueryInterface ( int ) { return NULL; }
		virtual int			GetEmotionAmount ( void ) { return 0; }
		virtual const char*	GetEmotionShutCut ( int ) { return NULL; }
		virtual void		BuildBin	( void ) {}
		virtual DWORD		GetActionTransTime ( DWORD, DWORD ) { return 0; }
		virtual void		SetImmediateTime ( DWORD ) {}
		virtual void		SetTextureSize ( const OBJID*, int, DWORD, DWORD ) {}
		virtual void		SetAniSize ( const char*, const char*, DWORD, DWORD ) {}
	};

	static DataSet s_dataSet;

	void ResetAll()
	{
		g_mesh.Reset();
		g_mesh3.Reset();
		g_pObjInfo = NULL;
		g_effect.Reset();
	}

	static IGameDataSet* __cdecl Query(void)
	{
		return &s_dataSet;
	}
}

extern "C" { void* _imp__GameDataSetQuery = (void*) &Fakes::Query; }
