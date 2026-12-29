#include "SynPrompt.h"
#include "AllMsg.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"

CSynPrompt::CSynPrompt()
{
	this->Reset();
}

CSynPrompt::~CSynPrompt()
{
	this->Reset();
}

CSynPrompt* CSynPrompt::GetInstance()
{
	static CSynPrompt s_objSynPrompt;
	return &s_objSynPrompt;
}

CSynPrompt* SynPromptQuery()
{
	return CSynPrompt::GetInstance();
}

void CSynPrompt::PushPrompt(int nKind, int nData)
{
	SynPromptKind info;
	info.nKind	=nKind;
	info.nData	=nData;
	m_setPrompt.push_back(info);
}

void CSynPrompt::Refresh()
{
	m_setPrompt.clear();

	if (this->GetData04() < 1
			&& (USHORT)g_objHero.GetSyndicateRank() >= 600)
		this->PushPrompt(0, 0);

	if (this->GetData04() >= 1 && this->GetData04() < 8
			&& (USHORT)g_objHero.GetSyndicateRank() >= 600)
		this->PushPrompt(7, 0);

	if (this->GetData6C() == 1)
		this->PushPrompt(5, 0);

	if (this->GetData6C() == 2
			&& (USHORT)g_objHero.GetSyndicateRank() >= 920)
		this->PushPrompt(6, 0);

	for (DWORD i = 0; i < m_setInfo.size(); i++)
	{
		SynPromptInfo* pInfo = &m_setInfo[i];
		if (!pInfo)
			continue;

		CItem* pItem = g_objHero.GetItem(pInfo->idItem, true);
		if (!pItem)
			continue;
		if (!g_objHero.GetSydicateID())
			continue;
		BOOL bItemTest = pItem->IsType9899();
		if (bItemTest)
			continue;

		if (pInfo->ucData0C == 0)
		{
			if ((USHORT)g_objHero.GetSyndicateRank() < 900)
				continue;
			if (pInfo->nData08 <= 0 || pInfo->nData08 > 100)
				continue;
			this->PushPrompt(3, i);
		}
		else if (pInfo->ucData0D != 0)
		{
			pItem->SetData05(1);
			::PostCmd(CMD_FLASHITEM, 1);
		}
	}

	int nIndex = 0;
	if (this->MakeRankInfo(&nIndex))
		this->PushPrompt(1, nIndex);

	for (DWORD j = 0; j < m_setStarInfo.size(); j++)
	{
		SynPromptStarInfo* pInfo = &m_setStarInfo[j];
		if (!pInfo)
			continue;

		if (pInfo->nRank > 0 && pInfo->nRank <= 10)
		{
			this->PushPrompt(4, j);
		}
		else
		{
			char szMsg[256]	="";
			const char* pszSynName = CPlayer::GetRankName(9999, g_objHero.GetDataEBC());
			sprintf(szMsg, GameDataSetQuery()->GetStr(160689),
					pInfo->strOwner.c_str(), pInfo->strName.c_str(), pInfo->strList.c_str(), pInfo->nRank, pszSynName);
			g_objGameMsg.AddMsg(szMsg);
		}
	}

	this->PostPrompt();
}

void CSynPrompt::AddInfo(const SynPromptInfo* pInfo)
{
	if (!pInfo)
		return;

	for (DWORD i = 0; i < m_setInfo.size(); i++)
	{
		if (pInfo->idItem == m_setInfo[i].idItem)
			return;
	}

	m_setInfo.push_back(*pInfo);
	int nIndex = m_setInfo.size() - 1;

	CItem* pItem = g_objHero.GetItem(pInfo->idItem, true);
	if (!pItem)
		return;
	if (!g_objHero.GetSydicateID())
		return;
	BOOL bItemTest = pItem->IsType9899();
	if (bItemTest)
		return;

	if (pInfo->ucData0C == 0)
	{
		if ((USHORT)g_objHero.GetSyndicateRank() >= 920
				&& pInfo->nData08 > 0 && pInfo->nData08 <= 100)
			this->PushPrompt(3, nIndex);
	}
	else if (pInfo->ucData0D != 0)
	{
		pItem->SetData05(1);
		::PostCmd(CMD_FLASHITEM, 1);
	}
	::PostCmd(CMD_NORMAL + 831, 0);
}

void CSynPrompt::Reset()
{
	m_nData04	=0;
	m_bReady	=false;
	m_nData6C	=0;
	m_setInfo0C.clear();
	m_setStarInfo.clear();
	m_setPrompt.clear();
	m_setInfo.clear();
	m_setRankInfo.clear();
	m_setInfo0C.clear();
}

void CSynPrompt::SetReady(bool bReady)
{
	m_bReady	=bReady;
}

bool CSynPrompt::IsReady()
{
	return m_bReady;
}

void CSynPrompt::PostPrompt()
{
	if (m_setPrompt.size() == 0)
		return;

	SynPromptKind info = m_setPrompt.front();
	::PostMessage465(info.nKind, info.nData);
	m_setPrompt.pop_front();
}

bool CSynPrompt::IsPromptEmpty()
{
	return m_setPrompt.size() == 0;
}

void CSynPrompt::ClearPrompt()
{
	m_setPrompt.clear();
}

void CSynPrompt::ClearInfo0C()
{
	m_setInfo0C.clear();
}

int CSynPrompt::GetInfo0CAmount()
{
	return m_setInfo0C.size();
}

void CSynPrompt::AddInfo0C(const SynPromptInfo0C& info)
{
	m_setInfo0C.push_back(info);
}

SynPromptInfo0C* CSynPrompt::GetInfo0C(int nIndex)
{
	if (nIndex < 0 || m_setInfo0C.empty() || (DWORD)nIndex >= m_setInfo0C.size())
		return NULL;
	return &m_setInfo0C[nIndex];
}

bool CSynPrompt::HasKey(USHORT usKey, int nList)
{
	if (nList == 0)
	{
		for (DWORD i = 0; i < m_setInfo0C.size(); i++)
		{
			if (usKey == m_setInfo0C[i].usKey)
				return true;
		}
		return false;
	}
	else if (nList == 1)
	{
		for (DWORD i = 0; i < m_setInfo1C.size(); i++)
		{
			if (usKey == m_setInfo1C[i].usKey)
				return true;
		}
	}
	return false;
}

void CSynPrompt::SendName0C(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;

	m_setInfo0C.clear();
	CMsgName msg;
	if (msg.Create(118, pszName, 0))
		msg.Send();
}

bool CSynPrompt::HasInfo0C()
{
	return m_setInfo0C.size() != 0;
}

void CSynPrompt::SendName1C(const char* pszName)
{
	if (!pszName || strlen(pszName) == 0)
		return;

	m_setInfo1C.clear();
	CMsgName msg;
	if (msg.Create(118, pszName, 0))
		msg.Send();
}

void CSynPrompt::AddInfo1C(const SynPromptInfo0C& info)
{
	m_setInfo1C.push_back(info);
}

int CSynPrompt::GetData04()
{
	return m_nData04;
}

void CSynPrompt::SetData04(int nData)
{
	m_nData04	=nData;
}

void CSynPrompt::SetData09(bool bData)
{
	m_bData09	=bData;
}

bool CSynPrompt::GetData09()
{
	return m_bData09;
}

void CSynPrompt::ClearStarInfo()
{
	m_setStarInfo.clear();
}

int CSynPrompt::GetStarInfoAmount()
{
	return m_setStarInfo.size();
}

void CSynPrompt::AddStarInfo(const SynPromptStarInfo& info)
{
	m_setStarInfo.push_back(info);
}

void CSynPrompt::CheckStarInfo(const SynPromptStarInfo* pInfo)
{
	if (pInfo->nRank > 0 && pInfo->nRank <= 10)
	{
		m_setStarInfo.push_back(*pInfo);
		this->PushPrompt(4, m_setStarInfo.size() - 1);
		::PostCmd(CMD_NORMAL + 831, 0);
		return;
	}

	char szMsg[256]	="";
	const char* pszSynName = CPlayer::GetRankName(9999, g_objHero.GetDataEBC());
	sprintf(szMsg, GameDataSetQuery()->GetStr(160689),
			pInfo->strOwner.c_str(), pInfo->strName.c_str(), pInfo->strList.c_str(), pInfo->nRank, pszSynName);
	g_objGameMsg.AddMsg(szMsg);
}

SynPromptStarInfo* CSynPrompt::GetStarInfo(int nIndex)
{
	if (nIndex < 0 || m_setStarInfo.empty() || (DWORD)nIndex >= m_setStarInfo.size())
		return NULL;
	return &m_setStarInfo[nIndex];
}

void CSynPrompt::SetData6C(int nData)
{
	m_nData6C	=nData;
}

int CSynPrompt::GetData6C()
{
	return m_nData6C;
}

void CSynPrompt::ShowInfo(OBJID idItem)
{
	for (DWORD i = 0; i < m_setInfo.size(); i++)
	{
		if (idItem == m_setInfo[i].idItem)
		{
			if (m_setPrompt.size() != 0)
				this->PostPrompt();
			else
				::PostCmd(CMD_NORMAL + 833, 0);
			return;
		}
	}
}

void CSynPrompt::AddInfoQuiet(const SynPromptInfo* pInfo)
{
	if (!pInfo)
		return;

	for (DWORD i = 0; i < m_setInfo.size(); i++)
	{
		if (pInfo->idItem == m_setInfo[i].idItem)
			return;
	}

	m_setInfo.push_back(*pInfo);
}

SynPromptInfo* CSynPrompt::GetInfo(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setInfo.size())
		return NULL;
	return &m_setInfo[nIndex];
}

void CSynPrompt::CheckRank()
{
	int nIndex = 0;
	if (!this->MakeRankInfo(&nIndex))
		return;

	this->PushPrompt(1, nIndex);
	::PostCmd(CMD_NORMAL + 831, 0);
}

int CSynPrompt::GetRankInfoAmount()
{
	return m_setRankInfo.size();
}

void CSynPrompt::AddRankInfo(const SynPromptRankInfo& info)
{
	m_setRankInfo.push_back(info);
}

bool CSynPrompt::MakeRankInfo(int* pIndex)
{
	if (g_objHero.IsHeroSpecialRank())
		return false;

	USHORT usRank = (USHORT)g_objHero.GetSyndicateRank();
	int nKind = 0;
	USHORT usTarget = 0;
	const USHORT setTarget[4] = { 890, 690, 590, 490 };

	__int64 nTotal = g_objHero.GetData2768Sum();
	for (int i = 0; i < 4; i++)
	{
		int nLimit = (int)g_objHero.GetSynAttr636C(setTarget[i], 0);
		if (usRank < setTarget[i]
				&& nTotal > (__int64)nLimit
				&& nLimit != -1)
		{
			usTarget = setTarget[i];
			nKind = 1;
			break;
		}
	}

	if (g_objHero.GetSyndicateSynRank() >= 4)
	{
		struct { int nKind; int nValue; } setValue[5] =
		{
			{ 2, (int)g_objHero.GetData2768() },
			{ 3, (int)g_objHero.GetData2774() },
			{ 4, (int)g_objHero.GetData276C() },
			{ 5, (int)g_objHero.GetData2770() },
			{ 6, (int)g_objHero.GetProfferEmoney() },
		};
		for (int j = 0; j < 5; j++)
		{
			int nLimit = (int)g_objHero.GetSynAttr637C(setValue[j].nKind, 0);
			if (usRank < 850
					&& setValue[j].nValue > nLimit
					&& nLimit != -1)
			{
				nKind = setValue[j].nKind;
				if (usTarget < 850)
					usTarget = 850;
				break;
			}
		}
	}

	if (usTarget == 0)
		return false;

	SynPromptRankInfo info;
	info.strType = GameDataSetQuery()->GetStr(RankKindText(nKind));

	const char* pszRank = CPlayer::GetRankName(usTarget, g_objHero.GetDataEBC());
	if (pszRank)
		info.strRank = pszRank;

	for (DWORD i = 0; i < m_setRankInfo.size(); i++)
	{
		if (m_setRankInfo[i].strRank == info.strRank)
			return false;
	}

	m_setRankInfo.push_back(info);
	*pIndex = m_setRankInfo.size() - 1;
	return true;
}

SynPromptRankInfo* CSynPrompt::GetRankInfo(int nIndex)
{
	if (nIndex < 0 || m_setRankInfo.empty() || (DWORD)nIndex >= m_setRankInfo.size())
		return NULL;
	return &m_setRankInfo[nIndex];
}

CAntiAddiction::CAntiAddiction()
{
	this->Reset();
}

CAntiAddiction::~CAntiAddiction()
{

}

CAntiAddiction* CAntiAddiction::GetInstance()
{
	static CAntiAddiction s_objAntiAddiction;
	return &s_objAntiAddiction;
}

CAntiAddiction* AntiAddictionQuery()
{
	return CAntiAddiction::GetInstance();
}

void CAntiAddiction::SetEnable(DWORD dwEnable)
{
	m_dwEnable	=dwEnable;
}

DWORD CAntiAddiction::IsEnable()
{
	return m_dwEnable;
}

void CAntiAddiction::SetTime(DWORD dwOnline, DWORD dwOffline)
{
	m_dwOnline		=dwOnline;
	m_dwOffline		=dwOffline;
	m_dwSetSecond	=::TimeGet() / 1000;

	m_dwCount++;
	if (m_dwCount != 1)
		return;

	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143472));

	char szMsg[256]	="";
	sprintf(szMsg, GameDataSetQuery()->GetStr(143473),
			dwOnline / 3600, dwOnline % 3600 / 60, dwOnline % 3600 % 60,
			dwOffline / 3600, dwOffline % 3600 / 60, dwOffline % 3600 % 60);
	g_objGameMsg.AddMsg(szMsg);
}

DWORD CAntiAddiction::GetOnlineTime()
{
	if (::TimeGet() / 1000 - m_dwSetSecond + m_dwOnline >= 21600)
		return 21600;
	return ::TimeGet() / 1000 - m_dwSetSecond + m_dwOnline;
}

DWORD CAntiAddiction::GetOfflineTime()
{
	return m_dwOffline;
}

void CAntiAddiction::Reset()
{
	m_dwOnline		=0;
	m_dwOffline		=0;
	m_dwLastPost	=0;
	m_dwCount		=0;
	m_dwEnable		=0;
	m_nState		=0;
	m_dwSetSecond	=::TimeGet() / 1000;

	m_setStep[0].dwOnlineMin	=3600;
	m_setStep[0].dwOnlineMax	=7200;
	m_setStep[0].idStr			=143475;
	m_setStep[0].dwPosted		=0;
	m_setStep[1].dwOnlineMin	=7200;
	m_setStep[1].dwOnlineMax	=10800;
	m_setStep[1].idStr			=143476;
	m_setStep[1].dwPosted		=0;
	m_setStep[2].dwOnlineMin	=10800;
	m_setStep[2].dwOnlineMax	=10860;
	m_setStep[2].idStr			=143477;
	m_setStep[2].dwPosted		=0;
}

void CAntiAddiction::Process()
{
	if (!m_dwEnable)
		return;

	DWORD dwInterval = 0, idStr = 0;
	bool bPost = true;
	switch (this->GetState())
	{
	case 1:
		dwInterval	=1800000;
		idStr		=143470;
		break;
	case 2:
		dwInterval	=900000;
		idStr		=143471;
		break;
	default:
		bPost	=false;
		break;
	}
	if (bPost && (m_dwLastPost == 0 || ::TimeGet() - m_dwLastPost > dwInterval))
	{
		::PostCmd(CMD_NORMAL + 859, idStr);
		m_dwLastPost	=::TimeGet();
	}

	for (int i = 0; i < 3; i++)
	{
		if (this->GetOnlineTime() >= m_setStep[i].dwOnlineMin
				&& m_dwOnline < m_setStep[i].dwOnlineMax
				&& m_setStep[i].dwPosted == 0)
		{
			::PostCmd(CMD_NORMAL + 859, m_setStep[i].idStr);
			m_setStep[i].dwPosted	=1;
		}
	}
}

int CAntiAddiction::GetState()
{
	int nState = 0;
	if (!this->IsEnable())
		return nState;

	if (this->GetOnlineTime() >= 18000)
		nState = 2;
	else if (m_dwOnline < 18000 && this->GetOnlineTime() >= 10800)
		nState = 1;
	else if (this->GetOnlineTime() < 10800)
		nState = 0;

	if (m_nState != nState)
	{
		m_dwLastPost	=0;
		m_nState		=nState;
	}
	return nState;
}
