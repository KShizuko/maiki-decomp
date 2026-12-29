#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "BoothMgr.h"
#include "RemoteBoothMgr.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(BOOTH_STATUS_NONE == 0 && NPC_OWNER_PERSON == 1 && NPC_OWNER_SYN == 2, "");
static_assert(NPC_OWNER_PERSON == OWNER_USER && NPC_OWNER_SYN == OWNER_SYN, "");
static_assert(REMOTE_BOOTH_COST == 100000, "");
static_assert(std::is_same<decltype(((CRemoteBooth*)0)->GetRemainSec()), DWORD>::value, "");
static_assert(std::is_same<decltype(((CBoothMgr*)0)->SetOwnerFlag(0, 0, 0, 0)), bool>::value, "");

TEST_CLASS(CoreBoothOwnerInfoTests)
{
public:
	TEST_METHOD(AddAppendsAndOrsTheFlags)
	{
		CBoothOwnerInfo info(NPC_OWNER_PERSON, 1001);
		Assert::AreEqual((DWORD)1001, (DWORD)info.m_idOwner);
		Assert::AreEqual((int)NPC_OWNER_PERSON, (int)info.m_btOwnerType);

		MK_BOOTH_ENTRY* p = info.Add(70001, 1);
		Assert::IsNotNull(p);
		Assert::AreEqual((DWORD)70001, (DWORD)p->id);
		Assert::AreEqual(1, (int)p->btFlags);
		Assert::AreEqual(1, info.GetAmount());

		p = info.Add(70002, 2);
		Assert::AreEqual(2, info.GetAmount());
		Assert::AreEqual((DWORD)70002, (DWORD)p->id);

		p = info.Add(70001, 2);
		Assert::AreEqual(2, info.GetAmount());
		Assert::AreEqual((DWORD)70001, (DWORD)p->id);
		Assert::AreEqual(3, (int)p->btFlags);
		Assert::IsTrue(info.Find(70002) != NULL);
		Assert::IsTrue(info.Find(70003) == NULL);
	}

	TEST_METHOD(DelClearsBitsThenErases)
	{
		CBoothOwnerInfo info(NPC_OWNER_SYN, 9);
		info.Add(500, 3);
		info.Add(501, 1);

		MK_BOOTH_ENTRY out = { 0, 0 };
		Assert::IsTrue(info.Del(500, 1, &out));
		Assert::AreEqual((DWORD)500, (DWORD)out.id);
		Assert::AreEqual(2, (int)out.btFlags);
		Assert::AreEqual(2, info.GetAmount());

		Assert::IsTrue(info.Del(500, 2, NULL));
		Assert::AreEqual(1, info.GetAmount());
		Assert::IsTrue(info.Find(500) == NULL);
		Assert::IsFalse(info.Del(777, 1, NULL));
		Assert::IsTrue(info.Clear());
		Assert::AreEqual(0, info.GetAmount());
	}
};
