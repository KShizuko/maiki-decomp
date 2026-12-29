#if !defined(MK_TOTEMGROUP_H)
#define MK_TOTEMGROUP_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "AutoLink.h"
#include "Myheap.h"
#include <vector>
#include <map>

const int	TOTEM_POLE_AMOUNT			= 64;
const int	TOTEM_POLE_MEMBER_MAX		= 50;
const int	TOTEM_BATTLE_LEV_ADD_MAX	= 6;
const int	TOTEM_REG_STAR_MIN			= 500;
const int	TOTEM_REG_LIMIT_LEV			= 130;

struct TOTEM_MEMBER
{
	OBJID	idUser;
	OBJID	idEudemon;
	DWORD	dwItemType;
	int		nStar;
	DWORD	dwCard;
	char	szEudName[_MAX_NAMESIZE];
	char	szUserName[_MAX_NAMESIZE];
};

struct TOTEM_BATTLE
{
	int		nTypeID;
	DWORD	dwBattle;
	DWORD	dwStar;
};

struct TOTEM_PREVIEW_INFO
{
	OBJID	idEudemon;
	int		nTypeID;
	int		nRank;
	BYTE	bEnable;
	BYTE	bRegLimit;
	int		nLowStar;
	int		nShare;
	int		nPost;
};

enum TOTEMADDDATA
{
	TOTEMADDDATA_ID=0,
	TOTEMADDDATA_TOTEM_TYPE,
	TOTEMADDDATA_SYNDICATE_ID,
	TOTEMADDDATA_BATTLE_ADD,
	TOTEMADDDATA_TIME_LIMIT,
};
char	szTotemAddTable[];
typedef	CGameData<TOTEMADDDATA, szTotemAddTable, szID>	CTotemAdd;

class CUser;
class CEudemon;
class CSyndicate;
#pragma pack(push, 4)
class CTotemGroup
{
public:
	CTotemGroup();
	virtual ~CTotemGroup();
	virtual ULONG	Release()				{ delete this; return 0; }
	static CTotemGroup*	CreateNew(PROCESS_ID idProcess)	{ CTotemGroup* ptr = new CTotemGroup; if(ptr) ptr->m_idProcess = idProcess; return ptr; }

public:
	bool	Create				(CSyndicate* pSyn);
	bool	AddMember			(const TOTEM_MEMBER* pMember, int* pPos, bool bCount);
	void	RebuildBattle		();
	void	ExpireAdds			(bool bUnused);

public:
	bool	Register			(CUser* pUser, OBJID idEudemon);
	bool	Unregister			(CUser* pUser, OBJID idEudemon, bool bByOther);
	bool	RemoveAllOfUser		(OBJID idUser, bool bByOther);
	void	OnStarUp			(CUser* pUser, CEudemon* pEudemon, int nPosition, int nPosUp);
	bool	OnEudemonChange		(CUser* pUser, CEudemon* pEudemon);
	bool	OpenPole			(int nTypeID, bool bUpdate);
	bool	OpenPoleByUser		(CUser* pUser, int nTypeID);
	bool	BattleAdd			(CUser* pUser, int nTypeID, int nAdd);
	bool	CheckRegister		(CUser* pUser, CEudemon* pEud, bool bQuery);
	int		CountOpenPoles		(bool bStarOnly);
	int		GetUserShare		(OBJID idUser);
	int		GetEudShare			(OBJID idEudemon, DWORD dwItemType);
	int		GetPoleSize			(int nIndex);
	TOTEM_MEMBER*	GetPoleEntry	(int nIndex, int nPos);
	TOTEM_MEMBER*	FindAnyPole		(OBJID idEudemon);
	TOTEM_MEMBER*	FindByEudemon	(CEudemon* pEudemon);
	int		GetBattleTotal		()			{ return m_nBattleTotal; }
	int		GetOpenCount		()			{ return m_nOpenCount; }

public:
	void	SendBattleSynchro	(CUser* pUser);
	void	SendMemberList		(CUser* pUser, int nPageNo, int nTypeID);
	void	SendBattleList		(CUser* pUser, int nPageNo, int nType);
	void	SendRegLimitFlag	(CUser* pUser);

protected:
	void	ClearAllPoles		();
	bool	InsertSorted		(int nTypeID, TOTEM_MEMBER* pInfo, int* pPos, bool bCount);
	bool	RemoveAt			(int nTypeID, int nPos, bool bNotify);
	TOTEM_MEMBER*	FindMember	(int nTypeID, OBJID idEudemon, int* pPos);
	TOTEM_MEMBER*	SetStar		(int nTypeID, OBJID idEudemon, int nStar, CUser* pUser);
	bool	MakeRoom			(int nTypeID, int nStar, DWORD dwCard, int* pLowStar);
	bool	RemoveByEudemon		(int nTypeID, OBJID idUser, OBJID idEudemon, bool bUnused, bool bByOther);
	bool	UnregisterAt		(int nTypeID, const TOTEM_MEMBER* pInfo, int nPos, bool bRecompute, bool bByOther);
	bool	ClearEudSyndicate	(OBJID idEudemon, OBJID idSyn);
	void	FreeBattleList		();
	bool	AddBattle			(int nTypeID, DWORD dwBattle, DWORD dwStar);
	bool	InsertBattle		(TOTEM_BATTLE* pBattle);
	bool	ResortBattle		(TOTEM_BATTLE* pBattle);
	bool	CalcBattle			(int nTypeID, DWORD* pBattle, DWORD* pStar);
	TOTEM_BATTLE*	FindBattle	(int nTypeID);
	void	Recompute			(int nTypeID, bool bBroadcast, bool bForce);
	int		TotalBattle			();
	bool	LoadAdd				(OBJID idSyn);
	bool	InsertAdd			(CTotemAdd* pData);
	bool	CreateAdd			(OBJID idSyn, int nTypeID, int nAddition, DWORD dwTimeLimit);
	CTotemAdd*	FindAdd			(int nTypeID);
	void	SendPreview			(CUser* pUser, const TOTEM_PREVIEW_INFO& infoPreview, bool bQuery);

public:
	static int		GetEudemonTypeOf	(int nType);
	static unsigned __int64	GetEnableMask	();
	static unsigned __int64	MaskEnable		(unsigned __int64 i64Mask);
	static int		GetRegLimit			(int nLev);
	static int		GetTotemTypeOfItem	(DWORD dwItemType);
	static int		GetTypeID			(DWORD dwItemType);
	static OBJID	GetTypeOfTypeID		(int nTypeID);
	static unsigned __int64	GetTypeMask		(int nTypeID);
	static unsigned __int64	GetTypeMaskOfType	(int nType);
	static bool		IsValidTypeID		(int nTypeID);
	static LPCTSTR	GetTypeName			(int nTypeID);
	static int		GetPosShare			(int nStar, int nPos);
	static DWORD	GetOpenCost			(int nOpenAmount);
	static DWORD	GetAddCost			(int nAdd);
	bool	IsEnableTypeID		(int nTypeID);
	bool	IsEnableType		(int nType);

protected:
	typedef	std::vector<TOTEM_MEMBER*>	MEMBER_SET;
	typedef	std::vector<TOTEM_BATTLE*>	BATTLE_SET;
	typedef	std::map<int, CTotemAdd*>	ADD_SET;
	MEMBER_SET&		QueryPole(int nPos);

	DWORD					m_dwPart2;
	int						m_nOpenCount;
	DWORD					m_dwPart76;
	unsigned __int64		m_i64EnableMask;
	CAutoLink<CSyndicate>	m_linkSyn;
	MEMBER_SET				m_setPole[TOTEM_POLE_AMOUNT];
	BATTLE_SET				m_setBattle;
	int						m_nBattleTotal;
	ADD_SET					m_setAdd;
	PROCESS_ID				m_idProcess;

	MYHEAP_DECLARATION(s_heap)
};
#pragma pack(pop)

#endif
