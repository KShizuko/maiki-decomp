#include <winsock2.h>
#include "define.h"
#include "windows.h"
#include "basefunc.h"
#include "I_mydb.h"
#include "WorldConfig.h"

MYHEAP_IMPLEMENTATION(CWorldConfig,s_heap)
CWorldConfig::CWorldConfig()
{
	m_dwOpenTime	= 0;
	m_nBornPoint	= 0;
}

CWorldConfig::~CWorldConfig()
{
	m_setIP.clear();
}

bool CWorldConfig::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s LIMIT 1000", _TBL_CONFIG);
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		int nCount = pRes->RecordCount();
		for(int i = 0; i < nCount; i++)
		{
			int nType = pRes->GetInt(1);
			switch(nType)
			{
			case 1031:
				{
					DWORD dwIP = inet_addr(pRes->GetStr(7));
					m_setIP[dwIP] = dwIP;
				}
				break;
			case 4010:
			case 4011:
			case 4012:
				{
					if(pRes->GetInt(2))
					{
						BORNPOINT& bp	= m_setBornPoint[m_nBornPoint];
						bp.idMap		= pRes->GetInt(2);
						bp.nPosX		= pRes->GetInt(3);
						bp.nPosY		= pRes->GetInt(4);
						m_nBornPoint++;
					}
				}
				break;
			case 8000:
				m_dwOpenTime	= pRes->GetInt(2);
				break;
			}
			pRes->MoveNext();
		}
		pRes->Release();
	}

	return true;
}

bool CWorldConfig::IsAllowedIP(DWORD dwIP)
{
	return m_setIP.find(dwIP) != m_setIP.end();
}

bool CWorldConfig::IsOpen()
{
	return ::TimeGet(TIME_MINUTE, 0) >= m_dwOpenTime;
}

BORNPOINT* CWorldConfig::GetBornPoint()
{
	if(m_nBornPoint > 0)
		return &m_setBornPoint[::RandGet(m_nBornPoint, false)];
	return NULL;
}
