#include "TeamSearch.h"
#include <algorithm>

#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

bool CompareTeamSearchTeam(const TeamSearchTeamInfo* pInfo1, const TeamSearchTeamInfo* pInfo2)
{
	if (pInfo1->bData24 && !pInfo2->bData24)
		return true;
	if (!pInfo1->bData24 && pInfo2->bData24)
		return false;

	if (pInfo1->nLevel > pInfo2->nLevel)
		return true;
	if (pInfo1->nLevel < pInfo2->nLevel)
		return false;

	if (pInfo1->nData18 > pInfo2->nData18)
		return true;
	if (pInfo1->nData18 < pInfo2->nData18)
		return false;

	if (pInfo1->nData20 > pInfo2->nData20)
		return true;
	return false;
}

void CTeamSearch::UpdateTeam(TeamSearchTeamInfo* pInfo)
{
	if (!pInfo)
		return;

	TeamSearchTeamInfo* pTeam = this->FindTeam(pInfo->idLeader);
	if (pTeam)
	{
		pTeam->nLevel	= pInfo->nLevel;
		pTeam->nData18	= pInfo->nData18;
		pTeam->nData1C	= pInfo->nData1C;
		pTeam->nData20	= pInfo->nData20;
		pTeam->strName	= pInfo->strName;
		pTeam->bData24	= pInfo->bData24;
	}
	else
	{
		this->AddTeam(pInfo);
		this->SortTeam();
	}
	::PostCmd(CMD_NORMAL + 456, 1);
}

void CTeamSearch::AddTeam(TeamSearchTeamInfo* pInfo)
{
	if (!pInfo)
		return;
	m_setTeam.push_back(pInfo);
}

TeamSearchTeamInfo* CTeamSearch::FindTeam(OBJID idLeader)
{
	DEQUE_TEAMSEARCH_TEAM::iterator it;
	for (it = m_setTeam.begin(); it != m_setTeam.end(); it++)
	{
		TeamSearchTeamInfo* pInfo = *it;
		if (pInfo && pInfo->idLeader == idLeader)
			return pInfo;
	}
	return NULL;
}

TeamSearchTeamInfo* CTeamSearch::GetTeamByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= this->GetTeamAmount())
		return NULL;
	return m_setTeam[nIndex];
}

bool CTeamSearch::DelTeam(OBJID idLeader)
{
	DEQUE_TEAMSEARCH_TEAM::iterator it;
	for (it = m_setTeam.begin(); it != m_setTeam.end(); it++)
	{
		TeamSearchTeamInfo* pInfo = *it;
		if (pInfo && pInfo->idLeader == idLeader)
		{
			SAFE_DELETE(*it);
			m_setTeam.erase(it);
			::PostCmd(CMD_NORMAL + 456, 1);
			return true;
		}
	}
	return false;
}

void CTeamSearch::ClearTeam()
{
	DEQUE_TEAMSEARCH_TEAM::iterator it;
	for (it = m_setTeam.begin(); it != m_setTeam.end(); it++)
		SAFE_DELETE(*it);
	m_setTeam.clear();
}

void CTeamSearch::SortTeam()
{
	std::sort(m_setTeam.begin(), m_setTeam.end(), CompareTeamSearchTeam);
}

int CTeamSearch::GetTeamAmount()
{
	return m_setTeam.size();
}

void CTeamSearch::AddPlayer(TeamSearchPlayerInfo* pInfo)
{
	if (!pInfo)
		return;
	m_setPlayer.push_back(pInfo);
}

TeamSearchPlayerInfo* CTeamSearch::FindPlayer(OBJID idPlayer)
{
	DEQUE_TEAMSEARCH_PLAYER::iterator it;
	for (it = m_setPlayer.begin(); it != m_setPlayer.end(); it++)
	{
		TeamSearchPlayerInfo* pInfo = *it;
		if (pInfo && pInfo->idPlayer == idPlayer)
			return pInfo;
	}
	return NULL;
}

DWORD CTeamSearch::Reserved2(DWORD dwData)
{
	return 0;
}

DWORD CTeamSearch::Reserved11(DWORD dwData)
{
	return 0;
}

bool CTeamSearch::DelPlayer(OBJID idPlayer)
{
	DEQUE_TEAMSEARCH_PLAYER::iterator it;
	for (it = m_setPlayer.begin(); it != m_setPlayer.end(); it++)
	{
		TeamSearchPlayerInfo* pInfo = *it;
		if (pInfo && pInfo->idPlayer == idPlayer)
		{
			SAFE_DELETE(*it);
			m_setPlayer.erase(it);
			::PostCmd(CMD_NORMAL + 457, 1);
			return true;
		}
	}
	return false;
}

void CTeamSearch::ClearPlayer()
{
	DEQUE_TEAMSEARCH_PLAYER::iterator it;
	for (it = m_setPlayer.begin(); it != m_setPlayer.end(); it++)
		SAFE_DELETE(*it);
	m_setPlayer.clear();
}

int CTeamSearch::GetPlayerAmount()
{
	return m_setPlayer.size();
}

TeamSearchPlayerInfo* CTeamSearch::GetPlayerByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= this->GetPlayerAmount())
		return NULL;
	return m_setPlayer[nIndex];
}

CTeamSearch::CTeamSearch()
{
	m_strApplicant	= "";
	m_strInviter	= "";
}

CTeamSearch::~CTeamSearch()
{
	this->ClearTeam();
	this->ClearPlayer();
}

ITeamSearch* CTeamSearch::GetInstance()
{
	static CTeamSearch s_objTeamSearch;
	return &s_objTeamSearch;
}

ITeamSearch* TeamSearchQuery()
{
	return CTeamSearch::GetInstance();
}

void CTeamSearch::ClearMember()
{
	DEQUE_TEAMSEARCH_MEMBER::iterator it;
	for (it = m_setMember.begin(); it != m_setMember.end(); it++)
		SAFE_DELETE(*it);
	m_setMember.clear();
}

void CTeamSearch::AddMember(TeamSearchMemberInfo* pInfo)
{
	if (!pInfo)
		return;
	m_setMember.push_back(pInfo);
}

TeamSearchMemberInfo* CTeamSearch::GetMemberByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= this->GetMemberAmount())
		return NULL;
	return m_setMember[nIndex];
}

int CTeamSearch::GetMemberAmount()
{
	return m_setMember.size();
}

const char* CTeamSearch::GetApplicantName()
{
	return m_strApplicant.c_str();
}

const char* CTeamSearch::GetInviterName()
{
	return m_strInviter.c_str();
}

void CTeamSearch::SetApplicantName(const char* pszName)
{
	m_strApplicant = pszName;
}

void CTeamSearch::SetInviterName(const char* pszName)
{
	m_strInviter = pszName;
}
