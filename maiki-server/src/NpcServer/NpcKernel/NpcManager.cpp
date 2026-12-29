#include "windows.h"
#include "NpcWorld.h"
#include "NpcGenerator.h"
#include "NpcType.h"
#include "Agent.h"
#include "IniFile.h"
CNpcManager::CNpcManager() : m_nActiveNpc(0)
{
	m_pNpcSet		= CNpcBigSet::CreateNew(true);

	m_idLastNewNpc	= MONSTERID_FIRST-1;
	m_bBusy			= false;
}

CNpcManager::~CNpcManager()
{
	if(m_pNpcSet)
		m_pNpcSet->Release();

}

bool CNpcManager::Create()
{
	CHECKF(m_pNpcSet);
	m_tAgentDelay.Startup(AGENT_GEN_DELAY_SECS);

	char szSQL[1024];
	sprintf(szSQL, "SELECT id,time_of_life FROM %s WHERE account_id=0", _TBL_USER);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, false);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++,pRes->MoveNext())
		{
			CAgent* pAgent = CAgent::CreateNew();
			if(!pAgent)
				return false;
			if(!pAgent->Create(pRes->LoadDWord("id"), pRes->LoadDWord("time_of_life")))
			{
				pAgent->ReleaseByOwner();
				return false;
			}
			m_setAgentGen.push(pAgent);
		}
	}
	return true;
}

OBJID CNpcManager::SpawnNewNpcID()
{
	if(m_idLastNewNpc < MONSTERID_LAST)
	{
		return ++m_idLastNewNpc;
	}
	else if(m_setRecycle.size())
	{
		return m_setRecycle.pop();
	}
	else
	{
		m_idLastNewNpc = MONSTERID_FIRST;
		LOGERROR("Not enough NPC IDs, wrapped by force! The NPC respawn system is faulty!");
		return m_idLastNewNpc;
	}
}

void CNpcManager::OnTimer(DWORD nCurr)
{
	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		DEBUG_TRY
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CNpc* pMonster;
		if(pNpc && !(Cast(&pMonster, pNpc) && pMonster->IsDormancy()))
		{
			pNpc->OnTimer();
		}
		DEBUG_CATCH("CNpcManager::OnTimer(1)")
	}

	if(m_tAgentDelay.ToNextTime())
	{
		if(m_setAgentGen.size())
		{
			CAgent* pAgent = m_setAgentGen.pop();
			IF_OK(pAgent)
			{
				IF_OK(pAgent->Login())
					m_pNpcSet->AddObj(Cast<INpc>(pAgent));
				else
					pAgent->ReleaseByOwner();
			}
		}
	}

	if(m_tBusy.ToNextTime(60))
		m_bBusy = false;
}

int CNpcManager::CountActiveNpc()
{
	int nCount = 0;
	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CNpc* pMonster;
		if(pNpc && !(Cast(&pMonster, pNpc) && pMonster->IsDormancy()))
		{
			nCount++;
		}
	}
	m_nActiveNpc	= nCount;
	return nCount;
}

CAgent* CNpcManager::QueryAgent(LPCTSTR szName)
{
	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CAgent* pAgent;
		if(pNpc && Cast(&pAgent, pNpc))
		{
			if(strcmp(pAgent->GetName(), szName) == 0)
				return pAgent;
		}
	}
	return NULL;
}

void CNpcManager::BusySleep(int nMilliSecs)
{
	CIniFile ini("config.ini", "BusySleep");
	int nLevel1 = __max(0, __min(100, ini.GetInt("LEVEL1")));
	int nLevel2 = __max(0, __min(100, ini.GetInt("LEVEL2")));
	int nLevel3 = __max(0, __min(100, ini.GetInt("LEVEL3")));
	int nLevel4 = __max(0, __min(100, ini.GetInt("LEVEL4")));
	int nLevel5 = __max(0, __min(100, ini.GetInt("LEVEL5")));

	int nSecs = nMilliSecs / 1000;
	if(nSecs <= 0)
		return;
	int nPercent;
	if(nSecs >= 5)		nPercent = nLevel5;
	else if(nSecs >= 4)	nPercent = nLevel4;
	else if(nSecs >= 3)	nPercent = nLevel3;
	else if(nSecs >= 2)	nPercent = nLevel2;
	else				nPercent = nLevel1;
	if(!nPercent)
		return;

	int nCount = 0;
	for(CNpcBigSet::Iter iter = QuerySet()->Begin(); iter != QuerySet()->End(); iter++)
	{
		CNpcPtr pNpc = QuerySet()->GetObjByIter(iter);
		CNpc* pMonster;
		if(pNpc && !(Cast(&pMonster, pNpc) && pMonster->IsDormancy()))
		{
			nCount++;
			if(pMonster && !pMonster->IsGuard() && !pMonster->IsPkKiller() && !pMonster->IsEvilKiller()
					&& ::RandGet(100) < nPercent)
			{
				pMonster->ChangeMode(CNpc::MODE_DORMANCY);
				nCount--;
			}
		}
	}
	m_nActiveNpc	= nCount;
}

extern ISingleObjSet2<CNpcGenerator>*	g_pNpcGenSet;

bool CGenManager::Create()
{
	m_idxCurrGen	= 0;
	m_nStep			= 1;
	return true;
}

void CGenManager::OnTimer()
{
	int	nMaxSpawn	= MAXNPC_PER_ONTIMER;
	for(int i = 0; i < g_pNpcGenSet->GetAmount(); i++)
	{
		CNpcGenerator* pGenerator = g_pNpcGenSet->GetObjByIndex(m_idxCurrGen);
		IF_OK(pGenerator)
		{
			int nSpawn = pGenerator->Generator(::CutOverflow(nMaxSpawn, m_nStep));
			nMaxSpawn	-= nSpawn;
			if(nMaxSpawn <= 0)
				break;
		}

		m_idxCurrGen++;
		if(m_idxCurrGen >= g_pNpcGenSet->GetAmount())
			m_idxCurrGen = 0;
	}

	if(nMaxSpawn <= 0)
	{
		m_nStep = ::CutTrail(1, m_nStep-1);
	}
	else
	{
		ASSERT(m_nStep != 0);
		int nActiveGen = (MAXNPC_PER_ONTIMER - nMaxSpawn) / m_nStep;
		if(nActiveGen)
			m_nStep = ::CutRange(MAXNPC_PER_ONTIMER/nActiveGen, 1, MAXNPC_PER_ONTIMER);
		else
			m_nStep = MAXNPC_PER_ONTIMER;
	}
}
