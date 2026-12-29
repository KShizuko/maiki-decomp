#include "RecordMap.h"
#include "Hero.h"
#include "Msg2051.h"
#include "FeatureHub.h"

CStateFlag::CStateFlag()
{
	m_dwState	=1;
	m_dwData08	=1;
}

CStateFlag::~CStateFlag()
{
}

CStateFlag* CStateFlag::GetInstance()
{
	static CStateFlag s_objStateFlag;
	return &s_objStateFlag;
}

CStateFlag* StateFlagQuery()
{
	return CStateFlag::GetInstance();
}

void CStateFlag::SetState(DWORD dwState)
{
	m_dwState	=dwState;
	if (FeatureHubQuery()->GetData138() == 1 && m_dwState == 0)
	{
		FeatureHubQuery()->SetData138(2);
		FeatureHubQuery()->SetFlag134(false);
	}
}

DWORD CStateFlag::CheckState()
{
	if (g_objHero.IsMoving())
	{
		if (FeatureHubQuery()->GetData138() == 1)
			FeatureHubQuery()->SetData138(0);
		m_dwData08	=0;
		m_dwState	=0;
	}
	return m_dwState;
}

void CStateFlag::SetData08(DWORD dwData)
{
	m_dwData08	=dwData;
}

DWORD CStateFlag::GetData08()
{
	return m_dwData08;
}

void CStateFlag::Reset()
{
	m_dwData08	=1;
	m_dwState	=1;
}

CRecordMap::CRecordMap()
{
}

CRecordMap::~CRecordMap()
{
	this->Clear();
}

IRecordMap* CRecordMap::GetInstance()
{
	static CRecordMap s_objRecordMap;
	return &s_objRecordMap;
}

IRecordMap* RecordMapQuery()
{
	return CRecordMap::GetInstance();
}

void CRecordMap::AddRecordSet(int nKey, const VEC_RECORDMAPINFO& setInfo)
{
	if (m_mapRecord.find(nKey) != m_mapRecord.end())
		return;
	m_mapRecord.insert(MAP_RECORDMAPINFO::value_type(nKey, setInfo));
}

void CRecordMap::Clear()
{
	for (MAP_RECORDMAPINFO::iterator it = m_mapRecord.begin(); it != m_mapRecord.end(); it++)
		it->second.clear();
	m_mapRecord.clear();
}

int CRecordMap::GetRecordAmount(int nKey)
{
	if (nKey < 0)
		return 0;
	MAP_RECORDMAPINFO::iterator it = m_mapRecord.find(nKey);
	if (it == m_mapRecord.end())
		return 0;
	return it->second.size();
}

RecordMapInfo* CRecordMap::GetRecord(int nKey, int nIndex)
{
	if (nKey < 0)
		return NULL;
	MAP_RECORDMAPINFO::iterator it = m_mapRecord.find(nKey);
	if (it == m_mapRecord.end())
		return NULL;
	if (nIndex < 0)
		return NULL;
	VEC_RECORDMAPINFO& setInfo = it->second;
	if ((UINT)nIndex >= setInfo.size())
		return NULL;
	return &setInfo[nIndex];
}

BOOL CRecordMap::HasRecordSet(int nKey)
{
	if (nKey < 0)
		return false;
	return m_mapRecord.find(nKey) != m_mapRecord.end();
}

CEntryMap::CEntryMap()
{
}

CEntryMap::~CEntryMap()
{
	this->Clear();
}

IEntryMap* CEntryMap::GetInstance()
{
	static CEntryMap s_objEntryMap;
	return &s_objEntryMap;
}

IEntryMap* EntryMapQuery()
{
	return CEntryMap::GetInstance();
}

void CEntryMap::AddEntry(int nKey, const EntryMapInfo& info)
{
	MAP_ENTRYMAPINFO::iterator it = m_mapEntry.find(nKey);
	if (it != m_mapEntry.end())
	{
		VEC_ENTRYMAPINFO& setEntry = it->second;
		for (UINT i = 0; i < setEntry.size(); i++)
		{
			if (setEntry[i].dwData0 == info.dwData0)
			{
				setEntry.erase(setEntry.begin() + i);
				break;
			}
		}
		setEntry.push_back(info);
		return;
	}

	VEC_ENTRYMAPINFO setEntry;
	setEntry.push_back(info);
	m_mapEntry.insert(MAP_ENTRYMAPINFO::value_type(nKey, setEntry));
}

VEC_ENTRYMAPINFO* CEntryMap::GetEntrySet(int nKey)
{
	MAP_ENTRYMAPINFO::iterator it = m_mapEntry.find(nKey);
	if (it == m_mapEntry.end())
		return NULL;
	return &it->second;
}

void CEntryMap::SendMsg2051Act1B(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(0x1B, dwData, 1))
		msg.Send();
}

void CEntryMap::Clear()
{
	for (MAP_ENTRYMAPINFO::iterator it = m_mapEntry.begin(); it != m_mapEntry.end(); it++)
		it->second.clear();
	m_mapEntry.clear();
}

void CEntryMap::SendMsg2051Act1E(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(0x1E, dwData, 1))
		msg.Send();
}

void CEntryMap::SendMsg2051Act20(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(0x20, dwData, 1))
		msg.Send();
}

bool CEntryMap::GetData14()
{
	return m_bData14;
}

void CEntryMap::SetData14(bool bData)
{
	m_bData14	=bData;
}
