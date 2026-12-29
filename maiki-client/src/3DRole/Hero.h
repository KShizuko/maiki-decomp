#if !defined(AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_)
#define AFX_HERO_H__E1E1F17C_8E9A_439A_B54A_E7A6D3213111__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "NetworkDef.h"
#include "Player.h"
#include "Pet.h"
#include "Friend.h"
#include "Enemy.h"
#include "Item.h"
#include "Trade.h"
#include "Package.h"
#include "Bank.h"
#include "WeaponSkill.h"
#include "TaskDialog.h"
#include "Team.h"
#include "Professional.h"
#include "Magic.h"
#include "MyTimer.h"
#include "ImageString.h"
#include "Booth.h"
#include "BoothManager.h"
#include "Bulletin.h"
#include "Dummy.h"
#include "DiceManager.h"
#include "Check.h"
#include "CombatRegion.h"
#include "SchoolMember.h"
#include "LifeSkill.h"
#include <list>
#include <map>
#include <string>
#include <vector>
const int _MAGIC_DECDELAY_PER_LEVEL		= 100;
const int _MAGIC_DELAY					= 600;
const int _MAX_FRIEND_AMOUNT	= 50;
const int _MAX_HEROITEM			= 40;
enum {PACKAGE_BAG=0, PACKAGE_PET=1, PACKAGE_EGG=2, PACKAGE_SOUL=3};
const int _POWERCOST_JUMP		= 10;	class IPkGame; class ISynTotem; class IMonsterFace; class CDefShare; class CMateInTeam; class IQuiz; class CPotencyShare; class CSysTip; class CAutoRun; class CSynPrompt; class CAntiAddiction; class CStateFlag; class IRecordMap; class IEntryMap; class INobility; class CInstruct; class ITeamSearch; class C3DMapEffect;
typedef struct {
	BYTE	bData00;
	BYTE	bPad01[3];
	DWORD	dwData04;
	DWORD	dwData08;
	DWORD	dwData0C;
	DWORD	dwData10;
	DWORD	dwData14;
	DWORD	dwData18;
	BYTE	bData1C;
	BYTE	bData1D;
	BYTE	bPad1E[2];
	DWORD	dwData20;
	DWORD	dwData24;
	DWORD	dwData28;
	DWORD	dwData2C;
} HERO_RECORD1C04;
enum{
	_ANNOUNCE_ISSUE = 0,
		_ANNOUNCE_CHECK,
			_ANNOUNCE_SLEF_CHECK,
				_ANNOUNCE_USER_INFO,
					_ANNOUNCE_CANCEL,
};
typedef struct {
	OBJID idAnnounce;
	char szTitle[32];
}ST_ANNOUNCE_TITLE;
enum{
	CHECK_BY_INDEX,
		CHECK_BY_ID,
			CHECK_BY_OWNER,
};
#include <deque>
typedef deque<ST_ANNOUNCE_TITLE*> DEQUE_ANNOUNCE;	class CContactPerson;	typedef deque<CContactPerson*> DEQUE_CONTACT;
typedef struct {
	int				usType;
	OBJID			idAnnounce;
	OBJID			user_id;
	int				level;
	int				teacher_level;
	int				profession;
	string			szName;
	string			szTitle;
	string			szDesc;
}AnnounceInfo;
enum
{
	RELATION_TEACHER = 1,
		RELATION_STUDENT,
		  RELATION_STUDENTOFSTUDENT,
};
typedef struct
{
	DWORD	dwIndex;
	OBJID	idSkill;
	OBJID	idMagic[4];
	DWORD	dwDelay;
	DWORD	dwMpCost;
	DWORD	dwPotential;
}CombieSkillInfo;
enum {
	_WANT_PK		= 0,
		_WANT_ITEM		= 1,
			_WANT_EUDEMON	= 2,
};
const int _MAX_PRIZE = 5;
enum {
		TASKLIST_NONE = 0,
		TASKLIST_UNACCEPTED,
		TASKLIST_ACCEPTED,
		TASKLIST_COMPLETED,
		TASKLIST_MYTASK,
};
typedef struct
{
	OBJID idTask;
	UCHAR ucReqLev;
	char szTitle[32];
}ST_TASK_TITLE;
typedef deque<ST_TASK_TITLE*> DEQUE_PLAYERTASK;
typedef struct
{
	union {
		OBJID idItem;
		struct {
			OBJID idItemType;
			USHORT usDurability;
			UCHAR ucAddition;
			UCHAR ucDegree;
		};
	};
}ST_PLAYERTASK_ITEM;
typedef struct
{
	OBJID idTask;
	DWORD dwDurability;
	UCHAR ucAddition;
	UCHAR ucDegree;
	DWORD	dwMoney;
	UCHAR	ucType;
	UCHAR	ucRankReq;
	ST_PLAYERTASK_ITEM infoItem[_MAX_PRIZE];
	string strName;
	string strDesc;
	string strWant;
}TaskInfo;
enum {_DEL_PT = false, _DEL_OBJ = true};
enum {PKMODE_FREE=0, PKMODE_MONSTERONLY, PKMODE_TMEXCLUDE, PKMODE_ARRESTMENT, PKMODE_SYNDICATE};
enum {REJECT_FRIEND=0, REJECT_TRADE=1, REJECT_TEAM=2, REJECT_TEACHER =3 ,REJECT_STUDENT = 4, REJECT_FRIEND1 = 5};
#include <deque>
typedef deque<char*> DEQUE_STRING;
typedef struct
{
	vector<string> m_setStr;
	int			   nHelpIndex;
	bool	       bActived;
}UserHelpTip;
typedef struct
{
	UCHAR   ucLevel;
	BOOL	bOnLine;
	DWORD   dwSynID;
	DWORD	dwData0C;
	int		nProffer;
	USHORT	usRank;
	UCHAR	ucProfession;
	UCHAR	ucNobilityRank;
	SHORT	sPk;
	DWORD	dwLookFace;
	char	szName[_MAX_NAMESIZE];
	char szMate[_MAX_NAMESIZE];
	DWORD	dwData4C;
	union
	{
		DWORD	dwData44[4];
	};
	DWORD	dwData54;
}SynMemberInfo;
typedef deque<SynMemberInfo*> DEQUE_SYNMEMBER;
typedef struct
{
	DWORD	dwAmount;
	char	szName[_MAX_NAMESIZE];
	char	szMaster[_MAX_NAMESIZE];
}SynPageInfo;
typedef deque<SynPageInfo*> DEQUE_SYNPAGE;
typedef struct
{
	OBJID		idSyn;
	OBJID		idFealty;
	__int64		i64SyndicateFund;
	DWORD		dwSyndicateEmoney;
	DWORD		dwSyndicatePopulation;
	USHORT		usRank;
	UCHAR		ucSaint;
	char		szName[_MAX_NAMESIZE];
	char		szLeader[_MAX_NAMESIZE];
	UCHAR		ucData37;
}SyndicateInfo;
struct HeroRecord14AC { OBJID id; USHORT usData04; USHORT usData06; char szName[_MAX_NAMESIZE]; BYTE bData18; char cReserved19[3]; };
struct HeroRecord1448 { char szName[_MAX_NAMESIZE]; char szData10[_MAX_NAMESIZE]; DWORD dwData20; DWORD dwData24; };
struct HeroRecord61E0 { char szName[0x40]; DWORD dwData40, dwData44, dwData48, dwData4C; };
struct HeroRecord2780 { BYTE bData00; char cReserved01[3]; DWORD dwData04; DWORD dwData08; DWORD dwData0C; DWORD dwData10; WORD wData14; BYTE bData16; BYTE bData17; WORD wData18; char cReserved1A[6]; char szName[_MAX_NAMESIZE]; char szText[0x28]; };	struct HeroRecord27B0 { char szName[_MAX_NAMESIZE]; int nData10; int nData14; DWORD dwData18; };
struct HeroTalkRecord { std::string strWords; std::string strTarget; };	struct NameRankInfo { int nData0; int nData4; int nData8; std::string strName; };	struct NameRankInfoGreater { bool operator()(const NameRankInfo& a, const NameRankInfo& b) const {return a.nData0 > b.nData0;} };	typedef std::vector<NameRankInfo> VEC_NAMERANK;	struct HeroRecord64B0 { std::string strName; int nData10; int nData14; HeroRecord64B0() : strName(""), nData10(0), nData14(0) {} };
struct HeroSynAttr636C
{
	USHORT			usType;
	DWORD			dwData;
};
struct HeroSynAttr637C
{
	int				nType;
	DWORD			dwData;
};
struct HeroSynRecord2640
{
	OBJID			idData;
	char			szName[_MAX_NAMESIZE];
	DWORD			dwData14;
	int				nData18;
};
struct HeroRecord63AC
{
	OBJID			idData;
	int				nData;
	std::string		strName;
};
struct HeroData62F4
{
	WORD			wData0;
	WORD			wData2;
	WORD			wData4;
	WORD			wData6;
};
struct HeroInfo1510
{
	OBJID		idPlayer;
	DWORD		dwData04[4];
	USHORT		usData14;
	USHORT		usData16;
	DWORD		dwData18[4];
	__int64		i64Data28;
	DWORD		dwData30[2];
	DWORD		dwData38;
	DWORD		dwData3C;
	DWORD		dwData40;
	DWORD		dwData44;
	DWORD		dwData48[2];
};
struct HeroEudPurchase
{
	OBJID			idData;
	int				nData4;
	int				nData8;
	DWORD			dwData0C;
	DWORD			dwData10;
	DWORD			dwData14;
};
class CHeroData6298
{
public:
	CHeroData6298();
	virtual ~CHeroData6298();
	void	SetData(DWORD dwData);
	DWORD	GetData() {return m_dwData;}
private:
	DWORD	m_dwData;
};
struct HeroEudInfo62A0
{
	OBJID			idItem;
	DWORD			dwData04;
	DWORD			dwData08;
	DWORD			dwType;
	USHORT			usData10;
	DWORD			dwData14;
	DWORD			dwData18;
};
struct HeroInfo63F0
{
	struct Info0
	{
		std::string	strName;
		DWORD		dwData10;
		WORD		wData14;
		WORD		wData16;
		DWORD		dwData18;
	};
	struct Info1
	{
		DWORD		dwData0;
		std::string	strName;
		DWORD		dwData14;
		DWORD		dwData18;
		DWORD		dwData1C;
		DWORD		dwData20;
	};
	vector<Info0>	setInfo0;
	DWORD			dwData10[4];
	DWORD			dwData20[3];
	vector<Info1>	setInfo1;
	std::string		str3C;
	DWORD			dwData4C;
	std::string		str50;
	DWORD			dwData60;
	BYTE			ucData64[4][2];
	DWORD			dwData6C;
	void	ResetData64()
	{
		ucData64[0][0] = ucData64[0][1] = 0;
		ucData64[1][0] = ucData64[1][1] = 0;
		ucData64[2][0] = ucData64[2][1] = 0;
		ucData64[3][0] = ucData64[3][1] = 0;
	}
};
struct CASTLE_TASK;	typedef struct
{
	int		nLevel;
	int		nReserved;
	__int64	i64Exp;
	int		nType;
	int		nData14;
	int		nData18;	int		nReserved1C;
} LevelExpInfo;
typedef struct
{
	int		nIndex;
	float	fValue;
	int		nData;
} TableRecord;
typedef map<DWORD, TableRecord>		MAP_TABLERECORD;
typedef map<DWORD, MAP_TABLERECORD>	MAP_TABLE;
const int _TABLERECORD_NONE = 999;
class CHero : public CPlayer
{
	friend struct HeroProbe;
public:
	typedef struct
	{
		int x, y, cx, cy;
		std::string strMusic;
	}RangeMusicInfo;
	typedef struct
	{
		std::vector<RangeMusicInfo> setRangeMusicInfo;
		std::string strBgMusic;
	}MusicInfo;
	typedef struct
	{
		int		nType;
		DWORD	dwData;
		int		nPosX;
		int		nPosY;
		OBJID	idMap;
	}RadarMarkInfo;
	typedef struct
	{
		DWORD	dwData;
		float	fValue;
		OBJID	idItem;
	}PetOrderInfo;
	void				DelAuctionItem();
	CItem*				GetAuctionItem()	{return m_pAuctionItem;}
	CItem*				GetItem1C00()	{return m_pItem1C00;}
	void				SetItem1C00(CItem* pItem)	{if (pItem) m_pItem1C00 = pItem;}
	void				DelItem1C00();
	void				SetItem6714(CItem* pItem)	{if (pItem) { if (m_pData6714) delete m_pData6714; m_pData6714 = pItem; }}
	CItem*				GetItem6714()	{return m_pData6714;}
	void				SetItem1BFC(CItem* pItem)	{if (pItem) m_pItem1BFC = pItem;}
	CItem*				GetItem1BFC()	{return m_pItem1BFC;}
	void				DelItem1BFC();
	void				SetItem1BF8(CItem* pItem, const HERO_RECORD1C04* pRecord);
	HERO_RECORD1C04*	GetRecord1C04()	{return &m_rec1C04;}
	CItem*				GetItem1BF8()	{return m_pItem1BF8;}
	void				DelItem1BF8();
	void				SendEudPackage9(OBJID id);
	void				SendEudPackageA();
	void				SetAuctionItem(CItem* pItem)	{if (pItem) m_pAuctionItem = pItem;}
	typedef struct { OBJID id; DWORD dwEnd; } AutoTriedInfo;
	void				Set91ID(OBJID id){m_dw91Id = id;}
	typedef struct { DWORD dwData0; OBJID id; DWORD dwData8; DWORD dwData0C; DWORD dwData10[3]; int nAmountA; int nAmountB; DWORD dwLenName; } TaskHead;
	typedef struct { DWORD dwData0; DWORD dwData3C; DWORD dwData8[7]; DWORD dwLenText; } TaskHead2;
	typedef struct { TaskHead2 head; std::string strText; } TaskText;
	typedef struct { DWORD dwData0; DWORD dwLen; std::string str; } TaskItemA;
	typedef struct { DWORD dwData0; DWORD dwLen1; DWORD dwLen2; std::string str1; std::string str2; } TaskItemB;
	typedef struct { TaskHead head; std::string str28; TaskText text; vector<TaskItemA*> setA; vector<TaskItemB*> setB; } TaskInfo;
	typedef struct { OBJID id; DWORD dwData; } TaskState;
	typedef struct { int nAmount; DWORD dwData[3]; } TaskFileHead;
	void				SetMusicVolume(int nVolume)	{m_nMusicVolume = nVolume;}
	void				DestroyPetRole(int nSource = 0);
	DWORD				GetData13B0()	{return m_dwData13B0;}
	struct LevelEffect { DWORD dwData0, dwData4; IGame3DEffect* pEffect;
		~LevelEffect() { if (pEffect) pEffect->Release(); pEffect = NULL; } };
	struct ListRecord { DWORD dwID; WORD wData4, wData6; DWORD dwData8; std::string strData0C, strData1C; ListRecord() : dwID(0), wData4(0), wData6(0), dwData8(0) { strData0C = ""; strData1C = ""; } };
	struct HeroMapValue { DWORD dwData0; DWORD dwData4; HeroMapValue(DWORD dw0 = 0, DWORD dw4 = 0) : dwData0(dw0), dwData4(dw4) {} };
	typedef map<__int64, HeroMapValue> MAP_DATA64;	typedef map<CRoleStatus, HeroMapValue> MAP_DATA128;
	vector<HeroEudPurchase>	m_setData1418;
	DWORD	m_dwData1428;
	std::string	m_strData142C;
	DWORD	m_dwData143C, m_dwData1440, m_dwData1444;	HeroRecord1448 m_rec1448;	DWORD m_dwData1470;	HeroRecord1448 m_rec1474;
	vector<PlayerLinkRec>	m_setData149C;
	deque<HeroRecord14AC>	m_setData14AC;
	DWORD	m_dwData14DC[13];
	HeroInfo1510	m_info1510;
	char*	m_pszData1560;
	BYTE				m_bData11C0;
	BYTE				m_bData11C1;
	char				m_gap1566[0x2];
	DWORD				m_dwLevelShow;
	vector<LevelEffect*>	m_setLevelEffect;
	DWORD				m_dwData11D8;
	DWORD				m_dwData11DC;
	DWORD				m_dwData11E0;
	DWORD				m_dwData11E4[6];
	DWORD	m_dwData15A0;
	OBJID				m_idAccount;
	DWORD				m_dwAutoManaTime;
	DWORD				m_dwAutoManaValue;
	deque<ListRecord>		m_setListRecord;
	MAP_DATA128				m_mapData1238;
	MAP_DATA64				m_mapData1248;
	deque<ListRecord>	m_setData1600;
	deque<ListRecord>	m_setData1630;
	deque<ListRecord>	m_setData1660;
	DWORD				m_dwLastTalk;
	DWORD				m_dwData125C;
	DWORD				m_dwPingDelay;
	DWORD				m_dwPingSendTime;
	BYTE				m_bData1268;
	char				m_gap16A1[0x3];
	DWORD				m_dwData126C;
	DWORD				m_dwData1270;
	DWORD				m_dwData1274;
	CMyPos	m_posAlign;
	CEncryptData	m_dataMoney;
	DWORD				m_dwAutoAllot;
	DWORD				m_dwData1288;
	DWORD				m_dwLifeForeCast;
	DWORD				m_dwLastLifeSync;
	char				m_gap178C[0x8];
	BOOL				m_bFirstAtk;
	DWORD				m_dwXpTimeLimit;
	DWORD				m_dwXpFullTime;
	DWORD				m_dwXpStartTime;
	DWORD				m_dwXp2Time;
	DWORD				m_dwXp2Start;
	DWORD				m_dwData12B4;
	DWORD				m_dwKoCount;
	BYTE				m_bData12BC;
	char				m_gap17B5[0x3];
	DWORD				m_timeDie;
	DWORD				m_timeGhost;
	bool				m_bCanSetHelpTips;
	char				m_gap17C1[0x3];
	DWORD	m_dwData17C4;
	DWORD				m_dwData12CC;
	IGame3DEffect*		m_objKoEffect[4];
	char				m_gap17DC[0x4];
	int					m_nLoopTime;
	bool				m_bShowFlyHelp;
	char				m_gap17E5[0x3];
	DWORD				m_dwLoginTime;
	DWORD				m_dwStayTime;
	DWORD				m_dwStartTime;
	BOOL				m_bSetHelpTip;
	int					m_nShowIndex;
	int					m_nResetIndex;
	vector<UserHelpTip*>	m_setHelpTip;
	vector<string>		m_setTips;
	DWORD				m_dwTimeSynWarReportLastFlash;
	vector<string>		m_setSynKickDoc;
	DWORD				m_dwData1834;
	WORD				m_wData1838;
	char				m_gap183A[2];
	DWORD				m_dwData183C;
	WORD				m_wData1840;
	char				m_gap1842[2];
	std::string	m_strData1844;
	DEQUE_STRING		m_dequeSynWarReport;
	map<DWORD, DWORD>	m_mapData1884;
	CEncryptData	m_dataEmoney;
	CEncryptData	m_dataData1958;
	DWORD				m_dwData136C;
	IItemPackage*		m_pPackageNormal;
	IItemPackage*		m_pPackagePet;
	IItemPackage*		m_pPackageSoul;
	IItemPackage*		m_pPackageEgg;
	OBJID				m_idData1A30[3];
	CItem*				m_pEquipment[_MAX_EQUIPMENT];
	DWORD				m_dwData13B0;
	DWORD				m_dwData13B4;
	DWORD				m_dwNobility;
	DWORD				m_dwMetempsychosis;
	DEQUE_FRIEND	m_setFriend;
	DEQUE_FRIEND		m_setFriend1;
	OBJID				m_idFriendQuery;
	DWORD				m_dwFriendBeginQuery;
	BOOL				m_bFriendQueryBusy;
	BOOL				m_bFriendQueryReturn;
	OBJID				m_idFriendLastApply;
	std::string	m_szFriendLastApplyInfo;
	std::string	m_szFriendLastAcceptInfo;
	std::string	m_szNameFriendLastApply;
	OBJID	m_idFriendQuery1;
	DWORD	m_dwFriendBeginQuery1;
	BOOL	m_bFriendQueryBusy1;
	BOOL	m_bFriendQueryReturn1;
	OBJID	m_idFriendLastApply1;
	std::string	m_szFriendLastApplyInfo1;
	std::string	m_szFriendLastAcceptInfo1;
	std::string	m_szNameFriendLastApply1;
	DEQUE_ENEMY			m_setEnemy;
	OBJID				m_idEnemyQuery;
	DWORD				m_dwEnemyBeginQuery;
	BOOL				m_bEnemyQueryBusy;
	BOOL				m_bEnemyQueryReturn;
	DEQUE_CONTACT		m_setContact;
	OBJID m_idContactQuery; DWORD m_dwContactBeginQuery; BOOL m_bContactQueryBusy; BOOL m_bContactQueryReturn;
	std::string	m_strContactApplyName;
	DWORD				m_dwData1BF4;
	CItem*				m_pItem1BF8;
	CItem*				m_pItem1BFC;
	CItem*				m_pItem1C00;
	HERO_RECORD1C04		m_rec1C04;
	CItem*				m_pAuctionItem;
	OBJID				m_idAuctionItem;
	DWORD				m_dwAuctionMoney;
	char				m_szAuctionName[_MAX_NAMESIZE];
	char				m_szAuctionOwner[_MAX_NAMESIZE];
	DWORD				m_dwData1680;
	DWORD				m_dwData1C64;	DWORD m_dwData1C68;
	CMyTimer			m_tmNameAlert;
	int					m_nPkMode;
	CProfessional		m_objProfessional;
	CTeam				m_objTeam;
	DWORD				m_dwData17C0;
	UCHAR				m_ucData17C4;
	char				m_gap1DB9[0x3];
	char				m_szTeamInviter[_MAX_NAMESIZE];
	char				m_szTeamInviterProfession[_MAX_NAMESIZE];
	DWORD				m_dwData17E8;
	DWORD				m_dwData17EC;
	UCHAR				m_ucData17F0;
	char				m_gap1DE5[0x3];
	DWORD				m_dwData17F4;
	char				m_gap1DEC[0x4];
	DWORD				m_dwData17F8;
	DWORD				m_dwLastQueryTeamLeader;
	char				m_gap1DF8[0x4];
	CPackage			m_objPackage;
	CPackage			m_objPackage2;
	CPackage	m_objPackage3;
	char				m_gap1EBC[0x4];
	CBank				m_objBank;
	CTaskDialog			m_objTaskDialog;
	DEQUE_WEAPONSKILL	m_setSingleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setDoubleHandWeaponSkill;
	DEQUE_WEAPONSKILL	m_setOtherWeaponSkill;
	char				m_gap1FA0[0x320];
	VECTOR_MAGIC		m_setMagic;
	VECTOR_MAGIC		m_setMagic2;
	DWORD				m_dwMagicAttackBegin;
	DWORD				m_dwMagicAttackBusy;
	BOOL				m_bMagicAttackBusy;
	vector<LevelExpInfo>	m_setLevelExp;
	BYTE				m_bAutoInvite;
	BYTE				m_bAutoJoin;
	char				m_gap22FE[0x2];
	DWORD				m_dwData1D70;
	int				 m_nHeightCanJump;
	DWORD				 m_dwBeginUseTransformMagicTime;
	DWORD				m_dwFlyBegin;
	DWORD				m_dwFlyDuration;
	DWORD				m_dwTransformBegin;
	DWORD				m_dwTransformDuration;
	BOOL				m_bShowAbortTransformDialog;
	OBJID				m_idData1D90;
	BOOL				m_bXpSkillEnable;
	BOOL				m_bTeamSkillEnable;
	DWORD				m_dwLastBump;
	OBJID				m_idLastSyndicateApply;
	OBJID				m_idLastSyndicate;
	char				m_szSyndicateAnnounce[_MAX_STRING];
	char				m_szSyndicateAnnounceTime[64];
	char				m_szActionMessage[_MAX_STRING];
	int					m_nSynListIndex;
	DEQUE_SYNMEMBER		m_setSyndicateMember;
	SynMemberInfo		m_objSynMemberInfo;
	char				m_gap2604[0x4];
	SyndicateInfo		m_QuerySynInfo;
	vector<HeroSynRecord2640*>	m_setData2640;
	vector<HeroSynRecord2640*>	m_setData2650;
	DWORD				m_dwData2660;
	OBJID				m_idLastSynAlly;
	char				m_szLastSynAllyName[0x100];
	DWORD				m_dwData2768[7];
	deque<HeroRecord2780*>	m_setData2780;
	deque<HeroRecord27B0*>	m_setData27B0;
	WORD	m_wData27E0;
	char				m_gap27E2[0x2];
	CDummy  m_objDummy;
	CDummy  m_objPlayerDummy;
	vector<CPet*>		m_setPetKept;
	vector<CItem*>		m_setItem4628;
	CTrade				m_objTrade;
	CBooth m_objBooth;
	CBoothManager m_objBoothManager;
	CBooth	m_objBooth2;
	CBulletin m_objBulletin;
	BOOL				m_bMousePlayerFixed;
	BOOL				n_bMousePlayerTerrain;
	DWORD	m_dwData56F0;	DWORD m_dwData56F4;	OBJID m_idData56F8;	DWORD m_dwData56FC;
	char				m_szWanted[_MAX_NAMESIZE];
	char				m_szPoliceWanted[_MAX_NAMESIZE];
	DiceManager m_objDiceManager;
	BOOL	m_bChargeUp;
	DWORD	m_dwTimeChargeUp;
	DWORD	m_dwChargeUpTotalTime;
	char				m_gap5858[0x4];
	CCheck  m_objCheck;
	deque<AutoTriedInfo>	m_setAutoTried;
	DWORD				m_tmAutoJoin;
	DWORD				m_tmAutoInvite;
	OBJID				m_idWhoAttackMe;
	OBJID				m_idMyTarget;
	DWORD				m_dwTimeWhoAttackMe;
	OBJID				m_idSpecialTarget;
	char				m_gap58D0[0x4];
	vector<OBJID>	m_setPetInfo;
	DWORD				m_dwData4CD4;
	DWORD				m_dwData4CD8[9];
	vector<CPet*>		m_setPet;
	deque<CPet*>	m_setPet2;
	DEQUE_ANNOUNCE		m_setAnnounceList;
	AnnounceInfo		m_infoAnnounce;
	DEQUE_SCHOOLMEMBER	m_setData59C4;
	DEQUE_SCHOOLMEMBER	m_setSchoolMember;
	vector<string>		m_setSecSchoolMember;
	BOOL				m_bQuerySchoolMember;
	OBJID				m_idLastTeacherApply;
	DWORD	m_dwData5A3C;
	OBJID				m_idLastStudentApply;
	DWORD	m_dwData5A44;
	char				m_szLastTeacherApply[0x40];
	char				m_szLastStudentApply[0x40];
	DEQUE_PLAYERTASK	m_setPlayerTask;
	vector<DWORD>		m_setData4E80;
	DWORD				m_dwData4E90;
	::TaskInfo			m_infoTask;
	DWORD				m_dwPlayerTaskListType;
	vector<OBJID>	m_setPetItem;
	DWORD				m_dwMaxPetCall;
	char				m_gap5B90[0x8];
	vector<OBJID>			m_setPetItem2;
	vector<OBJID>	m_setPetItem3;
	OBJID				m_idData5BB8;
	DWORD				m_dwData4F30[5];
	WORD				m_wData4F44[7];
	char				m_gap5BDE[0x2];
	MusicInfo	m_setMusicInfo;
	std::string	m_strCurrentMusic;
	std::string	m_strCurrentMusicPlay;
	DWORD		m_dwLastChangeMusicTimer;
	int					m_nMusicVolume;
	DWORD				m_dwData4F9C;
	char				m_gap5C2C[0x4];
	char				m_szServerName[128];
	char				m_gap5CB0[0x4];
	DWORD				m_dw91Id;
	BYTE				m_bData502C;
	char				m_gap5CB9[0x3];
	vector<CombieSkillInfo*>	m_setCombieSkill;
	vector<TaskInfo*>	m_setTask;
	TaskFileHead		m_infoTaskFile;
	vector<TaskState*>	m_setTaskState;
	vector<OBJID>		m_setTaskId;
	DWORD				m_dwTaskData5080;
	DWORD				m_dwTaskData5084;
	DWORD				m_dwTaskData5088;
	char				m_gap5D18[0x4];
	OBJID				m_idCurTask;
	char				m_gap5D20[0x4];
	DWORD				m_dwCurTaskData;
	char				m_gap5D28[0x18];
	std::string			m_strCurTask;
	DWORD				m_dwCurTaskData5D50;
	DWORD				m_dwCurTaskData50C8;
	DWORD				m_dwCurTaskData5D58[8];	std::string m_strCurTaskText;	vector<TaskItemA*> m_setCurTaskItemA;	vector<TaskItemB*> m_setCurTaskItemB;
	DEQUE_SYNPAGE		m_setSyndicatePage;
	int					m_nSynListPage;
	char				m_gap5DDC[0x4];
	deque<RadarMarkInfo*>	m_setRadarMark;
	DWORD				m_dwData5E10;
	DWORD				m_dwData5E14;
	DWORD				m_dwData5184;
	DWORD				m_dwData5E1C;
	DWORD				m_dwData5188;
	DWORD				m_dwData5E24;
	DWORD				m_dwData5E28;
	char				m_gap5E2C[0x4];
	DWORD				m_dwData5190;
	DWORD				m_dwData5194;
	UCHAR	m_ucTeamExpFlags;
	char				m_gap5E39[0x1];
	bool				m_bHoldWhisper;
	char				m_gap5E3B[0x1];
	std::string			m_strChatFriendLast;
	DEQUE_STRING		m_setChatFriend;
	DEQUE_STRING		m_setChatCur;
	DEQUE_STRING		m_setChatNear;
	WORD				m_wData523C;
	char				m_gap5EDE[0x2];
	DWORD				m_dwData5240;
	WORD				m_wData5244;
	char				m_gap5EE6[0x2];
	DWORD				m_dwData5248;
	DWORD				m_dwData524C;
	DWORD				m_dwData5250;
	DWORD				m_dwData5254;
	DWORD				m_dwData5258;
	char				m_gap5EFC[0x14];
	DWORD				m_dwTableParam[3];
	BOOL				m_bTableRequested;
	DWORD				m_dwData5280;
	DWORD				m_bData5284;
	DWORD				m_dwData5288;
	DWORD				m_bData528C;
	int					m_nData5290;
	vector<PetOrderInfo>	m_setPetOrder;
	DWORD				m_dwCheckWord;
	DWORD	m_dwData5F48;
	DWORD				m_dwData52A8;
	DWORD				m_dwCheckWordCopy;
	DWORD				m_dwData52B0;
	DWORD				m_dwData52B4;
	DWORD				m_dwData52B8;
	DWORD				m_dwData52BC;
	DWORD				m_dwData52C0;
	DWORD				m_dwData52C4;
	char				m_gap5F6C[0x4];
	DWORD				m_dwCheckData[3];
	DWORD				m_dwData52D8;
	DWORD				m_dwData52DC;
	DWORD				m_dwData52E0;
	DWORD				m_dwData52F8;
	DWORD				m_dwData52FC;
	DWORD				m_dwData5300;
	DWORD				m_dwData5304;
	DWORD				m_dwData5308;
	DWORD				m_dwData530C;
	WORD				m_wData5310;
	DWORD				m_dwData5314;
	DWORD				m_dwData5318;
	WORD	m_wData5FAC;
	char				m_gap5FAE[0x2];
	OBJID				m_idData531C;
	DWORD	m_dwData5FB4;
	DWORD	m_dwData5FB8;
	std::string			m_str52E8;
	char				m_gap5FCC[0x4];
	WORD	m_wData5FD0;
	char				m_gap5FD2[0x2];
	std::string	m_strData5FD4;
	char				m_gap5FE4[0x4];
	DWORD				m_dwData5320[4];
	DWORD				m_dwData5330;
	DWORD				m_dwData5334;
	DWORD				m_dwData6000;
	DWORD				m_dwData6004;
	DWORD				m_dwData5338;
	DWORD				m_dwData600C;
	char				m_szData533C[0x3C];
	int					m_nMirrorLook;
	DWORD				m_dwData537C;
	DWORD				m_dwData5380;
	deque<DWORD>			m_setStepTime;
	DWORD					m_nStepCount;
	CLifeSkillSet			m_objLifeSkill;
	std::string				m_strData53DC[3];
	std::string				m_strData540C[3];
	deque<ListRecord>		m_setRecord543C;
	deque<ListRecord>		m_setRecord546C;
	DWORD					m_dwData549C;
	DWORD					m_dwData54A0;
	DWORD					m_dwData54A4;
	DWORD					m_dwData54A8;
	std::string				m_strData54AC;
	OBJID					m_idData54BC;
	DWORD					m_dwData54C0;
	std::string				m_strData54C4;
	DWORD				m_dwData54D4;
	CCombatRegionSet	m_objCombatRegion;
	DWORD				m_dwCmdKey[5];
	HeroRecord61E0		m_rec61E0;	DWORD m_dwData6230;
	DWORD					m_dwTimeQueryWeaponSkill;
	DWORD				m_dwGainAmount; OBJID m_idGainItemType, m_idGainEudemonType; DWORD m_dwGainItemTime, m_dwGainEudemonTime;	DWORD m_dwData624C[6];
	OBJID				m_idData6264;
	WORD				m_wData6268;	char m_gap626A[0x2];	DWORD m_dwData626C, m_dwData6270, m_dwData6274;
	vector<HeroTalkRecord>	m_setData6278;
	vector<CItem*>	m_setData6288;
	CHeroData6298		m_objData6298;
	HeroEudInfo62A0	m_info62A0;
	DWORD				m_dwData62BC;
	DWORD				m_dwData62C0;
	char				m_gap62C4[0x8];	DWORD m_dwData62CC;	DWORD m_dwData62D0;	DWORD m_dwData62D4, m_dwData62D8, m_dwData62DC, m_dwData62E0, m_dwOtherProfferEmoney;
	char	m_szData62E4[4];
	DWORD				m_dwData62E8;
	DWORD				m_dwData62EC;
	DWORD				m_dwData62F0;
	vector<HeroData62F4>	m_setData62F4;
	DWORD	m_dwData6304;
	DWORD				m_dwData6308;
	DWORD				m_dwData630C;
	DWORD				m_dwData6310;	DWORD m_dwData6314;	DWORD m_dwData6318;
	DWORD				m_dwData631C;	IGame3DEffect* m_pEffect6320;	IGame3DEffect* m_pEffect6324;
	SyndicateInfo		m_objSynInfo6328;
	OBJID				m_idData6360;
	BYTE				m_ucData6364;
	char				m_gap6365[0x3];
	DWORD	m_dwData6368;
	vector<HeroSynAttr636C>	m_setData636C;
	vector<HeroSynAttr637C>	m_setData637C;
	DWORD				m_dwData638C;
	DWORD				m_dwData6390;
	BYTE				m_ucData6394;
	char				m_gap6395[0x3];	double m_dData6398;	DWORD m_dwData63A0;
	DWORD	m_dwData63A4;
	DWORD	m_dwData63A8;
	vector<HeroRecord63AC>	m_setData63AC;
	DWORD	m_dwData63BC;
	DWORD	m_dwData63C0;
	BYTE				m_ucData63C4;	char m_gap63C5[0x3];
	std::string	m_strData63C8;
	std::string	m_strData63D8;
	BYTE				m_ucData63E8;
	char				m_gap63E9[0x3];	DWORD m_dwData63EC;
	HeroInfo63F0	m_objInfo63F0;
	DWORD	m_dwData6460;
	WORD	m_wData6464;
	char				m_gap6466[0x2];
	deque<SynMemberInfo*>	m_setData6468;
	char				m_gap6498[0x4];
	DWORD	m_dwData649C;
	map<int, VEC_NAMERANK>	m_mapData64A0;
	vector<HeroRecord64B0>	m_setData64B0;
	DWORD	m_dwData64C0;
	char	m_szData64C4[0x100];
	char	m_szData65C4[0x40];
	vector<HeroSynAttr636C>	m_setData6604;
	vector<HeroSynAttr637C>	m_setData6614;
	vector<HeroSynRecord2640*>	m_setData6624;
	vector<HeroSynRecord2640*>	m_setData6634;
	BYTE	m_ucDayYear, m_ucDayMonth, m_ucDayDay, m_ucDayData6677;
	__int64	m_i64SunRise;
	__int64	m_i64SunSet;
	__int64	m_i64DayStart;
	BYTE	m_bSceneColorDirty;
	BYTE	m_ucData6644;
	char				m_gap6645[0x2];
	DWORD	m_dwData6648;
	CEncryptData	m_dataData664C;
	int					m_nData6710;
	CItem*	m_pData6714;	C3DMapEffect*	m_pData6718;	DWORD	m_dwData671C;
	DWORD	m_dwData676C;	int m_nTerrainLast, m_nTerrainNow;	int m_nData6778;	BYTE m_bLunarTask, m_bLunarTold;
	void		SendItemAction3B(OBJID id, DWORD dwData);
	void		SendAction25A1(DWORD dwData);
	void		SendItemAction3D(OBJID id, DWORD dwData, BOOL bPackage);
	void		SendItemAction3C(OBJID id, DWORD dwData);
	enum { CP_END_CHK = 3 };
	void		SetCheckData(DWORD dwData, int nType);
	DWORD		GetCheckData(int nType);
	void		QueryRole25EB();
	void		SendAction25EC(int nPosX, int nPosY);
	void		SendAction25ED(int nPosX);
	void		SendAction25EE(int nPosX);
	void		SendAction25EF(int nPosX, DWORD dwData, int nPosY);
	void		SendAction25F0(int nPosX, DWORD dwData);
	void		SendAction25F1();
	void		SendAction25F2(int nPosX);
	void		SetData5320(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3);
	void		GetData5320(DWORD* pdw0, DWORD* pdw1);
	void		SendAction262E(DWORD dwData);
	void		SendAction25F3();
	BOOL		SendAction2663(OBJID id);
	void		GetRankText(int nType, char* pszText);
	void		SendRecordAction2631(WORD wIndex, WORD wData, USHORT usDir, DWORD dwFirst);
	void		SendAction2632(WORD wData, DWORD dwFirst);
	void		SendAction2633(WORD wData, DWORD dwFirst);
	void		SendRecordAction2634(WORD wIndex, DWORD dwFirst, OBJID idRecord = 0);
	void		AddRecord543C(ListRecord infoRecord);
	void		AddRecord546C(ListRecord infoRecord);
	DWORD		GetRecord543CAmount()	{return (DWORD)m_setRecord543C.size();}
	DWORD		GetRecord546CAmount()	{return (DWORD)m_setRecord546C.size();}
	void		ClearRecord543C();
	void		ClearRecord546C();
	ListRecord*	GetRecord543CByIndex(int nIndex);
	ListRecord*	GetRecord546CByIndex(int nIndex);
	void		SendName1D(const char* pszName, DWORD dwData);
	const char*	GetString540C(int nIndex);
	void		SetString540C(int nIndex, const char* pszString);
	const char*	GetString53DC(int nIndex);
	void		SetString53DC(int nIndex, const char* pszString);
	void		SendDataArray60(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5);
	void		SendData11E4(OBJID idItem);
	void		SendDataArray4D(DWORD dw0, DWORD dw1, DWORD dw2);
	void		SendDataArray4C(DWORD dw0, DWORD dw1, DWORD dw2);
	void		SetData4CD8(DWORD dw0, DWORD dw1, DWORD dw2);
	void		AddSynAttr637C(const HeroSynAttr637C& rec)	{m_setData637C.push_back(rec);}
	void		AddSynAttr6614(const HeroSynAttr637C& rec)	{m_setData6614.push_back(rec);}
	DWORD		GetData54A0Total()	{return m_dwData54A4 + m_dwData54A0;}
	void		SetData52A8(DWORD dwData)	{m_dwData52A8 = dwData;}	void		SetData1428(DWORD dwData)	{m_dwData1428 = dwData;}	DWORD	GetData1428()	{return m_dwData1428;}
	BOOL		SampleStep();
	int			GetStepInterval();
	void		SetData54BC(OBJID idRole);
	void		SendCombat(DWORD dwData);
	void		SendCombat(DWORD dwData, BOOL bFlag);
	void		ClearPetTargets(OBJID idTarget);
	void		SendCombat5(DWORD dwData);
	void		SetData4F9C(DWORD dwData);
	void		ProcessQueryWeaponSkill();
	DWORD		GetSpeedRateValue()	{return m_dataSpeedRate.GetValue();}
	void		ProcessLevelShow();
	void		ShowLevelShow();
	int			GetLevelBonus();
	int			GetLevTotal();
	void		ProcessTargetAge();
	void		ProcessPetCoolDown();
	void		AutoUseManaItem(BOOL bNow);
	BOOL		HasPetItem(OBJID idItem)	{for (int i = 0; i < (int)m_setPetItem.size(); i++) if (m_setPetItem[i] == idItem) return true; return false;}
	void		AddPetItem(OBJID idItem)	{if (this->HasPetItem(idItem)) return; m_setPetItem.push_back(idItem);}
	void		DelPetItem(OBJID idItem)	{for (int i = (int)m_setPetItem.size()-1; i >= 0; i--) if (m_setPetItem[i] == idItem) {m_setPetItem.erase(m_setPetItem.begin()+i); return;}}
	void		AddListRecord(ListRecord infoRecord, int nList);
	ListRecord*	GetListRecordByIndex(int nIndex, int nList);
	DWORD		GetListRecordAmount(int nList);
	void		ClearListRecord(int nList);
	void		AddHornRecord(ListRecord infoRecord);
	void		AddOwnHornRecord(ListRecord infoRecord);
	void		ShowHornPage(int nPage, BOOL bOwn);
	void		ClearKoEffect();
	void		SendListRecordAction(WORD wIndex, WORD wData);
	void		SendAction25E2(WORD wData);
	void		SendListRecordRemove(WORD wIndex);
	void		SendAction25E3(WORD wData);
	void		SendMsg1119Action1();
	void		SendMsg1119Action2();
	void		SendAction2624(DWORD dwData);	void	SendAction2624Ex(DWORD dwData);
	static void	SetKoPower(int nPower);
	int			GetKoDigit(const char* pszInfo, int nIndex);
	CMyPos		KoScreen2Show(int nX, int nY);
	void		AnnouncePetKey(int nKey, OBJID idStr);
	void		SendBurstXp();	void		SendMsg1032Action83();	DWORD	GetData671C()	{return m_dwData671C;}	void	SetData671C(DWORD dwData)	{m_dwData671C = dwData;}	BOOL		IsGhostTimeOut();	int		GetGhostDelay();	void	SetData1588(DWORD dwData)	{m_dwData11E4[0] = dwData;}	DWORD	GetData1588()	{return m_dwData11E4[0];}	BOOL		HasLevelData14(int nLevel);	int		GetLevelExpAmount(int nType);	LevelExpInfo*	GetLevelExpInfo(int nType, int nLevel);
	BOOL		CanPlaceMousePlayer();	void	ShowMousePlayerTip();	bool	MoveCastleTask(OBJID id, const CMyPos* pPosCell);	BOOL	IsMouseCastleTask(OBJID id);	void	CreateMouseCastleObj(const CASTLE_TASK* pTask);
	HeroMapValue*	FindMap1238(CRoleStatus statusKey);
	void		SetMap1238(CRoleStatus statusKey, const HeroMapValue& value);
	HeroMapValue*	FindMap1248(__int64 i64Key);
	void		SetMap1248(__int64 i64Key, const HeroMapValue& value);
	void		EraseMap1248(__int64 i64Key);
	void		ClearMap1248();
	void		SetData126C(DWORD dwTime);
	DWORD		GetData126C()	{return m_dwData126C;}
	void		SetData1270(DWORD dwData)	{m_dwData1270 = dwData;}
	DWORD		GetData1270()	{return m_dwData1270;}
	void		SetData1268(BYTE bData)	{m_bData1268 = bData;}
	BYTE		GetData1268()	{return m_bData1268;}
	void		SetData11E0(DWORD dwData)	{m_dwData11E0 = dwData;}
	DWORD		GetData11E0()	{return m_dwData11E0;}
	DWORD		GetData11D8()	{return m_dwData11D8;}
	void		SetData11D8(DWORD dwData)	{m_dwData11D8 = dwData; m_dwData11DC = ::TimeGet()/1000;}
public:
	CHero();
	virtual ~CHero();
	void	Init	(void);
	void	Reset	(void);
public:
	void	Walk			(int nPosX, int nPosY);
	void	Run				(int nPosX, int nPosY, BOOL bData = false);
	void	Direction		(int nPosX, int nPosY);
	void	Jump			(int nPosX, int nPosY);
	BOOL	JumpToward		(int nDistance, int& nPosX, int& nPosY);
	BOOL	CanJump			(int nPosX, int nPosY);
	void	TeamFollow		();
	void	Emotion			(int nEmotionType, CPlayer* pTarget=NULL);
	void	Reject			(int nType);
	void	ProcessTeamFollow		(OBJID idPlayer, int nDir);
	void	ShowChatTip		();
	void	SendAction259F	();
	void	SendAction25A0	();	void	SendMountAction84	();
	void	ProcessPetLink	();
	void	ProcessAutoInvite();
	void	ProcessAutoTried();
	void	ProcessAutoJoin	();
	void	Stop			(void);
	void	DeleteRole		();
	void	SetAlignPos(int nPosX, int nPosY, BOOL bAfter = false);
	CMyPos	GetAlignPos(void)	{return m_posAlign;}
	DWORD	SetCommand		(CCommand* pCommand);
	BOOL	ProcessCommand	();
private:
public:
public:
	BOOL	ProcessChgMap	(void);
	void	Process(void* pInfo);
	void	Show	(void* pInfo);
	void	ShowXp	(void);
public:
	void	Talk			(CPlayer* pTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);
	void	Talk			(const char* pszTarget, const char* pszWords, const char* pszEmotion=NULL, DWORD dwColor=0xffffff, unsigned short unAttribute=_TXTATR_NORMAL, unsigned short unStyle=_TXT_NORMAL);
private:
public:
	void	Mine	(void);
	BOOL	IsMiner		(void);
public:
	void	UpLevelItem(OBJID idItem, OBJID idTreesure);
	BOOL	SplitItem	(OBJID idItem, int nAmount);
	void	IdentItem(OBJID idItem, DWORD dwData);
	void	ImproveQuality(OBJID idItem, OBJID idGem);
	void	ImproveSoulDegree(OBJID idItem, OBJID idGem);
	void	ImproveMagic(OBJID idItem, OBJID idGem);
	void	UpgradeEquip6(OBJID idItem, OBJID idGem);
	void	CompletePlayerTaskForItem(OBJID idTask, OBJID idItem);
	void	AuctionAddItem(OBJID idNpc, OBJID idItem, int dwValue);
	void	AuctionBid(OBJID idNpc, OBJID idItem, int dwValue);
	void	AuctionItemInfo(OBJID idNpc, OBJID idItem);
	void	AuctionAction6(OBJID idNpc, OBJID idItem);
	void	AuctionAction7(OBJID idNpc, OBJID idItem);
	BOOL	CombinItem	(OBJID idItemSource, OBJID idItemTarget);
public:
	void	DoLevelUp();
	__int64	GetNextLevelExp(int nType, int nLevel);
private:
public:
public:
	void	LockAttack		(CPlayer* pTarget, BOOL bForced=false, BOOL bMove = true, BOOL bData = false);
public:
	void	BurstXp(DWORD dwData);
	void	ProcessXp	(void);
private:
public:
	void	AddKoCount	();
public:
	void	ProcessReborn	(void);
public:
	bool	IsFlyHelpShow();
	void	ResetFlyHelp();
	void    ResetFlyHelpIndex(int nIndex){m_nResetIndex = nIndex;}
	int		GetHelpTipAmount(int nIndex);
	const char* GetHelpTipLineByIndex(int nIndex,int nLine);
	int		GetFlyHelpAmount();
	void	ShowHelpTips(int posShowX, int posShowY, int nWidth = 420,DWORD dwColor = 0xffffff,DWORD dwBkColor = 0x1E000080);
	void	ActivedHelpTips(int nAmount);
	void	ClearHelpTip();
	void	SetTips();
	const char*	GetTipsByLine(int nLine);
	int		GetTipsAmount();
	void	ClearTips();
	void	SetData17C4(DWORD dwData);
protected:
	bool  CheckHelpTip(int nIndex);
	const char* GetFlyHelpByIndex(int nIndex);
public:
	void	SynContribute	(DWORD dwMoney);	void	SynContributeEmoney	(DWORD dwEmoney);
	int		GetSynWarReportAmount ();
	char*	GetSynWarReportLine(int nIndex);
	void	ClearSynWarReport();
	void	AddSynWarReport(char* pszLine);
	void	ShowSynWarReport();
	void	QuerySynMember(char* pszName);
	void	SetSyndicateAnnounceTime(DWORD dwTime);
	char*	GetSyndicateAnnounceTime();
	void	KickoutSynMember(char* pszTargetName);
	void	SetSynLeader(int nAction, char* pszTargetName);
	void	AddAllySyn(OBJID idTarget);
	void	AddAntagonizeSyn(char* pszName);
	void	AddSynKickDoc(char* pszName);
	void	ClearSynMemberPage();
	void	SetSynListPage(int nPage){m_nSynListPage = nPage;}
	int		GetSynPageAmount(){return m_setSyndicatePage.size();}
	SynPageInfo*	GetSynPageByIndex(int nIndex)
	{
		if(nIndex < 0 || (UINT)nIndex >= m_setSyndicatePage.size())
			return NULL;
		return m_setSyndicatePage[nIndex];
	}
public:
	void	Court			(CPlayer* pTarget);
	void	Marriage		(CPlayer* pTarget);
	void	Divorce			(CPlayer* pTarget);
public:
	CItem*	GetItem			(OBJID id, BOOL bExcludeEquipment = true);
	BOOL	AddItem			(CItem* pItem, BOOL bToHub);
	void	SetHelpTip(OBJID IdItemType=0,OBJID IdMagic=0,int nMagicLevel=0,BOOL bLevelUp=false);
	IItemPackage*	QueryPackageBag(){return m_pPackageNormal;}
	IItemPackage*	QueryPackageEgg(){return m_pPackageEgg;}
	IItemPackage*	QueryPackageSoul(){return m_pPackageSoul;}
	IItemPackage*	QueryPackagePet(){return m_pPackagePet;}
	int		GetItemAmount	(int nPackageType = PACKAGE_BAG);
	CItem*	GetItemByIndex	(UINT uIndex, int nPackageType = PACKAGE_BAG);
	void	SortPackage		(ITEM_SORT_FUNC pfnCompare, int nPackageType);
	void	SortPetPackage	(int nMode);
	BOOL	GetChatEffect	(int& nEffect, OBJID& idItem);
	BOOL	DelItem			(OBJID id, BOOL bDelete=_DEL_PT);
	void	ClearItem		(void);
	BOOL	TryItem			(CItem* pItem);
	BOOL	TryItem			(OBJID idItem, int nPosition);
	BOOL	TryItemTarget	(CItem* pItem, OBJID idTarget);
	int		GetPackageLimit	(int nPackageType);
	void	UseItem			(OBJID id, OBJID idTarget = ID_NONE);
	void	RepairItem		(OBJID id, DWORD dwData = 0, DWORD dwData2 = 0);
	void	SendItemAction35	(OBJID id, DWORD dwData, DWORD dwData2);
	void	SellItem		(OBJID id);
	void	BuyItem			(OBJID idType);
	void	BuyItem			(OBJID idType, DWORD dwData, OBJID idShop = 0, UCHAR ucData13 = 0);
	BOOL	DropItem		(OBJID id, int x, int y);
	void	PickUpItem		(OBJID id, int x, int y);
	DWORD	GetMoney(){return m_dataMoney.GetValue();}
	void	SetMoney(DWORD dwMoney){m_dataMoney.SetValue(dwMoney);}
	DWORD	GetEmoney(){return m_dataEmoney.GetValue();}
	void	SetEmoney(DWORD dwEmoney){m_dataEmoney.SetValue(dwEmoney);}
public:
	DWORD	GetMonsterNameColor(int nMonsterLevel);
	CItem*	GetEquipment(int nPosition)	{ MYASSERT(nPosition-1>=0 && nPosition-1<_MAX_EQUIPMENT); return m_pEquipment[nPosition-1]; }
	void	SetEquipment(int nPosition, CItem* pItem);

	BOOL	EquipItem	(int nPosition, OBJID idItem);
	BOOL	UnequipItem	(int nPosition);

	CItem*	SearchEquipment	(OBJID idItem);

public:
	DWORD	GetMaxAtk();
	DWORD	GetMagicDef();
	DWORD	GetMaxMagicAtk();
	DWORD	GetDex();
	DWORD	GetMinAtk();
	DWORD	GetDef();

	DWORD	GetMaxLife();
	DWORD	GetMaxMana();
	DWORD	GetMaxXP();

	void	SetAutoAllot(DWORD dwAutoAllot){m_dwAutoAllot = dwAutoAllot;}
	DWORD	GetAutoAllot(void) {return m_dwAutoAllot;}

	int		GetAtkRange	(void);

public:
	BOOL	AddFriend		(CFriend* pFriend, int nType);
	BOOL	DelFriend		(OBJID id, int nType);
	void	QueryFriend	(OBJID id, int nType);
	void	ProcessFriend();
	void	QueryFriendReturn(int nType);
	OBJID	GetCurrentQueryFriendID(int nType);
	void ClearFriendList(int nType);
	void	ResetFriendInfo();

	BOOL MakeFriend		(OBJID id, int nType);
	void QueryFriendList();
	BOOL AcceptFriend	(OBJID id, int nType);
	BOOL BreakOffFriend	(OBJID id, int nType);

	int  GetFriendAmount(int nType);
	CFriend* GetFriend	(OBJID id, int nType);
	CFriend* GetFriendByIndex	(int nIndex, int nType);
	CFriend* GetFriendByName	(const char* pszName, int nType);
	void LeaveWords2Friend(OBJID idFriend, char* pszWords, int nType);
	void LeaveWords2Name(const char* pszName, char* pszWords);
	BOOL IsFriend1NoData08(OBJID idFriend);

	OBJID	GetIdFriendLastApply(int nType);
	void	SetIdFriendLastApply(OBJID id, int nType);
	const	char*	GetNameFriendLastApply(int nType);
	void	SetNameFriendLastApply(char* pszName, int nType);

	const   char*	GetFriendLastApplyInfo(int nType);
	void	SetFriendLastApplyInfo(const char* pszInfo, int nType);
	const	char*	GetFriendLastAcceptInfo(int nType);
	void	SetFriendLastAcceptInfo(const char* pszInfo, int nType);

public:
	BOOL	AddEnemy		(CEnemy* pEnemy);
	BOOL	DelEnemy		(OBJID id, BOOL bSendMsg = true);
	void	QueryEnemy		(OBJID id);
	void	ProcessEnemy	();
	void	QueryEnemyReturn(){m_bEnemyQueryReturn = true;}
	OBJID	GetCurrentQueryEnemyID(){return m_idEnemyQuery;}
	void	ClearEnemyList();

	int			GetEnemyAmount();
	CEnemy*	GetEnemy(OBJID id);
	CEnemy*	GetEnemyByIndex	(int nIndex);
	CEnemy*	GetEnemyByName	(const char* pszName);

public:
	bool	AddContact			(CContactPerson* pContact);
	void	ClearContactList	();
	int		GetContactAmount	();
	CContactPerson*	GetContact	(OBJID id);
	CContactPerson*	GetContactByIndex(int nIndex);
	CContactPerson*	GetContactByName(const char* pszName);
	int		GetContactLimit		();
	bool	IsContactFull		();
	bool	ApplyContact		(const char* pszName);
	bool	AcceptContact		(OBJID id);
	bool	RefuseContact		(OBJID id);
	bool	DelContact			(OBJID id, bool bSendMsg);
	void	ProcessContact		();
	void	QueryContact		(OBJID id);
	void	SetContactQueryReturn();
	const char*	GetContactApplyName();
	void	SetContactApplyName	(const char* pszName);

public:
	void	CloseTrade(BOOL	bSuc);
	void	OpenTrade(OBJID idPlayer);
	BOOL	IsTradeActive();

	DWORD	GetPlayerTradeMoney();
	CItem*	GetHeroTradeItemByIndex(int nIndex);
	CItem*	GetPlayerTradeItemByIndex(int nIndex);
	int		GetHeroTradeItemAmount();
	int		GetPlayerTradeItemAmount();
	char*	GetPlayerTradeName();
	char*	GetApplyTradeName();
	CItem*	GetPlayerTradeItem(OBJID idItem);

	void	SetPlayerTradeMoney(DWORD dwMoney);
	void	SetHeroTradeMoney(DWORD dwMoney);
	void	AddHeroTradeMoney(DWORD dwMoney);
	DWORD	GetPlayerTradeEmoney();
	void	SetPlayerTradeEmoney(DWORD dwEmoney);
	void	AddHeroTradeEmoney(DWORD dwEmoney);
	void	AddHeroTradeItem(CItem* pItem);
	void	AddPlayerTradeItem(CItem* pItem);
	void	TradePlayerAgree();
	void	AddApply(OBJID idPlayer);
	void	AddItemFalse(OBJID idItem);

	void	ApplyTrade(CPlayer* pPlayer);
	void	AcceptTrade();
	void	AgreeTrade();
	void	QuitTrade();

public:
	void	OpenPackage(OBJID idPackage, int nType, int nAmount, BOOL bForce);
	CItem*	GetPackageItem(OBJID idItem);
	void	SendEudPackageAction5(DWORD dwData);
	void	SendEudPackageAction4(DWORD dwData, DWORD dwData0A);
	int		GetPackageItemAmount();
	CItem*	GetPackageItemByIndex(int nIndex);
	void	AddPackageItem(CItem* pItem);
	int		GetPackageMaxItemAmount();
	void	QueryPackage();
	void	CheckInItem(OBJID idItem);
	void	CheckOutItem(OBJID idItem);
	int		GetPackageType()	{return m_objPackage.GetType();}
	void	ResetPackage();
	void	DelPackageItem(OBJID idItem);

public:
	void	DrawMoney		(DWORD dwMoney);
	void	SaveMoney		(DWORD dwMoney);
	__int64	GetSavedMoney	();
	void	SetSavedMoney	(__int64 i64Money);
	void	QueryMoney		();
	void	OpenBank		(OBJID idBank);
	void	CloseBank		();
	BOOL	DropMoney		(DWORD dwMoney, int x, int y);

public:
	int				GetTaskDialogLineAmount();
	TaskDialogLine*	GetTaskDialogLineByIndex(int nIndex);
	void			AddTaskDialogLine(TaskDialogLine* pLine);
	void			AnswerTaskDialog(int nIndex, char* pszEdit);
	void			CreateTaskDialog();

	void			ActiveNpc(OBJID idNpc, DWORD dwData);

	void			AddPlayerTaskList(OBJID idTask, const char* szTitle, UCHAR ucReqLev);
	void			ClearPlayerTaskList();
	DWORD			GetPlayerTaskAmout();
	ST_TASK_TITLE*	GetPlayerTaskIndex(int nIndex);
	void			SetPlayerTaskListType(int nType)	{m_dwPlayerTaskListType = nType;}
	void			QueryPlayerTaskAcceptedList(OBJID idLast);
	void			QueryPlayerTaskUnacceptedList(OBJID idLast);
	void			QueryPlayerMyTaskList(OBJID idLast);
	void			QueryPlayerTaskDetial(OBJID idTask);
	void			AcceptPlayerTask(OBJID idTask);
	void			CancelPlayerTask(OBJID idTask);
	void			WantPk(const char* pszName, const char* pszTitle, const char* pszDesc,
						DWORD dwMoney, UCHAR ucRankReq,OBJID idItem0,
						OBJID idItem1, OBJID idItem2, OBJID idItem3,
						OBJID idItem4);
	void			WantItem(const char* pszName,  const char* pszTitle, const char* pszDesc,UCHAR ucType,
						DWORD dwDurability, UCHAR ucAddition, UCHAR ucDegree,
						WORD dwMoney, UCHAR ucRankReq,OBJID idItem0, OBJID idItem1, OBJID idItem2, OBJID idItem3,
						OBJID idItem4);
	void			AddEudPurchase(const HeroEudPurchase& info);
	HeroEudPurchase*	GetEudPurchaseByIndex(int nIndex);
	int				GetEudPurchaseAmount();
	void			ClearEudPurchase();
	void			QueryEudPurchase(int nPosX, DWORD dwData, int nPosY);
	void			ChangeEudPurchase(int nIndex, DWORD dwData);
	void			CancelEudPurchase(int nIndex);
public:

public:
	virtual void	ReplaceStatus	(CRoleStatus status);

private:

private:

public:
	void	SetPkMode(int nPkMode, BOOL bSubmit = true);
	int	GetPkMode(){return m_nPkMode;}
private:
	BOOL	CanPk	(CPlayer* pTarget, BOOL bAlways = false);

private:

private:
	void			DestroyWeaponSkill();
	CWeaponSkill*	GetWeaponSkillByType(DEQUE_WEAPONSKILL& setSkill, int nType);
	void			AddNewWeaponSkill(DEQUE_WEAPONSKILL& setSkill, int nSkillType, DWORD dwLevel, DWORD dwExp);

	void			CreateLevelExp();

public:
	void			LoadMusicInfo();
	CPlayer*		GetPetRole(OBJID idPet);
	CPet*			GetPetByItemID(OBJID idItem);
	CPet*			GetPet(OBJID idPet, int nSource = 0);
	int				GetPetItemAmount()	{return (int)m_setPetItem.size();}
	OBJID			GetPetItemID(int nIndex);
	CPet*			GetPetByItem(OBJID idItem, int nSource = 0);
	void			AddPetRole(CPet* pPet, int nSource);
	void			AddPetKept(CPet* pPet);
	CPet*			GetPetKeptByItemID(OBJID idItem);
	CPet*			GetPetKeptByIndex(UINT uIndex);
	CPet*			GetPetKept(OBJID idPet);
	CItem*			GetItem4628ByIndex(int nIndex);
	int				GetItem4628Amount();
	void			AddItem4628(CItem* pItem);
	CItem*			GetItem4628(OBJID idItem);
	void			DelPetRole(OBJID idPet, int nSource = 0);
	void			KeepPetItem2AndKillPets();
	void			StopLifeSkill();
	void			ClearMercenaryData()	{m_setData4E80.clear();}
	void			AddData4E80(OBJID id)	{m_setData4E80.push_back(id);}
	void			SendMercenaryAction1(int nData);
	void			SendMercenaryAction5();
	void			SendMsg2046Action1();
	void			AddTaskState(OBJID id, DWORD dwData);
	void			ClearTaskState();
	void			DelTaskState(OBJID id);
	void			SendTaskAction3();
	void			SendTaskAction5(DWORD dwData);
	void			SendTaskAction7(DWORD dwData);
	void			SelectTask(OBJID id);
	TaskInfo*		GetTaskByStateIndex(int nIndex);
	TaskInfo*		GetTaskByIdIndex(int nIndex);
	TaskInfo*		GetTask(OBJID id);
	void			SetTaskState(OBJID id, DWORD dwData);
	BOOL			DestroyTask();
	BOOL			LoadTask();
	void			ClearChatFriend();
	void			AddChatFriend(const char* pszName, bool bLoad);
	int				GetChatFriendAmount();
	char*			GetChatFriendByIndex(int nIndex);
	char*			FindChatFriend(const char* pszName);
	void			DelChatFriend(const char* pszName);
	void			AddChatCur(const char* pszName, bool bLoad);
	void			ClearChatCur();
	int				GetChatCurAmount();
	char*			GetChatCurByIndex(int nIndex);
	void			AddChatNear(const char* pszName);
	char*			GetChatNearByIndex(int nIndex);
	void			ClearChatNear();
	int				GetChatNearAmount();
	void			ResetPackage2()					{m_objPackage2.Reset();}
	void			AddPackage2Item(CItem* pItem)	{if (pItem) m_objPackage2.AddItem(pItem);}
	void			DelPackage2Item(OBJID idItem)	{m_objPackage2.DelItem(idItem);}
	void			QueryPackage2();
	int				GetPackage2ItemAmount();
	CItem*			GetPackage2ItemByIndex(int nIndex);
	void			CheckInItem2(OBJID idItem);
	void			CheckOutItem2(OBJID idItem);
	void			ProcessPackage2Time();
	void			OpenPackage2(OBJID id, int nData);
	void			SetItemTypeName533C(OBJID idType);
	void	QueryMyTeacherBoard();
	void	QueryTeacherBoardList(int nIndex);
	void	QueryTeacherBoardInfo(OBJID idTBoard);

	void	UpTeacherBoard(char* pszTitle,char* pszInfo);
	void	CancelTeacherBoard(OBJID idAnnounce);
	void	RequestTeacherBoard(OBJID idUser);

	ST_ANNOUNCE_TITLE* GetAnnounceByIndex(int nIndex);
	int				   GetAnnounceAmount();
	void			   AddAnnounceList(OBJID idAnnounce,const char* szTitle);
	void			   ClearAnnounceList();

	void	QuerySecSchoolMember(OBJID IdMember);
	int		GetSecSchoolMemberAmount();
	const char*	GetSecSchoolMemberByIndex(int nIndex);
	void	AddSecSchoolMember(char* strName);

	void			SetQuerySchoolMember(bool bFlag)	{m_bQuerySchoolMember = bFlag;}
	void			QuerySchoolMember();
	BOOL	AddSchoolMember(CSchoolMember* pSchoolMember);	
	BOOL	DelSchoolMember(OBJID id);
	BOOL	UpdataSchoolMember(OBJID id,UCHAR ucStatus,char* pszName,UCHAR ucRelation,char* pszMate,UCHAR ucLevel,UCHAR ucProfession,USHORT usPkValue,UCHAR ucNobilityRank,DWORD dwSynID_Rank,DWORD dwData,UCHAR ucData48,
								USHORT usData3C, UCHAR ucData49, UCHAR ucData4A, DWORD dwData54, USHORT usData58);
	BOOL	IsHaveTeacher();
	BOOL	IsHaveStudent();
	int		GetSchoolMemberAmount();
	CSchoolMember* GetSchoolMember(OBJID id);
	CSchoolMember* GetSchoolMemberByIndex	(int nIndex);
	CSchoolMember* GetSchoolMemberByName	(const char* pszName);

	void		ClearSchoolMemberList();

	BOOL	TeacherApply(OBJID idPlayer);
	BOOL	StudentApply(OBJID idPlayer);
	BOOL    DismissStudent(OBJID idPlayer);
	BOOL    LeaveTeacher();
	BOOL	AgreeTeacherApply();
	BOOL	AgreeStudentApply();

	void	SetLastTeacherApply(OBJID idPlayer, DWORD dwData);
	void	SetLastStudentApply(OBJID idPlayer, DWORD dwData);
	const	char*	GetLastTeacherApply();
	const	char*	GetLastStudentApply();
	CSchoolMember*	GetTeacher();
	void			ClearSchoolMemberList2();
	BOOL			AddSchoolMember2(CSchoolMember* pSchoolMember);
	CSchoolMember*	GetSchoolMember2(OBJID id);
	CSchoolMember*	GetSchoolMemberByIndex2(int nIndex);
	CSchoolMember*	GetSchoolMemberByName2(const char* pszName);
	int				GetSchoolMemberAmount2();
	BOOL			SetSchoolMemberData4C(OBJID id, DWORD dwData4C, DWORD dwData50, DWORD dwData68);
	void			SetSchoolMemberData5C(OBJID id, float fData5C, DWORD dwData60, float fData64);
	DWORD			TakeCheckWord()	{DWORD dw = m_dwCheckWord; m_dwCheckWord = 0xA3C9F; return dw;}
	void			AnswerMotionCheck();
public:
	CWeaponSkill*	GetWeaponSkill(int nWeaponSkillType);
	void			AddNewWeaponSkill(int nSkillType, DWORD dwLevel, DWORD dwExp);

public:
	void			TeamCreate();
	void			TeamApplyJion(OBJID idTarget);
	void			TeamLeave();
	void			TeamAcceptInvite();
	void			SetTeamLeaderPos(CMyPos pos)	{ m_objTeam.m_posLeader = pos, m_dwLastQueryTeamLeader = ::TimeGet();}
	DWORD			GetTeamLeaderFlashTime()		{ return m_dwLastQueryTeamLeader;}
	CMyPos			GetTeamLeaderPos(void)			{ return m_objTeam.m_posLeader; }
	void			SetTeamMoneyAccess(BOOL bAccess);
	void			SetTeamItemAccess(BOOL bAccess);
	BOOL			IsTeamClosed(){return m_objTeam.IsTeamClosed();}
	void			TeamInvite(OBJID idTarget);
	void			TeamKickOut(OBJID idTarget);
	void			TeamDismiss();
	void			TeamClose();
	void			TeamOpen();
	void			TeamAgreeApply();
	char*			GetTeamApplyerName();

	void			ClearTeamMember();
	void			SetTeamMemberHp(OBJID idMember, int nHp);
	void			SetTeamMemberMaxHp(OBJID idMember, int nMaxHp);
	int				GetTeamMemberAmount();
	TeamMemberInfo* GetTeamMemberInfo(int nIndex);
	TeamMemberInfo* GetTeamMemberInfoByID(OBJID idMember);
	BOOL			SetTeamLastApply(OBJID idPlayer, const char* pszName = NULL);
	void			AddTeamMember(TeamMemberInfo* pInfo);
	void			DelTeamMember(OBJID id);
	void			CloseTeam();
	void			OpenTeam();
	BOOL			IsTeamMember(OBJID idPlayer);
	BOOL			IsTeamMember(char* pszPlayer);

	BOOL			IsTeamLeader();
	void			SetTeamMemberFace(OBJID idMember, int nFace);
	BOOL			SetTeamInvite(OBJID idPlayer, UCHAR ucProfession, UCHAR ucData, DWORD dwData17F4, DWORD dwData17EC, UCHAR ucData17F0, const char* pszName);
	BOOL			TeamSwapLeader(OBJID idMember);
	void			TeamAction21(OBJID idMember);
	void			SetTeamData17C0(DWORD dwData);
	void			ClearTeamData();
	int				FindTeamApply(OBJID id);
	void			SetTeamDataE4(DWORD dwData, UCHAR ucData);
	void			SetAutoJoin(BOOL bOn);
	void			SetAutoAccept(BOOL bOn);
	void			SetTeamAccess17(BOOL bOn);
	void			SetTeamAccess19(BOOL bOn);
	void			SetTeamGemAccess(BOOL bAccess);
	void			SendAction2561(DWORD dwData);
	void			ReCallPetItem2();
	int				GetPetRoleAmount(int nSource)	{if (nSource == 0) return (int)m_setPet.size(); if (nSource == 1) return (int)m_setPet2.size(); return 0;}
	CPet*			GetPetRoleByIndex(int nIndex, int nSource);
	void			SetIdData1D90(OBJID id)	{m_idData1D90 = id;}
	OBJID			GetIdData1D90()	{return m_idData1D90;}
	void			SendPetTalent(OBJID idItem, int nTalent, int nUnused);
	bool			TestPetTalent(OBJID idItem, int nTalent);
	void			AttachPetMagic(OBJID idItem);
	void			ResetPetMagic(OBJID idUnused);
	void			SendPetAction260C(DWORD dwFirst, OBJID idItem);
	void			SendPetAction260A(DWORD dwFirst, OBJID idItem, int nMagic);
	void			SendPetAction260B(DWORD dwFirst, OBJID idItem, DWORD dwData);
	void			SendPetAction260E(DWORD dwFirst, OBJID idItem, int nPosX, int nPosY);
	void			GetData4CD8(int nIndex, DWORD* pData0, DWORD* pData1, DWORD* pData2);
	void			SendPetAction260D(DWORD dwFirst, OBJID idItem);
	void			SendPetItemAction29(OBJID idItem, OBJID idMagic);
	void			ClearPetKept();
	void			QueryPlayer260F(OBJID idPlayer);
	void			UnAttachPetItems();
	void			CallPetItems3();
	void			AttachPetItems3();
	BOOL			CallPetItem(OBJID idItem);
	void			ClearIdData1A30();
	void			FillIdData1A30();
	BOOL			HasIdData1A30(CItem* pItem);

public:
	char*			GetProfessionalName(DWORD dwIndex);

private:

	void		 ShowFly();

	void		 ShowTransform();


public:
	void		 BeginFly(DWORD dwMagicType, DWORD dwLevel);
	BOOL		 IsTransform();
	void		 BeginTransForm(DWORD dwMagicType, DWORD dwLevel);
	void		 ProcessAbortTransformDialog();
public:
	void		DestroyMagicSet();
	void		AddMagic(OBJID idMagic, DWORD dwLevel, DWORD dwExp);
	void		DelMagic(OBJID idMagicType);
	void		GetMagicTypeBySort(DWORD dwActionSort, vector<DWORD>& setMagicType);
	void		DestroyMagicSet2();
	CMagic*		GetMagic2(OBJID idType);
	BOOL		CanUseMagicHere(CMagic* pMagic);
	void		StartMagicBusy(DWORD dwDuration);
	void		EndMagicBusy();
	void		ProcessMagicBusy();
	int			GetMagicAmount();
	int			GetTeamMagicAmount();
	CMagic*		GetTeamMagicByIndex(int nIndex);
	CMagic*		GetMagicByIndex(int nIndex);
	CMagic*		GetMagic(OBJID idType);

	BOOL		IsXpSkillEnable() {return m_bXpSkillEnable;}
	int			GetTeamSkillAmount();
	CMagic*		GetTeamSkillByIndex(int nIndex);
	int			GetXpSkillAmount();
	CMagic*		GetXpSkillByIndex(int nIndex);

	int			GetKongfuAmount();
	CMagic*		GetKongfuByIndex(int nIndex);

	void		MagicAttack(OBJID idMagicType, OBJID idPlayer, BOOL bForce=false, int nCombie=0);
	void		MagicAttack(OBJID idMagicType, CMyPos posTarget, int nCombie=0);
	void		AddCombieSkill(CombieSkillInfo* pInfo);
	CombieSkillInfo*	GetCombieSkill(OBJID idSkill);
	void		ClearCombieSkill();
	CombieSkillInfo*	GetCombieSkillByIndex(int nIndex);
	void		QueryCombieSkill();
	int			GetLifeSkillAmount();
	CLifeSkill*	GetLifeSkillByIndex(int nIndex);
	CLifeSkill*	GetLifeSkill(OBJID idType);
	DWORD		GetLifeSkillData14();
	void		EmptyLifeSkillCall(DWORD dwData, OBJID idRole);
	void		AddLifeSkill(OBJID idType, DWORD dwLevel, DWORD dwExp);
	void		DestroyLifeSkill();
	DWORD		Ping(BOOL bSend);
	void		SetPing(DWORD dwServerTime);
	DWORD		GetMagicDelay(){return _MAGIC_DELAY - _MAGIC_DECDELAY_PER_LEVEL*this->GetProfessionLevel();}
	void		AbortIntone();
	void		ProcessMagic();
private:

public:
	void	SetLastSynAlly(OBJID idAlly){m_idLastSynAlly = idAlly;}
private:

public:
	SynMemberInfo* GetReturnSynMemberInfo(){return &m_objSynMemberInfo;}
	SyndicateInfo* GetReturnSyndicateInfo(){return &m_QuerySynInfo;}
	SyndicateInfo* GetSynInfo6328(){return &m_objSynInfo6328;}
	void	SetData6360(OBJID id){m_idData6360 = id;}
	void	SetData6308(DWORD dwData){m_dwData6308 = dwData;}
	void	SetData5E10(DWORD dwData);
	void	SetData5E28(DWORD dwData){m_dwData5E28 = dwData;}
	DWORD	GetData5E28();
	void	SetData6364(BYTE ucData){m_ucData6364 = ucData;}

	void		SetSynListIndex(int nIndex){m_nSynListIndex = nIndex;}
	void		SetSyndicateRank(USHORT usRank);
	void		SetLastSyndicateApplyID(OBJID idApply);
	void		SetLastSyndicateID(OBJID idSynDicate);
	OBJID		GetLastSyndicateID();
	OBJID		GetLastSyndicateApplyID()	{ return m_idLastSyndicateApply; }
	void		SendSyndicateAnnounce(char* pszStr);
	void		SyndicateApplyJoin(OBJID idTarget);
	void		SynDicateAcceptJoin();
	void		SyndicateApplyInvite(OBJID idTarget);
	void		SyndicateAcceptInvite();
	void		LeaveSyndicate();
	void		SetSyndicateAnnounce(char* pszWord);
	char*		GetSyndicateAnnounce();

	void		QuerySynMemberList(OBJID idSyn, int nIndex, BOOL bFlag);
	int			GetSynMemberAmount();
	SynMemberInfo*	GetSynMemberByIndex(int nIndex);
	void		ClearSynMember();
	void		AddSynMember(char* pszMember);
	void		SendAction257E(DWORD dwData);
	SynMemberInfo*	FindSynMember(OBJID idMember);
	OBJID		AddSynMemberEx(char* pszMember);
	void		ClearAntagonizeSyn(char* pszName);
	void		SendSynName25(char* pszName);
	void		SetData1834(DWORD dwData);
	DWORD		GetData1834();
	void		SetData1838(USHORT usData);
	USHORT		GetData1838();
	void		SetData1840(USHORT usData);
	USHORT		GetData1840();
	void		SetSynMemberRank(OBJID idMember, USHORT usRank);
	void		RequestSynRank(SynMemberInfo* pInfo, USHORT usRank);
	void		RequestSynRankOnce(SynMemberInfo* pInfo, USHORT usRank);
	void		RequestSynRank990(SynMemberInfo* pInfo);
	void		RequestSynRank610(SynMemberInfo* pInfo, USHORT usRank);
	void		RequestSynRank510(SynMemberInfo* pInfo, USHORT usRank);
	void		SendSynRank(OBJID idMember, USHORT usRank);
	void		SendSyn7C(OBJID idTarget, char* pszName);
	void		SendSyn7E();
	void		SendSyn7B();
	void		SendSyn8A();
	void		SendSyn8B();
	void		SendSyn7A();
	void		SetData183C(DWORD dwData);
	DWORD		GetData183C();
	void		SetData1844(const char* pszData);
	const char*	GetData1844();
	bool		IsSynRank602(USHORT usRank);
	HeroInfo1510*	GetInfo1510();
	void		SetInfo1510(const HeroInfo1510* pInfo);
	void		Send2051Action10();
	DWORD*		GetData14DC();
	void		SetData14DC(const DWORD* pData);
	void		Send2051Action13(const char* pszName);
	void		Contribute2051(DWORD dwMoney);
	void		Send2051Action20();
	char*		GetData1560();
	void		SetData1560(const char* pszWords);
	void		SendTalk2130(char* pszWords);
	void		DelSynRecord2640(OBJID idRecord);
	void		DelSynRecord2650(OBJID idRecord);
	BOOL		HasSynRecord2640(OBJID idRecord);
	BOOL		HasSynRecord2650(OBJID idRecord);
	void		ClearAllySyn(OBJID idTarget);
	void		SendAction2671();
	void		DelSynRecord(OBJID idSyn);
	void		DelSynMember(OBJID idMember);
	void		SetData62D4(DWORD dwData);
	void		SetData62D8(DWORD dwData);
	void		SetData62E0(DWORD dwData);
	void		SetData62DC(DWORD dwData);
	int			GetSpecialRankValue(USHORT usRank);
	void		SendSyn88(OBJID idTarget);
	void		QuerySynRankAmount();
	BOOL		IsSynRankFull(USHORT usRank);
	void		GetSynRankData(USHORT usRank, DWORD* pdwLimit, DWORD* pdwAmount);
	void		UpdateSynMemberRank(OBJID idMember, USHORT usRank);
	void		SendName109(DWORD dwData, DWORD dwSlot);
	void		ResetNamedSynMember(USHORT usRank);
	DWORD		GetSynAttr636C(USHORT usType, int nKind);
	DWORD		GetSynAttr637C(int nType, int nKind);
	void		SendName111(USHORT usPosX, int nData, USHORT usPosY);
	void		SendAction2678();
	void		SendName110(const char* pszName);
	HeroRecord63AC*	FindRecord63AC(OBJID idRecord);
	void		SendSyn8C(OBJID idTarget);
	void		SendSyn89(OBJID idTarget, USHORT usData);
	void		SendName114();
	void		SendName115();
	void		ClearRecord63AC();
	void		SendSyn8D();
	USHORT		GetHeroRank602();
	bool		IsHeroSpecialRank();
	void		SendName129(DWORD dwData, USHORT usData);
	void		CollectSynMembers(USHORT usRank);
	SynMemberInfo*	GetData6468(int nIndex);
	void		SetData65C4(DWORD dwTime);
	void		ClearSynAttr6604();
	void		QuerySynMemberEx(char* pszName, DWORD dwData);
	DWORD		GetSynInfo6328Population();
	DWORD		GetSynInfo6328Rank();
	void		QuerySynAttr(DWORD dwData);
	void		SendName132(DWORD dwData);
	void		SendName133(const char* pszName);
	UCHAR		GetSynInfo6328Data37();
	void		ClearData6468();
	BOOL		IsAllEquipmentNonsuch();

public:
	BOOL ReBorn(DWORD dwData);
	BOOL IsRebornEnable()	{ return (this->IsGhost() && (::TimeGet() - m_timeGhost) > 20000); }

public:

public:
public:
	void	QueryRole0x22(OBJID idRole);

public:
	void LockBooth(CPlayer* pTarget);
	BOOL CanBooth(CPlayer* pTarget);

private:
public:
	void ProcessMousePlayer();
	BOOL FixMousePlayer();
	void CreateMousePlayer(int nLookType, BOOL bTerrain = false);
	int  GetMousePlayerDir(int nUnused);
	int  SetMousePlayerDir(int nDir);
	void PutMousePlayer();
	bool HasMousePlayer();
	void DelMousePlayer();
public:
	void DelNpc(OBJID idNpc);

public:
public:
public:
	void ApplyLanding();

private:

public:
	void BeginChangeUp(OBJID idMagicType, DWORD dwDelay);
	void StopChargeUp();
	void ShowChargeUp();

public:
	void	ShowArrow(int nOffset);

public:
	void	SetIDWhoAttackMe(OBJID id);
	void	SetIDMyTarget(OBJID id);
	OBJID	GetIDWhoAttackMe(){return m_idWhoAttackMe;}
	OBJID	GetIDMyTarget(){return m_idMyTarget;}
	OBJID	GetSpecialTarget();
	DWORD	GetTimeWhoAttackme(){return m_dwTimeWhoAttackMe;}
	void	AddPet(OBJID idPet);
	void	DelPet(OBJID idPet);
	int		GetCallPetAmount() {return m_setPetInfo.size();}
	CPet*	GetPetByIndex(int nIndex);
	CPet*	GetPetByIndex2(int nIndex);
	void	ClearPet();
	BOOL	CheckPet(OBJID idPet);
	void	SetActionMessage(const char* pszStr);
	char*	GetActionMessage();
	void	ProcessLifeForeCast();
	virtual void	SetData(DWORD dwDataType, DWORD dwData);
	void	EvolveEudemon(OBJID idPetItem, int nMode);
	void	SendDialogAction(DWORD dwData0, DWORD dwData1, int nMode);
	void	ReboneEudemon(OBJID idPetItem, OBJID idGem);
	void	EnhanceEudemon(OBJID idPetItem, OBJID idGem);
	void	CallEudenmon(OBJID idPetItem, int nSource = 0);
	void	RenameEudenmon(OBJID idPetItem, char* petName);
	void	KillEudenmon(OBJID idPetItem);
	void	AttachEudemon(OBJID idPetItem);
	void	UnAttachEudemon(OBJID idPetItem);
	void	CollectRes(OBJID idRes);
	void	ProcessMusic();
	void	SendAction259C();
	void	SendAction261A(DWORD dwData, BOOL bSelf, DWORD dwFirst);
	void	SendPackage78Action4(DWORD dwData, DWORD dwData0A);
	void	SendPackage78ActionB(DWORD dwData);
	DWORD*	GetMsg2050Data(OBJID idItem);
	void	SendAction259D();
	void	SendAction259E();
	void	AddRadarMark(OBJID idMap, int nType, DWORD dwData, int nPosX, int nPosY);
	void	DelRadarMark(DWORD dwData);
	int		GetEquipGemPoints(int* pGem, int* pSuper, int* pLow);
	int		GetEquipSetBonus(int* pQuality, int* pLevelShort, int* pAddition, int* pGem, int* pFull);
	int		GetPetPackageBonus();
	int		GetRealmEffectValue();
	int		GetNobilityPenalty();
	int		GetSynTotemBonus();
	void	SendItemAction(DWORD dwData, OBJID id, int nMode, BOOL bTeam);
	void	SendAction2615(DWORD dwFirst, DWORD dwData);
	void	SendAction2613(DWORD dwFirst, DWORD dwData);
	void	SendAction2614(USHORT usDir);
	void	SendItemAction38(OBJID id);
	void	SendItemAction36(int nMode, OBJID id, DWORD dwData);
	CItem*	GetListItem(int nIndex, int nList);
	int		GetListItemAmount(int nList);
	CItem*	GetItemBySource(OBJID idItem, int nSource);
	void	SendAction2620(DWORD dwData0, DWORD dwData1);
	void	ProcessPetOrder();
	int		GetPetOrder(OBJID idItem);
	void	SetData5F48(DWORD dwData);
	DWORD	GetData5F48();
	void	ShowScrollText(const char* pszText, int nPosX, int nPosY, int nWidth, DWORD dwColor, DWORD dwRectColor);
	void	SendAction2626(DWORD dwData);
	void	SendAction2627(DWORD dwData);
	void	AddRecord149C(const PlayerLinkRec* pRec);
	PlayerLinkRec*	GetRecord149C(OBJID id, OBJID idQuery);
	void	ClearRecord149C();
	void	ClearRecord14AC();
	void	Send2051Action11();
	void	AddRecord14AC(const HeroRecord14AC* pRec);
	HeroRecord14AC*	GetRecord14AC(OBJID id);
	HeroRecord14AC*	GetRecord14ACByName(const char* pszName);
	void	Send2051Action7(OBJID id);
	void	Send2051Action21(DWORD dwData);
	HeroRecord14AC*	GetRecord14ACByIndex(int nIndex);
	int		GetRecord14ACAmountByData6(DWORD dwData);
	int		GetRecord14ACAmount();
	const char*	GetRecordTitle(USHORT usData);
	void	DelRecord14AC(OBJID id);
	void	Send2051Action8();
	void	Send2051Action6();
	HeroRecord1448*	GetRecord1448();
	void	SetRecord1448(const HeroRecord1448* pRec);
	void	SetRecord1474(const HeroRecord1448* pRec);
	HeroRecord1448*	GetRecord1474();
	void	Send2051Action5(DWORD dwData);
	void	Send2051Action3(DWORD dwData);
	void	Send2051Action2(DWORD dwData);
	void	Send2051Action4(DWORD dwData);
	void	SendPackageItemAction(OBJID id, BOOL bPackage);
	void	SendPetAction263C(OBJID idItem);
	int		GetPetRankBonus();
	void	SetMap1884(DWORD dwKey, DWORD dwValue);
	DWORD	GetMap1884ByClass(const char* pszClass);
	void	SendItemAction40(OBJID id);
	void	SendItemAction41(OBJID id);
	void	SendItemAction42(OBJID id, DWORD dwData);
	void	SetRecord61E0(DWORD dwData40, DWORD dwData44, DWORD dwData48, DWORD dwData4C, int idArea);
	void	SetData624C(const DWORD* pData);
	void	SendPetAction2638(OBJID idItem);
	DWORD*	GetData624C();
	void	SendDataArray63(DWORD dwData1, DWORD dwData0);
	void	SendDataArray65();
	void	SetData6264(OBJID id);
	void	StripTalkMark(char* pszText, int nSize);
	BOOL	CopyTalkWords(const char* pszWords, char* pszShow, char* pszSend, int nSize, OBJID& idItem);
	void	RecordTalk(const char* pszWords, const char* pszTarget);
	enum { TF_DATA0 = 0, TF_DATA1, TF_MAX };
	void	SetTalkMark(int nType);
	BOOL	TestTalkMark();
	void	ResetTalkRecord();
	void	SendItemAction67(DWORD dwData2, DWORD dwData);
	void	SendItemAction65(DWORD dwData2, DWORD dwData);
	void	SendItemAction69(OBJID id, DWORD dwData);
	void	SendItemAction6A(OBJID id, DWORD dwData);
	IPkGame*		QueryPkGame();
	ISynTotem*		QuerySynTotem();
	IMonsterFace*	QueryMonsterFace();
	CDefShare*		QueryDefShare();
	CMateInTeam*	QueryMateInTeam();
	CHeroData6298*	GetData6298();
	IQuiz*			QueryQuiz();
	CPotencyShare*	QueryPotencyShare();
	CSysTip*		QuerySysTip();
	CAutoRun*		QueryAutoRun();
	CSynPrompt*		QuerySynPrompt();
	CAntiAddiction*	QueryAntiAddiction();
	const char*	GetData5E14Name();
	void	SetData1C60(DWORD dwData1C60, DWORD dwData1C64);
	DWORD	GetData1C60();
	DWORD	GetData1C64();
	void	SetData1C68(DWORD dwData);
	DWORD	GetData1C68();
	int		SetData5FF8(DWORD dwData5FFC, DWORD dwData5FF8);
	int		SetData6000(DWORD dwData6004, DWORD dwData6000);
	void	SetData5FF8And6000(DWORD dwData5FFC, DWORD dwData5FF8, DWORD dwData6004, DWORD dwData6000);
	void	GetData5FF8And6000(DWORD& dwData5FFC, DWORD& dwData5FF8, DWORD& dwData6004, DWORD& dwData6000);
	DWORD	GetData600C();
	void	SetData600C(DWORD dwData);
	void	QueryItem6288Count();
	void	AddItem6288(CItem* pItem);
	CItem*	GetItem6288(int nIndex);
	void	DelItem6288(OBJID idItem);
	int		GetItem6288Amount();
	CStateFlag*		QueryStateFlag();
	void	SendName30(const char* pszName);
	void	SendAction266B(OBJID idPlayer, USHORT usDir, DWORD dwData);
	IRecordMap*		QueryRecordMap();
	void	SendAction266D(DWORD dwData);
	bool	CanAttackPlayer(CPlayer* pTarget);
	int		GetTalentValue(CItem* pItem, int nTalent);
	void	SendItemAction6C(OBJID id, DWORD dwData);
	void	SendItemAction77(OBJID id);
	void	SendItemAction6D(OBJID id);
	void	SendAction266E(DWORD dwFirst, DWORD dwData);
	void	SendName31(CEncryptString* pString);
	static __int64	SumProffer(const DWORD* pdwData)
	{
		__int64 i64Sum = (__int64)(int)pdwData[4] + (int)pdwData[3] + (int)pdwData[2] + (int)pdwData[1] + (int)pdwData[0];
		if (i64Sum >= 0 && i64Sum > 0x7FFFFFFF)
			return 0x7FFFFFFF;
		return i64Sum;
	}
	__int64	GetData2768Sum();
	DWORD	GetData2768();
	void	SetData2768(DWORD dwData);
	DWORD	GetData276C();
	void	SetData276C(DWORD dwData);
	DWORD	GetData2770();
	void	SetData2770(DWORD dwData);
	DWORD	GetData2774();
	void	SetData2774(DWORD dwData);
	DWORD	GetData2778();
	void	SetData2778(DWORD dwData);
	DWORD	GetData277C();
	void	SetData277C(DWORD dwData);
	DWORD	GetProfferEmoney();
	void	SetProfferEmoney(DWORD dwData);
	void	SetOtherProfferEmoney(DWORD dwData);
	void	SetDayTimes(BYTE ucYear, BYTE ucMonth, BYTE ucDay, BYTE ucData, WORD usSunRise, WORD usSunSet, WORD usPassed);
	int		GetDayMonthDay();
	BYTE	GetDayYear()	{return m_ucDayYear;}	BYTE	GetDayMonth()	{return m_ucDayMonth;}
	BYTE	GetDayDay()		{return m_ucDayDay;}
	void	ShowLunarHint();
	void	ShowLunarHintItem(OBJID idItem);
	void	ShowLunarHintPlace(OBJID idItem, DWORD dwIndex);
	void	ProcessLunarMagic();
	void	ClearRecord2780();
	void	SendName106(DWORD dwPosX, DWORD dwPosY);
	HeroRecord2780*	GetRecord2780(int nIndex);
	USHORT	GetRecord2780Amount();
	void	AddRecord2780(const char* pszText);
	void	ClearRecord27B0();
	USHORT	GetRecord27B0Amount();
	void	SendName107(DWORD dwData);
	void	SetData27E0(USHORT usData);
	USHORT	GetData27E0();
	void	AddRecord27B0(const char* pszText);
	HeroRecord27B0*	GetRecord27B0(int nIndex);
	void	SendRecord27B0(int nIndex);
	void	SetHeroMount(OBJID idType);
	typedef int		(CHero::*PWDTIP_AMOUNT)();
	typedef CItem*	(CHero::*PWDTIP_ITEM)(int nIndex);
	void	ClearHeroMount();
	void	UseMountItem(OBJID idItem);
	void	SetData1444(DWORD dwData);
	DWORD	GetData1444();
	void	SetData142C(const char* pszData);
	const char*	GetData142C();
	void	SetData1440(DWORD dwData);
	DWORD	GetData1440();
	void	SetData143C(DWORD dwData);
	DWORD	GetData143C();
	void	Send2051Action24();
	void	Send2051Action26On();
	void	Send2051Action25(DWORD dwData);
	void	Send2051Action26Off();
	void	SendAction2645(DWORD dwData);
	void	SendAction2646One();
	void	SendAction2646Two(DWORD dwFirst);
	void	SendName53(DWORD dwData);
	void	SetData62E4(char c0, char c1, char c2);
	char*	GetData62E4();
	void	SendName51(const int* pData, DWORD dwData);
	void	SendAction2673(DWORD dwData, USHORT usDir);
	DWORD	GetData630C();
	BOOL	TestPwdProtectTip(BOOL bWrite);
	void	ShowPwdProtectTip(int nType);
	CItem*	GetBagItemByIndex(int nIndex);
	int		GetBagItemAmount();
	BOOL	HasDoubleGemEquipment();
	BOOL	HasGoodEquipment();
	BOOL	HasEudemonRank15(int nList);
	BOOL	HasEudemonGem5(int nList);
	int		GetPwdTipEquip();
	int		GetPwdTipList(PWDTIP_AMOUNT pfnAmount, PWDTIP_ITEM pfnItem);
	int		GetPwdTipEudemon();
	BOOL	IsPwdTipCompatible();
	BOOL	CanUseMountItem(CItem* pItem);
	void	SetData6318(DWORD dwData);
	void	StampData631C();
	void	ProcessMountItem();
	void	SendAction2674();
	IEntryMap*		QueryEntryMap();
	INobility*		QueryNobility();
	void	Send2051Action28();
	void	Send2051Action29();
	void	SendAction2677(DWORD dwFirst, DWORD dwData);
	void	ShowRiseStar(int nStar);
	void	ProcessRiseStar();
	void	ShowRiseStarEffect();
	void	SendAction267C();
	void	SendAction267D();
	BOOL	TestFriendData08(OBJID idFriend);
	void	ClearEudemonData24();
	void	SendItemAction70(DWORD dwData);
	void	SendItemAction71();
	void	SetData1BF4(DWORD dwData);
	DWORD	GetData1BF4();
	DWORD	QueryData5E10(BOOL bQuery);
	void	SendName121();
	void	SendName122();
	void	SendAction267F(int nData);
	void	SendAction267E(DWORD dwData);
	void	SendItemAction73();
	void	SendItemAction72(DWORD dwData, bool bAction76);
	void	SetData63C4(BYTE ucData);
	BYTE	GetData63C4();
	DWORD	GetPlayerRelation(CPlayer* pPlayer);
	DWORD	GetRelation(OBJID idPlayer);
	void	SendNameRank(int nType, DWORD dwData);
	void	SetRankList(int nPage, const VEC_NAMERANK& setInfo);
	int		GetRankListAmount(int nPage);
	NameRankInfo*	GetRankListInfo(int nPage, int nIndex);
	bool	HasRankList(int nPage);
	void	ClearRankList();
	void	AddFlowerRecord(const char* pszName, DWORD dwKind, int nDelta);
	HeroRecord64B0*	GetFlowerRecord(int nIndex);
	CInstruct*		QueryInstruct();
	bool	IsMap2249();
	void	SetData63EC(DWORD dwData);
	DWORD	GetData63EC();
	bool	TestNotJumping();
	ITeamSearch*	QueryTeamSearch();
	void	SendName163(DWORD dwData, int nData);
	void	SendAction263D(DWORD dwData);
	void	AddMapEffect6718(int nPosX, int nPosY);
	void	DelMapEffect6718();
	DWORD	GetEmoneyEx(bool bData1958);
	int		TestEmoney(DWORD dwAmount, bool bData1958);
	int		GetPetPackageAmount()			{return this->GetItemAmount(PACKAGE_PET);}
	CItem*	GetPetPackageItem(int nIndex)	{return this->GetItemByIndex(nIndex, PACKAGE_PET);}
	CItem*	GetPetPackageItemByID(OBJID id)	{return this->GetItem(id, true);}
public:
	BOOL	IsMagicAttackBusy(){return m_bMagicAttackBusy || this->IsRoleLock();}

	friend class CMsgAction;
	MAP_TABLE		m_mapTable;
	DWORD	GetData13B4()			{return m_dwData13B4;}
public:
	TableRecord*	FindTableRecord(int nTable, int nIndex, BOOL bByIndex);
	void			AddTableRecord(int nTable, int nValue, int nData, int nIndex, BOOL bByIndex);
	void			ClearTableRecords();
	void			RequestTable(DWORD dwData);
	void			ActTable(DWORD dwAction, DWORD dwData);
	DWORD			GetTableParam(int nIndex) { return m_dwTableParam[nIndex]; }
private:
};

extern CHero	g_objHero;
extern DWORD	g_dwPingServerSecond;
extern DWORD	g_dwPingLocalSecond;
extern DWORD	g_dwPingServerBias;

#endif
