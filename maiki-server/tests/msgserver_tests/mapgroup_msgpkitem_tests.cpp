#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgPKItem.h"
#include "MsgName.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgPKItemLayout : CMsgPKItem { typedef CMsgPKItem::MSG_Info INFO; using CMsgPKItem::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgPKItemLayout::INFO	PI;
typedef PKITEM_MSG_INFO			PR;

static_assert(offsetof(PI, idUser) == 0x00 && offsetof(PI, usAction) == 0x04 && offsetof(PI, dwData) == 0x08, "");
static_assert(offsetof(PI, usAmount) == 0x0C && sizeof(((PI*)0)->usAmount) == 2 && offsetof(PI, dwParam) == 0x0C && sizeof(((PI*)0)->dwParam) == 4, "");
static_assert(offsetof(PI, setInfo) == 0x10 && sizeof(PI) == 0x84, "");
static_assert(sizeof(CMsgPKItem) == 0x420 && offsetof(CMsgPKItemLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_PKITEM == 1142, "");
static_assert(sizeof(PR) == 0x74 && offsetof(PR, id) == 0x00 && offsetof(PR, idItem) == 0x04 && offsetof(PR, dwType) == 0x08, "");
static_assert(offsetof(PR, usAmount) == 0x0C && offsetof(PR, usAmountLimit) == 0x0E, "");
static_assert(offsetof(PR, ucIdent) == 0x10 && offsetof(PR, ucGem1) == 0x11 && offsetof(PR, ucGem2) == 0x12 && offsetof(PR, ucMagic1) == 0x13
		&& offsetof(PR, ucMagic2) == 0x14 && offsetof(PR, ucMagic3) == 0x15, "");
static_assert(offsetof(PR, nData) == 0x18 && offsetof(PR, dwLocked) == 0x1C && offsetof(PR, dwWarGhostExp) == 0x20 && offsetof(PR, dwGemAtkType) == 0x24
		&& offsetof(PR, dwAvailabeTime) == 0x28, "");
static_assert(offsetof(PR, ucEudemonAttack1) == 0x2C && offsetof(PR, ucEudemonAttack4) == 0x2F && offsetof(PR, ucSpecialEffect) == 0x30
		&& offsetof(PR, ucMonopoly) == 0x31, "");
static_assert(offsetof(PR, szForgeName) == 0x32 && offsetof(PR, szName) == 0x42 && sizeof(((PR*)0)->szName) == 16, "");
static_assert(offsetof(PR, idBeHunter) == 0x54 && offsetof(PR, szBeHunter) == 0x58 && sizeof(((PR*)0)->szBeHunter) == 16, "");
static_assert(offsetof(PR, nPassDays) == 0x68 && offsetof(PR, nEMoney) == 0x6C && offsetof(PR, nBonus) == 0x70, "");
static_assert(MSG_PK_ITEM_TYPE_QUERY_ITEM == 1 && MSG_PK_ITEM_TYPE_QUERY_DESTROY == 2 && MSG_PK_ITEM_TYPE_QUERY_ITEM_EX == 3 && MSG_PK_ITEM_TYPE_QUERY_DESTROY_EX == 4
		&& MSG_PK_ITEM_TYPE_QUERY_SIZE == 5 && MSG_PK_ITEM_TYPE_REDEEM == 6 && MSG_PK_ITEM_TYPE_PRIZE == 7 && MSG_PK_ITEM_TYPE_TIMEOUT == 8, "");
static_assert(NAMEACT_PK_ITEM_EMONEY == 0x106 && NAMEACT_PK_ITEM_EMONEY_EX == 0x108 && NAMEACT_PK_ITEM_DESTORY_ITEM == 0x109 && NAMEACT_PK_ITEM_DESTORY_ITEM_EX == 0x10A, "");

TEST_CLASS(MapGroupMsgPKItemTests)
{
public:
	TEST_METHOD(PKItemPointsAtTheBody)
	{
		CMsgPKItemLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(PKItemAnswer)
	{
		CMsgPKItemLayout msg;
		Assert::IsTrue(msg.Create(MSG_PK_ITEM_TYPE_QUERY_SIZE, 2, 0x00010203, 0x04050607) == TRUE);
		Assert::AreEqual((OBJID)_MSG_PKITEM, msg.GetType());
		Assert::AreEqual(0x84, msg.GetSize());
		unsigned char want[0x84];
		memset(want, 0, sizeof(want));
		want[0x00] = 2;		want[0x04] = 5;
		want[0x08] = 3;		want[0x09] = 2;		want[0x0A] = 1;
		want[0x0C] = 7;		want[0x0D] = 6;		want[0x0E] = 5;		want[0x0F] = 4;
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);

		Assert::IsTrue(msg.Create(MSG_PK_ITEM_TYPE_REDEEM, 0x11, 0x22) == TRUE);
		memset(want, 0, sizeof(want));
		want[0x00] = 0x11;	want[0x04] = 6;		want[0x08] = 0x22;
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(PKItemList)
	{
		PKITEM_MSG_INFO set[2];
		for(int i = 0; i < (int)sizeof(set); i++)
			((unsigned char*)set)[i] = (unsigned char)(i*7 + 1);
		CMsgPKItemLayout msg;
		Assert::IsTrue(msg.Create(MSG_PK_ITEM_TYPE_QUERY_DESTROY, 0x01020304, set, 2, 0x55) == TRUE);
		Assert::AreEqual((OBJID)_MSG_PKITEM, msg.GetType());
		Assert::AreEqual(0x10 + 2*0x74, msg.GetSize());
		unsigned char want[0x10];
		memset(want, 0, sizeof(want));
		want[0x00] = 4;		want[0x01] = 3;		want[0x02] = 2;		want[0x03] = 1;
		want[0x04] = 2;		want[0x08] = 0x55;	want[0x0C] = 2;
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
		Assert::IsTrue(memcmp(msg.GetBuf() + 0x10, set, sizeof(set)) == 0);

		Assert::IsTrue(msg.Create(MSG_PK_ITEM_TYPE_QUERY_ITEM, 1, set, 0, 0) == TRUE);
		Assert::AreEqual(0x10, msg.GetSize());
		Assert::AreEqual(0, (int)msg.GetBuf()[0x10]);
	}

	TEST_METHOD(PKItemParsesOnlyItsType)
	{
		char buf[0x84];
		memset(buf, 0, sizeof(buf));
		buf[0x04] = 2;	buf[0x08] = 1;	buf[0x0C] = 4;
		CMsgPKItemLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_PKITEM);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual(2, (int)msg.m_pInfo->usAction);
		Assert::AreEqual((DWORD)1, msg.m_pInfo->dwData);
		Assert::AreEqual((DWORD)4, msg.m_pInfo->dwParam);
		msg.SetType(_MSG_PKITEM + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
