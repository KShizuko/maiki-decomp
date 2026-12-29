#if !defined(MK_FAMILY_H)
#define MK_FAMILY_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameObj.h"
#include "GameData.h"

enum FAMILYDATA
{
	FAMILYDATA_ID = 0,
	FAMILYDATA_family_name,
	FAMILYDATA_RANK,
	FAMILYDATA_LEADER_NAME,
	FAMILYDATA_LEADER_ID,
	FAMILYDATA_ANNOUNCE,
	FAMILYDATA_MONEY,
	FAMILYDATA_REPUTE,
	FAMILYDATA_amount,
	FAMILYDATA_ENEMY_FAMILY0_ID,
	FAMILYDATA_ENEMY_FAMILY1_ID,
	FAMILYDATA_ENEMY_FAMILY2_ID,
	FAMILYDATA_ENEMY_FAMILY3_ID,
	FAMILYDATA_ENEMY_FAMILY4_ID,
	FAMILYDATA_ALLY_FAMILY0_ID,
	FAMILYDATA_ALLY_FAMILY1_ID,
	FAMILYDATA_ALLY_FAMILY2_ID,
	FAMILYDATA_ALLY_FAMILY3_ID,
	FAMILYDATA_ALLY_FAMILY4_ID,
	FAMILYDATA_CREATE_DATE,
	FAMILYDATA_CREATE_NAME,
	FAMILYDATA_DEL_FLAG,
	FAMILYDATA_STAR_TOWER,
	FAMILYDATA_CHALLENGE_MAP,
	FAMILYDATA_FAMILY_MAP,
	FAMILYDATA_TRUCE,
};
char	szFamilyTable[];
typedef	CGameData<FAMILYDATA, szFamilyTable, szID>		CFamilyData;

#include <map>
#include "AutoLink.h"
#include "Myheap.h"
class CUser;	class CNetMsg;	class IRecordset;
const int	FAMILY_MBRANK_LEADER	= 100;
const int	FAMILY_MBRANK_MATE		= 50;
const int	FAMILY_MBRANK_MEMBER	= 10;
const int	FAMILY_MEMBER_LOAD		= 12;	const int	FAMILY_NEED_LEVEL = 50;	const int	FAMILY_ENEMY_MAX = 5;	const int	FAMILY_ALLY_MAX = 5;
const unsigned __int64	FAMILY_MONEY_MAX	= 0x7CE66C50E2840000;
struct MK_FAMILY_MEMBER
{	OBJID	idPlayer;	char	szName[16];	int		nRank;	};
struct MK_FAMILY_INFO
{	OBJID	id;	char	szName[16];	int	nRank;	OBJID	idLeader;	char	szLeader[16];	int	nRepute;
	__int64	i64Money;	int	nAmount;	DWORD	dwCreateDate;	char	szCreator[16];	};
class CFamily : public CGameObj
{
public:
	CFamily();	virtual ~CFamily();
	bool			IsMember(OBJID idUser);
	virtual OBJID	GetID()						{ CHECKF(m_pData); return m_pData->GetInt(FAMILYDATA_ID); }
	virtual ULONG	ReleaseByOwner()			{ delete this; return 0; }
	bool	AddInt(FAMILYDATA idx, int nData, bool b1, bool b2);	bool	SetInt(FAMILYDATA idx, int nData, bool b1, bool b2);	bool	AddInt64(FAMILYDATA idx, I64 i64Data, bool b1, bool b2);	bool	SetInt64(FAMILYDATA idx, I64 i64Data, bool b1, bool b2);
	LPCTSTR			GetStr(FAMILYDATA idx)		{ CHECKF(m_pData); return m_pData->GetStr(idx); }		LPCTSTR	GetName()	{ return GetStr(FAMILYDATA_family_name); }
	int				GetInt(FAMILYDATA idx)		{ CHECKF(m_pData); return m_pData->GetInt(idx); }
	I64				GetInt64(FAMILYDATA idx)	{ CHECKF(m_pData); return m_pData->GetInt64(idx); }
public:
	bool	Create				(IRecordset* pRes);
	bool	CreateRecord		(const MK_FAMILY_INFO* pInfo);
	void	SaveInfo			();
	int		GetMemberAmount		(bool bExceptMate);
	void	SyncAllMembers		();
	bool	SendFamilyToUser	(CUser* pUser);
	bool	LoadMembers			();
	bool	AddMember			(OBJID idPlayer, LPCTSTR szName, int nRank);
	bool	DelMember			(OBJID idPlayer);
	bool	AddMoney			(__int64 i64Money, bool bUpdate, bool bSync);
	I64		GetMoney			();
	bool	Dismiss				();
	bool	RemoveOfflineMember	(OBJID idPlayer);
	bool	QueryMember			(OBJID idPlayer, MK_FAMILY_MEMBER* pInfo);
	OBJID	QueryMemberByName	(LPCTSTR pszUserName, MK_FAMILY_MEMBER* pInfo);
	void	BroadcastMsg		(CNetMsg* pMsg, CUser* pExclude);
	void	BroadcastFamilyMsg	(LPCTSTR pszWords, CUser* pExclude);
	void	SendFamilyMsg		(CUser* pUser, LPCTSTR pszWords);
	void	BroadcastMemberChange(const MK_FAMILY_MEMBER* pInfo, CUser* pExclude, bool bJoin);
	bool	IsNormalMember		(OBJID idPlayer);
	bool	IsNormalMemberByName(LPCTSTR lpszName);
	bool	IsMateMemberByName	(LPCTSTR lpszName);
	bool	IsMateMember		(OBJID idPlayer);
	bool	AddMateMember		(CUser* pMember, CUser* pMate);
	bool	KickOutMateMember	(OBJID idMember, OBJID idMate, bool bKick);
	bool	MemberLeaveWithMate	(OBJID idMember, LPCTSTR szMate, bool bKick);
	OBJID	GetMapID			(int nIdx);
	void	SetMapID			(OBJID idMap, int nIdx, bool bUpdate, bool bSync);
	void	SyncMapID			(CUser* pUser);
	bool	GetInfo(MK_FAMILY_INFO* pInfo);	bool	SendMemberList(CUser* pUser);	bool	ChangeLeader(CUser* pOldLeader, CUser* pNewLeader);	int	AddMoneyLimit(__int64 i64Money, bool bUpdate, bool bSync);
	bool	IsMoneyFull();	bool	SetMemberInfo(const MK_FAMILY_MEMBER* pInfo);	bool	SetStr(FAMILYDATA idx, LPCTSTR pszStr, int nSize, bool bUpdate, bool bSync);	int	GetStarTower();	int	GetFightMapAttr();
	bool	SetAnnounce(CUser* pUser, LPCTSTR pszAnnounce);

public:
	void			SetProcessID(OBJID idProcess)	{ m_idProcess = idProcess; }
	CAutoLink<CFamily>&	QueryLink(const CAutoLink<CFamily>&)	{ return m_link; }

protected:
	CFamilyData*	m_pData;
	std::map<OBJID, MK_FAMILY_MEMBER>	m_mapMember;
	OBJID			m_idProcess;
	CAutoLink<CFamily>	m_link;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
