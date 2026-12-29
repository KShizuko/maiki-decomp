#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MyGameDataImp.h"
#include "slot_of.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(!std::has_virtual_destructor<CMyGameDataImp>::value, "");
static_assert(std::is_base_of<IMyGameData, CMyGameDataImp>::value, "");
static_assert(sizeof(BUILDINGTYPE_FILEINFO) == 0x2AC, "");
static_assert(offsetof(BUILDINGTYPE_FILEINFO, ucData0C) == 0x0C && offsetof(BUILDINGTYPE_FILEINFO, ucData10) == 0x10
	&& offsetof(BUILDINGTYPE_FILEINFO, szText11) == 0x11 && offsetof(BUILDINGTYPE_FILEINFO, szText31) == 0x31
	&& offsetof(BUILDINGTYPE_FILEINFO, szText51) == 0x51 && offsetof(BUILDINGTYPE_FILEINFO, szText71) == 0x71
	&& offsetof(BUILDINGTYPE_FILEINFO, szText91) == 0x91, "");
static_assert(offsetof(BUILDINGTYPE_FILEINFO, dwData294) == 0x294 && offsetof(BUILDINGTYPE_FILEINFO, ucData298) == 0x298
	&& offsetof(BUILDINGTYPE_FILEINFO, ucData299) == 0x299 && offsetof(BUILDINGTYPE_FILEINFO, dwData29C) == 0x29C
	&& offsetof(BUILDINGTYPE_FILEINFO, dwData2A8) == 0x2A8, "");
static_assert(sizeof(CastleLevelInfo) == 0x18 && offsetof(CastleLevelInfo, dwData14) == 0x14, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetFurniture), CastleUnitTypeInfo1* (CMyGameDataImp::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetBuildingType), CastleObjTypeInfo* (CMyGameDataImp::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetTalkByIndex), CastleTalkInfo* (CMyGameDataImp::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetRealmTip), RealmTypeInfo* (CMyGameDataImp::*)(__int64)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataIni::GetInt), int (CMyGameDataIni::*)(MYGAMEDATA_SECTION*, const char*, int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&MyGameDataImpQuery), IMyGameData* (*)()>::value, "");
static_assert(sizeof(RealmRecord) == 0x18 && offsetof(RealmRecord, idType) == 4 && offsetof(RealmRecord, dwData14) == 0x14, "");
static_assert(sizeof(ITEMCATEGORY_RANGE) == 8, "");
static_assert(sizeof(TUTORTYPE_INFO) == 8 && offsetof(TUTORTYPE_INFO, usExpNeed) == 2 && offsetof(TUTORTYPE_INFO, ucFetchFactor) == 6
	&& offsetof(TUTORTYPE_INFO, ucLevNeed) == 7, "");
static_assert(offsetof(TODOLISTHELP_INFO, ucAmount) == 6 && offsetof(TODOLISTHELP_INFO, setLine) == 8, "");
static_assert(sizeof(COUNSELLOR_DATA) == 0x18 && offsetof(COUNSELLOR_DATA, nReqLev) == 4 && offsetof(COUNSELLOR_DATA, nData14) == 0x14, "");
static_assert(offsetof(SPONSOR_INFO, ucType) == 2 && offsetof(SPONSOR_INFO, ucMod) == 3 && offsetof(SPONSOR_INFO, dwBegin) == 4
	&& offsetof(SPONSOR_INFO, dwEnd) == 8 && offsetof(SPONSOR_INFO, strFlash) == 0x0C, "");
static_assert(sizeof(MISCTYPE_INFO) == 8, "");
static_assert(offsetof(CARDSHOW_INFO, i64Mask) == 8 && offsetof(CARDSHOW_INFO, nPosX) == 0x10 && offsetof(CARDSHOW_INFO, nPosY) == 0x14
	&& offsetof(CARDSHOW_INFO, nPosX2) == 0x18 && offsetof(CARDSHOW_INFO, nPosY2) == 0x1C && offsetof(CARDSHOW_INFO, strName) == 0x20, "");
static_assert(sizeof(ALCHEMY_ENTRY) == 0x0C && offsetof(ALCHEMY_INFO, setType) == 8, "");
static_assert(sizeof(SPONSOR_FILTER) == 4, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::IsItemTypeOfClass), BOOL (CMyGameDataImp::*)(const char*, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetOfficialType), COUNSELLOR_DATA* (CMyGameDataImp::*)(int, int, int*)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetTodolistHelp), bool (CMyGameDataImp::*)(VECTOR_MYGAMEDATA_STRING&)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetSponsor), void (CMyGameDataImp::*)(SPONSOR_INFO**, DEQUE_SPONSOR&, DEQUE_SPONSOR&)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::SetData114), void (CMyGameDataImp::*)(DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetCardShowIdByMask), OBJID (CMyGameDataImp::*)(__int64)>::value, "");
static_assert(std::is_same<decltype(&CMyGameDataImp::GetAlchemy), ALCHEMY_INFO* (CMyGameDataImp::*)(int)>::value, "");

static_assert(std::is_unsigned<MAP_CASTLEUNITTYPEINFO1::key_type>::value && std::is_unsigned<MAP_CASTLEUNITTYPEINFO0::key_type>::value
	&& std::is_unsigned<MAP_CASTLEOBJTYPEINFO::key_type>::value && std::is_unsigned<MAP_CASTLETALKINFO::key_type>::value, "");
static_assert(std::is_unsigned<MAP_CASTLEUNITNAMEINFO::key_type>::value && std::is_unsigned<MAP_INSTRUCTINFO::key_type>::value
	&& std::is_unsigned<MAP_DEPOTNPC::key_type>::value, "");
static_assert(std::is_signed<MAP_COUNSELLOR_DATA::key_type>::value && std::is_signed<MAP_MYGAMEDATA_STRINGS::key_type>::value
	&& std::is_signed<MAP_BATTLETUTORIAL::key_type>::value, "");
static_assert(std::is_same<MAP_ITEMCATEGORY::key_type, std::string>::value
	&& std::is_same<decltype(MYGAMEDATA_SECTION::mapValue)::key_type, std::string>::value, "");

static_assert(std::is_signed<MAP_PORTAL::key_type>::value && std::is_signed<MAP_ALCHEMY::key_type>::value
	&& std::is_signed<MAP_BATTLEEFFECT::key_type>::value, "");

static_assert(std::is_same<decltype(&ShowTextVertical), void (*)(int, int, DWORD, const char*, const char*, int, int)>::value, "");
static_assert(std::is_same<decltype(&MakeTime), __time32_t (*)(int, int, int, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&ShowTipText), void (*)(const char*, int, int, int, DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&ShowColorText), void (*)(int, int, const char*, const char*, int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&ShowColorRuns), void (*)(const std::vector<FEATUREHUB_RUN>*, const char*, int, int, int)>::value, "");
static_assert(std::is_same<BATTLETUTORIAL_INFO::first_type, int>::value && std::is_same<BATTLETUTORIAL_INFO::second_type, DEQUE_MYGAMEDATA_STRING>::value, "");

static_assert(offsetof(MOONBOX_INFO, ucBox) == 1 && offsetof(MOONBOX_INFO, uc2) == 2 && offsetof(MOONBOX_INFO, uc3) == 3 && offsetof(MOONBOX_INFO, setType) == 4, "");

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MyShellTests
{
	TEST_CLASS(MyGameDataMemberTests)
	{
	public:
		TEST_METHOD(TheNewSlotsStandInPlace)
		{
			Assert::AreEqual(40, SlotOf(&IMyGameData::GetBattleEffect));
			Assert::AreEqual(41, SlotOf(&IMyGameData::GetLunarDate));
			Assert::AreEqual(0xA8 / 4, SlotOf(&IMyGameData::GetMonthName));
			Assert::AreEqual(0xAC / 4, SlotOf(&IMyGameData::GetDayName));
			Assert::AreEqual(0xB0 / 4, SlotOf(&IMyGameData::GetFestivalName));
			Assert::AreEqual(0xB4 / 4, SlotOf(&IMyGameData::GetSilentWord));
			Assert::AreEqual(0xB8 / 4, SlotOf(&IMyGameData::GetMoonBoxItem));
			Assert::AreEqual(0xBC / 4, SlotOf(&IMyGameData::GetMoonBox));
		}

		TEST_METHOD(ACardHasOnePlaceOrTwo)
		{
			CARDSHOW_INFO info;
			info.nPosX = info.nPosY = info.nPosX2 = info.nPosY2 = 0;
			CardShowReadPos("92|131,69|177", &info);
			Assert::IsTrue(info.nPosX == 92 && info.nPosY == 131 && info.nPosX2 == 69 && info.nPosY2 == 177);
			info.nPosX = info.nPosY = info.nPosX2 = info.nPosY2 = 0;
			CardShowReadPos("80|120", &info);
			Assert::IsTrue(info.nPosX == 80 && info.nPosY == 120 && info.nPosX2 == 0 && info.nPosY2 == 0);
			CardShowReadPos("|7,3", &info);
			Assert::IsTrue(info.nPosX == 80 && info.nPosY == 7 && info.nPosX2 == 0 && info.nPosY2 == 0);
		}

		TEST_METHOD(TheKeyIsRepeatedOverTheLine)
		{
			char buf[5] = { 'a', 'b', 'c', 'd', 0 };
			SilentWordDecode(buf, 5, "\x01\x02");
			Assert::IsTrue(buf[0] == ('a' ^ 1) && buf[1] == ('b' ^ 2) && buf[2] == ('c' ^ 1) && buf[3] == ('d' ^ 2) && buf[4] == 1);
		}

		TEST_METHOD(AMutedWordIsListedWithEveryChoiceOfStars)
		{
			VECTOR_SILENTWORD set;
			Assert::IsFalse(SilentWordAdd(NULL, &set) != 0);
			Assert::IsTrue(set.empty());
			Assert::IsTrue(SilentWordAdd("abc", &set) != 0);
			Assert::AreEqual((size_t)4, set.size());
			Assert::AreEqual(L"abc", set[0]);
			Assert::AreEqual(L"a*bc", set[1]);
			Assert::AreEqual(L"ab*c", set[2]);
			Assert::AreEqual(L"a*b*c", set[3]);
			Assert::IsFalse(SilentWordAdd("q", &set) != 0);
			Assert::AreEqual((size_t)5, set.size());
			Assert::AreEqual(L"q", set[4]);
			for (UINT i = 0; i < set.size(); i++)
				delete [] set[i];
		}
	};
}

struct MyGameDataProbe
{
	static_assert(offsetof(CMyGameDataImp, m_mapAlchemy) < offsetof(CMyGameDataImp, m_mapData194) && offsetof(CMyGameDataImp, m_mapData194) < offsetof(CMyGameDataImp, m_mapBattleEffect)
		&& offsetof(CMyGameDataImp, m_mapBattleEffect) < offsetof(CMyGameDataImp, m_setGameDate) && offsetof(CMyGameDataImp, m_setGameDate) < offsetof(CMyGameDataImp, m_setSilentWord)
		&& offsetof(CMyGameDataImp, m_setSilentWord) < offsetof(CMyGameDataImp, m_setData1D4) && offsetof(CMyGameDataImp, m_setData1D4) < offsetof(CMyGameDataImp, m_setMoonBox), "");
};
