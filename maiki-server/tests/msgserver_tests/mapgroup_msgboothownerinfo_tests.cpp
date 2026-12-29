#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgBoothOwnerInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgBoothOwnerInfoLayout : CMsgBoothOwnerInfo
{
	typedef CMsgBoothOwnerInfo::MSG_Info INFO;
	typedef CMsgBoothOwnerInfo::ENTRY_INFO ENTRY;
	using CMsgBoothOwnerInfo::m_pInfo;
};

typedef CMsgBoothOwnerInfoLayout::INFO	B1;
typedef CMsgBoothOwnerInfoLayout::ENTRY	B2;
static_assert(offsetof(B1, usAction) == 0 && offsetof(B1, usAmount) == 2 && offsetof(B1, idOwner) == 4 && offsetof(B1, setInfo) == 8
		&& sizeof(B1) == 0x10, "");
static_assert(offsetof(B2, idNpc) == 0 && offsetof(B2, dwFlags) == 4 && sizeof(B2) == 8, "");
static_assert(sizeof(MK_BOOTH_ENTRY) == 8, "");
static_assert(sizeof(CMsgBoothOwnerInfo) == 0x420 && offsetof(CMsgBoothOwnerInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_BOOTHOWNERINFO == 2062 && _BOOTHOWNER_USER_BOOTH_INFO == 0 && _BOOTHOWNER_SYN_BOOTH_INFO == 1 && _BOOTHOWNER_SYN_BOOTH_CLEAR == 2, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgBoothOwnerInfoTests)
{
public:
	TEST_METHOD(BoothOwnerInfoBuildsTheFrameClientReads)
	{
		CMsgBoothOwnerInfo msg;
		Assert::IsTrue(msg.Create(_BOOTHOWNER_SYN_BOOTH_INFO, 0x2711));
		Assert::AreEqual((OBJID)2062, msg.GetType());
		Assert::AreEqual(0x0C, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)0x2711, WireDword(msg, 0x08));

		MK_BOOTH_ENTRY entry;
		memset(&entry, 0xCC, sizeof(entry));
		entry.id = 0x1E8481; entry.btFlags = 3;
		Assert::IsTrue(msg.Append(&entry));
		entry.id = 0x1E8482; entry.btFlags = 1;
		Assert::IsTrue(msg.Append(&entry));
		Assert::AreEqual(0x0C + 2 * 8, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)0x1E8481, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)0x1E8482, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x18));
	}

	TEST_METHOD(BoothOwnerInfoClearIsTheHeadAlone)
	{
		CMsgBoothOwnerInfo msg;
		Assert::IsTrue(msg.Create(_BOOTHOWNER_SYN_BOOTH_CLEAR, 7));
		Assert::AreEqual(0x0C, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x08));
	}
};
