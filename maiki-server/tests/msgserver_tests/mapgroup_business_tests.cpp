#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "Business.h"
#include "VariableSet.h"
#include "AdNpcSet.h"
#include "ControlCenter.h"
#include "GameMap.h"
#include "MsgUserAttrib.h"
#undef	private
#undef	protected

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
static_assert(sizeof(CBusiness) == 0x18, "");
static_assert(offsetof(CBusiness, m_pOwner) == 0x04 && offsetof(CBusiness, m_idProcess) == 0x10 && offsetof(CBusiness, m_idGoodsType) == 0x14, "");
static_assert(sizeof(CControlCenter) == 0x0C && offsetof(CControlCenter, m_pControlCenterDataSet) == 0x04 && offsetof(CControlCenter, m_pOwner) == 0x08, "");
static_assert(offsetof(CVariableSet, m_setVar) == 0, "");
static_assert(offsetof(CAdNpcSet, m_setNpc) == 0, "");
#endif

static_assert(_USERATTRIB_SENDGOODS == 50, "");
static_assert(GAMEMAPDATA_LINK_Y == 20 && GAMEMAPDATA_DEL_FLAG_ == 21 && GAMEMAPDATA_PROVINCE_ID == 22, "");
