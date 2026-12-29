#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "CppUnitTest.h"
#include "BaseFunc.h"
#include "ActionDefine.h"
#include "TaskDetailData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(ACTION_USER_SETFACE == 1008, "");
static_assert(ACTION_USER_STATUS_CHECK == 1009, "");
static_assert(ACTION_USER_CHANNELTALK == 1011, "");
static_assert(ACTION_USER_GODSTATUS == 1012, "");
static_assert(ACTION_USER_MONSTER_EXPBONUS == 1013, "");
static_assert(ACTION_USER_FACE == 1014, "");
static_assert(ACTION_USER_ELOCK_UNLOCK == 1054, "");
static_assert(ACTION_USER_ELOCK_SET == 1055, "");
static_assert(ACTION_USER_ELOCK_LOCKED == 1056, "");
static_assert(ACTION_USER_ELOCK_EXIST == 1057, "");
static_assert(ACTION_USER_ELOCK_CLEAR == 1058, "");
static_assert(ACTION_USER_CHKOUT_CARD2_MUL == 1059, "");
static_assert(ACTION_USER_TUTOR_BONUS == 1061, "");
static_assert(ACTION_USER_FILELOG == 1085, "");
static_assert(ACTION_USER_TASK_DAYS == 1086, "");
static_assert(ACTION_EUDEMON_CHK_SET == 1503, "");
static_assert(ACTION_EUDEMON_CHK_ERASE == 1504, "");
static_assert(ACTION_EUDEMON_CHK_EGG == 1505, "");
static_assert(ACTION_USER_MK1508 == 1508, "");
static_assert(ACTION_USER_TUTOREXP_GODTIME == 1510, "");
static_assert(ACTION_USER_BUSINESS == 1511, "");
static_assert(ACTION_USER_BUSINESS2 == 1512, "");
static_assert(ACTION_USER_STATUS157 == 1513, "");
static_assert(ACTION_USER_SKILL == 1514, "");
static_assert(ACTION_EUDEMON_CALLOUT_NUM == 1515, "");
static_assert(ACTION_USER_PROVINCE == 1516, "");
static_assert(ACTION_USER_PKGAME_SORT == 1517, "");
static_assert(ACTION_USER_UPLEVTIME == 1518, "");
static_assert(ACTION_USER_VAR_SET == 1521, "");
static_assert(ACTION_USER_VAR_OPE == 1522, "");
static_assert(ACTION_USER_VARSTR_CHK == 1523, "");
static_assert(ACTION_USER_VARSTR_SET == 1524, "");
static_assert(ACTION_USER_PKGAME_ENTER == 1525, "");
static_assert(ACTION_USER_HATCH_BATCH == 1526, "");
static_assert(ACTION_USER_PKMODE == 1527, "");
static_assert(ACTION_USER_GHOSTEXCHG_UPLEV == 1530, "");
static_assert(ACTION_EUDEMON_REVIVE_ALL == 1531, "");
static_assert(ACTION_USER_MAP_POINT == 1532, "");
static_assert(ACTION_EUDEMON_TARGET_ATTR == 1533, "");
static_assert(ACTION_USER_REBORN_HERE == 1535, "");
static_assert(ACTION_USER_TASKDATA_A == 1536, "");
static_assert(ACTION_USER_TASKDATA_B == 1537, "");
static_assert(ACTION_USER_TASKDATA_C == 1538, "");
static_assert(ACTION_USER_MK1539 == 1539, "");
static_assert(ACTION_EUDEMON_COMBINE == 1540, "");
static_assert(ACTION_EUDEMON_ANY_DEAD == 1541, "");
static_assert(ACTION_USER_COOLDOWN8 == 1542, "");
static_assert(ACTION_USER_PKGAME_MK1543 == 1543, "");
static_assert(ACTION_USER_PKGAME_MK1545 == 1545, "");
static_assert(ACTION_USER_AWARD_ITEMTYPE == 1546, "");
static_assert(ACTION_USER_PKBONUS_CHK == 1547, "");
static_assert(ACTION_USER_PKBONUS_SET == 1548, "");
static_assert(ACTION_USER_PKBONUS_DEL == 1549, "");
static_assert(ACTION_USER_PKBONUS_CLAIM == 1550, "");
static_assert(ACTION_USER_SPENDMONEY_ALL == 1551, "");
static_assert(ACTION_USER_PKBONUS_ADD == 1552, "");
static_assert(ACTION_TARGET_ATTR == 1556, "");
static_assert(ACTION_USER_PKITEM_CHK == 1558, "");
static_assert(ACTION_USER_MERGE_FLY == 1559, "");
static_assert(ACTION_USER_LIMIT == 1999 && ACTION_EUDEMON_CHK_SET < ACTION_USER_LIMIT && ACTION_USER_MERGE_FLY < ACTION_USER_LIMIT, "");

namespace msgserver_tests
{
	TEST_CLASS(GameActionCTaskLimits)
	{
	public:
		TEST_METHOD(PhaseCappedAt255)
		{
			Assert::AreEqual(255, AddToTop(250, 10, PHASE_LIMIT));
			Assert::AreEqual(254, AddToTop(250, 4, PHASE_LIMIT));
			Assert::AreEqual(-5, AddToTop(0, -5, PHASE_LIMIT));
		}
		TEST_METHOD(CompleteNumCappedAt65535)
		{
			Assert::AreEqual(65535, AddToTop(65530, 10, COMPLETENUM_LIMIT));
			Assert::AreEqual(65535, AddToTop(0x7FFFFFFF, 1, COMPLETENUM_LIMIT));
			Assert::AreEqual(3, AddToTop(1, 2, COMPLETENUM_LIMIT));
		}
	};
}
