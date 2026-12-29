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
#include "EudPackage.h"
#include "MsgEudPackage.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(_STORE_EUDEMONBROODER == 0xCD && _STORE_EUDEMONITEM == 0xCE, "");
static_assert(_STORE_EUDEMONBROODER_VIP == 0xD2 && _STORE_EUDTRUSTEESHIP == 0xD3 && _STORE_EUDBATCHBROOD_PACKAGE == 0xD4
		&& _STORE_EUDEMONITEM_VIP == 0xD5, "");
static_assert(MSGPACKAGE_TYPE_EUDEMON_BROODER == 0x28 && MSGPACKAGE_TYPE_EUDEMON_STORAGE == 0x32
		&& MSGPACKAGE_TYPE_EUDEMON_BROODER_VIP == 0x50 && MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP == 0x5A
		&& MSGPACKAGE_TYPE_EUDEMON_BATCHBROODER == 0x64 && MSGPACKAGE_TYPE_EUDEMON_STORAGE_VIP == 0x6E, "");
static_assert(MSGPACKAGE_PACKAGE_SIZE == 7 && MSGPACKAGE_CHECKIN == 1 && MSGPACKAGE_CHECKOUT == 2
		&& MSGPACKAGE_QUERYLIST == 0 && MSGPACKAGE_QUERYLIST2 == 3, "");
static_assert(PACKAGE_LIMIT == 0x32, "");
static_assert(sizeof(EUDPACKAGE_RECORD) == 0x60, "");

#ifdef	NDEBUG
static_assert(sizeof(CEudPackage) == 0x1C, "");
static_assert(offsetof(CEudPackage, m_setItem) == 0x04 && offsetof(CEudPackage, m_nType) == 0x08
		&& offsetof(CEudPackage, m_idOwner) == 0x0C && offsetof(CEudPackage, m_idPlayer) == 0x10
		&& offsetof(CEudPackage, m_nSize) == 0x14 && offsetof(CEudPackage, m_ucMsgType) == 0x18, "");
#endif

namespace
{
	template<class F> int SlotOf(F f)
	{
		const unsigned char* p = *(const unsigned char**)&f;
		while (p[0] == 0xE9)
			p = p + 5 + *(const int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0xA0)
			return *(const int*)(p + 4) / 4;
		return -1;
	}
}

TEST_CLASS(EudPackageTests)
{
public:
#ifdef	NDEBUG
	TEST_METHOD(EudPackageSlots)
	{
		Assert::AreEqual(0, SlotOf(&CEudPackage::Release));
		Assert::AreEqual(1, SlotOf(&CEudPackage::Create));
		Assert::AreEqual(2, SlotOf(&CEudPackage::CheckIn));
		Assert::AreEqual(3, SlotOf(&CEudPackage::CheckOut));
		Assert::AreEqual(4, SlotOf(&CEudPackage::SendInfo));
		Assert::AreEqual(5, SlotOf(&CEudPackage::IsPlayerPackage));
		Assert::AreEqual(6, SlotOf(&CEudPackage::GetAmount));
		Assert::AreEqual(7, SlotOf(&CEudPackage::GetPackageSize));
		Assert::AreEqual(8, SlotOf(&CEudPackage::GetItemByIndex));
		Assert::AreEqual(9, SlotOf(&CEudPackage::GetItemByID));
		Assert::AreEqual(10, SlotOf(&CEudPackage::IsOwner));
	}
#endif

	TEST_METHOD(EudPackageKindsAreDistinct)
	{
		const int kinds[6] = { _STORE_EUDEMONBROODER, _STORE_EUDEMONITEM, _STORE_EUDEMONITEM_VIP, _STORE_EUDBATCHBROOD_PACKAGE,
				_STORE_EUDEMONBROODER_VIP, _STORE_EUDTRUSTEESHIP };
		for (int i = 0; i < 6; i++)
			for (int j = i + 1; j < 6; j++)
				Assert::AreNotEqual(kinds[i], kinds[j]);
	}
};
