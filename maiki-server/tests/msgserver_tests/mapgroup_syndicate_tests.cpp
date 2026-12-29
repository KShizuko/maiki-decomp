#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <string>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "AutoLink.h"
#include "Syndicate.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CSynTestRecord : public IRecord
{
	CSynTestRecord()								{ memset(m_n, 0, sizeof(m_n)); }
	virtual ~CSynTestRecord()						{}
	virtual void	Release()						{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)		{ return strcmp(szField, "id") == 0 ? m_n[0] : 0; }
	virtual int		GetInt(int nIdx)				{ return m_n[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)				{ return ""; }
	virtual void	SetInt(int nIdx, int nData)		{ m_n[nIdx] = nData; }
	virtual bool	UpdateRecord(bool bFlag)		{ return true; }
	int				m_n[45];
};
struct CSynTestRecordset : public IRecordset
{
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CSynTestRecord; }
	virtual void		Release()							{}
	virtual int			GetInt(int nIdx)					{ return 0; }
	virtual LPCTSTR		GetStr(int nIdx)					{ return ""; }
	virtual UINT		RecordCount()						{ return 1; }
	virtual bool		MoveNext()							{ return false; }
};

static CSyndicate* NewSynOfLevel(int nLevel)
{
	CSyndicate* pSyn = CSyndicate::CreateNew(4);
	CSynTestRecordset res;
	pSyn->m_pData = CSynBase::CreateNew();
	pSyn->m_pData->Create(&res);
	pSyn->m_pData->SetInt(SYNDATA_RANK, nLevel);
	return pSyn;
}

static void FreeSyn(CSyndicate* pSyn)
{
	if(pSyn->m_pData)
	{
		pSyn->m_pData->Release();
		pSyn->m_pData = NULL;
	}
	pSyn->ReleaseByOwner();
}

struct POSTMAX_EXPECT { int nLevel; int nRank; int nValue; };
static const POSTMAX_EXPECT	s_setPostMax[] =
{
	{1, 590, 1}, {1, 680, 1}, {1, 840, 1}, {1, 880, 1}, {1, 890, 1}, {1, 980, 1}, {1, 990, 2},
	{2, 590, 1}, {2, 680, 1}, {2, 690, 1}, {2, 840, 1}, {2, 880, 1}, {2, 890, 1}, {2, 980, 1}, {2, 490, 2}, {2, 990, 2},
	{3, 840, 1}, {3, 880, 1}, {3, 980, 1}, {3, 490, 2}, {3, 590, 2}, {3, 680, 2}, {3, 690, 2}, {3, 890, 2}, {3, 990, 2},
	{4, 840, 1}, {4, 880, 1}, {4, 980, 1}, {4, 590, 2}, {4, 680, 2}, {4, 890, 2}, {4, 690, 3}, {4, 990, 3}, {4, 490, 4}, {4, 850, 7},
	{5, 880, 1}, {5, 980, 1}, {5, 840, 2}, {5, 990, 3}, {5, 490, 4}, {5, 590, 4}, {5, 680, 4}, {5, 690, 4}, {5, 890, 4}, {5, 850, 7},
	{6, 840, 2}, {6, 880, 2}, {6, 980, 2}, {6, 990, 3}, {6, 590, 4}, {6, 680, 4}, {6, 890, 4}, {6, 690, 5}, {6, 490, 6}, {6, 850, 7},
	{7, 840, 2}, {7, 880, 2}, {7, 980, 2}, {7, 990, 4}, {7, 490, 6}, {7, 590, 6}, {7, 680, 6}, {7, 690, 6}, {7, 890, 6}, {7, 850, 7},
	{8, 880, 2}, {8, 980, 2}, {8, 840, 4}, {8, 990, 4}, {8, 590, 6}, {8, 680, 6}, {8, 890, 6}, {8, 490, 8}, {8, 690, 8}, {8, 850, 14},
	{9, 880, 2}, {9, 980, 2}, {9, 840, 4}, {9, 990, 4}, {9, 490, 8}, {9, 590, 8}, {9, 680, 8}, {9, 690, 8}, {9, 890, 8}, {9, 850, 14},
	{10, 880, 2}, {10, 980, 2}, {10, 840, 4}, {10, 990, 4}, {10, 680, 8}, {10, 490, 10}, {10, 590, 10}, {10, 690, 10}, {10, 890, 10}, {10, 850, 14},
};

TEST_CLASS(CoreSyndicateTests)
{
public:
	TEST_METHOD(PostMaxAmountIsTheImagesTable)
	{
		for(int nLevel = 0; nLevel <= 11; nLevel++)
		{
			CSyndicate* pSyn = NewSynOfLevel(nLevel);
			for(int nRank = 0; nRank <= 1100; nRank++)
			{
				int nWant = 0;
				for(int i = 0; i < sizeof(s_setPostMax)/sizeof(s_setPostMax[0]); i++)
				{
					if(s_setPostMax[i].nLevel == nLevel && s_setPostMax[i].nRank == nRank)
						nWant = s_setPostMax[i].nValue;
				}
				Assert::AreEqual(nWant, pSyn->GetPostMaxAmount(nRank));
			}
			FreeSyn(pSyn);
		}
	}

	TEST_METHOD(LevelTierHenchmanAndCoachLimits)
	{
		const int setTier[]		= { 0, 0, 0, 0, 2, 2, 2, 2, 4, 4, 4, 4 };
		const int setHench[]	= { 0, 1, 1, 2, 2, 3, 3, 3, 4, 4, 5, 0 };
		const int setCoach[]	= { 0, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0 };
		for(int nLevel = 0; nLevel <= 11; nLevel++)
		{
			CSyndicate* pSyn = NewSynOfLevel(nLevel);
			Assert::AreEqual(setTier[nLevel], pSyn->GetLevelTier());
			Assert::AreEqual(setHench[nLevel], pSyn->GetHenchmanLimit(1000));
			Assert::AreEqual(setHench[nLevel], pSyn->GetHenchmanLimit(0));
			Assert::AreEqual(setCoach[nLevel], pSyn->GetCoachLimit());
			FreeSyn(pSyn);
		}
		CSyndicate* pSyn = NewSynOfLevel(-1);
		Assert::AreEqual(0, pSyn->GetLevelTier());
		FreeSyn(pSyn);
	}

	TEST_METHOD(CoachRoomIsTheLimitLessTheTakenPlaces)
	{
		CSyndicate* pSyn = NewSynOfLevel(5);
		Assert::AreEqual(4, pSyn->GetCoachRoom());
		pSyn->m_pData->SetInt(SYNDATA_COACH_USER0, 101);
		pSyn->m_pData->SetInt(SYNDATA_COACH_USER8, 102);
		Assert::AreEqual(2, pSyn->GetCoachRoom());
		Assert::IsTrue(pSyn->IsCoach(101));
		Assert::IsTrue(pSyn->IsCoach(102));
		Assert::IsFalse(pSyn->IsCoach(103));
		Assert::IsFalse(pSyn->IsCoach(ID_NONE));
		FreeSyn(pSyn);
		pSyn = NewSynOfLevel(1);
		pSyn->m_pData->SetInt(SYNDATA_COACH_USER0, 101);
		Assert::AreEqual(0, pSyn->GetCoachRoom());
		FreeSyn(pSyn);
	}

	TEST_METHOD(AppointAndDismissRules)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::IsTrue(pSyn->CanAppoint(1000, 200));
		Assert::IsTrue(pSyn->CanAppoint(1000, -5));
		Assert::IsTrue(pSyn->CanAppoint(1000, 990));
		Assert::IsTrue(pSyn->CanAppoint(1000, 920));
		Assert::IsFalse(pSyn->CanAppoint(1000, 201));
		Assert::IsFalse(pSyn->CanAppoint(1000, 980));
		Assert::IsTrue(pSyn->CanAppoint(990, 620));
		Assert::IsTrue(pSyn->CanAppoint(980, 611));
		Assert::IsFalse(pSyn->CanAppoint(980, 610));
		Assert::IsTrue(pSyn->CanAppoint(920, 610));
		Assert::IsFalse(pSyn->CanAppoint(920, 620));
		Assert::IsTrue(pSyn->CanAppoint(890, 520));
		Assert::IsTrue(pSyn->CanAppoint(880, 510));
		Assert::IsTrue(pSyn->CanAppoint(880, 100));
		Assert::IsTrue(pSyn->CanAppoint(850, 521));
		Assert::IsTrue(pSyn->CanAppoint(840, 511));
		Assert::IsFalse(pSyn->CanAppoint(840, 200));
		Assert::IsFalse(pSyn->CanAppoint(690, 200));
		Assert::IsFalse(pSyn->CanDismiss(1000, 1000));
		Assert::IsTrue(pSyn->CanDismiss(1000, 990));
		Assert::IsTrue(pSyn->CanDismiss(990, 600));
		Assert::IsFalse(pSyn->CanDismiss(990, 601));
		Assert::IsTrue(pSyn->CanDismiss(920, 200));
		Assert::IsTrue(pSyn->CanDismiss(980, 520));
		Assert::IsFalse(pSyn->CanDismiss(890, 200));
		Assert::IsTrue(pSyn->CanDo(1000, 920, 1));
		Assert::IsFalse(pSyn->CanDo(1000, 1000, 2));
		Assert::IsTrue(pSyn->CanDo(1000, 990, 2));
		Assert::IsFalse(pSyn->CanDo(1000, 920, 0));
		Assert::IsFalse(pSyn->CanDo(1000, 920, 3));
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(TotemSharePercentAndBattleRank)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		struct { int nRank; int nPercent; } set[] = {
			{200, 10}, {201, 15}, {401, 20}, {402, 20}, {403, 20}, {404, 20}, {405, 20}, {420, 20}, {490, 20}, {510, 30}, {511, 30},
			{520, 30}, {521, 30}, {590, 30}, {602, 50}, {610, 50}, {611, 50}, {620, 50}, {680, 50}, {690, 50}, {840, 70}, {850, 70},
			{880, 80}, {890, 80}, {920, 90}, {980, 90}, {990, 90}, {1000, 100},
			{0, 0}, {100, 0}, {199, 0}, {202, 0}, {400, 0}, {406, 0}, {600, 0}, {601, 0}, {700, 0}, {900, 0}, {999, 0}, {1001, 0} };
		for(int i = 0; i < sizeof(set)/sizeof(set[0]); i++)
			Assert::AreEqual(set[i].nPercent, pSyn->GetTotemSharePercent(set[i].nRank));
		const int setLow[] = { 3, 6, 9, 12, 15, 18, 21, 24, 28 };
		Assert::AreEqual(1, pSyn->GetRankOfBattle(-1));
		Assert::AreEqual(1, pSyn->GetRankOfBattle(2));
		for(int i = 0; i < 9; i++)
		{
			Assert::AreEqual(i+2, pSyn->GetRankOfBattle(setLow[i]));
			Assert::AreEqual(i+1, pSyn->GetRankOfBattle(setLow[i]-1));
		}
		Assert::AreEqual(10, pSyn->GetRankOfBattle(64));
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(RankClasses)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		for(int nRank = 0; nRank <= 1100; nRank++)
		{
			bool bAssist	= nRank == 990 || nRank == 920 || nRank == 890 || nRank == 850 || nRank == 980 || nRank == 880 || nRank == 840;
			bool bOfficial	= nRank == 980 || nRank == 680 || nRank == 880 || nRank == 840;
			bool bHench		= (nRank >= 401 && nRank <= 405) || nRank == 602;
			bool bSaved		= nRank == 980 || nRank == 680 || nRank == 840 || nRank == 880 || nRank == 990 || nRank == 1000;
			Assert::AreEqual(bAssist, pSyn->CanHaveAssistant(nRank));
			Assert::AreEqual(bOfficial, pSyn->IsOfficialRank(nRank));
			Assert::AreEqual(bHench, pSyn->IsHenchmanRank(nRank));
			Assert::AreEqual(bSaved, pSyn->IsSavedRank(nRank));
			Assert::AreEqual(nRank == 1000, pSyn->IsLeaderRank(nRank));
			Assert::AreEqual(nRank > 201, pSyn->IsAboveMember(nRank));
		}
		Assert::IsFalse(pSyn->IsAboveMember(-300));
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(PostLowestKeysAndStore)
	{
		const int setKey[] = { 890, 690, 590, 490, 10850, 20850, 30850, 40850, 50850, 60850, 70850 };
		for(int i = 0; i < 4; i++)
			Assert::AreEqual(i, CSyndicate::GetPostIndex(setKey[i], 0));
		for(int j = 1; j <= 7; j++)
			Assert::AreEqual(3 + j, CSyndicate::GetPostIndex(850, j));
		Assert::AreEqual(-1, CSyndicate::GetPostIndex(850, 0));
		Assert::AreEqual(-1, CSyndicate::GetPostIndex(890, 1));
		Assert::AreEqual(-1, CSyndicate::GetPostIndex(1000, 0));

		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		pSyn->SetPostLowest(1, 890, 500, 0);
		Assert::AreEqual(500, (int)pSyn->m_setPostLowest[0]);
		pSyn->SetPostLowest(2, 890, 700, 0);
		Assert::AreEqual(500, (int)pSyn->m_setPostLowest[0]);
		pSyn->SetPostLowest(3, 890, -10, 0);
		Assert::AreEqual(-10, (int)pSyn->m_setPostLowest[0]);
		pSyn->SetPostLowest(4, 850, 30, 3);
		Assert::AreEqual(30, (int)pSyn->m_setPostLowest[6]);
		pSyn->SetPostLowest(5, 1000, 30, 0);
		for(int k = 0; k < POST_PRO_LOWEST_SIZE+1; k++)
		{
			if(k != 0 && k != 6)
				Assert::AreEqual(0, (int)pSyn->m_setPostLowest[k]);
		}
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(LevelChangeWord)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::IsFalse(pSyn->SetRankIfChanged(5, 5));
		Assert::AreEqual(0, (int)pSyn->m_usLevelChange);
		Assert::IsTrue(pSyn->SetRankIfChanged(6, 5));
		Assert::AreEqual(1, (int)pSyn->m_usLevelChange);
		Assert::IsTrue(pSyn->SetRankIfChanged(4, 5));
		Assert::AreEqual(2, (int)pSyn->m_usLevelChange);
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(MemberSetIndexes)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		SYNMEMBER_INFO setInfo[3];
		setInfo[0].Create(11, "Alpha", "Mate", 200, 0, 0, 30, 0);
		setInfo[1].Create(12, "Beta", "", 1000, 21, 0, 40, 6110100);
		setInfo[2].Create(13, "Gamma", "", 602, 0, 12, 50, 0);
		Assert::AreEqual((OBJID)12, setInfo[1].idUser);
		Assert::AreEqual("Beta", setInfo[1].GetName());
		Assert::AreEqual(1000, setInfo[1].nRank);
		Assert::AreEqual((OBJID)21, setInfo[1].idAssistant);
		Assert::AreEqual((DWORD)6110100, setInfo[1].dwEmployTime);
		Assert::AreEqual((OBJID)12, setInfo[2].idMaster);
		Assert::AreEqual(50, setInfo[2].nLevel);
		Assert::AreEqual("Mate", setInfo[0].szMate);
		for(int i = 0; i < 3; i++)
			Assert::IsTrue(pSyn->m_setMember.Add(&setInfo[i]));
		Assert::AreEqual(3, pSyn->m_setMember.GetAmount());
		Assert::IsTrue(&setInfo[1] == pSyn->m_setMember.GetById(12));
		Assert::IsTrue(&setInfo[2] == pSyn->m_setMember.GetByName("Gamma"));
		Assert::IsTrue(&setInfo[0] == pSyn->m_setMember.GetByIndex(0));
		Assert::IsNull(pSyn->m_setMember.GetById(14));
		Assert::IsNull(pSyn->m_setMember.GetByName("Delta"));
		pSyn->m_setMember.Del(12);
		Assert::AreEqual(2, pSyn->m_setMember.GetAmount());
		Assert::IsNull(pSyn->m_setMember.GetById(12));
		Assert::IsNull(pSyn->m_setMember.GetByName("Beta"));
		Assert::IsTrue(&setInfo[2] == pSyn->m_setMember.GetByIndex(1));
		pSyn->m_setMember.Del(99);
		Assert::AreEqual(2, pSyn->m_setMember.GetAmount());
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(DailyTrainingContributionIsCapped)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		Assert::AreEqual(0, pSyn->AddDailyProfferLimited(7, 10, 3));
		Assert::AreEqual(600, pSyn->AddDailyProfferLimited(7, 600, 4));
		Assert::AreEqual(400, pSyn->AddDailyProfferLimited(7, 600, 4));
		Assert::AreEqual(1000, pSyn->GetDailyProffer(7, 4));
		Assert::AreEqual(0, pSyn->AddDailyProfferLimited(7, 1, 4));
		Assert::AreEqual(0, pSyn->GetDailyProffer(7, 3));
		Assert::IsTrue(pSyn->AddDailyProffer(8, 5, 2));
		Assert::AreEqual(5, pSyn->GetDailyProffer(8, 4));
		Assert::IsTrue(pSyn->AddDailyProffer(8, 5, 2));
		Assert::AreEqual(5, pSyn->GetDailyProffer(8, 4));
		Assert::IsFalse(pSyn->AddDailyProffer(ID_NONE, 5, 4));
		Assert::IsFalse(pSyn->AddDailyProffer(9, 0, 4));
		Assert::IsFalse(pSyn->AddDailyProffer(9, -1, 4));
		pSyn->ClearDailyProffer();
		Assert::AreEqual(0, pSyn->GetDailyProffer(7, 4));
		Assert::AreEqual((size_t)0, pSyn->m_setDailyProffer.size());
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(OfficersAboveThePlainMember)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		pSyn->SetOfficerRank(1, 990);
		pSyn->SetOfficerRank(2, 201);
		pSyn->SetOfficerRank(3, 202);
		pSyn->SetOfficerRank(ID_NONE, 990);
		Assert::AreEqual(2, pSyn->GetOfficerCount());
		pSyn->SetOfficerRank(1, 880);
		Assert::AreEqual(880, pSyn->m_setOfficer[1]);
		pSyn->SetOfficerRank(3, 200);
		Assert::AreEqual(1, pSyn->GetOfficerCount());
		pSyn->ReleaseByOwner();
	}

	TEST_METHOD(HenchmenByMaster)
	{
		CSyndicate* pSyn = CSyndicate::CreateNew(4);
		pSyn->AddHenchman(31, 40, "Henchman1", 12);
		pSyn->AddHenchman(32, 41, "Henchman2", 12);
		pSyn->AddHenchman(33, 42, "Henchman3", 13);
		Assert::AreEqual(2, pSyn->CountHenchmen(12));
		Assert::AreEqual(1, pSyn->CountHenchmen(13));
		pSyn->AddHenchman(33, 43, "Henchman3", 12);
		Assert::AreEqual(3, pSyn->CountHenchmen(12));
		Assert::AreEqual(0, pSyn->CountHenchmen(13));
		Assert::AreEqual(43, pSyn->m_setHenchman[33].nLevel);
		pSyn->DelHenchman(32);
		Assert::AreEqual(2, pSyn->CountHenchmen(12));
		Assert::IsFalse(pSyn->DismissHenchmenOf(ID_NONE, false));
		Assert::IsFalse(pSyn->DismissHenchmenOf(13, false));
		Assert::IsTrue(pSyn->DismissHenchmenOf(12, false));
		Assert::AreEqual((size_t)0, pSyn->m_setHenchman.size());
		pSyn->ReleaseByOwner();
	}
};
