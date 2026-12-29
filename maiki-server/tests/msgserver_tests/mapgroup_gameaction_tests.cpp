#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "GameAction.h"
#include "ActionDefine.h"
#include "TaskDetailData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(PARAM_DATE_STAMP)-1 == 10 && sizeof(PARAM_TIME)-1 == 4 && sizeof(ACCEPT_STR_)-1 == 6, "");
static_assert(sizeof(PARA_ITER_RAND) == 10 && sizeof(PARA_ITER_TIME_NUM)-1 == 13 && sizeof(PARA_ITER_TIME_STR)-1 == 13, "");
static_assert(sizeof(PARA_ITER_EMONEY)-1 == 11 && sizeof(PARA_STUDENT_GODTIME_)-1 == 15 && sizeof(PARA_ALLY_SYN_ID_)-1 == 11, "");
static_assert(sizeof(PARA_PKPUNISH_TARGET_NAME)-1 == 20 && sizeof(PARA_PKPUNISH_HUNTER_NAME)-1 == 20 && sizeof(PARA_PKPUNISH_BONUS_MONEY)-1 == 20, "");
static_assert(sizeof(PARA_PKPUNISH_BONUS_NUM)-1 == 18 && sizeof(PARA_PKPUNISH_PK_VALUE)-1 == 17 && sizeof(PARA_TARGET_NAME)-1 == 11, "");
static_assert(sizeof(PARA_ITER_VAR_DATA)-1 == 13 && sizeof(PARA_ITER_VAR_STR)-1 == 12 && sizeof(PARA_PKGAME_USER_KILL)-1 == 16, "");
static_assert(sizeof(PARA_PKGAME_USER_BALANCE_EXP)-1 == 23 && sizeof(PARA_BUSINESS_DAYS)-1 == 13, "");
static_assert(sizeof(PARA_NPC_MAXLIFE)-1 == 11 && sizeof(PARA_ITEM_ID)-1 == 7, "");
static_assert(sizeof(TASKDETAILDATA_TASKBEGINTIME)-1 == 3, "");
static_assert(ACTION_VIP_FIRST == 5000 && ACTION_VIP_LIMIT == 5002 && ACTION_ITEMTARGET_FIRST == 6000 && ACTION_ITEMTARGET_LIMIT == 6999, "");
static_assert(ACTION_FAMILY_FIRST == 3500 && ACTION_FAMILY_LIMIT == 3599 && ACTION_MAGIC_FIRST == 4000 && ACTION_MAGIC_LIMIT == 4099, "");
static_assert(ACTION_ITEMTARGET_CHECKTYPE == 6001 && ACTION_ITEMTARGET_MAKEHOLE == 6004 && ACTION_MAP_MOVEUSER_RECT == 315, "");
static_assert(ACTION_PROMPT_TEXT == 130 && ACTION_PROMPT_CREATE == 131 && ACTION_MENUPWDEDIT == 105 && ACTION_MENUDIGITALEDIT == 106 && ACTION_QUIZ == 127, "");
static_assert(ACTION_NPC_ACCEPT_EQUAL == 217 && ACTION_NPC_LOCKCLEAR_DEL == 229 && ACTION_NPC_REPAIR_SYNFLAG == 221, "");

namespace
{
	void	Replace(char* szOut, const char* szIn, LPCTSTR pszAccept = NULL)
	{
		CGameAction* pAction = CGameAction::CreateNew(MSGPORT_MAPGROUP_FIRST);
		pAction->ReplaceAttrStr(szOut, szIn, NULL, NULL, NULL, pszAccept);
		pAction->Release();
	}
}

TEST_CLASS(GameActionAReplaceAttrStrTests)
{
public:
	TEST_METHOD(TextWithoutPercentIsCopied)
	{
		char szOut[1024] = "";
		Replace(szOut, "hello world");
		Assert::AreEqual("hello world", szOut);
	}
	TEST_METHOD(DoublePercentWritesOneAndSkipsTwo)
	{
		char szOut[1024] = "";
		Replace(szOut, "a%%bc");
		Assert::AreEqual("a%c", szOut);
	}
	TEST_METHOD(UnknownTokenDropsThePercent)
	{
		char szOut[1024] = "";
		Replace(szOut, "x%nosuch y");
		Assert::AreEqual("xnosuch y", szOut);
	}
	TEST_METHOD(AcceptWordsFromTheAnswer)
	{
		char szOut[1024] = "";
		Replace(szOut, "[%accept1]", "one two three");
		Assert::AreEqual("[two]", szOut);
		Replace(szOut, "[%accept3]", "one two three");
		Assert::AreEqual("[]", szOut);
		Replace(szOut, "[%accept0]");
		Assert::AreEqual("[(err)]", szOut);
	}
	TEST_METHOD(AcceptIndexAboveThreeIsNoToken)
	{
		char szOut[1024] = "";
		Replace(szOut, "%accept4", "a b c d e");
		Assert::AreEqual("accept4", szOut);
	}
	TEST_METHOD(WidthPadsWithSpaces)
	{
		char szOut[1024] = "";
		Replace(szOut, "%6accept0|", "ab");
		Assert::AreEqual("ab    |", szOut);
		Replace(szOut, "%1accept0|", "abc");
		Assert::AreEqual("abc|", szOut);
	}
};
