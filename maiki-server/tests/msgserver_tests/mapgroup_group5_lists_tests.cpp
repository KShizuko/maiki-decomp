#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgMessageList.h"
#include "MsgAdvertList.h"
#include "MsgBeauty.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgMessageListLayout : CMsgMessageList { typedef CMsgMessageList::MSG_Info INFO; using CMsgMessageList::m_pInfo; };
struct CMsgAdvertListLayout : CMsgAdvertList { typedef CMsgAdvertList::MSG_Info INFO; using CMsgAdvertList::m_pInfo; };
struct CMsgBeautyLayout : CMsgBeauty
{
	using CMsgBeauty::m_pInfo;
	BOOL	Make(OBJID idMsg, char* pBuf, DWORD dwSize)	{ m_unMsgType = idMsg; m_unMsgSize = dwSize; return Create(pBuf, dwSize); }
};

#ifdef	NDEBUG
static_assert(sizeof(MESSAGELIST_INFO) == 0x74 && offsetof(MESSAGELIST_INFO, dwIndex) == 4 && offsetof(MESSAGELIST_INFO, idUser) == 8
		&& offsetof(MESSAGELIST_INFO, szName) == 0x0C && offsetof(MESSAGELIST_INFO, dwAddition) == 0x1C && offsetof(MESSAGELIST_INFO, szWords) == 0x20, "");
static_assert(offsetof(CMsgMessageListLayout::INFO, usPart) == 4 && offsetof(CMsgMessageListLayout::INFO, sAmount) == 6
		&& offsetof(CMsgMessageListLayout::INFO, setInfo) == 8 && offsetof(CMsgMessageListLayout, m_pInfo) == 0x41C, "");
static_assert(sizeof(ADVERTLIST_INFO) == 0x78 && offsetof(ADVERTLIST_INFO, dwType) == 4 && offsetof(ADVERTLIST_INFO, dwIndex) == 8
		&& offsetof(ADVERTLIST_INFO, idOwner) == 0x0C && offsetof(ADVERTLIST_INFO, szName) == 0x10 && offsetof(ADVERTLIST_INFO, dwData) == 0x20
		&& offsetof(ADVERTLIST_INFO, szWords) == 0x24, "");
static_assert(offsetof(CMsgAdvertListLayout::INFO, nPage) == 4 && offsetof(CMsgAdvertListLayout::INFO, usPart) == 8
		&& offsetof(CMsgAdvertListLayout::INFO, sAmount) == 0x0A && offsetof(CMsgAdvertListLayout::INFO, setInfo) == 0x0C
		&& offsetof(CMsgAdvertListLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgBeauty::MSG_Info, idMap) == 4 && offsetof(CMsgBeauty::MSG_Info, usPosX) == 8 && offsetof(CMsgBeauty::MSG_Info, usPosY) == 0x0A
		&& offsetof(CMsgBeauty::MSG_Info, dwType) == 0x0C && offsetof(CMsgBeauty::MSG_Info, nAmount) == 0x10 && offsetof(CMsgBeauty::MSG_Info, setInfo) == 0x14
		&& sizeof(CMsgBeauty::BEAUTY_INFO) == 8, "");
static_assert(sizeof(CMsgMessageList) == 0x420 && sizeof(CMsgAdvertList) == 0x420 && sizeof(CMsgBeauty) == 0x420, "");
#endif
static_assert(std::is_same<decltype(((CMsgMessageList*)0)->Create((DWORD)1, (WORD)0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgAdvertList*)0)->Append((const ADVERTLIST_INFO*)0)), bool>::value, "");
static_assert(_MSG_MESSAGELIST == 1128 && _MSG_ADVERTLIST == 1130 && _MSG_NPCSERVER3 == 20003, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static const char*	WireStr(CNetMsg& msg, int nWire)	{ return msg.GetBuf() + nWire - 4; }

TEST_CLASS(MapGroupGroup5ListsTests)
{
public:
	TEST_METHOD(MessageListCreateAndAppendBuildClientBytes)
	{
		CMsgMessageList msg;
		Assert::IsTrue(msg.Create(3, 1));
		Assert::AreEqual((OBJID)1128, msg.GetType());
		Assert::AreEqual(0x0C, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)3, WireDword(msg, 4));
		Assert::AreEqual((WORD)1, WireWord(msg, 8));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0A));

		MESSAGELIST_INFO info;
		memset(&info, 0, sizeof(info));
		info.idMsg = 901; info.dwIndex = 21; info.idUser = 1000777; strcpy(info.szName, "Poster"); info.dwAddition = 5;
		strcpy(info.szWords, "first words");
		Assert::IsTrue(msg.Append(&info));
		info.idMsg = 902; info.dwIndex = 22; strcpy(info.szWords, "second");
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x0C + 0x74*2, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x0A));
		Assert::AreEqual((DWORD)901, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)21, WireWord(msg, 0x0C + 4));
		Assert::AreEqual((DWORD)1000777, WireDword(msg, 0x0C + 8));
		Assert::AreEqual("Poster", WireStr(msg, 0x0C + 0x0C));
		Assert::AreEqual((WORD)5, WireWord(msg, 0x0C + 0x1C));
		Assert::AreEqual("first words", WireStr(msg, 0x0C + 0x20));
		Assert::AreEqual((DWORD)902, WireDword(msg, 0x0C + 0x74));
		Assert::AreEqual((WORD)22, WireWord(msg, 0x0C + 0x74 + 4));
		Assert::AreEqual("second", WireStr(msg, 0x0C + 0x74 + 0x20));
	}

	TEST_METHOD(MessageListSixRecordsFit)
	{
		CMsgMessageList msg;
		Assert::IsTrue(msg.Create(1, 0));
		MESSAGELIST_INFO info;
		memset(&info, 0, sizeof(info));
		for(int i = 0; i < 6; i++)
		{
			info.idMsg = 100 + i;
			Assert::IsTrue(msg.Append(&info));
		}
		Assert::AreEqual(0x0C + 0x74*6, msg.GetSize() + 4);
		Assert::AreEqual((WORD)6, WireWord(msg, 0x0A));
		Assert::AreEqual((DWORD)105, WireDword(msg, 0x0C + 0x74*5));
	}

	TEST_METHOD(AdvertListCreateAndAppendBuildClientBytes)
	{
		CMsgAdvertList msg;
		Assert::IsTrue(msg.Create(7, 0, 2));
		Assert::AreEqual((OBJID)1130, msg.GetType());
		Assert::AreEqual(0x10, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 4));
		Assert::AreEqual((WORD)0, WireWord(msg, 6));
		Assert::AreEqual((DWORD)7, WireDword(msg, 8));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0E));

		ADVERTLIST_INFO info;
		memset(&info, 0, sizeof(info));
		info.id = 3001; info.dwType = 2; info.dwIndex = 61; info.idOwner = 1000888; strcpy(info.szName, "Seller"); info.dwData = 9;
		strcpy(info.szWords, "cheap swords");
		Assert::IsTrue(msg.Append(&info));
		info.id = 3002; info.dwIndex = 62; strcpy(info.szWords, "more");
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x10 + 0x78*2, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)3001, WireDword(msg, 0x10));
		Assert::AreEqual((WORD)61, WireWord(msg, 0x10 + 8));
		Assert::AreEqual((DWORD)1000888, WireDword(msg, 0x10 + 0x0C));
		Assert::AreEqual("Seller", WireStr(msg, 0x10 + 0x10));
		Assert::AreEqual((WORD)9, WireWord(msg, 0x10 + 0x20));
		Assert::AreEqual("cheap swords", WireStr(msg, 0x10 + 0x24));
		Assert::AreEqual((DWORD)3002, WireDword(msg, 0x10 + 0x78));
		Assert::AreEqual((WORD)62, WireWord(msg, 0x10 + 0x78 + 8));
		Assert::AreEqual("more", WireStr(msg, 0x10 + 0x78 + 0x24));
	}

	TEST_METHOD(BeautyParseTakesOnly20003)
	{
		char buf[0x14 + 2*8];
		memset(buf, 0, sizeof(buf));
		DWORD dw = 1000555; memcpy(buf + 0, &dw, 4);
		dw = 1001; memcpy(buf + 4, &dw, 4);
		WORD w = 120; memcpy(buf + 8, &w, 2);
		w = 230; memcpy(buf + 0x0A, &w, 2);
		dw = 7; memcpy(buf + 0x0C, &dw, 4);
		int n = 2; memcpy(buf + 0x10, &n, 4);
		dw = 3011; memcpy(buf + 0x14, &dw, 4); n = 4; memcpy(buf + 0x18, &n, 4);
		dw = 3012; memcpy(buf + 0x1C, &dw, 4); n = 1; memcpy(buf + 0x20, &n, 4);

		CMsgBeautyLayout msg;
		Assert::IsTrue(msg.Make(20003, buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)1000555, msg.m_pInfo->idOwner);
		Assert::AreEqual((OBJID)1001, msg.m_pInfo->idMap);
		Assert::AreEqual((USHORT)120, msg.m_pInfo->usPosX);
		Assert::AreEqual((USHORT)230, msg.m_pInfo->usPosY);
		Assert::AreEqual((DWORD)7, msg.m_pInfo->dwType);
		Assert::AreEqual(2, msg.m_pInfo->nAmount);
		Assert::AreEqual((DWORD)3012, msg.m_pInfo->setInfo[1].dwType);
		Assert::AreEqual(1, msg.m_pInfo->setInfo[1].nAmount);

		CMsgBeautyLayout other;
		Assert::IsTrue(other.Make(20002, buf, sizeof(buf)) == FALSE);
		CMsgBeautyLayout none;
		Assert::IsTrue(none.Make(20003, NULL, 0) == FALSE);
	}
};
