#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "UserPackage.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(ITEMPOSITION_PACK_BEGIN == 50 && ITEMPOSITION_PACK_END == 55 && ITEMPOSITION_FACE_PACK == 54, "");
static_assert(_MAX_PACK_TYPE == 5, "");
static_assert(_MAX_USERITEMSIZE == 40 && _MAX_GHOSTGEMSIZE == 40 && _MAX_EUDEMONEGGSIZE == 6 && _MAX_EUDEMONSIZE == 12
		&& _MAX_FACEITEMSIZE == 2, "");
static_assert(sizeof(_MAX_PACK_SIZES_INIT) == 5 * sizeof(int), "");

#ifdef	NDEBUG
static_assert(sizeof(CUserPackage) == 0x1C, "");
static_assert(offsetof(CUserPackage, m_setItem) == 0x04 && offsetof(CUserPackage, m_pOwner) == 0x18, "");
#endif

namespace
{
	class CUserPackageProbe : public IUserPackage
	{
	public:
		virtual void	ProbeNext()		= 0;
	};
}

TEST_CLASS(UserPackageTests)
{
public:
	TEST_METHOD(PackSizes)
	{
		Assert::AreEqual(40, _MAX_PACK_SIZES_INIT[ITEMPOSITION_BACKPACK - ITEMPOSITION_PACK_BEGIN]);
		Assert::AreEqual(40, _MAX_PACK_SIZES_INIT[ITEMPOSITION_GHOSTGEM_PACK - ITEMPOSITION_PACK_BEGIN]);
		Assert::AreEqual(6, _MAX_PACK_SIZES_INIT[ITEMPOSITION_EUDEMONEGG_PACK - ITEMPOSITION_PACK_BEGIN]);
		Assert::AreEqual(12, _MAX_PACK_SIZES_INIT[ITEMPOSITION_EUDEMON_PACK - ITEMPOSITION_PACK_BEGIN]);
		Assert::AreEqual(2, _MAX_PACK_SIZES_INIT[ITEMPOSITION_FACE_PACK - ITEMPOSITION_PACK_BEGIN]);
	}

#ifdef	NDEBUG
	template<class F> static int Slot(F f)
	{
		static_assert(sizeof(F) == 4, "");
		unsigned char* p = 0;
		memcpy(&p, &f, sizeof(f));
		while (p[0] == 0xE9)
			p += 5 + *(int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0xA0)
			return *(int*)(p + 4) / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		return -1 - 0x100 * p[0] - 0x10000 * p[1];
	}

	TEST_METHOD(UserPackageSlots)
	{
		Assert::AreEqual(0, Slot(&IUserPackage::Release));
		Assert::AreEqual(1, Slot(&IUserPackage::Create));
		Assert::AreEqual(2, Slot(&IUserPackage::AddItem));
		Assert::AreEqual(3, Slot(&IUserPackage::DelItem));
		Assert::AreEqual(4, Slot(&IUserPackage::PopItem));
		Assert::AreEqual(5, Slot(&IUserPackage::MultiGetItem));
		Assert::AreEqual(6, Slot(&IUserPackage::MultiCheckItem));
		Assert::AreEqual(7, Slot(static_cast<int (IUserPackage::*)(int)>(&IUserPackage::RandDropItem)));
		Assert::AreEqual(8, Slot(static_cast<int (IUserPackage::*)(int, int)>(&IUserPackage::RandDropItem)));
		Assert::AreEqual(9, Slot(&IUserPackage::RandGetItem));
		Assert::AreEqual(10, Slot(&IUserPackage::GetItem));
		Assert::AreEqual(11, Slot(&IUserPackage::GetItemByType));
		Assert::AreEqual(12, Slot(&IUserPackage::GetItemsByType));
		Assert::AreEqual(13, Slot(&IUserPackage::GetTaskItem));
		Assert::AreEqual(14, Slot(&IUserPackage::GetTaskItemByType));
		Assert::AreEqual(15, Slot(&IUserPackage::GetWPGBadge));
		Assert::AreEqual(16, Slot(&IUserPackage::CheckWPGBadge));
		Assert::AreEqual(17, Slot(&IUserPackage::ClearAll));
		Assert::AreEqual(18, Slot(&IUserPackage::SaveAllInfo));
		Assert::AreEqual(19, Slot(static_cast<void (IUserPackage::*)(CUser*, int)>(&IUserPackage::SendAllItemInfo)));
		Assert::AreEqual(20, Slot(static_cast<void (IUserPackage::*)()>(&IUserPackage::SendAllItemInfo)));
		Assert::AreEqual(21, Slot(&IUserPackage::SendAllObjInfo));
		Assert::AreEqual(22, Slot(&IUserPackage::FindSpaceTransSpell));
		Assert::AreEqual(23, Slot(&IUserPackage::FindCombineItem));
		Assert::AreEqual(24, Slot(&IUserPackage::GetWeight));
		Assert::AreEqual(25, Slot(&IUserPackage::GetAmountByPosition));
		Assert::AreEqual(26, Slot(&IUserPackage::GetAmount));
		Assert::AreEqual(27, Slot(static_cast<bool (IUserPackage::*)(OBJID, int)>(&IUserPackage::IsPackFull)));
		Assert::AreEqual(28, Slot(static_cast<bool (IUserPackage::*)(int, CItem**)>(&IUserPackage::IsPackFull)));
		Assert::AreEqual(29, Slot(static_cast<bool (IUserPackage::*)(CItem*)>(&IUserPackage::IsPackFull)));
		Assert::AreEqual(30, Slot(static_cast<bool (IUserPackage::*)(int)>(&IUserPackage::IsPackFull)));
		Assert::AreEqual(31, Slot(&IUserPackage::IsPackSpare));
		Assert::AreEqual(32, Slot(&IUserPackage::GetItemPosition));
		Assert::AreEqual(33, Slot(&IUserPackage::GetItemPositionByType));
		Assert::AreEqual(34, Slot(&IUserPackage::GetItemByIndex));
		Assert::AreEqual(35, Slot(&IUserPackage::IsBestEquip));
		Assert::AreEqual(36, Slot(&CUserPackageProbe::ProbeNext));
	}
#endif
};
