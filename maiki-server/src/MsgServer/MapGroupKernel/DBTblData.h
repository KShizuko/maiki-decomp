#if !defined(MK_DBTBLDATA_H)
#define MK_DBTBLDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <string.h>
#include "define.h"
#include "common.h"
#include "I_mydb.h"
#include "GameData.h"

enum { FIELDTYPE_CHAR = 1, FIELDTYPE_SHORT = 2, FIELDTYPE_INT = 4, FIELDTYPE_END = 10, FIELDTYPE_STRING = 100 };
struct FIELD_BIND_INFO
{
	short	sFieldIndex;
	short	sFieldOffset;
	int		nFieldType;
	short	sFieldBufSize;
	short	sBindIndex;
	bool	bDateTime;
	char	szFieldName[64];
};

template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
class CDBTblData
{
public:
	CDBTblData()			{ m_pData = NULL; }
	virtual ~CDBTblData();
	void		Release()		{ delete this; }
public:
	virtual bool	Create(TINFO* pInfo, IDatabase* pDb);
	virtual bool	Create(IRecordset* pRes);
	virtual bool	DoFieldExchange(short sFieldIndex, void* pFieldData, FIELD_BIND_INFO* pFieldBindInfo, bool bSaveToDB);
	virtual bool	DoDataExchange(TINFO* pInfo, bool bSaveToDB);
public:
	OBJID		GetID()					{ return m_pData->GetKey(); }
	int			GetInt(int nField)		{ return m_pData->GetInt((T)nField); }

protected:
	CGameData<T, TBL, KEY>*		m_pData;
};

template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
CDBTblData<TFIELDS, TINFO, T, TBL, KEY>::~CDBTblData()
{
	SAFE_RELEASE(m_pData);
}
template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
bool CDBTblData<TFIELDS, TINFO, T, TBL, KEY>::Create(IRecordset* pRes)
{
	CHECKF(!m_pData);
	CHECKF(pRes);
	m_pData	= CGameData<T, TBL, KEY>::CreateNew();
	IF_NOT(m_pData)
		return false;
	IF_NOT(m_pData->Create(pRes))
		return false;
	return true;
}
template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
bool CDBTblData<TFIELDS, TINFO, T, TBL, KEY>::Create(TINFO* pInfo, IDatabase* pDb)
{
	CHECKF(!m_pData);
	CHECKF(pInfo);
	CHECKF(pDb);
	m_pData	= CGameData<T, TBL, KEY>::CreateNew();
	IF_NOT(m_pData)
		return false;
	IF_NOT(m_pData->Create(pDb, ID_NONE))
		return false;
	IF_NOT(DoDataExchange(pInfo, true))
		return false;
	return m_pData->InsertRecord() != ID_NONE;
}
template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
bool CDBTblData<TFIELDS, TINFO, T, TBL, KEY>::DoFieldExchange(short sFieldIndex, void* pFieldData, FIELD_BIND_INFO* pFieldBindInfo, bool bSaveToDB)
{
	switch(pFieldBindInfo->nFieldType)
	{
	case FIELDTYPE_INT:
		if(bSaveToDB)
			m_pData->SetInt((T)sFieldIndex, *(int*)pFieldData);
		else
			*(int*)pFieldData	= m_pData->GetInt((T)sFieldIndex);
		return true;
	case FIELDTYPE_CHAR:
		if(bSaveToDB)
			m_pData->SetInt((T)sFieldIndex, *(char*)pFieldData);
		else
			*(char*)pFieldData	= (char)m_pData->GetInt((T)sFieldIndex);
		return true;
	case FIELDTYPE_SHORT:
		if(bSaveToDB)
			m_pData->SetInt((T)sFieldIndex, *(short*)pFieldData);
		else
			*(short*)pFieldData	= (short)m_pData->GetInt((T)sFieldIndex);
		return true;
	case FIELDTYPE_STRING:
		if(bSaveToDB)
			m_pData->SetStr((T)sFieldIndex, (char*)pFieldData, strlen((char*)pFieldData));
		else
		{
			memset(pFieldData, 0, pFieldBindInfo->sFieldBufSize);
			strncpy((char*)pFieldData, m_pData->GetStr((T)sFieldIndex), pFieldBindInfo->sFieldBufSize - 1);
		}
		return true;
	default:
		ASSERT(false);
		return false;
	}
}
template<TYPENAME TFIELDS, TYPENAME TINFO, TYPENAME T, char* TBL, char* KEY>
bool CDBTblData<TFIELDS, TINFO, T, TBL, KEY>::DoDataExchange(TINFO* pInfo, bool bSaveToDB)
{
	FIELD_BIND_INFO* pFieldBindInfo = TFIELDS::GetFieldBindInfo();
	bool bEndOfField = false;
	for(short sFieldIndex = TFIELDS::GetFieldIndexMin(); sFieldIndex <= TFIELDS::GetFieldIndexMax(); sFieldIndex++)
	{
		if(pFieldBindInfo[sFieldIndex].nFieldType == FIELDTYPE_END)
		{
			bEndOfField = true;
			break;
		}
		IF_NOT((pFieldBindInfo[sFieldIndex].sFieldOffset >= 0) && (pFieldBindInfo[sFieldIndex].sFieldBufSize > 0))
			return false;
		void* pFieldData = (char*)pInfo + pFieldBindInfo[sFieldIndex - 1].sFieldOffset;
		IF_NOT(DoFieldExchange(sFieldIndex, pFieldData, &pFieldBindInfo[sFieldIndex], bSaveToDB))
			return false;
	}
	IF_NOT(bEndOfField)
		return false;
	return true;
}

#endif
