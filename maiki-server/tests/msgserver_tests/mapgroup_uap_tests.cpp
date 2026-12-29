#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "GameActionUserAttribProc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(CGameActionUserAttribProc::ATTRPROC_INFO) == 0x44, "");
static_assert(offsetof(CGameActionUserAttribProc::ATTRPROC_INFO, pFunc) == 0x40, "");
static_assert(CGameActionUserAttribProc::MAX_ATTRPROC == 57, "");
static_assert(offsetof(CGameActionUserAttribProc, m_setProc) == 4, "");
static_assert(sizeof(CGameActionUserAttribProc::MK_EXPAWARD_INFO) == 0x18, "");

namespace
{
	int		s_nStubCalls = 0;
	LPCTSTR	s_pszStubOpt = NULL;
	bool	StubHandler(CActionData* pAction, CUser* pUser, LPCTSTR pszOpt, LPCTSTR pszData)	{ s_nStubCalls++; s_pszStubOpt = pszOpt; return true; }
}

TEST_CLASS(GameActionUapTableTests)
{
public:
	TEST_METHOD(TableHoldsTheImagesNamesInOrder)
	{
		static const char* setName[] = { "life", "mana", "money", "e_money", "exp", "pk", "profession", "level", "force", "speed",
			"dexterity", "health", "soul", "rank", "rankshow", "iterator", "crime", "gamecard", "gamecard2", "xp", "metempsychosis",
			"nobility_rank", "mercenary_rank", "mercenary_exp", "exploit", "maxlifepercent", "maxlifevalue", "tutor_exp", "tutor_level",
			"syn_proffer", "maxeudemon", "eudemon_boord_size", "medal_select", "totalbattlelev", "extrabattlelev", "cheat_time",
			"bonuspoint", "leavefamilytimes", "wallow_state", "accu_wallow_time", "age_type", "token_emoney", "wood", "stone", "coach",
			"prompt_ver", "castle_num", "castle_lev", "nob_rank_donate", "batch_hatch_size", "storage_money", "shadiness_money",
			"shadiness_emoney", "business", "exp_percent", "type", "punish_status" };
		static_assert(sizeof(setName) / sizeof(setName[0]) == CGameActionUserAttribProc::MAX_ATTRPROC, "");

		CGameActionUserAttribProc obj;
		Assert::IsTrue(obj.Create());
		for(int i = 0; i < CGameActionUserAttribProc::MAX_ATTRPROC; i++)
		{
			Assert::AreEqual(setName[i], CGameActionUserAttribProc::s_setAttrProc[i].szName);
			Assert::IsNotNull((void*)CGameActionUserAttribProc::s_setAttrProc[i].pFunc);
		}
		Assert::AreEqual(57, (int)obj.m_setProc.size());
	}
	TEST_METHOD(InitLowercasesTheTableInPlace)
	{
		CGameActionUserAttribProc obj;
		obj.Create();
		Assert::AreEqual("leavefamilytimes", CGameActionUserAttribProc::s_setAttrProc[37].szName);
		Assert::IsTrue(obj.m_setProc.find("leavefamilytimes") != obj.m_setProc.end());
		Assert::IsTrue(obj.m_setProc.find("LeaveFamilyTimes") == obj.m_setProc.end());
	}
	TEST_METHOD(LookupIsCaseInsensitive)
	{
		CGameActionUserAttribProc obj;
		obj.Create();
		obj.m_setProc["life"] = StubHandler;
		s_nStubCalls = 0;
		CUser* pUser = (CUser*)&obj;
		Assert::IsTrue(obj.Process(NULL, pUser, "LiFe", "+=", "5"));
		Assert::AreEqual(1, s_nStubCalls);
		Assert::AreEqual("+=", s_pszStubOpt);
		Assert::IsTrue(obj.Process(NULL, pUser, "LIFE", "==", "5"));
		Assert::AreEqual(2, s_nStubCalls);
	}
	TEST_METHOD(ProcessChecksUserAndAttr)
	{
		CGameActionUserAttribProc obj;
		obj.Create();
		obj.m_setProc["life"] = StubHandler;
		s_nStubCalls = 0;
		Assert::IsFalse(obj.Process(NULL, NULL, "life", "+=", "5"));
		Assert::IsFalse(obj.Process(NULL, (CUser*)&obj, NULL, "+=", "5"));
		Assert::AreEqual(0, s_nStubCalls);
	}
};
