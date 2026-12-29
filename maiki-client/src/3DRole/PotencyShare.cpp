#include "PotencyShare.h"
#include "Hero.h"
#include "3DGameMap.h"
#include <string.h>

CPotencyShare* PotencyShareQuery()
{
	return CPotencyShare::GetInstance();
}

CPotencyShare* CPotencyShare::GetInstance()
{
	static CPotencyShare s_objPotencyShare;
	return &s_objPotencyShare;
}

CPotencyShare::CPotencyShare()
	: m_idMember(0), m_dwPotency(0)
{
	memset(m_szMemberName, 0, sizeof(m_szMemberName));
}

CPotencyShare::~CPotencyShare()
{
}

BOOL CPotencyShare::IsFamilyLinked()
{
	PlayerDataDD8* pRecordDD8 = g_objHero.GetDataDD8();
	if (pRecordDD8 && pRecordDD8->idLink)
		return TRUE;
	return FALSE;
}

BOOL CPotencyShare::IsSharing()
{
	if (g_objGameMap.IsMapTypeFlag10000000())
		return FALSE;

	if (g_objHero.IsDead() || g_objHero.IsGhost())
	{
		this->Reset();
		return FALSE;
	}

	if (m_idMember != 0 && m_dwPotency > 0)
		return TRUE;
	return FALSE;
}

OBJID CPotencyShare::GetMemberID()
{
	return m_idMember;
}

DWORD CPotencyShare::GetPotency()
{
	if (g_objGameMap.IsMapTypeFlag10000000())
		return 0;
	return m_dwPotency;
}

char* CPotencyShare::GetMemberName()
{
	return m_szMemberName;
}

void CPotencyShare::SetShare(OBJID idMember, DWORD dwPotency)
{
	this->Reset();

	if (idMember == 0)
		return;

	TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(idMember);
	if (!pInfo)
		return;

	m_idMember	=idMember;
	m_dwPotency	=dwPotency;
	strcpy(m_szMemberName, pInfo->szName);
}

void CPotencyShare::Reset()
{
	m_idMember	=0;
	m_dwPotency	=0;
	strcpy(m_szMemberName, "");
}
