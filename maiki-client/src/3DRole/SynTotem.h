#if !defined(AFX_SYNTOTEM_H__INCLUDED_)
#define AFX_SYNTOTEM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <deque>
#include <map>
#include <string>
#include <vector>

struct SynTotemRank
{
	DWORD			dwData0;
	DWORD			dwData4;
	std::string		strName20;
	int				nData18;
	std::string		strName30;
	DWORD			dwData8;
};

struct SynTotemEudemon
{
	OBJID			idKey;
	std::string		strName;
	DWORD			dwData8;
	DWORD			dwDataC;
	BYTE			ucData18;
	DWORD			dwData10;
	DWORD			dwData14;
};

typedef struct
{
	OBJID			idItem;
	DWORD			dwData04;
	int				nData08;
	UCHAR			ucData0C;
	UCHAR			ucData0D;
	USHORT			usData0E;
	int				nData10;
	DWORD			dwData14;
	DWORD			dwData18;
}SynTotemItemInfo;

typedef struct
{
	OBJID			idItem;
	DWORD			dwData;
}SynTotemItemFlag;

typedef struct
{
	DWORD			dwData0, dwData4, dwData8;
}SynTotemData9C;

class CItem;

typedef std::vector<SynTotemRank>				VEC_SYNTOTEMRANK;
typedef std::vector<SynTotemEudemon>			VEC_SYNTOTEMEUDEMON;
typedef std::map<int, VEC_SYNTOTEMEUDEMON>		MAP_SYNTOTEMEUDEMON;
typedef std::deque<std::string>					DEQUE_SYNTOTEMMSG;
typedef std::deque<SynTotemItemInfo>			DEQUE_SYNTOTEMITEMINFO;
typedef std::vector<SynTotemItemFlag>			VEC_SYNTOTEMITEMFLAG;

class ISynTotem
{
public:
	virtual void			CheckBattleAdd		()									= 0;
	virtual void			AddMsg				(const std::string* pStr)			= 0;
	virtual SynTotemItemInfo*	GetItemInfo		()									= 0;
	virtual BOOL			HasItemFlag			(OBJID idItem, DWORD dwUnused)		= 0;
	virtual void			CheckItemFlag		()									= 0;
	virtual void			SetItemFlag			(OBJID idItem, DWORD dwData)		= 0;
	virtual void			AddItemInfo			(const SynTotemItemInfo* pInfo)		= 0;
	virtual void			SendMsg2058			(OBJID idItem)						= 0;
	virtual void			Reset				()									= 0;
	virtual int				GetDataE4			()									= 0;
	virtual void			SetDataE4			(int nData)							= 0;
	virtual void			SetDataE8			(int nData)							= 0;
	virtual void			Empty9				(DWORD dwData)						= 0;
	virtual void			Process				()									= 0;
	virtual void			AddRank				(const SynTotemRank* pInfo)			= 0;
	virtual SynTotemRank*	GetRank				(int nIndex)						= 0;
	virtual void			ClearRank			()									= 0;
	virtual int				GetRankAmount		()									= 0;
	virtual void			SendAction2670		(DWORD dwData, DWORD dwFirst)		= 0;
	virtual int				GetData94			()									= 0;
	virtual void			SetData94			(int nData)							= 0;
	virtual void			SendDataArrayCC		(DWORD dwData)						= 0;
	virtual void			SetData9C			(const SynTotemData9C* pData)		= 0;
	virtual SynTotemData9C*	GetData9C			()									= 0;
	virtual void			SendDataArrayCB		(OBJID idItem)						= 0;
	virtual void			SendAction2672		(DWORD dwData)						= 0;
	virtual void			SendAction2676		(DWORD dwFirst, DWORD dwData)		= 0;
	virtual void			SetDataA8			(DWORD dwData)						= 0;
	virtual void			SetDataAC			(DWORD dwData)						= 0;
	virtual DWORD			GetDataA8			()									= 0;
	virtual DWORD			GetDataAC			()									= 0;
	virtual int				GetDataB0			()									= 0;
	virtual void			SetDataB0			(int nData)							= 0;
	virtual int				GetActiveFund		()									= 0;
	virtual void			CheckItemInfo		()									= 0;
	virtual void			SendAction2679		(DWORD dwData, OBJID idUser)		= 0;
	virtual void			SendAction267A		(DWORD dwData, DWORD dwFirst, OBJID idUser)	= 0;
	virtual void			SetData98			(DWORD dwData)						= 0;
	virtual DWORD			GetData98			()									= 0;
	virtual void			SendAction266F		(DWORD dwData)						= 0;
	virtual void			AddEudemon			(int nKey, const SynTotemEudemon& info)	= 0;
	virtual void			ClearEudemon		(int nKey)							= 0;
	virtual void			ClearAllEudemon		()									= 0;
	virtual bool			HasEudemon			(int nKey)							= 0;
	virtual SynTotemEudemon*	FindEudemon		(int nKey, OBJID idKey)				= 0;
	virtual int				GetTotemPower		(USHORT usType)						= 0;
	virtual void			ResetRank			()									= 0;
};

class CSynTotem : public ISynTotem
{
public:
	CSynTotem();
	virtual ~CSynTotem();

	static ISynTotem*	GetInstance();

public:
	virtual void			CheckBattleAdd		();
	virtual void			AddMsg				(const std::string* pStr);
	virtual SynTotemItemInfo*	GetItemInfo		();
	virtual BOOL			HasItemFlag			(OBJID idItem, DWORD dwUnused);
	virtual void			CheckItemFlag		();
	virtual void			SetItemFlag			(OBJID idItem, DWORD dwData);
	virtual void			AddItemInfo			(const SynTotemItemInfo* pInfo);
	virtual void			SendMsg2058			(OBJID idItem);
	virtual void			Reset				();
	virtual int				GetDataE4			();
	virtual void			SetDataE4			(int nData);
	virtual void			SetDataE8			(int nData);
	virtual void			Empty9				(DWORD dwData);
	virtual void			Process				();
	virtual void			AddRank				(const SynTotemRank* pInfo);
	virtual SynTotemRank*	GetRank				(int nIndex);
	virtual void			ClearRank			();
	virtual int				GetRankAmount		();
	virtual void			SendAction2670		(DWORD dwData, DWORD dwFirst);
	virtual int				GetData94			();
	virtual void			SetData94			(int nData);
	virtual void			SendDataArrayCC		(DWORD dwData);
	virtual void			SetData9C			(const SynTotemData9C* pData);
	virtual SynTotemData9C*	GetData9C			();
	virtual void			SendDataArrayCB		(OBJID idItem);
	virtual void			SendAction2672		(DWORD dwData);
	virtual void			SendAction2676		(DWORD dwFirst, DWORD dwData);
	virtual void			SetDataA8			(DWORD dwData);
	virtual void			SetDataAC			(DWORD dwData);
	virtual DWORD			GetDataA8			();
	virtual DWORD			GetDataAC			();
	virtual int				GetDataB0			();
	virtual void			SetDataB0			(int nData);
	virtual int				GetActiveFund		();
	virtual void			CheckItemInfo		();
	virtual void			SendAction2679		(DWORD dwData, OBJID idUser);
	virtual void			SendAction267A		(DWORD dwData, DWORD dwFirst, OBJID idUser);
	virtual void			SetData98			(DWORD dwData);
	virtual DWORD			GetData98			();
	virtual void			SendAction266F		(DWORD dwData);
	virtual void			AddEudemon			(int nKey, const SynTotemEudemon& info);
	virtual void			ClearEudemon		(int nKey);
	virtual void			ClearAllEudemon		();
	virtual bool			HasEudemon			(int nKey);
	virtual SynTotemEudemon*	FindEudemon		(int nKey, OBJID idKey);
	virtual int				GetTotemPower		(USHORT usType);
	virtual void			ResetRank			();

private:
	void	UnlistItem	(CItem* pItem);

private:
	MAP_SYNTOTEMEUDEMON		m_mapEudemon;
	DEQUE_SYNTOTEMMSG		m_setMsg;
	DEQUE_SYNTOTEMITEMINFO	m_setItemInfo;
	VEC_SYNTOTEMEUDEMON		m_setData74;
	VEC_SYNTOTEMRANK		m_setRank;
	int						m_nData94;
	DWORD					m_dwData98;
	SynTotemData9C			m_data9C;
	DWORD					m_dwDataA8;
	DWORD					m_dwDataAC;
	int						m_nDataB0;
	DWORD					m_dwDataB4;
	VEC_SYNTOTEMITEMFLAG	m_setItemFlag;
	SynTotemItemInfo		m_infoItem;
	int						m_nDataE4;
	int						m_nDataE8;
	int						m_nDataEC;
	int						m_nDataF0;
};

ISynTotem*	SynTotemQuery	();

#endif
