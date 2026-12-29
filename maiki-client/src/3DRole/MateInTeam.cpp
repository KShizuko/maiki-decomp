#include "MateInTeam.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "GameDataSet.h"
#include <string.h>

CMateInTeam* MateInTeamQuery()
{
	return CMateInTeam::GetInstance();
}

CMateInTeam* CMateInTeam::GetInstance()
{
	static CMateInTeam s_objMateInTeam;
	return &s_objMateInTeam;
}

CMateInTeam::CMateInTeam()
	: m_idMate(0), m_dwData08(0), m_dwTimeSearch(0), m_bMateNear(0), m_bActive(0)
{
}

CMateInTeam::~CMateInTeam()
{
}

void CMateInTeam::CheckMate()
{
	if (strcmp(GameDataSetQuery()->GetStr(100021), g_objHero.GetMate()) != 0)
		m_bActive = TRUE;
}

void CMateInTeam::Reset()
{
	m_idMate		=0;
	m_dwData08		=0;
	m_dwTimeSearch	=0;
	m_bMateNear		=0;
	m_bActive		=0;
}

BOOL CMateInTeam::IsMateInTeam()
{
	return m_idMate > 0;
}

BOOL CMateInTeam::IsMateNear()
{
	if (m_idMate > 0)
		return m_bMateNear;
	return FALSE;
}

BOOL CMateInTeam::DelMember(OBJID idMember)
{
	if (m_idMate == idMember)
	{
		this->Reset();
		return TRUE;
	}
	return FALSE;
}

BOOL CMateInTeam::AddMember(OBJID idMember)
{
	TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(idMember);
	if (strcmp(pInfo->szName, g_objHero.GetMate()) == 0)
	{
		m_bMateNear		=(g_objPlayerSet.GetPlayer(idMember, false) != NULL);
		m_idMate		=idMember;
		m_dwTimeSearch	=::TimeGet();
	}

	this->CheckMate();
	return FALSE;
}

void CMateInTeam::UpdateMate()
{
	if (m_idMate)
	{
		CMyPos posHero;
		g_objHero.GetPos(posHero);
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(m_idMate);
		if (pInfo)
		{
			m_bMateNear = !g_objGameMap.Outof9Block(posHero, pInfo->posCell);
			return;
		}
		this->Reset();
		return;
	}

	DWORD dwTimeNow = ::TimeGet();
	if (dwTimeNow - m_dwTimeSearch < 2000)
		return;
	m_dwTimeSearch = dwTimeNow;

	int nAmount = g_objHero.GetTeamMemberAmount();
	for (int i = 0; i < nAmount; i++)
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(i);
		if (pInfo && strcmp(pInfo->szName, g_objHero.GetMate()) == 0)
		{
			m_bMateNear	=TRUE;
			m_idMate	=pInfo->id;
		}
	}
}

void CMateInTeam::Process()
{
	if (m_bActive && g_objHero.GetTeamMemberAmount() > 0)
		this->UpdateMate();
}

void CMateInTeam::SetMate(const char* pszMate)
{
	int nAmount = g_objHero.GetTeamMemberAmount();
	for (int i = 0; i < nAmount; i++)
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(i);
		if (pInfo && strcmp(pInfo->szName, pszMate) == 0)
		{
			m_bMateNear		=(g_objPlayerSet.GetPlayer(pInfo->id, false) != NULL);
			m_idMate		=pInfo->id;
			m_dwTimeSearch	=::TimeGet();
			m_bActive		=TRUE;
		}
	}
}
