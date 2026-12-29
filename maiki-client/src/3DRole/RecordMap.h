#if !defined(AFX_RECORDMAP_H__INCLUDED_)
#define AFX_RECORDMAP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <map>
#include <vector>
#include <string>

class CStateFlag
{
public:
	CStateFlag();
	~CStateFlag();

	static CStateFlag*	GetInstance();

public:
	virtual DWORD		CheckState		();
	virtual void		SetState		(DWORD dwState);
	virtual void		SetData08		(DWORD dwData);
	virtual DWORD		GetData08		();
	virtual void		Reset			();

private:
	DWORD	m_dwState;
	DWORD	m_dwData08;
};

CStateFlag*	StateFlagQuery	();

struct RecordMapInfo
{
	DWORD			dwData0;
	std::string		strName4;
	std::string		strName14;
	DWORD			dwData24;
	DWORD			dwData28;
};

typedef std::vector<RecordMapInfo>			VEC_RECORDMAPINFO;
typedef std::map<int, VEC_RECORDMAPINFO>	MAP_RECORDMAPINFO;

class IRecordMap
{
public:
	virtual void				AddRecordSet		(int nKey, const VEC_RECORDMAPINFO& setInfo)	= 0;
	virtual RecordMapInfo*		GetRecord			(int nKey, int nIndex)							= 0;
	virtual int					GetRecordAmount		(int nKey)										= 0;
	virtual BOOL				HasRecordSet		(int nKey)										= 0;
	virtual void				Clear				()												= 0;
};

class CRecordMap : public IRecordMap
{
public:
	CRecordMap();
	~CRecordMap();

	static IRecordMap*	GetInstance();

public:
	virtual void				AddRecordSet		(int nKey, const VEC_RECORDMAPINFO& setInfo);
	virtual RecordMapInfo*		GetRecord			(int nKey, int nIndex);
	virtual int					GetRecordAmount		(int nKey);
	virtual BOOL				HasRecordSet		(int nKey);
	virtual void				Clear				();

private:
	MAP_RECORDMAPINFO	m_mapRecord;
};

IRecordMap*	RecordMapQuery	();

typedef struct
{
	DWORD		dwData0;
	char		szName4[16];
	int			nData14;
	int			nData18;
}EntryMapInfo;

typedef std::vector<EntryMapInfo>			VEC_ENTRYMAPINFO;
typedef std::map<int, VEC_ENTRYMAPINFO>		MAP_ENTRYMAPINFO;

class IEntryMap
{
public:
	virtual void				AddEntry			(int nKey, const EntryMapInfo& info)	= 0;
	virtual VEC_ENTRYMAPINFO*	GetEntrySet			(int nKey)								= 0;
	virtual void				SendMsg2051Act1B	(DWORD dwData)							= 0;
	virtual void				SendMsg2051Act1E	(DWORD dwData)							= 0;
	virtual void				SendMsg2051Act20	(DWORD dwData)							= 0;
	virtual void				Clear				()										= 0;
	virtual bool				GetData14			()										= 0;
	virtual void				SetData14			(bool bData)							= 0;
};

class CEntryMap : public IEntryMap
{
public:
	CEntryMap();
	~CEntryMap();

	static IEntryMap*	GetInstance();

public:
	virtual void				AddEntry			(int nKey, const EntryMapInfo& info);
	virtual VEC_ENTRYMAPINFO*	GetEntrySet			(int nKey);
	virtual void				SendMsg2051Act1B	(DWORD dwData);
	virtual void				SendMsg2051Act1E	(DWORD dwData);
	virtual void				SendMsg2051Act20	(DWORD dwData);
	virtual void				Clear				();
	virtual bool				GetData14			();
	virtual void				SetData14			(bool bData);

private:
	MAP_ENTRYMAPINFO	m_mapEntry;
	bool				m_bData14;
};

IEntryMap*	EntryMapQuery	();

#endif
