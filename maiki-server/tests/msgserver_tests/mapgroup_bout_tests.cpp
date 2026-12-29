#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "Bout.h"
#include "BoutThing.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(EUD_STATE) == 0x0C && offsetof(EUD_STATE, idMaster) == 0x00 && offsetof(EUD_STATE, bOut) == 0x04 && offsetof(EUD_STATE, nLife) == 0x08, "");
static_assert(sizeof(BOUT_INFO) == 0x18 && offsetof(BOUT_INFO, idBeInviter) == 0x00 && offsetof(BOUT_INFO, idMap) == 0x04, "");
static_assert(offsetof(BOUT_INFO, pBoutThing00) == 0x08 && offsetof(BOUT_INFO, pBoutThing10) == 0x0C && offsetof(BOUT_INFO, pBoutThing01) == 0x10 && offsetof(BOUT_INFO, pBoutThing11) == 0x14, "");
static_assert(offsetof(USER_BOUT_STATE, nLife) == 0x00 && offsetof(USER_BOUT_STATE, nMana) == 0x04 && offsetof(USER_BOUT_STATE, nEnergy) == 0x08 && offsetof(USER_BOUT_STATE, nPkMode) == 0x0C && offsetof(USER_BOUT_STATE, setEudemon) == 0x10, "");
static_assert(STATUS_BOUT == 159 && BOUT_DISABLE_MASK == 0x80000 && BOUT_STATUS_SECS == 86400 && BOUT_MAX_DISTANCE == 18 && BOUT_AREA_RADIUS == 10, "");
static_assert(OBJ_BOUTTHING == 0x101000, "");
static_assert(std::is_same<decltype(((CBout*)0)->Finish(0, 0, false, false, 0)), bool>::value, "");
static_assert(std::is_same<decltype(((CBout*)0)->Invite(0, 0)), bool>::value && std::is_same<decltype(((CBout*)0)->Accept(0, 0)), bool>::value && std::is_same<decltype(((CBout*)0)->Refuse(0, 0)), bool>::value, "");
static_assert(std::is_same<decltype(((CBout*)0)->OnEudemonDie(0, 0, false)), bool>::value && std::is_same<decltype(((CBout*)0)->IsCallOutForbidden(0)), bool>::value, "");
static_assert(std::is_same<decltype(((CBout*)0)->OnEudemonCallOut(0)), bool>::value && std::is_same<decltype(((CBout*)0)->OnEudemonReborn(0)), bool>::value, "");

#ifdef	NDEBUG
static_assert(offsetof(CBout, m_idProcess) == 0x04 && offsetof(CBout, m_setUserState) == 0x08, "");
static_assert(offsetof(CBout, m_setBout) - offsetof(CBout, m_setUserState) == sizeof(CBout::USER_STATE_SET), "");
static_assert(sizeof(CBoutThing) == 0x24 && offsetof(CBoutThing, m_pMap) == 0x04 && offsetof(CBoutThing, m_idProcess) == 0x08 && offsetof(CBoutThing, m_id) == 0x0C, "");
static_assert(offsetof(CBoutThing, m_nPosX) == 0x10 && offsetof(CBoutThing, m_nPosY) == 0x14 && offsetof(CBoutThing, m_nPosX1) == 0x18 && offsetof(CBoutThing, m_nPosY1) == 0x1C && offsetof(CBoutThing, m_bInMap) == 0x20, "");
#endif

TEST_CLASS(CoreBoutHeaderTests)
{
public:
	TEST_METHOD(UserBoutStateStartsZeroed)
	{
		USER_BOUT_STATE state;
		Assert::AreEqual(0, state.nLife);
		Assert::AreEqual(0, state.nMana);
		Assert::AreEqual(0, state.nEnergy);
		Assert::AreEqual(0, state.nPkMode);
		Assert::IsTrue(state.setEudemon.empty());
	}
};
