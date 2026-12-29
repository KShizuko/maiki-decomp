#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgEudemonInfo.h"
#include "MsgEudemonChart.h"
#include "MsgTeamXP.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgEudemonInfoLayout : CMsgEudemonInfo { typedef CMsgEudemonInfo::MSG_Info INFO; using CMsgEudemonInfo::m_pInfo; };
struct CMsgEudemonChartLayout : CMsgEudemonChart { typedef CMsgEudemonChart::MSG_Info INFO; using CMsgEudemonChart::m_pInfo; };
struct CMsgTeamXPLayout : CMsgTeamXP { typedef CMsgTeamXP::MSG_Info INFO; using CMsgTeamXP::m_pInfo; };

#ifdef	NDEBUG
typedef CMsgEudemonInfoLayout::INFO	EI;
static_assert(offsetof(EI, id) == 0x00 && offsetof(EI, dwLookFace) == 0x04 && offsetof(EI, dwEffect) == 0x08 && sizeof(((EI*)0)->dwEffect) == 16
		&& offsetof(EI, idOwner) == 0x18 && offsetof(EI, usMaxLife) == 0x1C && offsetof(EI, usLife) == 0x1E
		&& offsetof(EI, usPosX) == 0x20 && offsetof(EI, usPosY) == 0x22 && offsetof(EI, ucDir) == 0x24
		&& offsetof(EI, ucPose) == 0x25 && offsetof(EI, ucDamageType) == 0x26 && offsetof(EI, dwType) == 0x28
		&& offsetof(EI, ucTalent) == 0x2C && offsetof(EI, ucBestType) == 0x31 && offsetof(EI, ucBestRank) == 0x32
		&& offsetof(EI, ucMode) == 0x33 && offsetof(EI, dwStarLev) == 0x34 && offsetof(EI, usCinnabar) == 0x38 && offsetof(EI, szBuf) == 0x3A
		&& sizeof(EI) == 0x3C && _MAX_MSGSIZE - sizeof(EI) + 1 == 0x3C5, "");
static_assert(sizeof(CMsgEudemonInfo) == 0x42C && offsetof(CMsgEudemonInfoLayout, m_pInfo) == 0x41C, "");
typedef CMsgEudemonChartLayout::INFO	EC;
static_assert(offsetof(EC, idItem) == 0x00 && offsetof(EC, idOwner) == 0x04 && offsetof(EC, setRank) == 0x08 && sizeof(((EC*)0)->setRank) == 17
		&& offsetof(EC, ucOfficialRank) == 0x19 && sizeof(EC) == 0x1C, "");
static_assert(sizeof(CMsgEudemonChart) == 0x420 && offsetof(CMsgEudemonChartLayout, m_pInfo) == 0x41C, "");
typedef CMsgTeamXPLayout::INFO	TX;
static_assert(offsetof(TX, usAction) == 0x00 && offsetof(TX, idUser) == 0x04 && offsetof(TX, dwData) == 0x08
		&& offsetof(TX, nDir) == 0x0C && offsetof(TX, nPosX) == 0x10 && offsetof(TX, nPosY) == 0x14
		&& offsetof(TX, dwStampTimes) == 0x18 && sizeof(TX) == 0x1C, "");
static_assert(sizeof(CMsgTeamXP) == 0x420 && offsetof(CMsgTeamXPLayout, m_pInfo) == 0x41C, "");
#endif

static_assert(_MSG_EUDEMONINFO == 1116 && _MSG_EUDEMONCHART == 1126 && _MSG_TEAMXP == 1119, "");
static_assert(TEAMXP_ASK_JOIN_TEAMXP == 0 && TEAMXP_ANSWER_JOIN_TEAMXP == 1 && TEAMXP_LEAVE_TEAMXP == 2
		&& TEAMXP_KILL_MOMSTER_AMOUNT == 3 && TEAMXP_DISMISS_TEAMXP == 4 && TEAMXP_MOVE_MEMBER == 7 && TEAMXP_TO_LEADER == 8
		&& TEAMXP_MOVE_FAIL == 9 && TEAMXP_OTHER_MAP == 10, "");
static_assert(std::is_same<decltype(((CMsgEudemonInfo*)0)->Create((CEudemon*)0, 1)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgEudemonChart*)0)->Create((CEudemon*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgTeamXP*)0)->Create((OBJID)1, (USHORT)TEAMXP_KILL_MOMSTER_AMOUNT, (DWORD)5)), BOOL>::value, "");

TEST_CLASS(MapGroupMsgEudTests)
{
public:
	TEST_METHOD(TypesAndSubtypes)
	{
		Assert::AreEqual(1116, (int)_MSG_EUDEMONINFO);
		Assert::AreEqual(1126, (int)_MSG_EUDEMONCHART);
		Assert::AreEqual(1119, (int)_MSG_TEAMXP);
		Assert::AreEqual(10, (int)TEAMXP_OTHER_MAP);
	}
};
