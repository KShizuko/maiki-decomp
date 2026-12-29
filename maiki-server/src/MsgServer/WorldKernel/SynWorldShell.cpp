#define	_WINSOCKAPI_
#include "AllMsg.h"
#include "I_MessagePort.h"
#include "define.h"
#include "MessageBoard.h"
#include "UserList.h"
#include "SynWorldShell.h"
#include "WorldKernel.h"

const int	SYNMONEY_LIMIT		= 2000000000;
const int	MEMBERLIST_SIZE		= 18;
const int	MEMBERLIST_LIMIT	= 1234567890;

MYHEAP_IMPLEMENTATION(CSyndicateWorld,s_heap)
CSyndicateWorld::CSyndicateWorld()
{
	m_pData	= NULL;
	m_ptrMsgBd	= CMessageBoard::CreateNew(_TXTATR_MSG_SYN);
}

CSyndicateWorld::~CSyndicateWorld()
{
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}
}

bool CSyndicateWorld::Create(IRecordset* pDefault, const CreateSyndicateInfo* pInfo, bool bSave)
{
	ASSERT(!m_pData);

	OBJID idSyn = bSave ? ID_NONE : pInfo->idSyn;
	m_pData = CSynWorldBase::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(pDefault, idSyn))
		return false;

	m_pData->SetInt(SYNDATA_ID, idSyn);
	m_pData->SetStr(SYNDATA_NAME, pInfo->szName, _MAX_NAMESIZE);
	m_pData->SetStr(SYNDATA_TENET, pInfo->szTenet, MAX_TENETSIZE);
	m_pData->SetStr(SYNDATA_ANNOUNCE, pInfo->szLeaderTitle, MAX_TENETSIZE);
	m_pData->SetInt(SYNDATA_LEADERID, pInfo->idLeader);
	m_pData->SetStr(SYNDATA_LEADERNAME, pInfo->szLeader, _MAX_NAMESIZE);
	m_pData->SetInt(SYNDATA_FEALTY, pInfo->idFealty);
	m_pData->SetInt(SYNDATA_MANTLE_FALG, pInfo->nMantle);
	m_pData->SetInt(SYNDATA_RANK, 1);
	m_pData->SetInt(SYNDATA_REPUTE, 0);
	if(bSave)
	{
		return m_pData->InsertRecord() != ID_NONE;
	}
	else
	{
		m_pData->ClearUpdateFlags();
		return true;
	}
}

bool CSyndicateWorld::Demise(OBJID idOldLeader,int nOldSynMemberLevel,OBJID idNewLeader, LPCTSTR szNewLeader, int nNewSynMemberLevel, OBJID idBackSyn, bool bSave)	
{
	if(!( idOldLeader==(OBJID)m_pData->GetInt(SYNDATA_LEADERID) || (OBJID)m_pData->GetInt(SYNDATA_LEADERID)==ID_NONE ))
		return false;
	NAMESTR	szOldLeader;
	SafeCopy(szOldLeader, m_pData->GetStr(SYNDATA_LEADERNAME), _MAX_NAMESIZE);
	m_pData->SetInt(SYNDATA_LEADERID, idNewLeader);
	m_pData->SetStr(SYNDATA_LEADERNAME, szNewLeader, _MAX_NAMESIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();

	int	RANK_NEWBIE		= 20;
	int RANK_LEADER		=100;
	SQLBUF	szSQL;
	sprintf(szSQL, "UPDATE %s SET syn_id=%u, rank=%d WHERE id=%u LIMIT 1",
			_TBL_SYNATTR, idBackSyn, RANK_NEWBIE, idOldLeader);
	if(!GameWorld()->GetDatabase()->ExecuteSQL(szSQL))
		LOGERROR("Error: ExecuteSynSQL FAILED[%s]", szSQL);
	SetMemberRank(szOldLeader, RANK_NEWBIE);
	SetMemberRank(szNewLeader, RANK_LEADER);

	if(GetID() != idBackSyn)
	{
		CSyndicateWorld * pBackSyn = SynWorldManager()->QuerySyndicate(idBackSyn);
		IF_OK(pBackSyn)
		{
			DelMember(szOldLeader);
			pBackSyn->AddMember(szOldLeader, RANK_NEWBIE);
			pBackSyn->DelMember(szNewLeader);
			AddMember(szNewLeader, RANK_LEADER);
		}
	}

	return true;
}

bool CSyndicateWorld::SetTenet(LPCTSTR szTenet, bool bSave)		
{
	CHECKF(strlen(szTenet)<MAX_TENETSIZE);
	
	m_pData->SetStr(SYNDATA_TENET, szTenet, MAX_TENETSIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::SetLeaderTitle(LPCTSTR szLeaderTitle, bool bSave)		
{
	m_pData->SetStr(SYNDATA_ANNOUNCE, szLeaderTitle, MAX_TENETSIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::SetMemberTitle(LPCTSTR szMemberTitle, bool bSave)		
{
	m_pData->SetStr(SYNDATA_MEMBERTITLE, szMemberTitle, _MAX_NAMESIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::AddData(SYNDATA idx, int nData, bool bSave)
{
	int nAllData = ::AddToTop(m_pData->GetInt(idx), nData, SYNMONEY_LIMIT);
	m_pData->SetInt(idx, nAllData);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::SetData(SYNDATA idx, int nData, bool bSave)
{
	m_pData->SetInt(idx, nData);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::PresentMoney(OBJID idSyn, int nMoney, bool bSave)
{
	ASSERT(!"World::PresentMoney");
	return false;
}

bool CSyndicateWorld::SetSynName(LPCTSTR szSynName, bool bSave)		
{
	m_pData->SetStr(SYNDATA_NAME, szSynName, MAX_TENETSIZE);
	if(bSave)
		m_pData->Update();
	else
		m_pData->ClearUpdateFlags();
	return true; 
}

bool CSyndicateWorld::AddMember(LPCTSTR szName, int nUserRank)
{
	CHECKF(szName);
	ASSERT(!DelMember(szName));

	m_setMember.push_back(MemberInfo(szName, nUserRank));
	return true;
}

bool CSyndicateWorld::DelMember(LPCTSTR szName)
{
	CHECKF(szName);

	for(int i = m_setMember.size()-1; i >= 0; i--)
	{
		if(strcmp(m_setMember[i].szName.c_str(), szName) == 0)
		{
			m_setMember.erase(m_setMember.begin() + i);
			return true;
		}
	}

	return false;
}

bool CSyndicateWorld::SetMemberRank(LPCTSTR pszName, int nRank)
{
	CHECKF(pszName);

	for(int i = 0; i < m_setMember.size(); i++)
	{
		if(strcmp(m_setMember[i].szName.c_str(), pszName) == 0)
		{
			m_setMember[i].nRank = nRank;
			return true;
		}
	}

	return false;
}

enum {
	RANK_LEADER			= 100,
	RANK_SUBLEADER		= 80,
	RANK_TEAMLEADER		= 60,
	RANK_NEWBIE			= 20,
	RANK_RESERVED		= 10,
	RANK_NONE			= 0,
	
	RANK_SUB		= RANK_LEADER - RANK_SUBLEADER,
};

int CSyndicateWorld::GetSynRankShow(int nRank)
{
	int nRankShow = nRank;
	if (nRankShow > RANK_NEWBIE)
	{
		OBJID idFealty	= GetInt(SYNDATA_FEALTY);
		while (idFealty != ID_NONE)
		{
			CSyndicateWorld* pSyn = GameWorld()->QuerySynManager()->QuerySyndicate(idFealty);
			if (!pSyn)
				break;
			nRankShow -= RANK_SUB;
			idFealty = pSyn->GetInt(SYNDATA_FEALTY);
		}
	}
	return nRankShow;
}

void CSyndicateWorld::SendMemberList(CPlayer* pUser, int idxLast)
{
	if(idxLast < 0 )		
		return ;

	CMsgName	msg;
	CHECK(msg.CreateHead(NAMEACT_MEMBERLIST, idxLast));
	
	int nCount = 0;
	AppendMember(msg, 0, idxLast, nCount);

	if (nCount < MEMBERLIST_SIZE)
	{
		int idx  = GetMemberAmount();
		idxLast -= GetMemberAmount();
		for(int i = 0; i < GameWorld()->QuerySynManager()->GetSynAmount(); i++) 
		{
			CSyndicateWorld* pSyn = GameWorld()->QuerySynManager()->GetSynByIndex(i);	
			if(pSyn && pSyn->GetInt(SYNDATA_FEALTY) == this->GetID())
			{
				pSyn->AppendMember(msg, idx, idxLast, nCount);
				if (nCount >= MEMBERLIST_SIZE)
					break;
				idx		+= pSyn->GetMemberAmount();
				idxLast -= pSyn->GetMemberAmount();

				for(int i = 0; i < GameWorld()->QuerySynManager()->GetSynAmount(); i++) 
				{
					CSyndicateWorld* pSynTeam = GameWorld()->QuerySynManager()->GetSynByIndex(i);	
					if(pSynTeam && pSynTeam->GetInt(SYNDATA_FEALTY) == pSyn->GetID())
					{
						pSynTeam->AppendMember(msg, idx, idxLast, nCount);
						if (nCount >= MEMBERLIST_SIZE)
							break;
						idx		+= pSynTeam->GetMemberAmount();
						idxLast	-= pSynTeam->GetMemberAmount();
					}
				}

				if (nCount >= MEMBERLIST_SIZE)
					break;
			}
		}
	}

	pUser->SendMsg(&msg);

}

void CSyndicateWorld::CombineMemberList(const MEMBER_SET& setMember)
{
	if(setMember.size())
		m_setMember.insert(m_setMember.end(), setMember.begin(), setMember.end());
}

CSyndicateWorld* CSyndicateWorld::GetMasterSyn()
{
	if (GetInt(SYNDATA_FEALTY) == ID_NONE)
		return this;

	CSyndicateWorld* pSyn= GameWorld()->QuerySynManager()->QuerySyndicate(GetInt(SYNDATA_FEALTY));

	IF_NOT (pSyn)
		return this;

	return pSyn->GetMasterSyn();
}

int CSyndicateWorld::AppendMember(class CMsgName& msg, int idx, int idxFirst, int& nCount)
{
	int nAmount = GetMemberAmount();
	for (int i=idxFirst; i<nAmount && nCount < MEMBERLIST_SIZE; i++)
	{
		bool	bOnline = (UserList()->GetPlayer(m_setMember[i].szName.c_str()) != NULL);

		char	szMsg[256];
		sprintf(szMsg, "%s %d %d", m_setMember[i].szName.c_str(), GetSynRankShow(m_setMember[i].nRank), bOnline);
		
		CHECKF(msg.AppendString(szMsg, idx + i));
		nCount++;
	}
	return nCount;
}
