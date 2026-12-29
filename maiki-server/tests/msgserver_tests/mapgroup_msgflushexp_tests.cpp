#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgFlushExp.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgFlushExpLayout : CMsgFlushExp { void SetType(OBJID t) { m_unMsgType = t; } const char* Info() const { return *(char* const*)((const char*)this + 0x41C); } };

static_assert(sizeof(CMsgFlushExp) == 0x420, "");
static_assert(_MSG_FLUSHEXP == 1104 && MSGFLUSHEXP_WEAPONSKILL == 0 && MSGFLUSHEXP_MAGIC == 1 && MSGFLUSHEXP_SKILL == 2, "");

TEST_CLASS(MapGroupMsgFlushExpTests)
{
public:
	TEST_METHOD(FlushExpPointsAtTheBody)
	{
		CMsgFlushExpLayout msg;
		Assert::IsTrue((const void*)msg.Info() == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(FlushExpBuildsTheOwnerFirst)
	{
		CMsgFlushExpLayout msg;
		Assert::IsTrue(msg.Create(MSGFLUSHEXP_MAGIC, 0x1F4C, 0x00012345, 0x77359401) == TRUE);
		Assert::AreEqual((OBJID)_MSG_FLUSHEXP, msg.GetType());
		Assert::AreEqual(0x0C, msg.GetSize());
		const unsigned char want[0x0C] = { 0x01, 0x94, 0x35, 0x77,  0x45, 0x23, 0x01, 0x00,  0x4C, 0x1F,  0x01,  0x00 };
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(FlushExpOwnerDefaultsToNone)
	{
		CMsgFlushExpLayout msg;
		Assert::IsTrue(msg.Create(MSGFLUSHEXP_SKILL, 0x01F5, 77) == TRUE);
		const unsigned char want[0x0C] = { 0x00, 0x00, 0x00, 0x00,  0x4D, 0x00, 0x00, 0x00,  0xF5, 0x01,  0x02,  0x00 };
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(FlushExpParsesOnlyItsType)
	{
		char buf[0x0C];
		memset(buf, 0, sizeof(buf));
		DWORD dwExp = 0x10;		memcpy(buf + 4, &dwExp, 4);
		CMsgFlushExpLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_FLUSHEXP);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::IsTrue(memcmp(msg.Info(), buf, sizeof(buf)) == 0);
		msg.SetType(_MSG_FLUSHEXP + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
