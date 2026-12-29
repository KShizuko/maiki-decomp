#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "Syndicate.h"
#include "SynPostDistribute.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreSynPostDistributeTests)
{
public:
	TEST_METHOD(AddMemberSumsClampsAndMarks)
	{
		CSynPostDistribute* pPD = CSynPostDistribute::CreateNew();
		Assert::IsFalse(pPD->AddMember(ID_NONE, 0, 0, 200, 1, 1, 1, 1, 0, 0, 0, 1, 1));
		Assert::IsTrue(pPD->AddMember(1, 0, 0, 200, 0x7FFFFFFF, 1, 0, 0, 0, 0, 0, 1, 0));
		Assert::AreEqual(0x7FFFFFFF, pPD->m_setTotal[0].nValue);
		Assert::AreEqual(0x7FFFFFFF, pPD->m_setExploit[0].nValue);
		Assert::AreEqual(1, pPD->m_setMoney[0].nValue);
		Assert::AreEqual(1, (int)pPD->m_setContributor.size());
		pPD->AddMember(2, 0, 0, 200, 10000, 10000, 10000, 10000, 0, 0, 0, 1, 10000);
		pPD->AddMember(3, 0, 0, 201, 10000, 10000, 10000, 10000, 0, 0, 0, 1, 10000);
		Assert::AreEqual(2, (int)pPD->m_setContributor.size());
		Assert::AreEqual(2u, (unsigned)pPD->m_setContributor[1]);
		Assert::AreEqual(50000, pPD->m_setTotal[1].nValue);
		Assert::AreEqual(10000, pPD->m_setEmoney[0].nValue);
		Assert::AreEqual(0, (int)pPD->m_setFlower.size());
		Assert::AreEqual(0, (int)pPD->m_setViceLeader.size());
		pPD->Release();
	}

	TEST_METHOD(AddMemberLeadersOfficersHenchmenAndWomen)
	{
		CSynPostDistribute* pPD = CSynPostDistribute::CreateNew();
		Assert::IsTrue(pPD->AddMember(1, 0, 0, 1000, 60000, 0, 0, 0, 0, 0, 0, 1, 0));
		Assert::IsTrue(pPD->AddMember(2, 0, 0, 880, 5, 0, 0, 0, 0, 0, 7123110, 1, 0));
		Assert::AreEqual(0, (int)pPD->m_setTotal.size());
		Assert::AreEqual(1, (int)pPD->m_setOfficer.size());
		Assert::AreEqual(880, pPD->m_setOfficer[0].nRank);
		Assert::AreEqual(7123110u, (unsigned)pPD->m_setOfficer[0].dwEmployTime);
		Assert::AreEqual(0, (int)pPD->m_setContributor.size());
		Assert::IsTrue(pPD->AddMember(3, 30, 1, 402, 5, 5, 5, 5, 5, 5, 0, 2, 5));
		Assert::AreEqual(0, (int)pPD->m_setTotal.size());
		Assert::IsTrue(pPD->IsAssistant(30));
		Assert::IsTrue(pPD->AddMember(4, 0, 0, 990, 1, 2, 3, 4, 6, 7, 0, 2, 5));
		Assert::AreEqual(15, pPD->m_setTotal[0].nValue);
		Assert::AreEqual(6, pPD->m_setFlower[0].nValue);
		Assert::AreEqual(7, pPD->m_setFlowerW[0].nValue);
		Assert::AreEqual(4, pPD->m_setTotem[0].nValue);
		Assert::AreEqual(3, pPD->m_setTrain[0].nValue);
		Assert::AreEqual(1, (int)pPD->m_setViceLeader.size());
		Assert::AreEqual(15, pPD->m_setViceLeader[0].nValue);
		pPD->Release();
	}

	TEST_METHOD(TheListsStayDescendingAndHoldAHundred)
	{
		CSynPostDistribute* pPD = CSynPostDistribute::CreateNew();
		for(OBJID id = 1; id <= 101; id++)
			pPD->AddMember(id, 0, 0, 200, (int)id, 0, 0, 0, 0, 0, 0, 1, 0);
		Assert::AreEqual(100, (int)pPD->m_setTotal.size());
		Assert::AreEqual(101u, (unsigned)pPD->m_setTotal[0].id);
		Assert::AreEqual(2u, (unsigned)pPD->m_setTotal[99].id);
		pPD->AddMember(2, 0, 0, 200, 1000, 0, 0, 0, 0, 0, 0, 1, 0);
		Assert::AreEqual(2u, (unsigned)pPD->m_setTotal[0].id);
		Assert::AreEqual(1002, pPD->m_setTotal[0].nValue);
		Assert::AreEqual(100, (int)pPD->m_setTotal.size());
		pPD->AddMember(200, 0, 0, 200, -1, 0, 0, 0, 0, 0, 0, 1, 0);
		Assert::AreEqual(100, (int)pPD->m_setTotal.size());
		Assert::IsTrue(pPD->m_setTotal[99].nValue > 0);
		pPD->Release();
	}

	TEST_METHOD(PreviewPostBands)
	{
		CSynPostDistribute* pPD = CSynPostDistribute::CreateNew();
		pPD->m_pSyn = NULL;
		Assert::AreEqual(200, pPD->PreviewPost(1, 0, 0, 0, 0, 0));
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::IsTrue(pPD->Create(pSyn));
		Assert::AreEqual(200, pPD->PreviewPost(1, 0, 0, 0, 0, 0));
		static SYNMEMBER_INFO info;
		memset(&info, 0, sizeof(info));
		info.idUser = 1; strcpy(info.szName, "a"); info.nRank = 200;
		Assert::IsTrue(pSyn->QueryMemberSet()->Add(&info));
		pPD->SetAssigned(10, 890, 0, 1000);
		pPD->SetAssigned(11, 850, 1, 300);
		pPD->SetAssigned(12, 850, 5, 200);
		pPD->SetAssigned(13, 690, 0, 100);
		Assert::AreEqual(890, pPD->PreviewPost(1, 250, 250, 250, 250, 999999));
		Assert::AreEqual(850, pPD->PreviewPost(1, 0, 300, 0, 0, 0));
		Assert::AreEqual(850, pPD->PreviewPost(1, 0, 0, 0, 0, 200));
		Assert::AreEqual(690, pPD->PreviewPost(1, 50, 0, 50, 0, 0));
		Assert::AreEqual(200, pPD->PreviewPost(1, 10, 0, 0, 0, 0));
		info.nRank = 850;
		Assert::AreEqual(890, pPD->PreviewPost(1, 250, 250, 250, 250, 0));
		Assert::AreEqual(850, pPD->PreviewPost(1, 100, 100, 100, 100, 0));
		info.nRank = 890;
		Assert::AreEqual(890, pPD->PreviewPost(1, 0, 0, 0, 0, 0));
		pPD->m_setAssigned.clear();
		info.nRank = 200;
		Assert::AreEqual(201, pPD->PreviewPost(1, 50000, 0, 0, 0, 0));
		Assert::AreEqual(200, pPD->PreviewPost(1, 49999, 0, 0, 0, 1));
		pPD->Release();
	}
};
