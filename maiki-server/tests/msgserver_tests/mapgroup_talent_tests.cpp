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
#include "Talent.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreTalentTests)
{
public:
	TEST_METHOD(FiveZeroedSlots)
	{
		CTalent talent;
		for(int i = 0; i < TALENT_AMOUNT; i++)
		{
			TALENT_INFO* pInfo = talent.GetTalentInfo(i);
			Assert::IsNotNull(pInfo);
			Assert::AreEqual((OBJID)0, pInfo->idType);
			Assert::AreEqual(0, pInfo->nSort);
			Assert::AreEqual(0, pInfo->nPower);
		}
		Assert::IsTrue((char*)talent.GetTalentInfo(4) - (char*)talent.GetTalentInfo(0) == 4 * 0x0C);
	}

	TEST_METHOD(BySortAnswersOnly190TheGreatestPowerTheLaterOfEquals)
	{
		CTalent talent;
		talent.GetTalentInfo(0)->nSort = 190;	talent.GetTalentInfo(0)->nPower = 30;
		talent.GetTalentInfo(1)->nSort = 100;	talent.GetTalentInfo(1)->nPower = 99;
		talent.GetTalentInfo(2)->nSort = 190;	talent.GetTalentInfo(2)->nPower = 50;
		talent.GetTalentInfo(3)->nSort = 190;	talent.GetTalentInfo(3)->nPower = 50;
		Assert::IsTrue(talent.GetTalentInfo(3) == talent.GetTalentInfoBySort(190));
		Assert::IsNull(talent.GetTalentInfoBySort(100));
		talent.GetTalentInfo(4)->nSort = 190;	talent.GetTalentInfo(4)->nPower = -1;
		Assert::IsTrue(talent.GetTalentInfo(3) == talent.GetTalentInfoBySort(190));

		CTalent none;
		Assert::IsNull(none.GetTalentInfoBySort(190));
		none.GetTalentInfo(2)->nSort = 190;
		Assert::IsTrue(none.GetTalentInfo(2) == none.GetTalentInfoBySort(190));
	}

	TEST_METHOD(NoEudemonNoTalent)
	{
		CTalent talent;
		Assert::IsFalse(talent.HasTalent(100, NULL));
		Assert::IsFalse(talent.AttachAllStatus());
	}
};

#ifdef	NDEBUG
static_assert(sizeof(TALENT_INFO) == 0x0C && offsetof(TALENT_INFO, nSort) == 4 && offsetof(TALENT_INFO, nPower) == 8, "");
static_assert(sizeof(TALENT_EFFECT) == 0x0C, "");
static_assert(offsetof(CTalent, m_pOwner) == 4 && offsetof(CTalent, m_pEudemon) == 8 && offsetof(CTalent, m_idProcess) == 0x0C
	&& offsetof(CTalent, m_mapTalentSub) == 0x10, "");
#endif
