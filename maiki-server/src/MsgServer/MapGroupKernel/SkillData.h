#if !defined(MK_SKILLDATA_H)
#define MK_SKILLDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "MyHeap.h"
#include "SkillTypeSet.h"

enum SKILLDATA
{
	SKILLDATA_ID_=0,
	SKILLDATA_OWNERID,
	SKILLDATA_TYPE,
	SKILLDATA_LEVEL,
	SKILLDATA_EXP,
	SKILLDATA_EXP_REWARD,
	SKILLTYPEDATA_OFFSET=100,
};
char	szSkillTable[];
typedef	CGameData<SKILLDATA, szSkillTable, szID>	CGameSkillData;

class IDatabase;
class IRecordset;
class CSkillData
{
public:
	CSkillData()					{ m_dwPart76 = 0; m_dwPart19 = 0; m_pData = NULL; m_pType = NULL; }
	virtual ~CSkillData();
	static CSkillData*	CreateNew()	{ return new CSkillData; }
	void	Release()				{ delete this; }		void	ReleaseByOwner()		{ delete this; }

public:
	virtual bool	Create		(IRecordset* pRes);
	virtual bool	Create		(IDatabase* pDb, OBJID id);
	virtual LPCTSTR	GetStr		(int nIdx);
	virtual int		GetInt		(int nIdx);
	virtual void	SetInt		(int nIdx, int nData);
	virtual bool	FindType	();

	virtual OBJID	GetID()				{ CHECKF(m_pData); return m_pData->GetID(); }
	virtual bool	Update()			{ CHECKF(m_pData); return m_pData->Update(); }
	virtual void	ClearUpdateFlags()	{ CHECK(m_pData); m_pData->ClearUpdateFlags(); }
	virtual OBJID	InsertRecord()		{ CHECKF(m_pData); return m_pData->InsertRecord(); }
	virtual bool	DeleteRecord()		{ CHECKF(m_pData); return m_pData->DeleteRecord(); }

protected:
	CGameSkillData*	m_pData;
	CSkillTypeData*	m_pType;
	DWORD		m_dwPart76;
	DWORD		m_dwPart19;
	MYHEAP_DECLARATION(s_heap)
};

#endif
