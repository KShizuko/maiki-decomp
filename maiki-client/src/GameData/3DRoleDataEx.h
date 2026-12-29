#ifndef _GAMEDATA_3DROLEDATAEX_H
#define _GAMEDATA_3DROLEDATAEX_H

#include <string>
#include <vector>
#include "3DRoleData.h"

typedef struct
{
	char	szName[260];
	DWORD	idType;
	DWORD	dwData[3];
}EudPurchaseTypeInfo;

typedef struct
{
	DWORD	dwData[17];
}EudRbnTypeInfo;

typedef struct ChatEffectInfo
{
	int			nReserved;
	std::string	str3DEffect;
	std::string	strAniTitle;
	int			nWidth;
	BOOL		bShow;
	ChatEffectInfo() : nReserved(0), nWidth(0), bShow(FALSE) {}
}ChatEffectInfo;

typedef struct
{
	char	szName[255];
	char	szText[257];
	DWORD	dwData[3];
	DWORD	idParent;
	DWORD	idMap;
}MapDestinationInfo;

typedef struct
{
	std::string	strFace;
	std::string	strAni;
}MonsterFaceInfo;

typedef struct
{
	int			nType;
	int			nMin;
	int			nMax;
	std::string	strText;
}EudBookSayHerroInfo;

typedef struct
{
	int			nData[8];
	std::string	strText;
}MonsterPlantInfo;

typedef struct
{
	DWORD	dwTime;
	DWORD	dwRead;
	DWORD	dwNew;
}BattleAddInfo;

typedef struct
{
	std::string	strName;
	std::string	strText;
}NewsChannelInfo;
typedef struct
{
	std::vector<NewsChannelInfo>	setChannel;
	std::vector<std::string>		setText;
	DWORD							dwData[2];
}NewsChannelData;

typedef struct
{
	DWORD	idType;
	DWORD	dwData;
	int		nData[3];
}AutoFinishTypeInfo;

typedef struct
{
	int			nId;
	std::string	strText[7];
	int			nData;
	std::string	strText2[2];
}ChawDetailInfo;

typedef struct
{
	int		nMin;
	int		nMax;
	int		nDigit[4];
}StarUpInfo;

typedef struct
{
	std::string	strName;
	int			nX;
	int			nY;
	int			nLeft;
	int			nTop;
	int			nRight;
	int			nBottom;
	BYTE		ucLayoutType;
	int			nMinData;
	int			nMaxData;
	BYTE		ucFocusOn;
	BYTE		ucBackScreen;
	std::string	strFrame1;
	std::string	strFrame2;
	std::vector<std::string>	setFrameEffect;
	std::string	strEffect;
	std::string	strClickMusic;
}SynCastleInfo;

typedef struct
{
	int			nIndex;
	std::string	strName;
	int			idNpc;
	int			nPosX;
	int			nPosY;
}MarketTargetInfo;

class IRoleDataEx
{
public:
	virtual void		Init ( void ) = 0;
	virtual void		Reload ( void ) = 0;
	virtual const AutoFinishTypeInfo*	GetAutoFinishType ( int nData1, int nData2 ) = 0;
	virtual const AutoFinishTypeInfo*	GetAutoFinishTypeEx ( DWORD dwData, int nData2 ) = 0;
	virtual const ChawDetailInfo*	GetChawDetail ( int idChaw ) = 0;
	virtual int			GetMergeInfo ( DWORD idType ) = 0;
	virtual BOOL		LoadBattleAdd ( const char* pszPath ) = 0;
	virtual BattleAddInfo*	GetBattleAddInfo ( void ) = 0;
	virtual void		SetBattleAddInfo ( BattleAddInfo* pInfo, const char* pszFile ) = 0;
	virtual int			GetBatchAmount ( void ) = 0;
	virtual DWORD		GetBatch ( int nIndex ) = 0;
	virtual void		SaveBatch ( DWORD idBatch ) = 0;
	virtual BOOL		LoadBatch ( const char* pszPath ) = 0;
	virtual const EudRbnTypeInfo*	GetEudRbnTypeByIndex ( int nIndex, int nUnused ) = 0;
	virtual const EudRbnTypeInfo*	GetEudRbnType ( DWORD idType, int nUnused ) = 0;
	virtual DWORD		GetTotemPower ( DWORD idKey ) = 0;
	virtual DWORD		GetTotemPole ( DWORD dwKey ) = 0;
	virtual const EudPurchaseTypeInfo*	GetEudPurchaseTypeByIndex ( int nIndex, int nList ) = 0;
	virtual const EudPurchaseTypeInfo*	GetEudPurchaseType ( DWORD idType, int nList ) = 0;
	virtual int			GetEudPurchaseTypeAmount ( int nList ) = 0;
	virtual const char*	GetAreaName ( int idArea ) = 0;
	virtual const char*	GetSynMemberTitle ( const char* pszTitle, int nId ) = 0;
	virtual DWORD		GetVip ( DWORD dwKey ) = 0;
	virtual void		GetMapDestinationByMap ( DWORD idMap, std::vector<MapDestinationInfo>& setInfo ) = 0;
	virtual void		GetMapDestinationByParent ( DWORD idParent, std::vector<MapDestinationInfo>& setInfo ) = 0;
	virtual BOOL		GetMapDestination ( DWORD idMap, std::string strName, MapDestinationInfo* pInfo, DWORD* pidMap ) = 0;
	virtual const MonsterFaceInfo*	GetMonsterFaceInfo ( DWORD idType ) = 0;
	virtual const char*	GetMsgEffect ( int nType ) = 0;
	virtual const char*	GetMsgEffectText ( int nType, int nIndex ) = 0;
	virtual BOOL		GetMonsterPlantData ( int idPlant, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5 ) = 0;
	virtual BOOL		GetMonsterPlantDataEx ( int idPlant, int* pData1, int* pData6, int* pData7 ) = 0;
	virtual const EudBookSayHerroInfo*	GetEudBookSayHerro ( int nType, int nValue ) = 0;
	virtual BOOL		GetMountType ( DWORD idType, DWORD dwLevel, int* pidData, int* pnData ) = 0;
	virtual BOOL		GetMountTypeByHundred ( DWORD idType, DWORD dwValue, int* pidData, int* pnData ) = 0;
	virtual int			GetMountData ( DWORD idData ) = 0;
	virtual const StarUpInfo*	GetStarUpInfo ( int nStar ) = 0;
	virtual int			GetItemPrice1 ( DWORD idItem ) = 0;
	virtual int			GetItemPrice2 ( DWORD idItem, int nGem1, int nGem2, int nPlus ) = 0;
	virtual int			GetItemPrice3 ( DWORD idType, int nStar ) = 0;
	virtual unsigned __int64	GetItemPrice4 ( unsigned __int64 u64Value ) = 0;
	virtual NewsChannelData*	GetNewsChannel ( void ) = 0;
	virtual bool		GetCompatible ( const char* pszSection, int* pData ) = 0;
	virtual bool		GetCompatibleText ( const char* pszSection, char* pszText, int nSize ) = 0;
	virtual const char*	ReplaceCompatible ( OBJID idStr ) = 0;
	virtual BOOL		GetEudBookExpData ( int idExp, int* pData ) = 0;
	virtual const char*	GetEudBookExpText ( int idExp ) = 0;
	virtual int			GetMonsterPlantSortAmount ( void ) = 0;
	virtual const char*	GetMonsterPlantSortTitle ( int nIndex ) = 0;
	virtual const char*	GetMonsterPlantSortName ( const char* pszTitle ) = 0;
	virtual int			GetMonsterPlantAmount ( const char* pszTitle ) = 0;
	virtual int			GetMonsterPlantId ( const char* pszTitle, UINT nIndex ) = 0;
	virtual const char*	GetMonsterPlantText ( const char* pszTitle, UINT nIndex ) = 0;
	virtual const char*	GetEudBookDes ( DWORD idDes, int nValue ) = 0;
	virtual ChatEffectInfo*	GetChatEffectInfo ( DWORD idChat ) = 0;
	virtual void		SetCompatibleData ( DWORD dwData ) = 0;
	virtual DWORD		GetCompatibleData ( void ) = 0;
	virtual void		LoadSynCastle ( int nScene ) = 0;
	virtual int			GetSynCastleAmount0 ( void ) = 0;
	virtual int			GetSynCastleAmount1 ( void ) = 0;
	virtual int			GetSynCastleAmount2 ( void ) = 0;
	virtual int			GetSynCastleAmount3 ( void ) = 0;
	virtual int			GetSynCastleAmount4 ( void ) = 0;
	virtual SynCastleInfo*	GetSynCastle0 ( int nIndex ) = 0;
	virtual SynCastleInfo*	GetSynCastle1 ( int nIndex ) = 0;
	virtual SynCastleInfo*	GetSynCastle2 ( int nIndex ) = 0;
	virtual SynCastleInfo*	GetSynCastle3 ( int nIndex ) = 0;
	virtual SynCastleInfo*	GetSynCastle4 ( int nIndex ) = 0;
	virtual BOOL		CreateSynBadge ( void ) = 0;
	virtual const char*	GetSynBadge ( WORD idBadge ) = 0;
	virtual int			GetSynTotemPillarAmount ( void ) = 0;
	virtual int			GetSynTotemPillar ( const char* pszName ) = 0;
	virtual const char*	GetSynTotemPillarName ( int nIndex ) = 0;
	virtual const char*	GetSynTotemPillarData1 ( const char* pszName, UINT nIndex ) = 0;
	virtual int			GetSynTotemPillarData2 ( const char* pszName, UINT nIndex ) = 0;
	virtual BOOL		GetSynTotemPillarData3 ( int idEntry, int* pData1, int* pData2, int* pData3, int* pData4, int* pData5, int* pData6 ) = 0;
	virtual DWORD		GetTotemPoleKey ( DWORD dwData ) = 0;
	virtual const MarketTargetInfo*	GetMarketTarget ( DWORD idNpc ) = 0;
	virtual const MarketTargetInfo*	FindMarketTarget ( int nIndex ) = 0;
	virtual				~IRoleDataEx ( void ) = 0;
};
inline IRoleDataEx::~IRoleDataEx ( void ) {}

extern "C" GAMEDATA_API IRoleDataEx* RoleDataQueryEx ( void );
extern "C" GAMEDATA_API void RoleDataDestroyEx ( void );

#endif
