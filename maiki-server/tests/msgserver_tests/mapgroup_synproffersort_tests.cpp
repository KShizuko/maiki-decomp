#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "SynProfferSort.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreSynProfferSortTests)
{
public:
	TEST_METHOD(UpdateKeepsTheLargestDescendingAndTrims)
	{
		CSynProfferSort* pSort = CSynProfferSort::CreateNew();
		Assert::IsTrue(pSort->Create(3));
		Assert::AreEqual(3, pSort->m_nSize);
		Assert::IsTrue(pSort->Update(1, 10, 0));
		Assert::IsTrue(pSort->Update(2, 30, 0));
		Assert::IsTrue(pSort->Update(3, 20, 0));
		Assert::IsTrue(pSort->Update(4, 40, 0));
		Assert::AreEqual(3, pSort->GetAmount());
		Assert::AreEqual(4u, (unsigned)pSort->GetByIndex(0)->id);
		Assert::AreEqual(2u, (unsigned)pSort->GetByIndex(1)->id);
		Assert::AreEqual(3u, (unsigned)pSort->GetByIndex(2)->id);
		Assert::IsTrue(pSort->Update(5, -5, 0));
		Assert::AreEqual(3, pSort->GetAmount());
		Assert::AreEqual(20, pSort->GetByIndex(2)->nValue);
		Assert::IsFalse(pSort->Update(ID_NONE, 99, 0));
		pSort->Release();
	}

	TEST_METHOD(UpdateAddsToAnExistingEntryAndResorts)
	{
		CSynProfferSort* pSort = CSynProfferSort::CreateNew();
		pSort->Create(2);
		pSort->Update(7, 5, 11);
		pSort->Update(8, 9, 22);
		Assert::IsTrue(pSort->Update(7, 10, 33));
		Assert::AreEqual(2, pSort->GetAmount());
		Assert::AreEqual(7u, (unsigned)pSort->GetByIndex(0)->id);
		Assert::AreEqual(15, pSort->GetByIndex(0)->nValue);
		Assert::AreEqual(11, pSort->GetByIndex(0)->nExtra);
		Assert::IsTrue(pSort->Remove(8));
		Assert::IsFalse(pSort->Remove(8));
		Assert::IsFalse(pSort->Remove(ID_NONE));
		Assert::AreEqual(1, pSort->GetAmount());
		pSort->Clear();
		Assert::AreEqual(0, pSort->GetAmount());
		pSort->Release();
	}

	TEST_METHOD(TheManagerKeepsEightSortsOfTheirSizes)
	{
		CSynProfferSortMgr* pMgr = CSynProfferSortMgr::CreateNew();
		Assert::AreEqual(8, (int)pMgr->m_setSort.size());
		Assert::IsTrue(pMgr->m_pSyn == NULL);
		for(int nType = SYNPROFFERSORT_TOTAL; nType < SYNPROFFERSORT_LAST; nType++)
			Assert::AreEqual(nType == SYNPROFFERSORT_TOTAL ? 100 : 20, pMgr->m_setSort[nType]->m_nSize);
		for(OBJID id = 1; id <= 21; id++)
		{
			pMgr->Update(SYNPROFFERSORT_TOTAL, id, (int)id);
			pMgr->Update(SYNPROFFERSORT_MONEY, id, (int)id);
		}
		Assert::AreEqual(1, pMgr->GetRank(SYNPROFFERSORT_TOTAL, 21));
		Assert::AreEqual(21, pMgr->GetRank(SYNPROFFERSORT_TOTAL, 1));
		Assert::AreEqual(1, pMgr->GetRank(SYNPROFFERSORT_MONEY, 21));
		Assert::AreEqual(20, pMgr->GetRank(SYNPROFFERSORT_MONEY, 2));
		Assert::AreEqual(0, pMgr->GetRank(SYNPROFFERSORT_MONEY, 1));
		Assert::AreEqual(0, pMgr->GetRank(SYNPROFFERSORT_EXPLOIT, 21));
		Assert::IsTrue(pMgr->Update(SYNPROFFERSORT_NONE, 1, 1));
		Assert::IsTrue(pMgr->Remove(21));
		Assert::AreEqual(0, pMgr->GetRank(SYNPROFFERSORT_TOTAL, 21));
		Assert::AreEqual(1, pMgr->GetRank(SYNPROFFERSORT_TOTAL, 20));
		pMgr->Release();
	}

	TEST_METHOD(TheUsersEudemonListAddsOncePerEudemon)
	{
		CSynUserEudSortMgr* pMgr = new CSynUserEudSortMgr;
		Assert::IsTrue(pMgr->m_pUser == NULL);
		TOTEM_MEMBER info;
		memset(&info, 0, sizeof(info));
		info.idUser = 9; info.idEudemon = 100; info.nStar = 500;
		Assert::IsTrue(pMgr->Add(&info));
		Assert::IsFalse(pMgr->Add(&info));
		info.idEudemon = 101;
		Assert::IsTrue(pMgr->Add(&info));
		Assert::AreEqual(2, (int)pMgr->m_setEud.size());
		Assert::IsTrue(pMgr->SetValue(101, 777));
		Assert::AreEqual(777, pMgr->m_setEud[1].nStar);
		Assert::IsFalse(pMgr->SetValue(ID_NONE, 1));
		Assert::IsTrue(pMgr->SetName(100, "Name"));
		Assert::AreEqual("Name", (const char*)pMgr->m_setEud[0].szEudName);
		Assert::IsTrue(pMgr->Remove(100));
		Assert::IsFalse(pMgr->Remove(100));
		Assert::AreEqual(1, (int)pMgr->m_setEud.size());
		Assert::AreEqual(101u, (unsigned)pMgr->m_setEud[0].idEudemon);
		pMgr->Release();
	}
};
