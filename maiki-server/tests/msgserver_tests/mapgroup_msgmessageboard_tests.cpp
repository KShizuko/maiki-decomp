#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "NetMsg.h"
#include "MsgMessageBoard.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

typedef CMsgMessageBoard::MSG_Info	MB;

static_assert(offsetof(MB, usIndex) == 0 && offsetof(MB, usChannel) == 2 && offsetof(MB, ucAction) == 4 && offsetof(MB, szBuf) == 5, "");
static_assert(sizeof(CMsgMessageBoard) == 0x42C && offsetof(CMsgMessageBoard, m_pInfo) == 0x41C && offsetof(CMsgMessageBoard, m_StrPacker) == 0x420, "");
static_assert(_MSG_MESSAGEBOARD == 1111 && _TXTATR_MSG_SYN == 2204, "");
static_assert(MESSAGEBOARD_DEL == 1 && MESSAGEBOARD_GETLIST == 2 && MESSAGEBOARD_LIST == 3 && MESSAGEBOARD_GETWORDS == 4, "");

TEST_CLASS(MapGroupMsgMessageBoardTests)
{
public:
	TEST_METHOD(MessageBoardPointsAtTheBody)
	{
		CMsgMessageBoard msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(MessageBoardParseHasNoTypeTest)
	{
		char buf[6] = { 0x05, 0x00, (char)0x9C, 0x08, 2, 0 };
		CMsgMessageBoard msg;
		Assert::IsTrue(msg.Create(NULL, sizeof(buf)) == FALSE);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((int)5, (int)msg.m_pInfo->usIndex);
		Assert::AreEqual((int)_TXTATR_MSG_SYN, (int)msg.m_pInfo->usChannel);
		Assert::AreEqual((int)MESSAGEBOARD_GETLIST, (int)msg.m_pInfo->ucAction);
	}
};
