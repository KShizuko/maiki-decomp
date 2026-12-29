#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "Castle.h"
#include "CastleBuild.h"
#undef	private
#undef	protected

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CCastle) == 0x14, "");
static_assert(offsetof(CCastle, m_pBuild) == 0x00 && offsetof(CCastle, m_setItem) == 0x04 && offsetof(CCastle, m_pData) == 0x08
		&& offsetof(CCastle, m_idCopyMap) == 0x0C && offsetof(CCastle, m_idCopyMapDoc) == 0x10, "");
static_assert(sizeof(CCastleBuild) == 4 && offsetof(CCastleBuild, m_pData) == 0, "");

static_assert(sizeof(CASTLE_INFO) == 0x54, "");
static_assert(offsetof(CASTLE_INFO, id) == 0x00 && offsetof(CASTLE_INFO, szName) == 0x04 && offsetof(CASTLE_INFO, idMap) == 0x14
		&& offsetof(CASTLE_INFO, nType) == 0x18 && offsetof(CASTLE_INFO, idOwner) == 0x1C && offsetof(CASTLE_INFO, nPortal0X) == 0x20
		&& offsetof(CASTLE_INFO, nPortal0Y) == 0x24 && offsetof(CASTLE_INFO, nLevel) == 0x28, "");
static_assert(offsetof(CASTLE_INFO, idLinkMap) == 0x2C && offsetof(CASTLE_INFO, nLinkX) == 0x30 && offsetof(CASTLE_INFO, nLinkY) == 0x34
		&& offsetof(CASTLE_INFO, nEudTotalStar) == 0x38 && offsetof(CASTLE_INFO, nPopulation) == 0x3C && offsetof(CASTLE_INFO, nCountTime) == 0x40
		&& offsetof(CASTLE_INFO, nMaxPopulation) == 0x44 && offsetof(CASTLE_INFO, nMaxFood) == 0x48 && offsetof(CASTLE_INFO, nHappiness) == 0x4C
		&& offsetof(CASTLE_INFO, nFood) == 0x50, "");
static_assert(sizeof(CASTLE_EFFECT) == 0x0C && offsetof(CASTLE_EFFECT, nMaxFood) == 0 && offsetof(CASTLE_EFFECT, nHappiness) == 4
		&& offsetof(CASTLE_EFFECT, nMaxPopulation) == 8, "");

static_assert(CASTLEDATA_Name == 1 && CASTLEDATA_MAPID == 2 && CASTLEDATA_TYPE == 3 && CASTLEDATA_OWNERID == 4 && CASTLEDATA_PORTAL0_X == 5
		&& CASTLEDATA_PORTAL0_Y == 6 && CASTLEDATA_Level == 7 && CASTLEDATA_LINK_MAP == 8 && CASTLEDATA_LINK_X == 9 && CASTLEDATA_LINK_Y == 10, "");
static_assert(CASTLEDATA_DEL_FLAG == 0x0B && CASTLEDATA_EUD_TOTAL_STAR == 0x0C && CASTLEDATA_MAX_POPULATION == 0x0F && CASTLEDATA_MAX_FOOD == 0x10
		&& CASTLEDATA_HAPPINESS == 0x11 && CASTLEDATA_BUILD_OPER_TIMES == 19 && CASTLE_MAIN == 0, "");
static_assert(CASTLEBUILDDATA_CASTLEID == 1 && CASTLEBUILDDATA_BUILD0 == 2 && CASTLEBUILDDATA_BUILD21 == 23 && CASTLEBUILD_DIGITS == 9
		&& CASTLEBUILD_TYPE_BASE == 110000, "");
