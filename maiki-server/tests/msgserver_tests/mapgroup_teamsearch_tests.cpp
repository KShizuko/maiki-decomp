#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "TeamSearch.h"

static_assert(sizeof(void*) == 4, "");

struct CTeamSearchLayout : CTeamSearch { using CTeamSearch::m_pOwner; using CTeamSearch::m_vecTeam; using CTeamSearch::m_vecMember; };
#define REL(c, a, b)	((int)offsetof(c, a) - (int)offsetof(c, b))

static_assert(offsetof(TEAMSEARCH_INFO, idLeader) == 0x00 && offsetof(TEAMSEARCH_INFO, dwLev) == 0x04 && offsetof(TEAMSEARCH_INFO, nAmount) == 0x08
		&& offsetof(TEAMSEARCH_INFO, nSameMapAmount) == 0x0C && offsetof(TEAMSEARCH_INFO, bAddExp) == 0x10 && offsetof(TEAMSEARCH_INFO, szName) == 0x11
		&& sizeof(((TEAMSEARCH_INFO*)0)->szName) == 0x10 && sizeof(TEAMSEARCH_INFO) == 0x24, "");
static_assert(offsetof(CTeamSearchLayout, m_pOwner) == 0x04 && offsetof(CTeamSearchLayout, m_vecTeam) == 0x08
		&& REL(CTeamSearchLayout, m_vecMember, m_vecTeam) == (int)sizeof(std::vector<TEAMSEARCH_INFO>)
		&& sizeof(CTeamSearch) == 0x08 + sizeof(std::vector<TEAMSEARCH_INFO>) + sizeof(std::vector<CUser*>), "");
