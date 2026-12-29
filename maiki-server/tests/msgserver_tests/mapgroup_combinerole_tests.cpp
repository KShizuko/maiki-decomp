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
#include "CombineRole.h"
#include "BroodPackage.h"
#include "NpcMercenaryMission.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(OBJ_COMBINEROLE == 0x1000000, "");
static_assert(_STORE_EUD_BROOD_PACKAGE == 0xD1, "");
static_assert(PACKAGE_LIMIT == 0x32, "");

#ifdef	NDEBUG
static_assert(sizeof(CCombineRole) == 0x20, "");
static_assert(offsetof(CCombineRole, m_idProcess) == 0x04 && offsetof(CCombineRole, m_pOwner) == 0x08
		&& offsetof(CCombineRole, m_setMember) == 0x0C, "");
static_assert(sizeof(CBroodPackage) == 0x18, "");
static_assert(offsetof(CBroodPackage, m_pOwner) == 0x04 && offsetof(CBroodPackage, m_setItem) == 0x08
		&& offsetof(CBroodPackage, m_nType) == 0x0C && offsetof(CBroodPackage, m_ucMsgType) == 0x10
		&& offsetof(CBroodPackage, m_bPart13) == 0x11 && offsetof(CBroodPackage, m_nSize) == 0x14, "");
static_assert(sizeof(CNpcMercenaryMission) == 0x10, "");
static_assert(offsetof(CNpcMercenaryMission, m_pOwner) == 0x04 && offsetof(CNpcMercenaryMission, m_pDBTblMission) == 0x08
		&& offsetof(CNpcMercenaryMission, m_idProcess) == 0x0C, "");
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

	IRole* const	SYNTHETIC_OWNER	= (IRole*)(INT_PTR)0x1234;
}

TEST_CLASS(CombineRoleTests)
{
public:
	TEST_METHOD(CreateKeepsTheOwnerAsLeader)
	{
		CCombineRole* pCombine = CCombineRole::CreateNew();
		Assert::IsNotNull(pCombine);
		Assert::IsTrue(pCombine->Create(7, SYNTHETIC_OWNER));
		Assert::IsTrue(pCombine->GetLeaderRole() == SYNTHETIC_OWNER);
		pCombine->Release();
	}

	TEST_METHOD(EmptyCombineHasNoMember)
	{
		CCombineRole* pCombine = CCombineRole::CreateNew();
		pCombine->Create(0, SYNTHETIC_OWNER);
		Assert::AreEqual(0, pCombine->GetMemberAmount());
		Assert::IsNull(pCombine->GetMainRole());
		Assert::IsNull(pCombine->QueryMember(5));
		pCombine->DelMember(5);
		Assert::AreEqual(0, pCombine->GetMemberAmount());
		pCombine->Release();
	}

#ifdef	NDEBUG
	TEST_METHOD(CombineRoleSlots)
	{
		Assert::AreEqual(0, SlotOf(&CCombineRole::Release));
		Assert::AreEqual(1, SlotOf(&CCombineRole::Create));
		Assert::AreEqual(2, SlotOf(&CCombineRole::AddMember));
		Assert::AreEqual(3, SlotOf(&CCombineRole::DelMember));
		Assert::AreEqual(4, SlotOf(&CCombineRole::GetMemberAmount));
		Assert::AreEqual(5, SlotOf(&CCombineRole::GetMainRole));
		Assert::AreEqual(6, SlotOf(&CCombineRole::GetMemberByIndex));
		Assert::AreEqual(7, SlotOf(&CCombineRole::QueryMember));
		Assert::AreEqual(8, SlotOf(&CCombineRole::GetLeaderRole));
	}

	TEST_METHOD(BroodPackageSlots)
	{
		Assert::AreEqual(1, SlotOf(&CBroodPackage::Release));
		Assert::AreEqual(2, SlotOf(&CBroodPackage::Create));
		Assert::AreEqual(3, SlotOf(&CBroodPackage::CheckIn));
		Assert::AreEqual(4, SlotOf(&CBroodPackage::CheckOut));
		Assert::AreEqual(5, SlotOf(&CBroodPackage::SendInfo));
		Assert::AreEqual(6, SlotOf(&CBroodPackage::GetItemByID));
		Assert::AreEqual(7, SlotOf(&CBroodPackage::GetAmount));
		Assert::AreEqual(8, SlotOf(&CBroodPackage::GetPackageSize));
		Assert::AreEqual(9, SlotOf(&CBroodPackage::SetPackageSize));
		Assert::AreEqual(10, SlotOf(&CBroodPackage::GetItemByIndex));
		Assert::AreEqual(11, SlotOf(&CBroodPackage::Part14));
	}

	TEST_METHOD(NpcMercenaryMissionSlots)
	{
		Assert::AreEqual(0, SlotOf(&CNpcMercenaryMission::Create));
		Assert::AreEqual(1, SlotOf(&CNpcMercenaryMission::AcceptMission));
		Assert::AreEqual(2, SlotOf(&CNpcMercenaryMission::SendMissionList));
		Assert::AreEqual(3, SlotOf(&CNpcMercenaryMission::SendMission));
		Assert::AreEqual(4, SlotOf(&CNpcMercenaryMission::Release));
	}
#endif
};
