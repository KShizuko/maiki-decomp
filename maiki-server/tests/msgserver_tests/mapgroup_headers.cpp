#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "AllMsg.h"
#include "MapGroup.h"
#include "MapGroupKernel.h"
#include "I_Role.h"

#include "DeadLoop.h"
DEADLOOP_SET		g_setDeadLoop;
char				g_szTitle[128];
int					GetServerMajorVersion()	{ return 0; }
long				s_nDatabaseTimeSum;

static_assert(sizeof(CNetMsg) == 0x41C && sizeof(CMsgAction) == 0x420 && sizeof(CMsgTick) == 0x420 && sizeof(CMsgUserAttrib) == 0x420, "");
static_assert(sizeof(CMsgWeather) == 0x420 && sizeof(CMsgWalkEx) == 0x420 && sizeof(CMsgMapInfo) == 0x420, "");
static_assert(sizeof(CMsgTalk) == 0x42C && sizeof(CMsgUserInfo) == 0x42C && sizeof(CMsgPlayer) == 0x42C && sizeof(CMsgName) == 0x42C, "");
static_assert(sizeof(CMapGroupKernel) == 0x18 && sizeof(CMapGroup) == 0xA0, "");
