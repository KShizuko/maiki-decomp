#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <limits>
#include "FeatureHub.h"
#include "slot_of.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(!std::has_virtual_destructor<CFeatureHub>::value, "");
static_assert(std::is_base_of<IFeatureHub, CFeatureHub>::value, "");
static_assert(sizeof(FEATUREHUB_ENTRY08) == 0x0C && offsetof(FEATUREHUB_ENTRY08, dwData4) == 0x4 && offsetof(FEATUREHUB_ENTRY08, bData8) == 0x8, "");
static_assert(offsetof(FEATUREHUB_MEMBER, dwData4) == 0x4 && offsetof(FEATUREHUB_MEMBER, bOnline) == 0x8, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetEntry08), void (CFeatureHub::*)(OBJID, DWORD, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetEntry08ByIndex), FEATUREHUB_ENTRY08* (CFeatureHub::*)(USHORT)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetData20), void (CFeatureHub::*)(__int64)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetData20), __int64 (CFeatureHub::*)()>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetEntry28ByIndex), FEATUREHUB_ENTRY28* (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::CheckLevelGap), bool (CFeatureHub::*)(int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetDataD4), void (CFeatureHub::*)(int*, int*, float*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetSortedMemberA4), FEATUREHUB_MEMBER* (CFeatureHub::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SumMemberA4), void (CFeatureHub::*)(float*, int*, float*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetMemberState), void (CFeatureHub::*)(OBJID, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::Send1032Query), void (CFeatureHub::*)(int, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&FeatureHubQuery), IFeatureHub* (*)()>::value, "");
static_assert(sizeof(FEATUREHUB_ENTRY3C) == 8 && offsetof(FEATUREHUB_ENTRY3C, dwData4) == 4, "");
static_assert(sizeof(FEATUREHUB_DATA4C) == 8 && offsetof(FEATUREHUB_DATA4C, dwData50) == 4, "");
static_assert(sizeof(FEATUREHUB_ENTRY16C) == 0x0C && offsetof(FEATUREHUB_ENTRY16C, uData4) == 4 && offsetof(FEATUREHUB_ENTRY16C, uData8) == 8, "");
static_assert(offsetof(FEATUREHUB_ENTRY28, dwLook) == 4 && offsetof(FEATUREHUB_ENTRY28, bOnline) == 8, "");
static_assert(std::is_same<decltype(&CFeatureHub::OpenFeatureDialog), void (CFeatureHub::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetFreeData), int (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetData50), void (CFeatureHub::*)(DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetStr6C), const char* (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetIpInfo), void (CFeatureHub::*)(DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetFlag134), void (CFeatureHub::*)(bool)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendDataArrayE1), void (CFeatureHub::*)(DWORD, DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetData15C), void (CFeatureHub::*)(int, DWORD, DWORD, DWORD, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetData15C), void (CFeatureHub::*)(int*, DWORD*, DWORD*, DWORD*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetData19C), BYTE (CFeatureHub::*)()>::value, "");
static_assert(std::is_same<decltype(&FeatureHubEntry28NotPositive), bool (*)(const FEATUREHUB_ENTRY28&)>::value, "");
static_assert(std::is_same<decltype(&FeatureHubEntry28Greater), bool (*)(const FEATUREHUB_ENTRY28&, const FEATUREHUB_ENTRY28&)>::value, "");
static_assert(sizeof(FEATUREHUB_ENTRY1BC) == 0x58, "");
static_assert(offsetof(FEATUREHUB_ENTRY1BC, nData04) == 0x04 && offsetof(FEATUREHUB_ENTRY1BC, uData0C) == 0x0C && offsetof(FEATUREHUB_ENTRY1BC, dwData10) == 0x10
	&& offsetof(FEATUREHUB_ENTRY1BC, usData14) == 0x14 && offsetof(FEATUREHUB_ENTRY1BC, ucData16) == 0x16 && offsetof(FEATUREHUB_ENTRY1BC, ucData17) == 0x17
	&& offsetof(FEATUREHUB_ENTRY1BC, usData18) == 0x18, "");
static_assert(offsetof(FEATUREHUB_ENTRY1BC, szData20) == 0x20 && offsetof(FEATUREHUB_ENTRY1BC, szData30) == 0x30 && offsetof(FEATUREHUB_ENTRY1BC, nData44) == 0x44
	&& offsetof(FEATUREHUB_ENTRY1BC, uData48) == 0x48 && offsetof(FEATUREHUB_ENTRY1BC, uData4C) == 0x4C, "");
static_assert(sizeof(FEATUREHUB_ENTRY1F4) == 8 && offsetof(FEATUREHUB_ENTRY1F4, dwCount) == 4, "");
static_assert(sizeof(FEATUREHUB_RUN) == 0x0C && offsetof(FEATUREHUB_RUN, dwColor) == 4 && offsetof(FEATUREHUB_RUN, ucUnderline) == 8, "");
static_assert(offsetof(FEATUREHUB_ENTRY208, dwData4) == 4 && offsetof(FEATUREHUB_ENTRY208, dwColor) == 8 && offsetof(FEATUREHUB_ENTRY208, ucData0C) == 0x0C, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendMsg1035Act2), void (CFeatureHub::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::UpdateEudemonItem), void (CFeatureHub::*)(int, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::QueryEntry1BC), void (CFeatureHub::*)(USHORT)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::AddEntry1BC), OBJID (CFeatureHub::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendDataArrayE3), bool (CFeatureHub::*)(OBJID, DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::AddRun), void (CFeatureHub::*)(VECTOR_FEATUREHUB_RUN*, const FEATUREHUB_RUN*, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::ParseRuns), void (CFeatureHub::*)(const char*, VECTOR_FEATUREHUB_RUN*, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetEntry208), bool (CFeatureHub::*)(DWORD, DWORD, const char*, DWORD, BYTE)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendMsg1041Act2), void (CFeatureHub::*)(DWORD, const char*, const char*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetColor21C), DWORD (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetItem2C4), CItem* (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&FeatureHubRunLess), bool (*)(const FEATUREHUB_RUN&, const FEATUREHUB_RUN&)>::value, "");

static_assert(sizeof(FEATUREHUB_ENTRY328) == 8 && offsetof(FEATUREHUB_ENTRY328, dwData4) == 4, "");
static_assert(std::is_same<MAP_FEATUREHUB_MARK::key_type, OBJID>::value && std::is_same<MAP_FEATUREHUB_MARK::mapped_type, DWORD>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetItem2C4ById), CItem* (CFeatureHub::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetMapValue), void (CFeatureHub::*)(int, OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetMapValue), DWORD (CFeatureHub::*)(int, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::DelMapValue), void (CFeatureHub::*)(int, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetEntry254ByIndex), CFriend* (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetDate2F4Text), BOOL (CFeatureHub::*)(char*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::TestData2F4), BOOL (CFeatureHub::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendItem121), void (CFeatureHub::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SetData314), void (CFeatureHub::*)(DWORD, DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetData314Part), void (CFeatureHub::*)(DWORD*, DWORD*, DWORD*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::AddEntry328), void (CFeatureHub::*)(const FEATUREHUB_ENTRY328*)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::CountEquipLevel), int (CFeatureHub::*)()>::value, "");

static_assert(offsetof(FEATUREHUB_ENTRY384, id) == 0, "");
static_assert(std::is_same<VECTOR_FEATUREHUB_ENTRY384::value_type, FEATUREHUB_ENTRY384*>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendDataArrayE7), void (CFeatureHub::*)(DWORD, const DWORD*, int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::SendNameF5), void (CFeatureHub::*)(DWORD, long)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetBgPos), void (CFeatureHub::*)(CMyPos*, int, int)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::IsMarked374), BOOL (CFeatureHub::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetData39C), BYTE (CFeatureHub::*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(FeatureHubTests)
	{
	public:
		TEST_METHOD(TheSortsPutTheGreaterFirst)
		{
			FEATUREHUB_MEMBER a, b;
			a.fData20 = 2.0f;	b.fData20 = 1.0f;
			a.fData24 = 1.0f;	b.fData24 = 1.0f;
			a.nData28 = -1;		b.nData28 = 0;
			Assert::IsTrue(FEATUREHUB_GREATER20()(&a, &b));
			Assert::IsFalse(FEATUREHUB_GREATER20()(&b, &a));
			Assert::IsFalse(FEATUREHUB_GREATER24()(&a, &b));
			Assert::IsFalse(FEATUREHUB_GREATER28()(&a, &b));
			Assert::IsTrue(FEATUREHUB_GREATER28()(&b, &a));
		}

		TEST_METHOD(TheFloatOrdersAnswerFalseForAnUnorderedPair)
		{
			FEATUREHUB_MEMBER a, b;
			a.fData20 = std::numeric_limits<float>::quiet_NaN();	b.fData20 = 1.0f;
			a.fData24 = 1.0f;	b.fData24 = std::numeric_limits<float>::quiet_NaN();
			Assert::IsFalse(FEATUREHUB_GREATER20()(&a, &b));
			Assert::IsFalse(FEATUREHUB_GREATER20()(&b, &a));
			Assert::IsFalse(FEATUREHUB_GREATER24()(&a, &b));
			Assert::IsFalse(FEATUREHUB_GREATER24()(&b, &a));
		}

		TEST_METHOD(TheFriendEntriesKeepThePositiveGreaterFirst)
		{
			FEATUREHUB_ENTRY28 a, b;
			a.nData1C = 1;		b.nData1C = 0;
			Assert::IsFalse(FeatureHubEntry28NotPositive(a));
			Assert::IsTrue(FeatureHubEntry28NotPositive(b));
			b.nData1C = -5;
			Assert::IsTrue(FeatureHubEntry28NotPositive(b));
			Assert::IsTrue(FeatureHubEntry28Greater(a, b));
			Assert::IsFalse(FeatureHubEntry28Greater(b, a));
			b.nData1C = 1;
			Assert::IsFalse(FeatureHubEntry28Greater(a, b));
		}

		TEST_METHOD(TheMarksOrderTheirIdsUnsigned)
		{
			MAP_FEATUREHUB_MARK map;
			map.insert(MAP_FEATUREHUB_MARK::value_type(0x80000000, 0));
			map.insert(MAP_FEATUREHUB_MARK::value_type(1, 2));
			Assert::AreEqual((DWORD)1, (DWORD)map.begin()->first);
			Assert::AreEqual((DWORD)2, (DWORD)map.begin()->second);
			map.insert(MAP_FEATUREHUB_MARK::value_type(1, 5));
			Assert::AreEqual((DWORD)2, (DWORD)map[1]);
		}

		TEST_METHOD(TheMark374IsSetOnTheNodeInsertAnswers)
		{
			MAP_FEATUREHUB_MARK map;
			map.insert(MAP_FEATUREHUB_MARK::value_type(7, 0)).first->second = 1;
			Assert::AreEqual((DWORD)1, (DWORD)map[7]);
			map[7] = 5;
			map.insert(MAP_FEATUREHUB_MARK::value_type(7, 0)).first->second = 1;
			Assert::AreEqual((DWORD)1, (DWORD)map[7]);
			Assert::AreEqual((size_t)1, map.size());
		}

		TEST_METHOD(TheRunsSortByTheirPosition)
		{
			FEATUREHUB_RUN a, b;
			a.nPos = -1;	b.nPos = 0;
			a.dwColor = b.dwColor = 0xFFFFFF;
			a.ucUnderline = b.ucUnderline = 0;
			Assert::IsTrue(FeatureHubRunLess(a, b));
			Assert::IsFalse(FeatureHubRunLess(b, a));
			b.nPos = -1;
			Assert::IsFalse(FeatureHubRunLess(a, b));
		}
	};
}

static_assert(sizeof(FEATUREHUB_SEIZED) == 0x30 && offsetof(FEATUREHUB_SEIZED, dwData8) == 8 && offsetof(FEATUREHUB_SEIZED, dwData10) == 0x10 && offsetof(FEATUREHUB_SEIZED, szName) == 0x14
	&& offsetof(FEATUREHUB_SEIZED, dwData24) == 0x24 && offsetof(FEATUREHUB_SEIZED, nData28) == 0x28 && offsetof(FEATUREHUB_SEIZED, dwData2C) == 0x2C, "");
static_assert(offsetof(FEATUREHUB_BOARD, nData4) == 4 && offsetof(FEATUREHUB_BOARD, str8) == 8, "");
static_assert(offsetof(FEATUREHUB_AUCTION, nData4) == 4 && offsetof(FEATUREHUB_AUCTION, dwData14) == 0x14 && offsetof(FEATUREHUB_AUCTION, str18) == 0x18, "");
static_assert(offsetof(FEATUREHUB_ADVERT, nData4) == 4 && offsetof(FEATUREHUB_ADVERT, str8) == 8, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetSeized), FEATUREHUB_SEIZED* (CFeatureHub::*)(int, short)>::value, "");
static_assert(std::is_same<decltype(&CFeatureHub::GetSeizedAmount), short (CFeatureHub::*)(int)>::value, "");

namespace MyShellTests
{
	TEST_CLASS(FeatureHubMemberTests)
	{
	public:
		TEST_METHOD(TheNewSlotsStandInPlace)
		{
			Assert::AreEqual(247, SlotOf(&IFeatureHub::GetBgPos));
			Assert::AreEqual(248, SlotOf(&IFeatureHub::BuyVipItem));
			Assert::AreEqual(0x408 / 4, SlotOf(&IFeatureHub::QueryBoard));
			Assert::AreEqual(0x40C / 4, SlotOf(&IFeatureHub::SendMsg1043ById));
			Assert::AreEqual(0x450 / 4, SlotOf(&IFeatureHub::GetData4B0));
			Assert::AreEqual(0x470 / 4, SlotOf(&IFeatureHub::GetSeized));
			Assert::AreEqual(0x47C / 4, SlotOf(&IFeatureHub::ClearSeized));
			Assert::AreEqual(0x480 / 4, SlotOf(&IFeatureHub::SendSeizedOp));
			Assert::AreEqual(0x4A8 / 4, SlotOf(&IFeatureHub::ReleaseItem));
			Assert::AreEqual(0x4AC / 4, SlotOf(&CFeatureHub::ResetMember));
		}

		TEST_METHOD(TheDigitsAreReadFromTheLowest)
		{
			Assert::AreEqual(8, FeatureHubGetDigit(12345678, 0));
			Assert::AreEqual(7, FeatureHubGetDigit(12345678, 1));
			Assert::AreEqual(1, FeatureHubGetDigit(12345678, 7));
			Assert::AreEqual(0, FeatureHubGetDigit(12345678, 8));
			Assert::AreEqual(0, FeatureHubGetDigit(12345678, -1));
			Assert::AreEqual(9, FeatureHubGetDigit(4294967295u, 5));
		}

		TEST_METHOD(ADigitGrowsByOneAndCarries)
		{
			Assert::AreEqual((DWORD)1100, FeatureHubAddDigit(1000, 2));
			Assert::AreEqual((DWORD)20, FeatureHubAddDigit(19, 0));
			Assert::AreEqual((DWORD)19, FeatureHubAddDigit(19, -1));
		}

		TEST_METHOD(AMutedWordIsStarredAndItsStarMatchesAnything)
		{
			WCHAR szText[] = L"xab ayb ab";
			Assert::IsTrue(FeatureHubMaskWord(szText, L"ab") != 0);
			Assert::AreEqual(L"x** ayb **", szText);
			Assert::IsTrue(FeatureHubMaskWord(szText, L"a*b") != 0);
			Assert::AreEqual(L"x** *y* **", szText);
			Assert::IsFalse(FeatureHubMaskWord(szText, L"q") != 0);
			Assert::IsFalse(FeatureHubMaskWord(szText, L"longer than the text") != 0);
			Assert::AreEqual(L"x** *y* **", szText);
		}

		TEST_METHOD(TheAuctionStartsAndResetsToMinusOne)
		{
			FEATUREHUB_AUCTION info;
			Assert::AreEqual(-1, info.nData4);
			info.id = 5; info.nData4 = 3; info.dwData14 = 9; info.str38 = "x";
			info.Reset();
			Assert::IsTrue(info.id == 0 && info.nData4 == -1 && info.dwData14 == 0 && info.str38.empty());
			FEATUREHUB_BOARD board;
			Assert::IsTrue(board.id == 0 && board.nData4 == -1);
		}
	};
}

struct FeatureHubProbe
{
#define HUB_AT(m)	offsetof(CFeatureHub, m)
	static_assert(HUB_AT(m_ucData39C) + 4 == HUB_AT(m_dwData3A0) && HUB_AT(m_dwData3A0) + 4 == HUB_AT(m_dwData3A4) && HUB_AT(m_dwData3A4) + 4 == HUB_AT(m_str3A8), "");
	static_assert(HUB_AT(m_str3A8) < HUB_AT(m_dwData3B8) && HUB_AT(m_dwData3B8) + 4 == HUB_AT(m_dwData3BC) && HUB_AT(m_dwData3BC) + 4 == HUB_AT(m_str3C0), "");
	static_assert(HUB_AT(m_str3C0) < HUB_AT(m_dwData3D0) && HUB_AT(m_dwData3D0) + 4 == HUB_AT(m_nData3D4) && HUB_AT(m_nData3D4) + 4 == HUB_AT(m_nData3D8)
		&& HUB_AT(m_nData3D8) + 4 == HUB_AT(m_setAdvert), "");
	static_assert(HUB_AT(m_setAdvert) < HUB_AT(m_infoBoard) && HUB_AT(m_infoBoard) + 3 * sizeof(FEATUREHUB_BOARD) == HUB_AT(m_infoAuction)
		&& HUB_AT(m_infoAuction) + sizeof(FEATUREHUB_AUCTION) == HUB_AT(m_dwData4AC), "");
	static_assert(HUB_AT(m_dwData4AC) + 4 == HUB_AT(m_ucData4B0) && HUB_AT(m_ucData4B0) + 4 == HUB_AT(m_dwData4B4) && HUB_AT(m_dwData4B4) + 4 == HUB_AT(m_str4B8), "");
	static_assert(HUB_AT(m_str4B8) < HUB_AT(m_setSeized) && HUB_AT(m_setSeized) + 5 * sizeof(DEQUE_FEATUREHUB_SEIZED) == HUB_AT(m_dwData5B8) && HUB_AT(m_dwData5B8) + 4 == HUB_AT(m_dwData5BC)
		&& HUB_AT(m_dwData5BC) + 4 == HUB_AT(m_pItem5C0), "");
#undef HUB_AT
};
