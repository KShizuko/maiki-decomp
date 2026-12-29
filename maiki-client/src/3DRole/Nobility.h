#if !defined(AFX_NOBILITY_H__INCLUDED_)
#define AFX_NOBILITY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>
#include <string>

typedef struct
{
	__int64		i64Donation;
	int			nRank;
	int			nTitle;
}NobilityInfo;

struct NobilityRankInfo
{
	DWORD			dwData;
	std::string		strName;
	__int64			i64Data;
	DWORD			dwData20;
};

typedef std::vector<NobilityRankInfo>	VEC_NOBILITYRANK;

typedef struct
{
	DWORD		dwData0, dwData4, dwData8, dwData0C;
}NobilityInfo30;

struct NobilityInfo40
{
	std::string		strName;
	DWORD			dwData10;
};

typedef struct
{
	DWORD		dwData58;
	DWORD		dwBattle;
	DWORD		dwBegin;
	DWORD		dwDuration;
	DWORD		dwData68;
}NobilityBattleInfo;

typedef struct
{
	DWORD		dwData0, dwData4;
}NobilityInfo6C;

struct NobilityCastleInfo
{
	std::string		strName;
	std::string		strText;
	DWORD			dwData20;
	DWORD			dwData24;
};

struct NobilityCastleMapInfo
{
	std::string		strName;
	DWORD			dwData10;
	DWORD			dwData14;
	DWORD			dwData18;
	DWORD			dwData1C;
	DWORD			dwData20;
	DWORD			dwData24;
	DWORD			dwData28;
	DWORD			dwData2C;
	DWORD			dwData30;
};

class INobility
{
public:
	virtual void					Reserved0			()										= 0;
	virtual NobilityInfo*			GetInfo				()										= 0;
	virtual int						GetLastRank			()										= 0;
	virtual void					SetInfo				(const NobilityInfo* pInfo)				= 0;
	virtual void					Reset				()										= 0;
	virtual void					SendDataArrayD3		(DWORD dwData)							= 0;
	virtual void					SetData08			(DWORD dwData)							= 0;
	virtual DWORD					GetData08			()										= 0;
	virtual void					AddRank				(const NobilityRankInfo* pInfo)			= 0;
	virtual NobilityRankInfo*		GetRankByIndex		(int nIndex)							= 0;
	virtual int						GetRankAmount		()										= 0;
	virtual DWORD					GetData04			()										= 0;
	virtual void					SetData04			(DWORD dwData)							= 0;
	virtual void					QueryRank			(DWORD dwPage)							= 0;
	virtual void					ClearRank			()										= 0;
	virtual void					SetDataE0			(int nIndex, __int64 i64Data)			= 0;
	virtual __int64					GetDataE0			(int nIndex)							= 0;
	virtual BOOL					HasDataE0			()										= 0;
	virtual void					SendMsgNameA5		()										= 0;
	virtual void					SendDataArrayD6		(DWORD dwData)							= 0;
	virtual void					SendMsgNameA6		()										= 0;
	virtual void					AddZoomNum			(OBJID idRole, int nNum)				= 0;
	virtual void					ResetCastle			()										= 0;
	virtual NobilityInfo6C*			GetInfo6C			()										= 0;
	virtual void					SetInfo6C			(const NobilityInfo6C* pInfo)			= 0;
	virtual bool					TestHeroStatus62	()										= 0;
	virtual bool					TestHeroStatus63	()										= 0;
	virtual void					ShowBattle			()										= 0;
	virtual DWORD					GetData54			()										= 0;
	virtual void					SetData54			(DWORD dwData)							= 0;
	virtual void					SetBattle			(DWORD dwDuration, DWORD dwBattle, DWORD dwBegin, DWORD dwData68)	= 0;
	virtual NobilityBattleInfo*		GetBattleInfo		()										= 0;
	virtual void					SendMsgNameB2		()										= 0;
	virtual void					SendMsg1032Act10	()										= 0;
	virtual NobilityCastleInfo*		GetCastleInfo		()										= 0;
	virtual void					SetCastleInfo		(const NobilityCastleInfo* pInfo)		= 0;
	virtual NobilityInfo40*			GetInfo40			()										= 0;
	virtual void					SendMsg1032Act11	()										= 0;
	virtual void					SetInfo40			(const NobilityInfo40* pInfo)			= 0;
	virtual void					SendMsg1032Act0C	()										= 0;
	virtual NobilityInfo30*			GetInfo30			()										= 0;
	virtual void					SetInfo30			(const NobilityInfo30* pInfo)			= 0;
	virtual void					SendMsg1032Act12	()										= 0;
	virtual NobilityCastleMapInfo*	GetCastleMapInfo	()										= 0;
	virtual void					SetCastleMapInfo	(const NobilityCastleMapInfo* pInfo)	= 0;
	virtual void					PostCastleMap		()										= 0;
	virtual void					SendMsg1032Act06	()										= 0;
	virtual void					SendMsg1032Act05	(BYTE ucData)							= 0;
	virtual bool					IsCastleMapOwner	()										= 0;
	virtual void					SendMsg1032Act0B	(BYTE ucData)							= 0;
	virtual void					SendMsg1032Act07	()										= 0;
	virtual void					SendMsg1032Act09	(DWORD dwData)							= 0;
	virtual void					SendMsg1032Act08	(DWORD dwData, BYTE ucData)				= 0;
	virtual BYTE					GetDataD8			()										= 0;
	virtual void					SetDataD8			(BYTE ucData)							= 0;
};

class CNobility : public INobility
{
	friend struct NobilityProbe;
public:
	CNobility();
	virtual ~CNobility();

	static INobility*	GetInstance();

public:
	virtual void					Reserved0			();
	virtual NobilityInfo*			GetInfo				();
	virtual int						GetLastRank			();
	virtual void					SetInfo				(const NobilityInfo* pInfo);
	virtual void					Reset				();
	virtual void					SendDataArrayD3		(DWORD dwData);
	virtual void					SetData08			(DWORD dwData);
	virtual DWORD					GetData08			();
	virtual void					AddRank				(const NobilityRankInfo* pInfo);
	virtual NobilityRankInfo*		GetRankByIndex		(int nIndex);
	virtual int						GetRankAmount		();
	virtual DWORD					GetData04			();
	virtual void					SetData04			(DWORD dwData);
	virtual void					QueryRank			(DWORD dwPage);
	virtual void					ClearRank			();
	virtual void					SetDataE0			(int nIndex, __int64 i64Data);
	virtual __int64					GetDataE0			(int nIndex);
	virtual BOOL					HasDataE0			();
	virtual void					SendMsgNameA5		();
	virtual void					SendDataArrayD6		(DWORD dwData);
	virtual void					SendMsgNameA6		();
	virtual void					AddZoomNum			(OBJID idRole, int nNum);
	virtual void					ResetCastle			();
	virtual NobilityInfo6C*			GetInfo6C			();
	virtual void					SetInfo6C			(const NobilityInfo6C* pInfo);
	virtual bool					TestHeroStatus62	();
	virtual bool					TestHeroStatus63	();
	virtual void					ShowBattle			();
	virtual DWORD					GetData54			();
	virtual void					SetData54			(DWORD dwData);
	virtual void					SetBattle			(DWORD dwDuration, DWORD dwBattle, DWORD dwBegin, DWORD dwData68);
	virtual NobilityBattleInfo*		GetBattleInfo		();
	virtual void					SendMsgNameB2		();
	virtual void					SendMsg1032Act10	();
	virtual NobilityCastleInfo*		GetCastleInfo		();
	virtual void					SetCastleInfo		(const NobilityCastleInfo* pInfo);
	virtual NobilityInfo40*			GetInfo40			();
	virtual void					SendMsg1032Act11	();
	virtual void					SetInfo40			(const NobilityInfo40* pInfo);
	virtual void					SendMsg1032Act0C	();
	virtual NobilityInfo30*			GetInfo30			();
	virtual void					SetInfo30			(const NobilityInfo30* pInfo);
	virtual void					SendMsg1032Act12	();
	virtual NobilityCastleMapInfo*	GetCastleMapInfo	();
	virtual void					SetCastleMapInfo	(const NobilityCastleMapInfo* pInfo);
	virtual void					PostCastleMap		();
	virtual void					SendMsg1032Act06	();
	virtual void					SendMsg1032Act05	(BYTE ucData);
	virtual bool					IsCastleMapOwner	();
	virtual void					SendMsg1032Act0B	(BYTE ucData);
	virtual void					SendMsg1032Act07	();
	virtual void					SendMsg1032Act09	(DWORD dwData);
	virtual void					SendMsg1032Act08	(DWORD dwData, BYTE ucData);
	virtual BYTE					GetDataD8			();
	virtual void					SetDataD8			(BYTE ucData);

private:
	DWORD					m_dwData04;
	DWORD					m_dwData08;
	int						m_nLastRank;
	NobilityInfo			m_infoNobility;
	VEC_NOBILITYRANK		m_setRank;
	NobilityInfo30			m_info30;
	NobilityInfo40			m_info40;
	DWORD					m_dwData54;
	NobilityBattleInfo		m_infoBattle;
	NobilityInfo6C			m_info6C;
	NobilityCastleInfo		m_infoCastle;
	NobilityCastleMapInfo	m_infoCastleMap;
	BYTE					m_ucDataD8;
	__int64					m_i64DataE0[6];
};

INobility*	NobilityQuery	();

#endif
