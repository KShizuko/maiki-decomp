#include <windows.h>
#include <stdio.h>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <deque>
#include "GameDataSet.h"
#include "MyIni.h"
#include "StrRes.h"
#include "TqPackage.h"
#include "IDataThread.h"

typedef std::map<__int64, std::string>	MAP_RES;

#define GRAPHIC_RELEASE(p) { if(p){ try{ (p)->Release(); } catch(...){} p=NULL; }}

const OBJID ID_NONE = 0;

typedef std::deque<IAni*>	DEQUE_ANI;
typedef std::map<OBJID, IAni*>	MAP_DYNAMICANI;

DWORD			g_dwDeadLine	=	10000;
static CRITICAL_SECTION	csReadThread;
static DEQUE_ANI		dequeDataToLoad;

static HANDLE	hExitEvent	=NULL;
static HANDLE	hReadEvent	=NULL;
static HANDLE	hReadThread	=NULL;

DWORD g_dwEgLoad = 0, g_dwImLoad = 0, g_dwNmLoad = 0;

struct C3DMotionInfo
{
	__int64		id;
	I3DMotion*	p3DMotion;
	DWORD		timeBirth;
	DWORD		dwLife;

	C3DMotionInfo() : id(0), p3DMotion(NULL), timeBirth(0), dwLife(0) {}
	~C3DMotionInfo();
};

struct C3DTextureInfo
{
	OBJID		id;
	I3DTexture*	p3DTexture;
	DWORD		timeBirth;
	DWORD		dwLife;

	C3DTextureInfo() : id(0), p3DTexture(NULL), timeBirth(0), dwLife(0) {}
	~C3DTextureInfo();
};

struct C3DEffectInfo
{
	OBJID		id;
	I3DEffect*	p3DEffect;
	DWORD		timeBirth;
	DWORD		dwLife;

	C3DEffectInfo() : id(0), p3DEffect(NULL), timeBirth(0), dwLife(0) {}
	~C3DEffectInfo();
};

const DWORD _3DOBJ_DEADLINE = 30*1000;

typedef std::map<OBJID, C3DObjInfo* >				MAP_3DOBJEX;
typedef std::map<__int64, C3DMotionInfo* >			MAP_3DMOTIONEX;
typedef std::map<OBJID, C3DTextureInfo* >			MAP_3DTEXTUREEX;
typedef std::map<OBJID, C3DEffectInfo* >			MAP_3DEFFECTEX;

struct RES_CACHE
{
	void*		pRes;
	I3DMotion*	pMotion;
	int			nRef;
};
typedef std::map<std::string, RES_CACHE>	MAP_RESCACHE;

struct TEXTURE_SIZE
{
	DWORD	dwWidth;
	DWORD	dwHeight;
};

enum { DATALOAD_TEXTURE = 0, DATALOAD_EFFECT = 1, DATALOAD_MESH = 2, DATALOAD_MOTION = 3 };
class CDataLoadReq : public IDataThreadObj
{
public:
	CDataLoadReq ( __int64 id, int nLoadMode, int nType )
		: m_id(id)
	{
		m_p3DTexture = NULL; m_p3DEffect = NULL; m_p3DMotion = NULL; m_p3DObj = NULL;
		m_nLoadMode = nLoadMode;
		m_nType = nType;
		m_bReload = false;
	}
	CDataLoadReq ( const char* pszKind, __int64 id, int nLoadMode )
		: m_id(id)
	{
		m_nLoadMode = nLoadMode;
		m_p3DTexture = NULL; m_p3DEffect = NULL; m_p3DMotion = NULL; m_p3DObj = NULL;
		m_nType = DATALOAD_MOTION;
		m_bReload = false;
		m_strKind = pszKind;
	}
	~CDataLoadReq () {}

	virtual __int64	GetID		( void )	{ return m_id; }
	virtual void	Load		( void );
	virtual int		GetLoadMode	( void )	{ return m_nLoadMode; }
	virtual void	Release		( void )	{ delete this; }

public:
	std::string	m_strKind;
	I3DTexture*	m_p3DTexture;
	I3DEffect*	m_p3DEffect;
	I3DMotion*	m_p3DMotion;
	I3DObj*		m_p3DObj;
	int			m_nLoadMode;
	int			m_nType;
	__int64		m_id;
	bool		m_bReload;
};
static_assert(sizeof(RES_CACHE) == 0x0C && sizeof(TEXTURE_SIZE) == 8, "");

class CGameDataSetX;
static CGameDataSetX* s_pGameDataSet = NULL;

void AddReadDeque(IAni* pAni, int nExigence);
void UpPriority(IAni* pAni);
BOOL DataReadThreadInit(void);
void DataReadThreadDestroy(void);

class CGameDataSetX : public IGameDataSet, public IDataIcon
{
public:
	CGameDataSetX();
	~CGameDataSetX();

	virtual void		Init		( BOOL bBin );
	virtual void		InitStrRes	( void )	{ m_objStrRes.Init(); }
	virtual void		Destroy		( void );
	virtual void		Process		( void );
	virtual IAni*		GetDataAni	( const char* pszFileName, const char* pszTitle, int nExigence, DWORD dwLife );
	virtual I3DObj*		Get3DObj	( OBJID id, int nLoadMode, DWORD dwLife );
	virtual I3DTexture*	Get3DTexture( OBJID id, int nLoadMode, DWORD dwLife );
	virtual I3DEffect*	Get3DEffect	( OBJID id, int nLoadMode, DWORD dwLife );
	virtual I3DMotion*	Get3DMotion	( const char* pszKind, __int64 id, int nLoadMode, DWORD dwLife );
	virtual C3DObjInfo*	Get3DObjInfo( OBJID id );
	virtual void*		Slot10		( DWORD dw )	{ return NULL; }
	virtual I3DEffect*	CreateNew3DEffect ( OBJID id );
	virtual const char*	GetSound	( OBJID idSound );
	virtual const char*	GetVersionInfo ( void );
	virtual const char*	GetMotionRes ( const char* pszKind, OBJID id );
	virtual const char*	GetStr		( OBJID idRes )	{ return m_objStrRes.GetStr(idRes); }
	virtual C3DSimpleObjInfo*	Get3DSimpleObjInfo ( OBJID id );
	virtual CMy3DEffectInfo*	GetMy3DEffectInfo ( const char* pszIndex );
	virtual CMy3DEffectInfo*	FindMy3DEffectInfo ( const char* pszIndex );
	virtual void		AddMy3DEffectInfo ( CMy3DEffectInfo* pInfo );
	virtual RolePartInfo*	GetRolePartInfo ( const char* pszKind, OBJID id );
	virtual BOOL		IsHiddenPhy	( const char* pszPhyName );
	virtual void*		QueryInterface ( int nInterface );
	virtual int			GetEmotionAmount ( void );
	virtual const char*	GetEmotionShutCut ( int nIndex );
	virtual void		BuildBin	( void );
	virtual DWORD		GetActionTransTime ( DWORD idAction, DWORD idTrans );
	virtual void		SetImmediateTime ( DWORD dwTime );
	virtual void		SetTextureSize ( const OBJID* pId, int nAmount, DWORD dwWidth, DWORD dwHeight );
	virtual void		SetAniSize ( const char* pszFileName, const char* pszTitle, DWORD dwWidth, DWORD dwHeight );

	virtual IAni*		GetIcon ( int nIndex );

public:
	BOOL	CreateEmotionInfo ( void );
	I3DObj*		CreateNew3DObj ( OBJID id, I3DMotion** ppMotion );
	I3DMotion*	CreateNew3DMotion ( __int64 id, const char* pszKind );
	I3DMotion*	CreateNew3DMotion ( __int64 id, MAP_RES& mapRes );
	I3DMotion*	CreateNew3DMotion ( const char* pszFileName, BOOL bCache );
	I3DTexture*	CreateNew3DTexture ( OBJID id, bool bReload );
	void	ProcessDataAni ( void );
	void	Process3DObjSet ( void );
	void	Process3DMotionSet ( MAP_3DMOTIONEX& mapMotion );
	void	Process3DMotionSet ( void );
	void	Process3DTextureSet ( void );
	void	Process3DEffectSet ( void );
	void	Destroy3DSimpleObjInfo ( void );
	void	DestroyMy3DEffectInfo ( void );
	void	Destroy3DObj ( void );
	void	Destroy3DMotion ( MAP_3DMOTIONEX& mapMotion );
	void	Destroy3DMotion ( void );
	void	Destroy3DTexture ( void );
	void	Destroy3DEffect ( void );
	void	DestroyDataAni ( void );
	BOOL	Create3DSimpleObjInfo ( BOOL bBin );
	BOOL	Create3DSimpleObjInfoTxt ( void );
	BOOL	Create3DSimpleObjInfoBin ( void );
	BOOL	Build3DSimpleObjInfoBin ( void );
	BOOL	IsResDefined ( __int64 id, MAP_RES& mapRes );
	BOOL	CreateMy3DEffectInfo ( BOOL bBin );
	BOOL	CreateMy3DEffectInfoTxt ( void );
	BOOL	CreateMy3DEffectInfoBin ( void );
	BOOL	BuildMy3DEffectInfoBin ( void );
	BOOL	CreateRolePartInfo ( BOOL bBin );
	BOOL	CreateRolePart ( const char* pszMeshIni, BOOL bBin );
	BOOL	CreateRolePartTxt ( const char* pszMeshIni );
	BOOL	CreateRolePartBin ( const char* pszMeshIni );
	void	BuildRolePartInfoBin ( void );
	BOOL	BuildRolePartBin ( const char* pszMeshIni );
	void	BuildMotionResBin ( const char* pszMotionIni );
	typedef std::map<OBJID, RolePartInfo>	MAP_ROLEPART;
	RolePartInfo*	FindRolePart ( MAP_ROLEPART& mapPart, OBJID id );
	struct PartKind;
	PartKind*	FindPartKind ( const char* pszKind );
	BOOL	CreateMotionRes ( const char* pszMotionIni, BOOL bBin );
	BOOL	CreateActionTransInfo ( void );
	BOOL	CreateMaterialInfo ( void );
	D3DMATERIAL8*	GetMaterial ( const char* pszName );
	void	Color2Value ( DWORD dwColor, D3DCOLORVALUE* pValue );
	void	OpenPackages ( void );
	void	InitSystemPolicy ( void );
	void	LoadRes ( const char* pszResFile, MAP_RES& mapRes, BOOL bBin );
	void	LoadResTxt ( const char* pszResFile, MAP_RES& mapRes );
	void	LoadResBin ( const char* pszResFile, MAP_RES& mapRes );
	void	BuildResBin ( const char* pszResFile, MAP_RES& mapRes );
	static RES_CACHE*	FindCache ( MAP_RESCACHE& mapCache, void* pRes, MAP_RESCACHE::iterator& iter );
	bool	ReleaseMotion ( I3DMotion* pMotion );
	bool	ReleaseMesh ( I3DObj* pObj );
	bool	ReleaseEffect ( I3DEffect* pEffect );
	bool	ReleaseTexture ( I3DTexture* pTexture );
	void	CheckImmediate ( void );
	void	CreateImmediateInfo ( void );
	void	DestroyImmediateInfo ( void );
	bool	IsImmediateRes ( const char* pszKind, __int64 id );

	std::map<OBJID, C3DSimpleObjInfo*>	m_map3DSimpleObjInfo;
	char*						m_p3DSimpleObjBin;
	std::map<std::string, CMy3DEffectInfo*>	m_mapMy3DEffectInfo;
	char*						m_pMy3DEffectBin;
	std::map<std::string, D3DMATERIAL8>	m_mapMaterial;
	struct PartKind
	{
		std::string	strMeshIni;
		std::string	strMotionIni;
	};
	std::map<std::string, PartKind>	m_mapPartKind;
	std::map<std::string, MAP_ROLEPART>	m_mapRolePart;
	std::map<std::string, MAP_RES>	m_mapMotionRes;
	std::vector<std::string>	m_setEmotion;
	std::set<std::string>		m_setDumy;
	std::map<DWORD, std::map<DWORD, DWORD> >	m_mapActionTrans;
	MAP_3DOBJEX					m_set3DObj;
	std::map<std::string, MAP_3DMOTIONEX>	m_set3DMotion;
	MAP_3DTEXTUREEX				m_set3DTexture;
	MAP_3DEFFECTEX				m_set3DEffect;
	MAP_DYNAMICANI				m_mapDataAni;
	DWORD						m_timerCheck;
	MAP_RES						m_mapResMesh;
	MAP_RES						m_mapResTexture;
	MAP_RES						m_mapResEffectObj;
	MAP_RES						m_mapSound;
	CStrRes						m_objStrRes;
	DWORD						m_dw3DMotionLife;
	DWORD						m_dw3DTextureLife;
	DWORD						m_dw3DEffectLife;
	DWORD						m_dwPuzzleLife;
	DWORD						m_dwPuzzlePreloadSize;
	DWORD						m_dwReadThreadPriority;
	MAP_RESCACHE				m_mapTextureCache;
	MAP_RESCACHE				m_mapMeshCache;
	MAP_RESCACHE				m_mapMotionCache;
	MAP_RESCACHE				m_mapEffectCache;
	std::map<OBJID, TEXTURE_SIZE>		m_mapTextureSize;
	std::map<std::string, TEXTURE_SIZE>	m_mapAniSize;
	IDataThread*				m_pDataThread;
	std::vector<CDataLoadReq*>	m_setLoadReq;
	DWORD						m_dwImmediateTime;
	bool						m_bImmediate;
	std::map<std::string, std::map<__int64, int>* >	m_mapImmediate;
};

void AddReadDeque(IAni* pAni, int nExigence)
{
	if (!pAni)
		return;

	::EnterCriticalSection(&csReadThread);
		if(nExigence == EXIGENCE_NORMAL)
			dequeDataToLoad.push_back(pAni);
		else
			dequeDataToLoad.push_front(pAni);

	::LeaveCriticalSection(&csReadThread);

	::SetEvent(hReadEvent);
}

void UpPriority(IAni* pAni)
{
	if (!pAni)
		return;

	::EnterCriticalSection(&csReadThread);
		if (pAni->GetStatus() == ANISTATUS_INIT)
		{
			int nAmount = dequeDataToLoad.size();
			for (int i=nAmount-1; i>0; i--)
			{
				IAni* pTheAni = dequeDataToLoad[i];
				if (pTheAni == pAni)
				{
					dequeDataToLoad.erase(dequeDataToLoad.begin()+i);
					dequeDataToLoad.push_front(pAni);
					break;
				}
			}
		}
	::LeaveCriticalSection(&csReadThread);
}

DWORD WINAPI DataReadThread(LPVOID lpThreadParameter)
{
	HANDLE		eventHandles[2];
	eventHandles[0]	=hReadEvent;
	eventHandles[1] =hExitEvent;

	while (WaitForMultipleObjects(2, eventHandles, FALSE, INFINITE)==WAIT_OBJECT_0)
	{
		while(!dequeDataToLoad.empty())
		{
			IAni* pAni = NULL;
			try {
				::EnterCriticalSection(&csReadThread);

					pAni = dequeDataToLoad.front();
					dequeDataToLoad.pop_front();

					pAni->SetStatus(ANISTATUS_LOADING);

				pAni->Load();
				::LeaveCriticalSection(&csReadThread);
			}
			catch(...)
			{
				::LogMsg("catch error in data load thread.");
			}
		}
	}

	return 0;
}

IGameDataSet* GameDataSetQuery ( void )
{
	if (!s_pGameDataSet)
		s_pGameDataSet = new (std::nothrow) CGameDataSetX;
	return s_pGameDataSet;
}

void GameDataSetDestroy ( void )
{
	if (s_pGameDataSet)
	{
		try { delete s_pGameDataSet; } catch(...) {}
		s_pGameDataSet = NULL;
	}
}

BOOL DataReadThreadInit(void)
{
	hReadEvent =CreateEvent	 (NULL,
							  FALSE,
							  FALSE,
							  NULL);

	if (!hReadEvent)
		return false;

	hExitEvent =CreateEvent  (NULL,
							  FALSE,
							  FALSE,
							  NULL);
	if (!hExitEvent)
		return false;

	dequeDataToLoad.clear();

	DWORD dwIdThread;
	hReadThread		=CreateThread(NULL,
								  0,
								  DataReadThread,
								  NULL,
								  0,
								  &dwIdThread);
	if(!hReadThread)
		return false;

	SetThreadPriority(hReadThread, s_pGameDataSet->m_dwReadThreadPriority);

	return true;
}

void DataReadThreadDestroy(void)
{
	while (true)
	{
		if (dequeDataToLoad.size() <= 0)
			break;

		Sleep(50);
	}

	if(hReadThread)
	{
		SetEvent(hExitEvent);

		Sleep(100);
		CloseHandle(hReadThread);
		hReadThread	=NULL;
	}

	if(hReadEvent)
	{
		CloseHandle(hReadEvent);
		hReadEvent	=NULL;
	}

	if(hExitEvent)
	{
		CloseHandle(hExitEvent);
		hExitEvent	=NULL;
	}
}

CGameDataSetX::CGameDataSetX()
{
}

CGameDataSetX::~CGameDataSetX()
{
	this->Destroy();
	::DeleteCriticalSection(&csReadThread);
}

void CGameDataSetX::Init ( BOOL bBin )
{
	DWORD m_dw3DMotionLife			=	30*1000;
	DWORD m_dw3DTextureLife			=	30*1000;
	DWORD m_dw3DEffectLife			=	30*1000;
	DWORD m_dwPuzzleLife			=	30*1000;
	DWORD m_dwPuzzlePreloadSize		=	1;
	DWORD m_dwReadThreadPriority	=	THREAD_PRIORITY_NORMAL;

	this->OpenPackages();
	this->InitSystemPolicy();

	this->LoadRes("ini/3dobj.ini", m_mapResMesh, bBin);
	this->LoadRes("ini/3dtexture.ini", m_mapResTexture, bBin);
	this->LoadRes("ini/3deffectobj.ini", m_mapResEffectObj, bBin);
	this->LoadRes("ini/sound.ini", m_mapSound, bBin);

	this->Create3DSimpleObjInfo(bBin);
	this->CreateMy3DEffectInfo(bBin);
	this->CreateMaterialInfo();
	this->CreateEmotionInfo();
	this->CreateRolePartInfo(bBin);
	this->CreateActionTransInfo();
	this->CreateImmediateInfo();

	::InitializeCriticalSection(&csReadThread);
	if (!::DataReadThreadInit())
		::ErrorMsg("动态数据读入线程初始化错误！");

	m_timerCheck = ::TimeGet();
	g_dwDeadLine	= 10000;

	m_pDataThread = ::DataThreadCreateNew();
	m_pDataThread->SetPriority(THREAD_PRIORITY_NORMAL);
	m_dwImmediateTime = (DWORD)-1;
	m_bImmediate = true;
}

void CGameDataSetX::BuildBin ( void )
{
	fclose(fopen("debug.log", "w"));

	this->OpenPackages();

	this->BuildResBin("ini/3dobj.ini", m_mapResMesh);
	this->BuildResBin("ini/3dtexture.ini", m_mapResTexture);
	this->BuildResBin("ini/3deffectobj.ini", m_mapResEffectObj);
	this->BuildResBin("ini/sound.ini", m_mapSound);

	this->Build3DSimpleObjInfoBin();
	this->BuildMy3DEffectInfoBin();
	this->BuildRolePartInfoBin();
}

void CGameDataSetX::OpenPackages ( void )
{
	FILE* fp = fopen("ini/package.ini", "r");
	if (!fp)
	{
		::ErrorMsg("open file ini/package.ini failed.");
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		::TqPackagesOpen(szLine);
	}
	fclose(fp);
}

void CGameDataSetX::InitSystemPolicy(void)
{
	MEMORYSTATUS stat;
	::GlobalMemoryStatus(&stat);
	char szTitle[64];
	if(stat.dwTotalPhys >= 400*1000*1000)
		strcpy(szTitle, "MEM512");
	else if(stat.dwTotalPhys >= 192*1000*1000)
		strcpy(szTitle, "MEM256");
	else
		strcpy(szTitle, "MEM128");

	const char szCommon[] = "ini/common.ini";
	char szSubtitle[128];
	int nData;
	strcpy(szSubtitle, "3DMotionLife");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
		m_dw3DMotionLife = nData;

	strcpy(szSubtitle, "3DTextureLife");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
		m_dw3DTextureLife = nData;

	strcpy(szSubtitle, "3DEffectLife");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
		m_dw3DEffectLife = nData;

	strcpy(szSubtitle, "PuzzleLife");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
		m_dwPuzzleLife = nData;

	strcpy(szSubtitle, "PuzzlePreloadSize");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
		m_dwPuzzlePreloadSize = nData;

	strcpy(szSubtitle, "ReadThreadPriority");
	if(::IniDataGet(szCommon, szTitle, szSubtitle, nData))
	{
		switch(nData)
		{
		case -1:
			m_dwReadThreadPriority = THREAD_PRIORITY_BELOW_NORMAL;
			break;
		case 0:
			m_dwReadThreadPriority = THREAD_PRIORITY_NORMAL;
			break;
		case 1:
			m_dwReadThreadPriority = THREAD_PRIORITY_ABOVE_NORMAL;
			break;
		default:
			m_dwReadThreadPriority = THREAD_PRIORITY_NORMAL;
			break;
		}
	}
}

void CGameDataSetX::LoadRes(const char* pszResFile, MAP_RES& mapRes, BOOL bBin)
{
	if (!pszResFile)
		return;
	if (bBin)
		this->LoadResBin(pszResFile, mapRes);
	else
		this->LoadResTxt(pszResFile, mapRes);
}

void CGameDataSetX::Destroy ( void )
{
	::DataReadThreadDestroy();

	this->DestroyDataAni();
	this->Destroy3DMotion();
	this->Destroy3DObj();
	this->Destroy3DTexture();
	this->Destroy3DEffect();
	this->Destroy3DSimpleObjInfo();
	this->DestroyMy3DEffectInfo();

	std::vector<CDataLoadReq*>::iterator iter = m_setLoadReq.begin();
	while (iter != m_setLoadReq.end())
	{
		delete *iter;
	}
	m_setLoadReq.clear();

	if (m_pDataThread)
	{
		try { m_pDataThread->Release(); } catch(...) {}
		m_pDataThread = NULL;
	}

	::TqPackagesClose(NULL);

	this->DestroyImmediateInfo();

	CMyBitmap::Quit3D();
}

void CGameDataSetX::LoadResTxt(const char* pszResFile, MAP_RES& mapRes)
{
	if (!pszResFile)
		return;

	FILE* fp = fopen(pszResFile, "r");
	if (!fp)
		return;

	mapRes.clear();
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		__int64 id = 0;
		char szFile[256]	= "";

		if (2 == sscanf(szLine, "%I64u=%s", &id, szFile))
			mapRes[id] = szFile;
	}

	fclose(fp);
}

struct ResBinRecord
{
	__int64	id;
	BYTE				ucLen;
};

void CGameDataSetX::BuildResBin(const char* pszResFile, MAP_RES& mapRes)
{
	if (!pszResFile)
		return;

	FILE* fp = fopen(pszResFile, "r");
	if (!fp)
	{
		::LogMsg("open file %s failed.", pszResFile);
		return;
	}

	char szBin[256] = "";
	strcpy(szBin, pszResFile);
	int nExt = strstr(szBin, ".") - szBin + 1;
	strncpy(szBin + nExt, "bin", 3);
	szBin[nExt + 3] = '\0';

	FILE* fpBin = fopen(szBin, "wb");
	if (!fpBin)
	{
		::LogMsg("open file %s failed.", szBin);
		fclose(fp);
		return;
	}

	char szHeader[32] = "TqDigitalRes";
	fwrite(szHeader, 32, 1, fpBin);
	DWORD dwVersion = 0x10000;
	fwrite(&dwVersion, 4, 1, fpBin);

	mapRes.clear();
	int nAmount = 0;
	_putw(0, fpBin);
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		ResBinRecord rec;
		memset(&rec, 0, sizeof(rec));
		char szFile[256]	= "";

		if (2 == sscanf(szLine, "%I64u=%s", &rec.id, szFile))
		{
			if (!::TqFCheck(szFile, FILETYPE_ANY))
				::LogMsg("%s is missing: %I64u=%s, %s.", szFile, rec.id, szFile, pszResFile);

			rec.ucLen = (BYTE) strlen(szFile);
			fwrite(&rec, sizeof(rec), 1, fpBin);
			fwrite(szFile, rec.ucLen, 1, fpBin);
			mapRes[rec.id] = szFile;
			nAmount++;
		}
	}

	fseek(fpBin, 36, SEEK_SET);
	_putw(nAmount, fpBin);
	fclose(fpBin);
	fclose(fp);
}

static bool ProcessLoadedReq ( CGameDataSetX* pSet, CDataLoadReq* pReq );

void CGameDataSetX::Process ( void )
{
	this->CheckImmediate();

	if (m_pDataThread->IsIdle())
	{
		for (std::vector<CDataLoadReq*>::iterator iter = m_setLoadReq.begin(); iter != m_setLoadReq.end(); iter++)
		{
			CDataLoadReq* pReq = (CDataLoadReq*)m_pDataThread->AddRequest(*iter);
			if (pReq && ProcessLoadedReq(this, pReq))
				SAFE_DELETE(pReq);
		}
		m_setLoadReq.clear();
	}

	if (m_pDataThread->Process())
	{
		CDataLoadReq* pReq = NULL;
		while ((pReq = (CDataLoadReq*)m_pDataThread->GetLoaded()) != NULL)
		{
			if (ProcessLoadedReq(this, pReq))
				SAFE_DELETE(pReq);
		}
	}

	static DWORD s_timeProcess = ::TimeGet();
	if (m_pDataThread->IsIdle() && ::TimeGet() - s_timeProcess > 30*1000)
	{
		s_timeProcess = ::TimeGet();
		::EnterCriticalSection(&csReadThread);
		this->ProcessDataAni();
		this->Process3DMotionSet();
		this->Process3DObjSet();
		this->Process3DTextureSet();
		this->Process3DEffectSet();
		::LeaveCriticalSection(&csReadThread);
	}
}

static bool ProcessLoadedReq ( CGameDataSetX* pSet, CDataLoadReq* pReq )
{
	switch (pReq->m_nType)
	{
	case DATALOAD_TEXTURE:
		if (pReq->m_bReload)
			return true;
		{
			MAP_3DTEXTUREEX::iterator iter = pSet->m_set3DTexture.find((OBJID)pReq->GetID());
			if (iter == pSet->m_set3DTexture.end())
				pSet->ReleaseTexture(pReq->m_p3DTexture);
			else
			{
				C3DTextureInfo* pInfo = iter->second;
				if (pInfo)
				{
					pInfo->timeBirth = ::TimeGet();
					if (pInfo->p3DTexture)
						pSet->ReleaseTexture(pReq->m_p3DTexture);
					else
						pInfo->p3DTexture = pReq->m_p3DTexture;
				}
			}
		}
		return true;
	case DATALOAD_EFFECT:
		{
			MAP_3DEFFECTEX::iterator iter = pSet->m_set3DEffect.find((OBJID)pReq->GetID());
			if (iter == pSet->m_set3DEffect.end())
				pSet->ReleaseEffect(pReq->m_p3DEffect);
			else
			{
				C3DEffectInfo* pInfo = iter->second;
				if (pInfo)
				{
					pInfo->timeBirth = ::TimeGet();
					if (pInfo->p3DEffect)
						pSet->ReleaseEffect(pReq->m_p3DEffect);
					else
						pInfo->p3DEffect = pReq->m_p3DEffect;
				}
			}
		}
		return true;
	case DATALOAD_MESH:
		{
			MAP_3DOBJEX::iterator iter = pSet->m_set3DObj.find((OBJID)pReq->GetID());
			if (iter == pSet->m_set3DObj.end())
			{
				if (pSet->ReleaseMesh(pReq->m_p3DObj) && pReq->m_p3DMotion)
					pReq->m_p3DMotion->Release();
			}
			else
			{
				C3DObjInfo* pInfo = iter->second;
				if (pInfo)
				{
					pInfo->timeBirth = ::TimeGet();
					if (pInfo->p3DObj)
					{
						if (pSet->ReleaseMesh(pReq->m_p3DObj) && pReq->m_p3DMotion)
							pReq->m_p3DMotion->Release();
					}
					else
					{
						pInfo->p3DObj			= pReq->m_p3DObj;
						pInfo->pDefaultMotion	= pReq->m_p3DMotion;
					}
				}
			}
		}
		return true;
	case DATALOAD_MOTION:
		{
			MAP_3DMOTIONEX& mapMotion = pSet->m_set3DMotion[pReq->m_strKind];
			pReq->GetID();
			MAP_3DMOTIONEX::iterator iter = mapMotion.find(pReq->GetID());
			if (iter == mapMotion.end())
				pSet->ReleaseMotion(pReq->m_p3DMotion);
			else
			{
				C3DMotionInfo* pInfo = iter->second;
				if (!pInfo)
				{
					if (pReq->m_p3DMotion)
						pReq->m_p3DMotion->Release();
				}
				else
				{
					pInfo->timeBirth = ::TimeGet();
					if (pInfo->p3DMotion)
						pSet->ReleaseMotion(pReq->m_p3DMotion);
					else
						pInfo->p3DMotion = pReq->m_p3DMotion;
				}
			}
		}
		return true;
	default:
		return false;
	}
}

void CGameDataSetX::ProcessDataAni ()
{
	MAP_DYNAMICANI::iterator iter = m_mapDataAni.begin();
	while(iter != m_mapDataAni.end())
	{
		IAni* pAni = iter->second;
		if(pAni && ::TimeGet() - pAni->GetTimeBorn() >= pAni->GetLife() &&
			ANISTATUS_LOADED == pAni->GetStatus())
		{
			GRAPHIC_RELEASE(pAni);
			MAP_DYNAMICANI::iterator iterCopy = iter;
			iterCopy ++;
			m_mapDataAni.erase(iter);
			iter = iterCopy;
		}
		else
		{
			iter ++;
		}
	}
}

void CGameDataSetX::Destroy3DSimpleObjInfo()
{
	if (m_p3DSimpleObjBin)
	{
		::operator delete(m_p3DSimpleObjBin);
		m_p3DSimpleObjBin = NULL;
		m_map3DSimpleObjInfo.clear();
		return;
	}

	std::map<OBJID, C3DSimpleObjInfo*>::iterator iter = m_map3DSimpleObjInfo.begin();
	while(iter != m_map3DSimpleObjInfo.end())
	{
		if(iter->second)
		{
			delete iter->second;
			iter->second = NULL;
		}
		iter ++;
	}
	m_map3DSimpleObjInfo.clear();
}

void CGameDataSetX::DestroyMy3DEffectInfo()
{
	if (m_pMy3DEffectBin)
	{
		::operator delete(m_pMy3DEffectBin);
		m_pMy3DEffectBin = NULL;
		m_mapMy3DEffectInfo.clear();
		return;
	}

	std::map<std::string, CMy3DEffectInfo*>::iterator iter = m_mapMy3DEffectInfo.begin();
	while(iter != m_mapMy3DEffectInfo.end())
	{
		if(iter->second)
		{
			delete iter->second;
			iter->second = NULL;
		}
		iter ++;
	}
	m_mapMy3DEffectInfo.clear();
}

void CGameDataSetX::Destroy3DObj()
{
	MAP_3DOBJEX::iterator iter = m_set3DObj.begin();
	while(iter != m_set3DObj.end())
	{
		if(iter->second)
		{
			SAFE_DELETE(iter->second);
		}
		iter ++;
	}
	m_set3DObj.clear();
}

void CGameDataSetX::Destroy3DMotion(MAP_3DMOTIONEX& mapMotion)
{
	MAP_3DMOTIONEX::iterator iter = mapMotion.begin();
	while(iter != mapMotion.end())
	{
		if(iter->second)
		{
			SAFE_DELETE(iter->second);
		}
		iter ++;
	}
	mapMotion.clear();
}

void CGameDataSetX::Destroy3DMotion()
{
	std::map<std::string, MAP_3DMOTIONEX>::iterator iter = m_set3DMotion.begin();
	while(iter != m_set3DMotion.end())
	{
		this->Destroy3DMotion(iter->second);
		iter ++;
	}
}

void CGameDataSetX::Destroy3DTexture()
{
	MAP_3DTEXTUREEX::iterator iter = m_set3DTexture.begin();
	while(iter != m_set3DTexture.end())
	{
		if(iter->second)
		{
			SAFE_DELETE(iter->second);
		}
		iter ++;
	}
	m_set3DTexture.clear();
}
void CGameDataSetX::Destroy3DEffect()
{
	MAP_3DEFFECTEX::iterator iter = m_set3DEffect.begin();
	while(iter != m_set3DEffect.end())
	{
		if(iter->second)
		{
			SAFE_DELETE(iter->second);
		}
		iter ++;
	}
	m_set3DEffect.clear();
	int nAmount = m_set3DEffect.size();
}

void CGameDataSetX::DestroyDataAni()
{
	MAP_DYNAMICANI::iterator iter = m_mapDataAni.begin();
	while(iter != m_mapDataAni.end())
	{
		if(iter->second)
			GRAPHIC_RELEASE(iter->second);
		iter ++;
	}
	m_mapDataAni.clear();
}

I3DObj* CGameDataSetX::Get3DObj	( OBJID id, int nLoadMode, DWORD dwLife )
{
	if (m_bImmediate)
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	MAP_3DOBJEX::iterator iterF = m_set3DObj.find(id);
	if(iterF != m_set3DObj.end())
	{
		C3DObjInfo* pInfo = iterF->second;
		if(pInfo)
		{
			pInfo->timeBirth = ::TimeGet();
			if (!pInfo->p3DObj && nLoadMode == DATATHREAD_LOADMODE_ATONCE)
				return NULL;
			pInfo->dwLife = dwLife;
			return pInfo->p3DObj;
		}
	}

	if (this->IsImmediateRes("mesh", id))
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	C3DObjInfo* pInfo = new (std::nothrow) C3DObjInfo;
	if (!pInfo)
		return NULL;
	memset(pInfo, 0, sizeof(C3DObjInfo));
	pInfo->id			= id;
	pInfo->p3DObj		= NULL;
	pInfo->timeBirth	= ::TimeGet();
	if (pInfo->dwLife < dwLife)
		pInfo->dwLife	= dwLife;
	m_set3DObj[id] = pInfo;

	CDataLoadReq* pReq = new (std::nothrow) CDataLoadReq(id, nLoadMode, DATALOAD_MESH);
	if (!pReq)
		return NULL;
	if (nLoadMode == DATATHREAD_LOADMODE_ATONCE)
	{
		CDataLoadReq* pDone = (CDataLoadReq*)m_pDataThread->AddRequest(pReq);
		if (pDone)
		{
			pInfo->p3DObj			= pReq->m_p3DObj;
			pInfo->pDefaultMotion	= pReq->m_p3DMotion;
			delete pDone;
		}
	}
	else
		m_setLoadReq.push_back(pReq);
	return pInfo->p3DObj;
}

I3DObj* CGameDataSetX::CreateNew3DObj ( OBJID id, I3DMotion** ppMotion )
{
	if (id == ID_NONE)
		return NULL;

	MAP_RES::iterator iter = m_mapResMesh.find(id);
	if (iter == m_mapResMesh.end())
	{
		::LogMsg("Mesh [%u] not found!", id);
		return NULL;
	}

	const char* pszFileName = iter->second.c_str();
	MYASSERT (pszFileName);

	MAP_RESCACHE::iterator iterCache = m_mapMeshCache.find(pszFileName);
	if (iterCache != m_mapMeshCache.end())
	{
		iterCache->second.nRef ++;
		I3DObj* pCacheObj = (I3DObj*)iterCache->second.pRes;
		if (pCacheObj && ppMotion)
		{
			*ppMotion = iterCache->second.pMotion;
			pCacheObj->SetMotion(iterCache->second.pMotion);
		}
		return pCacheObj;
	}

	I3DObj* p3DObj = ::MeshCreate((char*)pszFileName);
	if (!p3DObj)
	{
		::LogMsg("create Mesh [%s] failed.", pszFileName);
		return NULL;
	}
	I3DMotion* p3DMotion = this->CreateNew3DMotion(pszFileName, FALSE);
	if (!p3DMotion)
	{
		::ErrorMsg("C3 default motion [%s] create error.", pszFileName);
		GRAPHIC_RELEASE(p3DObj);
		return NULL;
	}
	RES_CACHE cache;
	cache.pRes = p3DObj;
	cache.pMotion = p3DMotion;
	cache.nRef = 1;
	m_mapMeshCache[pszFileName] = cache;
	if (ppMotion)
		*ppMotion = p3DMotion;

	p3DObj->SetMotion(p3DMotion);

	DWORD dwPhyAmount = p3DObj->GetPhyAmount();
	for (DWORD i = 0; i < dwPhyAmount; i++)
	{
		if (this->IsHiddenPhy(p3DObj->GetPhyName(i)))
			p3DObj->SetPhyHidden(i, true);
	}
	return p3DObj;
}

C3DObjInfo* CGameDataSetX::Get3DObjInfo (OBJID id)
{
	MYASSERT (id != ID_NONE);

	MAP_3DOBJEX::iterator iter = m_set3DObj.find(id);
	if(iter != m_set3DObj.end())
	{
		C3DObjInfo* pInfo = iter->second;
		if(pInfo)
		{
			pInfo->timeBirth = ::TimeGet();
			return pInfo;
		}
	}

	return NULL;
}

I3DMotion* CGameDataSetX::CreateNew3DMotion ( __int64 id, const char* pszKind )
{
	if (id == 0)
		return NULL;
	if (!pszKind)
		return NULL;

	std::map<std::string, PartKind>::iterator iterKind = m_mapPartKind.find(pszKind);
	if (iterKind == m_mapPartKind.end())
		return NULL;
	std::map<std::string, MAP_RES>::iterator iterRes = m_mapMotionRes.find(iterKind->second.strMotionIni);
	if (iterRes == m_mapMotionRes.end())
		return NULL;
	if (iterRes->second.find(id) == iterRes->second.end())
		return NULL;

	return this->CreateNew3DMotion(id, iterRes->second);
}

I3DMotion* CGameDataSetX::Get3DMotion ( const char* pszKind, __int64 id, int nLoadMode, DWORD dwLife )
{
	if (m_bImmediate)
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	if (id == 0 || !pszKind)
		return NULL;

	std::string strKind = pszKind;
	MAP_3DMOTIONEX& mapMotion = m_set3DMotion[strKind];
	MAP_3DMOTIONEX::iterator iter = mapMotion.find(id);
	if(mapMotion.end() != iter)
	{
		C3DMotionInfo* pInfo = iter->second;
		if(pInfo)
		{
			pInfo->timeBirth = ::TimeGet();
			if (!pInfo->p3DMotion && nLoadMode == DATATHREAD_LOADMODE_ATONCE)
				return NULL;
			if (dwLife > pInfo->dwLife)
				pInfo->dwLife = dwLife;
			return pInfo->p3DMotion;
		}
	}

	if (this->IsImmediateRes(pszKind, id))
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	C3DMotionInfo* pInfo = new (std::nothrow) C3DMotionInfo;
	if (!pInfo)
		return NULL;
	pInfo->id			= id;
	pInfo->p3DMotion	= NULL;
	pInfo->timeBirth	= ::TimeGet();
	if (pInfo->dwLife < dwLife)
		pInfo->dwLife	= dwLife;
	mapMotion[id] = pInfo;

	CDataLoadReq* pReq = new (std::nothrow) CDataLoadReq(pszKind, id, nLoadMode);
	if (!pReq)
		return NULL;
	if (nLoadMode != DATATHREAD_LOADMODE_ATONCE)
	{
		m_setLoadReq.push_back(pReq);
		return pInfo->p3DMotion;
	}
	CDataLoadReq* pDone = (CDataLoadReq*)m_pDataThread->AddRequest(pReq);
	if (pDone)
	{
		pInfo->p3DMotion = pReq->m_p3DMotion;
		delete pDone;
	}
	return pInfo->p3DMotion;
}

I3DTexture* CGameDataSetX::Get3DTexture( OBJID id, int nLoadMode, DWORD dwLife )
{
	if (m_bImmediate)
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	MAP_3DTEXTUREEX::iterator iter = m_set3DTexture.find(id);
	if(iter != m_set3DTexture.end())
	{
		C3DTextureInfo* pObj = iter->second;
		if(pObj)
		{
			pObj->timeBirth = ::TimeGet();
			if (pObj->p3DTexture || nLoadMode != DATATHREAD_LOADMODE_ATONCE)
				pObj->dwLife = dwLife;
			return pObj->p3DTexture;
		}
	}

	if (this->IsImmediateRes("texture", id))
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	C3DTextureInfo* pInfo = new (std::nothrow) C3DTextureInfo;
	if (!pInfo)
		return NULL;
	pInfo->p3DTexture	= NULL;
	pInfo->id			= id;
	pInfo->timeBirth	= ::TimeGet();
	if (pInfo->dwLife < dwLife)
		pInfo->dwLife	= dwLife;
	m_set3DTexture[id] = pInfo;

	CDataLoadReq* pReq = new (std::nothrow) CDataLoadReq(id, nLoadMode, DATALOAD_TEXTURE);
	if (!pReq)
		return NULL;
	if (nLoadMode == DATATHREAD_LOADMODE_ATONCE)
	{
		CDataLoadReq* pDone = (CDataLoadReq*)m_pDataThread->AddRequest(pReq);
		if (pDone)
		{
			pInfo->p3DTexture = pReq->m_p3DTexture;
			delete pDone;
		}
	}
	else
		m_setLoadReq.push_back(pReq);
	return pInfo->p3DTexture;
}

I3DEffect* CGameDataSetX::Get3DEffect( OBJID id, int nLoadMode, DWORD dwLife )
{
	if (m_bImmediate)
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	MAP_3DEFFECTEX::iterator iter = m_set3DEffect.find(id);
	if(iter != m_set3DEffect.end())
	{
		C3DEffectInfo* pObj = iter->second;
		if(pObj)
		{
			pObj->timeBirth = ::TimeGet();
			if (pObj->p3DEffect || nLoadMode != DATATHREAD_LOADMODE_ATONCE)
				pObj->dwLife = dwLife;
			return pObj->p3DEffect;
		}
	}

	if (this->IsImmediateRes("effect", id))
		nLoadMode = DATATHREAD_LOADMODE_ATONCE;

	C3DEffectInfo* pInfo = new (std::nothrow) C3DEffectInfo;
	if (!pInfo)
		return NULL;
	pInfo->p3DEffect	= NULL;
	pInfo->id			= id;
	pInfo->timeBirth	= ::TimeGet();
	if (pInfo->dwLife < dwLife)
		pInfo->dwLife	= dwLife;
	m_set3DEffect[id] = pInfo;

	CDataLoadReq* pReq = new (std::nothrow) CDataLoadReq(id, nLoadMode, DATALOAD_EFFECT);
	if (!pReq)
		return NULL;
	if (nLoadMode == DATATHREAD_LOADMODE_ATONCE)
	{
		CDataLoadReq* pDone = (CDataLoadReq*)m_pDataThread->AddRequest(pReq);
		if (pDone)
		{
			pInfo->p3DEffect = pReq->m_p3DEffect;
			delete pDone;
		}
	}
	else
		m_setLoadReq.push_back(pReq);
	return pInfo->p3DEffect;
}

I3DMotion* CGameDataSetX::CreateNew3DMotion ( __int64 id, MAP_RES& mapRes )
{
	if (id == 0)
		return NULL;
	MAP_RES::iterator iter = mapRes.find(id);
	if (iter == mapRes.end())
		return NULL;
	return this->CreateNew3DMotion(iter->second.c_str(), TRUE);
}

I3DMotion* CGameDataSetX::CreateNew3DMotion(const char* pszFileName, BOOL bCache)
{
	if (!pszFileName)
		return NULL;

	I3DMotion* pObj = NULL;
	if (!bCache)
		pObj = ::MotionCreate((char*)pszFileName);
	else
	{
		MAP_RESCACHE::iterator iter = m_mapMotionCache.find(pszFileName);
		if (iter != m_mapMotionCache.end())
		{
			iter->second.nRef ++;
			if (iter->second.pRes)
				return (I3DMotion*)iter->second.pRes;
		}
		pObj = ::MotionCreate((char*)pszFileName);
		if (pObj)
		{
			RES_CACHE cache;
			cache.pRes = pObj;
			cache.pMotion = NULL;
			cache.nRef = 1;
			m_mapMotionCache[pszFileName] = cache;
		}
	}
	if (!pObj)
		::LogMsg("3d motion [%s] create error.", pszFileName);

	return pObj;
}

I3DTexture* CGameDataSetX::CreateNew3DTexture(OBJID id, bool bReload)
{
	if (id == ID_NONE)
		return NULL;

	MAP_RES::iterator iter = m_mapResTexture.find(id);
	if (iter == m_mapResTexture.end())
	{
		::LogMsg("texture [%u] not found!", id);
		return NULL;
	}

	const char* pszFileName = iter->second.c_str();
	MYASSERT (pszFileName);

	MAP_RESCACHE::iterator iterCache = m_mapTextureCache.find(pszFileName);
	if (iterCache != m_mapTextureCache.end())
	{
		if (bReload)
		{
			if (iterCache->second.pRes)
			{
				bool bAgain = true;
				((I3DTexture*)iterCache->second.pRes)->ResetSize(0, 0, bAgain);
			}
		}
		else
			iterCache->second.nRef ++;
		if (iterCache->second.pRes)
			return (I3DTexture*)iterCache->second.pRes;
	}

	DWORD dwWidth = 0, dwHeight = 0;
	std::map<OBJID, TEXTURE_SIZE>::iterator iterSize = m_mapTextureSize.find(id);
	if (iterSize != m_mapTextureSize.end())
	{
		dwWidth		= iterSize->second.dwWidth;
		dwHeight	= iterSize->second.dwHeight;
	}
	I3DTexture* pTexture = ::TextureCreate(pszFileName, dwWidth, dwHeight);
	if (!pTexture)
	{
		::LogMsg("create texture [%s] failed.", pszFileName);
		return NULL;
	}
	RES_CACHE cache;
	cache.pRes = pTexture;
	cache.pMotion = NULL;
	cache.nRef = 1;
	m_mapTextureCache[pszFileName] = cache;
	return pTexture;
}

I3DEffect* CGameDataSetX::CreateNew3DEffect(OBJID id)
{
	if (id == ID_NONE)
		return NULL;

	MAP_RES::iterator iter = m_mapResEffectObj.find(id);
	if (iter == m_mapResEffectObj.end())
	{
		::LogMsg("3d effect [%u] not found!", id);
		return NULL;
	}

	char szFileName[_MAX_PATH] = "";
	strcpy(szFileName, iter->second.c_str());

	MAP_RESCACHE::iterator iterCache = m_mapEffectCache.find(szFileName);
	if (iterCache != m_mapEffectCache.end())
	{
		iterCache->second.nRef ++;
		if (iterCache->second.pRes)
			return (I3DEffect*)iterCache->second.pRes;
	}

	I3DEffect* pEffect = ::EffectCreate(szFileName);
	if (!pEffect)
	{
		::LogMsg("Error: CreateNew3DEffect(%s) failed.", szFileName);
		return NULL;
	}
	RES_CACHE cache;
	cache.pRes = pEffect;
	cache.pMotion = NULL;
	cache.nRef = 1;
	m_mapEffectCache[szFileName] = cache;
	return pEffect;
}

void CGameDataSetX::Process3DObjSet(void)
{
	MAP_3DOBJEX::iterator iter = m_set3DObj.begin();
	while(iter != m_set3DObj.end())
	{
		C3DObjInfo* pInfo = iter->second;
		bool bDel = false;
		if (!pInfo)
			bDel = true;
		else if (pInfo->dwLife == 0 && ::TimeGet() > pInfo->timeBirth + _3DOBJ_DEADLINE)
			bDel = true;
		else if (pInfo->dwLife != 0 && ::TimeGet() > pInfo->timeBirth + pInfo->dwLife)
			bDel = true;

		if(pInfo->dwLife != (DWORD)-1 && bDel)
		{
			if(pInfo)
			{
				SAFE_DELETE(pInfo);
			}

			MAP_3DOBJEX::iterator iterCopy = iter;
			iterCopy ++;
			m_set3DObj.erase(iter);
			iter = iterCopy;
		}
		else
		{
			iter ++;
		}
	}

	static DWORD s_timeCheck = 0;
	if (::TimeGet() - s_timeCheck > 9999)
		s_timeCheck = ::TimeGet();
}

void CGameDataSetX::Process3DMotionSet(MAP_3DMOTIONEX& mapMotion)
{
	MAP_3DMOTIONEX::iterator iter = mapMotion.begin();
	while(iter != mapMotion.end())
	{
		C3DMotionInfo* pInfo = iter->second;
		bool bDel = false;
		if (!pInfo)
			bDel = true;
		else if (pInfo->dwLife == 0 && ::TimeGet() > m_dw3DMotionLife + pInfo->timeBirth)
			bDel = true;
		else if (pInfo->dwLife != 0 && ::TimeGet() > pInfo->timeBirth + pInfo->dwLife)
			bDel = true;

		if(pInfo->dwLife != (DWORD)-1 && bDel)
		{
			if(pInfo)
			{
				SAFE_DELETE(pInfo);
			}

			MAP_3DMOTIONEX::iterator iterCopy = iter;
			iterCopy ++;
			mapMotion.erase(iter);
			iter = iterCopy;
		}
		else
		{
			iter ++;
		}
	}
}

void CGameDataSetX::Process3DMotionSet(void)
{
	std::map<std::string, MAP_3DMOTIONEX>::iterator iter = m_set3DMotion.begin();
	while(iter != m_set3DMotion.end())
	{
		this->Process3DMotionSet(iter->second);
		iter ++;
	}
	::TimeGet();
}

void CGameDataSetX::Process3DTextureSet(void)
{
	MAP_3DTEXTUREEX::iterator iter = m_set3DTexture.begin();
	while(iter != m_set3DTexture.end())
	{
		C3DTextureInfo* pInfo = iter->second;
		bool bDel = false;
		if (!pInfo)
			bDel = true;
		else if (pInfo->dwLife == 0 && ::TimeGet() > m_dw3DTextureLife + pInfo->timeBirth)
			bDel = true;
		else if (pInfo->dwLife != 0 && ::TimeGet() > pInfo->timeBirth + pInfo->dwLife)
			bDel = true;

		if(pInfo->dwLife != (DWORD)-1 && bDel)
		{
			if(pInfo)
			{
				SAFE_DELETE(pInfo);
			}

			MAP_3DTEXTUREEX::iterator iterCopy = iter;
			iterCopy ++;
			m_set3DTexture.erase(iter);
			iter = iterCopy;
		}
		else
		{
			iter ++;
		}
	}
	::TimeGet();
}

void CGameDataSetX::Process3DEffectSet(void)
{
}

IAni* CGameDataSetX::GetDataAni	(const char* pszFileName, const char* pszTitle, int nExigence, DWORD dwLife)
{
	if((!pszFileName || strlen(pszFileName) < 1) || (!pszTitle || strlen(pszTitle) < 1) )
		return NULL;

	static char szTemp[1024];
	strcpy(szTemp, pszFileName);
	strcat((char*)szTemp, pszTitle);

	OBJID idAni = Str2ID(szTemp);

	MAP_DYNAMICANI::iterator iter = m_mapDataAni.find(idAni);
	if(iter != m_mapDataAni.end())
	{
		IAni* pDAni = iter->second;
		if (pDAni)
		{
			switch (pDAni->GetStatus())
			{
			case ANISTATUS_INIT:
			case ANISTATUS_LOADING:
				{
					if (nExigence == EXIGENCE_IMMEDIATE)
					{
						g_dwEgLoad ++;

						if (ANISTATUS_INIT == pDAni->GetStatus())
							::UpPriority(pDAni);

						DWORD timeBegin = ::TimeGet();
						while (ANISTATUS_INIT == pDAni->GetStatus()
								|| ANISTATUS_LOADING == pDAni->GetStatus())
						{
							::Sleep(30);
							if (::TimeGet() >= timeBegin+3000)
								timeBegin = ::TimeGet();
						}

						if (ANISTATUS_LOADED == pDAni->GetStatus())
						{
							pDAni->ResetLife();
							return pDAni;
						}
						else
						{
							return NULL;
						}
					}
					else
						return NULL;
				}
				break;

			case ANISTATUS_LOADED:
				{
					pDAni->ResetLife();
					return pDAni;
				}
				break;

			case ANISTATUS_FAILED:
				{
					m_mapDataAni.erase(iter);
					GRAPHIC_RELEASE (pDAni);
					return NULL;
				}
				break;

			default:
				{
					m_mapDataAni.erase(iter);
					GRAPHIC_RELEASE (pDAni);
					return NULL;
				}
				break;
			}
		}
		else
		{
			::LogMsg("Error: found invalid data ani in CGameDataSetX::GetDataAni()");

			m_mapDataAni.erase(iter);
		}
	}

	IAni* pNewDAni = ::AniCreate(NULL, NULL, FALSE);
	if (!pNewDAni)
		return NULL;

	pNewDAni->SetLife(dwLife);
	pNewDAni->SetAniFilename(pszFileName, pszTitle);

	std::string strAni = pszFileName;
	strAni += pszTitle;
	std::map<std::string, TEXTURE_SIZE>::iterator iterSize = m_mapAniSize.find(strAni);
	if (iterSize != m_mapAniSize.end())
		pNewDAni->SetSize(iterSize->second.dwWidth, iterSize->second.dwHeight);

	if (EXIGENCE_IMMEDIATE == nExigence)
	{
		g_dwImLoad ++;
		if (pNewDAni->Load() && ANISTATUS_LOADED == pNewDAni->GetStatus())
		{
			m_mapDataAni[idAni] = pNewDAni;
			return pNewDAni;
		}
		else
		{
			GRAPHIC_RELEASE (pNewDAni) ;
			return NULL;
		}
	}
	else
	{
		g_dwNmLoad ++;

		pNewDAni->SetStatus(ANISTATUS_INIT);

		m_mapDataAni[idAni] = pNewDAni;

		::AddReadDeque(pNewDAni, nExigence);

		return NULL;
	}
}

void CGameDataSetX::LoadResBin(const char* pszResFile, MAP_RES& mapRes)
{
	if (!pszResFile)
		return;

	char szBin[256] = "";
	strcpy(szBin, pszResFile);
	int nExt = strstr(szBin, ".") - szBin + 1;
	strncpy(szBin + nExt, "bin", 3);
	szBin[nExt + 3] = '\0';

	FILE* fp = fopen(szBin, "rb");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", szBin);
		return;
	}

	char szHeader[32] = "";
	fread(szHeader, 32, 1, fp);
	DWORD dwVersion = 0;
	fread(&dwVersion, 4, 1, fp);

	mapRes.clear();
	int nAmount = _getw(fp);
	for (int i = 0; i < nAmount; i++)
	{
		ResBinRecord rec;
		rec.id = 0;
		rec.ucLen = 0;
		char szFile[256] = "";
		fread(&rec, sizeof(rec), 1, fp);
		fread(szFile, rec.ucLen, 1, fp);
		mapRes[rec.id] = szFile;
	}

	fclose(fp);
}

const char* CGameDataSetX::GetSound ( OBJID idSound )
{
	MAP_RES::iterator iter = m_mapSound.find(idSound);
	if (iter == m_mapSound.end())
		return NULL;
	return iter->second.c_str();
}

const char* CGameDataSetX::GetVersionInfo ( void )
{
	return this->GetStr(10426);
}

CGameDataSetX::PartKind* CGameDataSetX::FindPartKind ( const char* pszKind )
{
	if (!pszKind)
		return NULL;
	std::string strKind = pszKind;
	std::map<std::string, PartKind>::iterator iter = m_mapPartKind.find(strKind);
	if (iter == m_mapPartKind.end())
		return NULL;
	return &iter->second;
}

const char* CGameDataSetX::GetMotionRes ( const char* pszKind, OBJID id )
{
	if (!pszKind)
		return NULL;
	PartKind* pKind = this->FindPartKind(pszKind);
	if (!pKind)
		return NULL;
	std::map<std::string, MAP_RES>::iterator iterRes = m_mapMotionRes.find(pKind->strMotionIni);
	if (iterRes == m_mapMotionRes.end())
		return NULL;
	MAP_RES::iterator iter = iterRes->second.find(id);
	if (iter == iterRes->second.end())
		return NULL;
	return iter->second.c_str();
}

IAni* CGameDataSetX::GetIcon ( int nIndex )
{
	int nAmount = this->GetEmotionAmount();
	if (nAmount <= 0)
		return NULL;
	char szTitle[32] = "";
	sprintf(szTitle, "ICON%d", nIndex % nAmount);
	return ::GameDataSetQuery()->GetDataAni("ani/EmotionIco.ani", szTitle, EXIGENCE_IMMEDIATE, 30000);
}

void* CGameDataSetX::QueryInterface ( int nInterface )
{
	if (nInterface == 0)
		return static_cast<IDataIcon*>(this);
	return NULL;
}

void CGameDataSetX::Color2Value ( DWORD dwColor, D3DCOLORVALUE* pValue )
{
	pValue->a = (float)(dwColor >> 24) * (1.0f / 255);
	pValue->r = (float)((dwColor >> 16) & 0xff) * (1.0f / 255);
	pValue->g = (float)((dwColor >> 8) & 0xff) * (1.0f / 255);
	pValue->b = (float)(dwColor & 0xff) * (1.0f / 255);
}

BOOL CGameDataSetX::CreateMaterialInfo ( void )
{
	FILE* fp = fopen("ini/Material.ini", "r");
	if (!fp)
		return false;
	int nAmount = 0;
	fscanf(fp, "material=%d\n", &nAmount);
	char szName[256] = "";
	DWORD dwAmbient = 0, dwDiffuse = 0, dwSpecular = 0, dwEmissive = 0, dwPower = 0;
	for (int i = 0; i < nAmount; i++)
	{
		fscanf(fp, "%s %x %x %x %x %u\n", szName, &dwAmbient, &dwDiffuse, &dwSpecular, &dwEmissive, &dwPower);
		D3DMATERIAL8 material;
		ZeroMemory(&material, sizeof(material));
		this->Color2Value(dwAmbient, &material.Ambient);
		this->Color2Value(dwDiffuse, &material.Diffuse);
		this->Color2Value(dwSpecular, &material.Specular);
		this->Color2Value(dwEmissive, &material.Emissive);
		material.Power = (float)dwPower;
		std::string strName = szName;
		m_mapMaterial[strName] = material;
	}
	fclose(fp);
	return true;
}

D3DMATERIAL8* CGameDataSetX::GetMaterial ( const char* pszName )
{
	std::map<std::string, D3DMATERIAL8>::iterator iter;
	if (pszName)
	{
		std::string strName = pszName;
		iter = m_mapMaterial.find(strName);
	}
	else
		iter = m_mapMaterial.begin();
	if (iter == m_mapMaterial.end())
	{
		if (m_mapMaterial.empty())
		{
			static D3DMATERIAL8 s_material;
			return &s_material;
		}
		iter = m_mapMaterial.begin();
	}
	return &iter->second;
}

BOOL CGameDataSetX::CreateRolePartInfo ( BOOL bBin )
{
	BOOL bSuc = true;
	CMyIni* pIni = CMyIni::CreateNew("ini/RolePart.ini", true);
	if (!pIni)
	{
		::ErrorMsg("open file %s failed.", "ini/RolePart.ini");
		return bSuc;
	}

	char szConfig[] = "Config";
	int nCount = pIni->GetInt(szConfig, "Count");
	int i;
	for (i = 0; i < nCount; i++)
	{
		const char* pszPart			= pIni->GetString(szConfig, CMyString("Part%d", i).c_str());
		const char* pszMeshIni		= pIni->GetString(szConfig, CMyString("MeshIni%d", i).c_str());
		const char* pszMotionIni	= pIni->GetString(szConfig, CMyString("MotionIni%d", i).c_str());
		std::string strMeshIni		= pszMeshIni;
		std::string strMotionIni	= pszMotionIni;
		std::string strPart			= pszPart;
		PartKind& kind = m_mapPartKind[strPart];
		kind.strMeshIni		= strMeshIni;
		kind.strMotionIni	= strMotionIni;
		bSuc &= this->CreateRolePart(pszMeshIni, bBin);
		bSuc &= this->CreateMotionRes(pszMotionIni, bBin);
	}

	char szDumy[] = "Dumy";
	int nDumy = pIni->GetInt(szDumy, "Count");
	for (i = 0; i < nDumy; i++)
	{
		const char* pszDumy = pIni->GetString(szDumy, CMyString("Dumy%d", i).c_str());
		if (pszDumy)
		{
			std::string strDumy = pszDumy;
			m_setDumy.insert(strDumy);
		}
	}

	SAFE_DELETE(pIni);
	return bSuc;
}

void CGameDataSetX::BuildRolePartInfoBin ( void )
{
	CMyIni* pIni = CMyIni::CreateNew("ini/RolePart.ini", true);
	if (!pIni)
	{
		::LogMsg("open file %s failed.", "ini/RolePart.ini");
		return;
	}

	char szConfig[] = "Config";
	int nCount = pIni->GetInt(szConfig, "Count");
	for (int i = 0; i < nCount; i++)
	{
		const char* pszMeshIni		= pIni->GetString(szConfig, CMyString("MeshIni%d", i).c_str());
		const char* pszMotionIni	= pIni->GetString(szConfig, CMyString("MotionIni%d", i).c_str());
		this->BuildRolePartBin(pszMeshIni);
		this->BuildMotionResBin(pszMotionIni);
	}

	SAFE_DELETE(pIni);
}

BOOL CGameDataSetX::IsHiddenPhy ( const char* pszPhyName )
{
	std::string strName = pszPhyName;
	return m_setDumy.find(strName) != m_setDumy.end();
}

BOOL CGameDataSetX::CreateRolePart ( const char* pszMeshIni, BOOL bBin )
{
	if (bBin)
		this->CreateRolePartBin(pszMeshIni);
	else
		this->CreateRolePartTxt(pszMeshIni);
	return true;
}

BOOL CGameDataSetX::CreateRolePartTxt ( const char* pszMeshIni )
{
	if (!pszMeshIni)
		return false;
	std::string strFile = pszMeshIni;
	if (m_mapRolePart.find(strFile) != m_mapRolePart.end())
		return true;

	FILE* fp = fopen(pszMeshIni, "r");
	if (!fp)
		return false;
	MAP_ROLEPART& mapPart = m_mapRolePart[strFile];

	char szLine[1024] = "";
	while(true)
	{
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		OBJID id = 0;
		if (1 != sscanf(szLine, "[%u]", &id))
			continue;

		RolePartInfo info;
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Part=%d\n", &info.nPart);
		if (!bSuc || info.nPart > _MAXPART_ROLEPART)
		{
			::ErrorMsg("error part amount data : [%u] of %s, must <= %d", id, pszMeshIni, _MAXPART_ROLEPART);
			return false;
		}
		for (int i=0; i<info.nPart; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "Mesh%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &info.idMesh[i]);
			sprintf(szIndex, "Texture%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &info.idTexture[i]);
			sprintf(szIndex, "MixTex%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &info.idMixTex[i]);
			sprintf(szIndex, "MixOpt%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nMixOpt[i]);
			sprintf(szIndex, "Asb%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nAsb[i]);
			sprintf(szIndex, "Adb%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nAdb[i]);
			char szMaterial[256] = "";
			sprintf(szIndex, "Material%d=%s\n", i, "%s");
			bSuc &= fscanf(fp, szIndex, szMaterial);
			info.pMaterial[i] = this->GetMaterial(szMaterial);
		}
		if (!bSuc)
		{
			::ErrorMsg("error data : [%u] of %s", id, pszMeshIni);
			break;
		}
		mapPart[id] = info;
	}
	fclose(fp);
	return true;
}

struct RolePartBinRecord
{
	OBJID			id;
	RolePartInfo	info;
	char			szMaterial[_MAXPART_ROLEPART][32];
};

BOOL CGameDataSetX::CreateRolePartBin ( const char* pszMeshIni )
{
	if (!pszMeshIni)
		return false;
	std::string strFile = pszMeshIni;
	if (m_mapRolePart.find(strFile) != m_mapRolePart.end())
		return true;

	char szBin[256] = "";
	strcpy(szBin, pszMeshIni);
	int nExt = strstr(szBin, ".") - szBin + 1;
	strncpy(szBin + nExt, "bin", 3);
	szBin[nExt + 3] = '\0';

	FILE* fp = fopen(szBin, "rb");
	if (!fp)
	{
		::ErrorMsg("open file %s failed. ", szBin);
		return false;
	}

	char szHeader[32] = "";
	fread(szHeader, 32, 1, fp);
	DWORD dwVersion = 0x10000;
	fread(&dwVersion, 4, 1, fp);

	int nAmount = _getw(fp);
	RolePartBinRecord* pInfo = (RolePartBinRecord*) ::operator new(nAmount * sizeof(RolePartBinRecord));
	fread(pInfo, sizeof(RolePartBinRecord), nAmount, fp);

	MAP_ROLEPART& mapPart = m_mapRolePart[strFile];
	for (int i = 0; i < nAmount; i++)
	{
		for (int j = 0; j < _MAXPART_ROLEPART && j < pInfo[i].info.nPart; j++)
			pInfo[i].info.pMaterial[j] = this->GetMaterial(pInfo[i].szMaterial[j]);

		mapPart[pInfo[i].id] = pInfo[i].info;
	}

	if (pInfo)
		::operator delete(pInfo);
	fclose(fp);
	return true;
}

BOOL CGameDataSetX::BuildRolePartBin ( const char* pszMeshIni )
{
	if (!pszMeshIni)
		return false;
	std::string strFile = pszMeshIni;
	if (m_mapRolePart.find(strFile) != m_mapRolePart.end())
		return true;

	FILE* fp = fopen(pszMeshIni, "r");
	if (!fp)
	{
		::LogMsg("open file %s failed.", pszMeshIni);
		return false;
	}

	char szBin[256] = "";
	strcpy(szBin, pszMeshIni);
	int nExt = strstr(szBin, ".") - szBin + 1;
	strncpy(szBin + nExt, "bin", 3);
	szBin[nExt + 3] = '\0';

	FILE* fpBin = fopen(szBin, "wb");
	if (!fpBin)
	{
		::LogMsg("open file %s failed.", szBin);
		fclose(fp);
		return false;
	}

	int nName = strrchr(szBin, '/') - szBin + 1;
	char szName[32] = "";
	strncpy(szName, szBin + nName, nExt - nName - 1);
	char szHeader[32] = "";
	sprintf(szHeader, "%s%s", "TqDigital", szName);
	fwrite(szHeader, 32, 1, fpBin);
	DWORD dwVersion = 0x10000;
	fwrite(&dwVersion, 4, 1, fpBin);

	int nAmount = 0;
	_putw(0, fpBin);

	MAP_ROLEPART mapPart;
	m_mapRolePart.insert(std::map<std::string, MAP_ROLEPART>::value_type(std::string(pszMeshIni), mapPart));

	RolePartBinRecord rec;
	memset(&rec, 0L, sizeof(rec));
	char szLine[1024] = "";
	while(true)
	{
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		OBJID id = 0;
		if (1 != sscanf(szLine, "[%u]", &id))
			continue;

		rec.id = id;
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Part=%d\n", &rec.info.nPart);
		if (!bSuc || rec.info.nPart > _MAXPART_ROLEPART)
		{
			::LogMsg("error part amount data : [%u] of %s, must <= %d ", id, pszMeshIni, _MAXPART_ROLEPART);
			break;
		}
		for (int i=0; i<rec.info.nPart; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "Mesh%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &rec.info.idMesh[i]);
			sprintf(szIndex, "Texture%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &rec.info.idTexture[i]);

			if (!this->IsResDefined(rec.info.idMesh[i], m_mapResMesh))
				::LogMsg("%u is undefined: [%u]Mesh%d=%u, %s.", rec.info.idMesh[i], id, i, rec.info.idMesh[i], pszMeshIni);
			if (!this->IsResDefined(rec.info.idTexture[i], m_mapResTexture))
				::LogMsg("%u is undefined: [%u]Texture%d=%u, %s.", rec.info.idTexture[i], id, i, rec.info.idTexture[i], pszMeshIni);

			sprintf(szIndex, "MixTex%d=%s\n", i, "%u");
			bSuc &= fscanf(fp, szIndex, &rec.info.idMixTex[i]);
			sprintf(szIndex, "MixOpt%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &rec.info.nMixOpt[i]);
			sprintf(szIndex, "Asb%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &rec.info.nAsb[i]);
			sprintf(szIndex, "Adb%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &rec.info.nAdb[i]);
			char szMaterial[256] = "";
			rec.info.pMaterial[i] = NULL;
			sprintf(szIndex, "Material%d=%s\n", i, "%s");
			bSuc &= fscanf(fp, szIndex, szMaterial);
			strcpy(rec.szMaterial[i], szMaterial);
		}
		if (!bSuc)
		{
			::LogMsg("error data : [%u] of %s", id, pszMeshIni);
			break;
		}
		fwrite(&rec, sizeof(rec), 1, fpBin);
		nAmount++;
	}

	fseek(fpBin, 36, SEEK_SET);
	_putw(nAmount, fpBin);
	fclose(fpBin);
	fclose(fp);
	return true;
}

BOOL CGameDataSetX::CreateMotionRes ( const char* pszMotionIni, BOOL bBin )
{
	if (!pszMotionIni)
		return false;
	std::string strFile = pszMotionIni;
	if (m_mapMotionRes.find(strFile) != m_mapMotionRes.end())
		return true;
	MAP_RES& mapRes = m_mapMotionRes[strFile];
	this->LoadRes(pszMotionIni, mapRes, bBin);
	return true;
}

void CGameDataSetX::BuildMotionResBin ( const char* pszMotionIni )
{
	if (!pszMotionIni)
		return;
	std::string strFile = pszMotionIni;
	if (m_mapMotionRes.find(strFile) != m_mapMotionRes.end())
		return;
	MAP_RES& mapRes = m_mapMotionRes[strFile];
	this->BuildResBin(pszMotionIni, mapRes);
}

RolePartInfo* CGameDataSetX::FindRolePart ( MAP_ROLEPART& mapPart, OBJID id )
{
	MAP_ROLEPART::iterator iter = mapPart.find(id);
	if (iter == mapPart.end())
		return NULL;
	return &iter->second;
}

RolePartInfo* CGameDataSetX::GetRolePartInfo ( const char* pszKind, OBJID id )
{
	if (!pszKind)
		return NULL;
	std::string strKind = pszKind;
	std::map<std::string, PartKind>::iterator iterKind = m_mapPartKind.find(strKind);
	if (iterKind == m_mapPartKind.end())
		return NULL;
	std::map<std::string, MAP_ROLEPART>::iterator iterFile = m_mapRolePart.find(iterKind->second.strMeshIni);
	if (iterFile == m_mapRolePart.end())
		return NULL;
	return this->FindRolePart(iterFile->second, id);
}

BOOL CGameDataSetX::CreateEmotionInfo ( void )
{
	char szIniFile[] = "ini/EmotionIco.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", szIniFile);
		return false;
	}
	while(true)
	{
		char szShutCut[1024] = "";
		int nIndex;
		if (EOF == fscanf(fp, "%d %s\n", &nIndex, szShutCut))
			break;
		std::string str = szShutCut;
		m_setEmotion.push_back (str);
	}
	fclose(fp);
	return true;
}

int CGameDataSetX::GetEmotionAmount ( void )
{
	return m_setEmotion.size ();
}

const char* CGameDataSetX::GetEmotionShutCut ( int nIndex )
{
	if (nIndex < 0 || nIndex >= (int)m_setEmotion.size())
		return NULL;
	return m_setEmotion[nIndex].c_str();
}

BOOL CGameDataSetX::CreateMy3DEffectInfo ( BOOL bBin )
{
	m_pMy3DEffectBin = NULL;
	if (bBin)
		this->CreateMy3DEffectInfoBin();
	else
		this->CreateMy3DEffectInfoTxt();
	return true;
}

BOOL CGameDataSetX::CreateMy3DEffectInfoTxt ( void )
{
	CONST CHAR INI_FILE[] = "ini/3DEffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		CMy3DEffectInfo* pInfo = new (std::nothrow) CMy3DEffectInfo;
		if (!pInfo)
			break;
		strcpy(pInfo->szIndex, szTitle);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Amount=%d\n", &pInfo->nAmount);
		if (!bSuc || pInfo->nAmount > _MAXPART_MY3DEFFECT)
		{
			::ErrorMsg("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_MY3DEFFECT);
			delete pInfo;
			break;
		}
		for (int i=0; i<pInfo->nAmount; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "EffectId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->idEffect[i]);
			sprintf(szIndex, "TextureId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->idTexture[i]);
			sprintf(szIndex, "ASB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->nASB[i]);
			sprintf(szIndex, "ADB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &pInfo->nADB[i]);
		}
		bSuc &= fscanf(fp, "Delay=%d\n", &pInfo->nDelay);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &pInfo->nLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &pInfo->nFrameInterval);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &pInfo->nLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &pInfo->nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &pInfo->nOffsetY);
		bSuc &= fscanf(fp, "OffsetZ=%d\n", &pInfo->nOffsetZ);
		if (!bSuc)
		{
			::ErrorMsg("error data: [%s] of %s", szTitle, INI_FILE);
			delete pInfo;
			break;
		}
		std::map<std::string, CMy3DEffectInfo*>::iterator iter = m_mapMy3DEffectInfo.find(pInfo->szIndex);
		if (iter != m_mapMy3DEffectInfo.end())
		{
			if (iter->second)
				delete iter->second;
			m_mapMy3DEffectInfo.erase(iter);
		}
		std::string strIndex = pInfo->szIndex;
		m_mapMy3DEffectInfo[strIndex] = pInfo;
	}
	fclose(fp);
	return true;
}

BOOL CGameDataSetX::CreateMy3DEffectInfoBin ( void )
{
	CONST CHAR BIN_FILE[] = "ini/3DEffect.bin";
	FILE* fp = fopen(BIN_FILE, "rb");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", BIN_FILE);
		return false;
	}

	char szHeader[32] = "";
	fread(szHeader, 32, 1, fp);
	DWORD dwVersion = 0;
	fread(&dwVersion, 4, 1, fp);

	int nAmount = _getw(fp);
	m_pMy3DEffectBin = (char*) ::operator new(nAmount * sizeof(CMy3DEffectInfo), std::nothrow);
	if (m_pMy3DEffectBin)
	{
		fread(m_pMy3DEffectBin, sizeof(CMy3DEffectInfo), nAmount, fp);
		for (int i = 0; i < nAmount; i++)
		{
			CMy3DEffectInfo* pInfo = (CMy3DEffectInfo*) m_pMy3DEffectBin + i;
			std::string strIndex = pInfo->szIndex;
			m_mapMy3DEffectInfo[strIndex] = pInfo;
		}
	}

	fclose(fp);
	return true;
}

BOOL CGameDataSetX::BuildMy3DEffectInfoBin ( void )
{
	CONST CHAR INI_FILE[] = "ini/3DEffect.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::LogMsg("open file %s failed.", INI_FILE);
		return false;
	}

	CONST CHAR BIN_FILE[] = "ini/3DEffect.bin";
	FILE* fpBin = fopen(BIN_FILE, "wb");
	if (!fpBin)
	{
		::LogMsg("open file %s failed.", BIN_FILE);
		fclose(fp);
		return false;
	}

	char szHeader[32] = "TqDigital3DEffect";
	fwrite(szHeader, 32, 1, fpBin);
	DWORD dwVersion = 0x10000;
	fwrite(&dwVersion, 4, 1, fpBin);

	int nAmount = 0;
	_putw(0, fpBin);

	CMy3DEffectInfo info;
	memset(&info, 0L, sizeof(info));
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		strcpy(info.szIndex, szTitle);
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Amount=%d\n", &info.nAmount);
		if (!bSuc || info.nAmount > _MAXPART_MY3DEFFECT)
		{
			::LogMsg("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_MY3DEFFECT);
			break;
		}
		for (int i=0; i<info.nAmount; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "EffectId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.idEffect[i]);
			sprintf(szIndex, "TextureId%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.idTexture[i]);

			if (!this->IsResDefined(info.idEffect[i], m_mapResEffectObj))
				::LogMsg("%u is undefined: [%s]EffectId%d=%u, %s.", info.idEffect[i], info.szIndex, i, info.idEffect[i], INI_FILE);
			if (!this->IsResDefined(info.idTexture[i], m_mapResTexture))
				::LogMsg("%u is undefined: [%s]TextureId%d=%u, %s.", info.idTexture[i], info.szIndex, i, info.idTexture[i], INI_FILE);

			sprintf(szIndex, "ASB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nASB[i]);
			sprintf(szIndex, "ADB%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &info.nADB[i]);
		}
		bSuc &= fscanf(fp, "Delay=%d\n", &info.nDelay);
		bSuc &= fscanf(fp, "LoopTime=%d\n", &info.nLoopTime);
		bSuc &= fscanf(fp, "FrameInterval=%d\n", &info.nFrameInterval);
		bSuc &= fscanf(fp, "LoopInterval=%d\n", &info.nLoopInterval);
		bSuc &= fscanf(fp, "OffsetX=%d\n", &info.nOffsetX);
		bSuc &= fscanf(fp, "OffsetY=%d\n", &info.nOffsetY);
		bSuc &= fscanf(fp, "OffsetZ=%d\n", &info.nOffsetZ);
		if (!bSuc)
		{
			::LogMsg("error data: [%s] of %s", szTitle, INI_FILE);
			break;
		}
		fwrite(&info, sizeof(info), 1, fpBin);
		nAmount++;
	}

	fseek(fpBin, 36, SEEK_SET);
	_putw(nAmount, fpBin);
	fclose(fpBin);
	fclose(fp);
	return true;
}

CMy3DEffectInfo* CGameDataSetX::FindMy3DEffectInfo ( const char* pszIndex )
{
	if (!pszIndex)
		return NULL;
	std::string strIndex(pszIndex);
	std::map<std::string, CMy3DEffectInfo*>::iterator iter = m_mapMy3DEffectInfo.find(strIndex);
	if (iter == m_mapMy3DEffectInfo.end())
		return NULL;
	return iter->second;
}

CMy3DEffectInfo* CGameDataSetX::GetMy3DEffectInfo ( const char* pszIndex )
{
	if (!pszIndex)
		return NULL;
	std::string strIndex = pszIndex;
	std::map<std::string, CMy3DEffectInfo*>::iterator iter = m_mapMy3DEffectInfo.find(strIndex);
	if (iter == m_mapMy3DEffectInfo.end())
		return NULL;
	return iter->second;
}

void CGameDataSetX::AddMy3DEffectInfo ( CMy3DEffectInfo* pInfo )
{
	if (!pInfo)
		return;
	CMy3DEffectInfo* pNew = new CMy3DEffectInfo;
	memcpy(pNew, pInfo, sizeof(CMy3DEffectInfo));
	std::string strIndex = pInfo->szIndex;
	m_mapMy3DEffectInfo[strIndex] = pNew;
}

BOOL CGameDataSetX::Create3DSimpleObjInfo ( BOOL bBin )
{
	m_p3DSimpleObjBin = NULL;
	if (bBin)
		this->Create3DSimpleObjInfoBin();
	else
		this->Create3DSimpleObjInfoTxt();
	return true;
}

BOOL CGameDataSetX::Create3DSimpleObjInfoTxt ( void )
{
	CONST CHAR INI_FILE[] = "ini/3DSimpleObj.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		C3DSimpleObjInfo* pInfo = new (std::nothrow) C3DSimpleObjInfo;
		if (!pInfo)
			break;
		pInfo->idType = atoi(szTitle+strlen("ObjIDType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "PartAmount=%d\n", &(pInfo->nParts));
		if (!bSuc || pInfo->nParts > _MAXPART_SIMPLEOBJ)
		{
			::ErrorMsg("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_SIMPLEOBJ);
			delete pInfo;
			break;
		}
		for (int i=0; i<pInfo->nParts; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "Part%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(pInfo->idMesh[i]));
			sprintf(szIndex, "Texture%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(pInfo->idTexture[i]));
		}
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			delete pInfo;
			break;
		}
		m_map3DSimpleObjInfo[pInfo->idType] = pInfo;
	}
	fclose(fp);
	return true;
}

BOOL CGameDataSetX::Create3DSimpleObjInfoBin ( void )
{
	CONST CHAR BIN_FILE[] = "ini/3DSimpleObj.bin";
	FILE* fp = fopen(BIN_FILE, "rb");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", BIN_FILE);
		return false;
	}

	char szHeader[32] = "";
	fread(szHeader, 32, 1, fp);
	DWORD dwVersion = 0x10000;
	fread(&dwVersion, 4, 1, fp);

	int nAmount = _getw(fp);
	m_p3DSimpleObjBin = (char*) ::operator new(nAmount * sizeof(C3DSimpleObjInfo), std::nothrow);
	if (m_p3DSimpleObjBin)
	{
		fread(m_p3DSimpleObjBin, sizeof(C3DSimpleObjInfo), nAmount, fp);
		for (int i = 0; i < nAmount; i++)
		{
			C3DSimpleObjInfo* pInfo = (C3DSimpleObjInfo*) m_p3DSimpleObjBin + i;
			m_map3DSimpleObjInfo[pInfo->idType] = pInfo;
		}
	}

	fclose(fp);
	return true;
}

BOOL CGameDataSetX::Build3DSimpleObjInfoBin ( void )
{
	CONST CHAR INI_FILE[] = "ini/3DSimpleObj.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("open file %s failed.", INI_FILE);
		return false;
	}

	CONST CHAR BIN_FILE[] = "ini/3DSimpleObj.bin";
	FILE* fpBin = fopen(BIN_FILE, "wb");
	if (!fpBin)
	{
		::LogMsg("open file %s failed.", BIN_FILE);
		fclose(fp);
		return false;
	}

	char szHeader[32] = "TqDigital3DSimpleObj";
	fwrite(szHeader, 32, 1, fpBin);
	DWORD dwVersion = 0x10000;
	fwrite(&dwVersion, 4, 1, fpBin);

	int nAmount = 0;
	_putw(0, fpBin);

	C3DSimpleObjInfo info;
	memset(&info, 0L, sizeof(info));
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		info.idType = atoi(szTitle+strlen("ObjIDType"));
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "PartAmount=%d\n", &(info.nParts));
		if (!bSuc || info.nParts > _MAXPART_SIMPLEOBJ)
		{
			::LogMsg("error part amount data: %s of %s, must <= %d", szTitle, INI_FILE, _MAXPART_SIMPLEOBJ);
			break;
		}
		for (int i=0; i<info.nParts; i++)
		{
			char szIndex[256] = "";
			sprintf(szIndex, "Part%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(info.idMesh[i]));
			sprintf(szIndex, "Texture%d=%s\n", i, "%d");
			bSuc &= fscanf(fp, szIndex, &(info.idTexture[i]));

			if (!this->IsResDefined(info.idMesh[i], m_mapResMesh))
				::LogMsg("%u is undefined: [ObjIDType%u]Part%d=%u, %s.", info.idMesh[i], info.idType, i, info.idMesh[i], INI_FILE);
			if (!this->IsResDefined(info.idTexture[i], m_mapResTexture))
				::LogMsg("%u is undefined: [ObjIDType%u]Texture%d=%u, %s.", info.idTexture[i], info.idType, i, info.idTexture[i], INI_FILE);
		}
		if (!bSuc)
		{
			::LogMsg("error data: %s of %s", szTitle, INI_FILE);
			break;
		}
		fwrite(&info, sizeof(info), 1, fpBin);
		nAmount++;
	}

	fseek(fpBin, 36, SEEK_SET);
	_putw(nAmount, fpBin);
	fclose(fpBin);
	fclose(fp);
	return true;
}

C3DSimpleObjInfo* CGameDataSetX::Get3DSimpleObjInfo ( OBJID id )
{
	std::map<OBJID, C3DSimpleObjInfo*>::iterator iter = m_map3DSimpleObjInfo.find(id);
	if (iter != m_map3DSimpleObjInfo.end())
		return iter->second;
	::LogMsg("3DSimpleObj [%u] not found!", id);
	return NULL;
}

BOOL CGameDataSetX::IsResDefined ( __int64 id, MAP_RES& mapRes )
{
	return mapRes.find(id) != mapRes.end();
}

BOOL CGameDataSetX::CreateActionTransInfo ( void )
{
	CONST CHAR INI_FILE[] = "ini/ActionTransition.ini";
	FILE* fp = fopen(INI_FILE, "r");
	if (!fp)
	{
		::ErrorMsg("error on open %s.", INI_FILE);
		return false;
	}
	while(true)
	{
		char szLine[1024];
		szLine[0] = '\0';
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;
		char szTitle[256];
		szTitle[0] = '\0';
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;
		szTitle[strlen(szTitle)-1] = '\0';
		DWORD idAction = atoi(szTitle);

		std::map<DWORD, DWORD> mapTrans;
		int nCount = 0;
		BOOL bSuc = true;
		bSuc &= fscanf(fp, "Count=%d\n", &nCount);
		for (int i=0; i<nCount; i++)
		{
			DWORD dwIndex = 0, dwTrans = 0, dwTime = 0;
			bSuc &= (2 == fscanf(fp, "Trans%u=%u\n", &dwIndex, &dwTrans));
			bSuc &= (2 == fscanf(fp, "Time%u=%u\n", &dwIndex, &dwTime));
			if (dwTrans != 0 && dwTime != 0)
				mapTrans[dwTrans] = dwTime;
		}
		if (!bSuc)
		{
			::ErrorMsg("error data: %s of %s", szTitle, INI_FILE);
			return false;
		}
		m_mapActionTrans[idAction] = mapTrans;
	}
	fclose(fp);
	return true;
}

DWORD CGameDataSetX::GetActionTransTime ( DWORD idAction, DWORD idTrans )
{
	std::map<DWORD, std::map<DWORD, DWORD> >::iterator iterAction = m_mapActionTrans.find(idAction);
	if (iterAction == m_mapActionTrans.end())
		return 0;
	std::map<DWORD, DWORD>::iterator iter = iterAction->second.find(idTrans);
	if (iter == iterAction->second.end())
		return 0;
	return iter->second;
}

RES_CACHE* CGameDataSetX::FindCache ( MAP_RESCACHE& mapCache, void* pRes, MAP_RESCACHE::iterator& iter )
{
	for (MAP_RESCACHE::iterator it = mapCache.begin(); it != mapCache.end(); it++)
	{
		if (it->second.pRes == pRes)
		{
			iter = it;
			return &it->second;
		}
	}
	return NULL;
}

bool CGameDataSetX::ReleaseMotion ( I3DMotion* pMotion )
{
	if (pMotion)
	{
		MAP_RESCACHE::iterator iter;
		RES_CACHE* pCache = FindCache(m_mapMotionCache, pMotion, iter);
		if (pCache && --pCache->nRef == 0)
		{
			m_mapMotionCache.erase(iter);
			try { pMotion->Release(); } catch(...) {}
			return true;
		}
	}
	return false;
}

bool CGameDataSetX::ReleaseMesh ( I3DObj* pObj )
{
	if (pObj)
	{
		MAP_RESCACHE::iterator iter;
		RES_CACHE* pCache = FindCache(m_mapMeshCache, pObj, iter);
		if (pCache && --pCache->nRef == 0)
		{
			m_mapMeshCache.erase(iter);
			try { pObj->Release(); } catch(...) {}
			return true;
		}
	}
	return false;
}

bool CGameDataSetX::ReleaseEffect ( I3DEffect* pEffect )
{
	if (pEffect)
	{
		MAP_RESCACHE::iterator iter;
		RES_CACHE* pCache = FindCache(m_mapEffectCache, pEffect, iter);
		if (pCache && --pCache->nRef == 0)
		{
			m_mapEffectCache.erase(iter);
			try { pEffect->Release(); } catch(...) {}
			return true;
		}
	}
	return false;
}

bool CGameDataSetX::ReleaseTexture ( I3DTexture* pTexture )
{
	if (pTexture)
	{
		MAP_RESCACHE::iterator iter;
		RES_CACHE* pCache = FindCache(m_mapTextureCache, pTexture, iter);
		if (pCache && --pCache->nRef == 0)
		{
			m_mapTextureCache.erase(iter);
			try { pTexture->Release(); } catch(...) {}
			return true;
		}
	}
	return false;
}

C3DObjInfo::~C3DObjInfo()
{
	MAP_RESCACHE::iterator iter;
	RES_CACHE* pCache = CGameDataSetX::FindCache(s_pGameDataSet->m_mapMeshCache, p3DObj, iter);
	if (pCache && --pCache->nRef == 0)
	{
		s_pGameDataSet->m_mapMeshCache.erase(iter);
		GRAPHIC_RELEASE(pDefaultMotion);
		GRAPHIC_RELEASE(p3DObj);
	}
}

C3DMotionInfo::~C3DMotionInfo()
{
	MAP_RESCACHE::iterator iter;
	RES_CACHE* pCache = CGameDataSetX::FindCache(s_pGameDataSet->m_mapMotionCache, p3DMotion, iter);
	if (pCache && --pCache->nRef == 0)
	{
		s_pGameDataSet->m_mapMotionCache.erase(iter);
		GRAPHIC_RELEASE(p3DMotion);
	}
}

C3DTextureInfo::~C3DTextureInfo()
{
	MAP_RESCACHE::iterator iter;
	RES_CACHE* pCache = CGameDataSetX::FindCache(s_pGameDataSet->m_mapTextureCache, p3DTexture, iter);
	if (pCache && --pCache->nRef == 0)
	{
		s_pGameDataSet->m_mapTextureCache.erase(iter);
		GRAPHIC_RELEASE(p3DTexture);
	}
}

C3DEffectInfo::~C3DEffectInfo()
{
	MAP_RESCACHE::iterator iter;
	RES_CACHE* pCache = CGameDataSetX::FindCache(s_pGameDataSet->m_mapEffectCache, p3DEffect, iter);
	if (pCache && --pCache->nRef == 0)
	{
		s_pGameDataSet->m_mapEffectCache.erase(iter);
		GRAPHIC_RELEASE(p3DEffect);
	}
}

void CGameDataSetX::SetImmediateTime ( DWORD dwTime )
{
	m_bImmediate = true;
	m_dwImmediateTime = ::TimeGet() + dwTime;
}

void CGameDataSetX::CheckImmediate ( void )
{
	if (::TimeGet() < m_dwImmediateTime)
	{
		if (!m_bImmediate)
			::OutputDebugStringA("New Load EveryThing ImmediateExigence");
		m_bImmediate = true;
		return;
	}

	if (m_bImmediate)
		::OutputDebugStringA("New Load EveryThing NormalExigence");
	m_bImmediate = false;
}

void CGameDataSetX::CreateImmediateInfo ( void )
{
	char szIni[] = "ini/immediate.ini";
	FILE* fp = fopen(szIni, "r");
	if (!fp)
		return;

	char szSection[_MAX_PATH] = "";
	char szLine[1024] = "";
	std::map<__int64, int>* pSet = NULL;
	while (EOF != fscanf(fp, "%s\n", szLine))
	{
		if (strlen(szLine) == 0 || szLine[0] == ';')
			continue;

		if (szLine[0] == '[')
		{
			std::map<__int64, int>* pNewSet = new (std::nothrow) std::map<__int64, int>;
			szLine[strlen(szLine)-1] = '\0';
			if (1 == sscanf(szLine, "[%s", szSection))
			{
				m_mapImmediate[szSection] = pNewSet;
				pSet = pNewSet;
			}
		}
		else
		{
			__int64 id = 0;
			if (1 == sscanf(szLine, "%I64u", &id))
				(*pSet)[id] = 0;
		}
	}
	fclose(fp);
}

void CGameDataSetX::DestroyImmediateInfo ( void )
{
	std::map<std::string, std::map<__int64, int>* >::iterator iter = m_mapImmediate.begin();
	while (iter != m_mapImmediate.end())
	{
		std::map<__int64, int>* pSet = iter->second;
		pSet->clear();
		delete pSet;
		iter ++;
	}
	m_mapImmediate.clear();
}

bool CGameDataSetX::IsImmediateRes ( const char* pszKind, __int64 id )
{
	if (!pszKind)
		return false;

	std::map<std::string, std::map<__int64, int>* >::iterator iter = m_mapImmediate.find(pszKind);
	if (iter == m_mapImmediate.end())
		return false;

	std::map<__int64, int>* pSet = iter->second;
	return pSet->find(id) != pSet->end();
}

void CGameDataSetX::SetTextureSize ( const OBJID* pId, int nAmount, DWORD dwWidth, DWORD dwHeight )
{
	for (int i = 0; i < nAmount; i++)
	{
		TEXTURE_SIZE& size = m_mapTextureSize[pId[i]];
		size.dwWidth	= dwWidth;
		size.dwHeight	= dwHeight;
	}

	for (MAP_3DTEXTUREEX::iterator iter = m_set3DTexture.begin(); iter != m_set3DTexture.end(); iter++)
	{
		C3DTextureInfo* pInfo = iter->second;
		if (!pInfo->p3DTexture)
			continue;
		OBJID id = iter->first;
		std::map<OBJID, TEXTURE_SIZE>::iterator iterSize = m_mapTextureSize.find(id);
		if (iterSize == m_mapTextureSize.end())
			continue;

		bool bReload = false;
		if (pInfo->p3DTexture->ResetSize(iterSize->second.dwWidth, iterSize->second.dwHeight, bReload))
			continue;
		if (!bReload)
			continue;
		CDataLoadReq* pReq = new (std::nothrow) CDataLoadReq(id, 0, DATALOAD_TEXTURE);
		if (pReq)
		{
			pReq->m_bReload = true;
			m_setLoadReq.push_back(pReq);
		}
	}
}

void CGameDataSetX::SetAniSize ( const char* pszFileName, const char* pszTitle, DWORD dwWidth, DWORD dwHeight )
{
	std::string strAni = pszFileName;
	strAni += pszTitle;
	TEXTURE_SIZE& size = m_mapAniSize[strAni];
	size.dwWidth	= dwWidth;
	size.dwHeight	= dwHeight;
}

void CDataLoadReq::Load ( void )
{
	::EnterCriticalSection(&csReadThread);
	IGameDataSet* pDataSet = ::GameDataSetQuery();
	CGameDataSetX* pSet = (CGameDataSetX*)pDataSet;
	switch (m_nType)
	{
	case DATALOAD_TEXTURE:
		m_p3DTexture = pSet->CreateNew3DTexture((OBJID)m_id, m_bReload);
		break;
	case DATALOAD_EFFECT:
		m_p3DEffect = pDataSet->CreateNew3DEffect((OBJID)m_id);
		break;
	case DATALOAD_MESH:
		m_p3DObj = pSet->CreateNew3DObj((OBJID)m_id, &m_p3DMotion);
		break;
	case DATALOAD_MOTION:
		m_p3DMotion = pSet->CreateNew3DMotion(m_id, m_strKind.c_str());
		break;
	}
	::LeaveCriticalSection(&csReadThread);
}
