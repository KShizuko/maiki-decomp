#if !defined(AFX_MYGAMEDATAIMP_H__INCLUDED_)
#define AFX_MYGAMEDATAIMP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <vector>
#include <deque>
#include <map>
#include <string>
#include <time.h>
#include <string.h>
#include <wchar.h>
#include <stdlib.h>

struct MYGAMEDATA_SECTION
{
	std::string							strName;
	std::map<std::string, std::string>	mapValue;
};
typedef std::vector<MYGAMEDATA_SECTION*>	VECTOR_MYGAMEDATA_SECTION;

class CMyGameDataIni
{
public:
	~CMyGameDataIni();

	VECTOR_MYGAMEDATA_SECTION::iterator	GetFirst	(MYGAMEDATA_SECTION*& pSection);
	BOOL			GetNext		(VECTOR_MYGAMEDATA_SECTION::iterator& it, MYGAMEDATA_SECTION*& pSection);
	const char*		GetString	(MYGAMEDATA_SECTION* pSection, const char* pszKey, BOOL bReport);
	int				GetInt		(MYGAMEDATA_SECTION* pSection, const char* pszKey, int nDefault, BOOL bReport);

public:
	VECTOR_MYGAMEDATA_SECTION	m_setSection;
};

struct CastleUnitTypeInfo1
{
	OBJID				id;
	DWORD				dwData04;
	int					nCenterX;
	int					nCenterY;
	int					nBaseX;
	int					nBaseY;
	int					nScopeX;
	int					nScopeY;
	std::string			str20;
	std::string			str30;
	std::string			strSeason[4];
	std::vector<int>	setForbidTerrain;
};
typedef std::vector<CastleUnitTypeInfo1>				VECTOR_CASTLEUNITTYPEINFO1REC;
typedef std::map<OBJID, VECTOR_CASTLEUNITTYPEINFO1REC*>	MAP_CASTLEUNITTYPEINFO1;

struct CastleUnitTypeInfo0
{
	OBJID				id;
	DWORD				dwData04;
	int					nBaseX;
	int					nBaseY;
	std::string			str10;
	std::string			str20;
	std::string			strSeason[4];
	std::vector<int>	setForbidTerrain;
};
typedef std::vector<CastleUnitTypeInfo0>				VECTOR_CASTLEUNITTYPEINFO0REC;
typedef std::map<OBJID, VECTOR_CASTLEUNITTYPEINFO0REC*>	MAP_CASTLEUNITTYPEINFO0;

struct BUILDINGTYPE_FILEINFO
{
	OBJID		id;
	DWORD		dwPosX;
	DWORD		dwPosY;
	BYTE		ucData0C;
	BYTE		ucData0D;
	BYTE		ucData0E;
	BYTE		ucData0F;
	BYTE		ucData10;
	char		szText11[32];
	char		szText31[32];
	char		szText51[32];
	char		szText71[32];
	char		szText91[4][128];
	DWORD		dwData294;
	BYTE		ucData298;
	BYTE		ucData299;
	DWORD		dwData29C;
	DWORD		dwData2A0;
	DWORD		dwData2A4;
	DWORD		dwData2A8;
};

struct CastleObjTypeInfo
{
	OBJID		id;
	DWORD		dwPosX;
	DWORD		dwPosY;
	DWORD		dwData0C;
	DWORD		dwData10;
	BYTE		ucData14;
	BYTE		ucData15;
	BYTE		ucData16;
	std::string	str18;
	std::string	str28;
	std::string	str38;
	std::string	str48;
	std::string	str58[4];
	DWORD		dwData98;
	BYTE		ucData9C;
	BYTE		ucData9D;
	DWORD		dwDataA0;
	DWORD		dwDataA4;
	DWORD		dwDataA8;
	DWORD		dwDataAC;
	std::vector<int>	setData;
};
typedef std::map<OBJID, CastleObjTypeInfo*>	MAP_CASTLEOBJTYPEINFO;

struct CastleTalkOption
{
	std::string	strText;
	DWORD		dwData10;
};

struct CastleTalkInfo
{
	int			nIndex;
	int			nData04;
	std::string	strText;
	std::vector<CastleTalkOption>	setOption;
};
typedef std::vector<CastleTalkInfo*>			VECTOR_CASTLETALKINFO;
typedef std::map<OBJID, VECTOR_CASTLETALKINFO*>	MAP_CASTLETALKINFO;

struct CastleLevelInfo
{
	int			nLevel;
	DWORD		dwMoney;
	DWORD		dwEmoney;
	DWORD		dwWoods;
	DWORD		dwPopulation;
	DWORD		dwData14;
};
typedef std::vector<CastleLevelInfo>	VECTOR_CASTLELEVELINFO;

struct CastleUnitNameInfo
{
	std::string	strName;
	DWORD		dwLook;
	BYTE		ucRangeX;
	BYTE		ucRangeY;
	BYTE		ucType;
	DWORD		dwData18;
	DWORD		dwData1C;
	std::vector<int>	setTalk;
	std::vector<int>	setForbidTerrain;
};
typedef std::map<OBJID, CastleUnitNameInfo>	MAP_CASTLEUNITNAMEINFO;

struct RealmTypeInfo
{
	std::string					strSection;
	int							nType;
	std::string					strName;
	std::string					strTitle;
	int							nPriority;
	__int64						i64Flag;
	std::vector<std::string>	setDesc;
};
typedef std::vector<RealmTypeInfo*>	VECTOR_REALMTYPEINFO;

typedef std::vector<CastleUnitTypeInfo0*>	VECTOR_CASTLEUNITTYPEINFO0;
typedef std::vector<CastleUnitTypeInfo1*>	VECTOR_CASTLEUNITTYPEINFO1;
typedef std::vector<CastleObjTypeInfo*>		VECTOR_CASTLEOBJTYPEINFO;

struct RealmRecord
{
	OBJID	id;
	OBJID	idType;
	DWORD	dwLook;
	DWORD	dwData0C;
	int		nKind;
	DWORD	dwData14;
};
typedef std::vector<RealmRecord>	VECTOR_REALMRECORD;

typedef struct
{
	DWORD			dwData00;
	DWORD			dwData04;
	unsigned short	usMinLev;
	unsigned short	usMaxLev;
	unsigned char	ucData0C;
	unsigned char	ucMinVip;
	unsigned char	ucMaxVip;
	unsigned char	ucData0F;
	unsigned char	ucData10;
	unsigned char	ucBtnActionType;
	unsigned short	usMinSynRank;
	unsigned short	usMaxSynRank;
	unsigned short	usMinData16;
	unsigned short	usMaxData18;
	unsigned char	ucMaxTitle;
	unsigned char	ucMinTitle;
	unsigned char	ucKey;
	unsigned char	ucSex;
	unsigned char	ucProfession;
	std::string		strBtnTitle;
	unsigned short	usDlgID;
	std::string		strTrue;
	std::string		strFalse;
	std::string		strDesc;
	std::string		strAutoRunTitle;
	DWORD			dwFlag;
}InstructInfo;
typedef std::vector<InstructInfo*>				VEC_INSTRUCTINFO;
typedef std::map<DWORD, VEC_INSTRUCTINFO>		MAP_INSTRUCTINFO;

struct SYNWARTUTORIAL_INFO
{
	std::string					strTitle;
	std::vector<std::string>	setDesc;
};
typedef std::vector<SYNWARTUTORIAL_INFO>	VECTOR_SYNWARTUTORIAL;

struct ITEMCATEGORY_RANGE
{
	DWORD	dwMin;
	DWORD	dwMax;
};
typedef std::vector<ITEMCATEGORY_RANGE>						VECTOR_ITEMCATEGORY_RANGE;
typedef std::map<std::string, VECTOR_ITEMCATEGORY_RANGE>	MAP_ITEMCATEGORY;

struct TUTORTYPE_INFO
{
	unsigned short	usTutorLev;
	unsigned short	usExpNeed;
	unsigned char	ucStudentNum;
	unsigned char	ucBattleShare;
	unsigned char	ucFetchFactor;
	unsigned char	ucLevNeed;
};
typedef std::vector<TUTORTYPE_INFO*>	VECTOR_TUTORTYPE;

struct TODOLISTHELP_INFO
{
	unsigned char				ucMinLev;
	unsigned char				ucMaxLev;
	unsigned char				ucGodBless;
	unsigned char				ucMinVip;
	unsigned char				ucMaxVip;
	unsigned char				ucProfession;
	unsigned char				ucAmount;
	std::vector<std::string>	setLine;
};
typedef std::vector<TODOLISTHELP_INFO*>	VECTOR_TODOLISTHELP;

struct COUNSELLOR_DATA
{
	int		nType;
	int		nReqLev;
	int		nData8;
	int		nData0C;
	int		nData10;
	int		nData14;
};
typedef std::vector<COUNSELLOR_DATA>		VECTOR_COUNSELLOR_DATA;
typedef std::map<int, VECTOR_COUNSELLOR_DATA>	MAP_COUNSELLOR_DATA;

typedef std::vector<std::string>				VECTOR_MYGAMEDATA_STRING;
typedef std::map<int, VECTOR_MYGAMEDATA_STRING>	MAP_MYGAMEDATA_STRINGS;
typedef std::map<OBJID, std::string>			MAP_DEPOTNPC;

struct PORTAL_INFO
{
	OBJID		id;
	int			nRequireType[3];
	std::string	strRequire[3];
};
typedef std::map<int, PORTAL_INFO*>	MAP_PORTAL;

typedef std::deque<std::string>							DEQUE_MYGAMEDATA_STRING;
typedef std::pair<int, DEQUE_MYGAMEDATA_STRING>			BATTLETUTORIAL_INFO;
typedef std::multimap<int, BATTLETUTORIAL_INFO>			MAP_BATTLETUTORIAL;

struct SPONSOR_INFO
{
	unsigned short	usId;
	unsigned char	ucType;
	unsigned char	ucMod;
	DWORD			dwBegin;
	DWORD			dwEnd;
	std::string		strFlash;
	std::string		strIC;
};
typedef std::deque<SPONSOR_INFO*>	DEQUE_SPONSOR;

struct SPONSOR_FILTER
{
	int		nMode;
	bool	IsOutOfTime	(const SPONSOR_INFO* pInfo) const;
	bool	operator()	(const SPONSOR_INFO* pInfo) const;
};

struct MISCTYPE_INFO
{
	int		nIndex;
	int		nValue;
};
typedef std::vector<MISCTYPE_INFO>	VECTOR_MISCTYPE;

struct CARDSHOW_INFO
{
	OBJID		id;
	int			nType;
	__int64		i64Mask;
	int			nPosX;
	int			nPosY;
	int			nPosX2;
	int			nPosY2;
	std::string	strName;
	std::string	strEffect1;
	std::string	strEffect2;
	std::string	strAni;
	std::string	strText;
};
typedef std::vector<CARDSHOW_INFO*>	VECTOR_CARDSHOW;

inline void CardShowReadPair(const std::string& strPos, int* pnPosX, int* pnPosY)
{
	UINT nPos = strPos.find("|", 0);
	if (nPos != std::string::npos)
	{
		std::string strX = strPos.substr(0, nPos);
		if (strX.size() > 0)
			*pnPosX	=atoi(strX.c_str());
		nPos++;
		std::string strY = strPos.substr(nPos, strPos.size());
		if (strY.size() > 0)
			*pnPosY	=atoi(strY.c_str());
	}
}

inline void CardShowReadPos(const char* pszPos, CARDSHOW_INFO* pInfo)
{
	std::string strPos;
	strPos.assign(pszPos);
	UINT nCut = strPos.find(",", 0);
	if (nCut != std::string::npos)
	{
		std::string strFirst	=strPos.substr(0, nCut);
		std::string strSecond	=strPos.substr(nCut + 1, strPos.size());
		CardShowReadPair(strFirst, &pInfo->nPosX, &pInfo->nPosY);
		CardShowReadPair(strSecond, &pInfo->nPosX2, &pInfo->nPosY2);
	}
	else
		CardShowReadPair(strPos, &pInfo->nPosX, &pInfo->nPosY);
}

struct ALCHEMY_ENTRY
{
	int		nKind;
	int		nType;
	int		nAmount;
};
struct ALCHEMY_INFO
{
	int							nTotalAmount;
	int							nLevelAdd;
	std::vector<ALCHEMY_ENTRY>	setType;
};
typedef std::map<int, ALCHEMY_INFO*>	MAP_ALCHEMY;
typedef std::map<int, std::string>		MAP_BATTLEEFFECT;

struct MYGAMEDATA_ENTRY194
{
	DWORD			dwData0;
	std::string		strData4;
};
typedef std::map<std::string, std::vector<MYGAMEDATA_ENTRY194> >	MAP_MYGAMEDATA_ENTRY194;

struct MOONBOX_INFO
{
	BYTE				ucKind;
	BYTE				ucBox;
	BYTE				uc2;
	BYTE				uc3;
	std::deque<DWORD>	setType;
};
typedef std::vector<MOONBOX_INFO>	VECTOR_MOONBOX;
typedef std::vector<WCHAR*>			VECTOR_SILENTWORD;

inline void SilentWordDecode(char* pBuf, int nSize, const char* pszKey)
{
	int nKey	=strlen(pszKey);
	for (int i = 0; i < nSize; i++)
		pBuf[i]	^=pszKey[i % nKey];
}

inline BOOL SilentWordAdd(const char* pszWord, VECTOR_SILENTWORD* pSet)
{
	if (!pszWord)
		return FALSE;
	int nWide	=::MultiByteToWideChar(0, 0, pszWord, -1, NULL, 0);
	WCHAR* pwszWord	=new WCHAR[nWide + 1];
	memset(pwszWord, 0, (nWide + 1) * sizeof(WCHAR));
	::MultiByteToWideChar(0, 0, pszWord, -1, pwszWord, nWide);
	int nLen	=wcslen(pwszWord);
	if (nLen >= 32 || nLen < 2)
	{
		pSet->push_back(pwszWord);
		return FALSE;
	}
	UINT uMask	=1;
	for (int i = 1; i < nLen - 1; i++)
		uMask	|=1 << i;
	UINT uSize	=uMask + nLen + 1;
	for (UINT m = 0; m <= uMask; m++)
	{
		WCHAR* pwszText	=new WCHAR[uSize];
		memset(pwszText, 0, uSize * sizeof(WCHAR));
		pwszText[0]	=pwszWord[0];
		for (int j = 1; j < nLen; j++)
		{
			if (m & (1 << (j - 1)))
				wcscat(pwszText, L"*");
			wcsncat(pwszText, pwszWord + j, 1);
		}
		pSet->push_back(pwszText);
	}
	if (pwszWord)
		delete [] pwszWord;
	return TRUE;
}

class IMyGameData
{
public:
	virtual void					Load				()	= 0;
	virtual void					Clear				()	= 0;
	virtual void					Reload				()	= 0;
	virtual void					ListFurniture		(VECTOR_CASTLEUNITTYPEINFO1& setInfo)	= 0;
	virtual CastleUnitTypeInfo1*	GetFurniture		(OBJID id, int nMode)	= 0;
	virtual void					ListScene			(VECTOR_CASTLEUNITTYPEINFO0& setInfo)	= 0;
	virtual CastleUnitTypeInfo0*	GetScene			(OBJID id, int nMode)	= 0;
	virtual void					ListBuildingType	(VECTOR_CASTLEOBJTYPEINFO& setInfo)	= 0;
	virtual CastleObjTypeInfo*		GetBuildingType		(OBJID id)	= 0;
	virtual CastleLevelInfo*		GetCastleLevel		(int nLevel)	= 0;
	virtual CastleTalkInfo*			GetTalk				(OBJID id)	= 0;
	virtual CastleTalkInfo*			GetTalkByIndex		(OBJID id, int nIndex)	= 0;
	virtual CastleUnitNameInfo*		GetNpcInfo			(OBJID idType)	= 0;
	virtual RealmTypeInfo*			GetRealmTipByIndex	(int nIndex)	= 0;
	virtual RealmTypeInfo*			GetRealmTip			(__int64 i64Flag)	= 0;
	virtual int						GetRealmTipAmount	()	= 0;
	virtual RealmRecord*			GetMagicFieldByType	(OBJID idType)	= 0;
	virtual RealmRecord*			GetMagicField		(OBJID id)	= 0;
	virtual VEC_INSTRUCTINFO*		GetToDoList			(DWORD dwType)	= 0;
	virtual BOOL					IsItemTypeOfClass	(const char* pszClass, OBJID idType)	= 0;
	virtual void					ListItemTypeOfClass	(const char* pszClass, std::vector<OBJID>& setType)	= 0;
	virtual int						GetSynWarTutorialAmount	()	= 0;
	virtual SYNWARTUTORIAL_INFO*	GetSynWarTutorialByIndex	(int nIndex)	= 0;
	virtual COUNSELLOR_DATA*		GetOfficialType		(int nType, int nLevel, int* pIsLast)	= 0;
	virtual const char*				GetOfficialTypeName	(int nStar, DWORD dwData, unsigned char ucData)	= 0;
	virtual const char*				GetDepotNpcName		(OBJID idNpc)	= 0;
	virtual TUTORTYPE_INFO*			GetTutorType		(int nTutorLev)	= 0;
	virtual int						GetTutorTypeAmount	()	= 0;
	virtual bool					GetTodolistHelp		(VECTOR_MYGAMEDATA_STRING& setLine)	= 0;
	virtual BOOL					GetEudConsultantTutorial	(int idType, VECTOR_MYGAMEDATA_STRING& setLine)	= 0;
	virtual BOOL					GetBattleTutorial	(int id, DEQUE_MYGAMEDATA_STRING& setLine, int nType)	= 0;
	virtual void					GetSponsor			(SPONSOR_INFO** ppInfo, DEQUE_SPONSOR& setFirst, DEQUE_SPONSOR& setSecond)	= 0;
	virtual PORTAL_INFO*			GetPortal			(int id)	= 0;
	virtual void					SetData114			(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3)	= 0;
	virtual DWORD*					GetData114			()	= 0;
	virtual CARDSHOW_INFO*			GetCardShow			(OBJID id)	= 0;
	virtual OBJID					GetCardShowIdByMask	(__int64 i64Mask)	= 0;
	virtual OBJID					GetCardShowIdByName	(const char* pszName)	= 0;
	virtual int						GetMiscType			(int nIndex)	= 0;
	virtual ALCHEMY_INFO*			GetAlchemy			(int nLevel)	= 0;
	virtual const char*				GetBattleEffect		(int nValue)	= 0;
	virtual std::string				GetLunarDate		(USHORT usYear, USHORT usMonth, USHORT usDay, USHORT usKey)	= 0;
	virtual std::string				GetMonthName		(USHORT usMonth)	= 0;
	virtual std::string				GetDayName			(USHORT usDay)	= 0;
	virtual std::string				GetFestivalName		(USHORT usKey)	= 0;
	virtual VECTOR_SILENTWORD*		GetSilentWord		()	= 0;
	virtual BOOL					GetMoonBoxItem		(int nKind, int nBox, std::deque<DWORD>& setType)	= 0;
	virtual BOOL					GetMoonBox			(int nKind, int nBox, BYTE* puc2, BYTE* puc3)	= 0;
};

class CMyGameDataImp : public IMyGameData
{
	friend struct MyGameDataProbe;
public:
	CMyGameDataImp();
	~CMyGameDataImp();

	static IMyGameData*	GetInstance	();
	static void			Release		();

public:
	virtual void					Load				();
	virtual void					Clear				();
	virtual void					Reload				();
	virtual void					ListFurniture		(VECTOR_CASTLEUNITTYPEINFO1& setInfo);
	virtual CastleUnitTypeInfo1*	GetFurniture		(OBJID id, int nMode);
	virtual void					ListScene			(VECTOR_CASTLEUNITTYPEINFO0& setInfo);
	virtual CastleUnitTypeInfo0*	GetScene			(OBJID id, int nMode);
	virtual void					ListBuildingType	(VECTOR_CASTLEOBJTYPEINFO& setInfo);
	virtual CastleObjTypeInfo*		GetBuildingType		(OBJID id);
	virtual CastleLevelInfo*		GetCastleLevel		(int nLevel);
	virtual CastleTalkInfo*			GetTalk				(OBJID id);
	virtual CastleTalkInfo*			GetTalkByIndex		(OBJID id, int nIndex);
	virtual CastleUnitNameInfo*		GetNpcInfo			(OBJID idType);
	virtual RealmTypeInfo*			GetRealmTipByIndex	(int nIndex);
	virtual RealmTypeInfo*			GetRealmTip			(__int64 i64Flag);
	virtual int						GetRealmTipAmount	();
	virtual RealmRecord*			GetMagicFieldByType	(OBJID idType);
	virtual RealmRecord*			GetMagicField		(OBJID id);
	virtual VEC_INSTRUCTINFO*		GetToDoList			(DWORD dwType);
	virtual BOOL					IsItemTypeOfClass	(const char* pszClass, OBJID idType);
	virtual void					ListItemTypeOfClass	(const char* pszClass, std::vector<OBJID>& setType);
	virtual int						GetSynWarTutorialAmount	();
	virtual SYNWARTUTORIAL_INFO*	GetSynWarTutorialByIndex	(int nIndex);
	virtual COUNSELLOR_DATA*		GetOfficialType		(int nType, int nLevel, int* pIsLast);
	virtual const char*				GetOfficialTypeName	(int nStar, DWORD dwData, unsigned char ucData);
	virtual const char*				GetDepotNpcName		(OBJID idNpc);
	virtual TUTORTYPE_INFO*			GetTutorType		(int nTutorLev);
	virtual int						GetTutorTypeAmount	();
	virtual bool					GetTodolistHelp		(VECTOR_MYGAMEDATA_STRING& setLine);
	virtual BOOL					GetEudConsultantTutorial	(int idType, VECTOR_MYGAMEDATA_STRING& setLine);
	virtual BOOL					GetBattleTutorial	(int id, DEQUE_MYGAMEDATA_STRING& setLine, int nType);
	virtual void					GetSponsor			(SPONSOR_INFO** ppInfo, DEQUE_SPONSOR& setFirst, DEQUE_SPONSOR& setSecond);
	virtual PORTAL_INFO*			GetPortal			(int id);
	virtual void					SetData114			(DWORD dwData0, DWORD dwData1, DWORD dwData2, DWORD dwData3);
	virtual DWORD*					GetData114			();
	virtual CARDSHOW_INFO*			GetCardShow			(OBJID id);
	virtual OBJID					GetCardShowIdByMask	(__int64 i64Mask);
	virtual OBJID					GetCardShowIdByName	(const char* pszName);
	virtual int						GetMiscType			(int nIndex);
	virtual ALCHEMY_INFO*			GetAlchemy			(int nLevel);
	virtual const char*				GetBattleEffect		(int nValue);
	virtual std::string				GetLunarDate		(USHORT usYear, USHORT usMonth, USHORT usDay, USHORT usKey);
	virtual std::string				GetMonthName		(USHORT usMonth);
	virtual std::string				GetDayName			(USHORT usDay);
	virtual std::string				GetFestivalName		(USHORT usKey);
	virtual VECTOR_SILENTWORD*		GetSilentWord		();
	virtual BOOL					GetMoonBoxItem		(int nKind, int nBox, std::deque<DWORD>& setType);
	virtual BOOL					GetMoonBox			(int nKind, int nBox, BYTE* puc2, BYTE* puc3);

private:
	BOOL	ReadIniFile				(const char* pszFile, CMyGameDataIni& ini);

	BOOL	LoadFurniture			();
	BOOL	LoadScene				();
	BOOL	LoadBuildingType		();
	BOOL	LoadTalk				();
	BOOL	LoadCastleLevel			();
	BOOL	LoadNpcInfo				();
	BOOL	LoadRealmTip			();
	void	ClearFurniture			();
	void	ClearScene				();
	void	ClearBuildingType		();
	void	ClearTalk				();
	void	ClearCastleLevel		();
	void	ClearNpcInfo			();
	void	ClearRealmTip			();

	BOOL	LoadMagicField			();
	void	ClearMagicField			();
	BOOL	LoadToDoList			();
	void	ClearToDoList			();
	BOOL	LoadItemCategory		();
	void	ReportReadError			(std::string strFile, std::string strSection, std::string strKey);
	BOOL	LoadSynWarTutorial		();
	void	ClearSynWarTutorial		();
	BOOL	LoadTutorType			();
	void	ClearTutorType			();
	BOOL	LoadTodolistHelp		();
	void	ClearTodolistHelp		();
	BOOL	LoadEudConsultantTutorial();
	BOOL	LoadOfficialType		();
	void	ClearOfficialType		();
	BOOL	LoadDepotNpc			();
	BOOL	LoadPortal				();
	void	ClearPortal				();
	BOOL	LoadBattleTutorial		();
	void	ClearBattleTutorial		();
	BOOL	LoadSponsor				();
	void	ClearSponsor			();
	BOOL	LoadMiscType			();
	void	ClearMiscType			();
	BOOL	LoadCardShow			();
	void	ClearCardShow			();
	BOOL	LoadAlchemy				();
	void	ClearAlchemy			();
	BOOL	LoadBattleEffect		();
	void	ClearBattleEffect		();
	BOOL	LoadGameDate			();
	void	ClearGameDate			();
	void	LoadSilentWord			();
	void	ClearSilentWord			();
	BOOL	LoadMoonBox				();
	void	ClearEmptyA				();
	void	ClearEmptyB				();

private:
	MAP_CASTLEUNITTYPEINFO1		m_mapFurniture;
	MAP_CASTLEUNITTYPEINFO0		m_mapScene;
	MAP_CASTLEOBJTYPEINFO		m_mapBuildingType;
	MAP_CASTLETALKINFO			m_mapTalk;
	VECTOR_CASTLELEVELINFO		m_setCastleLevel;
	MAP_CASTLEUNITNAMEINFO		m_mapNpcInfo;
	VECTOR_REALMTYPEINFO		m_setRealmTip;
	VECTOR_REALMRECORD			m_setMagicField;
	MAP_INSTRUCTINFO			m_mapToDoList;
	VECTOR_SYNWARTUTORIAL		m_setSynWarTutorial;
	MAP_ITEMCATEGORY			m_mapItemCategory;
	VECTOR_TUTORTYPE			m_setTutorType;
	VECTOR_TODOLISTHELP			m_setTodolistHelp;
	MAP_COUNSELLOR_DATA			m_mapOfficialType;
	MAP_MYGAMEDATA_STRINGS		m_mapEudConsultantTutorial;
	MAP_DEPOTNPC				m_mapDepotNpc;
	MAP_PORTAL					m_mapPortal;
	DWORD						m_dwData114[4];
	MAP_BATTLETUTORIAL			m_mapBattleTutorial;
	DEQUE_SPONSOR				m_setSponsor;
	VECTOR_MISCTYPE				m_setMiscType;
	VECTOR_CARDSHOW				m_setCardShow;
	MAP_ALCHEMY					m_mapAlchemy;
	MAP_MYGAMEDATA_ENTRY194		m_mapData194;
	MAP_BATTLEEFFECT			m_mapBattleEffect;
	VECTOR_MYGAMEDATA_SECTION	m_setGameDate;
	VECTOR_SILENTWORD			m_setSilentWord;
	std::vector<DWORD>			m_setData1D4;
	VECTOR_MOONBOX				m_setMoonBox;
};

IMyGameData*	MyGameDataImpQuery		();
void			MyGameDataImpRelease	();

struct FEATUREHUB_RUN;
void		ShowTextVertical	(int nPosX, int nPosY, DWORD dwColor, const char* pszText, const char* pszFont, int nFontSize, int nSpace);
__time32_t	MakeTime			(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec);
void		ShowTipText			(const char* pszText, int nPosX, int nPosY, int nLineWidth, DWORD dwColor, int nMode);
void		ShowColorText		(int nPosX, int nPosY, const char* pszText, const char* pszFont, int nFontSize, BOOL bAlpha);
void		ShowColorRuns		(const std::vector<FEATUREHUB_RUN>* psetRun, const char* pszLine, int nPosX, int nPosY, int nCharIndex);

#endif
