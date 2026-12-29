#if !defined(MK_DBTBL_H)
#define MK_DBTBL_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "common.h"
#include "I_mydb.h"
#include <map>

template<TYPENAME TDATA>
class CDBTbl
{
public:
	CDBTbl()						{ m_iter = m_map.end(); m_idProcess = ID_NONE; }
	void		Release()			{ delete this; }
	WORD		GetRecordCount()	{ return (WORD)m_map.size(); }
	TDATA*		GetFirst()			{ m_iter = m_map.begin(); return m_iter == m_map.end() ? NULL : m_iter->second; }
	TDATA*		GetNext();
	TDATA*		FindByField(int nField, int nValue);

protected:
	virtual void		OnAddData(TDATA* pData)		{}
	virtual void		OnDelData(TDATA* pData)		{}
public:
	virtual ~CDBTbl()				{ Clear(); }
protected:
	virtual IDatabase*	GetDatabase();
public:
	virtual bool		Create(PROCESS_ID idProcess, LPCTSTR pszSQL);
protected:
	void		Clear();

protected:
	std::map<OBJID, TDATA*>			m_map;
	typename std::map<OBJID, TDATA*>::iterator	m_iter;
	PROCESS_ID		m_idProcess;
};

template<TYPENAME TDATA>
IDatabase* CDBTbl<TDATA>::GetDatabase()
{
	ASSERT(false);
	return NULL;
}
template<TYPENAME TDATA>
bool CDBTbl<TDATA>::Create(PROCESS_ID idProcess, LPCTSTR pszSQL)
{
	ASSERT(pszSQL);
	m_idProcess	= idProcess;
	IRecordset* pRes = GetDatabase()->CreateNewRecordset(pszSQL, true);
	if(!pRes)
		return true;
	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		TDATA* pData = TDATA::CreateNew();
		IF_NOT(pData)
		{
			SAFE_RELEASE(pRes);
			Clear();
			return false;
		}
		IF_NOT(pData->Create(pRes))
		{
			SAFE_RELEASE(pData);
			SAFE_RELEASE(pRes);
			Clear();
			return false;
		}
		OnAddData(pData);
		m_map.insert(std::make_pair(pData->GetID(), pData));
		pRes->MoveNext();
	}
	SAFE_RELEASE(pRes);
	return true;
}
template<TYPENAME TDATA>
void CDBTbl<TDATA>::Clear()
{
	for(typename std::map<OBJID, TDATA*>::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		TDATA* pData = it->second;
		OnDelData(pData);
		SAFE_RELEASE(pData);
	}
}

template<TYPENAME TDATA>
TDATA* CDBTbl<TDATA>::GetNext()
{
	if(m_iter == m_map.end())
		return NULL;
	m_iter++;
	if(m_iter == m_map.end())
		return NULL;
	return m_iter->second;
}

template<TYPENAME TDATA>
TDATA* CDBTbl<TDATA>::FindByField(int nField, int nValue)
{
	for(typename std::map<OBJID, TDATA*>::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(nField) == nValue)
			return it->second;
	}
	return NULL;
}

#endif
