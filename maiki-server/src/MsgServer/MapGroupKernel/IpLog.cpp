#include "windows.h"
#include "define.h"
#include "IpLog.h"
#include "I_mydb.h"
#include "User.h"
#include "MapGroup.h"
#include "IpAddressSet.h"
#include "SuspicionMgr.h"

char	szIpLogTable[] = "cq_ip_log";
MYHEAP_IMPLEMENTATION(CIpLog,s_heap)
CIpLog::CIpLog()
{	m_pData = NULL;	}

CIpLog::~CIpLog()
{
	if(m_pData)
	{
		m_pData->Update();
		SAFE_RELEASE(m_pData);
	}
}
bool CIpLog::Create(CUser* pUser)
{
	CHECKF(pUser);

	m_pOwner = pUser;
	m_pData = CIpLogData::CreateNew();
	CHECKF(m_pData);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u LIMIT 1", "cq_ip_log", pUser->GetAccountID());
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes && pRes->RecordCount() > 0)
		return m_pData->Create(pRes);
	IF_OK(m_pData->Create(Database(), ID_NONE))
	{
		m_pData->SetInt(IPLOGDATA_ACCOUNT_ID, pUser->GetAccountID());
		return m_pData->InsertRecord() != ID_NONE;
	}
	return false;
}

void CIpLog::OnLogin(DWORD dwIP)
{
	CHECK(m_pData);

	DWORD dwCode = IPAddrSet()->GetCode(dwIP);
	if(dwCode == 0)
	{
		DWORD dwTemp = dwIP;
		((BYTE*)&dwTemp)[2] = 0;
		((BYTE*)&dwTemp)[3] = 0;
		dwCode = dwTemp;
	}

	int nIndex = -1;
	for(int i = IP_INDEX_MIN; i <= IP_INDEX_MAX; i++)
	{
		if(m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_CODE1, i)) == dwCode)
		{
			nIndex = i;
			break;
		}
	}

	if(nIndex == -1)
	{
		nIndex = IP_INDEX_MIN;
		for(int i = IP_INDEX_MIN+1; i <= IP_INDEX_MAX; i++)
		{
			if(m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i)) < m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, nIndex)))
				nIndex = i;
			else if(m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i)) == m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, nIndex))
					&& m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, i)) < m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, nIndex)))
				nIndex = i;
		}
	}

	Update(dwIP, dwCode, nIndex);
}

bool CIpLog::IsTrusted(int nIndex)
{
	CHECKF(m_pData);
	CHECKF(nIndex >= IP_INDEX_MIN && nIndex <= IP_INDEX_MAX);

	int nScore = m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, nIndex));
	int nAbove = 0;
	for(int i = IP_INDEX_MIN; i <= IP_INDEX_MAX; i++)
	{
		if(i == nIndex)
			continue;

		int nOther = m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i));
		if(nOther > nScore)
		{
			nAbove++;
		}
		else if(nOther == nScore)
		{
			DWORD dwDay		= m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, nIndex));
			DWORD dwOther	= m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, i));
			if(dwOther > dwDay)
				nAbove++;
			else if(dwOther == dwDay && nIndex > i)
				nAbove++;
		}
	}

	return nScore >= IPLOG_TRUST_SCORE && nAbove < 2;
}

bool CIpLog::IsEmpty(int nIndex)
{
	CHECKF(m_pData);
	CHECKF(nIndex >= IP_INDEX_MIN && nIndex <= IP_INDEX_MAX);

	return m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_ADDR1, nIndex)) == 0;
}

bool CIpLog::HasEmptySlot()
{
	CHECKF(m_pData);

	for(int i = IP_INDEX_MAX; i >= IP_INDEX_MIN; i--)
	{
		if(IsEmpty(i))
			return true;
	}
	return false;
}

bool CIpLog::IsLastCode(DWORD dwCode)
{
	CHECKF(m_pData);
	return dwCode == m_pData->GetInt(IPLOGDATA_LAST_IP_CODE);
}

bool CIpLog::Update(DWORD dwIP, DWORD dwCode, int nIndex)
{
	CHECKF(m_pData);
	CHECKF(nIndex >= IP_INDEX_MIN && nIndex <= IP_INDEX_MAX);

	bool	bChange	= true;
	DWORD	dwDay	= ::TimeGet(TIME_MINUTE) / 10000;
	if(dwCode == m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_CODE1, nIndex)) && dwDay == m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, nIndex)))
		bChange = false;

	bool	bTrusted = IsTrusted(nIndex);
	if(bChange)
	{
		int setAdd[IP_INDEX_MAX+1] = { 0 };
		if(bTrusted)
			setAdd[nIndex]++;
		else
			setAdd[nIndex] += 3;
		if(IsLastCode(dwCode))
			setAdd[nIndex]++;

		if(!IsEmpty(nIndex) && !HasEmptySlot())
		{
			for(int i = IP_INDEX_MIN; i <= IP_INDEX_MAX; i++)
			{
				if(i == nIndex)
					continue;
				if(IsTrusted(i))
					setAdd[i] -= 2;
				else
					setAdd[i]--;
			}
		}

		for(int i = IP_INDEX_MIN; i <= IP_INDEX_MAX; i++)
		{
			int nScore = m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i));
			if(i == nIndex)
			{
				if(m_pData->GetInt(IPLOG_SLOT(IPLOGDATA_IP_CODE1, i)) != dwCode)
				{
					m_pData->SetInt(IPLOG_SLOT(IPLOGDATA_IP_CODE1, i), dwCode);
					nScore = setAdd[i];
				}
				else
				{
					nScore += setAdd[i];
				}
				if(nScore > IPLOG_MAX_SCORE)
					nScore = IPLOG_MAX_SCORE;
				m_pData->SetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i), nScore);
				m_pData->SetInt(IPLOG_SLOT(IPLOGDATA_IP_ADDR1, i), dwIP);
				m_pData->SetInt(IPLOG_SLOT(IPLOGDATA_LOGIN_TIME1, i), dwDay);
			}
			else if(!IsEmpty(i))
			{
				if(abs(setAdd[i]) >= 2 && nScore >= IPLOG_TRUST_SCORE)
				{
					nScore += setAdd[i];
					if(nScore < IPLOG_TRUST_SCORE)
						nScore = IPLOG_TRUST_SCORE;
				}
				else
				{
					nScore += setAdd[i];
				}
				m_pData->SetInt(IPLOG_SLOT(IPLOGDATA_IP_SCORE1, i), (nScore < 0) ? 0 : nScore);
			}
		}
	}

	m_pData->SetInt(IPLOGDATA_LAST_IP_CODE, dwCode);
	m_pData->SetInt(IPLOGDATA_LAST_LOGIN_TIME, dwDay);
	m_pData->Update();

	if(!bTrusted)
		SuspicionMgr()->AddIpSuspicion(m_pOwner, dwCode);
	return true;
}
