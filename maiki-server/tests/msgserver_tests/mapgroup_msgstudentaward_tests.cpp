#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "User.h"
#include "NetMsg.h"
#include "Msg1038.h"
#include "MsgStudentAwardList.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsg1038Layout : CMsg1038 { typedef CMsg1038::MSG_Info INFO; using CMsg1038::m_pInfo; };
struct CMsgStudentAwardListLayout : CMsgStudentAwardList { typedef CMsgStudentAwardList::MSG_Info INFO; using CMsgStudentAwardList::m_pInfo; };

static_assert(offsetof(TUTORCONTRI_INFO, nType) == 0x00 && offsetof(TUTORCONTRI_INFO, idStudent) == 0x04 && offsetof(TUTORCONTRI_INFO, szName) == 0x08
		&& offsetof(TUTORCONTRI_INFO, nUplevTime) == 0x18 && offsetof(TUTORCONTRI_INFO, nGodTime) == 0x1C && offsetof(TUTORCONTRI_INFO, nRebornTimes) == 0x20
		&& sizeof(TUTORCONTRI_INFO) == 0x24, "");

typedef CMsg1038Layout::INFO	M8;
static_assert(offsetof(M8, dwType) == 0x00 && offsetof(M8, idStudent) == 0x04 && offsetof(M8, szName) == 0x08 && offsetof(M8, dwLookFace) == 0x18
		&& offsetof(M8, dwUplevTime) == 0x1C && offsetof(M8, usGodTime) == 0x20 && offsetof(M8, usRebornTimes) == 0x22 && sizeof(M8) == 0x24, "");
static_assert(sizeof(CMsg1038) == 0x420 && offsetof(CMsg1038Layout, m_pInfo) == 0x41C, "");
static_assert(_MSG_1038 == 1038, "");

static_assert(offsetof(StudentAward0_t, dwType) == 0x00 && offsetof(StudentAward0_t, idStudent) == 0x04 && offsetof(StudentAward0_t, szName) == 0x08
		&& offsetof(StudentAward0_t, dwUplevTime) == 0x18 && offsetof(StudentAward0_t, dwGodTime) == 0x1C && offsetof(StudentAward0_t, dwRebornTimes) == 0x20
		&& offsetof(StudentAward0_t, dwLookFace) == 0x24 && sizeof(StudentAward0_t) == 0x28, "");
typedef CMsgStudentAwardListLayout::INFO	M9;
static_assert(offsetof(M9, usType) == 0x00 && offsetof(M9, usAmount) == 0x02 && offsetof(M9, setAward) == 0x04, "");
static_assert(sizeof(CMsgStudentAwardList) == 0x420 && offsetof(CMsgStudentAwardListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_STUDENTAWARDLIST == 1039 && STUDENTAWARDLIST_CONTRI == 1, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static const char*	WireStr(CNetMsg& msg, int nWire)	{ return msg.GetBuf() + nWire - 4; }

static TUTORCONTRI_INFO MakeInfo(int nType, OBJID id, const char* pszName, int nUplev, int nGod, int nReborn)
{
	TUTORCONTRI_INFO info;
	memset(&info, 0xCC, sizeof(info));
	info.nType = nType;	info.idStudent = id;	strcpy(info.szName, pszName);
	info.nUplevTime = nUplev;	info.nGodTime = nGod;	info.nRebornTimes = nReborn;
	return info;
}

TEST_CLASS(MapGroupMsgStudentAwardTests)
{
public:

	TEST_METHOD(Msg1038BuildsTheFrameClientReads)
	{
		CMsg1038 msg;
		TUTORCONTRI_INFO info = MakeInfo(1, 0x1000AB, "student", 0x12345678, 0x00010203, 0x00040005);
		Assert::IsTrue(msg.Create(&info, 0x2711));
		Assert::AreEqual((OBJID)1038, msg.GetType());
		Assert::AreEqual(0x28, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)0x1000AB, WireDword(msg, 0x08));
		Assert::AreEqual(0, strcmp("student", WireStr(msg, 0x0C)));
		Assert::AreEqual((DWORD)0x2711, WireDword(msg, 0x1C));
		Assert::AreEqual((DWORD)0x12345678, WireDword(msg, 0x20));
		Assert::AreEqual((WORD)0x0203, WireWord(msg, 0x24));
		Assert::AreEqual((WORD)0x0005, WireWord(msg, 0x26));
		for(int i = 0x0C + 8; i < 0x1C; i++)
			Assert::AreEqual((char)0, WireStr(msg, i)[0]);
	}

	TEST_METHOD(StudentAwardListBuildsTheFrameClientReads)
	{
		CMsgStudentAwardList msg;
		Assert::IsTrue(msg.Create((USHORT)STUDENTAWARDLIST_CONTRI));
		Assert::AreEqual((OBJID)1039, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x06));

		TUTORCONTRI_INFO a = MakeInfo(0, 0x1000AB, "first", 10, 20, 30);
		TUTORCONTRI_INFO b = MakeInfo(1, 0x1000AC, "second", 11, 21, 31);
		Assert::IsTrue(msg.Append(&a, 0x2711));
		Assert::IsTrue(msg.Append(&b, 0));
		Assert::AreEqual(8 + 2 * 0x28, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x06));
		const int r0 = 8, r1 = 8 + 0x28;
		Assert::AreEqual((DWORD)0, WireDword(msg, r0 + 0x00));
		Assert::AreEqual((DWORD)0x1000AB, WireDword(msg, r0 + 0x04));
		Assert::AreEqual(0, strcmp("first", WireStr(msg, r0 + 0x08)));
		Assert::AreEqual((DWORD)10, WireDword(msg, r0 + 0x18));
		Assert::AreEqual((DWORD)20, WireDword(msg, r0 + 0x1C));
		Assert::AreEqual((DWORD)30, WireDword(msg, r0 + 0x20));
		Assert::AreEqual((DWORD)0x2711, WireDword(msg, r0 + 0x24));
		Assert::AreEqual((DWORD)1, WireDword(msg, r1 + 0x00));
		Assert::AreEqual((DWORD)0x1000AC, WireDword(msg, r1 + 0x04));
		Assert::AreEqual(0, strcmp("second", WireStr(msg, r1 + 0x08)));
		Assert::AreEqual((DWORD)31, WireDword(msg, r1 + 0x20));
		Assert::AreEqual((DWORD)0, WireDword(msg, r1 + 0x24));
	}

	TEST_METHOD(StudentAwardListHoldsTwentyFiveRecords)
	{
		CMsgStudentAwardList msg;
		Assert::IsTrue(msg.Create((USHORT)STUDENTAWARDLIST_CONTRI));
		TUTORCONTRI_INFO a = MakeInfo(0, 1, "x", 1, 2, 3);
		for(int i = 0; i < 25; i++)
			Assert::IsTrue(msg.Append(&a, 0));
		Assert::IsFalse(msg.Append(&a, 0));
		Assert::AreEqual((WORD)25, WireWord(msg, 0x06));
		Assert::AreEqual(4 + 25 * 0x28, msg.GetSize());
	}
};
