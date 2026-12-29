#ifndef _GAMEMAP_H
#define _GAMEMAP_H

#include "Radar.h"
#include "MapLayer.h"
#include "InteractiveLayer.h"
#include "TerrainLayer.h"
#include "MapLayer.h"

#include "PuzzleBmp.h"
#include "Layer.h"
#include "MapItemManager.h"
#include "Path.h"
#include "MagicEffectManager.h"
#include "TerrainEffectManager.h"
#include "InfoViewManager.h"
#include "3DRoleData.h"
#include "TerrainObjManager.h"
#include "CastleMapObjManager.h"
#include "AStar.h"
#include "SceneEffect.h"
const int _NORMAL_SCALE = 128;
const BOOL _SHOW_MASK = false;
const BOOL _SHOW_TERRAIN = false;
const BOOL _SHOW_ALTITUDE = false;
const BOOL _SHOW_EXIT = false;

const int _MAX_DIRECTION	=8;
const int _DELTA_X[8]={0,-1,-1,-1,0,1,1,1};
const int _DELTA_Y[8]={1,1,0,-1,-1,-1,0,1};

const int _CELL_WIDTH	=64;
const int _CELL_HEIGHT	=32;
const int _BLOCK_SIZE	=18;

enum ENUM_MAPTYPE 
{
	MAPTYPE_NORMAL				= 0x0000,
	MAPTYPE_PKFIELD				= 0x0001,
	MAPTYPE_CHGMAP_DISABLE		= 0x0002,
	MAPTYPE_RECORD_DISABLE		= 0x0004,
	MAPTYPE_PK_DISABLE			= 0x0008,
	MAPTYPE_BOOTH_ENABLE		= 0x0010,
	MAPTYPE_TEAM_DISABLE		= 0x0020,
	MAPTYPE_TELEPORT_DISABLE	= 0x0040,
	MAPTYPE_SYN_MAP				= 0x0080,
	MAPTYPE_PRISON_MAP			= 0x0100,
	MAPTYPE_FLY_DISABLE			= 0x00200,
	MAPTYPE_FAMILY				= 0x00400,	
};

#pragma pack(push, 1)
struct CellLayerInfo
{
	unsigned short	usTerrain;
	unsigned char	ucMask;
	short			sAltitude;
};
#pragma pack(pop)
typedef map<__int64, CellLayerInfo> MAP_CELLLAYER;
typedef vector<CellLayerInfo> VECTOR_INDEXLAYER;

struct  RegionEffectInfo
{
	int	  nIndex;
	DWORD idMap;
	int	  nRegionType;
	int   nX;
	int   nY;
	int	  nW;
	int   nH;
	char  szEffect[2][64];
	int   nDelayTime;
};
typedef vector<RegionEffectInfo*> VECTOR_REGIONEFFECT;

enum REGION_TYPE 
{
	REGION_NONE					= 0,
	REGION_CITY					= 1,
	REGION_WEATHER				= 2,
	REGION_STATUARY				= 3,
	REGION_DESC					= 4,
	REGION_GOBALDESC			= 5,
	REGION_DANCE				= 6,
	REGION_PK_PROTECTED			= 7,
};


#include <deque>
using namespace std;
typedef deque<CMapLayer* >  DEQUE_MAPLAYER;
typedef deque<unsigned short* >  DEQUE_CELL;
typedef deque<RegionInfo*>  DEQUE_REGIONINFO;
struct MapDocTypeInfo
{
	OBJID	idDoc;
	DWORD	dwType;
};
typedef deque<MapDocTypeInfo>  DEQUE_MAPDOCTYPE;
class CTerrainLayer;
class CFloorLayer;
class CSkyLayer;

class CGameMap
{
	friend class CMsgAction;
private:
        DEQUE_MAPLAYER		m_setMapLayer;
        CMySize				m_sizeMap;
        CMySize				m_szieWorld;
        BOOL				m_bCreate;

		CMyPos				m_posOrigin;
        CMyPos				m_posView;
        unsigned short*		m_pCellInfo;
		CMyPos				m_posViewOffset;
		DWORD				m_dwVersion;
		CMyPos				m_posPlayerMap;
		BOOL				m_bPlayerMap[37][37];
		
		BOOL	m_bShowMapObjInfo;
		BOOL	m_bShowCell;	friend class CHero;
		RECT	m_rcPath;
		CAStar*	m_pAStar;

private:
		BOOL GetValidTarget(CMyPos posStart, CMyPos& posTarget);
		static BOOL CheckAStarCell(CMyPos& posFrom, CMyPos& posTo);
		void GetBestTarget(CMyPos& posCell);
		
private:
		void SetCamera(CMyPos posView);

public:
        CGameMap();
        virtual ~CGameMap();
		void Destroy();

public:
		void Reset();
        void Show(BOOL bMapItemInfo = false);
		void ShowCell(BOOL bGride, BOOL bMask, BOOL bArea, BOOL bAltitude);
		void SetShowExpFlag(BOOL bShow);
		void ShowExp();
        void Process(void* pInfo);
		DWORD GetVersion(){return m_dwVersion;}

        void GetMapSize(CMySize& infoSize);
        void SetMapSize(CMySize infoSize);

        void GetWorldSize(CMySize& infoSize);

		void ResetViewPos();
		void SetViewPos(CMyPos posView, BOOL bShiftViewPos = false, BOOL bBgLimit = true);
        void GetViewPos(CMyPos& posShow);

		void GetBgWorldPos	(UINT& uWorldX, UINT& uWorldY);
		void GetBgViewport	(int& nViewportX, int& nViewportY);
		void GetBgSize(CMySize& infoSize);

        int  GetExitIndex(CMyPos posCell);
        BOOL IsPosVisible(CMyPos posCell, int nExtendSize=8);

        BOOL LoadDataMap(char* pszFileName);

        BOOL LoadTextMap(char* pszFileName);

		BOOL Create(DWORD idDoc);
		bool FindPath(CPath& objPath, CMyPos posStart, CMyPos posTarget, DWORD dwTimeOut, CAStar* pAStar);
		void SetPathRect(const RECT* pRect);
		bool TestPath(CMapObj* pMapObj, CMyPos posTarget, DWORD dwTimeOut);

		void Sampling(DEQUE_CELL& setCell, CMyPos& posHighest, CMyPos posStart, CMyPos posEnd, int nHits);
		void DDALine(int x0, int y0, int x1, int y1, vector<POINT>& vctPoint);
		void ProcessTerrainLayer();
		void ProcessPuzzle();

public:
        void DestroyCell();
        void CreateCell();
		unsigned short	AddIndexLayer(const CellLayerInfo& infoLayer);
		BYTE	GetGroundMask(int nPosX, int nPosY);
		void	SetGroundMask(int nPosX, int nPosY, BYTE ucMask);
		short	GetGroundAltitude(int nPosX, int nPosY);
		unsigned short	GetTerrain(int nPosX, int nPosY);
		void	SetBaseMask(int nPosX, int nPosY, BYTE ucMask);
		short	GetBaseAltitude(int nPosX, int nPosY);
		void	AddCellLayer(int nPosX, int nPosY, BYTE ucMask, short sAltitude, unsigned short usTerrain);
		void	DelCellLayer(int nPosX, int nPosY);
		static __int64	CellKey(int nPosX, int nPosY) { return (__int64)(((unsigned __int64)(DWORD)nPosX << 32) | (DWORD)nPosY); }
public:
		void	World2Cell	(int iWorldX,int iWorldY,int& iCellX,int& iCellY);
		void	World2Screen(int iWorldX,int iWorldY,int& iScrX,int& iScrY);
		void	Cell2World	(int iCellX,int iCellY,int& iWorldX,int& iWorldY);
		void	Cell2Screen	(int iCellX,int iCellY,int& iScreenX,int& iScreenY);
		void	Screen2World(int iScrX,int iScrY,int& iWorldX,int& iWorldY);
		void	Screen2Cell	(int iScrX,int iScrY,int& iCellX,int& iCellY);
		void	World2Bg	(int iWorldX, int iWorldY, int& iBgX, int& iBgY);
		void	Bg2World	(int iBgX, int iBgY, int& iWorldX, int& iWorldY);
		void	Mouse2Cell(int nMouseX, int nMouseY, int &nCellX, int &nCellY);
public:
		static int		GetDirection		(int x0,int y0,int x1,int y1);
		static int		GetDistance			(int x0,int y0,int x1,int y1,int size=1);

public:
        unsigned short* GetCell(int iPosX,int iPosY);
        int  GetLayerAmount();
        CMapLayer* GetLayerByIndex(int nIndex);
        void DelLayer(int nIndex);

        void GetMapObjSize(CMySize& infoSize, CMapObj* pObj);

		void ApplyObjShow(CMapObj* pMapObj);
		void AddInteractiveObj(CMapObj* pMapObj);
		void DelInteractiveObj(CMapObj* pMapObj);

        void ClearMapLayer();
        void AddLayer(CMapLayer* pLayer, int nIndex = -1);

        CTerrainLayer* GetTerrainLayer();
        CInteractiveLayer* GetInteractiveLayer();
		CSkyLayer * GetSkyLayer();

private:
		CMapItemManager m_objItemManager;
		CTerrainObjManager m_objTerrainObjManager;
		CCastleMapObjManager m_objCastleMapObjManager;

		CMagicEffectManager	m_objMagicEffectManager;
		CTerrainEffectManager m_objTerrainEffectManager;
public:
		void AddMapItem(OBJID idMapItem, OBJID idItemType, USHORT usFlag, CMyPos posCell);
		void DelMapItem(OBJID idMapItem);
		MapItemInfo* GetFocusMapItem(CMyPos& posCell);
		void  Del3DMapEffect(C3DMapEffect* pEffect);
		OBJID Get3DMapItem(CMyPos posCell);

		C3DMapEffect*  Add3DMapEffect(CMyPos posWorld, char* pszIndex, BOOL bDelself = true, BOOL bAlwaysShow = false);
		void AddMagicEffect(CMagicEffect* pEffect);
		void EndSoulOf(OBJID idSender) {m_objMagicEffectManager.EndSoulOf(idSender);}

		void Add3DMapMagicItem(OBJID idType, OBJID id, CMyPos posCell);
		void LastMapMagicItem(OBJID id);
		void EndMapMagicItem(OBJID id);

		OBJID		m_idMap;
		OBJID		m_idDoc;
		DWORD		m_dwType;
		BOOL		m_bShowMiniMap;
		CRadar		m_objRadar;
		DWORD		m_dwMapARGB;
		char		m_szMapName[64];
		BOOL		m_bSnow;
public:
	void	SetID(OBJID idMap);
	OBJID	GetID();
	void	SetIDDoc(OBJID idMapDoc);
	OBJID	GetIDDoc();
	BOOL	IsHeroEffectMap();
	void	SetType(DWORD dwType);
	MapDocTypeInfo*	GetFirstMapDocType();
	DWORD	GetType();
	const char*	GetMapName(){ return m_szMapName;}
	

	void SetShowMapObjInfoFlag(BOOL bShow){m_bShowMapObjInfo = bShow;}
	BOOL GetShowMapObjInfoFlag(){return m_bShowMapObjInfo;}
	DWORD GetARGB(){return m_dwMapARGB;}
	void SetARGB(DWORD dwARGB);
	void AddTerrainMagicUnit(CTerainEffectUnit* pUnit){m_objTerrainEffectManager.AddUnit(pUnit);}
	BOOL Outof9Block(CMyPos posHero, CMyPos posTarget);
	void ProcessManager();
	
	void MapScaleShowPos(int& nX, int& nY);
	void MapScaleMousePos(int& nX, int& nY);
	void SetShowExp(__int64 i64Exp);
private:
	int		m_nScale;
	int		m_nScaleEx;
	int		m_nRealScreenWidth;
	int		m_nRealScreenHeight;

public:
	void	SetScale(int nScale, BOOL bScaleEx = false);
	int		GetScale();
	BOOL	IsMapTypeFlag400000();

private:
	DWORD	m_dwBeginShowFriendPos;
	CMyPos	m_posFriend;

private:
	BOOL	m_bRegionNameChangeCount;
	char	m_szRegionName[64];
	char	m_szRegionEffect[64];
	char	m_szRegionDes[128];
	int		m_RegionNShowType;
	BOOL	m_bShowRegionDes;
	int		m_RegionDShowType;
	int		m_RegionDPos;
	DWORD	m_dwDesColor;
	DWORD	m_dwNameColor;
	DWORD	m_dwRegionShowTime;
	DWORD	m_dwRegionEffectBegin;
	BOOL	m_bShowRegionEffect;
	BOOL	m_bShowGobalRegionEffect;
	DWORD	m_dwRegionNameChangeBegin;
	BOOL	m_bShowExp;
	__int64	m_i64OldExp;
	DWORD	m_dwTimeExpBegin;
	__int64	m_i64ShowExp;
	DWORD	m_dwExpColor[4];
	int		m_nExpColor;
	IGame3DEffect*	 m_pRegionEffect;
	DEQUE_REGIONINFO m_setRegionData;
	VECTOR_INDEXLAYER m_setIndexLayerInfo;
	MAP_CELLLAYER	m_mapCellLayer;
public:
	void	ProcessRegion(CMyPos posCell);
	void	ShowRegionName();
	BOOL	ShowRegionNameFade();
	BOOL	ShowRegionDesFade(BOOL bTline);
	BOOL	ShowRegionNameRoll();
	BOOL	ShowRegionDesRoll(BOOL bTline);
	BOOL	ShowRegionNameWindow();
	BOOL	ShowRegionDesWindow(BOOL bTline);
	BOOL	TestRegionType(CMyPos posCell, DWORD dwMask);
	BOOL	IsPkRegion();
	BOOL	IsRegionFlag80();
	BOOL	IsRegionFlag80(CMyPos posCell);
	BOOL	IsRegionFlag2000();
	BOOL	IsRegionFlag40();
	BOOL	IsNotFlag200000();
	BOOL	IsNotMapTypeFlag100000();
	BOOL	IsNotRegionFlag400000();
	BOOL	IsRegionFlag1();
	BOOL	IsNotMapTypeFlag40000000();
	BOOL	IsMapTypeFlag8000000();
	BOOL	IsMapTypeFlag10000000();
	BOOL	IsAnyLimitFlag();
	BOOL	IsMapDocChanged();
	BOOL	IsNotRegionFlag100();
	BOOL	IsActionAllowed(int nAction);
public:
	void	AddSceneEffectFlag(DWORD dwFlag);
	void	DelSceneEffectFlag(DWORD dwFlag);
public:
	void	CreateRegionData();
	void	DestroyRegionData();
	void	SelectRegionData();
public:
	void	SetFriendPos(CMyPos posFriend){m_dwBeginShowFriendPos = ::TimeGet(); m_posFriend = posFriend;}
	void	GetFriendPos(CMyPos& posFriend){posFriend = m_posFriend;}
	DWORD	GetFriendBeginShow(){return m_dwBeginShowFriendPos;}

private:
	struct
	{
		DWORD	dwTimeBegin;
		DWORD	dwFrameInterval;
		DWORD	dwFrameAmount;
		DWORD	dwSwing;
		BOOL	bOn;
	}ShakeEffectInfo;

	struct
	{
		int		nOldScale;		
		DWORD	dwTimeBegin;
		DWORD	dwFrameInterval;
		DWORD	dwFrameAmount;
		DWORD	dwSwing;
		BOOL	bOn;
	}ScaleEffectInfo;

	struct
	{
		DWORD	dwOldColor;
		DWORD	dwTimeBegin;
		DWORD	dwChangeDuration;
		DWORD	dwChangeBackDuration;
		DWORD	dwDuration;
		BOOL	bOn;
		BYTE	bRed;
		BYTE	bGreen;
		BYTE	bBlue;
		BYTE	bRedE;
		BYTE	bGreenE;
		BYTE	bBlueE;
	}ColorEffectInfo;

public:
	enum{_SCREEN_EFFECT_NONE = 0, _SCREEN_EFFECT_NORMAL = 1};
	void	BeginShakeEffect(int nEffectType = _SCREEN_EFFECT_NORMAL);
	void	BeginScaleEffect(int nEffectType = _SCREEN_EFFECT_NORMAL);
	void	BeginColorEffect(int nEffectType = _SCREEN_EFFECT_NORMAL);
	void	ProcessShakeEffect();
	void	ProcessScaleEffect();
	void	ProcessColorEffect();
public:
	CInfoViewManager m_InfoViewManager;
private:
	CSceneEffect m_objSceneEffect;
public:

public:
	void AddTerrainNpc(int nType, int nDir, OBJID id, CMyPos posCell);
	void DeleteTerrainNpc(OBJID id);
	int  SetTerrainNpcDir(OBJID id, int nDir);
	int  GetTerrainNpcDir(OBJID id);
	void SetTerrainNpcPos(OBJID id, CMyPos posCell);
	void GetTerrainNpcPos(OBJID id, CMyPos& posCell);
	int  GetTerrainNpcLook(OBJID id);
	OBJID GetFocusTerrainNpc();
	BOOL IsTerrainNpcFocus(OBJID id);
	BOOL AddCastleMapObj(OBJID idType, int nDir, OBJID id, int nPosX, int nPosY, int nKind);
	BOOL AddCastleRole(CRole* pRole, OBJID id, OBJID idType, int nPosX, int nPosY, int nKind);
	BOOL DelCastleMapObj(OBJID id);
	int  SetCastleMapObjDir(OBJID id, int nDir);
	int  GetCastleMapObjDir(OBJID id);
	void SetCastleMapObjPos(OBJID id, int nPosX, int nPosY);
	void GetCastleMapObjPos(OBJID id, CMyPos& posCell);
	BOOL IsCastleMapObjFocus(OBJID id);
	void SetCastleMapObjARGB(OBJID id, DWORD dwARGB);
	void ShowCastleMapObj();
	BOOL CanPlaceCastleMapObj();
	void ClearCastleMapObj();
public:
	char*	GetRegionName(){return m_szRegionName;}

public:
private:
	VECTOR_REGIONEFFECT	m_setRegionEffect;
	DWORD			m_dwTimeRegionEffect;
	int				m_nCurRegionEffectIndex;
	IGame3DEffect*	m_pSnow;
	CMyPos			m_posSnow[4];
	DEQUE_MAPDOCTYPE	m_setMapDocType;
	BOOL			m_bMapShowWeather;
	void			ShowSnow();
	BOOL			m_bBrume;
	IGame3DEffect*	m_pBrume;
	CMyPos			m_posBrume[4];
	void			ShowBrume();
	void			ProcessRegionEffect(CMyPos posCell);
	bool			CreateRegionEffectInfo();
	void			DestroyRegionEffectInfo();
	int 			GetRegionEffectInfo(CMyPos posCell);
	void			ClearRegionEffect();
private:
	BOOL			m_bShowScreenInfo;
private:
	void			ShowScreenInfo();
public:
	void			SwitchScreenInfo(){m_bShowScreenInfo = !m_bShowScreenInfo;}
	void			SetExpColor(int nColor){m_nExpColor = nColor%4;}

	friend struct GameMapProbe;
};
struct GameMapFileInfo
{
	OBJID		idDoc;
	std::string	strFile;
	std::string	strName;
	BOOL		bSnow;
	DWORD		dwColor;
	float		fRoleScale;
	BYTE		bSwitch;
	std::string	strDaySound;
	std::string	strNightSound;
	DWORD		dwDay;
	DWORD		dwNight;
	DWORD		dwNightFall;
	DWORD		dwDawn;
};
GameMapFileInfo* GetGameMapFile(OBJID idDoc);

extern CGameMap g_objGameMap;
extern float g_fBaseScale;

#ifdef _ANALYSIS_ON
extern BOOL g_bShowAnalysisInfo;
#endif

#endif
