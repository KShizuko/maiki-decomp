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
#include "User.h"
#include "SynAttr.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreSynAttrTests)
{
public:
	TEST_METHOD(RankTitlesAreTheTwentyNineTokens)
	{
		CSynAttr* pAttr = new CSynAttr;
		const int setRank[] = { 100, 201, 401, 402, 403, 404, 405, 420, 490, 510, 511, 520, 521, 590, 602, 610, 611, 620, 680, 690, 840,
								850, 880, 890, 920, 980, 990, 1000 };
		char szWant[32];
		for(int i = 0; i < sizeof(setRank)/sizeof(setRank[0]); i++)
		{
			sprintf(szWant, "/rank%d", setRank[i]);
			Assert::AreEqual(szWant, pAttr->GetRankTitle(setRank[i]));
		}
		Assert::AreEqual("/rank200", pAttr->GetRankTitle(200));
		Assert::AreEqual("/rank200", pAttr->GetRankTitle(1));
		Assert::AreEqual("/rank200", pAttr->GetRankTitle(999));
		delete pAttr;
	}

	TEST_METHOD(NoSyndicateGivesTheMembersFloor)
	{
		CSynAttr* pAttr = new CSynAttr;
		Assert::IsNull((void*)pAttr->m_pData);
		Assert::IsNull((void*)pAttr->m_pSynUserEudSortMgr);
		Assert::AreEqual("", pAttr->m_szAssistant);
		Assert::AreEqual((OBJID)ID_NONE, pAttr->GetSynID());
		Assert::AreEqual((DWORD)RANK_NONE, pAttr->GetSynRankShow());
		Assert::AreEqual(0, pAttr->GetProfferTotal());
		Assert::AreEqual(0, pAttr->GetProfferMoney());
		Assert::AreEqual(0, pAttr->GetProfferEMoney());
		Assert::AreEqual((unsigned)ID_NONE, pAttr->GetTimeOnline());
		Assert::IsNull(pAttr->QuerySyndicate());
		pAttr->SetAssistantName("Helper");
		Assert::AreEqual("Helper", pAttr->m_szAssistant);
#ifdef	NDEBUG
		pAttr->SetAssistantName(NULL);
		Assert::AreEqual("", pAttr->m_szAssistant);
#endif
		delete pAttr;
	}
};
