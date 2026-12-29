#include "ContactPerson.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include <new>

CContactPerson::CContactPerson()
{
}

CContactPerson::~CContactPerson()
{
}

CContactPerson* CContactPerson::CreateNew(OBJID id, char* pszName, UCHAR ucOnline)
{
	CContactPerson* pContact = new (std::nothrow) CContactPerson;

	pContact->SetID(id);
	if (pszName)
		pContact->SetName(pszName);
	pContact->SetOnline(ucOnline);
	return pContact;
}

OBJID CContactPerson::GetID()
{
	return m_idContact;
}

char* CContactPerson::GetName()
{
	return m_szName;
}

UCHAR CContactPerson::GetOnline()
{
	return m_ucOnline;
}

void CContactPerson::SetName(char* pszName)
{
	strcpy(m_szName, pszName);
}

void CContactPerson::SetOnline(UCHAR ucOnline)
{
	m_ucOnline = ucOnline;
}

void CContactPerson::SetID(OBJID id)
{
	m_idContact = id;
}

DWORD CContactPerson::GetProfessional()
{
	return m_dwProfessional;
}

char* CContactPerson::GetProfessionalName()
{
	return g_objHero.GetProfessionalName(this->GetProfessional());
}

char* CContactPerson::GetSyndicateName()
{
	return g_objPlayerSet.GetSyndicateName(m_idSyndicate);
}

char* CContactPerson::GetRankName()
{
	return CPlayer::GetRankName(m_usRank, m_ucData50);
}
