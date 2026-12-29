#if !defined(AFX_USERDATA_H__6C3EB549_7325_4A50_82DF_FD07A49E1300__INCLUDED_)
#define AFX_USERDATA_H__6C3EB549_7325_4A50_82DF_FD07A49E1300__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "windows.h"
#include "GameData.h"

const int		MEDAL_BUFSIZE		= 64+1;
const int		TITLE_BUFSIZE		= 64+1;

enum USERDATA{
	USERDATA_NAME=0,
	USERDATA_MATE,
	USERDATA_LOOKFACE,
	USERDATA_HAIR,
	USERDATA_LENGTH,
	USERDATA_FAT,
	USERDATA_MONEY,
	USERDATA_MONEY_SAVED,
	USERDATA_TASK_DATA,
	USERDATA_LEVEL,
	USERDATA_EXP,
	USERDATA_POWER,
	USERDATA_CONSTITUTION,
	USERDATA_DEXTERITY,
	USERDATA_SPEED,
	USERDATA_HEALTH,
	USERDATA_SOUL,
	USERDATA_ADDITIONAL_POINT,
	USERDATA_AUTO_ALLOT,
	USERDATA_LIFE,
	USERDATA_MANA,
	USERDATA_PROFESSION,
	USERDATA_POTENTIAL,
	USERDATA_PK,
	USERDATA_NOBILITY,
	USERDATA_MEDAL,
	USERDATA_MEDAL_SELECT,
	USERDATA_METEMPSYCHOSIS,
	USERDATA_SYNDICATE_ID,
	USERDATA_RECORDMAP_ID,
	USERDATA_RECORDX,
	USERDATA_RECORDY,
	USERDATA_ACCOUNT_ID,
	USERDATA_ID,
	USERDATA_LAST_LOGIN,
	USERDATA_ACCOUNT,
	USERDATA_PASSWORD,
	USERDATA_TASK_MASK,
	USERDATA_TIME_OF_LIFE,
	USERDATA_VIRTUE,
	USERDATA_HOME_ID,
	USERDATA_TITLE,
	USERDATA_TITLE_SELECT,
	USERDATA_TUTOR_EXP,
	USERDATA_TUTOR_LEVEL,
	USERDATA_MAXLIFE_PERCENT,
	USERDATA_MERCENARY_RANK,
	USERDATA_MERCENARY_EXP,
	USERDATA_NOBILITY_RANK,
	USERDATA_EXPLOIT,
	USERDATA_EUD_PACK_SIZE,
	USERDATA_DISABLEFLAG,
	USERDATA_REG_TIME,
	USERDATA_ACCU_ONLINE_TIME,
	USERDATA_ACCU_OFFLINE_TIME,
	USERDATA_LAST_LOGOUT,
	USERDATA_PROMPT_VER,
	USERDATA_FRIEND_SHARE,
	USERDATA_LOGIN_TIME,
	USERDATA_LOGIN_IP,
	USERDATA_SOUL_VALUE,
	USERDATA_BROOD_TIMES,
	USERDATA_EMONEY,
	USERDATA_CHK_SUM,
	USERDATA_ELOCK,
	USERDATA_EXPBALLUSAGE,
	USERDATA_EXPCRYSTALUSAGE,
	USERDATA_CHEAT_TIME,
	USERDATA_ONLINE_TIME,
	USERDATA_AUTO_EXERCISE,
	USERDATA_HUNG_LAST_LOGOUT,
	USERDATA_GOD_STATUS,
	USERDATA_BIG_PRIZE_FAILS,
	USERDATA_SMALL_PRIZE_FAILS,
	USERDATA_BONUS_POINTS,
	USERDATA_FLOWER,
	USERDATA_FLOWER_W,
	USERDATA_INCOME,
	USERDATA_ILLU_BUTTERFLY,
	USERDATA_ILLU_FISH,
	USERDATA_ILLU_SHELL,
	USERDATA_ILLU_HERBAL,
	USERDATA_ILLU_ORE,
	USERDATA_PASSWORD_ID,
	USERDATA_QUIZ_POINT,
	USERDATA_PROTECT_STATE,
	USERDATA_DONATION,
	USERDATA_WOOD,
	USERDATA_STONE,
	USERDATA_TODO_LIST_MASK1,
	USERDATA_TODO_LIST1,
	USERDATA_TODO_LIST_HEX1,
	USERDATA_COACH,
	USERDATA_COACH_TIME,
	USERDATA_COACH_DEED,
	USERDATA_COACH_DATE,
	USERDATA_EXTRA_HATCH_SIZE,
	USERDATA_SHADINESS_MONEY,
	USERDATA_SHADINESS_EMONEY,
	USERDATA_SOUL_VALUE_LEV,
	USERDATA_BUSINESS,
	USERDATA_EMONEY2,
	USERDATA_TYPE,
};

char	szUserTable[];

enum {_NOT_AUTOALLOT = 0, _AUTOALLOT = 1};

struct WantedInfoStruct{
		char	szName[_MAX_NAMESIZE];
		int		nBonuty;
		OBJID	idModifyWanted;
		OBJID	idWanted;
};

struct	UserInfoStruct
{
	OBJID			id;

	NAMESTR			szName;
	NAMESTR			szMate;

	DWORD			dwLookface;
	DWORD			dwHair;
	char			cLength;
	char			cFat;
	DWORD			dwMoney;
	I64				i64Money_saved;
	UCHAR			ucLevel;
	I64				i64Exp;
	USHORT			usForce;
	USHORT			usConstitution;
	USHORT			usDexterity;
	USHORT			usHealth;
	USHORT			usSoul;
	USHORT			usSpeed;
	USHORT			usAdditional_point;
	UCHAR			ucAuto_allot;
	USHORT			usLife;
	USHORT			usMana;
	UCHAR			ucProfession;
	int				nPotential;
	SHORT			sPk;
	UCHAR			ucNobility;
	char			setMedal[MEDAL_BUFSIZE];
	DWORD			dwMedal_select;
	char			setTitle[TITLE_BUFSIZE];
	DWORD			dwTitle_select;
	UCHAR			ucMetempsychosis;
	OBJID			idSyndicate;
	OBJID			idRecordmap;
	USHORT			usRecordX;
	USHORT			usRecordY;
	OBJID			idAccount;
	DWORD			dwLast_login;
	DWORD			dwTaskMask;
	OBJID			idHome;
	int				nTutorExp;
	UCHAR			ucTutorLevel;
	DWORD			dwMaxlifePercent;

	UCHAR			ucMercenaryRank;
	DWORD			dwMercenaryExp;

	UCHAR			ucNobilityRank;
	DWORD			dwExploit;

	UCHAR			ucEud_pack_size;
	char			m_Part151[3];	DWORD dwStatus;	UCHAR ucPkMode;	char m_Part152;	USHORT usEnergy;	USHORT usMaxEnergy;	char m_Part153[6];	DWORD dwMonsterType;	DWORD dwMonsterSecs;	char m_Part122[32];
	USHORT			usDisableFlag;
	DWORD			dwSoul_value;
	UCHAR			ucSoul_value_lev;
	DWORD			dwExpBallUsage;
	DWORD			dwExpCrystalUsage;
	DWORD			dwBrood_times;
	DWORD			dwEmoney;
	DWORD			dwChk_sum;
	NAMESTR			szElock;
	DWORD			dwCheat_time;
	DWORD			dwOnline_time;
	DWORD			dwAuto_exercise;
	DWORD			dwHung_last_logout;
	DWORD			dwGod_status;
	USHORT			usBig_prize_fails;
	USHORT			usSmall_prize_fails;
	DWORD			dwBonus_points;
	DWORD			dwFlower;
	DWORD			dwFlower_w;
	I64				i64Income;
	I64				i64Illu_ButterFly;
	I64				i64Illu_Fish;
	I64				i64Illu_Shell;
	I64				i64Illu_Herbal;
	I64				i64Illu_Ore;
	DWORD			dwPassword_id;
	DWORD			dwQuiz_point;
	UCHAR			ucProtect_state;
	I64				i64Donation;
	DWORD			dwLast_logout;
	DWORD			dwAccu_online_time;
	DWORD			dwAccu_offline_time;
	DWORD			dwWood;
	DWORD			dwStone;
	DWORD			dwPrompt_ver;
	DWORD			dwTodo_list_mask1;
	DWORD			dwTodo_list1;
	DWORD			dwTodo_list_hex1;
	USHORT			usCoach;
	USHORT			usCoach_time;
	USHORT			usCoach_deed;
	USHORT			usCoach_date;
	UCHAR			ucExtra_hatch_size;
	DWORD			dwReg_time;
	I64				i64Shadiness_money;
	DWORD			dwShadiness_emoney;
	DWORD			dwBusiness;
	DWORD			dwEmoney2;
	UCHAR			ucType;
};

class IRecord;
class IDatabase;
class CUserData
{
public:
	CUserData();
	virtual ~CUserData();

#ifdef _DEBUG
	void			SetName			(const char* pszName);
#endif

protected:
	bool	Create					(OBJID idUser);
	bool	LoadInfo				(void);
	bool	SaveInfo				(void);
	DWORD	CalcEmoneyChkSum		();
	bool	CheckEmoney				();

public:
	DWORD GetLastLogin();
	void			SetMate			(LPCTSTR szMate, BOOL bUpdate = TRUE);
	char*			GetMate			();
	I64				GetDonaiton		()	{return m_Info.i64Donation;}
	void			SetLife			(int nLife, BOOL bUpdate = false);
	USHORT			GetLife			()	{return m_Info.usLife;}
	DWORD			GetBroodTimes	()	{return m_Info.dwBrood_times;}
	int				GetMana			()	{return m_Info.usMana;}
	void			SetMana			(int nPower, BOOL bUpdate = false);
	DWORD			GetAutoExercise	()	{return m_Info.dwAuto_exercise;}
	void			SetExp			(__int64 i64Exp, BOOL bUpdate = false);
	I64				GetExp			()	{return m_Info.i64Exp;}
	DWORD			GetOnlineTime	()	{return m_Info.dwOnline_time;}	DWORD	GetHungLastLogout()	{return m_Info.dwHung_last_logout;}	DWORD	GetGodStatus()	{return m_Info.dwGod_status;}
	void			SetPk			(int nPk, BOOL bUpdate = TRUE);
	int				GetPk			()	{return m_Info.sPk;}

	void			SetLev			(int nLev, BOOL bUpdate = TRUE);
	int				GetLev			();

	void			SetForce		(int nForce, BOOL bUpdate = TRUE);
	DWORD			GetForce		()  {return m_Info.usForce;}

	void			SetConstitution	(int nConstitution, BOOL bUpdate = TRUE);
	DWORD			GetConstitution	()	{ return m_Info.usConstitution; }

	void			SetAddPoint		(int nAddPoint, BOOL bUpdate = TRUE);
	int				GetAddPoint		();
	DWORD	GetBonusPoint()	{return m_Info.dwBonus_points;}	USHORT	GetCoach()	{return m_Info.usCoach;}	USHORT	GetCoachTime()	{return m_Info.usCoach_time;}	USHORT	GetCoachDeed()	{return m_Info.usCoach_deed;}	UCHAR	GetEudPackSize()	{return m_Info.ucEud_pack_size;}
	void			SetPotential	(int nData, bool fUpdate = TRUE);
	void			SetMedalSelect	(int nData, BOOL fUpdate = TRUE);
	void			SetTitleSelect	(int nData, BOOL fUpdate = TRUE);

	int				GetAutoAllot	();

	int				GetMetempsychosis	();

	void			SetMoney		(int nMoney, BOOL bUpdate = false);
	void			SetMoneySaved	(I64 i64Money, BOOL bUpdate = false);

	void			SetRecordPos	(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate = false);
	OBJID			GetRecordMap	()	{return m_Info.idRecordmap;}
	DWORD			GetRecordX		()	{return m_Info.usRecordX;}
	DWORD			GetRecordY		()	{return m_Info.usRecordY;}

	void			SetProfession	(DWORD dwProfession, BOOL bUpdate = TRUE);
	DWORD			GetProfession	()	{return m_Info.ucProfession;}

	void			SetDexterity	(DWORD dwDex, BOOL bUpdate = TRUE);
	DWORD			GetDexterity	()	{return m_Info.usDexterity;}

	void			SetSpeed		(DWORD dwSpeed, BOOL bUpdate = TRUE);
	DWORD			GetSpeed		()	{return m_Info.usSpeed;}

	void			SetHealth		(DWORD dwHealth, BOOL fUpdate = TRUE);
	DWORD			GetHealth		()	{return m_Info.usHealth;}

	void			SetSoul			(DWORD dwSoul, BOOL fUpdate = TRUE);
	DWORD			GetSoul			()	{return m_Info.usSoul;}

	void			SetLookFace		(DWORD dwLookFace, BOOL fUpdate = TRUE);
	DWORD			GetLookFace		()	{return m_Info.dwLookface;}

	void			SetHair			(DWORD dwHair, BOOL fUpdate = TRUE);
	DWORD			GetHair			()	{return m_Info.dwHair;}

	void			SetLastLogin	();

	void			SetTaskMask		(DWORD dwMask);
	DWORD			GetTaskMask		()	{ return m_Info.dwTaskMask; }

	DWORD			GetHomeID		()	{ return m_Info.idHome; }

	int				GetNobilityRank		()	{ return m_Info.ucNobilityRank; }
	void			SetNobilityRank		(DWORD dwNobilityRank, BOOL bUpdate = TRUE);

	void			SetLength		(int nLength, BOOL bUpdate = TRUE);
	int				GetLength		()	{ return m_Info.cLength; }

	void			SetFat			(int nFat, BOOL bUpdate = TRUE);
	int				GetFat			()	{ return m_Info.cFat; }

	void			SetTutorExp		(int nExp, BOOL bUpdate = TRUE);
	void			SetTutorLevel	(UCHAR ucLevel, BOOL bUpdate = TRUE);

	void			SetMaxLifePercent(DWORD dwPercent, BOOL bUpdate = TRUE);
	DWORD			GetMaxLifePercent()	{ return m_Info.dwMaxlifePercent; }

	void			SetMercenaryRank(UCHAR ucRank, BOOL bUpdate = TRUE);
	void			SetMercenaryExp	(DWORD dwExp, BOOL bUpdate = TRUE);

	DWORD			GetExploit		()	{ return m_Info.dwExploit; }
	void			SetExploit		(DWORD dwExploit, BOOL bUpdate = TRUE);

	void			SetSoulValue		(DWORD dwSoulValue, BOOL bUpdate);
	void			SetSoulValueLev		(int nLev, BOOL bUpdate);
	void			SetEudPackSize		(UCHAR ucSize, BOOL bUpdate);
	void			SetExpBallUsage		(int nData, int nTimes, BOOL bUpdate);
	void			SetExpCrystalUsage	(int nData, int nTimes, BOOL bUpdate);
	void			SetCheatTime		(DWORD dwTime, BOOL bUpdate);
	void			SetBroodTimes		(DWORD dwTimes, BOOL bUpdate);
	void			SetDisableFlag		(USHORT usFlag, bool bUpdate);
	void			SetEmoney			(DWORD dwEmoney);
	void			SetEmoney2			(DWORD dwEmoney2);
	bool			SetElock			(LPCTSTR szElock);
	bool			SetGodStatus		(DWORD dwStatus, BOOL bUpdate);
	void			SetOnlineTime		(DWORD dwTime, BOOL bUpdate);
	void			SetAutoExercise		(DWORD dwData, BOOL bUpdate);
	void			SetHungLastLogout	(DWORD dwTime, BOOL bUpdate);
	void			SetBigPrizeFails	(int nFails, BOOL bUpdate);
	void			SetSmallPrizeFails	(int nFails, BOOL bUpdate);
	void			SetBonusPoints		(DWORD dwPoints, BOOL bUpdate);
	void			SetFlower			(DWORD dwFlower, BOOL bUpdate);
	void			SetFlowerW			(DWORD dwFlower, BOOL bUpdate);
	void			SetIncome			(I64 i64Income, BOOL bUpdate);
	void			SetIlluButterFly	(I64 i64Data, BOOL bUpdate);
	void			SetIlluFish			(I64 i64Data, BOOL bUpdate);
	void			SetIlluShell		(I64 i64Data, BOOL bUpdate);
	void			SetIlluHerbal		(I64 i64Data, BOOL bUpdate);
	void			SetIlluOre			(I64 i64Data, BOOL bUpdate);
	void			SetPasswordId		(DWORD dwId, bool bUpdate);
	void			SetQuizPoint		(DWORD dwPoint, bool bUpdate);
	void			SetProtectState		(int nState, bool bUpdate);
	void			SetDonation			(I64 i64Donation, bool bUpdate);
	void			SetLastLogout		(DWORD dwTime, bool bUpdate);
	void			SetAccuOnlineTime	(DWORD dwTime, bool bUpdate);
	void			SetAccuOfflineTime	(DWORD dwTime, bool bUpdate);
	void			SetWood				(DWORD dwWood, bool bUpdate);
	void			SetStone			(DWORD dwStone, bool bUpdate);
	void			SetTodoListMask1	(DWORD dwData, bool bUpdate);
	void			SetTodoList1		(DWORD dwData, bool bUpdate);
	void			SetTodoListHex1		(DWORD dwData, bool bUpdate);
	void			SetCoach			(USHORT usData, bool bUpdate);
	void			SetCoachTime		(USHORT usData, bool bUpdate);
	void			SetCoachDeed		(USHORT usData, bool bUpdate);
	void			SetCoachDate		(USHORT usData, bool bUpdate);
	void			SetPromptVer		(DWORD dwVer, bool bUpdate);
	int				GetFriendShare		();
	void			SetFriendShare		(int nData, bool bUpdate);
	int				GetLoginTime		();
	int				GetLoginIp			();
	void			SetLoginInfo		(int nTime, int nIp, bool bUpdate);
	UCHAR				GetExtraHatchSize	();
	void			SetExtraHatchSize	(UCHAR ucSize, bool bUpdate);
	I64				GetShadinessMoney	();
	void			SetShadinessMoney	(I64 i64Money, bool bUpdate);
	DWORD			GetShadinessEmoney	();
	void			SetShadinessEmoney	(DWORD dwEmoney, bool bUpdate);
	DWORD			GetBusiness			();
	void			SetBusiness			(DWORD dwBusiness, bool bUpdate);
	void			SetType				(UCHAR ucType, bool bUpdate);

	UserInfoStruct&		GetInfo()	{ return m_Info; }
protected:
	UserInfoStruct		m_Info;
	IRecord*			m_pRes;
	time_t				m_tLoadTime;

	friend class CUser;
};

#endif
