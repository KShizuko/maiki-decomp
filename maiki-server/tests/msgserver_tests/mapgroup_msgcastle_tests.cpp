#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgCastle.h"
#include "MsgCastleBuild.h"
#include "MsgCastleItem.h"
#include "MsgCastleItemPackage.h"
#include "MsgCastleLandInfo.h"
#include "MsgCastleAttrib.h"
#include "CastleLandPointMgr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgCastleLayout : CMsgCastle { typedef CMsgCastle::MSG_Info INFO; using CMsgCastle::m_pInfo; };
struct CMsgCastleBuildLayout : CMsgCastleBuild { typedef CMsgCastleBuild::MSG_Info INFO; using CMsgCastleBuild::m_pInfo; };
struct CMsgCastleItemLayout : CMsgCastleItem { typedef CMsgCastleItem::MSG_Info INFO; using CMsgCastleItem::m_pInfo; };
struct CMsgCastleItemPackageLayout : CMsgCastleItemPackage { typedef CMsgCastleItemPackage::MSG_Info INFO; using CMsgCastleItemPackage::m_pInfo; };
struct CMsgCastleLandInfoLayout : CMsgCastleLandInfo { typedef CMsgCastleLandInfo::MSG_Info INFO; using CMsgCastleLandInfo::m_pInfo; using CMsgCastleLandInfo::m_StrPacker; };
struct CMsgCastleAttribLayout : CMsgCastleAttrib { typedef CMsgCastleAttrib::MSG_Info INFO; using CMsgCastleAttrib::m_pInfo; };

typedef CMsgCastleLayout::INFO	C1;
static_assert(offsetof(C1, idCastle) == 0x00 && offsetof(C1, szName) == 0x04 && offsetof(C1, idCopyMapDoc) == 0x14 && offsetof(C1, ucType) == 0x18
		&& offsetof(C1, ucLevel) == 0x19 && offsetof(C1, ucRelation) == 0x1A && offsetof(C1, ucConfig2005) == 0x1B && offsetof(C1, dwHappiness) == 0x1C
		&& offsetof(C1, idOwner) == 0x20 && offsetof(C1, dwEudTotalStar) == 0x24 && offsetof(C1, dwPopulation) == 0x28 && offsetof(C1, dwMaxPopulation) == 0x2C
		&& offsetof(C1, dwFood) == 0x30 && offsetof(C1, dwMaxFood) == 0x34 && offsetof(C1, ucCountTime) == 0x38 && offsetof(C1, ucBuildOperTimes) == 0x39
		&& sizeof(C1) == 0x3C, "");
static_assert(sizeof(CMsgCastle) == 0x420 && offsetof(CMsgCastleLayout, m_pInfo) == 0x41C, "");
typedef CMsgCastleBuildLayout::INFO	C2;
static_assert(offsetof(C2, dwData1) == 0x00 && offsetof(C2, setData) == 0x04 && sizeof(C2) == 0x5C, "");
static_assert(sizeof(CMsgCastleBuild) == 0x420 && offsetof(CMsgCastleBuildLayout, m_pInfo) == 0x41C, "");
typedef CMsgCastleItemLayout::INFO	C3;
static_assert(offsetof(C3, idMap) == 0x00 && offsetof(C3, idItem) == 0x04 && offsetof(C3, usOperType) == 0x08 && offsetof(C3, usBuildType) == 0x0A
		&& offsetof(C3, usPosX) == 0x0C && offsetof(C3, usPosY) == 0x0E && sizeof(C3) == 0x10, "");
static_assert(sizeof(CMsgCastleItem) == 0x420 && offsetof(CMsgCastleItemLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(CastleItemInfo_t, id) == 0x00 && offsetof(CastleItemInfo_t, idMap) == 0x04 && offsetof(CastleItemInfo_t, usBuildType) == 0x08
		&& offsetof(CastleItemInfo_t, usPosX) == 0x0A && offsetof(CastleItemInfo_t, usPosY) == 0x0C && offsetof(CastleItemInfo_t, usJoinDate) == 0x0E
		&& offsetof(CastleItemInfo_t, ucLife) == 0x10 && sizeof(CastleItemInfo_t) == 0x14, "");
typedef CMsgCastleItemPackageLayout::INFO	C4;
static_assert(offsetof(C4, usAmount) == 0x00 && offsetof(C4, ucPage) == 0x02 && offsetof(C4, ucLastPage) == 0x03 && offsetof(C4, setItem) == 0x04, "");
static_assert(sizeof(CMsgCastleItemPackage) == 0x420 && offsetof(CMsgCastleItemPackageLayout, m_pInfo) == 0x41C, "");
typedef CMsgCastleLandInfoLayout::INFO	C5;
static_assert(offsetof(C5, dwInitialPrice) == 0x00 && offsetof(C5, dwPriceLow) == 0x04 && offsetof(C5, dwPriceHigh) == 0x08 && offsetof(C5, dwValueLow) == 0x0C
		&& offsetof(C5, dwValueHigh) == 0x10 && offsetof(C5, dwDepositLow) == 0x14 && offsetof(C5, dwDepositHigh) == 0x18 && offsetof(C5, idOwner) == 0x1C
		&& offsetof(C5, usOwnerType) == 0x20 && offsetof(C5, szBuf) == 0x22, "");
static_assert(offsetof(CMsgCastleLandInfoLayout, m_pInfo) == 0x41C && offsetof(CMsgCastleLandInfoLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - 0x22 == 0x3DE, "");
typedef CMsgCastleAttribLayout::INFO	C6;
static_assert(offsetof(C6, idCastle) == 0x00 && offsetof(C6, ucAmount) == 0x04 && offsetof(C6, setAttrib) == 0x05, "");
static_assert(offsetof(CastleAttrib_t, ucType) == 0 && offsetof(CastleAttrib_t, dwValue) == 1 && sizeof(CastleAttrib_t) == 5, "");
static_assert(sizeof(CMsgCastleAttrib) == 0x420 && offsetof(CMsgCastleAttribLayout, m_pInfo) == 0x41C, "");

static_assert(_MSG_CASTLE == 1135 && _MSG_CASTLEBUILD == 1136 && _MSG_CASTLEITEM == 1137 && _MSG_CASTLEITEMPACKAGE == 1138
		&& _MSG_CASTLELANDINFO == 1139 && _MSG_CASTLEATTRIB == 1140, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgCastleTests)
{
public:
	TEST_METHOD(CastleItemPackageBuildsPage)
	{
		CMsgCastleItemPackage msg;
		Assert::IsTrue(msg.Create(2, 5));
		Assert::AreEqual((OBJID)1138, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		CastleItemInfo_t info;
		memset(&info, 0, sizeof(info));
		info.id = 0x11223344;	info.idMap = 0x55667788;	info.usBuildType = 30001;	info.usPosX = 12;	info.usPosY = 34;
		Assert::IsTrue(msg.Append(&info));
		info.id = 0x99;
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(8 + 2 * 0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x04));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x06));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x07));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)0x55667788, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)30001, WireWord(msg, 0x10));
		Assert::AreEqual((WORD)12, WireWord(msg, 0x12));
		Assert::AreEqual((WORD)34, WireWord(msg, 0x14));
		Assert::AreEqual((DWORD)0x99, WireDword(msg, 0x08 + 0x14));
		Assert::IsFalse(msg.Append(NULL));
	}

	TEST_METHOD(CastleItemPackageStopsAtTwenty)
	{
		CMsgCastleItemPackage msg;
		Assert::IsTrue(msg.Create(0, 0));
		CastleItemInfo_t info;
		memset(&info, 0, sizeof(info));
		for(int i = 0; i < 20; i++)
			Assert::IsTrue(msg.Append(&info));
		Assert::IsFalse(msg.Append(&info));
		Assert::AreEqual((WORD)20, WireWord(msg, 0x04));
		Assert::AreEqual(8 + 20 * 0x14, msg.GetSize() + 4);
	}

	TEST_METHOD(CastleAttribBuildsRecords)
	{
		CMsgCastleAttrib msg;
		Assert::IsTrue(msg.Create(0x00ABCDEF));
		Assert::AreEqual((OBJID)1140, msg.GetType());
		Assert::AreEqual(9, msg.GetSize() + 4);
		Assert::IsTrue(msg.Append(5, 0x01020304));
		Assert::IsTrue(msg.Append(3, 77));
		Assert::IsFalse(msg.Append(0, 1));
		Assert::IsFalse(msg.Append(-1, 1));
		Assert::AreEqual(9 + 2 * 5, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x00ABCDEF, WireDword(msg, 0x04));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x08));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x09));
		Assert::AreEqual((DWORD)0x01020304, WireDword(msg, 0x0A));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x0E));
		Assert::AreEqual((DWORD)77, WireDword(msg, 0x0F));
	}

	TEST_METHOD(CastleLandPointMgrIndexesBothWays)
	{
		CCastleLandPointMgr* pMgr = new CCastleLandPointMgr;
		Assert::IsFalse(pMgr->AddLandNpc(0, 1));
		Assert::IsFalse(pMgr->AddLandNpc(51220, 0));
		Assert::IsTrue(pMgr->AddLandNpc(51220, 1));
		Assert::IsTrue(pMgr->AddLandNpc(51221, 2));
		Assert::AreEqual((OBJID)51220, pMgr->GetLandNpc(1));
		Assert::AreEqual((OBJID)51221, pMgr->GetLandNpc(2));
		Assert::AreEqual((OBJID)0, pMgr->GetLandNpc(3));
		Assert::IsTrue(pMgr->DelLandNpc(51220));
		Assert::AreEqual((OBJID)0, pMgr->GetLandNpc(1));
		Assert::IsTrue(pMgr->DelLandNpc(99999));
		Assert::AreEqual((OBJID)51221, pMgr->GetLandNpc(2));
		Assert::IsTrue(pMgr->AddLandNpc(51220, 1));
		Assert::AreEqual((OBJID)51220, pMgr->GetLandNpc(1));
		pMgr->Release();
	}
};
