#ifndef _GAMEDATA_3DROLEDATAEXX_H
#define _GAMEDATA_3DROLEDATAEXX_H

#include <stdio.h>
#include <map>
#include <vector>
#include <deque>
#include <string>
#include "3DRoleDataEx.h"

typedef struct
{
	int			idExp;
	int			nData;
	std::string	strText;
}EudBookExpInfo;

typedef struct
{
	int		nId;
	char	szText[128];
}SynMemberTitleItem;
typedef struct
{
	char	szTitle[128];
	std::vector<SynMemberTitleItem>	setItem;
}SynMemberTitleInfo;

typedef struct
{
	std::string	strTitle;
	std::string	strName;
	std::vector<MonsterPlantInfo>	setPlant;
}MonsterPlantSortInfo;

typedef struct
{
	int			nMin;
	int			nMax;
	std::string	strText;
}EudBookDesInfo;

typedef struct
{
	int			idArea;
	std::string	strName;
}AreaInfo;

typedef struct
{
	DWORD	dwKey;
	DWORD	dwData;
}DataPairInfo;

typedef struct
{
	int			nType;
	std::string	strEffect;
	std::vector<std::string>	setText;
}MsgEffectInfo;

typedef struct
{
	int		nType;
	int		nData;
}MergeInfo;

typedef struct
{
	WORD		idBadge;
	std::string	strName;
}SynBadgeInfo;

typedef struct
{
	int			nData[7];
	std::string	strText;
}SynTotemPillarEntry;
typedef struct
{
	std::string	strName;
	std::vector<SynTotemPillarEntry>	setEntry;
}SynTotemPillarInfo;

typedef struct
{
	int		nMin;
	int		nMax;
	int		nData;
	int		idData;
}MountTypeInfo;

typedef struct
{
	std::string	strSection;
	std::string	strData;
	std::string	strText;
}CompatibleInfo;

typedef struct
{
	int		idItem;
	int		nPrice;
}ItemPriceInfo;
typedef struct
{
	int		idType;
	int		nThunder;
	int		nStar[100];
}ItemPriceEudemonInfo;

class CItemPriceData
{
public:
	CItemPriceData();
	~CItemPriceData();
	int		GetGemPrice ( int nGem1, int nGem2 );
	int		GetPlusPrice ( int nPlus );
	ItemPriceInfo*	FindItem ( DWORD idItem );
	ItemPriceEudemonInfo*	FindEudemon ( DWORD idType );

	int		m_nExchangeRate;
	int		m_nGemPrice[0x200];
	int		m_nPlusPrice[0x0D];
	std::map<DWORD, ItemPriceEudemonInfo*>	m_mapPrice;
	std::map<DWORD, ItemPriceInfo>			m_mapData;
};

typedef std::vector<EudBookExpInfo*>			VECTOR_EUDBOOKEXP;
typedef std::vector<MonsterPlantSortInfo*>		VECTOR_MONSTERPLANTSORT;
typedef std::map<DWORD, std::vector<EudBookDesInfo> >	MAP_EUDBOOKDES;
typedef std::map<DWORD, ChatEffectInfo>			MAP_CHATEFFECT;
typedef std::vector<SynMemberTitleInfo*>		VECTOR_SYNMEMBERTITLE;
typedef std::map<DWORD, MonsterFaceInfo>		MAP_MONSTERFACE;
typedef std::map<int, MsgEffectInfo*>			MAP_MSGEFFECT;
typedef std::map<DWORD, DWORD>					MAP_TOTEMPOWER;
typedef std::map<DWORD, std::vector<MountTypeInfo> >	MAP_MOUNTTYPE;
typedef std::map<DWORD, int>					MAP_MOUNTDATA;
typedef std::map<DWORD, MarketTargetInfo*>		MAP_MARKETTARGET;

class C3DRoleDataExX : public IRoleDataEx
{
public:
	C3DRoleDataExX();
	virtual ~C3DRoleDataExX();

	virtual void		Init ( void );
	virtual void		Reload ( void );
	virtual const AutoFinishTypeInfo*	GetAutoFinishType ( int nData1, int nData2 );
	virtual const AutoFinishTypeInfo*	GetAutoFinishTypeEx ( DWORD dwData, int nData2 );
	virtual const ChawDetailInfo*	GetChawDetail ( int idChaw );
	virtual int			GetMergeInfo ( DWORD idType );
	virtual BOOL		LoadBattleAdd ( const char* pszPath );
	virtual BattleAddInfo*	GetBattleAddInfo ( void );
	virtual void		SetBattleAddInfo ( BattleAddInfo* pInfo, const char* pszFile );
	virtual int			GetBatchAmount ( void );
	virtual DWORD		GetBatch ( int nIndex );
	virtual void		SaveBatch ( DWORD idBatch );
	virtual BOOL		LoadBatch ( const char* pszPath );
	virtual const EudRbnTypeInfo*	GetEudRbnTypeByIndex ( int nIndex, int nUnused );
	virtual const EudRbnTypeInfo*	GetEudRbnType ( DWORD idType, int nUnused );
	virtual DWORD		GetTotemPower ( DWORD idKey );
	virtual DWORD		GetTotemPole ( DWORD dwKey );
	virtual const EudPurchaseTypeInfo*	GetEudPurchaseTypeByIndex ( int nIndex, int nList );
	virtual const EudPurchaseTypeInfo*	GetEudPurchaseType ( DWORD idType, int nList );
	virtual int			GetEudPurchaseTypeAmount ( int nList );
	virtual const char*	GetAreaName ( int idArea );
	virtual const char*	GetSynMemberTitle ( const char* pszTitle, int nId );
	virtual DWORD		GetVip ( DWORD dwKey );
	virtual void		GetMapDestinationByMap ( DWORD idMap, std::vector<MapDestinationInfo>& setInfo );
	virtual void		GetMapDestinationByParent ( DWORD idParent, std::vector<MapDestinationInfo>& setInfo );
	virtual BOOL		GetMapDestination ( DWORD idMap, std::string strName, MapDestinationInfo* pInfo, DWORD* pidMap );
	virtual const MonsterFaceInfo*	GetMonsterFaceInfo ( DWORD idType );
	virtual const char*	GetMsgEffect ( int nType );
	virtual const char*	GetMsgEffectText ( int nType, int nIndex );
	virtual BOOL		GetMonsterPlantData ( int idPlant, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5 );
	virtual BOOL		GetMonsterPlantDataEx ( int idPlant, int* pData1, int* pData6, int* pData7 );
	virtual const EudBookSayHerroInfo*	GetEudBookSayHerro ( int nType, int nValue );
	virtual BOOL		GetMountType ( DWORD idType, DWORD dwLevel, int* pidData, int* pnData );
	virtual BOOL		GetMountTypeByHundred ( DWORD idType, DWORD dwValue, int* pidData, int* pnData );
	virtual int			GetMountData ( DWORD idData );
	virtual const StarUpInfo*	GetStarUpInfo ( int nStar );
	virtual int			GetItemPrice1 ( DWORD idItem );
	virtual int			GetItemPrice2 ( DWORD idItem, int nGem1, int nGem2, int nPlus );
	virtual int			GetItemPrice3 ( DWORD idType, int nStar );
	virtual unsigned __int64	GetItemPrice4 ( unsigned __int64 u64Value );
	virtual NewsChannelData*	GetNewsChannel ( void );
	virtual bool		GetCompatible ( const char* pszSection, int* pData );
	virtual bool		GetCompatibleText ( const char* pszSection, char* pszText, int nSize );
	virtual const char*	ReplaceCompatible ( OBJID idStr );
	virtual BOOL		GetEudBookExpData ( int idExp, int* pData );
	virtual const char*	GetEudBookExpText ( int idExp );
	virtual int			GetMonsterPlantSortAmount ( void );
	virtual const char*	GetMonsterPlantSortTitle ( int nIndex );
	virtual const char*	GetMonsterPlantSortName ( const char* pszTitle );
	virtual int			GetMonsterPlantAmount ( const char* pszTitle );
	virtual int			GetMonsterPlantId ( const char* pszTitle, UINT nIndex );
	virtual const char*	GetMonsterPlantText ( const char* pszTitle, UINT nIndex );
	virtual const char*	GetEudBookDes ( DWORD idDes, int nValue );
	virtual ChatEffectInfo*	GetChatEffectInfo ( DWORD idChat );
	virtual void		SetCompatibleData ( DWORD dwData );
	virtual DWORD		GetCompatibleData ( void );
	virtual void		LoadSynCastle ( int nScene );
	virtual int			GetSynCastleAmount0 ( void );
	virtual int			GetSynCastleAmount1 ( void );
	virtual int			GetSynCastleAmount2 ( void );
	virtual int			GetSynCastleAmount3 ( void );
	virtual int			GetSynCastleAmount4 ( void );
	virtual SynCastleInfo*	GetSynCastle0 ( int nIndex );
	virtual SynCastleInfo*	GetSynCastle1 ( int nIndex );
	virtual SynCastleInfo*	GetSynCastle2 ( int nIndex );
	virtual SynCastleInfo*	GetSynCastle3 ( int nIndex );
	virtual SynCastleInfo*	GetSynCastle4 ( int nIndex );
	virtual BOOL		CreateSynBadge ( void );
	virtual const char*	GetSynBadge ( WORD idBadge );
	virtual int			GetSynTotemPillarAmount ( void );
	virtual int			GetSynTotemPillar ( const char* pszName );
	virtual const char*	GetSynTotemPillarName ( int nIndex );
	virtual const char*	GetSynTotemPillarData1 ( const char* pszName, UINT nIndex );
	virtual int			GetSynTotemPillarData2 ( const char* pszName, UINT nIndex );
	virtual BOOL		GetSynTotemPillarData3 ( int idEntry, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5, int* pData6 );
	virtual DWORD		GetTotemPoleKey ( DWORD dwData );
	virtual const MarketTargetInfo*	GetMarketTarget ( DWORD idNpc );
	virtual const MarketTargetInfo*	FindMarketTarget ( int nIndex );
	virtual BOOL		CreateSynTotemPillar ( void );
	virtual void		DestroySynTotemPillar ( void );

private:
	void	Destroy ( void );
	BOOL	CreateEudBookExp ( void );
	void	DestroyEudBookExp ( void );
	BOOL	CreateSynMemberTitle ( void );
	void	DestroySynMemberTitle ( void );
	BOOL	CreateMonsterPlantSort ( void );
	void	DestroyMonsterPlantSort ( void );
	BOOL	CreateEudBookDes ( void );
	void	DestroyEudBookDes ( void );
	void	CreateEudRbnType ( void );
	void	CreateEudPurchaseType ( void );
	BOOL	CreateChatEffect ( void );
	void	DestroyChatEffect ( void );
	BOOL	CreateAreaInfo ( void );
	void	CreateVip ( void );
	BOOL	CreateMapDestination ( void );
	void	CreateMonsterFace ( void );
	BOOL	CreateMsgEffect ( void );
	void	DestroyMsgEffect ( void );
	BOOL	CreateEudBookSayHerro ( void );
	void	CreateTotemPole ( void );
	void	CreateTotemPower ( void );
	void	CreateMountType ( void );
	void	ReadItemPriceSection ( const char* pszTitle, int* pLine, DWORD idType, FILE* fp );
	BOOL	CreateItemPrice ( void );
	void	DestroyItemPrice ( void );
	BOOL	CreateStarUpInfo ( void );
	void	DestroyNewsChannel ( void );
	BOOL	CreateNewsChannel ( void );
	BOOL	CreateMergeInfo ( void );
	BOOL	CreateSynCastle ( void );
	void	CreateAutoFinishType ( void );
	BOOL	CreateChawDetail ( void );
	BOOL	CreateCompatible ( void );
	void	DestroyCompatible ( void );
	void	DecodeText ( char* pszText, int nSize, const char* pszKey );
	void	DestroySynCastle ( void );
	void	DestroyMarketTarget ( void );
	BOOL	CreateMarketTarget ( void );

private:
	VECTOR_EUDBOOKEXP				m_setEudBookExp;
	VECTOR_MONSTERPLANTSORT			m_setMonsterPlantSort;
	MAP_EUDBOOKDES					m_mapEudBookDes;
	std::vector<EudRbnTypeInfo>		m_setEudRbnType;
	std::vector<EudPurchaseTypeInfo>	m_setEudPurchaseType;
	std::vector<EudPurchaseTypeInfo>	m_setEudPurchaseType2;
	MAP_CHATEFFECT					m_mapChatEffect;
	VECTOR_SYNMEMBERTITLE			m_setSynMemberTitle;
	std::vector<AreaInfo>			m_setAreaInfo;
	std::vector<MapDestinationInfo>	m_setMapDestination;
	std::vector<DataPairInfo>		m_setVip;
	MAP_MONSTERFACE					m_mapMonsterFace;
	std::vector<AutoFinishTypeInfo>	m_setAutoFinishType;
	std::deque<DWORD>				m_setBatch;
	std::string						m_strBatch;
	std::vector<ChawDetailInfo>		m_setChawDetail;
	std::vector<MergeInfo>			m_setMergeInfo;
	BattleAddInfo					m_infoBattleAdd;
	std::vector<SynCastleInfo*>		m_setSynCastle[5];
	std::vector<SynBadgeInfo>		m_setSynBadge;
	std::vector<SynTotemPillarInfo*>	m_setSynTotemPillar;
	MAP_MSGEFFECT					m_mapMsgEffect;
	std::vector<EudBookSayHerroInfo>	m_setEudBookSayHerro;
	std::vector<DataPairInfo>		m_setTotemPole;
	MAP_TOTEMPOWER					m_mapTotemPower;
	MAP_MOUNTTYPE					m_mapMountType;
	MAP_MOUNTDATA					m_mapMountData;
	NewsChannelData					m_NewsChannel;
	std::deque<CompatibleInfo>		m_setCompatible;
	DWORD							m_dwCompatibleData;
	CItemPriceData					m_ItemPrice;
	std::deque<StarUpInfo>			m_setStarUp;
	MAP_MARKETTARGET				m_mapMarketTarget;
};

#endif
