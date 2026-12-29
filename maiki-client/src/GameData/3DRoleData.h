#ifndef _GAMEDATA_3DROLEDATA_H
#define _GAMEDATA_3DROLEDATA_H

#include <string>
#include <vector>
#include <deque>
#include "GameDataSet.h"

#ifdef	GAMEDATA_EXPORTS
#define GAMEDATA_API __declspec ( dllexport )
#else
#define GAMEDATA_API __declspec ( dllimport )
#endif

typedef struct
{
	int		idx;
	int		nShowTime;
	BOOL	bRotate;
	char	szEffect[32];
	int		nType;
}ActionMapEffectInfo;

typedef struct
{
	OBJID	idType;
	char	szMonster[16];
	int		nAddSize;
	int		nZoomPercent;
	int		nMaxLife;
	int		nLevel;
	int		nWhiteBlack;
	DWORD	dwReserved[4];
	char	szDisappearEffect[128];
	char	szDisappearSound[128];
}CMonsterInfo;

typedef struct
{
	int		nIndex;
	int		nLook;
	int		nAddSize;
	BOOL	bCanJump;
	int		nScale;
}CTransformInfo;

typedef struct
{
	int		nType;
	char	szNpcName[16];
	char	szEffectIndex[64];
	OBJID	idSimpleObj;
	OBJID	idMotionStandBy;
	OBJID	idMotionBlaze;
	OBJID	idMotionBlaze1;
	OBJID	idMotionBlaze2;
	OBJID	idMotionRest;
	char	szNpcTitle[128];
	int		nZoomPercent;
	BOOL	bMouseSign;
	BOOL	bChangeDir;
	int		nFront;
	int		nBack;
	int		nLeft;
	int		nRight;
}NpcTypeInfo;

typedef struct
{
	int		nType;
	char	szNpcName[16];
	BOOL	bFixDir;
	int		nAddSize;
	int		nScale;
	int		nLook;
	int		nHead;
	int		nHair;
	OBJID	idArmor;
	OBJID	idArmet;
	OBJID	idRWeapon;
	OBJID	idLWeapon;
	OBJID	idMisc;
	OBJID	idMount;
}NpcXTypeInfo;

typedef struct
{
	int nMaxPkValue;
	int nMinPkValue;
	char szTitle[16];
}PkTitleInfo;

typedef struct
{
	char	szTitle[64];
	char	szAniTitle[64];
	DWORD	dwLoopTime;
	DWORD	dwFrameInterval;
	DWORD	dwShowWay;
	DWORD	dwLoopInterval;
	DWORD	dwDelay;
	int		nOffsetX;
	int		nOffsetY;
	int		nExigence;
}EffectInfo;

typedef struct
{
	OBJID	idType;
	char	szStart[64];
	char	szLast[64];
	char	szEnd[64];
	char	szName[64];
	DWORD	dwNameColor;
	int		nNameHeight;
}MapMagicItemInfo;

typedef struct
{
	OBJID idType;
	OBJID idSimpleObj;
	char  szFlyEffect[64];
	char  szFlySound[64];
	char  szHitSound[64];
	char  szTargetEffect[64];
}FlyingObjInfo;

typedef struct
{
	int	nTerrain;
	int	nType;
	int nWindDir;
	int nLevel;
	DWORD dwColor;
}TerrainWeatherInfo;

typedef struct
{
	__int64	dwStatus;
	__int64	dwStatus2;
	char	sz3DEffect[256];
	char	sz2DEffect[256];
}StatusEffectInfo;

typedef struct
{
	int							nType;
	char						szNpcName[16];
	std::vector<std::string>	setStr;
}TerrainNpcTypeInfo;

typedef struct
{
	DWORD			dwMultiple;
	std::string		strName;
}RestrainInfo;

typedef struct
{
	std::string		strSound;
	std::string		strEffect;
}CMediaEffectInfo;

typedef struct
{
	std::string		strHitEffect;
	std::string		strHitSound;
	std::string		strBlkEffect;
	std::string		strBlkSound;
}CWeaponInfo;

typedef struct
{
	DWORD	tmWoundDelay;
	DWORD	tmBlockDelay;
	DWORD	tmDieDelay;
}CActionDelayInfo;

typedef struct
{
	enum { MAX_ACTION_SECTION = 8 };
	int		nSection;
	int		nTimePercent[MAX_ACTION_SECTION];
	int		nMovePercent[MAX_ACTION_SECTION];
	BOOL	bVisible;
}CActionCtrlInfo;

typedef struct
{
	std::vector<std::string>	m_setStr;
}TipsInfo;

typedef struct
{
	std::vector<int> setLocateTargetMethod;
	int			nEnvMethod;
	int			nScale;
	int			nAttackRange;
	int			nAddSize;
	DWORD		dwAttackInterval;
}PetInfo;

typedef struct
{
	char	szName[64];
	DWORD	dwPuzzleGrideSize;
}GameMapInfo;

typedef struct
{
	int		nProfession;
	int		nMinLevel;
	int		nMaxLevel;
	int		nSex;
	int		nMapId;
	int		nStatus;
	int		nStatusLevel;
	int		nItemType;
	int		nMagicId;
	int		nMagicLevel;
	std::vector<std::string>	m_setStr;
}UserHelpInfo;

typedef struct
{
	std::string strAction;
	std::string strText;
}TextActionInfo;

typedef struct
{
	std::string	strKey;
	std::string	strValue;
}KeywordInfo;

typedef struct
{
	std::string	strEffect1;
	std::string	strEffect0;
	std::string	strEffect2;
	std::string	strEffect3;
	std::string	strEffect4;
}ItemEffectInfo;

typedef struct
{
	int			nData;
	WORD		wReserved;
	WORD		wData0;
	BYTE		ucData1;
	BYTE		ucData2;
	BYTE		ucData3;
	BYTE		ucHidden;
	std::string	strName;
	BYTE		ucData4;
}SocialityActionInfo;

typedef struct
{
	DWORD		idType;
	int			nData0;
	std::string	strName;
	WORD		wData0;
	WORD		wData1;
	int			nData1[19];
	WORD		wData2;
	WORD		wData3;
	int			nData2[15];
	WORD		wData4;
	WORD		wData5;
	int			nData3[8];
	std::string	strNote;
}TalentInfo;

typedef struct
{
	int							nMin;
	int							nMax;
	std::vector<std::string>	setStr;
}DynaRankInfo;

typedef struct
{
	int							idRank;
	std::vector<std::string>	setStr;
}DynamicRankInfo;

typedef struct
{
	char	szName[16];
	int		nMin;
	int		nMax;
}GradeInfo;

typedef struct
{
	int		nKey;
	int		nValue;
}DisdainInfo;

typedef struct
{
	std::string		strEffect;
	std::string		strWave;
	DWORD			dwData;
}EffectIndex;

typedef struct
{
	DWORD			dwID;
	int				nAction;
	int				nStartFrame;
	int				nEndFrame;
	int				nFrameInterval;
	int				nHeight;
	std::string		strEffect;
	std::string		strWave;
}TrackInfo;

typedef struct
{
	int			idVar;
	int			nData[6];
	std::string	strName;
}GlobalVariableInfo;

typedef struct
{
	int			nKo;
	std::string	strEffect;
}KoEffectInfo;

typedef struct
{
	int			nMin;
	int			nMax;
	std::string	strEffect;
}KoPowerEffectInfo;

typedef struct
{
	std::string	strAni;
	int			nPosX;
	int			nPosY;
}PosAniItem;

typedef struct
{
	std::string				strTitle;
	std::deque<PosAniItem>	setItem;
}PosAniInfo;

typedef struct
{
	std::string	strTitle;
	int			nType;
	std::string	strName;
	std::string	strNum;
	int			nPriorityLevel;
	__int64		i64Flag;
	std::vector<std::string>	setNote;
}StatusTipsInfo;

typedef struct
{
	DWORD	idKey;
	DWORD	idValue;
}ChangeEggInfo;

typedef struct
{
	int		nType;
	int		nIndex;
	char	szText[256];
}PlayInfo;

typedef struct
{
	std::string	strName;
	std::string	strSubject;
	std::string	strInfomation;
	long		idMonster;
}MonsterBookInfo;

typedef struct
{
	int			nX;
	int			nY;
	int			nDisplayType;
	int			nMonsterGuide;
	int			nTime;
	int			nDir;
	std::string	strText;
}TyroHelpInfo;

typedef struct
{
	int		nX;
	int		nY;
	DWORD	idMap;
	int		nZ;
}MonsterGuidePos;

typedef struct
{
	int								idMonster;
	std::vector<MonsterGuidePos>	setPos;
	std::string						strText;
}MonsterGuideInfo;

class IRoleData
{
public:
	virtual void		Init ( void ) = 0;
	virtual void		Reload ( void ) = 0;
	virtual const KeywordInfo*	GetKeywordInfoByIndex ( int nIndex ) = 0;
	virtual const KeywordInfo*	GetKeywordInfo ( const char* pszKey ) = 0;
	virtual int			GetKeywordAmount ( void ) = 0;
	virtual ItemEffectInfo*	GetItemEffectInfo ( DWORD idType ) = 0;
	virtual bool		IsShadowMask ( int nLook ) = 0;
	virtual DWORD		GetActionTimeInterval ( __int64 idAction ) = 0;
	virtual const ActionMapEffectInfo*	GetActionMapEffect ( int nLook, int nAction, int nTerrain ) const = 0;
	virtual const char*	GetRolePart3DEffect ( DWORD dwLook, DWORD idxAction, DWORD idxPart, DWORD idxVar, DWORD dwVariant ) = 0;
	virtual const char*	GetActionSound ( DWORD idxLook, DWORD idxWeapon, DWORD idxAction, DWORD dwTerrain ) = 0;
	virtual const CMonsterInfo*	GetMonsterInfoByType ( DWORD idType ) = 0;
	virtual const CMonsterInfo*	GetMonsterInfo ( const char* pszMonster ) = 0;
	virtual CTransformInfo*	GetTransformInfo ( int nIndex ) = 0;
	virtual BOOL		CanWeaponCombin ( DWORD dwWeaponR, DWORD dwWeaponL ) = 0;
	virtual const CMy3DEffectInfo*	GetMy3DEffectInfo ( const char* pszIndex ) = 0;
	virtual C3DSimpleObjInfo*	Get3DSimpleObjInfo ( OBJID idType ) = 0;
	virtual NpcTypeInfo*	GetNpcTypeInfo ( OBJID idType ) = 0;
	virtual NpcXTypeInfo*	GetNpcXTypeInfo ( int nType ) = 0;
	virtual MapMagicItemInfo*	GetMapMagicItemInfo ( int nType ) = 0;
	virtual EffectInfo*	GetEffectInfo ( char* pszIndex ) = 0;
	virtual FlyingObjInfo*	GetFlyingObjInfo ( OBJID idItem, OBJID idWeaponType ) = 0;
	virtual DWORD		GetStatusEffectInfoAmount ( void ) = 0;
	virtual StatusEffectInfo*	GetStatusEffectInfoByIndex ( int nIndex ) = 0;
	virtual const char*	GetUserHelpInfoLineByIndex ( int nProfessional, int nLevel, int nSex, int nMapId, int nStatus, int nStatusLevel, int nItemType, int nMagicId, int nIndex ) = 0;
	virtual int			GetUserHelpInfoLineAmount ( int nProfessional, int nLevel, int nSex, int nMapId, int nStatus, int nStatusLevel, int nItemType, int nMagicId ) = 0;
	virtual UserHelpInfo*	GetUserHelpInfoByIndex ( int nIndex ) = 0;
	virtual int			GetUserHelpInfoAmount ( void ) = 0;
	virtual TerrainNpcTypeInfo*	GetTerrainNpcInfo ( OBJID idType ) = 0;
	virtual int			GetTipsAmount ( void ) = 0;
	virtual int			GetTipLineAmount ( int nIndex ) = 0;
	virtual char*		GetTipLine ( int nTipIndex, int nLineIndex ) = 0;
	virtual int			GetTextActionAmount ( void ) = 0;
	virtual const char*	GetTextActionTitle ( int nIndex ) = 0;
	virtual const char*	GetTextAction ( int nIndex ) = 0;
	virtual PetInfo*	GetPetInfo ( int nIndex ) = 0;
	virtual TerrainWeatherInfo*	GetWeatherInfo ( int nTerrain ) = 0;
	virtual GameMapInfo*	GetGameMapInfo ( OBJID idMap ) = 0;
	virtual char*		GetPkTitle ( int nPkValue ) = 0;
	virtual CONST CActionDelayInfo*	GetActionDelayInfo ( DWORD dwKey ) CONST = 0;
	virtual CONST CWeaponInfo*		GetWeaponInfo ( DWORD dwKey ) CONST = 0;
	virtual CONST CActionCtrlInfo*	GetActionCtrlInfo ( __int64 dwKey ) CONST = 0;
	virtual CONST CMediaEffectInfo*	GetMediaEffectInfo ( DWORD dwKey ) CONST = 0;
	virtual CONST RestrainInfo*		GetRestrainInfo ( DWORD dwKey ) CONST = 0;
	virtual int			GetMaleFaceAmount ( void ) = 0;
	virtual int			GetFemaleFaceAmount ( void ) = 0;
	virtual int			GetLeaderScale ( void ) = 0;
	virtual int			GetAssistantScale ( void ) = 0;
	virtual int			GetSubLeaderScale ( void ) = 0;
	virtual int			GetLeaderMaxLife ( void ) = 0;
	virtual int			GetAssistantMaxLife ( void ) = 0;
	virtual int			GetSubLeaderMaxLife ( void ) = 0;
	virtual int			GetEmblemAmount ( void ) = 0;
	virtual const char*	GetNobilityTitle ( int nIndex ) = 0;
	virtual SocialityActionInfo*	GetSocialityAction ( DWORD idAction ) = 0;
	virtual DWORD		GetSocialityActionId ( int nIndex ) = 0;
	virtual int			GetSocialityActionAmount ( void ) = 0;
	virtual TalentInfo*	GetTalentInfo ( DWORD idType ) = 0;
	virtual DynaRankInfo*	GetDynaRankInfo ( int nValue, int nIndex ) = 0;
	virtual DynaRankInfo*	GetDynaRankInfoByIndex ( int nIndex ) = 0;
	virtual int			GetDynaRankAmount ( void ) = 0;
	virtual DynamicRankInfo*	GetDynamicRankInfo ( int idRank ) = 0;
	virtual GradeInfo*	GetGradeInfo ( int nValue ) = 0;
	virtual BOOL		GetDisdain ( int nKey, int* pValue ) = 0;
	virtual const char*	GetHonorTitle ( int nIndex ) = 0;
	virtual const char*	GetMedal ( int nIndex ) = 0;
	virtual EffectIndex*	GetEffectIndexInfo ( OBJID id ) = 0;
	virtual TrackInfo*	GetTrackInfo ( OBJID id ) = 0;
	virtual MonsterBookInfo*	GetMonsterBookInfo ( DWORD idMonster ) = 0;
	virtual IAni*		GetItemMinIcon ( OBJID idType, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual IAni*		GetPlayerFaceIcon ( int nFace, int nLook, int nExigence ) = 0;
	virtual IAni*		GetNpcFaceIcon ( int nFace, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual const char*	GetChatTip ( int nIndex ) = 0;
	virtual int			GetChatTipAmount ( void ) = 0;
	virtual GlobalVariableInfo*	GetGlobalVariable ( int idVar, int nData ) = 0;
	virtual GlobalVariableInfo*	GetGlobalVariableByData ( int nData0, int nData1 ) = 0;
	virtual bool		IsTqLocal ( void ) = 0;
	virtual const char*	GetKoEffect ( int nKo ) = 0;
	virtual const char*	GetKoPowerEffect ( int nValue ) = 0;
	virtual int			GetEmotionAmount ( void ) = 0;
	virtual IAni*		GetEmotionIcon ( UINT uIndex, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual const char*	GetEmotionText ( int nIndex ) = 0;
	virtual IAni*		GetPetFaceIcon ( int nFace, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual IAni*		GetPetTantleIcon ( int nIndex, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual IAni*		GetEmblemIcon ( int nIndex, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual IAni*		GetStatusIcon ( const char* pszTitle, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual int			GetStatusTipsAmount ( void ) = 0;
	virtual StatusTipsInfo*	GetStatusTipsByIndex ( int nIndex ) = 0;
	virtual StatusTipsInfo*	GetStatusTipsByFlag ( __int64 i64Flag ) = 0;
	virtual IAni*		GetMedalIcon ( int nIndex, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual void		ShowInfoBack ( int x, int y, int nWidth, int nHeight ) = 0;
	virtual int			GetPosAniAmount ( const char* pszTitle ) = 0;
	virtual BOOL		GetPosAniInfo ( const char* pszTitle, int nIndex, char* pszAni, int* pX, int* pY ) = 0;
	virtual const char*	GetPlayText ( int nType, int nIndex ) = 0;
	virtual const char*	GetPlayTitle ( int nIndex ) = 0;
	virtual TyroHelpInfo*	GetTyroHelpInfo ( DWORD idHelp ) = 0;
	virtual MonsterGuideInfo*	GetMonsterGuideInfo ( DWORD idGuide ) = 0;
	virtual MonsterGuidePos*	GetMonsterGuidePos ( MonsterGuideInfo* pInfo, DWORD idMap ) = 0;
	virtual IAni*		GetLifeSkillIcon ( const char* pszTitle, int nExigence = EXIGENCE_NORMAL ) = 0;
	virtual bool		PlaySound ( const char* pszSound, int nWorldX, int nWorldY, int nRange, int nLoop, int nVolume ) = 0;
	virtual bool		Play3DSound ( const char* pszSound, int nWorldX, int nWorldY, int nWorldZ, int nRange, int nLoop ) = 0;
	virtual const char*	GetItemSound ( int nEvent, DWORD idItem ) = 0;
	virtual const char*	GetSoundEvent ( int nEvent ) = 0;
	virtual DWORD		GetChangeEgg ( DWORD idKey ) = 0;
	virtual				~IRoleData ( void ) {}
};

extern "C" GAMEDATA_API IRoleData* RoleDataQuery ( void );
extern "C" GAMEDATA_API void RoleDataDestroy ( void );
extern "C" GAMEDATA_API bool TrimLeft ( char* pszText );
extern "C" GAMEDATA_API bool TrimRight ( char* pszText );

#endif
