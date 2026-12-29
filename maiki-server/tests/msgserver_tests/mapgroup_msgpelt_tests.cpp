#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgPelt.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgPeltLayout : CMsgPelt { typedef CMsgPelt::MSG_Info INFO; using CMsgPelt::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgPeltLayout::INFO	PT;

static_assert(offsetof(PT, idRole) == 0x00 && offsetof(PT, usPosX) == 0x04 && offsetof(PT, usPosY) == 0x06, "");
static_assert(offsetof(PT, usCount) == 0x08 && offsetof(PT, ucMode) == 0x0A && offsetof(PT, ucReserved) == 0x0B, "");
static_assert(offsetof(PT, usEndX) == 0x0C && offsetof(PT, usEndY) == 0x0E && offsetof(PT, setDir) == 0x10, "");
static_assert(sizeof(CMsgPelt) == 0x420 && offsetof(CMsgPeltLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_PELT == 3007, "");

TEST_CLASS(MapGroupMsgPeltTests)
{
public:
	TEST_METHOD(PeltParsesOnlyItsType)
	{
		char buf[0x13 + 3];
		memset(buf, 0, sizeof(buf));
		DWORD idRole = 0x1234;	memcpy(buf + 0, &idRole, 4);
		WORD usCount = 3;		memcpy(buf + 8, &usCount, 2);
		buf[0x10] = 2; buf[0x11] = 3; buf[0x12] = 4;
		CMsgPeltLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_PELT);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)0x1234, msg.m_pInfo->idRole);
		Assert::AreEqual((USHORT)3, msg.m_pInfo->usCount);
		Assert::AreEqual((UCHAR)4, msg.m_pInfo->setDir[2]);
	}
};
