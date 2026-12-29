#include "Enemy.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include <new>

CEnemy::CEnemy()
{
	m_idEnemy	=	ID_NONE;
	memset(m_szName, 0, sizeof(m_szName));
	memset(m_szMate, 0, sizeof(m_szMate));
	m_bFlagOnline	=	false;
	m_dwExtra = 0;
	m_ucData54 = 0;
}

CEnemy::~CEnemy()
{

}

CEnemy* CEnemy::CreateNew(OBJID id, char* pszName, DWORD dwLookFace,BOOL m_bFlagOnline)
{
	CEnemy* pEnemy = new (std::nothrow) CEnemy;
	assert(pEnemy);

	pEnemy->SetID(id);
	if(pszName)
		pEnemy->SetName(pszName);
	if(m_bFlagOnline)
		pEnemy->Online();
	else
		pEnemy->Offline();
	pEnemy->SetLook(dwLookFace%1000);
	pEnemy->SetFace((dwLookFace/10000)%1000);
	pEnemy->SetRace((dwLookFace%1000+1)/2);

	return pEnemy;
}
DWORD	CEnemy::GetProfessional()
{
	return m_dwProfessional;
}
char* CEnemy::GetProfessionalName()
{
	return g_objHero.GetProfessionalName(this->GetProfessional());
}
char* CEnemy::GetSyndicateName()
{
	return g_objPlayerSet.GetSyndicateName(m_IDSyndicate);
}
char* CEnemy::GetRankName()
{
	return CPlayer::GetRankName(m_usRank, m_ucData54);
}
