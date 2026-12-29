#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgDialog.h"
#include "MsgPlayerTask.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgTaskMoreTests)
{
public:
	TEST_METHOD(DialogTextBuildsClientBytes)
	{
		CMsgDialog msg;
		Assert::IsTrue(msg.Create(MSGDIALOG_LINK, "Hello", 3, 1) != FALSE);
		Assert::AreEqual((OBJID)_MSG_DIALOG, msg.GetType());
		Assert::AreEqual(0x0F + 1 + 1 + 5, msg.GetSize() + 4);
		Assert::AreEqual((WORD)0, WireWord(msg, 4));
		Assert::AreEqual((WORD)0, WireWord(msg, 6));
		Assert::AreEqual((WORD)1, WireWord(msg, 8));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x0A));
		Assert::AreEqual((BYTE)MSGDIALOG_LINK, WireByte(msg, 0x0B));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x0C));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x0D));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x0E - 4, "Hello", 5));
	}

	TEST_METHOD(DialogPictureBuildsClientBytes)
	{
		CMsgDialog msg;
		Assert::IsTrue(msg.Create(MSGDIALOG_PIC, 10, 20, 31, 2) != FALSE);
		Assert::AreEqual((WORD)10, WireWord(msg, 4));
		Assert::AreEqual((WORD)20, WireWord(msg, 6));
		Assert::AreEqual((WORD)31, WireWord(msg, 8));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x0A));
		Assert::AreEqual((BYTE)4, WireByte(msg, 0x0B));
		Assert::AreEqual(0x0F + 1, msg.GetSize() + 4);
	}

	TEST_METHOD(DialogCreateWritesTheThirdArgument)
	{
		CMsgDialog msg;
		Assert::IsTrue(msg.Create(MSGDIALOG_CREATE, 5, 7) != FALSE);
		Assert::AreEqual((WORD)7, WireWord(msg, 8));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x0A));
		Assert::AreEqual((BYTE)MSGDIALOG_CREATE, WireByte(msg, 0x0B));
		Assert::AreEqual((WORD)0, WireWord(msg, 4));
	}

	TEST_METHOD(DialogParsesTheClientAnswer)
	{
		char buf[0x20] = {0};
		buf[0x06] = 2;
		buf[0x07] = 101;
		buf[0x08] = 1;
		buf[0x09] = 3;
		memcpy(buf + 0x0A, "abc", 3);
		CMsgDialog msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) != FALSE);
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x0A));
		Assert::AreEqual((BYTE)101, WireByte(msg, 0x0B));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x0C));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x0E - 4, "abc", 3));
	}

	TEST_METHOD(PlayerTaskParseChecksTheType)
	{
		CMsgPlayerTask src;
		char buf[0x40] = {0};
		Assert::IsTrue(src.Create(buf, sizeof(buf)) == FALSE);
		Assert::IsTrue(src.Create((char*)NULL, (DWORD)0) == FALSE);
	}
};
