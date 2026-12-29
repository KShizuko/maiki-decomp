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
#include "GameMap.h"
#include "Role.h"
#include "MapItem.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(CMapItem) == 0x94, "");
static_assert(offsetof(CMapItem, m_id) == 0x0C && offsetof(CMapItem, m_Info) == 0x10 && offsetof(CMapItem, m_nPosX) == 0x74
		&& offsetof(CMapItem, m_nPosY) == 0x78, "");
static_assert(offsetof(CMapItem, m_tPriv) == 0x7C && offsetof(CMapItem, m_tAlive) == 0x84 && offsetof(CMapItem, m_pMap) == 0x8C
		&& offsetof(CMapItem, m_pItem) == 0x90, "");
#endif

namespace
{
	class CTestRole : public CRole
	{
	public:
		CTestRole()		{}
		virtual ~CTestRole()		{}
		virtual void	ReleaseByOwner()					{}
		virtual int		GetObjType()						{ return 0; }
		virtual void	SendShow(IRole* pRole)				{}
		virtual bool	QueryRole(void** ppv)				{ return *ppv=this,true; }
		const DWORD*	Effect()							{ return m_dwEffect; }
	};
}

TEST_CLASS(CoreRoleTests)
{
public:
	TEST_METHOD(AdjustDataExPercentSetAndAdd)
	{
		Assert::AreEqual(150, CRole::AdjustDataEx(300, ADJUST_PERCENT + 50));
		Assert::AreEqual(0, CRole::AdjustDataEx(300, ADJUST_PERCENT));
		Assert::AreEqual(10, CRole::AdjustDataEx(300, ADJUST_SET - 10));
		Assert::AreEqual(0, CRole::AdjustDataEx(300, ADJUST_SET));
		Assert::AreEqual(320, CRole::AdjustDataEx(300, 20));
		Assert::AreEqual(280, CRole::AdjustDataEx(300, -20));
		Assert::AreEqual(329, CRole::AdjustDataEx(300, ADJUST_PERCENT - 1 - 29970));
	}

	TEST_METHOD(WellStatusIsTheReferencesTen)
	{
		const int nWell[] = { 10, 12, 13, 15, 16, 17, 19, 24, 25, 26 };
		int nCount = 0;
		for(int i = 0; i < 256; i++)
			if(CRole::IsWellStatus(i))
				nCount++;
		Assert::AreEqual(10, nCount);
		for(int j = 0; j < 10; j++)
			Assert::IsTrue(CRole::IsWellStatus(nWell[j]));
	}

	TEST_METHOD(BadlyStatusIs2008sSeven)
	{
		const int nBadly[] = { STATUS_POISON, STATUS_SYNCRIME, STATUS_FREEZE, STATUS_PALSY, STATUS_SLOWDOWN2, STATUS_FAINT, STATUS_CONFUSION };
		int nCount = 0;
		for(int i = 0; i < 256; i++)
			if(CRole::IsBadlyStatus(i))
				nCount++;
		Assert::AreEqual(7, nCount);
		for(int j = 0; j < 7; j++)
			Assert::IsTrue(CRole::IsBadlyStatus(nBadly[j]));
		Assert::IsFalse(CRole::IsBadlyStatus(STATUS_SMOKE));
		Assert::IsFalse(CRole::IsBadlyStatus(STATUS_DARKNESS));
	}

	TEST_METHOD(EffectBitsAreOneBasedOver128)
	{
		CTestRole role;
		const DWORD dwZero[4] = { 0, 0, 0, 0 };
		Assert::IsTrue(role.IsEffectEqual(dwZero));

		role.SetEffect(1);
		role.SetEffect(33);
		role.SetEffect(128);
		role.SetEffect(0);
		const DWORD* p = role.Effect();
		Assert::AreEqual((DWORD)1, p[0]);
		Assert::AreEqual((DWORD)1, p[1]);
		Assert::AreEqual((DWORD)0, p[2]);
		Assert::AreEqual((DWORD)0x80000000, p[3]);

		Assert::IsTrue(role.TestEffect(1));
		Assert::IsTrue(role.TestEffect(33));
		Assert::IsFalse(role.TestEffect(2));
		Assert::IsTrue(role.TestEffect(0));

		role.ClrEffect(33);
		Assert::AreEqual((DWORD)0, p[1]);
		Assert::IsFalse(role.TestEffect(33));
	}

	TEST_METHOD(KeepEffectMasksAndGetEffectCopies)
	{
		CTestRole role;
		for(int i = 1; i <= 6; i++)
			role.SetEffect(i);
		const int nKeep[] = { 2, 0, 4 };
		role.KeepEffect(nKeep, 3);
		DWORD dwOut[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
		const DWORD* pRet = role.GetEffect(dwOut);
		Assert::AreEqual((DWORD)0x0A, dwOut[0]);
		Assert::AreEqual((DWORD)0, dwOut[1]);
		Assert::IsTrue(pRet == role.Effect());
		Assert::IsTrue(role.GetEffect(NULL) == role.Effect());
		Assert::IsTrue(role.IsEffectEqual(dwOut));
		dwOut[2] = 1;
		Assert::IsFalse(role.IsEffectEqual(dwOut));

		role.ClearEffect();
		const DWORD dwZero[4] = { 0, 0, 0, 0 };
		Assert::IsTrue(role.IsEffectEqual(dwZero));
	}
};
