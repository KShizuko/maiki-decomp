#include "AllMsg.h"
#include "SynProfferSort.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Syndicate.h"
#include "TotemGroup.h"
#include "T_StlSort.h"
const int	sizeOfProSort[SYNPROFFERSORT_LAST]	= { 0, 100, 20, 20, 20, 20, 20, 20, 20 };
static bool	SortProffer(const SYNPROFFERSORT_INFO& info1, const SYNPROFFERSORT_INFO& info2);
CSynProfferSort::CSynProfferSort()
{
	m_nSize	= 0;
	m_setSort.clear();
}
bool CSynProfferSort::Create(int nSize)
{
	m_nSize	= nSize;
	m_setSort.reserve(nSize);
	return true;
}
void CSynProfferSort::Clear()
{
	m_setSort.clear();
}
CSynProfferSort::~CSynProfferSort()
{
	m_setSort.clear();
}
bool CSynProfferSort::Update(OBJID id, int nValue, int nExtra)
{
	CHECKF(m_nSize > 0);
	if(id == ID_NONE)
		return false;

	int nAmount = m_setSort.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setSort[i].id == id)
		{
			m_setSort[i].nValue	+= nValue;
			StlSort(m_setSort.begin(), m_setSort.end(), SortProffer);
			return true;
		}
	}

	SYNPROFFERSORT_INFO	info = { id, nValue, nExtra };
	m_setSort.push_back(info);
	StlSort(m_setSort.begin(), m_setSort.end(), SortProffer);
	if(nAmount + 1 > m_nSize)
		m_setSort.pop_back();
	return true;
}
static bool	SortProffer(const SYNPROFFERSORT_INFO& info1, const SYNPROFFERSORT_INFO& info2)
{
	return info1.nValue > info2.nValue;
}
bool CSynProfferSort::Remove(OBJID id)
{
	if(id == ID_NONE)
		return false;

	for(SORT_SET::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->id == id)
		{
			m_setSort.erase(iter);
			return true;
		}
	}
	return false;
}
int CSynProfferSort::GetAmount()
{
	return m_setSort.size();
}
SYNPROFFERSORT_INFO* CSynProfferSort::GetByIndex(int nIndex)
{
	CHECKF(nIndex >= 0 && nIndex < m_setSort.size());
	return &m_setSort[nIndex];
}
CSynProfferSortMgr::CSynProfferSortMgr()
{
	Init();
}
CSynProfferSortMgr::~CSynProfferSortMgr()
{
	ReleaseAll();
}
bool CSynProfferSortMgr::Create(CSyndicate* pSyn)
{
	CHECKF(pSyn);
	m_pSyn	= pSyn;
	return true;
}
void CSynProfferSortMgr::Init()
{
	m_pSyn	= NULL;
	for(int i = SYNPROFFERSORT_NONE+1; i < SYNPROFFERSORT_LAST; i++)
	{
		CSynProfferSort* pSort = CSynProfferSort::CreateNew();
		IF_OK(pSort && pSort->Create(sizeOfProSort[i]))
			m_setSort.insert(SORT_SET::value_type(i, pSort));
	}
}
CSynProfferSort* CSynProfferSort::CreateNew()
{
	return new CSynProfferSort;
}
void CSynProfferSortMgr::ReleaseAll()
{
	for(SORT_SET::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->second)
			iter->second->Release();
	}
}
bool CSynProfferSortMgr::Update(int nType, OBJID idUser, int nValue)
{
	SORT_SET::iterator iter = m_setSort.find(nType);
	if(iter != m_setSort.end() && iter->second)
		iter->second->Update(idUser, nValue, 0);
	return true;
}
bool CSynProfferSortMgr::Remove(OBJID idUser)
{
	for(SORT_SET::iterator iter = m_setSort.begin(); iter != m_setSort.end(); iter++)
	{
		if(iter->second)
			iter->second->Remove(idUser);
	}
	return true;
}
int CSynProfferSortMgr::GetRank(int nType, OBJID idUser)
{
	CHECKF(nType > SYNPROFFERSORT_NONE && nType < SYNPROFFERSORT_LAST);

	SORT_SET::iterator iter = m_setSort.find(nType);
	if(iter == m_setSort.end() || !iter->second)
		return 0;
	CSynProfferSort* pSort = iter->second;

	int nAmount = pSort->GetAmount();
	for(int i = 0; i < nAmount; i++)
	{
		SYNPROFFERSORT_INFO* pInfo = pSort->GetByIndex(i);
		if(pInfo && pInfo->id == idUser)
			return i+1;
	}
	return 0;
}
bool CSynProfferSortMgr::SendSortList(CUser* pReceive, int nType, BYTE nPage, bool bSnoop)
{
	CHECKF(m_pSyn);
	CHECKF(pReceive);
	CHECKF(nType > SYNPROFFERSORT_NONE && nType < SYNPROFFERSORT_LAST);

	SORT_SET::iterator iter = m_setSort.find(nType);
	if(iter == m_setSort.end() || !iter->second)
		return true;
	CSynProfferSort* pSort = iter->second;

	int nAmount		= pSort->GetAmount();
	int nPageAmount	= (nAmount % 10 == 0) ? nAmount/10 : nAmount/10 + 1;
	int nFrom		= nPage*10;
	int nTo			= nPage*10 + 10;
	if(nFrom > nAmount)
		return false;
	if(nTo >= nAmount)
		nTo = nAmount;
	USHORT	usPageInfo	= (nPageAmount << 8) | nPage;
	int		nActType	= bSnoop ? 111 : 106;
	CMsgName	msg;
	CHECKF(msg.CreateHead2( nActType, nType, usPageInfo));

	char	szMsg[256]	= "";
	for(int i = nFrom; i < nTo; i++)
	{
		SYNPROFFERSORT_INFO* pData = pSort->GetByIndex(i);
		if(!pData)
			continue;
		SYNMEMBER_INFO* pInfo = m_pSyn->QueryMemberSet()->GetById(pData->id);
		if(!pInfo)
			continue;
		sprintf(szMsg, "%s %d %d %d", pInfo->GetName(), pInfo->nRank, pData->nValue, UserManager()->GetUser(pInfo->idUser) ? 1 : 0);
		CHECKF(msg.AppendStr(szMsg));
	}
	pReceive->SendMsg(&msg);
	return true;
}
CSynUserEudSortMgr::CSynUserEudSortMgr()
{
	m_pUser	= NULL;
}
CSynUserEudSortMgr::~CSynUserEudSortMgr()
{
}
bool CSynUserEudSortMgr::Create(CUser* pUser)
{
	CHECKF(pUser);
	m_pUser	= pUser;
	Refresh();
	return true;
}
bool CSynUserEudSortMgr::SendList(int nPage)
{
	CHECKF(m_pUser);
	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return false;
	CTotemGroup* pTotemGroup = pSyn->QueryTotemGroup();
	if(!pTotemGroup)
		return false;
	int nAmount		= m_setEud.size();
	int nPageAmount	= nAmount/10 + ((nAmount%10 >= 0) ? 1 : 0);
	if(nPage+1 > nPageAmount)
		return false;
	CMsgName	msg;
	CHECKF(msg.CreateHead(NAMEACT_SYN_SLEF_EUDSTARSORT, nAmount));
	char	szMsg[256];	strcpy(szMsg, "");
	for(int i = nPage*10; i < (nPage+1)*10; i++)
	{
		if((unsigned int)i >= (unsigned int)nAmount) break;	TOTEM_MEMBER* pInfo = &m_setEud[i];	int nShare = pTotemGroup->GetEudShare(pInfo->idEudemon, pInfo->dwItemType);
		sprintf(szMsg, "%s %d %d %u", pInfo->szEudName, (pInfo->nStar/100 > 0) ? pInfo->nStar/100 : 0, nShare, pInfo->idEudemon);
		CHECKF(msg.AppendString(szMsg, nAmount));
	}
	m_pUser->SendMsg(&msg);	return true;	}
void CSynUserEudSortMgr::Refresh()
{
	CHECK(m_pUser);

	CSyndicate* pSyn = m_pUser->GetSyndicate();
	if(!pSyn)
		return;
	CTotemGroup* pTotemGroup = pSyn->QueryTotemGroup();
	if(!pTotemGroup)
		return;

	m_setEud.clear();
	for(int i = 0; i < TOTEM_POLE_AMOUNT; i++)
	{
		int nAmount = pTotemGroup->GetPoleSize(i);
		if(nAmount > 0)
		{
			for(int j = 0; j < nAmount; j++)
			{
				TOTEM_MEMBER* pInfo = pTotemGroup->GetPoleEntry(i, j);
				if(pInfo && pInfo->idUser == m_pUser->GetID())
					m_setEud.push_back(*pInfo);
			}
		}
	}
}
bool CSynUserEudSortMgr::Add(const TOTEM_MEMBER* pInfo)
{
	CHECKF(pInfo);

	for(int i = 0; i < m_setEud.size(); i++)
	{
		if(m_setEud[i].idEudemon == pInfo->idEudemon)
			return false;
	}
	m_setEud.push_back(*pInfo);
	return true;
}
bool CSynUserEudSortMgr::Remove(OBJID idEudemon)
{
	if(idEudemon == ID_NONE)
		return false;

	for(std::vector<TOTEM_MEMBER>::iterator iter = m_setEud.begin(); iter != m_setEud.end(); iter++)
	{
		if(iter->idEudemon == idEudemon)
		{
			m_setEud.erase(iter);
			return true;
		}
	}
	return false;
}
bool CSynUserEudSortMgr::SetValue(OBJID idEudemon, int nValue)
{
	if(idEudemon == ID_NONE)
		return false;

	for(int i = 0; i < m_setEud.size(); i++)
	{
		if(m_setEud[i].idEudemon == idEudemon)
		{
			m_setEud[i].nStar	= nValue;
			return true;
		}
	}
	return false;
}
bool CSynUserEudSortMgr::SetName(OBJID idEudemon, LPCTSTR szName)
{
	if(idEudemon == ID_NONE)
		return false;

	for(int i = 0; i < m_setEud.size(); i++)
	{
		if(m_setEud[i].idEudemon == idEudemon)
		{
			SafeCopy(m_setEud[i].szEudName, szName, _MAX_NAMESIZE);
			return true;
		}
	}
	return false;
}
