#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTrain.h"
#include "MsgEffect.h"
#include "MsgStatisticEvent.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgTrainLayout : CMsgTrain { typedef CMsgTrain::MSG_Info INFO; using CMsgTrain::m_pInfo; };
struct CMsgEffectLayout : CMsgEffect { typedef CMsgEffect::MSG_Info INFO; using CMsgEffect::m_pInfo; using CMsgEffect::m_StrPacker; };
struct CMsgStatisticEventLayout : CMsgStatisticEvent { typedef CMsgStatisticEvent::MSG_Info INFO; using CMsgStatisticEvent::m_pInfo; };

typedef CMsgTrainLayout::INFO	T1;
static_assert(offsetof(T1, ucType) == 0 && offsetof(T1, ucLevel) == 1 && offsetof(T1, idRole) == 4 && offsetof(T1, idMagicType) == 8
		&& offsetof(T1, idTarget) == 0x0C && sizeof(T1) == 0x10, "");
static_assert(sizeof(CMsgTrain) == 0x420 && offsetof(CMsgTrainLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_TRAIN == 1042 && MSG_TRAIN_NONE == 0 && MSG_TRAIN_ATTACK == 1 && MSG_TRAIN_STOP == 2, "");
typedef CMsgEffectLayout::INFO	T2;
static_assert(offsetof(T2, usType) == 0 && offsetof(T2, usStrIndex) == 2 && offsetof(T2, idRole) == 4 && offsetof(T2, szBuf) == 8
		&& sizeof(T2) == 0x0C, "");
static_assert(offsetof(CMsgEffectLayout, m_pInfo) == 0x41C && offsetof(CMsgEffectLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(T2) + 1 == 0x3F5, "");
static_assert(_MSG_EFFECT == 1020 && EFFECT_EquipAddition1 == 3 && EFFECT_EquipAddition12 == 2 && EFFECT_EquipAddition9 == 1
		&& EFFECT_EUD_ToThunder == 4 && EFFECT_EUD_UseExpSpar == 5 && EFFECT_DonationNobilityRank == 17
		&& EFFECT_USER_BEKILL_IN_SYNWAR == 18 && EFFECT_EUD_BEKILL_IN_SYNWAR == 19, "");
typedef CMsgStatisticEventLayout::INFO	T3;
static_assert(offsetof(T3, idUser) == 0 && offsetof(T3, ucAction) == 4 && offsetof(T3, ucAmount) == 5 && offsetof(T3, usPage) == 6
		&& offsetof(T3, setEvent) == 8 && sizeof(T3) == 0x10, "");
static_assert(offsetof(ST_STATT_EVENT, idEvent) == 0 && offsetof(ST_STATT_EVENT, nData) == 4 && sizeof(ST_STATT_EVENT) == 8, "");
static_assert(sizeof(CMsgStatisticEvent) == 0x420 && offsetof(CMsgStatisticEventLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_STATISTICEVENT == 1028, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgTrainTests)
{
public:
	TEST_METHOD(TrainBuildsTheFrameClientReads)
	{
		CMsgTrain msg;
		Assert::IsFalse(msg.Create(MSG_TRAIN_NONE, 1, 2, 3, 4));
		Assert::IsTrue(msg.Create(MSG_TRAIN_ATTACK, 0x11223344, 6001, 7, 0x55667788));
		Assert::AreEqual((OBJID)1042, msg.GetType());
		Assert::AreEqual(20, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x04));
		Assert::AreEqual((BYTE)7, WireByte(msg, 0x05));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)6001, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0x55667788, WireDword(msg, 0x10));
	}

	TEST_METHOD(EffectBuildsKindIndexRole)
	{
		CMsgEffect msg;
		Assert::IsTrue(msg.Create(EFFECT_EUD_ToThunder, 0x01020304));
		Assert::AreEqual((OBJID)1020, msg.GetType());
		Assert::AreEqual(16, msg.GetSize() + 4);
		Assert::AreEqual((WORD)4, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)0x01020304, WireDword(msg, 0x08));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x0C));

		CMsgEffect msgA;
		Assert::IsTrue(msgA.CreateA(EFFECT_USER_BEKILL_IN_SYNWAR, 77, 1));
		Assert::AreEqual((WORD)18, WireWord(msgA, 0x04));
		Assert::AreEqual((WORD)1, WireWord(msgA, 0x06));
		Assert::IsTrue(msgA.AppendString("ab"));
		Assert::IsTrue(msgA.AppendString("cde"));
		Assert::IsFalse(msgA.AppendString(""));
		Assert::AreEqual(16 + 3 + 4, msgA.GetSize() + 4);
		Assert::AreEqual((BYTE)2, WireByte(msgA, 0x0C));
		Assert::AreEqual((BYTE)2, WireByte(msgA, 0x0D));
		Assert::AreEqual(0, memcmp(msgA.GetBuf() + 0x0E - 4, "ab", 2));
		Assert::AreEqual((BYTE)3, WireByte(msgA, 0x10));
		Assert::AreEqual(0, memcmp(msgA.GetBuf() + 0x11 - 4, "cde", 3));
	}

	TEST_METHOD(EffectCreateWithStrings)
	{
		CMsgEffect msg;
		Assert::IsTrue(msg.Create(EFFECT_DonationNobilityRank, 9, 2));
		Assert::AreEqual((WORD)17, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x06));
		Assert::AreEqual(16, msg.GetSize() + 4);

		CMsgEffect msg2;
		Assert::IsTrue(msg2.Create(EFFECT_EUD_UseExpSpar, 9, 1, NULL, "x"));
		Assert::AreEqual((BYTE)1, WireByte(msg2, 0x0C));
		Assert::AreEqual(16 + 2, msg2.GetSize() + 4);

		CMsgEffect msg3;
		Assert::IsTrue(msg3.Create(EFFECT_EUD_UseExpSpar, 9, 1, "x", "yz"));
		Assert::AreEqual((BYTE)2, WireByte(msg3, 0x0C));
		Assert::AreEqual(16 + 2 + 3, msg3.GetSize() + 4);
	}
};
