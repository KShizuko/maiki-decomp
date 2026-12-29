#include "DefShare.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include <stdio.h>

CDefShare* DefShareQuery()
{
	return CDefShare::GetInstance();
}

CDefShare* CDefShare::GetInstance()
{
	static CDefShare s_objDefShare;
	return &s_objDefShare;
}

CDefShare::CDefShare()
	: m_nDefShare(-1), m_nMDefShare(-1), m_idDefMember(0), m_idMDefMember(0), m_bActive(0)
{
}

CDefShare::~CDefShare()
{
}

BOOL CDefShare::IsActive()
{
	return m_bActive;
}

void CDefShare::Activate()
{
	m_bActive = TRUE;
}

void CDefShare::Reset()
{
	if (m_bActive)
	{
		if (m_nDefShare)
			g_objHero.m_objEffect.Add("defencedown", 0, 0, 0, 0);
		if (m_nMDefShare)
			g_objHero.m_objEffect.Add("mdefencedown", 0, 0, 0, 0);
	}

	m_bActive		=0;
	m_nDefShare		=-1;
	m_nMDefShare	=-1;
	m_idDefMember	=-1;
	m_idMDefMember	=-1;
}

int CDefShare::GetMDefShare()
{
	return m_nMDefShare > 0 ? m_nMDefShare : 0;
}

int CDefShare::GetDefShare()
{
	return m_nDefShare > 0 ? m_nDefShare : 0;
}

OBJID CDefShare::GetMDefMemberID()
{
	return m_idMDefMember > 0 ? m_idMDefMember : 0;
}

OBJID CDefShare::GetDefMemberID()
{
	return m_idDefMember > 0 ? m_idDefMember : 0;
}

const char* CDefShare::GetDefMemberName()
{
	return m_strDefMemberName.c_str();
}

const char* CDefShare::GetMDefMemberName()
{
	return m_strMDefMemberName.c_str();
}

void CDefShare::SetShare(OBJID idDefMember, int nDefShare, OBJID idMDefMember, int nMDefShare)
{
	int nMsg = 0;
	if (idDefMember == 0)
	{
		if (m_nDefShare != 0)
		{
			g_objHero.m_objEffect.Add("defshare", 0, 0, 0, 0);
			this->ShowTeamEffect("defshareget");
			nMsg			=1;
			m_nDefShare		=0;
			m_idDefMember	=0;
		}
	}
	else if (nDefShare > m_nDefShare)
	{
		nMsg			=3;
		m_nDefShare		=nDefShare;
		m_idDefMember	=idDefMember;
		this->ShowEffect("defenceup", idDefMember, "defshare");
	}
	else if (nDefShare < m_nDefShare)
	{
		nMsg			=3;
		m_nDefShare		=nDefShare;
		m_idDefMember	=idDefMember;
		this->ShowEffect("defencedown", idDefMember, "defshare");
	}
	this->ShowMsg(nMsg);

	nMsg = 0;
	if (idMDefMember == 0)
	{
		if (m_nMDefShare != 0)
		{
			g_objHero.m_objEffect.Add("mdefshare", 0, 0, 0, 0);
			this->ShowTeamEffect("mdefshareget");
			nMsg			=2;
			m_nMDefShare	=0;
			m_idMDefMember	=0;
		}
	}
	else if (nMDefShare > m_nMDefShare)
	{
		nMsg			=4;
		m_nMDefShare	=nMDefShare;
		m_idMDefMember	=idMDefMember;
		this->ShowEffect("mdefenceup", idMDefMember, "mdefshare");
	}
	else if (nMDefShare < m_nMDefShare)
	{
		nMsg			=4;
		m_nMDefShare	=nMDefShare;
		m_idMDefMember	=idMDefMember;
		this->ShowEffect("mdefencedown", idMDefMember, "mdefshare");
	}
	this->ShowMsg(nMsg);
}

void CDefShare::ShowTeamEffect(const char* pszEffect)
{
	int nAmount = g_objHero.GetTeamMemberAmount();
	for (int i = 0; i < nAmount; i++)
	{
		TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(i);
		if (pInfo && pInfo->bActive)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id, false);
			if (pPlayer)
				pPlayer->m_objEffect.Add(pszEffect, 0, 0, 0, 0);
		}
	}
}

void CDefShare::ShowMsg(int nMsg)
{
	if (nMsg == 0)
		return;

	if (nMsg == 1)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142419));
	}
	else if (nMsg == 2)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142420));
	}
	else if (nMsg == 3)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_idDefMember, false);
		if (!pPlayer)
			return;
		m_strDefMemberName = pPlayer->GetName();
		char szMsg[255] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(142421), pPlayer->GetName());
		g_objGameMsg.AddMsg(szMsg);
	}
	else if (nMsg == 4)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer((OBJID)m_idMDefMember, false);
		if (!pPlayer)
			return;
		m_strMDefMemberName = pPlayer->GetName();
		char szMsg[255] = "";
		sprintf(szMsg, GameDataSetQuery()->GetStr(142422), pPlayer->GetName());
		g_objGameMsg.AddMsg(szMsg);
	}
}

void CDefShare::ShowEffect(const char* pszHeroEffect, OBJID idMember, const char* pszMemberEffect)
{
	g_objHero.m_objEffect.Add(pszHeroEffect, 0, 0, 0, 0);
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idMember, false);
	if (pPlayer)
		pPlayer->m_objEffect.Add(pszMemberEffect, 0, 0, 0, 0);
}
