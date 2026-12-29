#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "NetMsg.h"
#include "Npc.h"
#include "MsgNpcAdvert.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgNpcAdvertLayout : CMsgNpcAdvert { typedef CMsgNpcAdvert::MSG_Info INFO; using CMsgNpcAdvert::m_pInfo; using CMsgNpcAdvert::m_StrPacker; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgNpcAdvertLayout::INFO	AD;

static_assert(offsetof(AD, usAction) == 0x00 && sizeof(((AD*)0)->usAction) == 2, "");
static_assert(offsetof(AD, idNpc) == 0x04 && offsetof(AD, dwData) == 0x08, "");
static_assert(offsetof(AD, szBuf) == 0x0C && sizeof(AD) == 0x10, "");
static_assert(sizeof(CMsgNpcAdvert) == 0x42C && offsetof(CMsgNpcAdvertLayout, m_pInfo) == 0x41C && offsetof(CMsgNpcAdvertLayout, m_StrPacker) == 0x420, "");
static_assert(_MSG_NPCADVERT == 1043, "");
static_assert(MSG_AD_HIRE_POS == 1 && MSG_AD_QUERY_POS == 2 && MSG_AD_UPDATE_CONTENT == 3 && MSG_AD_FETCH_INCOME == 4 && MSG_AD_QUERY_INCOME == 5
		&& MSG_AD_QUERY_CONTENT == 6 && MSG_AD_LOOK_POS == 7, "");
static_assert(NPCINCOMEDATA_INCOME_MONEY == 5 && NPCINCOMEDATA_INCOME_EMONEY == 6, "");

TEST_CLASS(MapGroupMsgNpcAdvertTests)
{
public:
	TEST_METHOD(NpcAdvertPointsAtTheBody)
	{
		CMsgNpcAdvertLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
		Assert::AreEqual(1U, msg.m_StrPacker.GetSize());
	}

	TEST_METHOD(NpcAdvertAnswerWithText)
	{
		CMsgNpcAdvertLayout msg;
		Assert::IsTrue(msg.Create(MSG_AD_QUERY_POS, 0x000186A1, 0x00012345, "30 5") == TRUE);
		Assert::AreEqual((OBJID)1043, msg.GetType());
		unsigned char want[0x0C + 1 + 5];
		memset(want, 0, sizeof(want));
		want[0x00] = 2;
		want[0x04] = 0xA1;	want[0x05] = 0x86;	want[0x06] = 0x01;
		want[0x08] = 0x45;	want[0x09] = 0x23;	want[0x0A] = 0x01;
		want[0x0C] = 1;		want[0x0D] = 4;		memcpy(want + 0x0E, "30 5", 4);
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
		Assert::AreEqual(0x0F + 6, (int)msg.GetSize());
	}

	TEST_METHOD(NpcAdvertAnswerWithoutText)
	{
		CMsgNpcAdvertLayout msg;
		Assert::IsTrue(msg.Create(MSG_AD_HIRE_POS, 7, 100) == TRUE);
		Assert::AreEqual(0x10, (int)msg.GetSize());
		Assert::AreEqual(0, (int)(unsigned char)msg.GetBuf()[0x0C]);
	}

	TEST_METHOD(NpcAdvertListOfTexts)
	{
		CMsgNpcAdvertLayout msg;
		Assert::IsTrue(msg.Create((USHORT)0) == FALSE);
		Assert::IsTrue(msg.Create((USHORT)0, 1, 2) == FALSE);
		Assert::IsTrue(msg.Create((USHORT)MSG_AD_QUERY_CONTENT) == TRUE);
		Assert::AreEqual(0x10, (int)msg.GetSize());
		Assert::IsTrue(msg.AppendStr(NULL) == FALSE);
		Assert::IsTrue(msg.AppendStr("7 0 0 ") == TRUE);
		Assert::IsTrue(msg.AppendStr("8 2 A b") == TRUE);
		Assert::AreEqual((OBJID)0, msg.m_pInfo->idNpc);
		Assert::AreEqual((DWORD)0, msg.m_pInfo->dwData);
		unsigned char want[1 + 7 + 8] = { 2, 6, '7', ' ', '0', ' ', '0', ' ', 7, '8', ' ', '2', ' ', 'A', ' ', 'b' };
		Assert::IsTrue(memcmp(msg.GetBuf() + 0x0C, want, sizeof(want)) == 0);
		Assert::AreEqual(0x0F + (int)sizeof(want), (int)msg.GetSize());
	}

	TEST_METHOD(NpcAdvertParsesOnlyItsType)
	{
		char buf[0x10];
		memset(buf, 0, sizeof(buf));
		buf[0] = 5;
		CMsgNpcAdvertLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_NPCADVERT);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual(5, (int)msg.m_pInfo->usAction);
		msg.SetType(_MSG_NPCADVERT + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
