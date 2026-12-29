#if !defined(MK_EUDEMON_H)
#define MK_EUDEMON_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "AINpc.h"
#include "AutoLink.h"
#include "TimeOut.h"
#include "Myheap.h"
#include "ItemData.h"
#include "ItemType.h"
#include "Talent.h"
#include "EudemonRbnRqrSet.h"
#include <vector>

class CUser;
class CItem;
class CNetMsg;
class CTalent;
struct EUDGROW_INFO;
struct EUDEMON_ATTR_INFO;
struct SCORE_INFO;
struct EXPOFFER_INFO;
struct MK_UPLEV_INFO;

enum EUDEMON_INDEX
{
	EUD_BASE_ATK_MIN = 0,
	EUD_BASE_ATK_MAX,
	EUD_BASE_MAGIC_ATK_MIN,
	EUD_BASE_MAGIC_ATK_MAX,
	EUD_BASE_LIFE,
	EUD_BASE_NAME,
	EUD_BASE_DEFENSE,
	EUD_BASE_MAGIC_DEF,
	EUD_BASE_DODGE,
	EUD_BASE_ATK_SPEED,
	EUD_BASE_ABLE_MASK,
	EUD_BASE_OFFICIAL1,
	EUD_BASE_OFFICIAL2,
	EUD_BASE_OFFICIAL3,
	EUD_BASE_OFFICIAL4,
	EUD_BASE_OFFICIAL5,
	EUD_BASE_OFFICIAL6,
	EUD_BASE_OFFICIAL7,
	EUD_BASE_OFFICIAL8,
	EUD_BASE_OFFICIAL9,
	EUD_BASE_OFFICIAL10,
	EUD_BASE_OFFICIAL11,
	EUD_BASE_EXP_TYPE,

	EUDDATA_OFFSET				= 100,
	EUD_ID						= EUDDATA_OFFSET + EUDEMONDATA_ID,
	EUD_ITEMID,
	EUD_ORI_OWNER_NAME,
	EUD_NAME,
	EUD_RELATIONSHIP,
	EUD_PHYATK_GROW_RATE,
	EUD_MAGICATK_GROW_RATE,
	EUD_LIFE_GROW_RATE,
	EUD_PHYATK_GROW_RATE_MAX,
	EUD_MAGICATK_GROW_RATE_MAX,
	EUD_AVAILABLETIME,
	EUD_LIFE,
	EUD_STAR_LEV,
	EUD_PHY_ATK_MIN,
	EUD_PHY_ATK_MAX,
	EUD_MAGIC_ATK_MIN,
	EUD_MAGIC_ATK_MAX,
	EUD_CONTRACT_TIME,
	EUD_MAGIC_DEFENCE,
	EUD_LUCK,
	EUD_DAMAGE_TYPE,
	EUD_LEVEL,
	EUD_EXP,
	EUD_FIDELITY,
	EUD_TALENT1,
	EUD_TALENT2,
	EUD_TALENT3,
	EUD_SKILL_NUM_LIMIT,
	EUD_REBORN_TIMES,
	EUD_CARD_ID,
	EUD_TALENT4,
	EUD_TALENT5,
	EUD_INITIAL_PHY,
	EUD_INITIAL_MAGIC,
	EUD_INITIAL_DEF,
	EUD_INITIAL_LIFE,
	EUD_PHYDEF_GROW_RATE,
	EUD_MAGICDEF_GROW_RATE,
	EUD_METE_LEV,
	EUD_CHKSUM,
	EUD_ITEM_TYPE,
	EUD_OWNERID,
	EUD_PLAYERID,
	EUD_POSITION,
	EUD_SYNDICATE_ID,
	EUD_PLUNDER,
	EUD_REBORN_DAY,
	EUD_REBORN_LIMIT_ADD,
	EUD_CINNABAR,
};
enum { EVO_FIRST_LEVEL = 1, EVO_SECOND_LEVEL = 2 };
const int	TALENT1_POSITION	= 0;
const int	TALENT5_POSITION	= 4;

struct TALENTGAIN_INFO
{
	int		nKind;
	int		idTalent;
	int		nPart32;
};

struct EUD_CHART_INFO
{
	BYTE	setRank[17];
	BYTE	ucBestType;
	BYTE	ucBestRank;
	BYTE	ucOfficialRank;
};

WORD	GetEudemonRebornLimit(OBJID idType);
void	EudemonGrowNotice(CUser* pUser, EUDGROW_INFO* pInfo);
int		CalcGrowGrade(int nGrow1, int nGrow2, int nGrow3);

class CEudemonItem
{
public:
	int		GetData(int nIdx)	{ return m_pEudemon->GetInt((EUDEMONDATA)nIdx); }
	CEudemonItem(CItem* pItem)
	{ CHECK(pItem); m_pItem = pItem; m_pEudemon = pItem->QueryEudemonData(); }
protected:	CItem*	m_pItem;	CEudemonData*	m_pEudemon;
};
class CEudemon : public CMonster
{
	friend void	EudemonGrowNotice(CUser* pUser, EUDGROW_INFO* pInfo);	friend class CNewTrainMgr;	friend class CUser;	friend class CCombineRole;
protected:
	CEudemon();
	virtual ~CEudemon();
public:
	static CEudemon*	CreateNew()		{ return new CEudemon; }
	virtual void		ReleaseByOwner()		{ delete this; }
	CAutoLink<CEudemon>&	QueryLink(const CAutoLink<CEudemon>&)	{ return m_linkEud; }

public:
	virtual LPCTSTR	GetName()			{ return GetStr(EUD_NAME); }
	virtual I64		GetExp()			{ return GetInt64(EUD_EXP); }
	virtual DWORD	GetLev()			{ return GetInt(EUD_LEVEL); }
	virtual DWORD	GetLife()			{ return GetInt(EUD_LIFE); }
	virtual DWORD	GetDdg()			{ return GetInt(EUD_BASE_DODGE) / 100; }
	virtual int		GetLuck()			{ return GetInt(EUD_LUCK); }
	virtual int		GetEudemonQueryA	()		{ return GetInt(EUD_BASE_EXP_TYPE); }
	virtual DWORD	GetFidelity()		{ return GetInt(EUD_FIDELITY) / 100; }
	virtual void	AddCurrLife(int nAddLife, DWORD dwData);
	virtual	DWORD	GetInterAtkRate		();
	virtual bool	QueryObj(OBJID idObjType, void** ppv);
	virtual int		EudemonActionA		(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4);
	virtual int		EudemonActionB		(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4);
	virtual int		EudemonActionC		(DWORD dw0);
	virtual void	AwardBattleExp		(__int64 i64Exp, bool bGemEffect=true, DWORD dwData=0);
	virtual bool	SendMsg(CNetMsg* pMsg);
	virtual bool	SetAttackTarget(IRole* pTarget = NULL);
	virtual void	BeKill(IRole* pTarget = NULL);
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo);
	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false);
	virtual bool	CheckCrime(IRole* pRole);
	virtual bool	UpdateBroadcastSet(bool bClearSet = false);
	virtual void	SendShow(IRole* pRole);
	virtual int			GetPosX();
	virtual int			GetPosY();
	virtual CGameMap*	GetMap();
	virtual DWORD		GetLevTotal(DWORD dwFlags);
	virtual DWORD		GetLevAddition(DWORD dwFlags);
	virtual DWORD		GetMaxLife(DWORD dwFlag);
	virtual DWORD		GetMinAtk();
	virtual DWORD		GetMaxAtk();
	virtual DWORD		GetMgcMinAtk();
	virtual DWORD		GetMgcMaxAtk();
	virtual DWORD		GetDef();
	virtual DWORD		GetMagicDef();
	virtual bool		IsAlive();
	virtual bool		IsEvil();
	virtual int			GetAdjustData(int nData);
	virtual int			GetTypeDataByIndex(int nIndex);
	virtual void		OnTimer(time_t tCurr, int* pTimerState);
	virtual bool		MoveToward(int nDir, bool bSync = true);
	virtual void		TransPos(int nPosX, int nPosY);
	virtual void		JumpPos(int nPosX, int nPosY);
	virtual bool		SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction);
	virtual void		ActiveTransPos(int nPosX, int nPosY);
	virtual bool		SendSelfToBlock();
	virtual void		SelfRoleAction(DWORD dw0, DWORD dw1, DWORD dw2);
	virtual bool		IsEudemonEquipQuery();
	virtual void		EudemonEquipAction();
	virtual int			MagicTypeAction(OBJID idMagicType, DWORD dw1, DWORD dw2, DWORD dw3);

public:
	int			GetInt(int idx);
	LPCTSTR		GetStr(int idx);
	void		SetInt(int idx, int nData, bool bUpdate = false);
	__int64		GetInt64(int idx);
	void		SetInt64(int idx, __int64 i64Data, bool bUpdate = false);
	void		SetGrowInt(int idx, int nData, bool bUpdate = false);
	void		RepairGrow();
	static bool	CheckGrow(OBJID idType, EUDEMON_ATTR_INFO* pInfo, int nArg);
	bool		IsPart12()			{ return m_bPart12 != 0; }	bool IsPart29() { return m_bPart29 != 0; }	OBJID GetTrainMagicType() { return m_dwPart30; }	OBJID GetTrainTargetId() { return m_dwPart31; }
	bool		IsPart28()			{ return m_bPart28 != 0; }
	bool		IsShowAsOwner()		{ return m_bPart17 != 0; }
	EUD_CHART_INFO*	QueryChartInfo()	{ return &m_infoChart; }
	BYTE		GetBestChartRank()	{ return m_infoChart.ucBestRank; }
	CEudemonData*	QueryEudemonData()	{ CHECKF(m_pEudemonData); return m_pEudemonData; }
	CItem*		QueryItem()			{ CHECKF(m_pItem); return m_pItem; }
	OBJID		GetItemType()		{ CHECKF(m_pItem); return m_pItem->GetInt(ITEMDATA_TYPE); }
	CTalent*	QueryTalent()		{ CHECKF(m_pTalent); return m_pTalent; }
	TALENT_INFO*	QueryTalentInfoBySort(int nSort)	{ CHECKF(m_pTalent); return m_pTalent->GetTalentInfoBySort(nSort); }
	CItem*		QueryEudemonItem()	{ return QueryItem(); }

public:
	virtual OBJID	GetItemID()			{ CHECKF(m_pItem); return ((CItem*)m_pItem)->GetID(); }
	virtual OBJID	GetID()				{ CHECKF(m_pEudemonData); return m_pEudemonData->GetID(); }
	virtual int		GetInitAtkMin();
	virtual int		GetInitAtkMax();
	virtual int		GetInitMgcAtkMin();
	virtual int		GetInitMgcAtkMax();
	virtual int		GetInitDef();
	virtual int		GetInitMgcDef();
	virtual int		GetInitLife();
	virtual DWORD	GetDefRaw();
	virtual DWORD	GetContractTime()	{ return GetInt(EUD_CONTRACT_TIME); }
	virtual DWORD	GetMagicDefRaw();
	virtual void	SetLev(int nLev, bool bUpdate, bool bQuiet);
	virtual int		GetTalent1()		{ return GetInt(EUD_TALENT1); }
	virtual int		GetTalent2()		{ return GetInt(EUD_TALENT2); }
	virtual int		GetTalent3()		{ return GetInt(EUD_TALENT3); }
	virtual int		GetTalent4()		{ return GetInt(EUD_TALENT4); }
	virtual int		GetTalent5()		{ return GetInt(EUD_TALENT5); }
	virtual void	SendInfo(IRole* pRole);
	virtual int		GetPart36()			{ return 0; }
	virtual bool	IsPart37(DWORD dw0)	{ return false; }
	virtual bool	IsPart38(DWORD dw0, DWORD dw1)	{ return false; }
	virtual bool	IsPart39()			{ return m_pBaseData->GetID() % 10 == 2; }

public:
	bool		Create(PROCESS_ID idProcess, CUser* pOwner, CItem* pItem, int nMode = 0);
	static bool	Hatch(CUser* pUser, CItem* pItem, bool bSendMsg);
	int			GetGrowGrade();
	int			AwardHitExp(IRole* pTarget, int nRawExp, bool bAward, DWORD dwData);
	int			AwardKillExp(IRole* pAtker, IRole* pTarget, bool bAward, DWORD dwData);
	int			AwardTeamShareExp(IRole* pTarget, int nExp);
	int			AwardTeamShareKill(IRole* pAtker, IRole* pTarget, int nExp, EXPOFFER_INFO* pInfo);
	void		AwardTeamShareTotal();
	void		AwardOwnerXpShareExp(DWORD dwExp);
	bool		IsCallOutEnable();
	bool		CallOut(int nPosX, int nPosY);
	void		Reborn(bool bFlag);
	bool		CallBack();
	void		SynchroAttrib(int nAttr, int nData);
	void		SynchroExp(int nAttr);
	void		SendAllAttrib(CUser* pUserTarget, int nQueryType, bool bAll);
	void		SendAllAttrib(bool bAll);
	void		UpLevel();
	void		AwardExp(__int64 i64Exp);
	void		SendFeedTimes();
	int			GetFeedTimes();
	bool		SetFeedTimes(int nTimes);
	bool		FillExp(int nExp, MK_UPLEV_INFO* pAdjust, int nMaxLev, bool bCheckFatigue);	bool CalcExpPointAdjust(int nExp, MK_UPLEV_INFO* pAdjust, int nMaxLev = 0, bool bCheckFatigue = true)	{ return FillExp(nExp, pAdjust, nMaxLev, bCheckFatigue); }
	bool		UseExpItem(OBJID idItem, MK_UPLEV_INFO* pAdjust);
	bool		Feed(OBJID idItem);
	bool		UseExpBall(OBJID idItem);
	bool		UseExpBall2(OBJID idItem);
	bool		UseExpCrystal(OBJID idItem);
	bool		FeedByEmoney(int nType);	bool	UseExpSpar(OBJID idItem);
	bool		FillExpByAdjust(MK_UPLEV_INFO* pAdjust, int nMaxLev = 0);
	static void	SetEvolveLevel(CItem* pItem, int nLevel);
	static int	GetEvolveLevel(CItem* pItem);
	int			GetEvolveLevel();
	void		ChangeEvolve(int nLevel);
	bool		IsEvolveEnable(int nLevelEvoTo);
	bool		Evolve(int nLevelEvoTo);
	void		Mutate(bool bNotice);
	void		MutateNotice();
	bool		KeepTalent(int idx);
	bool		KeepSkill(OBJID idSkillType);

public:
	void		AddBroodTimes();
	bool		CanSacrificeTo(CEudemon* pSacrifice);
	bool		IsKindMatch(CEudemon* pSacrifice);
	bool		IsKindMatchAttr(CEudemon* pSacrifice, int nAttr);
	bool		RebuildVice(CEudemon* pSacrifice);
	bool		SwapCard(CEudemon* pOther);
	bool		RebuildMainLuck(CEudemon* pSacrifice);
	bool		LuckCompose(OBJID idGem);
	bool		RebuildMainInit(CEudemon* pSacrifice);
	void		GetRebornRqr(int* pSacrificeLev, int* pStarLev, int* pFidelity, int* pDmgType);
	bool		RebuildReborn(CEudemon* pSacrifice);
	int			RandGrowRate(int nRate1, int nRate2, int nPercent, int nUnused, int* pStar, int nMode);
	static int	RandStar();
	bool		RerollGrowRates(int nBonus, int nMode, int nQueryType);
	bool		TransferViceGrowRates(CEudemon* pSacrifice);
	static void	FormatStarText(char* pszBuf, LPCTSTR szOwner, LPCTSTR szEudemon, int nStar);
	void		ResetLevel(bool bAddRebornTimes, bool bKeepMaxMete);
	CRbnRqrData*	QueryRebornRqr();
	CRbnRqrData*	QueryRbnRqr(int nRate);
	void		RebuildNotSupport();
	void		AddFidelity(int nAdd, bool bUpdate);
	bool		IsOriOwner(CUser* pUser);
	int			SetPos(OBJID idMap, int nPosX, int nPosY);
	void		ApplyTalents(int nMode);
	void		ApplyTalent(int nTalent, int nMode);
	int			TalentToOwnerStatus(int nTalent);
	void		AttachOwnerTalentStatus(int nTalent);
	void		DetachOwnerTalentStatus(int nTalent);
	float		GetRebornProgress();
	void		AddRebornProgress(float fAdd);
	bool		IsUniversal();
	bool		IsKind42or52();
	bool		IsRebornOrEvolved();
	int			GetStarLevel();
	void		FillAttrInfo(EUDEMON_ATTR_INFO* pInfo);
	int			CalcStarLev(SCORE_INFO* pScore, bool bUpdate);
	bool		SetTalent(BYTE nTalent, int nPosition);
	static bool	RollTalentGain(TALENTGAIN_INFO* pInfo, OBJID idGainType, int nArg);
	static int	WeightedPick(std::vector<int>* pSet, int nTotal);
	static bool	RollTalentGainByRank(TALENTGAIN_INFO* pInfo, int nTalentPos, OBJID idType, int nDamageType);
	static bool	GainTalent(TALENTGAIN_INFO* pInfo, CUser* pUser, CItem* pItem);
	static int	GetTalentPosByIndex(int nIndex);
	bool		FillTalentHole();
	static int	CollectTalentTypes(std::vector<int>* pSet, OBJID idEudType, int nDamageType, int nRank);
	static bool	RollTalentHole(int* pInfo, int nHole, OBJID idType, int nRebornTimes);
	static bool	OpenTalentHole(int* pInfo, CUser* pUser, CItem* pItem);
	void		JoinChart(int nType, int nRank);
	bool		CancelOfficialChart(int nType);
	void		RecalcBestChart();
	int			GetChartRank(int nType);
	int			GetStarRankValue();
	void		SendChartInfo(CUser* pUser, bool bForce);
	DWORD		CalcChksum();
	void		SetRelationBits(DWORD dwBits, bool bUpdate);
	void		ClearRelationBits(DWORD dwBits, bool bUpdate);
	bool		IsHaveOperatorAble(int nType);
	bool		IsOwnerTopEudemon();
	bool		SetSyndicateID(OBJID idSyn, bool bUpdate, bool bSend);
	bool		CanRide();
	OBJID		GetOwnerID();
	int			GetRebornLimit();
	void		AutoBindSoulContract();
	void		SyncLife(bool bSend);
	bool		CanAddCinnabar();	bool	IsFreeForCinnabar();	bool	AddCinnabar(OBJID setIdEudemon[], int nAmount);
	static bool	CinnabarNext(int nCinnabar, int* pNext);	static bool	CinnabarBonus(int nCinnabar, int n99, int n98, int nStar99, int nStar98, int n98Star12, int n98Star19);	bool	IsKind99();	bool	IsKind98();
	void		AddLuck(int nValue);
	BYTE		GetTalent(int nPosition)	{ CHECKF(nPosition >= TALENT1_POSITION && nPosition <= TALENT5_POSITION); return GetInt(nPosition <= 2 ? EUD_TALENT1 + nPosition : EUD_SKILL_NUM_LIMIT + nPosition); }
	bool		ForgetTalent(OBJID idType)	{ CHECKF(m_pTalent); return m_pTalent->ForgetTalent(idType); }

protected:
	int					m_nPart25;
	int					m_nPart24;
public:
	int					m_nPart26;
protected:
	int					m_nPart27;
	float				m_fRebornProgress;
	std::vector<DWORD>	m_setPart34;
	std::vector<DWORD>	m_setPart35;
	int					m_nTalentBonus[5];
	CAutoLink<CEudemon>	m_linkEud;
	BYTE				m_bPart17;
	CEudemonData*		m_pEudemonData;
	CItemTypeData*		m_pBaseData;
	CAutoLink<CItem>	m_pItem;
	BYTE				m_bPart12;
	BYTE				m_bPart23;
	CTalent*			m_pTalent;
	CTimeOut			m_tFidelity;
	CTimeOut			m_tIncLife;
	EUD_CHART_INFO		m_infoChart;
	CTimeOut			m_tSaveRecord;
	CTimeOut			m_tChksum;
	BYTE				m_ucPart22;
	BYTE				m_bPart28;
	BYTE				m_bPart29;
	DWORD				m_dwPart30;
	DWORD				m_dwPart31;
	DWORD				m_dwPart40;

	MYHEAP_DECLARATION(s_heap)
};

#endif
