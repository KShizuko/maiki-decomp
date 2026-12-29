#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "AutoLink.h"
#include "GameMap.h"
#include "Syndicate.h"
#include "SynManager.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreSynManagerTests)
{
public:
	TEST_METHOD(EudemonRegistrationsCountPerEudemon)
	{
		CSynManager* pMgr = new CSynManager(4);
		Assert::AreEqual(0, pMgr->GetEudRegToday(101));
		pMgr->AddEudRegToday(1, 101);
		pMgr->AddEudRegToday(2, 101);
		pMgr->AddEudRegToday(1, 102);
		Assert::AreEqual(2, pMgr->GetEudRegToday(101));
		Assert::AreEqual(1, pMgr->GetEudRegToday(102));
		Assert::AreEqual(0, pMgr->GetEudRegToday(1));
		pMgr->Release();
	}

	TEST_METHOD(UserTotemCountIncrementsAndDecrements)
	{
		CSynManager* pMgr = new CSynManager(4);
		Assert::AreEqual(0, pMgr->GetUserTotemCount(7));
		Assert::AreEqual(1, pMgr->IncUserTotemCount(7));
		Assert::AreEqual(2, pMgr->IncUserTotemCount(7));
		Assert::AreEqual(2, pMgr->GetUserTotemCount(7));
		Assert::AreEqual(1, pMgr->DecUserTotemCount(7));
		Assert::AreEqual(0, pMgr->DecUserTotemCount(7));
		Assert::AreEqual((size_t)0, pMgr->m_mapUserTotemCount.size());
		Assert::AreEqual(0, pMgr->DecUserTotemCount(7));
		pMgr->m_mapUserTotemCount[8] = -3;
		Assert::AreEqual(-3, pMgr->DecUserTotemCount(8));
		Assert::AreEqual(-3, pMgr->GetUserTotemCount(8));
		pMgr->Release();
	}

	TEST_METHOD(SnoopRecordKeepsOneSyndicatePerUser)
	{
		CSynManager* pMgr = new CSynManager(4);
		Assert::IsFalse(pMgr->IsSnooped(5, 9));
		Assert::IsTrue(pMgr->SetSnoop(5, 9));
		Assert::IsTrue(pMgr->IsSnooped(5, 9));
		Assert::IsFalse(pMgr->IsSnooped(5, 10));
		Assert::IsTrue(pMgr->SetSnoop(5, 10));
		Assert::IsFalse(pMgr->IsSnooped(5, 9));
		Assert::IsTrue(pMgr->ClearSnoop(5));
		Assert::IsFalse(pMgr->ClearSnoop(5));
		Assert::IsFalse(pMgr->IsSnooped(5, 10));
		pMgr->Release();
	}

	TEST_METHOD(BuildSynTreeBoundsTheDepth)
	{
		CSynManager* pMgr = new CSynManager(4);
		SynTreeInfo info;
		int nDepth = 0;
		Assert::IsTrue(pMgr->BuildSynTree(1, info, nDepth, SYNINFO_LIST));
		Assert::AreEqual(0, nDepth);
		Assert::AreEqual((size_t)0, info.idChildSynList.size());
		nDepth = 2;
		Assert::IsTrue(pMgr->BuildSynTree(1, info, nDepth, SYNINFO_LIST));
		Assert::AreEqual(2, nDepth);
		pMgr->Release();
	}

	TEST_METHOD(SyndicateWarScoresAddFindAndErase)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::IsNotNull(pSyn);
		Assert::AreEqual(0, pSyn->GetSynWarScore(11));
		pSyn->AddSynWarScore(11, 5);
		pSyn->AddSynWarScore(12, 7);
		pSyn->AddSynWarScore(11, -2);
		Assert::AreEqual(3, pSyn->GetSynWarScore(11));
		Assert::AreEqual(7, pSyn->GetSynWarScore(12));
		pSyn->ClearSynWarScore(11);
		Assert::AreEqual(0, pSyn->GetSynWarScore(11));
		Assert::AreEqual(7, pSyn->GetSynWarScore(12));
		Assert::AreEqual((size_t)1, pSyn->m_setSynWarScore.size());
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(SyndicateConstructorClearsItsMembers)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::AreEqual((OBJID)ID_NONE, pSyn->m_idSyn);
		Assert::IsNull(pSyn->m_pData);
		Assert::IsNull((void*)pSyn->m_pTotemGroup);
		Assert::IsNull((void*)pSyn->m_pSynPostDistribute);
		Assert::IsNull((void*)pSyn->m_pSynProfferSortMgr);
		Assert::AreEqual(4u, (unsigned)pSyn->m_idProcess);
		for(int i = 0; i < POST_PRO_LOWEST_SIZE+1; i++)
			Assert::AreEqual(0, (int)pSyn->m_setPostLowest[i]);
		Assert::IsFalse(pSyn->IsMember(1));
		pSyn->ReleaseByOwner();
	}
};
