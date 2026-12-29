#ifndef _GAMEDATA_3DROLEDATAX_H
#define _GAMEDATA_3DROLEDATAX_H

#include <map>
#include <set>
#include <vector>
#include <deque>
#include <string>
#include "3DRoleData.h"

typedef struct
{
	DWORD idxRWeapon;
	DWORD idxLWeapon;
}WeaponCombinInfo;
typedef std::vector<WeaponCombinInfo>	VECTOR_WEAPONCOMBIN;

typedef std::map<__int64, ActionMapEffectInfo>	MAP_ACTIONMAPEFFECT;
typedef std::map<__int64, std::string>	MAP_GAMESOUNDINFO;
typedef std::map<__int64, std::string>	MAP_GAME3DEFFECTINFO;

typedef std::deque<CMonsterInfo*>			DEQUE_MONSTERINFO;
typedef std::map<std::string, FlyingObjInfo>	MAP_FLYINGOBJINFO;
typedef std::vector<TerrainWeatherInfo>		VECTOR_WEATHERINFO;
typedef std::vector<StatusEffectInfo>		VECTOR_STATUSEFFECT;
typedef std::vector<TerrainNpcTypeInfo>		VECTOR_TERRAINNPC;
typedef std::vector<PetInfo>				VECTOR_PETINFO;
typedef std::vector<TextActionInfo>			VECTOR_TEXTACTION;
typedef std::map<__int64, DWORD>			MAP_ACTIONINFO;
typedef std::vector<UserHelpInfo*>			VECTOR_USERHELP;
typedef std::vector<TipsInfo>				VECTOR_TIPSINFO;
typedef std::map<OBJID, GameMapInfo>		MAP_GAMEMAPINFO;
typedef std::vector<PkTitleInfo>			VECTOR_PKTITLE;
typedef std::vector<EffectInfo>				VECTOR_EFFECTINFO;
typedef std::vector<MapMagicItemInfo>		VECTOR_MAPMAGICITEM;
typedef std::map<int, CTransformInfo>		MAP_TRANSFORMINFO;
typedef std::vector<NpcTypeInfo*>			VECTOR_NPCTYPEINFO;
typedef std::map<int, NpcXTypeInfo>			MAP_NPCXTYPEINFO;

class CSoundGoods
{
public:
	virtual ~CSoundGoods();
	std::map<DWORD, std::string*>	m_setSound;
};

class C3DRoleDataX : public IRoleData
{
public:
	C3DRoleDataX();
	virtual ~C3DRoleDataX();

	virtual void		Init ( void );
	virtual void		Reload ( void );
	virtual const KeywordInfo*	GetKeywordInfoByIndex ( int nIndex );
	virtual const KeywordInfo*	GetKeywordInfo ( const char* pszKey );
	virtual int			GetKeywordAmount ( void );
	virtual ItemEffectInfo*	GetItemEffectInfo ( DWORD idType );
	virtual bool		IsShadowMask ( int nLook );
	virtual DWORD		GetActionTimeInterval ( __int64 idAction );
	virtual const ActionMapEffectInfo*	GetActionMapEffect ( int nLook, int nAction, int nTerrain ) const;
	virtual const char*	GetRolePart3DEffect ( DWORD dwLook, DWORD idxAction, DWORD idxPart, DWORD idxVar, DWORD dwVariant );
	virtual const char*	GetActionSound ( DWORD idxLook, DWORD idxWeapon, DWORD idxAction, DWORD dwTerrain );
	virtual const CMonsterInfo*	GetMonsterInfoByType ( DWORD idType );
	virtual const CMonsterInfo*	GetMonsterInfo ( const char* pszMonster );
	virtual CTransformInfo*	GetTransformInfo ( int nIndex );
	virtual BOOL		CanWeaponCombin ( DWORD dwWeaponR, DWORD dwWeaponL );
	virtual const CMy3DEffectInfo*	GetMy3DEffectInfo ( const char* pszIndex );
	virtual C3DSimpleObjInfo*	Get3DSimpleObjInfo ( OBJID idType );
	virtual NpcTypeInfo*	GetNpcTypeInfo ( OBJID idType );
	virtual NpcXTypeInfo*	GetNpcXTypeInfo ( int nType );
	virtual MapMagicItemInfo*	GetMapMagicItemInfo ( int nType );
	virtual EffectInfo*	GetEffectInfo ( char* pszIndex );
	virtual FlyingObjInfo*	GetFlyingObjInfo ( OBJID idItem, OBJID idWeaponType );
	virtual DWORD		GetStatusEffectInfoAmount ( void );
	virtual StatusEffectInfo*	GetStatusEffectInfoByIndex ( int nIndex );
	virtual const char*	GetUserHelpInfoLineByIndex ( int nProfessional, int nLevel, int nSex, int nMapId, int nStatus, int nStatusLevel, int nItemType, int nMagicId, int nIndex );
	virtual int			GetUserHelpInfoLineAmount ( int nProfessional, int nLevel, int nSex, int nMapId, int nStatus, int nStatusLevel, int nItemType, int nMagicId );
	virtual UserHelpInfo*	GetUserHelpInfoByIndex ( int nIndex );
	virtual int			GetUserHelpInfoAmount ( void );
	virtual TerrainNpcTypeInfo*	GetTerrainNpcInfo ( OBJID idType );
	virtual int			GetTipsAmount ( void );
	virtual int			GetTipLineAmount ( int nIndex );
	virtual char*		GetTipLine ( int nTipIndex, int nLineIndex );
	virtual int			GetTextActionAmount ( void );
	virtual const char*	GetTextActionTitle ( int nIndex );
	virtual const char*	GetTextAction ( int nIndex );
	virtual PetInfo*	GetPetInfo ( int nIndex );
	virtual TerrainWeatherInfo*	GetWeatherInfo ( int nTerrain );
	virtual GameMapInfo*	GetGameMapInfo ( OBJID idMap );
	virtual char*		GetPkTitle ( int nPkValue );
	virtual CONST CActionDelayInfo*	GetActionDelayInfo ( DWORD dwKey ) CONST;
	virtual CONST CWeaponInfo*		GetWeaponInfo ( DWORD dwKey ) CONST;
	virtual CONST CActionCtrlInfo*	GetActionCtrlInfo ( __int64 dwKey ) CONST;
	virtual CONST CMediaEffectInfo*	GetMediaEffectInfo ( DWORD dwKey ) CONST;
	virtual CONST RestrainInfo*		GetRestrainInfo ( DWORD dwKey ) CONST;
	virtual int			GetMaleFaceAmount ( void )		{ return m_nMaleFaceAmount; }
	virtual int			GetFemaleFaceAmount ( void )	{ return m_nFemaleFaceAmount; }
	virtual int			GetLeaderScale ( void )			{ return m_nLeaderScale; }
	virtual int			GetAssistantScale ( void )		{ return m_nAssistantScale; }
	virtual int			GetSubLeaderScale ( void )		{ return m_nSubLeaderScale; }
	virtual int			GetLeaderMaxLife ( void )		{ return m_nLeaderMaxLife; }
	virtual int			GetAssistantMaxLife ( void )	{ return m_nAssistantMaxLife; }
	virtual int			GetSubLeaderMaxLife ( void )	{ return m_nSubLeaderMaxLife; }
	virtual int			GetEmblemAmount ( void )		{ return m_nEmblemAmount; }
	virtual const char*	GetNobilityTitle ( int nIndex );
	virtual SocialityActionInfo*	GetSocialityAction ( DWORD idAction );
	virtual DWORD		GetSocialityActionId ( int nIndex );
	virtual int			GetSocialityActionAmount ( void );
	virtual TalentInfo*	GetTalentInfo ( DWORD idType );
	virtual DynaRankInfo*	GetDynaRankInfo ( int nValue, int nIndex );
	virtual DynaRankInfo*	GetDynaRankInfoByIndex ( int nIndex );
	virtual int			GetDynaRankAmount ( void );
	virtual DynamicRankInfo*	GetDynamicRankInfo ( int idRank );
	virtual GradeInfo*	GetGradeInfo ( int nValue );
	virtual BOOL		GetDisdain ( int nKey, int* pValue );
	virtual const char*	GetHonorTitle ( int nIndex );
	virtual const char*	GetMedal ( int nIndex );
	virtual EffectIndex*	GetEffectIndexInfo ( OBJID id );
	virtual TrackInfo*	GetTrackInfo ( OBJID id );
	virtual MonsterBookInfo*	GetMonsterBookInfo ( DWORD idMonster );
	virtual IAni*		GetItemMinIcon ( OBJID idType, int nExigence );
	virtual IAni*		GetPlayerFaceIcon ( int nFace, int nLook, int nExigence );
	virtual IAni*		GetNpcFaceIcon ( int nFace, int nExigence );
	virtual const char*	GetChatTip ( int nIndex );
	virtual int			GetChatTipAmount ( void );
	virtual GlobalVariableInfo*	GetGlobalVariable ( int idVar, int nData );
	virtual GlobalVariableInfo*	GetGlobalVariableByData ( int nData0, int nData1 );
	virtual bool		IsTqLocal ( void )				{ return m_bTqLocal; }
	virtual const char*	GetKoEffect ( int nKo );
	virtual const char*	GetKoPowerEffect ( int nValue );
	virtual int			GetEmotionAmount ( void );
	virtual IAni*		GetEmotionIcon ( UINT uIndex, int nExigence );
	virtual const char*	GetEmotionText ( int nIndex );
	virtual IAni*		GetPetFaceIcon ( int nFace, int nExigence );
	virtual IAni*		GetPetTantleIcon ( int nIndex, int nExigence );
	virtual IAni*		GetEmblemIcon ( int nIndex, int nExigence );
	virtual IAni*		GetStatusIcon ( const char* pszTitle, int nExigence );
	virtual int			GetStatusTipsAmount ( void );
	virtual StatusTipsInfo*	GetStatusTipsByIndex ( int nIndex );
	virtual StatusTipsInfo*	GetStatusTipsByFlag ( __int64 i64Flag );
	virtual IAni*		GetMedalIcon ( int nIndex, int nExigence );
	virtual void		ShowInfoBack ( int x, int y, int nWidth, int nHeight );
	virtual int			GetPosAniAmount ( const char* pszTitle );
	virtual BOOL		GetPosAniInfo ( const char* pszTitle, int nIndex, char* pszAni, int* pX, int* pY );
	virtual const char*	GetPlayText ( int nType, int nIndex );
	virtual const char*	GetPlayTitle ( int nIndex );
	virtual TyroHelpInfo*	GetTyroHelpInfo ( DWORD idHelp );
	virtual MonsterGuideInfo*	GetMonsterGuideInfo ( DWORD idGuide );
	virtual MonsterGuidePos*	GetMonsterGuidePos ( MonsterGuideInfo* pInfo, DWORD idMap );
	virtual IAni*		GetLifeSkillIcon ( const char* pszTitle, int nExigence );
	virtual bool		PlaySound ( const char* pszSound, int nWorldX, int nWorldY, int nRange, int nLoop, int nVolume );
	virtual bool		Play3DSound ( const char* pszSound, int nWorldX, int nWorldY, int nWorldZ, int nRange, int nLoop );
	virtual const char*	GetItemSound ( int nEvent, DWORD idItem );
	virtual const char*	GetSoundEvent ( int nEvent );
	virtual DWORD		GetChangeEgg ( DWORD idKey );
public:
	void	Destroy ( void );
	BOOL	CreateMaterialInfo ( void );
	void	Color2Value ( DWORD dwColor, D3DCOLORVALUE* pValue );
	BOOL	CreateActionInfo ( void );
	void	DestroyActionInfo ( void );
	BOOL	Create3DEffectInfo ( void );
	BOOL	CreateWeaponCombinInfo ( void );
	BOOL	CreateActionMapEffectInfo ( void );
	BOOL	CreateSoundInfo ( void );
	BOOL	CreateMonsterInfo ( void );
	void	DestroyMonsterInfo ( void );
	BOOL	CreateMy3DEffectInfo ( void );
	void	LoadCommonIni ( void );
	BOOL	CreateTransFormInfo ( void );
	BOOL	Create3DSimpleObjInfo ( void );
	BOOL	CreateNpcTypeInfo ( void );
	void	DestroyNpcTypeInfo ( void );
	BOOL	CreateEffectInfo ( void );
	BOOL	CreateMapMagicItemInfo ( void );
	BOOL	CreateStatusEffectInfo ( void );
	BOOL	CreateUserHelpInfo ( void );
	void	DestroyUserHelpInfo ( void );
	BOOL	CreateTerrainNpcTypeInfo ( void );
	BOOL	CreateTextAction ( void );
	BOOL	CreatePetInfo ( void );
	BOOL	CreateActionDelayInfo ( void );
	BOOL	CreateWeaponInfo ( void );
	BOOL	CreateActionCtrlInfo ( void );
	void	CreateItemEffectInfo ( void );
	BOOL	CreateNobilityTitleInfo ( void );
	void	DestroyNobilityTitleInfo ( void );
	void	CreateSocialityAction ( void );
	void	CreateKeywordInfo ( void );
	void	CreateTalentInfo ( void );
	void	CreateChangeEgg ( void );
	void	CreateDynaRankInfo ( void );
	void	CreateDynamicRankInfo ( void );
	void	CreateGradeInfo ( void );
	void	CreateDisdainInfo ( void );
	void	DestroyDisdainInfo ( void );
	BOOL	CreateHonorTitleInfo ( void );
	void	DestroyHonorTitleInfo ( void );
	BOOL	CreateMedalInfo ( void );
	void	DestroyMedalInfo ( void );
	BOOL	CreateEffectIndexInfo ( void );
	void	DestroyEffectIndexInfo ( void );
	BOOL	CreateTrackInfo ( void );
	void	DestroyTrackInfo ( void );
	void	CreateShadowMask ( void );
	void	CreateChatTips ( void );
	void	DestroyChatTips ( void );
	void	CreateGlobalVariable ( void );
	void	DestroyGlobalVariable ( void );
	void	CreateKoEffect ( void );
	void	CreateKoPowerEffect ( void );
	void	CreateEmotionInfo ( void );
	BOOL	CreatePosAniInfo ( void );
	void	DestroyPosAniInfo ( void );
	void	CreateStatusTips ( void );
	void	DestroyStatusTips ( void );
	void	CreatePlayTitle ( void );
	void	CreatePlayInfo ( void );
	BOOL	CreateMonsterBook ( void );
	void	DestroyMonsterBook ( void );
	bool	CreateTyroHelp ( void );
	void	DestroyTyroHelp ( void );
	bool	CreateMonsterGuide ( void );
	void	DestroyMonsterGuide ( void );
	void	DestroySoundRes ( void );
	bool	CreateSoundRes ( void );
	const char*	GetSoundRes ( const char* pszSound );
	void	DestroySoundGoods ( void );
	bool	CreateSoundGoods ( void );
	const char*	FindGoodsSound ( CSoundGoods* pGoods, DWORD dwKey );
	void	DestroySoundEvent ( void );
	void	CreateSoundEvent ( void );
	void	PreloadMotion ( void );
	__int64	HexToI64 ( const char* pszHex );

	std::vector<std::string>		m_setChatTips;
	std::vector<GlobalVariableInfo>	m_setGlobalVariable;
	std::vector<KoEffectInfo>		m_setKoEffect;
	std::vector<KoPowerEffectInfo>	m_setKoPowerEffect;
	std::vector<StatusTipsInfo*>	m_setStatusTips;
	std::vector<std::string>		m_setEmotion;
	std::deque<PosAniInfo*>			m_setPosAni;
	std::vector<ChangeEggInfo>		m_setChangeEgg;
	bool	m_bTqLocal;
	char	m_szPlayTitle[7][256];
	std::vector<PlayInfo>			m_setPlayInfo;

	int		m_nMaleFaceAmount;
	int		m_nFemaleFaceAmount;
	int		m_nLeaderScale;
	int		m_nAssistantScale;
	int		m_nSubLeaderScale;
	int		m_nLeaderMaxLife;
	int		m_nAssistantMaxLife;
	int		m_nSubLeaderMaxLife;
	int		m_nEmblemAmount;

	std::vector<KeywordInfo>		m_setKeyword;
	std::map<int, int>				m_setShadowMask;
	std::map<DWORD, ItemEffectInfo>	m_setItemEffect;
	std::map<std::string, D3DMATERIAL8>	m_setMaterial;

	std::map< DWORD, RestrainInfo >		m_setRestrainInfo;
	std::map< DWORD, CMediaEffectInfo >	m_setMediaEffectInfo;
	std::map< DWORD, CWeaponInfo >		m_setWeaponInfo;
	std::map< DWORD, CActionDelayInfo >	m_setActionDelayInfo;
	std::map< __int64, CActionCtrlInfo >	m_setActionCtrlInfo;

	VECTOR_PETINFO				m_setPetInfo;
	VECTOR_TEXTACTION			m_setTextAction;
	VECTOR_TIPSINFO				m_setTipsInfo;
	VECTOR_TERRAINNPC			m_setTerrainNpcTypeInfo;
	VECTOR_USERHELP				m_setUserHelpInfo;
	VECTOR_STATUSEFFECT			m_setStatusEffectInfo;
	VECTOR_WEATHERINFO			m_setTerrainWeatherInfo;
	MAP_FLYINGOBJINFO			m_setFlyObjInfo;
	VECTOR_EFFECTINFO			m_setEffectInfo;
	VECTOR_MAPMAGICITEM			m_setMapMagicItem;
	VECTOR_PKTITLE				m_setPkTitle;
	VECTOR_NPCTYPEINFO			m_setNpcType;
	MAP_NPCXTYPEINFO			m_setNpcXType;
	MAP_GAMEMAPINFO				m_setGameMapInfo;
	std::vector<C3DSimpleObjInfo>	m_set3DSimpleObjInfo;
	VECTOR_WEAPONCOMBIN			m_setWeaponCombinInfo;
	MAP_ACTIONINFO				m_setActionInfo;
	MAP_ACTIONMAPEFFECT			m_setMapEffectInfo;
	MAP_GAME3DEFFECTINFO		m_setGame3DEffectInfo;
	MAP_GAMESOUNDINFO			m_setSoundInfo;
	MAP_TRANSFORMINFO			m_setTransFormInfo;
	DEQUE_MONSTERINFO			m_setMonsterInfo;
	std::vector<CMy3DEffectInfo>	m_setMy3DEffectInfo;
	std::vector<DWORD>			m_setSocialityId;
	std::map<DWORD, SocialityActionInfo>	m_setSocialityAction;
	std::map<DWORD, TalentInfo>	m_setTalentInfo;
	std::vector<DynaRankInfo>	m_setDynaRank;
	std::vector<DynamicRankInfo>	m_setDynamicRank;
	std::vector<GradeInfo>		m_setGrade;
	std::map<int, DisdainInfo*>	m_setDisdain;
	std::vector<std::string>	m_setHonorTitle;
	std::vector<std::string>	m_setMedal;
	std::map<OBJID, EffectIndex>	m_setEffectIndexInfo;
	std::map<OBJID, TrackInfo*>	m_setTrackInfo;
	std::map<DWORD, MonsterBookInfo*>	m_setMonsterBook;
	std::vector<std::string>	m_setNobilityTitle;
	std::map<DWORD, TyroHelpInfo*>	m_setTyroHelp;
	std::map<DWORD, MonsterGuideInfo*>	m_setMonsterGuide;
	std::map<std::string, std::vector<std::string>*>	m_setSoundRes;
	std::map<int, CSoundGoods*>	m_setSoundGoods;
	std::map<int, std::string>	m_setSoundEvent;
};

#endif
