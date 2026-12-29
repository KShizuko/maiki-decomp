#ifndef ROLEVIEW_FAKES_H
#define ROLEVIEW_FAKES_H

#include <string>
#include <vector>
#include "3DRole.h"
#include "GameDataSet.h"
#include "3DRoleData.h"

namespace Fakes
{
	extern std::vector<std::string>	g_log;
	void	Log(const char* fmt, ...);
	void	Reset();
	bool	Has(const char* pszLine);
	int		Count(const char* pszPrefix);
	int		IndexOf(const char* pszLine);

	extern BOOL		g_bAddPart, g_bAddMesh;
	extern BOOL		g_bEffectThere;
	extern BOOL		g_bCreate;
	extern BOOL		g_bAllMotions;
	extern __int64	g_idMotionOnly;
	extern int		g_nFrames;
	extern const char*	g_pszPartEffect;
	extern const char*	g_pszSound;
	extern NpcTypeInfo*		g_pNpc;
	extern NpcXTypeInfo*	g_pNpcX;
	extern BOOL		g_bProject;
	extern DWORD	g_dwTime;
	extern int		g_nRand;
	extern D3DXVECTOR3	g_vRayFrom, g_vRayDir;
	extern I3DRole*	g_pNoRole;
	extern BOOL		g_bNoRole;
	extern BOOL		g_bBodyLoaded;
	extern const char*	g_pszPartEffect2;
	extern RolePartInfo*	g_pPartInfo;
	extern OBJID	g_idResMissing;
	extern int		g_nMotionMode;
	extern DWORD	g_dwMotionLife;

	void	IniSet(const char* pszTitle, const char* pszSub, int nValue);
}

#endif
