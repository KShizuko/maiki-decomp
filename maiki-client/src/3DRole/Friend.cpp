#include "Friend.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include <new>

CFriend::CFriend()
{
	m_idFriend	=	ID_NONE;
	memset(m_szName, 0, sizeof(m_szName));
	m_bFlagOnline	=	false;
	m_bFlagNewMsg = false;
	memset(m_szMate, 0, sizeof(m_szMate));
	m_dwData68 = 0;
	m_dwExtra = 0;
	m_ucData60 = 0;
	m_nData08 = 0;
	m_dwData6C = 0;
}

CFriend::~CFriend()
{

}
DWORD	CFriend::GetProfessional()
{
	return m_dwProfessional;
}
CFriend* CFriend::CreateNew(OBJID id, char* pszName, DWORD dwLookFace, BOOL m_bFlagOnline)
{
	CFriend* pFriend = new (std::nothrow) CFriend;
	assert(pFriend);

	pFriend->SetID(id);
	if(pszName)
		pFriend->SetName(pszName);
	if(m_bFlagOnline)
		pFriend->Online();
	else
		pFriend->Offline();
	pFriend->SetLook(dwLookFace%1000);
	pFriend->SetFace((dwLookFace/10000)%1000);
	pFriend->SetRace((dwLookFace%1000+1)/2);
	return pFriend;
}
char* CFriend::GetProfessionalName()
{
	return g_objHero.GetProfessionalName(this->GetProfessional());
}
char* CFriend::GetSyndicateName()
{
	return g_objPlayerSet.GetSyndicateName(m_IDSyndicate);
}
char* CFriend::GetRankName()
{
	return CPlayer::GetRankName(m_usRank, m_ucData60);
}
DWORD	CFriend::GetRace()
{
	return m_dwRace;
}
DWORD	CFriend::GetLook()
{
	return m_dwLook;
}
