#ifndef	GAMERECORD_H
#define	GAMERECORD_H

#include <vector>
#include "I_mydb.h"
#include "DbRecord.h"
#include "GameRecordNpc.h"
class CGameRecord : public IRecord
{
public:
	static IRecord*	CreateNew(DbRecord* pRec, IDatabase* pDb)	{ CHECKF(pRec && pDb); CGameRecord* p = new CGameRecord; if(p) { p->m_pRec = pRec; p->m_pDb = pDb; NPC_GAMERECORD_INIT(p) } return p; }
	virtual IRecord*	CreateNewConstRecord(DWORD idNewKey = NEWKEY_NONE);
protected:
	CGameRecord()			{}
	virtual ~CGameRecord()	{ FreeRecord(m_pRec); }
public:
	virtual IRecord*	CreateNewRecord(DWORD idNewKey = NEWKEY_NONE);
	virtual	void		Release()			{ delete this; }
	virtual DWORD		InsertRecord();
	virtual bool		UpdateRecord(bool bFlag = true);
	virtual bool		DeleteRecord(bool bFlag = true);
	NPC_GAMERECORD_MEMBERS
	virtual int		LoadInt		(LPCTSTR szField)					{ CHECKF(m_pRec); return RecGetIntByName(m_pRec, szField); }
	virtual void	SetInt		(LPCTSTR szField, int nData)		{ CHECK(m_pRec); RecSetIntByName(m_pRec, szField, nData); }
	virtual UINT	LoadUInt	(LPCTSTR szField)					{ return LoadInt(szField); }
	virtual void	SetUInt		(LPCTSTR szField, UINT nData)		{ SetInt(szField, nData); }
	virtual void	LoadString	(char* szData, LPCTSTR szField, int nSize);
	virtual void	SetString	(LPCTSTR szField, LPCTSTR szData, int nSize);
	virtual DWORD	LoadDWord	(LPCTSTR szField)					{ return LoadInt(szField); }
	virtual void	SetDWord	(LPCTSTR szField, DWORD nData)		{ SetInt(szField, nData); }
	virtual __int64	LoadInt64	(LPCTSTR szField)					{ CHECKF(m_pRec); return RecGetInt64ByName(m_pRec, szField); }
	virtual void	SetInt64	(LPCTSTR szField, __int64 nData)	{ CHECK(m_pRec); RecSetInt64ByName(m_pRec, szField, nData); }
	virtual bool	AddInt		(LPCTSTR szField, int nData)		{ ASSERT(!"Not support."); return false; }

	virtual int		GetInt		(int nIdx)							{ CHECKF(m_pRec); return RecGetInt(m_pRec, nIdx); }
	virtual LPCTSTR	GetStr		(int nIdx)							{ CHECKF(m_pRec); return RecGetStr(m_pRec, nIdx); }
	virtual void	SetInt		(int nIdx, int nData)				{ CHECK(m_pRec); RecSetInt(m_pRec, nIdx, nData); }
	virtual void	SetStr		(int nIdx, LPCTSTR szData, int nSize)	{ CHECK(m_pRec); RecSetStr(m_pRec, nIdx, szData, nSize); }
	virtual __int64	GetInt64	(int nIdx)							{ CHECKF(m_pRec); return RecGetInt64(m_pRec, nIdx); }
	virtual void	SetInt64	(int nIdx, __int64 nData)			{ CHECK(m_pRec); RecSetInt64(m_pRec, nIdx, nData); }
	virtual void	ClearUpdateFlags	()							{ CHECK(m_pRec); RecClearUpdateFlags(m_pRec); }

protected:
	DbRecord*	m_pRec;
	IDatabase*	m_pDb;				NPC_GAMERECORD_DATA
};

class CGameConstRecord : public IRecord
{
public:
	static IRecord*	CreateNew(DbRecord* pRec)		{ CHECKF(pRec); CGameConstRecord* p = new CGameConstRecord; if(p) p->m_pRec = pRec; return p; }
protected:
	CGameConstRecord()			{}
	virtual ~CGameConstRecord()	{ FreeRecord(m_pRec); }
public:
	virtual IRecord*	CreateNewRecord(DWORD idNewKey = NEWKEY_NONE);
	virtual DWORD		InsertRecord()				{ ASSERT(!"CONST NOT SUPPORT"); return 0; }
	virtual bool		UpdateRecord(bool bFlag = true)	{ ASSERT(!"CONST NOT SUPPORT"); return false; }
	virtual bool		DeleteRecord(bool bFlag = true)	{ ASSERT(!"CONST NOT SUPPORT"); return false; }
	virtual	void		Release()					{ delete this; }

	virtual int		LoadInt		(LPCTSTR szField)					{ CHECKF(m_pRec); return RecGetIntByName(m_pRec, szField); }
	virtual void	SetInt		(LPCTSTR szField, int nData)		{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual void	LoadString	(char* szData, LPCTSTR szField, int nSize)		{ CHECK(m_pRec && szData && szField); const char* p = RecGetStrByName(m_pRec, szField); if(p) SafeCopy(szData, p, nSize); }
	virtual void	SetString	(LPCTSTR szField, LPCTSTR szData, int nSize)	{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual UINT	LoadUInt	(LPCTSTR szField)					{ return LoadInt(szField); }
	virtual void	SetUInt		(LPCTSTR szField, UINT nData)		{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual DWORD	LoadDWord	(LPCTSTR szField)					{ return LoadInt(szField); }
	virtual void	SetDWord	(LPCTSTR szField, DWORD nData)		{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual __int64	LoadInt64	(LPCTSTR szField)					{ CHECKF(m_pRec); return RecGetInt64ByName(m_pRec, szField); }
	virtual void	SetInt64	(LPCTSTR szField, __int64 nData)	{ ASSERT(!"Not support."); }
	virtual bool	AddInt		(LPCTSTR szField, int nData)		{ ASSERT(!"Not support."); return false; }

	virtual int		GetInt		(int nIdx)							{ CHECKF(m_pRec); return RecGetInt(m_pRec, nIdx); }
	virtual LPCTSTR	GetStr		(int nIdx)							{ CHECKF(m_pRec); return RecGetStr(m_pRec, nIdx); }
	virtual void	SetInt		(int nIdx, int nData)				{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual void	SetStr		(int nIdx, LPCTSTR szData, int nSize)	{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual __int64	GetInt64	(int nIdx)							{ CHECKF(m_pRec); return RecGetInt64(m_pRec, nIdx); }
	virtual void	SetInt64	(int nIdx, __int64 nData)			{ ASSERT(!"CONST NOT SUPPORT"); }
	virtual void	ClearUpdateFlags	()							{ ASSERT(!"CONST NOT SUPPORT"); }

protected:
	DbRecord*	m_pRec;
};

class CGameRecordset : public IRecordset
{
public:
	CGameRecordset(IDatabase* pDb)		{ m_pCursor = NULL; m_pDb = pDb; }
	bool	Create(std::vector<IRecord*>& setRec)		{ m_setRec = setRec; return MoveFirst(); }
	void	Destroy();
public:
	virtual IRecord*	CreateNewRecord(DWORD idNewKey = NEWKEY_NONE)		{ CHECKF(m_pCursor); return m_pCursor->CreateNewRecord(idNewKey); }
	virtual IRecord*	CreateNewConstRecord(DWORD idNewKey = NEWKEY_NONE)	{ CHECKF(m_pCursor); return m_pCursor->CreateNewConstRecord(idNewKey); }
	virtual	void		Release()					{ delete this; }
	NPC_GAMERECORDSET_MEMBERS
	virtual DWORD		InsertRecord()				{ CHECKF(m_pCursor); return m_pCursor->InsertRecord(); }
	virtual bool		UpdateRecord(bool bFlag = true)	{ CHECKF(m_pCursor); return m_pCursor->UpdateRecord(bFlag); }
	virtual bool		DeleteRecord(bool bFlag = true)	{ CHECKF(m_pCursor); return m_pCursor->DeleteRecord(bFlag); }
	virtual int		LoadInt		(LPCTSTR szField)					{ CHECKF(m_pCursor); return m_pCursor->LoadInt(szField); }
	virtual void	SetInt		(LPCTSTR szField, int nData)		{ CHECK(m_pCursor); m_pCursor->SetInt(szField, nData); }
	virtual UINT	LoadUInt	(LPCTSTR szField)					{ CHECKF(m_pCursor); return m_pCursor->LoadUInt(szField); }
	virtual void	SetUInt		(LPCTSTR szField, UINT nData)		{ CHECK(m_pCursor); m_pCursor->SetUInt(szField, nData); }
	virtual void	LoadString	(char* szData, LPCTSTR szField, int nSize)		{ CHECK(m_pCursor); m_pCursor->LoadString(szData, szField, nSize); }
	virtual void	SetString	(LPCTSTR szField, LPCTSTR szData, int nSize)	{ CHECK(m_pCursor); m_pCursor->SetString(szField, szData, nSize); }
	virtual DWORD	LoadDWord	(LPCTSTR szField)					{ CHECKF(m_pCursor); return m_pCursor->LoadDWord(szField); }
	virtual void	SetDWord	(LPCTSTR szField, DWORD nData)		{ CHECK(m_pCursor); m_pCursor->SetDWord(szField, nData); }
	virtual __int64	LoadInt64	(LPCTSTR szField)					{ CHECKF(m_pCursor); return m_pCursor->LoadInt64(szField); }
	virtual void	SetInt64	(LPCTSTR szField, __int64 nData)	{ CHECK(m_pCursor); m_pCursor->SetInt64(szField, nData); }
	virtual bool	AddInt		(LPCTSTR szField, int nData)		{ ASSERT(!"Not support."); return false; }

	virtual int		GetInt		(int nIdx)							{ CHECKF(m_pCursor); return m_pCursor->GetInt(nIdx); }
	virtual LPCTSTR	GetStr		(int nIdx)							{ CHECKF(m_pCursor); return m_pCursor->GetStr(nIdx); }
	virtual void	SetInt		(int nIdx, int nData)				{ CHECK(m_pCursor); m_pCursor->SetInt(nIdx, nData); }
	virtual void	SetStr		(int nIdx, LPCTSTR szData, int nSize)	{ CHECK(m_pCursor); m_pCursor->SetStr(nIdx, szData, nSize); }
	virtual __int64	GetInt64	(int nIdx)							{ CHECKF(m_pCursor); return m_pCursor->GetInt64(nIdx); }
	virtual void	SetInt64	(int nIdx, __int64 nData)			{ CHECK(m_pCursor); m_pCursor->SetInt64(nIdx, nData); }
	virtual void	ClearUpdateFlags	()							{ CHECK(m_pCursor); m_pCursor->ClearUpdateFlags(); }
public:
	virtual UINT		RecordCount()				{ return m_setRec.size(); }
	virtual bool		MoveNext();
	virtual bool		MoveFirst();
protected:
	virtual ~CGameRecordset()	{ Destroy(); }

protected:
	std::vector<IRecord*>			m_setRec;
	CGameRecord*					m_pCursor;
	std::vector<IRecord*>::iterator	m_iter;
	IDatabase*						m_pDb;
};

#endif
