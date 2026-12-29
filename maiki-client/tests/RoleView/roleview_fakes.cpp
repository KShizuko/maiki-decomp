#include <windows.h>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <map>
#include "roleview_fakes.h"
#include "3DSimpleObj.h"
#include "ndsound.h"

namespace Fakes
{
	std::vector<std::string>	g_log;
	BOOL		g_bAddPart, g_bAddMesh, g_bEffectThere, g_bCreate, g_bAllMotions, g_bProject, g_bNoRole, g_bBodyLoaded;
	const char*	g_pszPartEffect2;
	RolePartInfo*	g_pPartInfo;
	OBJID		g_idResMissing;
	int			g_nMotionMode;
	DWORD		g_dwMotionLife;
	__int64		g_idMotionOnly;
	int			g_nFrames, g_nRand;
	const char*	g_pszPartEffect;
	const char*	g_pszSound;
	NpcTypeInfo*	g_pNpc;
	NpcXTypeInfo*	g_pNpcX;
	DWORD		g_dwTime;
	D3DXVECTOR3	g_vRayFrom, g_vRayDir;
	I3DRole*	g_pNoRole = NULL;
	static std::map<std::string, int>	s_mapIni;

	void Log(const char* fmt, ...)
	{
		char szBuf[512];
		va_list args;
		va_start(args, fmt);
		vsprintf_s(szBuf, fmt, args);
		va_end(args);
		g_log.push_back(szBuf);
	}

	void Reset()
	{
		g_log.clear();
		g_bAddPart = g_bAddMesh = g_bCreate = g_bAllMotions = TRUE;
		g_bEffectThere = g_bProject = g_bNoRole = FALSE;
		g_idMotionOnly = 0;
		g_nFrames = 10;
		g_nRand = 0;
		g_pszPartEffect = NULL;
		g_pszPartEffect2 = NULL;
		g_bBodyLoaded = TRUE;
		g_pPartInfo = NULL;
		g_idResMissing = 0;
		g_nMotionMode = -1;
		g_dwMotionLife = 0;
		g_pszSound = NULL;
		g_pNpc = NULL;
		g_pNpcX = NULL;
		g_dwTime = 1000000;
		g_vRayFrom = D3DXVECTOR3(0, 0, 0);
		g_vRayDir = D3DXVECTOR3(0, 0, 1);
		s_mapIni.clear();
	}

	bool Has(const char* pszLine) { return IndexOf(pszLine) >= 0; }

	int IndexOf(const char* pszLine)
	{
		for (size_t i = 0; i < g_log.size(); i++)
			if (g_log[i] == pszLine)
				return (int) i;
		return -1;
	}

	int Count(const char* pszPrefix)
	{
		int nCount = 0;
		for (size_t i = 0; i < g_log.size(); i++)
			if (0 == g_log[i].compare(0, strlen(pszPrefix), pszPrefix))
				nCount++;
		return nCount;
	}

	void IniSet(const char* pszTitle, const char* pszSub, int nValue)
	{
		s_mapIni[std::string(pszTitle) + "/" + pszSub] = nValue;
	}

	static const char* Text(const char* psz) { return psz ? psz : "(null)"; }

	class Motion : public I3DMotion
	{
	public:
		virtual DWORD	Release	( void ) { return 0; }
		virtual BOOL	Create ( char* ) { return TRUE; }
		virtual void	Destroy ( void ) {}
		virtual DWORD	GetFrameAmount() { return (DWORD) g_nFrames; }
		virtual DWORD	GetMotionAmount() { return 0; }
		virtual C3Motion*	GetMotion ( DWORD ) { return NULL; }
		virtual D3DXMATRIXA16*	GetMatrix ( DWORD, DWORD ) { return NULL; }
		virtual DWORD	GetKeyFrameAmount ( DWORD ) { return 0; }
		virtual D3DXMATRIXA16*	GetKeyFrameMatrix ( DWORD, DWORD ) { return NULL; }
	};
	static Motion s_motion;

	class Role : public I3DRole
	{
	public:
		virtual DWORD	Release ( void ) { Log("role Release"); delete this; return 0; }
		virtual void	Move ( float, float, float, const char* ) {}
		virtual void	Rotate ( float, float, float, const char* ) {}
		virtual void	Scale ( float, float, float, const char* ) {}
		virtual BOOL	HitTest ( int, int, int, int, const char* ) { return FALSE; }
		virtual BOOL	IsPartLoaded ( const char* pszKind ) { Log("role IsPartLoaded %s", Text(pszKind)); return g_bBodyLoaded; }
		virtual void	Draw ( const char* pszKind, D3DXMATRIXA16*, D3DXMATRIXA16*, bool bClearMatrix ) { Log("Draw %s %d", pszKind, bClearMatrix ? 1 : 0); }
		virtual BOOL	AddPart ( const char* pszPartName, const char* pszBone, const char* pszParentKind, OBJID id )
		{
			Log("AddPart %s %s %s %u", pszPartName, pszBone, pszParentKind, id);
			return g_bAddPart;
		}
		virtual BOOL	AddPartMesh ( const char* pszKind, const char* pszPartKind, OBJID id )
		{
			Log("AddPartMesh %s %s %u", pszKind, pszPartKind, id);
			return g_bAddMesh;
		}
		virtual BOOL	ReplacePartMesh ( const char* pszKind, const char* pszPartKind, OBJID id )
		{
			Log("ReplacePartMesh %s %s %u", pszKind, pszPartKind, id);
			return TRUE;
		}
		virtual void	DelPart ( const char* pszKind ) { Log("DelPart %s", Text(pszKind)); }
		virtual BOOL	GetPart ( const char* ) { Log("GetPart"); return TRUE; }
		virtual void	SetAttachment ( const char*, const char*, const char* ) {}
		virtual void	SetMotion ( const char* pszKind, I3DMotion* pMotion ) { Log("SetMotion %s %s", pszKind, pMotion ? "motion" : "(null)"); }
		virtual void	SetDefaultMotion ( const char* ) {}
		virtual void	SetBlendMotion ( const char*, I3DMotion*, float ) {}
		virtual void	ClearMatrix ( const char* pszKind ) { Log("ClearMatrix %s", pszKind); }
		virtual void	SetLightOffset ( int type, float x, float y, float z, float a, float r, float g, float b ) { Log("role SetLightOffset %d %g %g %g %g %g %g %g", type, x, y, z, a, r, g, b); }
		virtual void	SetBlend ( int, int ) { Log("SetBlend"); }
		virtual void	SetTexture ( I3DTexture*, I3DTexture*, const char* ) {}
		virtual void	SetDrawType ( int, const char* ) {}
		virtual void	SetARGB ( float a, float r, float g, float b ) { Log("role SetARGB %g %g %g %g", a, r, g, b); }
		virtual void	SetFrame ( DWORD dwFrame ) { Log("role SetFrame %u", dwFrame); }
		virtual void	SetBlendFrame ( DWORD ) {}
		virtual void	AddEffect ( const char* pszIndex, const char* pszKind, BOOL bForce ) { Log("role AddEffect %s %s %d", Text(pszIndex), Text(pszKind), bForce); }
		virtual void	Clear3DEffect ( const char* pszIndex, const char* pszKind ) { Log("role Clear3DEffect %s %s", Text(pszIndex), Text(pszKind)); }
		virtual bool	TestEffect ( const char* pszIndex, const char* pszKind ) { Log("role TestEffect %s %s", Text(pszIndex), Text(pszKind)); return g_bEffectThere != FALSE; }
		virtual IGame3DEffect*	QueryGame3DEffect ( const char* ) { return NULL; }
		virtual bool	GetMatrix ( const char*, const char*, D3DXMATRIXA16* ) { return false; }
	};

	class Effect : public IGame3DEffect
	{
	public:
		virtual DWORD	Release ( void ) { Log("effect Release"); delete this; return 0; }
		virtual BOOL	Process ( void ) { return TRUE; }
		virtual void	Clear ( void ) {}
		virtual BOOL	Show ( CMyPos pos, int nId ) { Log("effect Show %d %d %d", pos.x, pos.y, nId); return FALSE; }
		virtual int		Add ( const char* pszIndex, bool bAutoDelete ) { Log("effect Add %s %d", Text(pszIndex), bAutoDelete ? 1 : 0); return 1; }
		virtual void	Delete ( int ) {}
		virtual void	DeleteByName ( const char* pszIndex ) { Log("effect DeleteByName [%s]", Text(pszIndex)); }
		virtual void	Pause ( int ) {}
		virtual void	Resume ( int ) {}
		virtual void	SkipFrames ( int, int ) {}
		virtual void	SkipTime ( DWORD, int ) {}
		virtual void	Rotate ( float, float, float, int, bool ) {}
		virtual void	Scale ( float, float, float, int, bool ) {}
		virtual void	SetPos ( float, float, float, int, bool ) {}
		virtual void	SetDir ( int, int ) {}
		virtual void	BindMatrix ( D3DXMATRIXA16*, int ) {}
		virtual void	Reset ( void ) {}
		virtual void	SetOffset3 ( int, int, int, int ) {}
		virtual void	SetOffset ( int ) {}
		virtual void	SetHeight ( float ) {}
		virtual void	SetOblique ( BOOL ) {}
		virtual void	SetColor ( DWORD, int ) {}
		virtual void	SetBlend ( int, int, int, int ) {}
		virtual DWORD	GetFrames ( int ) { return 0; }
		virtual BOOL	TestEffect ( const char* pszIndex ) { Log("effect TestEffect %s", Text(pszIndex)); return g_bEffectThere; }
		virtual int		GetId ( const char* ) { return -1; }
		virtual void	EverPlay ( int ) {}
		virtual void	SetHandler ( IGame3DEffectHandler* ) {}
		virtual void	SetFrameInterval ( DWORD, int ) {}
		virtual DWORD	GetDelayFrames ( int ) { return 0; }
		virtual void	SetCurFrame ( int, int ) {}
		virtual void	SetTransformPart ( bool ) {}
	};

	class SimpleObj : public I3DSimpleObj
	{
	public:
		int nId;
		explicit SimpleObj(int n) : nId(n) {}
		virtual DWORD	Release ( void ) { Log("obj%d Release", nId); delete this; return 0; }
		virtual BOOL	Create ( OBJID idType ) { Log("obj%d Create %u", nId, idType); return g_bCreate; }
		virtual BOOL	Draw2BG ( int nMapX, int nMapY, int nAsb, int nAdb ) { Log("obj%d Draw2BG %d %d %d %d", nId, nMapX, nMapY, nAsb, nAdb); return TRUE; }
		virtual BOOL	HitTest ( int, int, int, int ) { Log("obj%d HitTest", nId); return TRUE; }
		virtual void	SetPos ( int nX, int nY, int nHeight, int nRotate, float fScale ) { Log("obj%d SetPos %d %d %d %d %g", nId, nX, nY, nHeight, nRotate, fScale); }
		virtual void	SetPosH ( float ) {}
		virtual void	SetObliqueAngle ( int nAngle ) { Log("obj%d SetObliqueAngle %d", nId, nAngle); }
		virtual void	Rotate ( float, float, float ) {}
		virtual void	SetLightOffset ( int type, float x, float y, float z, float, float, float, float ) { Log("obj%d SetLightOffset %d %g %g %g", nId, type, x, y, z); }
		virtual void	SetOblique ( BOOL ) {}
		virtual void	SetShadowType ( int ) {}
		virtual void	SetMotionById ( OBJID ) {}
		virtual void	SetARGB ( float, float, float, float ) { Log("obj%d SetARGB", nId); }
		virtual void	SetTexture ( I3DTexture*, I3DTexture*, int ) {}
		virtual void	SetFrame ( DWORD dwFrame ) { Log("obj%d SetFrame %u", nId, dwFrame); }
		virtual void	SetMotion ( I3DMotion* pMotion ) { Log("obj%d SetMotion %s", nId, pMotion ? "motion" : "(null)"); }
		virtual void	AddEffect ( const char* pszIndex ) { Log("obj%d AddEffect %s", nId, pszIndex); }
		virtual void	Scale ( float, float, float ) {}
	};

	class DataSetSlots
	{
	public:
		virtual void S0() {} virtual void S1() {} virtual void S2() {} virtual void S3() {}
		virtual void S4() {}
		virtual I3DObj*		Get3DObj ( OBJID id, int, DWORD ) { Log("Get3DObj %u", id); return (id == g_idResMissing) ? NULL : (I3DObj*) &s_motion; }
		virtual I3DTexture*	Get3DTexture ( OBJID id, int, DWORD ) { Log("Get3DTexture %u", id); return (id == g_idResMissing) ? NULL : (I3DTexture*) &s_motion; }
		virtual void S7() {}
		virtual I3DMotion*	Get3DMotion ( const char* pszKind, __int64 id, int nLoadMode, DWORD dwLife )
		{
			Log("Get3DMotion %s %I64d", pszKind, id);
			g_nMotionMode = nLoadMode;
			g_dwMotionLife = dwLife;
			return (g_bAllMotions || id == g_idMotionOnly) ? &s_motion : NULL;
		}
		virtual void S9() {} virtual void S10() {} virtual void S11() {} virtual void S12() {} virtual void S13() {} virtual void S14() {}
		virtual const char*	GetStr ( OBJID idRes ) { Log("GetStr %u", idRes); return "the error %u %u"; }
		virtual void S16() {} virtual void S17() {} virtual void S18() {} virtual void S19() {}
		virtual RolePartInfo*	GetRolePartInfo ( const char* pszKind, OBJID id ) { Log("GetRolePartInfo %s %u", pszKind, id); return g_pPartInfo; }
	};
	static DataSetSlots s_dataSet;

	class RoleDataSlots
	{
	public:
		virtual void S0() {} virtual void S1() {} virtual void S2() {} virtual void S3() {}
		virtual void S4() {} virtual void S5() {} virtual void S6() {} virtual void S7() {} virtual void S8() {}
		virtual const char*	GetRolePart3DEffect ( DWORD dwLook, DWORD idxAction, DWORD idxPart, DWORD idxVar, DWORD dwVariant )
		{
			Log("GetRolePart3DEffect %u %u %u %u %u", dwLook, idxAction, idxPart, idxVar, dwVariant);
			return dwVariant == 0 ? g_pszPartEffect : dwVariant == 1 ? g_pszPartEffect2 : NULL;
		}
		virtual const char*	GetActionSound ( DWORD idxLook, DWORD idxWeapon, DWORD idxAction, DWORD dwTerrain )
		{
			Log("GetActionSound %u %u %u %u", idxLook, idxWeapon, idxAction, dwTerrain);
			return g_pszSound;
		}
		virtual void S11() {} virtual void S12() {} virtual void S13() {} virtual void S14() {} virtual void S15() {} virtual void S16() {}
		virtual NpcTypeInfo*	GetNpcTypeInfo ( OBJID idType ) { Log("GetNpcTypeInfo %u", idType); return g_pNpc; }
		virtual NpcXTypeInfo*	GetNpcXTypeInfo ( int nType ) { Log("GetNpcXTypeInfo %d", nType); return g_pNpcX; }
	};
	static RoleDataSlots s_roleData;

	static int s_nObjects = 0;

	static IGameDataSet* __cdecl QueryDataSet(void) { return (IGameDataSet*) &s_dataSet; }
	static IRoleData* __cdecl QueryRoleData(void) { return (IRoleData*) &s_roleData; }
	static I3DRole* __cdecl CreateRole(void) { Log("I3DRoleCreate"); return g_bNoRole ? NULL : new Role; }
	static IGame3DEffect* __cdecl CreateEffect(IGame3DEffectHandler* pHandler) { Log("Game3DEffectCreate %s", pHandler ? "handler" : "(null)"); return new Effect; }
	static I3DSimpleObj* __cdecl CreateSimpleObj(OBJID idType) { Log("Simple3DObjCreate %u", idType); return new SimpleObj(s_nObjects++); }

	static const CSound* __stdcall PlaySoundFake(char* szFileName, int nWorldX, int nWorldY, int nRange, int nLoop, int nVolume)
	{
		Log("DXPlaySound %s %d %d %d %d %d", szFileName, nWorldX, nWorldY, nRange, nLoop, nVolume);
		return NULL;
	}

	static void __cdecl CommonScale(D3DXMATRIX*, float x, float y, float z) { Log("Common_Scale %g %g %g", x, y, z); }
	static void __cdecl CommonTranslate(D3DXMATRIX*, float x, float y, float z) { Log("Common_Translate %g %g %g", x, y, z); }
	static void __cdecl CommonRotate(D3DXMATRIX*, float x, float y, float z) { Log("Common_Rotate %.4f %.4f %.4f", x, y, z); }
	static void __cdecl PrepareModle(void) { Log("PrepareModle"); }
	static BOOL __cdecl GameCameraIsProject(void) { return g_bProject; }
	static void __cdecl ScrRayBuild(int, int, D3DXVECTOR3& vFrom, D3DXVECTOR3& vDir) { vFrom = g_vRayFrom; vDir = g_vRayDir; }
}

extern "C"
{
	void* _imp__GameDataSetQuery = (void*) &Fakes::QueryDataSet;
	void* _imp__RoleDataQuery = (void*) &Fakes::QueryRoleData;
	void* _imp__I3DRoleCreate = (void*) &Fakes::CreateRole;
	void* _imp__Game3DEffectCreate = (void*) &Fakes::CreateEffect;
	void* _imp__Simple3DObjCreate = (void*) &Fakes::CreateSimpleObj;
	void* fake_imp_DXPlaySound = (void*) &Fakes::PlaySoundFake;
	void* fake_imp_Common_Scale = (void*) &Fakes::CommonScale;
	void* fake_imp_Common_Translate = (void*) &Fakes::CommonTranslate;
	void* fake_imp_Common_Rotate = (void*) &Fakes::CommonRotate;
	void* fake_imp_PrepareModle = (void*) &Fakes::PrepareModle;
	void* fake_imp_GameCameraIsProject = (void*) &Fakes::GameCameraIsProject;
	void* fake_imp_ScrRayBuild = (void*) &Fakes::ScrRayBuild;
}
#pragma comment(linker, "/alternatename:__imp__DXPlaySound@24=_fake_imp_DXPlaySound")
#pragma comment(linker, "/alternatename:__imp_?Common_Scale@CMyBitmap@@SAXPAUD3DXMATRIX@@MMM@Z=_fake_imp_Common_Scale")
#pragma comment(linker, "/alternatename:__imp_?Common_Translate@CMyBitmap@@SAXPAUD3DXMATRIX@@MMM@Z=_fake_imp_Common_Translate")
#pragma comment(linker, "/alternatename:__imp_?Common_Rotate@CMyBitmap@@SAXPAUD3DXMATRIX@@MMM@Z=_fake_imp_Common_Rotate")
#pragma comment(linker, "/alternatename:__imp_?PrepareModle@CMyBitmap@@SAXXZ=_fake_imp_PrepareModle")
#pragma comment(linker, "/alternatename:__imp_?GameCameraIsProject@CMyBitmap@@SAHXZ=_fake_imp_GameCameraIsProject")
#pragma comment(linker, "/alternatename:__imp_?ScrRayBuild@CMyBitmap@@SAXHHAAUD3DXVECTOR3@@0@Z=_fake_imp_ScrRayBuild")

void LogMsg(const char* fmt, ...)
{
	Fakes::Log("LogMsg %s", fmt);
}

DWORD TimeGet(void)
{
	return Fakes::g_dwTime;
}

int RandGet(int nMax, BOOL)
{
	Fakes::Log("RandGet %d", nMax);
	return Fakes::g_nRand;
}

BOOL IniDataGet(const char* pszFileName, const char* pszTitle, const char* pszSubTitle, int& iData, BOOL bCritical)
{
	Fakes::Log("IniDataGet %s %s %s %d", pszFileName, pszTitle, pszSubTitle, bCritical);
	std::map<std::string, int>::iterator it = Fakes::s_mapIni.find(std::string(pszTitle) + "/" + pszSubTitle);
	if (it == Fakes::s_mapIni.end())
		return FALSE;
	iData = it->second;
	return TRUE;
}
