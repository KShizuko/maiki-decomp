#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "BaseFunc.h"
#include "EudemonFunc.h"
#include "UserHatchBatchPackage.h"
#include "EudStorageSet.h"
#include "NpcEudEvolve.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CNpcEudEvolveTest : CNpcEudEvolve
{
	using CNpcEudEvolve::m_queEvolve;
	using CNpcEudEvolve::m_queEvolving;
	using CNpcEudEvolve::m_tEvolve;
	using CNpcEudEvolve::m_tEvolving;
	using CNpcEudEvolve::m_idProcess;
	using CNpcEudEvolve::m_dwPart73;
};
struct CEudStorageSetTest : CEudStorageSet
{
	using CEudStorageSet::m_mapEudPackage;
	using CEudStorageSet::m_pOwner;
};

TEST_CLASS(EudemonFuncTests)
{
public:
	TEST_METHOD(GrowInfoIsZeroed)
	{
		EUDGROW_INFO info;
		Assert::AreEqual((DWORD)0, (DWORD)info.idEudemon);
		Assert::AreEqual((DWORD)0, info.dwType);
		Assert::AreEqual(0, info.nOldValue);
		Assert::AreEqual(0, info.nNewValue);
		Assert::IsTrue(info.pEudemon == NULL);
	}

	TEST_METHOD(RemainSecsNeverBelowZero)
	{
		int tNow = (int)::TimeGet(TIME_SECOND);
		Assert::AreEqual(0, ::GetRemainSecs(0, 0));
		Assert::AreEqual(0, ::GetRemainSecs(tNow - 10, 5));
		int nRemain = ::GetRemainSecs(tNow, 100);
		Assert::IsTrue(nRemain >= 99 && nRemain <= 100);
		nRemain = ::GetRemainSecs(100, tNow);
		Assert::IsTrue(nRemain >= 99 && nRemain <= 100);
	}
};

TEST_CLASS(NpcEudEvolveTests)
{
public:
	TEST_METHOD(ConstructionAndCreate)
	{
		CNpcEudEvolveTest* pObj = new CNpcEudEvolveTest;
		Assert::IsTrue(pObj->m_queEvolve.empty());
		Assert::IsTrue(pObj->m_queEvolving.empty());
		Assert::AreEqual((DWORD)0, pObj->m_dwPart73);
		Assert::IsTrue(pObj->Create(7));
		Assert::AreEqual((DWORD)7, (DWORD)pObj->m_idProcess);
		pObj->Release();
	}
};

TEST_CLASS(EudStorageSetTests)
{
public:
	TEST_METHOD(EmptyStoresFindNothing)
	{
		CEudStorageSetTest* pSet = new CEudStorageSetTest;
		Assert::IsTrue(pSet->m_mapEudPackage.empty());
		pSet->m_pOwner = (CUser*)pSet;
		Assert::IsTrue(pSet->GetItem(1001, 0) == NULL);
		Assert::IsTrue(pSet->GetItem(1001, 77) == NULL);
		pSet->m_pOwner = NULL;
		delete pSet;
	}
};

struct CUserHatchBatchPackageTest : CUserHatchBatchPackage
{
	CUserHatchBatchPackageTest()	{}
	using CUserHatchBatchPackage::m_setItem;
	using CUserHatchBatchPackage::m_nType;
#ifdef	NDEBUG
	using CUserHatchBatchPackage::operator new;
	using CUserHatchBatchPackage::operator delete;
#endif
};

TEST_CLASS(UserHatchBatchPackageTests)
{
public:
	TEST_METHOD(RestoredSlotsOnAnEmptyHatchery)
	{
		CUserHatchBatchPackageTest* pPackage = new CUserHatchBatchPackageTest;
		pPackage->m_nType	= _STORE_USERHATCHBATCHPACKAGE;
		pPackage->m_setItem	= CItemSet::CreateNew(true);
		Assert::IsTrue(pPackage->CheckOut(1, false) == NULL);
		Assert::IsTrue(pPackage->GetItemByID(1) == NULL);
		Assert::IsTrue(pPackage->GetItemByIndex(0) == NULL);
		Assert::IsTrue(pPackage->GetItemByIndex(-1) == NULL);
		Assert::AreEqual(215, _STORE_USERHATCHBATCHPACKAGE);
		pPackage->Release();
	}
};
