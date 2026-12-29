#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "Package.h"
#include "DropRule_1.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CLocalDropRuleView : public CDropRule_1
{
	using CDropRule_1::GetGradeByLev;
};

TEST_CLASS(CoreDropRuleTests)
{
public:
	TEST_METHOD(GradeIsTheCountOfLevelsReachedCapped)
	{
		CLocalDropRuleView rule;
		Assert::AreEqual(0, rule.GetGradeByLev(4, 13));
		Assert::AreEqual(1, rule.GetGradeByLev(4, 14));
		Assert::AreEqual(17, rule.GetGradeByLev(4, 91));
		Assert::AreEqual(17, rule.GetGradeByLev(4, 200));
		Assert::AreEqual(2, rule.GetGradeByLev(5, 30));
		Assert::AreEqual(9, rule.GetGradeByLev(6, 93));
		Assert::AreEqual(9, rule.GetGradeByLev(7, 85));
		Assert::AreEqual(0, rule.GetGradeByLev(8, 27));
		Assert::AreEqual(9, rule.GetGradeByLev(9, 91));
		Assert::AreEqual(0, rule.GetGradeByLev(3, 99));
		Assert::AreEqual(0, rule.GetGradeByLev(10, 99));
	}
};

#ifdef	NDEBUG
static_assert(sizeof(CDropRule_1) == 0x20 && offsetof(CDropRule_1, m_pMonster) == 4 && offsetof(CDropRule_1, m_idProcess) == 0x10 && offsetof(CDropRule_1, m_setChance) == 0x14, "");
static_assert(sizeof(CPackage) == 0x18 && offsetof(CPackage, m_setItem) == 4 && offsetof(CPackage, m_nType) == 8 && offsetof(CPackage, m_idOwner) == 0x0C && offsetof(CPackage, m_idPlayer) == 0x10 && offsetof(CPackage, m_ucMsgType) == 0x14, "");
static_assert(sizeof(CUserStorage) == 0x0C && offsetof(CUserStorage, m_pUser) == 4 && offsetof(CUserStorage, m_pPackage) == 8, "");
#endif
