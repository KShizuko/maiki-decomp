#include "AllMsg.h"
#include "SynPostDistribute.h"
#include "User.h"
#include "Syndicate.h"
#include "T_StlSort.h"

static bool	AddToSortedList(std::vector<SYNPOST_ENTRY>* pSet, OBJID id, int nRank, int nValue);

CSynPostDistribute::CSynPostDistribute()
{
	Clear();
}

CSynPostDistribute::~CSynPostDistribute()
{
	Clear();
}

bool CSynPostDistribute::Create(CSyndicate* pSyn)
{
	CHECKF(pSyn);
	m_pSyn	= pSyn;
	return true;
}

void CSynPostDistribute::Clear()
{
	m_setTotal.clear();
	m_setMoney.clear();
	m_setEmoney.clear();
	m_setTrain.clear();
	m_setExploit.clear();
	m_setTotem.clear();
	m_setAssistant.clear();
	m_setAssigned.clear();
	m_setViceLeader.clear();
	m_setOfficer.clear();
}

bool CSynPostDistribute::IsAssistant(OBJID id)
{
	return m_setAssistant.find(id) != m_setAssistant.end();
}

bool CSynPostDistribute::IsAssigned(OBJID id)
{
	return m_setAssigned.find(id) != m_setAssigned.end();
}

bool CSynPostDistribute::AssignFromList(SORT_SET& setSort, CSyndicate* pSyn, int nMax, int nRank, int nSub)
{
	int nCount = 0;
	if(!pSyn)
		return false;

	int nAmount = setSort.size();
	for(int i = 0; i < nAmount; i++)
	{
		SYNPOST_ENTRY& info = setSort[i];
		if(info.nRank <= 200 && nRank > 200 && nRank <= 920)
		{
			OBJID	idMember	= info.id;
			int		nValue		= info.nValue;
			if(!IsAssistant(idMember) && !IsAssigned(idMember))
			{
				nCount++;
				pSyn->SetMemberRank(idMember, nRank, __LINE__, false);
				pSyn->SetPostLowest(idMember, nRank, nValue, nSub);
				setSort[i].nRank	= nRank;
				SetAssigned(idMember, nRank, nSub, nValue);
				if(nCount >= nMax)
					return true;
			}
		}
	}
	return false;
}

void CSynPostDistribute::SetAssigned(OBJID id, int nRank, int nSub, int nValue)
{
	SYNPOST_ASSIGNED	info = { nRank, nSub, nValue };
	m_setAssigned.insert(ASSIGNED_SET::value_type(id, info));
}

int CSynPostDistribute::GetAssignedRank(OBJID id)
{
	ASSIGNED_SET::iterator iter = m_setAssigned.find(id);
	if(iter != m_setAssigned.end())
		return iter->second.nRank;
	return 200;
}

bool CSynPostDistribute::AddMember(OBJID id, OBJID idAssistant, OBJID idMaster, int nRank, int nExploit, int nMoney, int nTrain, int nTotem,
								   int nFlower, int nFlowerW, DWORD dwEmployTime, BYTE ucSex, int nEmoney)
{
	if(id == ID_NONE)
		return false;

	__int64	i64Total	= (__int64)nExploit + nMoney + nTrain + nTotem + nEmoney;
	int		nTotal		= (i64Total >= 0x7FFFFFFF) ? 0x7FFFFFFF : (int)i64Total;
	if(nTotal >= 50000 && nRank < 201)
		m_setContributor.push_back(id);

	if(nRank == 1000)
		return true;
	if(nRank == 980 || nRank == 880 || nRank == 840 || nRank == 680)
	{
		SYNPOST_OFFICER	info = { id, nRank, dwEmployTime };
		m_setOfficer.push_back(info);
		return true;
	}

	if(idMaster == ID_NONE)
	{
		AddToSortedList(&m_setTotal, id, nRank, nTotal);
		AddToSortedList(&m_setMoney, id, nRank, nMoney);
		AddToSortedList(&m_setTrain, id, nRank, nTrain);
		AddToSortedList(&m_setExploit, id, nRank, nExploit);
		AddToSortedList(&m_setTotem, id, nRank, nTotem);
		AddToSortedList(&m_setEmoney, id, nRank, nEmoney);
		if(ucSex == SEX_WOMAN)
		{
			AddToSortedList(&m_setFlower, id, nRank, nFlower);
			AddToSortedList(&m_setFlowerW, id, nRank, nFlowerW);
		}
	}

	if(idAssistant != ID_NONE)
		m_setAssistant.insert(ASSISTANT_SET::value_type(idAssistant, id));
	if(nRank == 990)
		AddToSortedList(&m_setViceLeader, id, nRank, nTotal);
	return true;
}

void CSynPostDistribute::CheckOfficerTerm()
{
	CHECK(m_pSyn);

	for(int i = 0; i < m_setOfficer.size(); i++)
	{
		DWORD dwEmployTime = m_setOfficer[i].dwEmployTime;
		if(::TimeGet((TIME_TYPE)2) / 100 >= dwEmployTime)
			m_pSyn->SetMemberRank(m_setOfficer[i].id, 200, __LINE__, false);
		else
			m_pSyn->SetMemberRank(m_setOfficer[i].id, m_setOfficer[i].nRank, __LINE__, false);
	}
}

void CSynPostDistribute::TrimViceLeaders(CSyndicate* pSyn, int nKeep)
{
	CHECK(pSyn);

	for(int i = nKeep; i < m_setViceLeader.size(); i++)
	{
		pSyn->SetMemberRank(m_setViceLeader[i].id, 200, __LINE__, false);
	}
}

bool CSynPostDistribute::Distribute()
{
	if(!m_pSyn)
		return false;

	CheckOfficerTerm();
	TrimViceLeaders(m_pSyn, m_pSyn->GetPostMaxAmount(990));

	SYNMEMBER_INFO* pLeader = m_pSyn->QueryMemberSet()->GetById(m_pSyn->GetLeaderID());
	if(!pLeader)
		return false;
	SetAssigned(pLeader->idUser, 1000, 0, 0);
	LPCTSTR szLeaderMate = pLeader->szMate;
	if(szLeaderMate && szLeaderMate[0] != 0)
	{
		SYNMEMBER_INFO* pMate = m_pSyn->QueryMemberSet()->GetByName(szLeaderMate);
		if(pMate && pMate->nRank != 990 && pMate->nRank != 920)
		{
			m_pSyn->SetMemberRank(pMate->idUser, 920, __LINE__, false);
			SetAssigned(pMate->idUser, 920, 0, 0);
		}
	}

	int nFree = m_pSyn->GetPostMaxAmount(890) - m_pSyn->GetMemberAmountByRank(890);
	if(nFree > 0)
		AssignFromList(m_setTotal, m_pSyn, nFree, 890, 0);

	int nTier	= m_pSyn->GetLevelTier();
	int nSub	= (m_pSyn->GetPostMaxAmount(850) - nTier - m_pSyn->GetMemberAmountByRank(850)) / 5;
	if(nSub > 0)
	{
		AssignFromList(m_setMoney, m_pSyn, nSub, 850, 1);
		AssignFromList(m_setTrain, m_pSyn, nSub, 850, 2);
		AssignFromList(m_setExploit, m_pSyn, nSub, 850, 3);
		AssignFromList(m_setTotem, m_pSyn, nSub, 850, 4);
		AssignFromList(m_setEmoney, m_pSyn, nSub, 850, 5);
	}
	int nFlowerSub = nTier / 2;
	if(nFlowerSub > 0)
	{
		AssignFromList(m_setFlower, m_pSyn, nFlowerSub, 850, 6);
		AssignFromList(m_setFlowerW, m_pSyn, nFlowerSub, 850, 7);
	}

	nFree = m_pSyn->GetPostMaxAmount(690) - m_pSyn->GetMemberAmountByRank(690);
	if(nFree > 0)
		AssignFromList(m_setTotal, m_pSyn, nFree, 690, 0);

	int nAmount = m_pSyn->GetMemberAmount();
	int i;
	for(i = 0; i < nAmount; i++)
	{
		SYNMEMBER_INFO* pMember = m_pSyn->QueryMemberSet()->GetByIndex(i);
		if(pMember && pMember->nRank == 990)
		{
			m_pSyn->SetMemberRank(pMember->idUser, 990, __LINE__, false);
			SetAssigned(pMember->idUser, 990, 0, 0);
		}
	}
	for(i = 0; i < nAmount; i++)
	{
		SYNMEMBER_INFO* pMember = m_pSyn->QueryMemberSet()->GetByIndex(i);
		if(pMember && (pMember->nRank == 990 || pMember->nRank == 980) && strcmp(pMember->szMate, "") != 0)
		{
			SYNMEMBER_INFO* pMate = m_pSyn->QueryMemberSet()->GetByName(pMember->szMate);
			if(pMate && pMate->nRank <= 600 && !IsAssistant(pMate->idUser))
			{
				m_pSyn->SetMemberRank(pMate->idUser, 620, __LINE__, false);
				SetAssigned(pMate->idUser, 620, 0, 0);
			}
		}
	}

	nFree = m_pSyn->GetPostMaxAmount(590) - m_pSyn->GetMemberAmountByRank(590);
	if(nFree > 0)
		AssignFromList(m_setTotal, m_pSyn, nFree, 590, 0);

	for(i = 0; i < nAmount; i++)
	{
		SYNMEMBER_INFO* pMember = m_pSyn->QueryMemberSet()->GetByIndex(i);
		if(pMember && (pMember->nRank == 890 || pMember->nRank == 850) && strcmp(pMember->szMate, "") != 0)
		{
			SYNMEMBER_INFO* pMate = m_pSyn->QueryMemberSet()->GetByName(pMember->szMate);
			if(pMate && pMate->nRank <= 500 && !IsAssistant(pMate->idUser))
			{
				switch(pMember->nRank)
				{
				case 880:
				case 890:
					m_pSyn->SetMemberRank(pMate->idUser, 520, __LINE__, false);
					SetAssigned(pMate->idUser, 520, 0, 0);
					break;
				case 840:
				case 850:
					SetAssigned(pMate->idUser, 521, 0, 0);
					m_pSyn->SetMemberRank(pMate->idUser, 521, __LINE__, false);
					break;
				}
			}
		}
	}

	nFree = m_pSyn->GetPostMaxAmount(490) - m_pSyn->GetMemberAmountByRank(490);
	if(nFree > 0)
		AssignFromList(m_setTotal, m_pSyn, nFree, 490, 0);

	for(i = 0; i < nAmount; i++)
	{
		SYNMEMBER_INFO* pMember = m_pSyn->QueryMemberSet()->GetByIndex(i);
		if(pMember && (pMember->nRank == 690 || pMember->nRank == 680) && strcmp(pMember->szMate, "") != 0)
		{
			SYNMEMBER_INFO* pMate = m_pSyn->QueryMemberSet()->GetByName(pMember->szMate);
			if(pMate && pMate->nRank < 420)
			{
				m_pSyn->SetMemberRank(pMate->idUser, 420, __LINE__, false);
				SetAssigned(pMate->idUser, 420, 0, 0);
			}
		}
	}

	RepairAssistants(m_pSyn);
	m_pSyn->RebuildHenchmen();

	for(int j = 0; j < m_setContributor.size(); j++)
	{
		SYNMEMBER_INFO* pInfo = m_pSyn->QueryMemberSet()->GetById(m_setContributor[j]);
		if(pInfo && pInfo->nRank < 201)
			pInfo->nRank	= 201;
	}
	m_setContributor.clear();
	return true;
}

bool CSynPostDistribute::RepairAssistants(CSyndicate* pSyn)
{
	if(!pSyn)
		return false;

	for(ASSISTANT_SET::iterator iter = m_setAssistant.begin(); iter != m_setAssistant.end(); iter++)
	{
		OBJID	idMember	= iter->second;
		int		nRank		= GetAssignedRank(idMember);
		if(nRank == 1000)
		{
			LOGERROR("repair leader[%u]'s assistant to null.", idMember);
			pSyn->SetMemberAssistant(idMember, ID_NONE);
		}
		else if(!IsAssigned(idMember))
			pSyn->SetMemberAssistant(idMember, ID_NONE);
		else if(IsAssigned(idMember) && nRank != 990 && nRank != 920 && nRank != 890 && nRank != 850)
			pSyn->SetMemberAssistant(idMember, ID_NONE);
	}
	return true;
}

int CSynPostDistribute::PreviewPost(OBJID idUser, int nExploit, int nMoney, int nTrain, int nTotem, int nEmoney)
{
	if(!m_pSyn)
		return 200;
	SYNMEMBER_INFO* pInfo = m_pSyn->QueryMemberSet()->GetById(idUser);
	if(!pInfo)
		return 200;

	int nRank	= pInfo->nRank;
	int nTotal	= nExploit + nMoney + nTrain + nTotem;
	ASSIGNED_SET::iterator iter;
	if(nRank >= 890)
		return nRank;
	for(iter = m_setAssigned.begin(); iter != m_setAssigned.end(); iter++)
	{
		if(iter->second.nRank == 890 && nTotal >= iter->second.nValue)
			return 890;
	}
	if(nRank >= 850)
		return nRank;
	for(iter = m_setAssigned.begin(); iter != m_setAssigned.end(); iter++)
	{
		if(iter->second.nRank == 850)
		{
			int nSub = iter->second.nSub;
			if(nSub == 1 && nMoney >= iter->second.nValue)
				return 850;
			if(nSub == 2 && nTrain >= iter->second.nValue)
				return 850;
			if(nSub == 3 && nExploit >= iter->second.nValue)
				return 850;
			if(nSub == 4 && nTotem >= iter->second.nValue)
				return 850;
			if(nSub == 5 && nEmoney >= iter->second.nValue)
				return 850;
		}
	}
	if(nRank >= 690)
		return nRank;
	for(iter = m_setAssigned.begin(); iter != m_setAssigned.end(); iter++)
	{
		if(iter->second.nRank == 690 && nTotal >= iter->second.nValue)
			return 690;
	}
	if(nRank >= 590)
		return nRank;
	for(iter = m_setAssigned.begin(); iter != m_setAssigned.end(); iter++)
	{
		if(iter->second.nRank == 590 && nTotal >= iter->second.nValue)
			return 590;
	}
	if(nRank >= 490)
		return nRank;
	for(iter = m_setAssigned.begin(); iter != m_setAssigned.end(); iter++)
	{
		if(iter->second.nRank == 490 && nTotal >= iter->second.nValue)
			return 490;
	}
	if(nRank < 201 && nTotal >= 50000)
		return 201;
	return nRank;
}

static bool	AddToSortedList(std::vector<SYNPOST_ENTRY>* pSet, OBJID id, int nRank, int nValue)
{
	if(id == ID_NONE)
		return false;

	int nAmount = pSet->size();
	for(int i = 0; i < nAmount; i++)
	{
		if((*pSet)[i].id == id)
		{
			(*pSet)[i].nValue	+= nValue;
			StlSort(pSet->begin(), pSet->end());
			return true;
		}
	}

	pSet->push_back(SYNPOST_ENTRY(id, nRank, nValue));
	StlSort(pSet->begin(), pSet->end());
	if(pSet->size() > 100)
		pSet->pop_back();
	return true;
}
