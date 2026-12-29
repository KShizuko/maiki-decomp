#include <new>
#include "IRoleView.h"
#include "3DRole.h"
#include "3DStatuary.h"
#include "3DTarget.h"
#include "3DTaskNpc.h"
#include "SynStone.h"
#include "BoothNpc.h"
#include "DiceView.h"
#include "TerrainNpcView.h"
#include "NpcXView.h"

IRoleView* RoleViewCreate ( int nViewType )
{
	switch (nViewType)
	{
	case _ROLE_VIEW_ROLE:		return new (std::nothrow) C3DRole;
	case _ROLE_VIEW_STATUARY:	return new (std::nothrow) C3DStatuary;
	case _ROLE_VIEW_TARGET:		return new (std::nothrow) C3DTarget;
	case _ROLE_VIEW_TASKNPC:	return new (std::nothrow) C3DTaskNpc;
	case _ROLE_VIEW_SYNSTONE:	return new (std::nothrow) CSynStone;
	case _ROLE_VIEW_BOOTH:		return new (std::nothrow) CBoothNpc;
	case _ROLE_VIEW_MAPMAGICOBJ:	return NULL;
	case _ROLE_VIEW_DICENPC:	return new (std::nothrow) CDiceView;
	case _ROLE_VIEW_TERRAIN:	return new (std::nothrow) CTerrainNpcView;
	case _ROLE_VIEW_NPCX:		return new (std::nothrow) CNpcXView;
	case _ROLE_VIEW_TERRAIN2:	return new (std::nothrow) CTerrainNpcView;
	}
	return NULL;
}

BOOL APIENTRY DllMain ( HANDLE hModule, 
                        DWORD  ul_reason_for_call, 
                        LPVOID lpReserved )
{
    switch ( ul_reason_for_call )
	{
		case DLL_PROCESS_ATTACH:
		case DLL_THREAD_ATTACH:
		case DLL_THREAD_DETACH:
		case DLL_PROCESS_DETACH:
			break;
    }
    return TRUE;
}
