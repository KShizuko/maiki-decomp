#include "winsock2.h"
#include "GameConfig.h"
#include "MapGroup.h"

char	szConfigTable[] = "cq_config";

std::map<int, int>	CConfigSet::s_mapValueType2;
std::map<int, int>	CConfigSet::s_mapValueType3;
std::map<int, int>	CConfigSet::s_mapValueType4;
std::map<int, int>	CConfigSet::s_mapValueType5;
std::map<int, int>	CConfigSet::s_mapValueTypeEx;
std::map<int, int>	CConfigSet::s_mapValueType7;
int		CConfigSet::s_nValueType1	= 85000;
int		CConfigSet::s_nValueType6	= 0;
CConfigSet::CConfigSet()
{
	m_nType6005	= 0;
	m_nType2001	= 123;
	m_nType2005	= 10;
}

CConfigSet::~CConfigSet()
{
	for(MAP_CONFIG::iterator it = m_setConfig.begin(); it != m_setConfig.end(); it++)
	{
		if(it->second)
			it->second->Release();
	}

	ClearGroup();
	m_setType7003.clear();
}

bool CConfigSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_config");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID idType = pRes->GetInt(CONFIGDATA_TYPE);
			if(idType == 1031)
			{
				DWORD dwIP = inet_addr(pRes->GetStr(CONFIGDATA_STR));
				m_setType1031[dwIP] = dwIP;
			}
			else if(idType == 6005)
			{
				m_nType6005 = pRes->GetInt(CONFIGDATA_DATA1);
			}
			else
			{
				CConfigData* pData = CConfigData::CreateNew();
				if(!pData)
					return false;
				if(!pData->Create(pRes))
					return false;

				if(m_setConfig[idType])
				{
					::DataLogSave("cq_config: type %u is repeated.", idType);
					SAFE_RELEASE(m_setConfig[idType]);
				}
				m_setConfig[idType] = pData;

				if(idType >= 7003 && idType <= 7020)
				{
					CONFIG_LEVBAND info = { pData->GetInt(CONFIGDATA_DATA1), pData->GetInt(CONFIGDATA_DATA2), pData->GetInt(CONFIGDATA_DATA2), pData->GetInt(CONFIGDATA_DATA2) };
					m_setType7003.push_back(info);
				}

				if(idType == 4010 || idType == 4011 || idType == 4012)
				{
					CONFIG_DATA3 info = { pData->GetInt(CONFIGDATA_DATA1), pData->GetInt(CONFIGDATA_DATA2), pData->GetInt(CONFIGDATA_DATA3) };
					m_setType4010.push_back(info);
				}
			}
			pRes->MoveNext();
		}
	}

	CConfigData* pData = m_setConfig[2001];
	IF_OK(pData)
		m_nType2001 = pData->GetInt(CONFIGDATA_DATA1);

	pData = m_setConfig[2005];
	if(pData)
		m_nType2005 = pData->GetInt(CONFIGDATA_DATA1);

	pData = m_setConfig[8020];
	if(pData)
		ParseList(pData->GetStr(CONFIGDATA_DESC));

	for(int i = 1020; i <= 1029; i++)
	{
		pData = m_setConfig[i];
		if(pData)
		{
			CONFIG_AREA info = { pData->GetInt(CONFIGDATA_DATA1), pData->GetInt(CONFIGDATA_DATA2), pData->GetInt(CONFIGDATA_DATA3), pData->GetInt(CONFIGDATA_DATA4), pData->GetInt(CONFIGDATA_DATA5) };
			m_setType1020.push_back(info);
		}
	}

	bool bRet = LoadItemValueType(pDb);
	return bRet;
}

int CConfigSet::GetLevBandAmount()
{
	return m_setType7003.size();
}

CONFIG_LEVBAND* CConfigSet::GetLevBand(int idx)
{
	if(idx < GetLevBandAmount() && idx >= 0)
		return &m_setType7003[idx];

	return NULL;
}

int CConfigSet::GetLevBandValue1(int nLev)
{
	int nAmount = GetLevBandAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CONFIG_LEVBAND* pBand = GetLevBand(i);
		if(pBand && nLev >= pBand->nLevMin && nLev <= pBand->nLevMax)
			return pBand->nValue1;
	}

	return 0;
}

int CConfigSet::GetLevBandValue2(int nLev)
{
	int nAmount = GetLevBandAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CONFIG_LEVBAND* pBand = GetLevBand(i);
		if(pBand && nLev >= pBand->nLevMin && nLev <= pBand->nLevMax)
			return pBand->nValue2;
	}

	return 0;
}

bool CConfigSet::LoadItemValueType(IDatabase* pDb)
{
	s_nValueType6	= 0;
	s_nValueType1	= 85000;

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_item_value_type");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			DWORD nType = pRes->GetInt(1);
			if(nType == 1)
			{
				int nValue = pRes->GetInt(4);
				if(nValue > 0)
					s_nValueType1 = nValue;
			}
			else if(nType == 2)
				s_mapValueType2.insert(std::make_pair(pRes->GetInt(2), pRes->GetInt(4)));
			else if(nType == 3)
				s_mapValueType3.insert(std::make_pair(pRes->GetInt(2), pRes->GetInt(4)));
			else if(nType == 4)
				s_mapValueType4.insert(std::make_pair(pRes->GetInt(2), pRes->GetInt(4)));
			else if(nType == 5)
				s_mapValueType5.insert(std::make_pair(pRes->GetInt(2), pRes->GetInt(4)));
			else if(nType == 6)
				s_nValueType6 = pRes->GetInt(4);
			else if(nType == 7)
			{
				int nKey = (pRes->GetInt(3) << 8) + pRes->GetInt(2);
				s_mapValueType7.insert(std::make_pair(nKey, pRes->GetInt(4)));
			}
			else if(nType >= 100 && nType <= 199)
			{
				int nKey = (pRes->GetInt(2) << 8) + pRes->GetInt(3);
				s_mapValueTypeEx.insert(std::make_pair(nKey, pRes->GetInt(4)));
			}
			pRes->MoveNext();
		}
	}

	return true;
}

bool CConfigSet::BuildGroup(int nData1)
{
	m_setGroup.clear();

	for(MAP_CONFIG::iterator it = m_setConfig.begin(); it != m_setConfig.end(); it++)
	{
		CConfigData* pData = it->second;
		if(pData && pData->GetInt(CONFIGDATA_DATA1) == nData1
				&& pData->GetInt(CONFIGDATA_TYPE) >= 10000 && pData->GetInt(CONFIGDATA_TYPE) <= 11999)
		{
			CONFIG_GROUP info;
			info.dwType		= pData->GetInt(CONFIGDATA_TYPE);
			info.nData1		= pData->GetInt(CONFIGDATA_DATA1);
			info.dwData2	= pData->GetInt(CONFIGDATA_DATA2);
			info.nData3		= pData->GetInt(CONFIGDATA_DATA3);
			m_setGroup.insert(MAP_GROUP::value_type(pData->GetInt(CONFIGDATA_TYPE), info));
		}
	}

	return true;
}

CONFIG_GROUP* CConfigSet::QueryGroup(DWORD dwType)
{
	if(m_setGroup.size() == 0)
		return NULL;

	MAP_GROUP::iterator it = m_setGroup.find(dwType);
	if(it != m_setGroup.end())
		return &it->second;

	return NULL;
}

bool CConfigSet::GetGroupRange(int nData1, DWORD* pInfo)
{
	if(m_setGroup.size() == 0)
		return false;

	DWORD	dwFirst	= 0;
	DWORD	dwLast	= 0;
	DWORD	dwSum	= 0;
	for(MAP_GROUP::iterator it = m_setGroup.begin(); it != m_setGroup.end(); it++)
	{
		if(it->second.nData1 != nData1)
			continue;

		if(it->second.dwType >= 10000 && it->second.dwType <= 10999)
		{
			if(!dwFirst)
				dwFirst	= it->second.dwType;
			else
				dwLast	= it->second.dwType;
		}
		else
			dwSum += it->second.dwData2;
	}

	if(dwFirst && dwLast && dwSum)
	{
		if(dwFirst > dwLast)
		{
			DWORD dwTemp = dwFirst;
			dwFirst	= dwLast;
			dwLast	= dwTemp;
		}
		pInfo[0]	= dwFirst;
		pInfo[1]	= dwLast;
		pInfo[2]	= dwSum;
		return true;
	}

	return false;
}

DWORD CConfigSet::RandGroupType(int nData1, int nRand)
{
	if(m_setGroup.size() == 0)
		return 0;

	int nSum = 0;
	for(MAP_GROUP::iterator it = m_setGroup.begin(); it != m_setGroup.end(); it++)
	{
		if(it->second.nData1 == nData1 && it->second.dwType >= 11001 && it->second.dwType <= 11999)
		{
			nSum += it->second.dwData2;
			if(nRand < nSum)
				return it->second.dwType;
		}
	}

	return 0;
}

bool CConfigSet::ClearGroup()
{
	m_setGroup.clear();
	return true;
}

bool CConfigSet::IsInArea(int idMap, int nPosX, int nPosY)
{
	for(UINT i = 0; i < m_setType1020.size(); i++)
	{
		CONFIG_AREA& info = m_setType1020[i];
		if(info.idMap == idMap
				&& nPosX >= info.nPosX && nPosX < info.nPosX + info.nWidth
				&& nPosY >= info.nPosY && nPosY < info.nPosY + info.nHeight)
			return true;
	}

	return false;
}

bool CConfigSet::IsAllowedIP(DWORD dwIP)
{
	if(m_setType1031.size() == 0)
		return true;

	return m_setType1031.find(dwIP) != m_setType1031.end();
}

bool CConfigSet::FindIP(DWORD dwIP)
{
	return m_setType1031.find(dwIP) != m_setType1031.end();
}

bool CConfigSet::IsNewServerTime()
{
	CConfigData* pData = m_setConfig[8000];
	if(pData && pData->GetInt(CONFIGDATA_DATA1) > 0)
	{
		DWORD dwTime = pData->GetInt(CONFIGDATA_DATA1);
		return ::TimeGet(TIME_MINUTE) >= dwTime;
	}

	return true;
}

bool CConfigSet::IsOpen(OBJID idType)
{
	if(idType == 6005)
		return m_nType6005 == 0;

	CConfigData* pData = m_setConfig[idType];
	if(pData && pData->GetInt(CONFIGDATA_DATA1) > 0)
		return true;

	return false;
}

void CConfigSet::ParseList(const char* pszList)
{
	if(!pszList)
		return;

	m_setType8020.clear();

	char szBuf[255];
	memset(szBuf, 0, sizeof(szBuf));
	SafeCopy(szBuf, pszList, sizeof(szBuf));
	int nCount = 0;
	for(char* pszToken = strtok(szBuf, " "); pszToken; pszToken = strtok(NULL, " "))
	{
		m_setType8020.push_back(atoi(pszToken));
		DEAD_LOOP_BREAK(nCount, 20)
	}
}

int CConfigSet::GetListValue(int idx)
{
	if(idx >= 0 && idx < m_setType8020.size())
		return m_setType8020[idx];

	return 0;
}

CONFIG_DATA3* CConfigSet::RandData3()
{
	if(m_setType4010.size() == 0)
		return NULL;

	return &m_setType4010[::RandGet(m_setType4010.size())];
}

DWORD CConfigSet::GetValueTypeRate(DWORD nValue)
{
	return nValue / s_nValueType1;
}

int CConfigSet::GetValueType6()
{
	return s_nValueType6;
}

int CConfigSet::GetValueType2(int nKey)
{
	std::map<int, int>::iterator it = s_mapValueType2.find(nKey);
	if(it != s_mapValueType2.end())
		return it->second;

	return 0;
}

int CConfigSet::GetValueType3(int nKey)
{
	std::map<int, int>::iterator it = s_mapValueType3.find(nKey);
	if(it != s_mapValueType3.end())
		return it->second;

	return 0;
}

int CConfigSet::GetValueType4(int nKey)
{
	std::map<int, int>::iterator it = s_mapValueType4.find(nKey);
	if(it != s_mapValueType4.end())
		return it->second;

	return 0;
}

int CConfigSet::GetValueType5(int nKey)
{
	std::map<int, int>::iterator it = s_mapValueType5.find(nKey);
	if(it != s_mapValueType5.end())
		return it->second;

	return 0;
}

int CConfigSet::GetValueTypeEx(DWORD dwData, int nKey)
{
	int nIndex = ((dwData / 10) % 100 << 8) + nKey;
	std::map<int, int>::iterator it = s_mapValueTypeEx.find(nIndex);
	if(it != s_mapValueTypeEx.end())
		return it->second;

	return 0;
}

int CConfigSet::GetValueType7(DWORD dwData, int nKey)
{
	int nIndex = ((dwData / 10) % 100 << 8) + nKey;
	std::map<int, int>::iterator it = s_mapValueType7.find(nIndex);
	if(it != s_mapValueType7.end())
		return it->second;

	return 0;
}
