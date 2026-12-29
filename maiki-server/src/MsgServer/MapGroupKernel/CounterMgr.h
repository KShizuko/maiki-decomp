#if !defined(MK_COUNTERMGR_H)
#define MK_COUNTERMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "TimeOut.h"
#include <map>
#include <vector>

enum COUNTERDATA
{
	COUNTERDATA_ID_=0,
	COUNTERDATA_TYPE,
	COUNTERDATA_REQ_DATA0,
	COUNTERDATA_REQ_DATA1,
	COUNTERDATA_AMOUNT,
};
char	szCounterTable[];
typedef	CGameData<COUNTERDATA, szCounterTable, szID>	CCounterData;

enum CONTROLDATA
{
	CONTROLDATA_ID_=0,
	CONTROLDATA_OPEN_FLAG,
	CONTROLDATA_TYPE0,
	CONTROLDATA_REQUIREMENT0,
	CONTROLDATA_TYPE1,
	CONTROLDATA_REQUIREMENT1,
	CONTROLDATA_TYPE2,
	CONTROLDATA_REQUIREMENT2,
};
char	szControlTable[];
typedef	CGameData<CONTROLDATA, szControlTable, szID>	CControlData;

struct COUNTERINFO
{
	WORD	wType;
	DWORD	dwData1;
	DWORD	dwData2;
	DWORD	dwData3;
};

class CCounterMgr
{
public:
	CCounterMgr();
	virtual ~CCounterMgr();
	void	Release()				{ delete this; }

public:
	bool	Create			();
	void	OnTimer			();
	bool	IsOpen			(OBJID idControl, bool bCheck, DWORD* pCount);

	void	EudStarUp		(DWORD idType, int nOldStar, int nNewStar);
	void	EudStarDown		(DWORD idType, int nStar);
	void	MemEudStarUp	(DWORD idType, int nOldStar, int nNewStar);
	void	MemEudAdd		(DWORD idType, int nStar);
	void	MemEudDel		(DWORD idType, int nStar);
	void	UserLevelUp4	(int nOldLev, int nNewLev);
	void	UserLevelDown4	(int nLev);
	void	UserLevelUp5	(int nOldLev, int nNewLev);
	void	UserEnter		(int nLev);
	void	UserLeave		(int nLev);
	void	AddKillCount	(DWORD idType);
	void	AddCounterValue	(DWORD idKey, DWORD nAdd);
	void	UserLevelUp		(int nOldLev, int nNewLev);
	void	EudemonStarUp	(DWORD idType, int nOldStar, int nNewStar);
	void	EudStarUpAll	(DWORD idType, int nOldStar, int nNewStar);
	void	EudStarDownAll	(DWORD idType, int nStar);
	void	MemEudStarUpAll	(DWORD idType, int nOldStar, int nNewStar);
	void	MemEudAddAll	(DWORD idType, int nStar);
	void	MemEudDelAll	(DWORD idType, int nStar);

protected:
	bool	CheckControl	(CControlData* pData, DWORD* pCount);
	bool	ParseControl	(CControlData* pData, COUNTERINFO* pReq);
	bool	ParseReq		(int nType, LPCTSTR lpcszReq, COUNTERINFO* pReq);
	bool	CheckReq		(COUNTERINFO info, DWORD* pCount);
	DWORD	GetCount		(COUNTERINFO info);
	bool	AddCounter		(CCounterData* pData);
	bool	AddControl		(CControlData* pData);
	bool	InitCounter		(COUNTERINFO info);
	DWORD	CountEudemon	(DWORD idClass, DWORD nStar);
	DWORD	CountUser		(int nLevel);
	void	ClearControls	();
	void	ClearCounters	();
	void	SaveAll			();
	DWORD	ItemTypeClass	(DWORD idType);

protected:
	typedef std::map<OBJID, CControlData*>	MAP_CONTROL;
	typedef std::map<DWORD, CCounterData*>	MAP_COUNTER;
	typedef std::map<DWORD, COUNTERINFO>	MAP_COUNTERINFO;
	typedef std::vector<CCounterData*>		VEC_COUNTER;
	typedef std::vector<COUNTERINFO>		VEC_COUNTERINFO;
	CTimeOut			m_tSave;
	MAP_CONTROL			m_setControl;
	VEC_COUNTER			m_setCounter4;
	VEC_COUNTERINFO		m_setCounter5;
	VEC_COUNTER			m_setCounter6;
	VEC_COUNTERINFO		m_setCounter7;
	MAP_COUNTER			m_setCounter2;
	MAP_COUNTERINFO		m_setCounter3;
	MAP_COUNTER			m_setCounter8;
};

#endif
