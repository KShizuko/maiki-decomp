#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgEudPackage.h"
#include "EudemonFunc.h"
#include "EudemonSyn.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(CEudemonSyn) == 8, "");
#endif

struct CMsgEudPackageMoreLayout : CMsgEudPackage { void SetType(OBJID idType) { m_unMsgType = idType; } };

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgEudPkgMoreTests)
{
public:
	TEST_METHOD(CreateBuildsClientHeader)
	{
		CMsgEudPackage msg;
		Assert::IsTrue(msg.Create(MSGPACKAGE_CHECKOUT, 900001, 0x12345678, MSGPACKAGE_TYPE_EUD_BROOD_PACKAGE) == TRUE);
		Assert::AreEqual((OBJID)1117, msg.GetType());
		Assert::AreEqual(0x70, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)900001, WireDword(msg, 4));
		Assert::AreEqual((BYTE)2, WireByte(msg, 8));
		Assert::AreEqual((BYTE)70, WireByte(msg, 9));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0A));
		Assert::AreEqual((DWORD)0x12345678, WireDword(msg, 0x0E));
	}

	TEST_METHOD(CreateRefusesIdNoneAndSendsTheSize)
	{
		CMsgEudPackage msg;
		Assert::IsTrue(msg.Create(MSGPACKAGE_CHECKIN, ID_NONE, 5, 40) == FALSE);
		Assert::IsTrue(msg.Create(MSGPACKAGE_CHECKIN, 5, ID_NONE, 40) == FALSE);
		Assert::IsTrue(msg.Create(MSGPACKAGE_SPENDEMONEY_STATUS, 77, 1, 100, 0x01020304, 99) == TRUE);
		Assert::AreEqual(0x70, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)77, WireDword(msg, 4));
		Assert::AreEqual((BYTE)8, WireByte(msg, 8));
		Assert::AreEqual((BYTE)100, WireByte(msg, 9));
		Assert::AreEqual((DWORD)0x01020304, WireDword(msg, 0x0A));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x0E));
	}

	TEST_METHOD(CreateWithRecordsCopies2008Records)
	{
		EUDPACKAGE_RECORD rec[2];
		memset(rec, 0, sizeof(rec));
		rec[0].idItem = 11; rec[0].idType = 1070010; rec[0].usPhyAtkMin = 3; rec[0].usRebornTimes = 4; rec[0].i64Exp = 0x100000005LL;
		rec[0].ucLevel = 6; rec[0].usLuck = 7; rec[0].ucDamageType = 8; rec[0].ucTalent[4] = 9; rec[0].usInitMagic = 10;
		rec[0].dwCardID = 12; rec[0].nStarLev = 13; rec[0].nRemainSecs = 14; rec[0].usCinnabar = 15; rec[0].dwRelationship = 16; strcpy(rec[0].szName, "Pet");
		rec[1].idItem = 21;
		CMsgEudPackage msg;
		Assert::IsTrue(msg.Create(MSGPACKAGE_QUERYLIST, 900001, rec, 2, 70, 30) == TRUE);
		Assert::AreEqual(0x10 + 2 * 0x60, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)30, WireDword(msg, 0x0A));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)11, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)1070010, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)3, WireWord(msg, 0x10 + 0x08));
		Assert::AreEqual((WORD)4, WireWord(msg, 0x10 + 0x1A));
		Assert::AreEqual((DWORD)5, WireDword(msg, 0x10 + 0x20));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x10 + 0x24));
		Assert::AreEqual((BYTE)6, WireByte(msg, 0x10 + 0x29));
		Assert::AreEqual((WORD)7, WireWord(msg, 0x10 + 0x2C));
		Assert::AreEqual((BYTE)8, WireByte(msg, 0x10 + 0x2E));
		Assert::AreEqual((BYTE)9, WireByte(msg, 0x10 + 0x33));
		Assert::AreEqual((WORD)10, WireWord(msg, 0x10 + 0x3A));
		Assert::AreEqual((DWORD)12, WireDword(msg, 0x10 + 0x3C));
		Assert::AreEqual((DWORD)13, WireDword(msg, 0x10 + 0x40));
		Assert::AreEqual((DWORD)14, WireDword(msg, 0x10 + 0x44));
		Assert::AreEqual((WORD)15, WireWord(msg, 0x10 + 0x4A));
		Assert::AreEqual((DWORD)16, WireDword(msg, 0x10 + 0x4C));
		Assert::AreEqual(0, strcmp(msg.GetBuf() - 4 + 0x10 + 0x50, "Pet"));
		Assert::AreEqual((DWORD)21, WireDword(msg, 0x10 + 0x60));
		Assert::IsTrue(msg.Create(MSGPACKAGE_QUERYLIST, 1, rec, 51, 70) == FALSE);
	}

	TEST_METHOD(CreateHeadThenAppend)
	{
		EUDPACKAGE_RECORD rec;
		memset(&rec, 0, sizeof(rec));
		rec.idItem = 31;
		CMsgEudPackage msg;
		Assert::IsTrue(msg.CreateHead(MSGPACKAGE_QUERYLIST2, 5, 131));
		Assert::AreEqual(0x10, msg.GetSize() + 4);
		Assert::IsTrue(msg.Append(&rec));
		Assert::IsTrue(msg.Append(&rec));
		Assert::AreEqual(0x10 + 2 * 0x60, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)31, WireDword(msg, 0x10 + 0x60));
	}

	TEST_METHOD(ParseTakesClientBody)
	{
		char buf[0x6C];
		memset(buf, 0, sizeof(buf));
		*(DWORD*)(buf + 0) = 900001;	buf[4] = 1;	buf[5] = 50;	*(DWORD*)(buf + 6) = 0x55;	*(DWORD*)(buf + 0x0A) = 777;
		CMsgEudPackageMoreLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_EUDPACKAGE);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((BYTE)1, WireByte(msg, 8));
		Assert::AreEqual((BYTE)50, WireByte(msg, 9));
		Assert::AreEqual((DWORD)0x55, WireDword(msg, 0x0A));
		Assert::AreEqual((DWORD)777, WireDword(msg, 0x0E));
		msg.SetType(_MSG_EUDPACKAGE - 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
