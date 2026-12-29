#include "common.h"
#include "Analyst.h"
#include "DbRecord.h"
#include "GameRecord.h"

IRecord* CGameRecord::CreateNewRecord(DWORD idNewKey)
{
	CHECKF(m_pRec);
	DbRecord* pRec = CloneRecord(m_pRec, idNewKey);
	if(!pRec)
		return NULL;
	return CGameRecord::CreateNew(pRec, m_pDb);
}

IRecord* CGameRecord::CreateNewConstRecord(DWORD idNewKey)
{
	CHECKF(m_pRec);
	DbRecord* pRec = CloneRecord(m_pRec, idNewKey);
	if(!pRec)
		return NULL;
	return CGameConstRecord::CreateNew(pRec);
}

bool CGameRecord::UpdateRecord(bool bFlag)
{
	CHECKF(m_pRec && m_pDb);
	CAnalystTimer	timer(ANALYST_SQL_UPDATE);

	char	szSQL[4096];
	if(!RecBuildUpdateSQL(m_pRec, szSQL, sizeof(szSQL)))
		return false;

	DbStatis* pStatis = m_pDb->QueryStatis(m_pRec->table);
	if(pStatis)
		pStatis->dwUpdate++;	NPC_GAMERECORD_UPDATE
	ClearUpdateFlags();
	return m_pDb->ExecuteSQL(szSQL, bFlag);
}

DWORD CGameRecord::InsertRecord()
{
	CHECKF(m_pRec && m_pDb);
	CAnalystTimer	timer(ANALYST_SQL_INSERT);

	char	szSQL[4096];
	if(!RecBuildInsertSQL(m_pRec, szSQL, sizeof(szSQL)))
		return 0;
	if(!m_pDb->ExecuteSQL(szSQL, false))
		return 0;

	DbStatis* pStatis = m_pDb->QueryStatis(m_pRec->table);
	if(pStatis)
		pStatis->dwInsert++;

	DWORD	id		= m_pDb->GetInsertId();
	int		nKeyIdx	= RecGetKeyIndex(m_pRec);
	IF_OK(nKeyIdx != INVALID_KEY_IDX)
	{
		if(id)
			RecSetInt(m_pRec, nKeyIdx, id);
		else
			id	= RecGetInt(m_pRec, nKeyIdx);
	}
	ClearUpdateFlags();
	return id;
}

bool CGameRecord::DeleteRecord(bool bFlag)
{
	CHECKF(m_pRec && m_pDb);
	CAnalystTimer	timer(ANALYST_SQL_DELETE);

	char	szSQL[4096];
	if(!RecBuildDeleteSQL(m_pRec, szSQL, sizeof(szSQL)))
		return false;

	DbStatis* pStatis = m_pDb->QueryStatis(m_pRec->table);
	if(pStatis)
		pStatis->dwDelete++;
	return m_pDb->ExecuteSQL(szSQL, bFlag);
}

void CGameRecord::LoadString(char* szData, LPCTSTR szField, int nSize)
{
	CHECK(m_pRec && szData && szField);
	const char* p = RecGetStrByName(m_pRec, szField);
	if(p)
		SafeCopy(szData, p, nSize);
}

void CGameRecord::SetString(LPCTSTR szField, LPCTSTR szData, int nSize)
{
	CHECK(m_pRec && szData && szField);
	RecSetStrByName(m_pRec, szField, szData, nSize);
}

IRecord* CGameConstRecord::CreateNewRecord(DWORD idNewKey)
{
	CHECKF(m_pRec);
	DbRecord* pRec = CloneRecord(m_pRec, idNewKey);
	if(!pRec)
		return NULL;
	return CGameConstRecord::CreateNew(pRec);
}

bool CGameRecordset::MoveFirst()
{
	m_iter	= m_setRec.begin();
	if(m_iter == m_setRec.end())
	{
		m_pCursor	= NULL;
		return false;
	}
	m_pCursor	= (CGameRecord*)*m_iter;
	return m_pCursor != NULL;
}

bool CGameRecordset::MoveNext()
{
	m_iter++;
	if(m_iter == m_setRec.end())
		return false;
	m_pCursor	= (CGameRecord*)*m_iter;
	return m_pCursor != NULL;
}

void CGameRecordset::Destroy()
{
	for(UINT i = 0; i < m_setRec.size(); i++)
	{
		if(m_setRec[i])
			m_setRec[i]->Release();
	}
	m_setRec.clear();
	m_pCursor	= NULL;
}

#ifdef	MK_NPCSERVER
#include "I_DbAssistant.h"

DWORD CGameRecord::NpcExtra78()
{
	CHECKF(m_pRec && m_pDb);
	IDbAssistant* pAssistant = DbAssistant();
	if(!pAssistant)
		return InsertRecord();

	DWORD id = pAssistant->GetId(m_pRec->table);
	if(!id)
		return InsertRecord();

	RecSetInt(m_pRec, RecGetKeyIndex(m_pRec), id);
	if(UpdateRecord(true))
		return id;
	return InsertRecord();
}

bool CGameRecord::NpcExtra71()
{
	CHECKF(m_pRec && m_pDb);
	char	buf[4096];
	int		nLen = 0;
	if(!RecPackRecord(m_pRec, buf, sizeof(buf), &nLen))
		return false;
	return m_pDb->SendMsg(buf, nLen);
}

bool CGameRecord::NpcExtra72(bool bArg)
{
	CHECKF(m_pRec && m_pDb);
	char	buf[4096];
	int		nLen = 0;
	if(!RecPackRecord(m_pRec, buf, sizeof(buf), &nLen))
		return false;
	m_bSendOnUpdate	= bArg;
	return m_pDb->SendMsg(buf, nLen);
}

bool CGameRecord::NpcExtra73(bool bArg)
{
	CHECKF(m_pRec && m_pDb);
	char	buf[4096];
	int		nLen = 0;
	if(!RecPackRecordEx(m_pRec, buf, sizeof(buf), &nLen, bArg))
		return false;
	return m_pDb->SendMsg(buf, nLen);
}

bool CGameRecord::NpcExtra74()
{
	CHECKF(m_pRec && m_pDb);
	char	buf[4096];
	int		nLen = 0;
	if(!RecPackRecord(m_pRec, buf, sizeof(buf), &nLen))
		return false;
	return m_pDb->SendMsg(buf, nLen);
}
#endif
