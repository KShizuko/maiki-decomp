#include "CharmRank.h"
#include <vector>
#include <algorithm>

CCharmRank::CCharmRank()
{
	m_ucRedRoseHistory		= 0;
	m_ucRedRoseToday		= 0;
	m_ucWhiteRoseHistory	= 0;
	m_ucWhiteRoseToday		= 0;
}

CCharmRank* CCharmRank::CreateNew()
{
	return new (std::nothrow) CCharmRank;
}

CCharmRank* CreateCharmRank()
{
	return CCharmRank::CreateNew();
}

void CCharmRank::Clear()
{
	m_ucRedRoseHistory		= 0;
	m_ucRedRoseToday		= 0;
	m_ucWhiteRoseHistory	= 0;
	m_ucWhiteRoseToday		= 0;
}

void CCharmRank::SetRedRose(UCHAR ucHistory, UCHAR ucToday)
{
	m_ucRedRoseHistory	= ucHistory;
	m_ucRedRoseToday	= ucToday;
}

void CCharmRank::SetWhiteRose(UCHAR ucHistory, UCHAR ucToday)
{
	m_ucWhiteRoseHistory	= ucHistory;
	m_ucWhiteRoseToday		= ucToday;
}

void CCharmRank::GetRank(int* pRedHistory, int* pRedToday, int* pWhiteHistory, int* pWhiteToday)
{
	*pRedHistory	= m_ucRedRoseHistory;
	*pRedToday		= m_ucRedRoseToday;
	*pWhiteHistory	= m_ucWhiteRoseHistory;
	*pWhiteToday	= m_ucWhiteRoseToday;
}

BOOL CompareCharmRank(const CharmRankInfo& info1, const CharmRankInfo& info2)
{
	if (info1.ucPlace < info2.ucPlace)
		return TRUE;
	if (info1.ucPlace == info2.ucPlace)
		return info1.ucPriority < info2.ucPriority;
	return FALSE;
}

int CCharmRank::GetDynaRank()
{
	CharmRankInfo info[4];
	info[0].ucPlace		= m_ucRedRoseHistory;
	info[0].nDynaRank	= 101000 + m_ucRedRoseHistory;
	info[0].ucPriority	= 1;
	info[1].ucPlace		= m_ucRedRoseToday;
	info[1].nDynaRank	= 201000 + m_ucRedRoseToday;
	info[1].ucPriority	= 3;
	info[2].ucPlace		= m_ucWhiteRoseHistory;
	info[2].nDynaRank	= 102000 + m_ucWhiteRoseHistory;
	info[2].ucPriority	= 2;
	info[3].ucPlace		= m_ucWhiteRoseToday;
	info[3].nDynaRank	= 202000 + m_ucWhiteRoseToday;
	info[3].ucPriority	= 4;

	std::vector<CharmRankInfo> setInfo;
	for (int i = 0; i < 4; i++)
	{
		if (info[i].ucPlace > 0)
			setInfo.push_back(info[i]);
	}

	int nAmount = setInfo.size();
	if (nAmount == 0)
		return 0;

	if (nAmount > 1)
		std::sort(setInfo.begin(), setInfo.end(), CompareCharmRank);

	return setInfo[0].nDynaRank;
}

bool CCharmRank::IsInRank()
{
	if (m_ucRedRoseHistory > 0 || m_ucRedRoseToday > 0 || m_ucWhiteRoseHistory > 0 || m_ucWhiteRoseToday > 0)
		return true;
	return false;
}
