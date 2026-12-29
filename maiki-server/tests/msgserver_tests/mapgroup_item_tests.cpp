#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "Item.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(CItem) == 0x24, "");
static_assert(offsetof(CItem, m_bPart11) == 0x08 && offsetof(CItem, m_bPart59) == 0x09 && offsetof(CItem, m_bPart8) == 0x0A, "");
static_assert(offsetof(CItem, m_pData) == 0x0C && offsetof(CItem, m_pType) == 0x10 && offsetof(CItem, m_pAddition) == 0x14, "");
static_assert(offsetof(CItem, m_link) == 0x18, "");
static_assert(sizeof(CItemData) == 0x10 && offsetof(CItemData, m_pData) == 4 && offsetof(CItemData, m_pType) == 8 && offsetof(CItemData, m_pAddition) == 0x0C, "");
static_assert(sizeof(CVirEudItemData) == 0x10 && offsetof(CVirEudItemData, m_id) == 4 && offsetof(CVirEudItemData, m_pType) == 8
		&& offsetof(CVirEudItemData, m_pEudemonData) == 0x0C, "");
static_assert(sizeof(CEudemonData) == 0x0C && offsetof(CEudemonData, m_bPart2) == 4 && offsetof(CEudemonData, m_pData) == 8, "");
static_assert(sizeof(CGameItemData) == 0x0C && sizeof(CGameEudemonData) == 0x0C, "");
static_assert(sizeof(ItemInfoStruct) == 0x64, "");
static_assert(offsetof(ItemInfoStruct, ucEudemonAttack1) == 0x44 && offsetof(ItemInfoStruct, ucMonopoly) == 0x49 && offsetof(ItemInfoStruct, nPlunder) == 0x4C
		&& offsetof(ItemInfoStruct, nLocked) == 0x50 && offsetof(ItemInfoStruct, szName) == 0x54, "");
#endif

static_assert(ITEMDATA_EUDEMON_ATTACK1 == 17 && ITEMDATA_SPECIAL_EFFECT == 21 && ITEMDATA_FORGENAME == 22 && ITEMDATA_CHKSUM == 23
		&& ITEMDATA_LOCKED == 24 && ITEMDATA_PLUNDER == 25 && ITEMDATA_ITEM_MONOPOLY == 26, "");
static_assert(ITEMDATA_EXP == 90 && ITEMDATA_EUDEMON_LEVEL == 91 && ITEMDATA_NAME == 101 && ITEMDATA_MONOPOLY == 110 && ITEMDATA_EMONEY == 138
		&& ITEMDATA_LEVEXP == 202, "");
static_assert(EUDEMONDATA_NAME == 3 && EUDEMONDATA_RELATIONSHIP == 4 && EUDEMONDATA_LIFE == 0x0B && EUDEMONDATA_STAR_LEV == 0x0C
		&& EUDEMONDATA_DAMAGE_TYPE == 0x14 && EUDEMONDATA_CHKSUM == 0x27 && EUDEMONDATA_ITEM_TYPE == 0x28 && EUDEMONDATA_POSITION == 0x2B
		&& EUDEMONDATA_PLUNDER == 0x2D && EUDEMONDATA_REBORN_LIMIT_ADD == 0x2F, "");
static_assert(ITEMTYPE_finery == 0 && ITEMTYPE_shield == 5 && ITEMTYPE_arrowSort == 7 && ITEMTYPE_bowSort == 10 && ITEMTYPE_expend == 14
		&& ITEMTYPE_equipment == 21 && ITEMTYPE_kind22 == 22 && ITEMTYPE_ghostGem == 28 && ITEMTYPE_countable == 34 && ITEMTYPE_eudemon == 35
		&& ITEMTYPE_eudemonEgg == 36 && ITEMTYPE_timeLimit == 39 && ITEMTYPE_notDirectUse == 44 && ITEMTYPE_gemForUpQuality == 54
		&& ITEMTYPE_gemForUpLevel == 56 && ITEMTYPE_kind68 == 68, "");
static_assert(ITEMPOSITION_EQUIPEND == 13 && ITEMPOSITION_STORAGE == 201 && ITEMPOSITION_TRUNK == 202 && ITEMPOSITION_EUDEMON_BROODER_VIP == 210
		&& ITEMPOSITION_EUDEMON_TRUSTEESHIP == 211 && ITEMPOSITION_EUDEMON_BROODER_BATCH == 212 && ITEMPOSITION_EUDEMON_STORAGE_VIP == 213
		&& ITEMPOSITION_USERLOSTITEM_STORAGE == 216, "");
static_assert(EUD_ITEM_ID_BEGIN == 2000000000 && ITEM_CHKSUM_STAMP == 12345678 && MAX_LEVEL_EQUIP1 == 10 && MAX_LEVEL_EQUIP2 == 23, "");

TEST_CLASS(MapGroupItemTests)
{
public:
	TEST_METHOD(ItemSortIsTheMillionsAndHundredThousands)
	{
		Assert::AreEqual(1, CItem::GetItemSort(130010));
		Assert::AreEqual(4, CItem::GetItemSort(410020));
		Assert::AreEqual(10, CItem::GetItemSort(1070001));
		Assert::AreEqual(10, CItem::GetItemSort(1037160));
		Assert::AreEqual(8, CItem::GetItemSort(10810001));
	}

	TEST_METHOD(QualityIsTheLastDigitIn2008)
	{
		Assert::AreEqual(9, CItem::GetQuality(130019));
		Assert::AreEqual(0, CItem::GetQuality(130010));
		Assert::AreEqual(4, CItem::GetQuality(2000000004));
	}

	TEST_METHOD(SubTypeEudemonTypeAndIdentAsTheHeader)
	{
		Assert::AreEqual(130, CItem::GetSubType(130019));
		Assert::AreEqual(1, CItem::GetEudemonType(1071019));
		Assert::IsTrue(CItem::IsNeedIdent(_ITEM_STATUS_NOT_IDENT));
		Assert::IsFalse(CItem::IsNeedIdent(_ITEM_STATUS_CANNOT_REPAIR));
	}
};
