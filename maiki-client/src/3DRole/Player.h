#if !defined(AFX_PLAYER_H__EF9F33AA_217F_4793_A28A_4F3C56254D27__INCLUDED_)
#define AFX_PLAYER_H__EF9F33AA_217F_4793_A28A_4F3C56254D27__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Role.h"
#include <deque>
#include <vector>
#include <string>
#include <list>
#include "EncryptData.h"
#include "ImageString.h"
#include "FDword.h"
using namespace std;

enum
{
		RANK_LEADER			= 100,
		RANK_ASSISTANT		= 90,
		RANK_SUBLEADER		= 80,
		RANK_SUBASSISTANT	= 70,
		RANK_TEAMLEADER		= 60,
		RANK_SAN			= 50,
		RANK_LIGHT			= 40,
		RANK_CROSS			= 30,
		RANK_NEWBIE			= 20,
		RANK_RESERVED		= 10,
		RANK_NONE			= 0,
};

typedef struct{
	char	szMate[_MAX_NAMESIZE];
	DWORD	dwForce,dwDexterity,dwConstitution, dwSpeed, dwHealth, dwSoul, dwXP, dwUnknownStat, dwMaxLife, dwMaxLifePercent;
	DWORD	dwProfession;
	DWORD	dwPhysicalForce;
	DWORD	dwMaxPhysicalForce;

	DWORD	dwAddPoint;
	DWORD	dwMedalSelect;
	int		nPotential;
	int		nRepute;
	int		nDeed;
	__int64	nExp;
	int		nPk;
	OBJID	idSyndicate;
	UCHAR	ucSyndicateSynRank;
	UCHAR	ucDataEB1;
	USHORT	usSyndicateRank;
	UINT	uiSyndicateLevel;
	int		nSyndicateProffer;
	UCHAR	ucDataEBC;
	DWORD	dwSyndicateFamer;
	char	szSyndicateLeader[_MAX_NAMESIZE];
	char	szDataED4[16];
	DWORD	dwData9C;
	__int64	i64SyndicateFund;
	DWORD	dwSyndicateEmoney;
	DWORD	dwSyndicatePopulation;
	DWORD	dwKoAmount;
	DWORD	dwVirtue;
	BOOL	bShowIcon;
	DWORD	dwMercenaryLevel;
	DWORD	dwMercenaryExp;
	DWORD	dwSelectHonorTitle;
	DWORD	dwDataC4;
	DWORD	dwExploit;
	DWORD	dwTutorLevel;
	int		dwTutorExp;
	UCHAR	ucF7C;
	DWORD	dwSyndicateRank;
	DWORD	dwDataDC;
	USHORT	usDataE0;
	CEncryptData dataLev;
	CEncryptData dataLife;
	CEncryptData dataMana;
	CEncryptData dataCurLife;
	CEncryptData dataCurMana;

	deque<CCommand> setCmd;
	vector<unsigned char>	setHonorTitle;
	vector<unsigned char>	setMedal;
}CPlayerInfo;

static_assert(offsetof(CPlayerInfo, dwProfession) == 0x38 && offsetof(CPlayerInfo, nExp) == 0x58 && offsetof(CPlayerInfo, dwSyndicateEmoney) == 0xA8 && offsetof(CPlayerInfo, dwSyndicateRank) == 0xDC && offsetof(CPlayerInfo, usDataE0) == 0xE4 && offsetof(CPlayerInfo, dataLev) == 0xE8 && offsetof(CPlayerInfo, dataLife) == 0x1AC && offsetof(CPlayerInfo, setCmd) == 0x4BC, "");

struct TimerCmdInfo {
	CCommand	cmd;
	DWORD		tmExecute;
	std::string	strEffect;
	std::string strSound;
};

typedef struct
{
	OBJID		id;
	USHORT		usStatus;
	char		szName[18];
	OBJID		setId18[5];
	OBJID		setId2C[5];
}PlayerLinkRec;

typedef struct
{
	PlayerLinkRec*	pRec;
	OBJID			idLink;
	USHORT			usData;
}PlayerDataDD8;

typedef struct
{
	short	sLevUp;
	short	sData2;
	int		nPercent;
	int		nExp;
	BYTE	ucData0C, ucNoExp;
	__int64	i64Sum;
}PlayerLevUpInfo;

class CCharmRank;
class CPlayer: public CRole
{
public:
	enum
	{
			_PLAYER_LIFE		= 1,
			_PLAYER_CURRENTLIFE = 15,
			_PLAYER_MANA		= 9,
			_PLAYER_CURRENTMANA	= 5,
	};
	enum
	{
		PROFSORT_MAGICIAN	=1, 
		PROFSORT_SOLDIER	=2, 
		PROFSORT_ARCHER		=3, 
	};
public:
	DWORD	GetData(DWORD dwDataType);
	virtual void		SetData(DWORD dwDataType, DWORD dwData);
public:
	virtual void	Show		(void* pInfo);
	virtual void	Process		(void* pInfo);

	virtual DWORD	SetCommand	(CCommand* pCommand);
	virtual void	AddActionEndEffect	(void);

	virtual DWORD			GetHonorTitleAmount();
	virtual const char*		GetHororTitle(int nIndex);
	virtual unsigned char	GetHororTitleIndex(int nIndex);
	virtual void			AddHororTitle(int nIndex);
	virtual DWORD			GetMedalAmount();
	virtual const char*		GetMedale(int nIndex);
	virtual unsigned char	GetMedaleIndex(int nIndex);
	virtual void			AddMedaleTitle(int nIndex);
	virtual DWORD	GetMercenaryLevel();
	virtual	void	SetMercenaryLevel(DWORD dwMercenaryLevel);
	virtual DWORD	GetMercenaryExp();
	virtual	void	SetMercenaryExp(DWORD dwMercenaryExp);
	virtual DWORD	GetSelectedHonorTitle();
	virtual	void	SetSelectedHonorTitle(DWORD dwSelectedTitle);
	virtual USHORT	GetDataE0();
	virtual void	SetDataE0(USHORT usData);
	DWORD	GetNobilityRank();
	void	SetNobilityRank(DWORD dwNobilityTitle, BOOL bEffect);

public:

public:
	CPlayer();
	virtual ~CPlayer();

	static	BOOL	s_bShowName;

	void	ShowSyndicate	(int nMinX = 0);
	void	ShowInfo		();
	void	ShowName		(int nMinX = 0);
	void	ShowLife		();
	void	SynTrack		(BOOL bMove = true);
	void	CreateMirror	(int nLook);
	void	DestroyMirror	();
	void	SetUcA0D		();
	void	SetRoleLock		(BOOL bLock)	{m_bMagicLock = bLock;}
	BOOL	IsRoleLock		()				{return m_bMagicLock;}
	void	SetDwBA4		(DWORD dw)	{m_dwBA4 = dw;}
protected:
	void	ApplyLifeCmd	(const LifeCmdInfo& info);
public:

	BOOL	IsSynLeader		()  { return (strcmp(this->GetSyndicateLeaderName(),this->GetName()) == 0);}
	BOOL	IsDead			()	{ return (this->GetStatus()&USERSTATUS_DIE) != 0; }
	BOOL	IsGhost			()	{ return (this->GetStatus()&USERSTATUS_GHOST) != 0; }

public:


	const CPlayerInfo* GetPlayerInfo() const {return &m_infoPlayer;}
	UCHAR	GetF7C() const {return m_infoPlayer.ucF7C;}

	void	SetTimerCommand	(CCommand& cmd, DWORD tmExecute, const char* pszEffect = NULL, const char* pszSound = NULL);
	void	ClrTimerCommand	(void);
	bool	ProcessTimerCommand	(void);
	DWORD	GetLastDamage	(void)	{return m_dwLastDamage;}
	void	SetLastDamage	(DWORD dwDamage)	{m_dwLastDamage = dwDamage;}

	DWORD	GetVirtue(){return m_infoPlayer.dwVirtue;}
	void	SetVirtue(DWORD dwVirtue){m_infoPlayer.dwVirtue = dwVirtue;}
	void	SetExploit(DWORD dwExploit){m_infoPlayer.dwExploit = dwExploit;}
	void	SetMaxLifePercent(DWORD dwPercent){m_infoPlayer.dwMaxLifePercent = dwPercent;}
	const char*	GetMate() const {return m_infoPlayer.szMate;}
	void	SetMate(const char* pszMate);
	void	AddDataDC(DWORD dwFlag);
	void	DelDataDC(DWORD dwFlag);
	DWORD	TestDataDC(DWORD dwFlag);
	

	virtual	DWORD	GetLife();
	virtual void	SetLife(DWORD dwLife);

	virtual	DWORD	GetCurLife();
	virtual	void	SetCurLife(int nLife);

	virtual	DWORD	GetCurMana();
	virtual	void	SetCurMana(int nMana);
	

	int		GetRepute() const {return m_infoPlayer.nRepute;}
	void	SetRepute(int nRepute) {m_infoPlayer.nRepute=nRepute;}

	int		GetDeed() const	{return m_infoPlayer.nDeed;}
	void	SetDeed(int nDeed) {m_infoPlayer.nDeed=nDeed;}

	__int64	GetExp() const;
	void	SetExp(__int64 nExp) {m_infoPlayer.nExp=nExp;}

	int		GetPk() const {return m_infoPlayer.nPk;}
	void	SetPk(int nPk) {m_infoPlayer.nPk=nPk; PostCmd(CMD_FLASHPK);}

	DWORD	GetLev() const	{return const_cast<CEncryptData&>(m_infoPlayer.dataLev).GetValue();}
	void	SetLev(DWORD dwLev) {m_infoPlayer.dataLev.SetValue(dwLev);}

	DWORD	GetForce() const {return m_infoPlayer.dwForce;}
	void	SetForce(DWORD dwForce) {m_infoPlayer.dwForce = dwForce;}
	void	SetConstitution(DWORD dwConstitution) {m_infoPlayer.dwConstitution = dwConstitution;}
	
	void	SetSpeed(DWORD dwSpeed) {m_infoPlayer.dwSpeed = dwSpeed;}
	DWORD   GetSpeed() {return m_infoPlayer.dwSpeed;}

	DWORD	GetHealth() const {return m_infoPlayer.dwHealth;}
	void	SetHealth(DWORD dwHealth) {m_infoPlayer.dwHealth = dwHealth;}

	virtual DWORD	GetSoul() const {return m_infoPlayer.dwSoul;}
	void	SetSoul(DWORD dwSoul) {m_infoPlayer.dwSoul = dwSoul;}

	virtual	DWORD	GetMana();
	virtual	void	SetMana(DWORD dwMana);

	DWORD	GetProfession() const {return m_infoPlayer.dwProfession;}
	BOOL	IsJump2(void);
	void	SetProfession(DWORD dwProfession) {m_infoPlayer.dwProfession = dwProfession;}

	DWORD	GetAddPoint() const {return m_infoPlayer.dwAddPoint;}
	void	SetAddPoint(DWORD dwAddPoint) {m_infoPlayer.dwAddPoint = dwAddPoint;}

	DWORD	GetMedalSelect() const {return m_infoPlayer.dwMedalSelect;}
	virtual void	SetMedalSelect(DWORD dwMedalSelect) {m_infoPlayer.dwMedalSelect = dwMedalSelect;}
	
	DWORD	GetXP() const {return m_infoPlayer.dwXP;}
	void	SetXP(DWORD dwXP) {m_infoPlayer.dwXP = __min(100, dwXP);}
	DWORD	GetUnknownStat() const {return m_infoPlayer.dwUnknownStat;}

	void	SetKoAmount(DWORD dwAmount)	{m_infoPlayer.dwKoAmount = dwAmount; m_dwKoScale = 100;}
	DWORD	GetKoAmount()	{return m_infoPlayer.dwKoAmount;}



	DWORD	GetProfessionSort	()	{ return (m_infoPlayer.dwProfession%1000)/10; }
	DWORD	GetProfessionLevel	()	{ return m_infoPlayer.dwProfession%10; }

	virtual DWORD GetMaxLife() const {return m_infoPlayer.dwMaxLife;}
	virtual void SetMaxLife(DWORD dwMaxLife) ;

	virtual void DoLevelUp();

	virtual void ReplaceStatus	(CRoleStatus dwStatus);
	virtual	void	SetSyndicateRank(USHORT usRank);

	OBJID	GetSydicateID(); 	
	void	SetSyndicateID(OBJID idSyndicate);
	USHORT	GetSyndicateRank();
	void	SetSyndicateProffer(int nSyndicateProffer);
	char*	GetSyndicate();
	char*	GetSubSyndicate();
	char*	GetSyndicateLeaderName();
	void	SetSyndicateLeaderName(char* pszLeader);
	__int64	GetSyndicateFund();
	void	SetSyndicateFund(__int64 i64Fund);
	DWORD	GetSyndicateEmoney();
	void	SetSyndicateEmoney(DWORD dwEmoney);
	char*	GetDataED4();
	void	SetDataED4(const char* pszData);
	char*	GetSynRankName();
	static char*	GetSynRankNameGroup(USHORT usRank, UCHAR ucType);
	static char*	GetRankName(USHORT usRank, UCHAR ucType);
	DWORD	GetSyndicatePopulation();
	void	SetSyndicatePopulation(DWORD dwPopulation);
	DWORD	GetPhysicalForce(){return __min(m_infoPlayer.dwPhysicalForce, m_infoPlayer.dwMaxPhysicalForce);}
	void	SetPhysicalForce(DWORD dwForce){m_infoPlayer.dwPhysicalForce = dwForce;}
	void	SetMaxPhysicalForce(DWORD dwMaxForce){m_infoPlayer.dwMaxPhysicalForce = dwMaxForce;}
	void	SetCryOut(char* pszStr, int nSeconds);
	void	AddProfessionalCoolposEffect(DWORD dwProfessional, BOOL bAllNosuch = true);
	
	BOOL	IsBaddy();

	void	AddMoneyEffect	(DWORD dwMoney);

	void	ProcessStatusEffect(CRoleStatus dwStatus);

	void	SetShowIcon(BOOL bShow){m_infoPlayer.bShowIcon = bShow;}
	BOOL	GetShowIcon(){return m_infoPlayer.bShowIcon;}

	
	void    SetDexterity(DWORD dwDexterity){m_infoPlayer.dwDexterity = dwDexterity;}
	void	SetPotential(int nPotential){m_infoPlayer.nPotential = nPotential;}

	DWORD   GetDexterity(){return m_infoPlayer.dwDexterity;}
	int		GetPotential(){return m_infoPlayer.nPotential;}

	void	SetPetOwnerId(OBJID idOwner) { m_infoPlayer.dwSyndicateRank = idOwner;}
	OBJID	GetPetOwnerId() {return m_infoPlayer.dwSyndicateRank;}

	void	SetSyndicateFamer(DWORD dwFamer);
	void	SetSyndicateSynRank(UCHAR ucSynRank)	{m_infoPlayer.ucSyndicateSynRank = ucSynRank;}
	UCHAR	GetSyndicateSynRank()	{return m_infoPlayer.ucSyndicateSynRank;}
	int		GetAttackTimes()	{return __max(0, m_nAttackTimes);}
	void	SetAttackTimes(int nTimes)	{m_nAttackTimes = nTimes;}
	void	SetIDWhoAttackMe(OBJID id);
	OBJID	GetIDWhoAttackMe()	{return m_idWhoAttackMe;}
	void	SetPetSocialAction(DWORD idAction, int nDir);
	void	SetUcF7C(UCHAR uc)	{m_infoPlayer.ucF7C = uc;}
	void	SetDataEBC(UCHAR uc)	{m_infoPlayer.ucDataEBC = uc;}
	UCHAR	GetDataEBC()	{return m_infoPlayer.ucDataEBC;}
	void	SetDataEB1(UCHAR uc)	{m_infoPlayer.ucDataEB1 = uc;}
	void	Set11A0(DWORD dw)	{m_dw11A0 = dw;}
	void	SetTutorLevel(DWORD dwLevel);
	void	SetTutorExp(int nExp);
	DWORD	GetTutorLevel();
	int		GetTutorExp();
	void	SetNpcTitle(const char* pszTitle);
	void	SetSyndicateLevel(UINT uiLevel);
	__int64	GetExpCapped();

protected:
	PlayerDataDD8	m_dataDD8;
	DWORD	m_dwNobilityRank;
	std::list< TimerCmdInfo > m_setCmdList;
	CCharmRank*	m_pDataDF4;
	BOOL	m_bMagicLock;
	UCHAR	m_ucB78;
public:
	__int64	m_i64ExpCap;
	int		m_nExpPercent;
	char	m_byB8C[4];
	DWORD	m_tmCryOut;
	char	m_byB94[4];
	OBJID	m_idWhoAttackMe;
	DWORD	m_dwTimeWhoAttackMe;
protected:
	int		m_nAttackTimes;
	DWORD	m_dwDataE24[4];
	DWORD	m_dwDataE34[4];
	DWORD	m_dwBA4;
	CPlayerInfo		m_infoPlayer;
	std::string		m_szCryOut;
	std::string		m_szNpcTitle;
	DWORD			m_dwKoScale;
	CImageString	m_objImgNumber;
	DWORD			m_dw1198;
	DWORD			m_dw119C;
	DWORD			m_dw11A0;
	IGame3DEffect*	m_pEffect11A4;
	IGame3DEffect*	m_pEffect11A8;
	IGame3DEffect*	m_pEffect13CC;
	IGame3DEffect*	m_pEffect13D0;
	IGame3DEffect*	m_pEffect11AC;
	int				m_nData13D8, m_nData13DC;
	DWORD			m_dwData13E0;

public:
	static HANDLE	s_hHeap;
	static UINT		s_uNumAllocsInHeap;

	static BOOL		IsValidPt	(void* p);

	void*	operator new		(size_t size) throw();
	void	operator delete		(void* p);
	void	SetData13E0			(DWORD dwData)	{m_dwData13E0 = dwData;}
	void	SetData1414			(UCHAR ucData)	{m_ucData1414 = ucData;}
	void	SetData13E8			(DWORD dwData);
	DWORD	GetData13E8			();
	void	SetData13F4			(const char* pszData);
	const char*	GetData13F4		();
	void	SetData1404			(const char* pszData);
	const char*	GetData1404		();
	void	Transform			(int nLook);
	void	ProcessDataE24		();
	void	BeginDataE40		();
	void	ShowDataE24			();
	void	SetDataE24			(DWORD dwData);
	void	SetDataE38			(DWORD dwData);
	void	ProcessDataE3C		();
	void	BeginDataE3C		();
	void	EndDataE3C			();
	int		GetNameOffset		();
	void	ResetInfo			();
	void	ClearDataDD8		();
	PlayerDataDD8*	GetDataDD8	();
	const char*	GetDataDD8Title	();
	void	SetDataDD8			(OBJID idLink, USHORT usData);
	void	ShowDataDD8			(int nMinX);
	bool	GetLevUpInfo		(int nExp, PlayerLevUpInfo* pInfo);
	CCharmRank*	GetCharmRank	()	{return m_pDataDF4;}
protected:
	CFDword*	m_pFD;
	DWORD		m_dwData13E8;
	CPlayer*	m_pObj11B4;
	DWORD		m_dwLastDamage;
	std::string	m_strData13F4;
	std::string	m_strData1404;
	UCHAR		m_ucData1414;
};

#endif
