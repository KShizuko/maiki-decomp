#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "PresentExpBall.h"
#include "QuizData.h"
#include "QuizManager.h"
#include "GameMap.h"
#include "MsgQuiz.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(EXPBALL_INFO) == 0x10, "");
static_assert(offsetof(EXPBALL_INFO, nTimes) == 0 && offsetof(EXPBALL_INFO, idQuiz) == 4 && offsetof(EXPBALL_INFO, nAnswer) == 8
		&& offsetof(EXPBALL_INFO, tSend) == 0x0C, "");
static_assert(sizeof(ANSWER) == 8 && offsetof(ANSWER, bRight) == 4, "");

static_assert(EXPBALL_INTERVAL_SECS == 0x258 && EXPBALL_ANSWER_SECS == 0x1E && EXPBALL_ROUND_SECS == 0x5A && EXPBALL_TRIES == 3, "");
static_assert(EXPBALL_CANDIDATE_MAX == 0xBB8 && EXPBALL_COOLDOWN_TYPE == 8 && EXPBALL_PRIZE_ACTION == 0xF42F4, "");
static_assert(EXPBALL_MAP_EXCLUDE1 == 0x259 && EXPBALL_MAP_EXCLUDE2 == 0x258, "");
static_assert(MAPTYPE_WING_DISABLE == 0x200 && MAPTYPE_BOOTH_ENABLE == 0x10 && (1 << REGION_PK_PROTECTED) == 0x80, "");
static_assert(QUIZDATA_ID_ == 0 && QUIZDATA_QUESTION == 3 && QUIZDATA_ANSWER1 == 4 && QUIZDATA_ANSWER4 == 7 && QUIZDATA_RESULT == 8, "");
static_assert(EXPBALL_IDLE == 0 && EXPBALL_SEND == 1 && EXPBALL_WAIT == 2 && EXPBALL_END == 3, "");

TEST_CLASS(PresentExpBallTests)
{
public:
	TEST_METHOD(ExpballQuizTypes)
	{
		Assert::AreEqual(15, (int)MSGQUIZ_EXPBALL_QUESTION);
		Assert::AreEqual(16, (int)MSGQUIZ_EXPBALL_ANSWER);
		Assert::AreEqual(17, (int)MSGQUIZ_ANSWER_EXPBALL_RESULT);
		Assert::AreEqual(18, (int)MSGQUIZ_EXPBALL_END);
		Assert::AreEqual(20, (int)MSGQUIZ_EXPBALL_MK20);
	}
};
