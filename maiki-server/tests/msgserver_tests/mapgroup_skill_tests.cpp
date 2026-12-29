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
#include "Skill.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const DWORD	s_setImageTrainSkillExp[100] = {
	1, 4, 14, 33, 64, 112, 178, 268, 383, 528, 706, 921, 1175, 1473, 1818, 2213, 2662, 3169, 3736, 4368,
	5069, 5841, 6689, 7615, 8624, 9720, 10905, 12183, 13558, 15034, 16615, 18303, 20103, 22019, 24053, 26210, 28493, 30906, 33452, 36136,
	38961, 41931, 45049, 48320, 51746, 55332, 59081, 62997, 67083, 71345, 75784, 80405, 85212, 90209, 95399, 100785, 106372, 112164, 118164, 124376,
	130803, 137451, 144321, 151418, 158747, 166309, 174111, 182154, 190444, 198983, 207776, 216826, 226137, 235714, 245559, 255677, 266071, 276745, 287703, 298950,
	310488, 322321, 334454, 346890, 359633, 372686, 386055, 399742, 413751, 428086, 442752, 457751, 473088, 488766, 504790, 521163, 537890, 554973, 572417, 590226,
};

static CUser* const	SYNTHETIC_OWNER	= (CUser*)0x1000;

TEST_CLASS(CoreSkillTests)
{
public:
	TEST_METHOD(TrainLevelIsTheCountOfThresholdsReachedLessOne)
	{
		CSkill skill(4, SYNTHETIC_OWNER);
		Assert::AreEqual(0, skill.CalcTrainSkillLev(0, 0));
		Assert::AreEqual(0, skill.CalcTrainSkillLev(50, -5));
		Assert::AreEqual(0, skill.CalcTrainSkillLev(0, 1));
		Assert::AreEqual(0, skill.CalcTrainSkillLev(0, 3));
		Assert::AreEqual(1, skill.CalcTrainSkillLev(0, 4));
		for(int i = 0; i < 100; i++)
		{
			Assert::AreEqual(i, skill.CalcTrainSkillLev(0, (int)s_setImageTrainSkillExp[i]));
			if(i > 0)
				Assert::AreEqual(i - 1, skill.CalcTrainSkillLev(0, (int)s_setImageTrainSkillExp[i] - 1));
		}
		Assert::AreEqual(99, skill.CalcTrainSkillLev(0, 0x7FFFFFFF));
		Assert::AreEqual(5, skill.CalcTrainSkillLev(99, 112));
	}

	TEST_METHOD(TrainSkillsAreTheTypes500To599)
	{
		CSkill skill(4, SYNTHETIC_OWNER);
		Assert::IsFalse(skill.IsTrainSkill(499));
		Assert::IsTrue(skill.IsTrainSkill(500));
		Assert::IsTrue(skill.IsTrainSkill(599));
		Assert::IsFalse(skill.IsTrainSkill(600));
		Assert::IsFalse(skill.IsTrainSkill(-1));
		Assert::IsFalse(skill.IsTrainSkill(0));
	}

	TEST_METHOD(ConstructorKeepsTheOwnerAndAnEmptySet)
	{
		CSkill skill(5, SYNTHETIC_OWNER);
		Assert::IsTrue(SYNTHETIC_OWNER == skill.m_pOwner);
		Assert::AreEqual((PROCESS_ID)5, skill.m_idProcess);
		Assert::IsNotNull(skill.m_setSkill);
		Assert::AreEqual(0, skill.m_setSkill->GetAmount());
		Assert::AreEqual(0, skill.m_nPart75);
		Assert::IsNull(skill.QuerySkill(500));
		Assert::IsFalse(skill.CheckSkillLevel(500, 0));
	}
};

#ifdef	NDEBUG
static_assert(sizeof(CSkill) == 0x34 && offsetof(CSkill, m_setSkill) == 4 && offsetof(CSkill, m_pSkill) == 8 && offsetof(CSkill, m_tPart76) == 0x0C
	&& offsetof(CSkill, m_tPart18) == 0x14 && offsetof(CSkill, m_tPart77) == 0x1C && offsetof(CSkill, m_nPart75) == 0x24 && offsetof(CSkill, m_idPart78) == 0x28
	&& offsetof(CSkill, m_idProcess) == 0x2C && offsetof(CSkill, m_pOwner) == 0x30, "");
#endif
