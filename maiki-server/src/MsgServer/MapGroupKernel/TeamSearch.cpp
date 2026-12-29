#include "TeamSearch.h"
#include "MapGroup.h"
#include "User.h"
#include "Team.h"
#include "GameMap.h"
#include "UserManager.h"
#include "MsgName.h"
const int	NAMEACT_SEARCH_TEAM_MEMBER	= 202,	NAMEACT_SEARCH_TEAM	= 203;
const int	MAX_SEARCH_MEMBER	= 30,	SEARCH_TEAM_PER_PAGE	= 20,	SEARCH_MEMBER_PER_PAGE	= 10;
CTeamSearch::CTeamSearch()
{
	m_pOwner	= NULL;
}
CTeamSearch::~CTeamSearch()
{
	this->Clear();
}
bool CTeamSearch::Create(CUser* pUser)
{
	this->Clear();
	CHECKF(pUser);
	m_pOwner	= pUser;
	return true;
}

bool CTeamSearch::SearchTeam(ITeamSet* pTeamSet)
{
	CHECKF(m_pOwner && pTeamSet);
	if(pTeamSet->GetAmount() == 0)
		return false;
	if(m_pOwner->GetTeam())
		return false;
	if(!this->CanSearch(m_pOwner))
		return false;

	int nAmount = pTeamSet->GetAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CTeam* pTeam = pTeamSet->GetObjByIndex(i);
		if(pTeam && this->IsTeamFit(pTeam))
		{
			TEAMSEARCH_INFO info;
			if(this->FillTeamInfo(pTeam, &info))
				this->AddTeam(info);
		}
	}
	return true;
}

bool CTeamSearch::SearchMember()
{
	CHECKF(m_pOwner);
	CTeam* pTeam = m_pOwner->GetTeam();
	if(!pTeam)
		return false;
	if(pTeam->GetLeader() != m_pOwner->GetID())
		return false;
	if(!this->CanSearch(m_pOwner))
		return false;

	CGameMap* pMap = m_pOwner->GetMap();
	CHECKF(pMap);
	for(CGameMap::USER_SET::iterator iter = pMap->m_setUser.begin(); iter != pMap->m_setUser.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->second);
		if(pUser && pUser->IsAlive() && !pUser->GetTeam() && pUser->GetID() != m_pOwner->GetID() && this->CanSearch(pUser))
			this->AddMember(pUser);
	}
	return true;
}

bool CTeamSearch::CanSearch(CUser* pUser)
{
	CHECKF(m_pOwner);
	if(!pUser->IsAlive())
		return false;
	if(pUser->GetTeamStatus() & 4)
		return false;

	CGameMap* pMap = pUser->GetMap();
	CHECKF(pMap);
	if(pMap->GetType() & 0x20000000)
		return false;
	if(pMap->GetID() != m_pOwner->GetMapID())
		return false;
	return !pMap->IsInRegionType(0xA0A0, pUser->GetPosX(), pUser->GetPosY());
}

bool CTeamSearch::IsTeamFit(CTeam* pTeam)
{
	CHECKF(m_pOwner && pTeam);
	if(pTeam->GetMemberAmount() >= _MAX_TEAMAMOUNT)
		return false;

	CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
	CHECKF(pLeader);
	return this->CanSearch(pLeader);
}

bool CTeamSearch::FillTeamInfo(CTeam* pTeam, TEAMSEARCH_INFO* pInfo)
{
	CHECKF(m_pOwner && pTeam);

	CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
	CHECKF(pLeader);
	int nAmount = pTeam->GetMemberAmount();
	int nSameMapAmount = 0;
	for(int i = 0; i < nAmount; i++)
	{
		CUser* pMember = pTeam->GetMember(i);
		if(pMember && pMember->IsAlive() && pMember->GetMapID() == pLeader->GetMapID())
			nSameMapAmount++;
	}
	pInfo->idLeader			= pLeader->GetID();
	pInfo->dwLev			= pLeader->GetLev();
	pInfo->nSameMapAmount	= nSameMapAmount;
	pInfo->nAmount			= nAmount;
	pInfo->bAddExp			= (pLeader->QueryStatus(STATUS_ADD_EXP) != NULL);
	SafeCopy(pInfo->szName, pLeader->GetName(), _MAX_NAMESIZE);
	return true;
}

void CTeamSearch::Clear()
{
	m_vecTeam.clear();
	m_vecMember.clear();
}

void CTeamSearch::AddTeam(const TEAMSEARCH_INFO& info)
{
	CHECK(m_pOwner);
	m_vecTeam.push_back(info);
}

void CTeamSearch::AddMember(CUser* pMember)
{
	CHECK(m_pOwner && pMember);
	if(m_vecMember.size() >= MAX_SEARCH_MEMBER)
	{
		CUser* pLast = m_vecMember[m_vecMember.size() - 1];
		if(pLast)
		{
			int nLastExp	= (pLast->QueryStatus(STATUS_ADD_EXP) != NULL);	int nNewExp		= (pMember->QueryStatus(STATUS_ADD_EXP) != NULL);
			if(!(nNewExp > nLastExp))
			{
				nLastExp	= (pLast->QueryStatus(STATUS_ADD_EXP) != NULL);	nNewExp		= (pMember->QueryStatus(STATUS_ADD_EXP) != NULL);
				if(nNewExp != nLastExp)
					return;
				DWORD dwLastLev	= pLast->GetLev();
				if(pMember->GetLev() <= dwLastLev)
					return;
			}
		}
		m_vecMember.erase(m_vecMember.end() - 1);
	}

	UINT i = 0;
	for(; i < m_vecMember.size(); i++)
	{
		CUser* pUser = m_vecMember[i];
		if(!pUser)
			continue;
		int nUserExp	= (pUser->QueryStatus(STATUS_ADD_EXP) != NULL);	int nNewExp		= (pMember->QueryStatus(STATUS_ADD_EXP) != NULL);
		if(nNewExp > nUserExp)
			break;
		nUserExp	= (pUser->QueryStatus(STATUS_ADD_EXP) != NULL);	nNewExp		= (pMember->QueryStatus(STATUS_ADD_EXP) != NULL);
		if(nNewExp == nUserExp)
		{
			DWORD dwUserLev	= pUser->GetLev();
			if(pMember->GetLev() > dwUserLev)
				break;
		}
	}
	m_vecMember.insert(m_vecMember.begin() + i, pMember);
}

void CTeamSearch::SendTeamList(bool bUpdateMode)
{
	CHECK(m_pOwner);
	if(m_vecTeam.size() == 0)
	{
		m_pOwner->SendSysMsg("No suitable team found.");
		return;
	}

	CMsgName msg;
	char szBuf[1024];
	IF_NOT(msg.CreateHead2(NAMEACT_SEARCH_TEAM, m_vecTeam.size(), (bUpdateMode ? 1:0)))
		return;

	int nCount = 0;
	for(UINT i = 0; i < m_vecTeam.size(); i++)
	{
		if(nCount >= SEARCH_TEAM_PER_PAGE)
		{
			m_pOwner->SendMsg(&msg);
			IF_NOT(msg.CreateHead2(NAMEACT_SEARCH_TEAM, m_vecTeam.size(), (bUpdateMode ? 1:0)))
				break;
			nCount = 0;
		}
		sprintf(szBuf, "%u %s %d %d %d %d %d", m_vecTeam[i].idLeader, m_vecTeam[i].szName, m_vecTeam[i].dwLev, m_vecTeam[i].nAmount,
				_MAX_TEAMAMOUNT, m_vecTeam[i].nSameMapAmount, m_vecTeam[i].bAddExp);
		IF_NOT(msg.AppendStr(szBuf))
			break;
		nCount++;
	}
	m_pOwner->SendMsg(&msg);
}

void CTeamSearch::SendMemberList()
{
	CHECK(m_pOwner);
	if(m_vecMember.size() == 0)
	{
		m_pOwner->SendSysMsg("No suitable player found.");
		return;
	}

	int nSize = m_vecMember.size();
	int nPageAmount = nSize / SEARCH_MEMBER_PER_PAGE + ((nSize % SEARCH_MEMBER_PER_PAGE) != 0 ? 1 : 0);
	int nCurPage = 1;
	CMsgName msg;
	char szBuf[1024];
	IF_NOT(msg.CreateHead2(NAMEACT_SEARCH_TEAM_MEMBER, nPageAmount, nCurPage))
		return;

	int nCount = 0;
	for(UINT i = 0; i < m_vecMember.size(); i++, nCount++)
	{
		if(nCount >= SEARCH_MEMBER_PER_PAGE)
		{
			m_pOwner->SendMsg(&msg);
			nCurPage++;
			IF_NOT(msg.CreateHead2(NAMEACT_SEARCH_TEAM_MEMBER, nPageAmount, nCurPage))
				break;
			nCount = 0;
		}
		CUser* pUser = m_vecMember[i];
		if(pUser)
		{
			sprintf(szBuf, "%u %s %d %d", pUser->GetID(), pUser->GetName(), pUser->GetLev(), (pUser->QueryStatus(STATUS_ADD_EXP) != NULL));
			IF_NOT(msg.AppendStr(szBuf))
				break;
		}
	}
	m_pOwner->SendMsg(&msg);
}
