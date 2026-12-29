#include "SchoolMember.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include <new>

CSchoolMember::CSchoolMember()
{
	m_idMember = ID_NONE;
	strcpy(m_szName, "");
	m_dwRelation = 0;
	m_ucNobilityRank = 0;
	m_dwData40 = 0;
	m_ucData48 = 0;
	m_usData3C = 0;
	m_ucData49 = 0;
	m_ucData4A = 0;
	m_dwData4C = 0;
	m_dwData50 = 0;
	m_fData5C = 0;
	m_dwData60 = 0;
	m_fData64 = 0;
	m_dwData68 = 0;
	m_dwData44 = 1;
}

CSchoolMember::~CSchoolMember()
{
}

CSchoolMember* CSchoolMember::CreateNew(OBJID id,UCHAR ucStatus,char* pszName,UCHAR ucRelation,char* pszMate,UCHAR ucLevel,UCHAR ucProfession,USHORT usPkValue,UCHAR ucNobilityRank,DWORD dwSynID_Rank,DWORD dwData,UCHAR ucData48,
										USHORT usData3C,UCHAR ucData49,UCHAR ucData4A,DWORD dwData54,USHORT usData58)
{
	CSchoolMember* pSchoolMember = new (std::nothrow) CSchoolMember;

	pSchoolMember->SetID(id);
	pSchoolMember->SetStatus(ucStatus);
	pSchoolMember->SetName(pszName);
	pSchoolMember->SetMate(pszMate);
	pSchoolMember->SetLevel(ucLevel);
	pSchoolMember->SetNobilityRank(ucNobilityRank);
	pSchoolMember->SetProfession(ucProfession);
	pSchoolMember->SetPk(usPkValue);
	pSchoolMember->SetSynRank(dwSynID_Rank);
	pSchoolMember->SetData(dwData);
	pSchoolMember->SetData48(ucData48);
	pSchoolMember->SetData3C(usData3C);
	pSchoolMember->SetData49(ucData49);
	pSchoolMember->SetData4A(ucData4A);
	pSchoolMember->SetData54(dwData54);
	pSchoolMember->SetData58(usData58);
	pSchoolMember->SetRelation(ucRelation);
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id, false);
	if (pPlayer)
		pPlayer->AddDataDC(pSchoolMember->GetRelation());
	return pSchoolMember;
}

char* CSchoolMember::GetProfession()
{
	return g_objHero.GetProfessionalName(m_ucProfession);
}

UCHAR CSchoolMember::GetNobilityRank()
{
	return m_ucNobilityRank;
}

char* CSchoolMember::GetSynName()
{
	OBJID idSyndicate = m_dwSynID_Rank;
	return g_objPlayerSet.GetSyndicateName(idSyndicate);
}

char* CSchoolMember::GetSynRank()
{
	return CPlayer::GetRankName(m_usData3C, m_ucData49);
}

void CSchoolMember::SetData4C(DWORD dwData4C, DWORD dwData50, DWORD dwData68)
{
	m_dwData4C = dwData4C;
	m_dwData50 = dwData50;
	m_dwData68 = dwData68;
}

void CSchoolMember::GetData54Str(std::string& str)
{
	char szText[256] = "";
	int nData = (int)m_dwData54;
	sprintf(szText, (char*)GameDataSetQuery()->GetStr(161211), nData/10000, nData%10000/100, nData%100);
	str = szText;
}

void CSchoolMember::SetData5C(float fData5C, DWORD dwData60, float fData64)
{
	m_fData5C = fData5C;
	m_dwData60 = dwData60;
	m_fData64 = fData64;
}
