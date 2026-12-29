#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "HungGame.h"
#undef	private
#undef	protected

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CHungGame) == 0x1C, "");
static_assert(offsetof(CHungGame, m_pOwner) == 0x04 && sizeof(CAutoLink<CUser>) == 0x0C && offsetof(CHungGame, m_idProcess) == 0x10
		&& offsetof(CHungGame, m_nHungMode) == 0x14 && offsetof(CHungGame, m_dwBeginOnline) == 0x18, "");
static_assert(sizeof(HUNG_INFO) == 0x0C && offsetof(HUNG_INFO, nEffectTime) == 0 && offsetof(HUNG_INFO, nGodTime) == 4
		&& offsetof(HUNG_INFO, nRemainTime) == 8, "");
static_assert(sizeof(HUNG_ADJUST) == 0x28 && offsetof(HUNG_ADJUST, bAward) == 0 && offsetof(HUNG_ADJUST, idEudemon) == 4
		&& offsetof(HUNG_ADJUST, info) == 8, "");
static_assert(sizeof(MK_UPLEV_INFO) == 0x20 && offsetof(MK_UPLEV_INFO, sUpLev) == 0 && offsetof(MK_UPLEV_INFO, dExpRate) == 8
		&& offsetof(MK_UPLEV_INFO, dwPart3) == 0x10 && offsetof(MK_UPLEV_INFO, bMete) == 0x14 && offsetof(MK_UPLEV_INFO, i64Exp) == 0x18, "");
static_assert(sizeof(EXPSHARE_INFO) == 0x10 && offsetof(EXPSHARE_INFO, i64Exp) == 0 && offsetof(EXPSHARE_INFO, dwPoint) == 8, "");
