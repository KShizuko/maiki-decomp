#pragma warning(disable:4786)
#include "3DGameMap.h"
#include "TerrainLayer.h"
#include "Interactivelayer.h"
#include "SurfaceLayer.h"
#include "SceneLayer.h"
#include "FloorLayer.h"
#include "SkyLayer.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "2DMapPuzzleObj.h"
#include "GameDataSet.h"
#include "InfoViewManager.h"
#include "Gamemsg.h"
#include "3DMagicMapItem.h"
#include "3DRoleData.h"
#include <map>
#include <string>
#include <new>
CGameMap g_objGameMap;
CGameMap::CGameMap()
{
	m_pRegionEffect = ::Game3DEffectCreate(NULL);
	MYASSERT(m_pRegionEffect);
	m_pSnow = ::Game3DEffectCreate(NULL);
	MYASSERT(m_pSnow);
	m_pBrume = ::Game3DEffectCreate(NULL);
	MYASSERT(m_pBrume);
	m_setMapLayer.clear();
	CTerrainLayer* pTerrainLayer =  CTerrainLayer::CreateNew();
	this->AddLayer(pTerrainLayer);
	CFloorLayer * pFloorLayer = CFloorLayer::CreateNew();
	this->AddLayer(pFloorLayer);
	CSurfaceLayer* pSurfaceLayer =  CSurfaceLayer::CreateNew();
	this->AddLayer(pSurfaceLayer);
	CInteractiveLayer* pInteractiveLayer = CInteractiveLayer::CreateNew();
	this->AddLayer(pInteractiveLayer);
	CSkyLayer * pSkyLayer = CSkyLayer::CreateNew();
	this->AddLayer(pSkyLayer);
	m_posView.x = 0;
	m_posView.y = 0;
	m_pCellInfo = NULL;
	m_idMap = ID_NONE;
	m_idDoc = ID_NONE;
	m_bShowMiniMap = true;
	m_posViewOffset.x = 0;
	m_posViewOffset.y = 0;
	m_bShowMapObjInfo = false;
	m_dwMapARGB = 0xffffffff;
	this->SetScale(_NORMAL_SCALE);
	this->CreateRegionData();
	m_setIndexLayerInfo.clear();
	m_mapCellLayer.clear();
	m_bShowRegionEffect = false;
	m_bShowGobalRegionEffect = false;
	m_bShowExp = true;
	m_dwTimeExpBegin = ::TimeGet();
	m_i64ShowExp = 0;
	m_bShowScreenInfo	=	false;
	m_bBrume = false;
	m_dwRegionShowTime = 0;
	m_nExpColor = 0;
	m_dwExpColor[0] = 0xff4bc862;
	m_dwExpColor[1] = 0xffffb400;
	m_dwExpColor[2] = 0xff004eff;
	m_dwExpColor[3] = 0xff000000;
	this->CreateRegionEffectInfo();
	this->SetPathRect(NULL);
	m_pAStar = new (std::nothrow) CAStar;
	m_pAStar->SetCheckFun(CGameMap::CheckAStarCell);
	memset(m_szMapName, 0, sizeof(m_szMapName));
	memset(m_szRegionName, 0, sizeof(m_szRegionName));
	memset(m_szRegionEffect, 0, sizeof(m_szRegionEffect));
	memset(m_szRegionDes, 0, sizeof(m_szRegionDes));
	m_dwVersion = 0;
	m_bShowCell = false;
}
static std::map<OBJID, GameMapFileInfo> s_setGameMapFile;
CGameMap::~CGameMap() { this->Destroy(); }
void CGameMap::Destroy()
{
	m_objCastleMapObjManager.Clear();
	m_setIndexLayerInfo.clear();
	m_mapCellLayer.clear();
	m_objTerrainEffectManager.Destroy();
	CMyBitmap::GameCameraDestroy();
	this->DestroyRegionData();
	this->ClearMapLayer();
	this->DestroyCell();
	this->DestroyRegionEffectInfo();
	if(m_pRegionEffect)
		m_pRegionEffect->Release();
	m_pRegionEffect = NULL;
	if(m_pSnow)
		m_pSnow->Release();
	m_pSnow = NULL;
	if(m_pBrume)
		m_pBrume->Release();
	m_pBrume = NULL;
	if(m_pAStar)
		delete m_pAStar;
	m_pAStar = NULL;
}
void CGameMap::Reset()
{
	m_objMagicEffectManager.Destroy();
	m_objItemManager.Destroy();
	m_objCastleMapObjManager.Clear();
	m_objTerrainObjManager.Destroy();
	m_objTerrainEffectManager.Destroy();
	this->ClearMapLayer();
	CTerrainLayer* pTerrainLayer =  CTerrainLayer::CreateNew();
	this->AddLayer(pTerrainLayer);
	CFloorLayer * pFloorLayer = CFloorLayer::CreateNew();
	this->AddLayer(pFloorLayer);
	CSurfaceLayer* pSurfaceLayer =  CSurfaceLayer::CreateNew();
	this->AddLayer(pSurfaceLayer);
	CInteractiveLayer* pInteractiveLayer = CInteractiveLayer::CreateNew();
	this->AddLayer(pInteractiveLayer);
	CSkyLayer * pSkyLayer = CSkyLayer::CreateNew();
	this->AddLayer(pSkyLayer);
	memset(m_szRegionName, 0, sizeof(m_szRegionName));
	m_dwRegionNameChangeBegin = ::TimeGet();
	m_setIndexLayerInfo.clear();
	m_mapCellLayer.clear();
	m_dwTimeRegionEffect = 0;
	this->ClearRegionEffect();
	s_setGameMapFile.clear();
}
void CGameMap::ClearMapLayer()
{
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		SAFE_DELETE (pLayer);
	}
	m_setMapLayer.clear();
}
void CGameMap::Show(BOOL bMapItemInfo)
{
	this->SetShowMapObjInfoFlag(bMapItemInfo);
	CMySize sizeScr = {m_nRealScreenWidth, m_nRealScreenHeight};
	CMyBitmap::GameCameraBuild(sizeScr);
	CMyPos posBgViewport;
	this->GetBgViewport(posBgViewport.x, posBgViewport.y);
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		if(pLayer)
		{
			pLayer->Show(posBgViewport);
		}
	}
	m_InfoViewManager.Show();
	m_InfoViewManager.Clear();
	g_objHero.ShowSynWarReport();
	this->ShowRegionName();
	this->ShowExp();
	g_objHero.m_objDiceManager.Show();
	if(m_objSceneEffect.IsEmpty()) this->ShowSnow();
	else m_objSceneEffect.Show();
	this->ShowBrume();
	sizeScr.iWidth = CMyBitmap::GetScreenWidth();
	sizeScr.iHeight = CMyBitmap::GetScreenHeight();
	CMyBitmap::ClearBuffer(true, false, 0x0);
	CMyBitmap::GameCameraBuild(sizeScr);
	this->ShowScreenInfo();
	if(m_bShowCell)
		this->ShowCell(1, 1, 1, 1);
}
void CGameMap::ProcessManager()
{
	m_objTerrainObjManager.Process();
	m_objItemManager.Process();
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(pLayer)
	{
		CMyPos posHero = g_objHero.GetAlignPos();
		int nAmount = pLayer->GetObjAmount();
		for(int i = nAmount-1; i >= 0; i --)
		{
			CMapObj * pObj = pLayer->GetObjByIndex(i);
			if(pObj && (pObj->GetObjType() == MAP_3DMAGICMAPITEM || pObj->GetObjType() == MAP_3DITEM || pObj->GetObjType() == MAP_2DITEM))
			{
				CMyPos posCell;
				pObj->GetPos(posCell);
				if(g_objGameMap.Outof9Block(posHero, posCell))
				{
					pLayer->DelObj(pObj, 1);
				}
			}
		}
	}
}
void CGameMap::Process(void* pInfo)
{
	m_objItemManager.ProcessFlagItem();
	m_objMagicEffectManager.Process();
	m_objTerrainEffectManager.Process();
	m_objSceneEffect.Process();
	m_objCastleMapObjManager.Process();
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		if(pLayer)
			pLayer->Process(NULL);
	}
	m_nRealScreenWidth = CMyBitmap::GetScreenWidth() * _NORMAL_SCALE / this->GetScale();
	m_nRealScreenHeight = CMyBitmap::GetScreenHeight() * _NORMAL_SCALE / this->GetScale();
}
void CGameMap::AddLayer(CMapLayer* pLayer, int nIndex)
{
	if(!pLayer)
		return;
	int nAmount = m_setMapLayer.size();
	if((nIndex < 0) || (nIndex >= nAmount))
	{
		m_setMapLayer.push_back(pLayer);
		return;
	}
	else
	{
		m_setMapLayer.insert(m_setMapLayer.begin()+nIndex, 1, pLayer);
	}
}
CTerrainLayer* CGameMap::GetTerrainLayer()
{
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		if(pLayer)
		{
			if(pLayer->GetType() == CMapLayer::LAYER_TERRAIN)
				return (CTerrainLayer*)pLayer;
		}
	}
	return NULL;
}
CInteractiveLayer* CGameMap::GetInteractiveLayer()
{
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		if(pLayer)
		{
			if(pLayer->GetType() == CMapLayer::LAYER_INTERACTIVE)
				return (CInteractiveLayer*)pLayer;
		}
	}
	return NULL;
}

CSkyLayer * CGameMap::GetSkyLayer()
{
	int nAmount = m_setMapLayer.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapLayer* pLayer = m_setMapLayer[i];
		if(pLayer)
		{
			if(pLayer->GetType() == CMapLayer::LAYER_SKY)
				return (CSkyLayer*)pLayer;
		}
	}
	return NULL;
}
void CGameMap::World2Cell(int iWorldX,int iWorldY,int& iCellX,int& iCellY)
{
	iWorldX	-=m_posOrigin.x;
	iWorldY	-=m_posOrigin.y;
	double dWorldX  =(double)iWorldX;
	double dWorldY  =(double)iWorldY;
	double dCellWidth   =(double)_CELL_WIDTH;
	double dCellHeight  =(double)_CELL_HEIGHT;
	double dTemp0   =(1.0*dWorldX)/(1.0*dCellWidth) + (1.0*dWorldY)/(1.0*dCellHeight);
	double dTemp1   =(1.0*dWorldY)/(1.0*dCellHeight) - (1.0*dWorldX)/(1.0*dCellWidth);
	iCellX  =Double2Int(dTemp0);
	iCellY  =Double2Int(dTemp1);
}
void CGameMap::World2Screen(int iWorldX,int iWorldY,int& iScrX,int& iScrY)
{
	iScrX	=iWorldX-m_posView.x;
	iScrY	=iWorldY-m_posView.y;
}
void CGameMap::Cell2World(int iCellX,int iCellY,int& iWorldX,int& iWorldY)
{
	iWorldX	=_CELL_WIDTH*(iCellX-iCellY)/2+m_posOrigin.x;
	iWorldY	=_CELL_HEIGHT*(iCellX+iCellY)/2+m_posOrigin.y;
}
void CGameMap::Cell2Screen(int iCellX,int iCellY,int& iScreenX,int& iScreenY)
{
	iScreenX = _CELL_WIDTH*(iCellX-iCellY)/2+m_posOrigin.x-m_posView.x;
	iScreenY = _CELL_HEIGHT*(iCellX+iCellY)/2+m_posOrigin.y-m_posView.y;
}
void CGameMap::Screen2World(int iScrX,int iScrY,int& iWorldX,int& iWorldY)
{
	iWorldX =   m_posView.x +  iScrX;
	iWorldY =   m_posView.y +  iScrY;
}
void CGameMap::Screen2Cell(int iScrX,int iScrY,int& iCellX,int& iCellY)
{
	int iWorldX,iWorldY;
	iWorldX	=iScrX+m_posView.x;
	iWorldY	=iScrY+m_posView.y;
	World2Cell(iWorldX,iWorldY,iCellX,iCellY);
	if(iCellX < 0)
		iCellX	=0;
	else if(iCellX >= this->m_sizeMap.iWidth)
		iCellX	=this->m_sizeMap.iWidth-1;
	if(iCellY <0)
		iCellY	=0;
	else if(iCellY >= this->m_sizeMap.iHeight)
		iCellY	=this->m_sizeMap.iHeight-1;
	return;
}
void CGameMap::GetMapSize(CMySize& infoSize)
{
	infoSize.iWidth =m_sizeMap.iWidth;
	infoSize.iHeight =m_sizeMap.iHeight;
}
void CGameMap::SetMapSize(CMySize infoSize)
{
	m_sizeMap.iWidth        =infoSize.iWidth;
	m_sizeMap.iHeight       =infoSize.iHeight;
	m_pAStar->SetMapSize(infoSize.iWidth, infoSize.iHeight);
	m_posOrigin.x	=_CELL_WIDTH*m_sizeMap.iWidth/2;
	m_posOrigin.y	=_CELL_HEIGHT/2;
	CMySize sizeBmp;
	this->GetMapSize(sizeBmp);
	CMyPos posCenter;
	posCenter.x         =m_sizeMap.iWidth*_CELL_WIDTH/2;
	posCenter.y         =m_sizeMap.iHeight*_CELL_HEIGHT/2;
	m_szieWorld.iWidth = m_sizeMap.iWidth * _CELL_WIDTH;
	m_szieWorld.iHeight = m_sizeMap.iHeight * _CELL_HEIGHT;
	this->CreateCell();
}
void CGameMap::GetViewPos(CMyPos& posShow)
{
	posShow = m_posView;
}
unsigned short* CGameMap::GetCell(int iPosX,int iPosY)
{
	if(iPosX >= m_sizeMap.iWidth)
		return NULL;
	if(iPosY >= m_sizeMap.iHeight)
		return NULL;
	if(iPosX < 0)
		return NULL;
	if(iPosY < 0)
		return NULL;
	if(!m_pCellInfo)
		return NULL;
	return m_pCellInfo+m_sizeMap.iWidth*iPosY+iPosX;
}
int  CGameMap::GetExitIndex(CMyPos posCell)
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(pLayer)
	{
		return pLayer->GetExitIndex(posCell);
	}
	return -1;
}
GameMapFileInfo* GetGameMapFile(OBJID idDoc)
{
	std::map<OBJID, GameMapFileInfo>::iterator it = s_setGameMapFile.find(idDoc);
	if(it != s_setGameMapFile.end())
		return &it->second;
	char szSection[256] = "";
	sprintf(szSection, "Map%u", idDoc);
	char szMapFile[256] = "";
	char szMapName[256] = "";
	if(!::IniStrGet("ini/GameMap.ini", szSection, "File", szMapFile))
		return NULL;
	if(!::IniStrGet("ini/GameMap.ini", szSection, "Name", szMapName))
		return NULL;
	int nSnow = 0;
	if(!::IniDataGet("ini/GameMap.ini", szSection, "Snow", nSnow))
		return NULL;
	int nRoleScale = 100;
	::IniDataGet("ini/GameMap.ini", szSection, "RoleScale", nRoleScale);
	int dwAlpha=255, dwRed=255, dwGreen=255, dwBlue=255;
	::IniDataGet("ini/GameMap.ini", szSection, "Alpha", dwAlpha);
	::IniDataGet("ini/GameMap.ini", szSection, "Red", dwRed);
	::IniDataGet("ini/GameMap.ini", szSection, "Green", dwGreen);
	::IniDataGet("ini/GameMap.ini", szSection, "Blue", dwBlue);
	int nSwitch = 0, dwDay = 0, dwNight = 0, dwNightFall = 0, dwDawn = 0;
	char szDaySound[256] = "";
	char szNightSound[256] = "";
	::IniDataGet("ini/GameMap.ini", szSection, "switch", nSwitch);
	::IniStrGet("ini/GameMap.ini", szSection, "daysound", szDaySound);
	::IniStrGet("ini/GameMap.ini", szSection, "nightsound", szNightSound);
	::IniColorGet("ini/GameMap.ini", szSection, "day", &dwDay);
	::IniColorGet("ini/GameMap.ini", szSection, "nightfall", &dwNightFall);
	::IniColorGet("ini/GameMap.ini", szSection, "night", &dwNight);
	::IniColorGet("ini/GameMap.ini", szSection, "dawn", &dwDawn);
	GameMapFileInfo info;
	info.idDoc		= idDoc;
	info.strFile	= szMapFile;
	info.strName	= szMapName;
	info.bSnow		= nSnow;
	info.dwColor	= (dwAlpha << 24) + (dwRed << 16) + (dwGreen << 8) + dwBlue;
	info.fRoleScale	= nRoleScale * 0.01f;
	info.bSwitch		= (BYTE)nSwitch;
	info.strDaySound	= szDaySound;
	info.strNightSound	= szNightSound;
	info.dwDay			= dwDay;
	info.dwNight		= dwNight;
	info.dwNightFall	= dwNightFall;
	info.dwDawn			= dwDawn;
	s_setGameMapFile[idDoc] = info;
	return &s_setGameMapFile[idDoc];
}
MapDocTypeInfo* CGameMap::GetFirstMapDocType()
{
	if(m_setMapDocType.size() > 1)
		return &m_setMapDocType[0];
	return NULL;
}
float g_fBaseScale = 0.75f;
BOOL CGameMap::Create(DWORD idDoc)
{
	GameMapFileInfo* pInfo = GetGameMapFile(idDoc);
	if(!pInfo)
	{
		::ErrorMsg("game map  id = %d load failed.", idDoc);
		return false;
	}
	g_fBaseScale = 0.75f * pInfo->fRoleScale;
	char szMapFile[256] = "";
	strcpy(szMapFile, pInfo->strFile.c_str());
	strcpy(m_szMapName, pInfo->strName.c_str());
	m_bSnow = pInfo->bSnow;
	CTerrainLayer* pTerrainLayer = this->GetTerrainLayer();
	if(pTerrainLayer)
		pTerrainLayer->SetPuzzleGrideSize(128);
	g_objGameMap.SetARGB(pInfo->dwColor);
	if (!this->LoadDataMap(szMapFile))
	{
		::ErrorMsg("game map %s load failed.", szMapFile);
		return false;
	}
	MapDocTypeInfo infoDocType = {idDoc, 0};
	m_setMapDocType.push_back(infoDocType);
	if(m_setMapDocType.size() > 2)
		m_setMapDocType.pop_front();
	g_objPlayerSet.DelAllPlayer(true);
	g_objHero.m_objBoothManager.Close();
	this->AddInteractiveObj(&g_objHero);
	int nAmount = g_objPlayerSet.GetPlayerAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if(pPlayer)
			this->AddInteractiveObj(pPlayer);
	}
	m_idDoc = idDoc;
	::PostCmd(CMD_CHANGE_MAP);
	g_objHero.LoadMusicInfo();
	GameDataSetQuery()->SetImmediateTime(10000);
	return true;
}
unsigned short CGameMap::AddIndexLayer(const CellLayerInfo& infoLayer)
{
	int nIndex = 0;
	for(VECTOR_INDEXLAYER::iterator it = m_setIndexLayerInfo.begin(); it != m_setIndexLayerInfo.end(); it++, nIndex++)
	{
		if(it->usTerrain == infoLayer.usTerrain && it->ucMask == infoLayer.ucMask && it->sAltitude == infoLayer.sAltitude)
			return (unsigned short)nIndex;
	}
	m_setIndexLayerInfo.insert(m_setIndexLayerInfo.end(), 1, infoLayer);
	return (unsigned short)nIndex;
}
BOOL CGameMap::LoadDataMap(char* pszFileName)
{
	if(!pszFileName)
		return false;
	FILE* fp = fopen(pszFileName, "rb");
	if(!fp)
		return false;
	this->Reset();
    this->DestroyCell();
	DWORD dwData;
	fread(&m_dwVersion, sizeof(DWORD), 1, fp);
	fread(&dwData, sizeof(DWORD), 1, fp);
	char szCurDir[_MAX_PATH] = "";
	char szFileName[_MAX_PATH] = "";
	char szFullFileName[_MAX_PATH] = "";
	GetCurrentDirectory(_MAX_PATH,szCurDir);
	fread(szFileName, sizeof(char), _MAX_PATH, fp);
	sprintf(szFullFileName, "%s\\%s", szCurDir, szFileName);
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(!pLayer)
		return false;
	pLayer->LoadPuzzle(szFullFileName);
	CMySize infoSize = {0, 0};
	fread(&infoSize.iWidth, sizeof(UINT), 1, fp);
	fread(&infoSize.iHeight, sizeof(UINT), 1, fp);
	this->SetMapSize(infoSize);
	int i, j;
	for(i = 0; i < infoSize.iHeight; i++)
	{
		DWORD dwCheckData = 0;
		for(j = 0; j < infoSize.iWidth; j++)
		{
			unsigned short* pCellInfo = g_objGameMap.GetCell(j, i);
			MYASSERT(pCellInfo);
			unsigned short usMask;
			CellLayerInfo infoLayer;
			fread(&usMask, sizeof(unsigned short), 1, fp);
			infoLayer.ucMask = (unsigned char)usMask;
			fread(&infoLayer.usTerrain, sizeof(unsigned short), 1, fp);
			fread(&infoLayer.sAltitude, sizeof(short), 1, fp);
			dwCheckData += usMask * (infoLayer.usTerrain+i+1) + (infoLayer.sAltitude+2)*(j+1+infoLayer.usTerrain);
			*pCellInfo = this->AddIndexLayer(infoLayer);
		}
		DWORD dwMapCheckData;
		fread(&dwMapCheckData, sizeof(DWORD), 1, fp);
		if(dwMapCheckData != dwCheckData)
			return false;
	}
	pLayer = this->GetTerrainLayer();
	if(pLayer)
	{
		pLayer->LoadDataPassage(fp);
	}
	CInteractiveLayer* pInteractiveLayer = this->GetInteractiveLayer();
	if(pInteractiveLayer)
	{
		pInteractiveLayer->LoadDataLayer(fp);
	}
	int nAmount;
	fread(&nAmount, sizeof(int), 1, fp);
	for(i = 0; i < nAmount; i++)
	{
		int nIndex, nType;
		fread(&nIndex, sizeof(int), 1, fp);
		fread(&nType, sizeof(int), 1, fp);
		switch(nType)
		{
		case CMapLayer::LAYER_SCENE:
			{
				CSceneLayer* pLayer = new (std::nothrow) CSceneLayer;
				if(!pLayer)
					return false;
				m_setMapLayer.insert(m_setMapLayer.begin()+nIndex,pLayer);
				pLayer->LoadDataLayer(fp);
			}
			break;
		}
	}
	fclose(fp);
	m_idDoc =1;
	return true;
}
BOOL CGameMap::IsPosVisible(CMyPos posCell, int nExtendSize )
{
	int nExtendX = nExtendSize*_CELL_WIDTH*_NORMAL_SCALE/this->GetScale();
	int nExtendY = nExtendSize*_CELL_HEIGHT*_NORMAL_SCALE/this->GetScale();
	CMyPos posWorld;
	this->Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
	CMyPos posView;
	this->Screen2World(CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()/2, posView.x, posView.y);
	posView.x -= m_nRealScreenWidth/2;
	posView.y -= m_nRealScreenHeight/2;
	if(posWorld.x >= posView.x - nExtendX && posWorld.y >= posView.y - nExtendY &&
		posWorld.x <= posView.x + m_nRealScreenWidth + nExtendX && posWorld.y <= posView.y + m_nRealScreenHeight + nExtendY)
		return true;
	return false;
}
void CGameMap::GetMapObjSize(CMySize& infoSize, CMapObj* pObj)
{
	if(!pObj)
	{
		infoSize.iWidth = 1;
		infoSize.iHeight = 1;
		return;
	}
	switch(pObj->GetObjType())
	{
	case MAP_TERRAIN_PART:
		{
			C2DMapTerrainObjPart* pTerrainObjPart =  (C2DMapTerrainObjPart*)pObj;
			if(pTerrainObjPart)
				pTerrainObjPart->GetBase(infoSize);
		}
		break;
	case MAP_COVER:
		{
			C2DMapCoverObj* pCoverObj =  (C2DMapCoverObj*)pObj;
			if(pCoverObj)
				pCoverObj->GetBase(infoSize);
		}
		break;
	case 20:
		pObj->GetBase(infoSize);
		break;
	default:
		{
			infoSize.iWidth = 1;
			infoSize.iHeight = 1;
		}
		break;
	}
}
void CGameMap::ResetViewPos()
{
	m_posViewOffset.x = 0;
	m_posViewOffset.y = 0;
}
void CGameMap::SetViewPos(CMyPos posView, BOOL bShiftViewPos, BOOL bBgLimit)
{
	CMyPos posPos;
	::MouseCheck(posPos.x, posPos.y);
	if(bShiftViewPos)
	{
		if(posPos.y <= 120)
		{
			m_posViewOffset.y -= 6 - posPos.y/20;
		}
		if(posPos.y >= CMyBitmap::GetScreenHeight()-170)
		{
			m_posViewOffset.y += 6 - (CMyBitmap::GetScreenHeight() - posPos.y - 50)/20;
		}
		if(posPos.x <= 120)
		{
			m_posViewOffset.x -= 6 - posPos.x/20;
		}
		if(posPos.x >= CMyBitmap::GetScreenWidth()-120)
		{
			m_posViewOffset.x += 6 - (CMyBitmap::GetScreenWidth()-posPos.x)/20;
		}
	}
	if(bBgLimit)
	{
		int nData = 356;
		nData = nData *  _NORMAL_SCALE / this->GetScale();
		if(m_posViewOffset.x > nData)
			m_posViewOffset.x = nData;
		if(m_posViewOffset.x < -nData)
			m_posViewOffset.x = -nData;
		nData = 192;
		nData = nData *  _NORMAL_SCALE / this->GetScale();
		if(m_posViewOffset.y > nData)
			m_posViewOffset.y = nData;
		nData = 172;
		nData = nData *  _NORMAL_SCALE / this->GetScale();
		if(m_posViewOffset.y < -nData)
			m_posViewOffset.y = -nData;
	}
	this->ProcessShakeEffect();
	this->ProcessScaleEffect();
	this->ProcessColorEffect();
	posView.x += m_posViewOffset.x;
	posView.y += m_posViewOffset.y;
	int iWorldX = posView.x;
	int iWorldY = posView.y;
	CMyPos posLimitBg, posLimitWorld;
	CMySize sizeBg;
	this->GetBgSize(sizeBg);
	posLimitBg.x = sizeBg.iWidth - CMyBitmap::GetScreenWidth() + (CMyBitmap::GetScreenWidth() - m_nRealScreenWidth)/2;
	posLimitBg.y = sizeBg.iHeight - CMyBitmap::GetScreenHeight() + (CMyBitmap::GetScreenHeight() - m_nRealScreenHeight)/2;
	this->Bg2World(posLimitBg.x, posLimitBg.y, posLimitWorld.x, posLimitWorld.y);
	UINT uBgWorldX, uBgWorldY;
	this->GetBgWorldPos(uBgWorldX, uBgWorldY);
	if(bBgLimit)
	{
		if(iWorldX > posLimitWorld.x)
			iWorldX = posLimitWorld.x;
		if(iWorldY > posLimitWorld.y)
			iWorldY = posLimitWorld.y;
		if(iWorldX < (int)uBgWorldX - (CMyBitmap::GetScreenWidth() - m_nRealScreenWidth)/2)
			iWorldX =uBgWorldX - (CMyBitmap::GetScreenWidth() - m_nRealScreenWidth)/2;
		if(iWorldY < (int)uBgWorldY - (CMyBitmap::GetScreenHeight() - m_nRealScreenHeight)/2)
			iWorldY =uBgWorldY - (CMyBitmap::GetScreenHeight() - m_nRealScreenHeight)/2;
	}
	m_posView.x = iWorldX;
	m_posView.y = iWorldY;
	this->SetCamera(m_posView);
}
void CGameMap::World2Bg	(int iWorldX, int iWorldY, int& iBgX, int& iBgY)
{
	UINT uBgWorldX, uBgWorldY;
	this->GetBgWorldPos(uBgWorldX, uBgWorldY);
	iBgX	=iWorldX-uBgWorldX;
	iBgY	=iWorldY-uBgWorldY;
}
void CGameMap::Bg2World	(int iBgX, int iBgY, int& iWorldX, int& iWorldY)
{
	UINT uBgWorldX, uBgWorldY;
	this->GetBgWorldPos(uBgWorldX, uBgWorldY);
	iWorldX	=uBgWorldX+iBgX;
	iWorldY	=uBgWorldY+iBgY;
}
void CGameMap::GetBgWorldPos(UINT &uWorldX,UINT &uWorldY)
{
	CMySize sizePuzzle;
	this->GetBgSize(sizePuzzle);
	uWorldX	=m_posOrigin.x-sizePuzzle.iWidth/2;
	uWorldY	=m_posOrigin.y+_CELL_HEIGHT*m_sizeMap.iHeight/2-sizePuzzle.iHeight/2;
	uWorldY	-=((m_sizeMap.iHeight+1)%2)*_CELL_HEIGHT/2;
}
void CGameMap::GetBgViewport(int& nViewportX, int& nViewportY)
{
	UINT uBgWorldX, uBgWorldY;
	this->GetBgWorldPos(uBgWorldX, uBgWorldY);
	nViewportX	=m_posView.x-uBgWorldX;
	nViewportY	=m_posView.y-uBgWorldY;
}
void CGameMap::GetBgSize(CMySize& infoSize)
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(pLayer)
		pLayer->GetPuzzleSize(infoSize);
	infoSize.iWidth = infoSize.iWidth * pLayer->GetPuzzleGrideSize() / CPuzzleBmp::GetNormalGrideSize();
	infoSize.iHeight = infoSize.iHeight * pLayer->GetPuzzleGrideSize() / CPuzzleBmp::GetNormalGrideSize();
}
int CGameMap::GetDirection(int x0,int y0,int x1,int y1)
{
	int Dir;
	long Tan[4]	={-241,-41,41,241};
	long DeltaX	=x1-x0;
	long DeltaY	=y1-y0;
	if(DeltaX==0)
	{
		if(DeltaY>0)
			Dir	=0;
		else
			Dir	=4;
	}
	else if(DeltaY==0)
	{
		if(DeltaX>0)
			Dir	=6;
		else
			Dir	=2;
	}
	else
	{
		int Flag=abs(DeltaX)/DeltaX;
		DeltaY	*=(100*Flag);
		int i;
		for(i=0;i<4;i++)
			Tan[i]	*=abs(DeltaX);
		for(i=0;i<3;i++)
			if(DeltaY>=Tan[i] && DeltaY<Tan[i+1])
				break;
			DeltaX=x1-x0;
			DeltaY=y1-y0;
			if(DeltaX>0)
			{
				if(i==0)			Dir	=5;
				else if(i==1)		Dir	=6;
				else if(i==2)		Dir	=7;
				else if(i==3)
				{
					if(DeltaY>0)	Dir	=0;
					else			Dir	=4;
				}
			}
			else
			{
				if(i==0)			Dir	=1;
				else if(i==1)		Dir	=2;
				else if(i==2)		Dir	=3;
				else if(i==3)
				{
					if(DeltaY>0)	Dir	=0;
					else			Dir	=4;
				}
			}
	}
	Dir	=(Dir+7)%8;
	return Dir;
}
int CGameMap::GetDistance(int x0,int y0,int x1,int y1,int size)
{
	if(size==2)
	{
		int Dir=GetDirection(x0,y0,x1,y1);
		MYASSERT (Dir>=0 && Dir<_MAX_DIRECTION);
		switch(Dir)
		{
		case 6:
		case 7:
		case 0:
			break;
		case 1:
		case 2:
			x0-=1;
			break;
		case 3:
			x0-=1;
			y0-=1;
			break;
		case 4:
		case 5:
			y0-=1;
			break;
		default:
			break;
		}
	}
	else if(size==3)
	{
		x0--;
		y0--;
		int Dir=GetDirection(x0,y0,x1,y1);
		x0+=_DELTA_X[Dir];
		y0+=_DELTA_Y[Dir];
	}
	long Value=(x0-x1)*(x0-x1)+(y0-y1)*(y0-y1);
	long i=1;
	while(1)
	{
		if(Value<(i*i))
			break;
		i++;
	}
	long a=(i-1)*(i-1);
	if((i*i-a) > (Value-a)*2)
		return int(i-1);
	else
		return int(i);
}
void CGameMap::SetCamera(CMyPos posView)
{
	int iWorldX = posView.x;
	int iWorldY = posView.y;
    UINT uBgWidth, uBgHeight;
	CMySize infoSize;
	this->GetBgSize(infoSize);
	uBgWidth = infoSize.iWidth;
	uBgHeight = infoSize.iHeight;
	UINT uBgWorldX, uBgWorldY;
	this->GetBgWorldPos(uBgWorldX, uBgWorldY);
	CMyPos posCamera;
	posCamera.x = iWorldX-uBgWorldX;
	posCamera.y = iWorldY-uBgWorldY;
	float fX, fZ;
	fX = (float)CMyBitmap::GetScreenWidth()/2 + (float)posCamera.x;
	fZ = (float)CMyBitmap::GetScreenHeight()/2 + (float)posCamera.y;
	CMyBitmap::GameCameraSet(fX, fZ, -1000.0f, 3);
}
void CGameMap::ApplyObjShow(CMapObj* pMapObj)
{
	if(!pMapObj)
		return;
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(!pLayer)
		return;
	pLayer->ApplyShow(pMapObj);
}
void CGameMap::AddInteractiveObj(CMapObj* pMapObj)
{
	if(!pMapObj)
		return;
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(!pLayer)
		return;
	pLayer->AddMapObj(pMapObj);
}
void CGameMap::DelInteractiveObj(CMapObj* pMapObj)
{
	if(!pMapObj)
		return;
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(!pLayer)
		return;
	pLayer->DelObj(pMapObj, 1);
}
void CGameMap::Sampling(DEQUE_CELL& setCell, CMyPos& posHighest, CMyPos posStart, CMyPos posEnd, int nHits)
{
	setCell.clear();
	vector<POINT> setPoint;
	this->DDALine(posStart.x, posStart.y, posEnd.x, posEnd.y, setPoint);
	int nHighestAltitude = -65535;
	int nAmount = setPoint.size();
	for(int i = 0; i < nAmount; i ++)
	{
		unsigned short* pCellInfo = this->GetCell(setPoint[i].x, setPoint[i].y);
		if(!pCellInfo)
			continue;
		setCell.push_back(pCellInfo);
		if(this->GetGroundAltitude(setPoint[i].x, setPoint[i].y) > nHighestAltitude)
		{
			posHighest.x = setPoint[i].x;
			posHighest.y = setPoint[i].y;
			nHighestAltitude = this->GetGroundAltitude(setPoint[i].x, setPoint[i].y);
		}
	}
	setPoint.clear();
}
void CGameMap::Mouse2Cell(int nMouseX, int nMouseY, int &nCellX, int &nCellY)
{
	CMyPos posMouse;
	posMouse.x = nMouseX;
	posMouse.y = nMouseY;
	int nDistX = (posMouse.x - CMyBitmap::GetScreenWidth()/2) * _NORMAL_SCALE / this->GetScale();
	int nDistY = (posMouse.y - CMyBitmap::GetScreenHeight()/2) * _NORMAL_SCALE / this->GetScale();
	posMouse.x = CMyBitmap::GetScreenWidth()/2 + nDistX;
	posMouse.y = CMyBitmap::GetScreenHeight()/2 + nDistY;
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(pLayer)
	{
		C2DMapTerrainObjPart* pObj = pLayer->Get2DFocusMapTerrainObjPart();
		if(pObj)
		{
			int nOffset;
			if(pObj->GetMouseOffset(posMouse, nOffset))
				posMouse.y +=  nOffset;
		}
	}
	this->Screen2Cell(posMouse.x, posMouse.y, nCellX, nCellY);
}
void CGameMap::DestroyCell()
{
	if(!m_pCellInfo)
		return;
	m_setIndexLayerInfo.clear();
	m_mapCellLayer.clear();
	delete[] m_pCellInfo;
	m_pCellInfo = NULL;
}
void CGameMap::CreateCell()
{
	DWORD dwAmount =  m_sizeMap.iWidth*m_sizeMap.iHeight;
	m_pCellInfo = new unsigned short[dwAmount];
	memset(m_pCellInfo, 0, dwAmount*sizeof(unsigned short));
	m_setIndexLayerInfo.clear();
	m_mapCellLayer.clear();
}
void CGameMap::AddMagicEffect(CMagicEffect* pEffect)
{
	if(pEffect)
		m_objMagicEffectManager.AddMagicEffect(pEffect);
}
void CGameMap::Add3DMapMagicItem(OBJID idType, OBJID id, CMyPos posCell)
{
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(pLayer)
	{
		int nAmount = pLayer->GetObjAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CMapObj* pObj = pLayer->GetObjByIndex(i);
			if(pObj && pObj->GetObjType() == MAP_3DMAGICMAPITEM)
			{
				C3DMagicMapItem* pItem = (C3DMagicMapItem*) pObj;
				if(pItem->GetID() ==  id)
				{
					return;
				}
			}
		}
		C3DMagicMapItem* pItem = C3DMagicMapItem::CreateNew(idType, id);
		if(pItem)
		{
			pItem->SetPos(posCell);
			pLayer->AddMapObj(pItem);
		}
	}
}
void CGameMap::SetARGB(DWORD dwARGB)
{
	ColorEffectInfo.dwOldColor = dwARGB;
	m_dwMapARGB = dwARGB;
}
BOOL CGameMap::Outof9Block(CMyPos posHero, CMyPos posTarget)
{
	if((abs(posHero.x - posTarget.x) > _BLOCK_SIZE) ||
		(abs(posHero.y - posTarget.y) > _BLOCK_SIZE))
		return true;
	return false;
}
void CGameMap::SetScale(int nScale, BOOL bScaleEx)
{
	if(!bScaleEx)
		m_nScale = nScale;
	else
		m_nScaleEx = nScale;
	ScaleEffectInfo.nOldScale = nScale;
	m_nRealScreenWidth = CMyBitmap::GetScreenWidth() * _NORMAL_SCALE / nScale;
	m_nRealScreenHeight = CMyBitmap::GetScreenHeight() * _NORMAL_SCALE / nScale;
}
int CGameMap::GetScale()
{
	if(g_objGameMap.IsMapTypeFlag400000())
		return m_nScaleEx;
	return m_nScale;
}
BOOL CGameMap::IsMapTypeFlag400000()
{
	return (this->GetType() >> 22) & 1;
}
void CGameMap::MapScaleShowPos(int& nX, int& nY)
{
	CMyPos posReference = {CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()/2};
	nX = posReference.x + (nX - posReference.x) * this->GetScale()/_NORMAL_SCALE;
	nY = posReference.y + (nY - posReference.y) * this->GetScale()/_NORMAL_SCALE;
}
void CGameMap::MapScaleMousePos(int& nX, int& nY)
{
	CMyPos posReference = {CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()/2};
	nX = posReference.x + (nX - posReference.x) * _NORMAL_SCALE / this->GetScale();
	nY = posReference.y + (nY - posReference.y) * _NORMAL_SCALE / this->GetScale();
}
void	CGameMap::SetID(OBJID idMap)
{
	if(m_idMap != idMap)
	{
		m_bShowGobalRegionEffect = true;
	}
	m_idMap = idMap;
	this->SelectRegionData();
	g_objGameMap.ProcessRegion(g_objHero.GetAlignPos());
}
OBJID	CGameMap::GetID()
{
	return m_idMap;
}
void	CGameMap::SetIDDoc(OBJID idMapDoc)
{
	m_idDoc = idMapDoc;
}
OBJID	CGameMap::GetIDDoc()
{
	return m_idDoc;
}
void	CGameMap::SetType(DWORD dwType)
{
	m_dwType = dwType;
	int nAmount = m_setMapDocType.size();
	if(nAmount)
	{
		if(m_setMapDocType[nAmount-1].idDoc == m_idDoc)
			m_setMapDocType[nAmount-1].dwType = dwType;
	}
}
DWORD	CGameMap::GetType()
{
	return m_dwType;
}
void	CGameMap::CreateRegionData()
{
	this->DestroyRegionData();

	const char szIniFile[] = "ini/Region.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", szIniFile);
		return;
	}
	while(true)
	{
		char szLine[1024] = "";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

		char szTitle[_MAX_STRING] = "";
		if (1 != sscanf(szLine, "[%s]", szTitle))
			continue;

		RegionInfo* pInfo = new (std::nothrow) RegionInfo;
		MYASSERT (pInfo);
		memset(pInfo, 0, sizeof(RegionInfo));
		BOOL bSucRead = true;
		bSucRead &= fscanf(fp, "MapID=%d\n", &pInfo->m_idMap);
		bSucRead &= fscanf(fp, "RegionType=%d\n", &pInfo->m_dwType);
		bSucRead &= fscanf(fp, "X=%d\n", &pInfo->m_posCell.x);
		bSucRead &= fscanf(fp, "Y=%d\n", &pInfo->m_posCell.y);
		bSucRead &= fscanf(fp, "Cx=%d\n", &pInfo->m_dwCx);
		bSucRead &= fscanf(fp, "Cy=%d\n", &pInfo->m_dwCy);
		bSucRead &= fscanf(fp, "Effect=%s\n", pInfo->m_szString[0]);
		bSucRead &= fscanf(fp, "RegionName=%s\n", pInfo->m_szString[1]);
		bSucRead &= fscanf(fp, "Ncolor=%d\n", &pInfo->m_nNColor);
		bSucRead &= fscanf(fp, "NshowType=%d\n", &pInfo->m_nNShowType);
		bSucRead &= fscanf(fp, "RegionDes=%s\n", pInfo->m_szString[2]);
		bSucRead &= fscanf(fp, "Dcolor=%d\n", &pInfo->m_nDColor);
		bSucRead &= fscanf(fp, "DshowPos=%d\n", &pInfo->m_nDShowPos);
		bSucRead &= fscanf(fp, "DshowType=%d\n", &pInfo->m_nDShowType);
		bSucRead &= fscanf(fp, "DAccess=%d\n", &pInfo->m_nDAccess);
		if(0 == fscanf(fp, "ShowTime=%d\n", &pInfo->m_nShowTime))
			pInfo->m_nShowTime = 2000;
		if(0 == fscanf(fp, "Pri=%d\n", &pInfo->m_nPri))
			pInfo->m_nPri = 0;
		if(0 == fscanf(fp, "Notice=%s\n", pInfo->m_szString[3]))
			memset(pInfo->m_szString[3], 0, sizeof(pInfo->m_szString[3]));

		if (!bSucRead)
		{
			::ErrorOut("error data: %s of %s", szTitle, szIniFile);
			break;
		}
		m_setRegionData.push_back(pInfo);
	}

	fclose(fp);
}
void	CGameMap::DestroyRegionData()
{
	int nAmount = m_setRegionData.size();
	for(int i = 0; i < nAmount; i ++)
	{
		RegionInfo* pInfo = m_setRegionData[i];
		if(pInfo) delete pInfo;
	}
	m_setRegionData.clear();
}
void	CGameMap::SelectRegionData()
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	MYASSERT(pLayer);
	pLayer->ClearRegion();
	int nAmount = m_setRegionData.size();
	for(int i = 0; i < nAmount; i ++)
	{
		RegionInfo* pInfo = m_setRegionData[i];
		if(pInfo && pInfo->m_idMap == m_idMap)
		{
			C2DMapRegion* pRegion = C2DMapRegion::CreateNew(pInfo);
			if(pRegion)
			{
				pLayer->AddRegion(pRegion);
			}
		}
	}
}
void	CGameMap::BeginShakeEffect(int nEffectType)
{
	ShakeEffectInfo.dwFrameAmount = 60;
	ShakeEffectInfo.dwTimeBegin = ::TimeGet();
	ShakeEffectInfo.dwFrameInterval = 50;
	ShakeEffectInfo.dwSwing = 8;
	ShakeEffectInfo.bOn = true;
}
void	CGameMap::BeginScaleEffect(int nEffectType)
{
	if(!ScaleEffectInfo.bOn)
		ScaleEffectInfo.nOldScale = this->GetScale();
	ScaleEffectInfo.dwFrameAmount = 30;
	ScaleEffectInfo.dwTimeBegin = ::TimeGet();
	ScaleEffectInfo.dwFrameInterval = 150;
	ScaleEffectInfo.dwSwing = 64;
	ScaleEffectInfo.bOn = true;
}
void	CGameMap::BeginColorEffect(int nEffectType)
{
	if(!ColorEffectInfo.bOn)
		ColorEffectInfo.dwOldColor = m_dwMapARGB;
	ColorEffectInfo.bRed = (ColorEffectInfo.dwOldColor&0x00ffffff)>>16;
	ColorEffectInfo.bGreen = (ColorEffectInfo.dwOldColor&0x0000ffff)>>8;
	ColorEffectInfo.bBlue = ColorEffectInfo.dwOldColor&0x000000ff;
	ColorEffectInfo.bRedE = 0x22;
	ColorEffectInfo.bGreenE = 0x22;
	ColorEffectInfo.bBlueE = 0x22;
	ColorEffectInfo.bOn = true;
	ColorEffectInfo.dwChangeDuration = 2000;
	ColorEffectInfo.dwChangeBackDuration = 2000;
	ColorEffectInfo.dwDuration	= 2000;
	ColorEffectInfo.dwTimeBegin = ::TimeGet();
}
void	CGameMap::ProcessShakeEffect()
{
	if(!ShakeEffectInfo.bOn)
		return;
	DWORD dwFrameIndex = (::TimeGet() - ShakeEffectInfo.dwTimeBegin) / ShakeEffectInfo.dwFrameInterval;
	if(dwFrameIndex > ShakeEffectInfo.dwFrameAmount)
	{
		ShakeEffectInfo.bOn = false;
		m_posViewOffset.y = 0;
		m_posViewOffset.x = 0;
		return;
	}
	switch(dwFrameIndex%4)
	{
	case  0:
		m_posViewOffset.x -= ShakeEffectInfo.dwSwing;
		break;
	case 1:
		m_posViewOffset.x += ShakeEffectInfo.dwSwing;
		break;
	case 2:
		m_posViewOffset.y -= ShakeEffectInfo.dwSwing;
		break;
	case 3:
		m_posViewOffset.y += ShakeEffectInfo.dwSwing;
		break;
	}
}
void	CGameMap::ProcessScaleEffect()
{
	if(!ScaleEffectInfo.bOn)
		return;
	DWORD dwTimePass = ::TimeGet() - ScaleEffectInfo.dwTimeBegin;
	DWORD dwFrameIndex = dwTimePass / ScaleEffectInfo.dwFrameInterval;
	if(dwFrameIndex > ScaleEffectInfo.dwFrameAmount)
	{
		ScaleEffectInfo.bOn = false;
		this->SetScale(ScaleEffectInfo.nOldScale);
		return;
	}
	int nScaleOffset = ScaleEffectInfo.dwSwing * (dwTimePass - dwFrameIndex * ScaleEffectInfo.dwFrameInterval) / ScaleEffectInfo.dwFrameInterval;
	if(dwFrameIndex%2 == 0)
		m_nScale = _NORMAL_SCALE + nScaleOffset;
	else
		m_nScale = _NORMAL_SCALE + (ScaleEffectInfo.dwSwing - nScaleOffset);
}
void	CGameMap::ProcessColorEffect()
{
	if(!ColorEffectInfo.bOn)
		return;
	DWORD dwTimePass = ::TimeGet() - ColorEffectInfo.dwTimeBegin;
	if(dwTimePass > ColorEffectInfo.dwChangeDuration + ColorEffectInfo.dwDuration + ColorEffectInfo.dwChangeBackDuration)
	{
		m_dwMapARGB = ColorEffectInfo.dwOldColor;
		ColorEffectInfo.bOn = false;
		return;
	}
	if(dwTimePass < ColorEffectInfo.dwChangeDuration)
	{
		DWORD dwCurrentR = ColorEffectInfo.bRed + (ColorEffectInfo.bRedE - ColorEffectInfo.bRed)*(int)dwTimePass/(int)ColorEffectInfo.dwChangeDuration;
		DWORD bCurrentG = ColorEffectInfo.bGreen + (ColorEffectInfo.bGreenE - ColorEffectInfo.bGreen)*(int)dwTimePass/(int)ColorEffectInfo.dwChangeDuration;
		DWORD bCurrentB = ColorEffectInfo.bBlue + (ColorEffectInfo.bBlueE - ColorEffectInfo.bBlue)*(int)dwTimePass/(int)ColorEffectInfo.dwChangeDuration;
		DWORD dwCurrentColor = ColorEffectInfo.dwOldColor & 0xff000000 + (dwCurrentR<<16) + (bCurrentG<<8) + bCurrentB;
		m_dwMapARGB = dwCurrentColor;
	}
	else if(dwTimePass < ColorEffectInfo.dwChangeDuration + ColorEffectInfo.dwDuration)
	{
		DWORD dwCurrentColor = ColorEffectInfo.dwOldColor & 0xff000000 + (ColorEffectInfo.bRedE<<16) + (ColorEffectInfo.bGreenE<<8) + ColorEffectInfo.bBlueE;
		m_dwMapARGB = dwCurrentColor;
	}
	else
	{
		DWORD dwMyTimePass = dwTimePass - ColorEffectInfo.dwChangeDuration - ColorEffectInfo.dwDuration;
		DWORD dwCurrentR = ColorEffectInfo.bRedE - (ColorEffectInfo.bRedE - ColorEffectInfo.bRed)*(int)dwMyTimePass/(int)ColorEffectInfo.dwChangeBackDuration;
		DWORD bCurrentG = ColorEffectInfo.bGreenE - (ColorEffectInfo.bGreenE - ColorEffectInfo.bGreen)*(int)dwMyTimePass/(int)ColorEffectInfo.dwChangeBackDuration;
		DWORD bCurrentB = ColorEffectInfo.bBlueE - (ColorEffectInfo.bBlueE - ColorEffectInfo.bBlue)*(int)dwMyTimePass/(int)ColorEffectInfo.dwChangeBackDuration;
		DWORD dwCurrentColor = ColorEffectInfo.dwOldColor & 0xff000000 + (dwCurrentR<<16) + (bCurrentG<<8) + bCurrentB;
		m_dwMapARGB = dwCurrentColor;
	}
}
void CGameMap::LastMapMagicItem(OBJID id)
{
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(pLayer)
	{
		int nAmount = pLayer->GetObjAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CMapObj* pObj = pLayer->GetObjByIndex(i);
			if(pObj && pObj->GetObjType() == MAP_3DMAGICMAPITEM)
			{
				C3DMagicMapItem* pItem = (C3DMagicMapItem*) pObj;
				if(pItem->GetID() ==  id)
				{
					pItem->Last();
				}
			}
		}
	}
}
void CGameMap::EndMapMagicItem(OBJID id)
{
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if(pLayer)
	{
		int nAmount = pLayer->GetObjAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CMapObj* pObj = pLayer->GetObjByIndex(i);
			if(pObj && pObj->GetObjType() == MAP_3DMAGICMAPITEM)
			{
				C3DMagicMapItem* pItem = (C3DMagicMapItem*) pObj;
				if(pItem->GetID() ==  id)
				{
					pItem->End();
				}
			}
		}
	}
}
void CGameMap::SetShowExpFlag(BOOL bShow)
{
	if(m_bShowExp != bShow)
		m_i64OldExp = g_objHero.GetExp();
	m_bShowExp = bShow;
}
void CGameMap::ShowExp()
{
	DWORD dwColor = m_dwExpColor[m_nExpColor];
	char szFont[64] = "";
	strcpy(szFont, GameDataSetQuery()->GetStr(50000));
	__int64 i64Exp			= g_objHero.GetExp();
	__int64 i64ExpNextLevel	= g_objHero.GetNextLevelExp(0, (int)g_objHero.GetLev());
	CMyPos posShow = {50, CMyBitmap::GetScreenHeight()-110};
	if(i64ExpNextLevel == 0)
	{
		if(m_bShowExp)
			CMyBitmap::ShowString(posShow.x, posShow.y, dwColor, GameDataSetQuery()->GetStr(100138), szFont, 18, true);
		return;
	}
	double dRate			= (double)i64Exp/(double)i64ExpNextLevel*100.0;
	char szRate[256] = "";
	OBJID idStr = 100135;
	sprintf(szRate,GameDataSetQuery()->GetStr(idStr),dRate);

	if(m_bShowExp)
	{
		if(g_objHero.TestStatus(USERSTATUS_DARKNESS))
		{
			CMyBitmap::ShowString(posShow.x, posShow.y, dwColor, GameDataSetQuery()->GetStr(127012), szFont, 18, true);
			return;
		}
		CMyBitmap::ShowString(posShow.x, posShow.y, dwColor, szRate, szFont, 18, true);
	}

	int nShowX = 60 + strlen(szRate)*9;
	if(m_bShowExp && m_i64ShowExp > 0 && (::TimeGet() - m_dwTimeExpBegin) < 2000)
	{
		char szExp[64] = "";
		sprintf(szExp, "+%I64d", m_i64ShowExp);

		CMyBitmap::ShowString(nShowX, posShow.y, dwColor, szExp, szFont, 18, true);
	}
}
OBJID CGameMap::Get3DMapItem(CMyPos posCell)
{
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	MYASSERT(pLayer);
	return pLayer->Get3DMapItem(posCell);
}
void CGameMap::SetShowExp(__int64 i64Exp)
{
	m_dwTimeExpBegin	= ::TimeGet();
	m_i64ShowExp		= i64Exp;
}
void	CGameMap::DDALine(int x0, int y0, int x1, int y1, vector<POINT>& vctPoint)
{
	vctPoint.clear();
	if (x0 == x1 && y0 == y1)
		return;

	int dx = x1 - x0;
	int dy = y1 - y0;
	int abs_dx = abs(dx);
	int abs_dy = abs(dy);
	int flag_dx = dx>0 ? 1:-1;
	int flag_dy = dy>0 ? 1:-1;
	if(abs_dx > abs_dy)
	{
		if(dx > 0)
		{
			for(int i = x0 + 1; i <= x1; i ++)
			{
				POINT point;
				point.x = i;
				point.y = y0 + (dy * (i - x0) * 2 + abs_dx*flag_dy) / (abs_dx * 2);
				vctPoint.push_back(point);
			}
		}
		else if(dx < 0)
		{
			for(int i = x0 - 1; i >= x1; i --)
			{
				POINT point;
				point.x = i;
				point.y = y0 + (dy * (x0 - i) * 2 + abs_dx*flag_dy) / (abs_dx * 2);
				vctPoint.push_back(point);
			}
		}
	}
	else
	{
		if(dy > 0)
		{
			for(int i = y0 + 1; i <= y1; i ++)
			{
				POINT point;
				point.y = i;
				point.x = x0 + (dx * (i - y0) * 2 + abs_dy*flag_dx) / (abs_dy * 2);
				int nAmount = vctPoint.size();
				vctPoint.push_back(point);
			}
		}
		else if(dy < 0)
		{
			for(int i = y0 - 1; i >= y1; i --)
			{
				POINT point;
				point.y = i;
				point.x = x0 + (dx * (y0 - i) * 2 + abs_dy*flag_dx) / (abs_dy * 2);
				vctPoint.push_back(point);
			}
		}
	}
}
BOOL CGameMap::TestRegionType(CMyPos posCell, DWORD dwMask)
{
	DWORD dwType = 0;
	DWORD dwPri = 0;
	int nAmount = m_setRegionData.size();
	for(int i = 0; i < nAmount; i ++)
	{
		RegionInfo* pInfo = m_setRegionData[i];
		if(!pInfo)
			continue;
		if(pInfo->m_idMap == m_idDoc &&
			posCell.x >= pInfo->m_posCell.x &&
			posCell.y >= pInfo->m_posCell.y &&
			posCell.x <= pInfo->m_posCell.x + pInfo->m_dwCx &&
			posCell.y <= pInfo->m_posCell.y + pInfo->m_dwCy)
		{
			if((DWORD)pInfo->m_nPri > dwPri)
			{
				dwType = pInfo->m_dwType;
				dwPri = pInfo->m_nPri;
			}
			else if((DWORD)pInfo->m_nPri == dwPri && pInfo->m_dwType > dwType)
			{
				dwType = pInfo->m_dwType;
			}
		}
	}
	return (dwType & dwMask) != 0;
}
BOOL CGameMap::IsNotFlag200000()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(this->GetType() & 0x200000)
		return false;
	return !this->TestRegionType(posHero, 0x200000);
}
BOOL CGameMap::IsPkRegion()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	return !this->TestRegionType(posHero, 0x08);
}
BOOL CGameMap::IsNotMapTypeFlag100000()
{
	return (~this->GetType() >> 20) & 1;
}
BOOL CGameMap::IsNotRegionFlag400000()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(this->TestRegionType(posHero, 0x400000))
		return false;
	return (~this->GetType() >> 26) & 1;
}
BOOL CGameMap::IsRegionFlag1()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	return this->TestRegionType(posHero, 0x01) != 0;
}
BOOL CGameMap::IsNotMapTypeFlag40000000()
{
	return (~this->GetType() >> 30) & 1;
}
BOOL CGameMap::IsMapTypeFlag8000000()
{
	return (this->GetType() >> 27) & 1;
}
BOOL CGameMap::IsMapTypeFlag10000000()
{
	return (this->GetType() >> 28) & 1;
}
BOOL CGameMap::IsRegionFlag80()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	return this->IsRegionFlag80(posHero);
}
BOOL CGameMap::IsRegionFlag80(CMyPos posCell)
{
	if(this->TestRegionType(posCell, 0x80))
		return true;
	return (this->GetType() & 0xff) >> 4 & 1;
}
BOOL CGameMap::IsRegionFlag2000()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(this->TestRegionType(posHero, 0x2000))
		return true;
	return this->GetType() >> 15 & 1;
}
BOOL CGameMap::IsRegionFlag40()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(this->TestRegionType(posHero, 0x40))
		return false;
	return (~this->GetType() >> 16) & 1;
}
bool CGameMap::CreateRegionEffectInfo()
{
	const char szIniFile[] = "ini/RegionWeather.ini";
	FILE* fp = fopen(szIniFile, "r");
	if (!fp)
	{
		::ErrorOut("error on open %s.", szIniFile);
		return false;
	}
	RegionEffectInfo RegionEffect;
	int nIndex = 0;
	while (true)
	{
		int nReturn = fscanf(fp, "%u %u %u %u %u %u %s %s %u\n",
			&RegionEffect.idMap,
			&RegionEffect.nRegionType,
			&RegionEffect.nX,
			&RegionEffect.nY,
			&RegionEffect.nW,
			&RegionEffect.nH,
			RegionEffect.szEffect[0],
			RegionEffect.szEffect[1],
			&RegionEffect.nDelayTime
			);
		if(nReturn == EOF)
			break;
		else if(nReturn != 9)
		{
			::ErrorMsg("invalid line found in %s.", szIniFile);
			return false;
		}
		RegionEffect.nIndex = nIndex;
		RegionEffectInfo* pInfo = new (std::nothrow) RegionEffectInfo;
		MYASSERT(pInfo);
		memcpy(pInfo, &RegionEffect, sizeof(RegionEffectInfo));

		m_setRegionEffect.push_back(pInfo);
		nIndex++;
	}

	fclose(fp);
	return true;
}
void CGameMap::DestroyRegionEffectInfo()
{
	int nAmount = m_setRegionEffect.size();
	for(int i=0 ;i<nAmount; i++)
	{
		RegionEffectInfo* pInfo = m_setRegionEffect[i];
		if(pInfo) delete pInfo;
	}
	m_setRegionEffect.clear();
}
int CGameMap::GetRegionEffectInfo(CMyPos posCell)
{
	for(int i=0;i<(int)m_setRegionEffect.size();i++)
	{
		RegionEffectInfo* pInfo = m_setRegionEffect[i];
		if (pInfo && pInfo->idMap == this->GetID())
		{
			if((pInfo->nRegionType == 2
				&& posCell.x >= pInfo->nX && posCell.x < (pInfo->nX + pInfo->nW)
				&& posCell.y >= pInfo->nY && posCell.y < (pInfo->nY + pInfo->nH))
				||(pInfo->nRegionType == 1))
				return pInfo->nIndex;
		}
	}
	return -1;
}
void CGameMap::ProcessRegionEffect(CMyPos posCell)
{
	int nIndex = this->GetRegionEffectInfo(posCell);
	if (nIndex == m_nCurRegionEffectIndex)
		return;
	if (m_setRegionEffect.size() <=0)
		return;
	else if (nIndex == -1 && m_nCurRegionEffectIndex != -1)
	{
		RegionEffectInfo* pInfo = m_setRegionEffect[m_nCurRegionEffectIndex];
		if (pInfo == NULL)
			return;
		if (m_dwTimeRegionEffect  == 0)
			m_dwTimeRegionEffect = ::TimeGet();
		if (::TimeGet() - m_dwTimeRegionEffect > (DWORD)pInfo->nDelayTime)
		{
			m_pSnow->Clear();
			m_nCurRegionEffectIndex = -1;
			m_dwTimeRegionEffect = 0;
		}
	}
	else if(nIndex != -1 &&  nIndex  != m_nCurRegionEffectIndex)
	{
		RegionEffectInfo* pInfo = m_setRegionEffect[nIndex];
		if (pInfo == NULL)
			return;
		if (m_dwTimeRegionEffect == 0)
			m_dwTimeRegionEffect = ::TimeGet();
		else if (::TimeGet() - m_dwTimeRegionEffect >= (DWORD)pInfo->nDelayTime)
		{
			if (m_nCurRegionEffectIndex != -1)
			{
				m_pSnow->Clear();
				m_dwTimeRegionEffect = 0;
				m_nCurRegionEffectIndex = -1;
				return;
			}
			m_nCurRegionEffectIndex = nIndex;
			m_dwTimeRegionEffect = 0;

			if (pInfo->szEffect[1] && strlen(pInfo->szEffect[1]) > 0)
				m_pSnow->Add(pInfo->szEffect[0]);
			else
				return;
			if (pInfo->szEffect[1] && strlen(pInfo->szEffect[1]) > 0)
				m_pSnow->Add(pInfo->szEffect[1]);

			CMyPos posBg, posWorld;
			this->Screen2World(0, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
			this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			m_posSnow[0] = posBg;
			m_posSnow[2].x = posBg.x;
			m_posSnow[2].y = posBg.y + CMyBitmap::GetScreenHeight();

			this->Screen2World(CMyBitmap::GetScreenWidth(), CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
			this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
			m_posSnow[1] = posBg;
			m_posSnow[3].x = posBg.x;
			m_posSnow[3].y = posBg.y + CMyBitmap::GetScreenHeight();
		}
	}
}
void CGameMap::ClearRegionEffect()
{
	m_pSnow->Clear();
	m_nCurRegionEffectIndex = -1;
}
void CGameMap::ShowSnow()
{
	g_objGameMap.ProcessRegionEffect(g_objHero.GetAlignPos());

	if (m_nCurRegionEffectIndex == -1)
		return;
	CMyPos posBgCenter, posWorldCenter;

	this->Screen2World(CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()-100, posWorldCenter.x, posWorldCenter.y);
	this->World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);
	enum{_NONE_OUT = 0, _POS0_OUT = 1, _POS1_OUT = 2, _POS12_OUT = 3,
			_POS0_OUT_Y = 4, _POS2_OUT_Y = 5, POS02_OUT = 6};

	int nWhitchIsOutX = 	_NONE_OUT;
	int nWhitchIsOutY = 	_NONE_OUT;

	if(abs(posBgCenter.x - m_posSnow[0].x) > CMyBitmap::GetScreenWidth())
		nWhitchIsOutX = _POS0_OUT;
	if(abs(posBgCenter.x - m_posSnow[1].x) > CMyBitmap::GetScreenWidth())
	{
		if(nWhitchIsOutX == _POS0_OUT)
			nWhitchIsOutX = _POS12_OUT;
		else
			nWhitchIsOutX = _POS1_OUT;
	}
	if(abs(posBgCenter.y - m_posSnow[0].y) > CMyBitmap::GetScreenHeight())
		nWhitchIsOutY = _POS0_OUT_Y;
	if(abs(posBgCenter.y - m_posSnow[2].y) > CMyBitmap::GetScreenHeight())
	{
		if(nWhitchIsOutY == _POS0_OUT_Y)
			nWhitchIsOutY = POS02_OUT;
		else
			nWhitchIsOutY = _POS2_OUT_Y;
	}

	if(nWhitchIsOutX == _POS12_OUT || nWhitchIsOutY == POS02_OUT)
	{
		CMyPos posBg, posWorld;
		this->Screen2World(0-20, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posSnow[0] = posBg;
		m_posSnow[2].x = posBg.x;
		m_posSnow[2].y = posBg.y + CMyBitmap::GetScreenHeight();
		this->Screen2World(CMyBitmap::GetScreenWidth()+20, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posSnow[1] = posBg;
		m_posSnow[3].x = posBg.x;
		m_posSnow[3].y = posBg.y + CMyBitmap::GetScreenHeight();
	}
	if(nWhitchIsOutX == _POS0_OUT)
	{
		m_posSnow[0].x = m_posSnow[1].x + CMyBitmap::GetScreenWidth();
		if(abs(posBgCenter.x - m_posSnow[0].x) > CMyBitmap::GetScreenWidth())
			m_posSnow[0].x = m_posSnow[1].x - CMyBitmap::GetScreenWidth();
		m_posSnow[2].x = m_posSnow[0].x;
	}
	if(nWhitchIsOutX == _POS1_OUT)
	{
		m_posSnow[1].x = m_posSnow[0].x + CMyBitmap::GetScreenWidth();
		if(abs(posBgCenter.x - m_posSnow[1].x) > CMyBitmap::GetScreenWidth())
			m_posSnow[1].x = m_posSnow[0].x - CMyBitmap::GetScreenWidth();
		m_posSnow[3].x = m_posSnow[1].x;
	}

	if(nWhitchIsOutY == _POS0_OUT_Y)
	{
		m_posSnow[0].y = m_posSnow[2].y + CMyBitmap::GetScreenHeight();
		if(abs(posBgCenter.y - m_posSnow[0].y) > CMyBitmap::GetScreenHeight())
			m_posSnow[0].y = m_posSnow[2].y - CMyBitmap::GetScreenHeight();
		m_posSnow[1].y = m_posSnow[0].y;
	}
	if(nWhitchIsOutY == _POS2_OUT_Y)
	{
		m_posSnow[2].y = m_posSnow[0].y + CMyBitmap::GetScreenHeight();
		if(abs(posBgCenter.y - m_posSnow[2].y) > CMyBitmap::GetScreenHeight())
			m_posSnow[2].y = m_posSnow[0].y - CMyBitmap::GetScreenHeight();
		m_posSnow[3].y = m_posSnow[2].y;
	}

	m_pSnow->Process();
	m_pSnow->Show(m_posSnow[0]);
	m_pSnow->Show(m_posSnow[1]);
	m_pSnow->Show(m_posSnow[2]);
	m_pSnow->Show(m_posSnow[3]);
}
void	CGameMap::ShowScreenInfo()
{
	if(!m_bShowScreenInfo)
		return;
	char szTemp[256];
	CMyPos	posHero, posAlign;
	g_objHero.GetPos(posHero);
	posAlign = g_objHero.GetAlignPos();
	sprintf(szTemp, "Hero坐标:%03d_%03d, 对齐坐标:%03d_%03d", posHero.x, posHero.y, posAlign.x, posAlign.y);
	CMyBitmap::ShowString(10, 10, 0xffffffff, szTemp);

	int nStep = __max(abs(posAlign.x - posHero.x), abs(posAlign.y - posHero.y));
	if(nStep > 255)
		nStep = 255;
	char szTemp1[600] = "";
	for(int i = 0; i < nStep; i ++)
		strcat(szTemp1, "－");
	if(nStep <= 1)
		CMyBitmap::ShowString(10, 30, 0xffffffff, szTemp1);
	else if(nStep <= 2)
		CMyBitmap::ShowString(10, 30, 0xff00ff00, szTemp1);
	else if(nStep <= 3)
		CMyBitmap::ShowString(10, 30, 0xffff0000, szTemp1);
	else
		CMyBitmap::ShowString(10, 30, 0xff000000, szTemp1);
}
void CGameMap::ShowBrume()
{
	if(!m_bBrume)
		return;
	CMyBitmap::ClearBuffer(true, false, 0);
	static 	BOOL m_bInitDandelion = false;
	if(!m_bInitDandelion)
	{
		m_pBrume->Add("brume");
		m_pBrume->Add("brume");
		m_bInitDandelion = true;
		CMyPos posBg, posWorld;
		this->Screen2World(0, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posBrume[0] = posBg;
		m_posBrume[2].x = posBg.x;
		m_posBrume[2].y = posBg.y + CMyBitmap::GetScreenHeight();

		this->Screen2World(CMyBitmap::GetScreenWidth(), CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posBrume[1] = posBg;
		m_posBrume[3].x = posBg.x;
		m_posBrume[3].y = posBg.y + CMyBitmap::GetScreenHeight();
	}
	CMyPos posBgCenter, posWorldCenter;

	this->Screen2World(CMyBitmap::GetScreenWidth()/2, CMyBitmap::GetScreenHeight()-100, posWorldCenter.x, posWorldCenter.y);
	this->World2Bg(posWorldCenter.x, posWorldCenter.y, posBgCenter.x, posBgCenter.y);
	enum{_NONE_OUT = 0, _POS0_OUT = 1, _POS1_OUT = 2, _POS12_OUT = 3,
			_POS0_OUT_Y = 4, _POS2_OUT_Y = 5, POS02_OUT = 6};

	int nWhitchIsOutX = 	_NONE_OUT;
	int nWhitchIsOutY = 	_NONE_OUT;

	if(abs(posBgCenter.x - m_posBrume[0].x) > CMyBitmap::GetScreenWidth())
		nWhitchIsOutX = _POS0_OUT;
	if(abs(posBgCenter.x - m_posBrume[1].x) > CMyBitmap::GetScreenWidth())
	{
		if(nWhitchIsOutX == _POS0_OUT)
			nWhitchIsOutX = _POS12_OUT;
		else
			nWhitchIsOutX = _POS1_OUT;
	}
	if(abs(posBgCenter.y - m_posBrume[0].y) > CMyBitmap::GetScreenHeight())
		nWhitchIsOutY = _POS0_OUT_Y;
	if(abs(posBgCenter.y - m_posBrume[2].y) > CMyBitmap::GetScreenHeight())
	{
		if(nWhitchIsOutY == _POS0_OUT_Y)
			nWhitchIsOutY = POS02_OUT;
		else
			nWhitchIsOutY = _POS2_OUT_Y;
	}

	if(nWhitchIsOutX == _POS12_OUT || nWhitchIsOutY == POS02_OUT)
	{
		CMyPos posBg, posWorld;
		this->Screen2World(0-20, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posSnow[0] = posBg;
		m_posSnow[2].x = posBg.x;
		m_posSnow[2].y = posBg.y + CMyBitmap::GetScreenHeight();
		this->Screen2World(CMyBitmap::GetScreenWidth()+20, CMyBitmap::GetScreenHeight()-100, posWorld.x, posWorld.y);
		this->World2Bg(posWorld.x, posWorld.y, posBg.x, posBg.y);
		m_posSnow[1] = posBg;
		m_posSnow[3].x = posBg.x;
		m_posSnow[3].y = posBg.y + CMyBitmap::GetScreenHeight();
	}
	if(nWhitchIsOutX == _POS0_OUT)
	{
		m_posBrume[0].x = m_posBrume[1].x + CMyBitmap::GetScreenWidth();
		if(abs(posBgCenter.x - m_posBrume[0].x) > CMyBitmap::GetScreenWidth())
			m_posBrume[0].x = m_posBrume[1].x - CMyBitmap::GetScreenWidth();
		m_posBrume[2].x = m_posBrume[0].x;
	}
	if(nWhitchIsOutX == _POS1_OUT)
	{
		m_posBrume[1].x = m_posBrume[0].x + CMyBitmap::GetScreenWidth();
		if(abs(posBgCenter.x - m_posBrume[1].x) > CMyBitmap::GetScreenWidth())
			m_posBrume[1].x = m_posBrume[0].x - CMyBitmap::GetScreenWidth();
		m_posBrume[3].x = m_posBrume[1].x;
	}

	if(nWhitchIsOutY == _POS0_OUT_Y)
	{
		m_posBrume[0].y = m_posBrume[2].y + CMyBitmap::GetScreenHeight();
		if(abs(posBgCenter.y - m_posBrume[0].y) > CMyBitmap::GetScreenHeight())
			m_posBrume[0].y = m_posBrume[2].y - CMyBitmap::GetScreenHeight();
		m_posBrume[1].y = m_posBrume[0].y;
	}
	if(nWhitchIsOutY == _POS2_OUT_Y)
	{
		m_posBrume[2].y = m_posBrume[0].y + CMyBitmap::GetScreenHeight();
		if(abs(posBgCenter.y - m_posBrume[2].y) > CMyBitmap::GetScreenHeight())
			m_posBrume[2].y = m_posBrume[0].y - CMyBitmap::GetScreenHeight();
		m_posBrume[3].y = m_posBrume[2].y;
	}

	m_pBrume->Process();
	m_pBrume->Show(m_posBrume[0]);
	m_pBrume->Show(m_posBrume[1]);
	m_pBrume->Show(m_posBrume[2]);
	m_pBrume->Show(m_posBrume[3]);
}

BYTE CGameMap::GetGroundMask(int nPosX, int nPosY)
{
	MAP_CELLLAYER::iterator it = m_mapCellLayer.find(CGameMap::CellKey(nPosX, nPosY));
	if(it != m_mapCellLayer.end())
		return it->second.ucMask;
	unsigned short* pCell = this->GetCell(nPosX, nPosY);
	if(!pCell)
		return 1;
	unsigned short usIndex = *pCell & 0x7FFF;
	if(usIndex >= m_setIndexLayerInfo.size())
		return 1;
	return m_setIndexLayerInfo[usIndex].ucMask;
}
void CGameMap::SetGroundMask(int nPosX, int nPosY, BYTE ucMask)
{
	MAP_CELLLAYER::iterator it = m_mapCellLayer.find(CGameMap::CellKey(nPosX, nPosY));
	if(it != m_mapCellLayer.end())
	{
		it->second.ucMask = ucMask;
		return;
	}
	this->SetBaseMask(nPosX, nPosY, ucMask);
}
short CGameMap::GetGroundAltitude(int nPosX, int nPosY)
{
	MAP_CELLLAYER::iterator it = m_mapCellLayer.find(CGameMap::CellKey(nPosX, nPosY));
	if(it != m_mapCellLayer.end())
		return it->second.sAltitude;
	unsigned short* pCell = this->GetCell(nPosX, nPosY);
	if(!pCell)
		return 0;
	unsigned short usIndex = *pCell & 0x7FFF;
	if(usIndex >= m_setIndexLayerInfo.size())
		return 0;
	return m_setIndexLayerInfo[usIndex].sAltitude;
}
unsigned short CGameMap::GetTerrain(int nPosX, int nPosY)
{
	MAP_CELLLAYER::iterator it = m_mapCellLayer.find(CGameMap::CellKey(nPosX, nPosY));
	if(it != m_mapCellLayer.end())
		return it->second.usTerrain;
	unsigned short* pCell = this->GetCell(nPosX, nPosY);
	if(!pCell)
		return 0;
	unsigned short usIndex = *pCell & 0x7FFF;
	if(usIndex >= m_setIndexLayerInfo.size())
		return 0;
	return m_setIndexLayerInfo[usIndex].usTerrain;
}
void CGameMap::SetBaseMask(int nPosX, int nPosY, BYTE ucMask)
{
	unsigned short* pCell = this->GetCell(nPosX, nPosY);
	if(!pCell)
		return;
	unsigned short usIndex = *pCell & 0x7FFF;
	if(usIndex >= m_setIndexLayerInfo.size())
		return;
	CellLayerInfo infoLayer = m_setIndexLayerInfo[usIndex];
	infoLayer.ucMask = ucMask;
	unsigned short usNewIndex = this->AddIndexLayer(infoLayer);
	*pCell = (unsigned short)(((*pCell & 0x1F40) | usNewIndex) & 0x7FFF);
}
short CGameMap::GetBaseAltitude(int nPosX, int nPosY)
{
	unsigned short* pCell = this->GetCell(nPosX, nPosY);
	if(!pCell)
		return 0;
	unsigned short usIndex = *pCell & 0x7FFF;
	if(usIndex >= m_setIndexLayerInfo.size())
		return 0;
	return m_setIndexLayerInfo[usIndex].sAltitude;
}
void CGameMap::AddCellLayer(int nPosX, int nPosY, BYTE ucMask, short sAltitude, unsigned short usTerrain)
{
	CellLayerInfo infoLayer;
	infoLayer.usTerrain = usTerrain;
	infoLayer.ucMask = ucMask;
	infoLayer.sAltitude = sAltitude;
	m_mapCellLayer[CGameMap::CellKey(nPosX, nPosY)] = infoLayer;
}
void CGameMap::DelCellLayer(int nPosX, int nPosY)
{
	MAP_CELLLAYER::iterator it = m_mapCellLayer.find(CGameMap::CellKey(nPosX, nPosY));
	if(it != m_mapCellLayer.end())
		m_mapCellLayer.erase(it);
}
void CGameMap::ProcessTerrainLayer()
{
	if(this->GetTerrainLayer())
		this->GetTerrainLayer()->Process(NULL);
}
void CGameMap::ProcessPuzzle()
{
	CTerrainLayer* pLayer = this->GetTerrainLayer();
	if(pLayer)
		pLayer->ProcessPuzzle();
}
void CGameMap::AddSceneEffectFlag(DWORD dwFlag) { m_objSceneEffect.AddFlag(dwFlag); }
void CGameMap::DelSceneEffectFlag(DWORD dwFlag) { m_objSceneEffect.DelFlag(dwFlag); }
BOOL CGameMap::IsAnyLimitFlag()
{
	if(this->GetType() & 0x20000000)
		return true;
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(g_objGameMap.TestRegionType(posHero, 0x20) || g_objGameMap.TestRegionType(posHero, 0x80) ||
		g_objGameMap.TestRegionType(posHero, 0x2000) || g_objGameMap.TestRegionType(posHero, 0x8000))
		return true;
	if((g_objGameMap.GetType() & 0x1000) || (g_objGameMap.GetType() & 0x10) || (g_objGameMap.GetType() & 0x8000) ||
		(g_objGameMap.GetType() & 0x100))
		return true;
	return false;
}
BOOL CGameMap::IsMapDocChanged()
{
	if(m_setMapDocType.size() < 2)
		return true;
	return m_setMapDocType[0].idDoc != m_setMapDocType[1].idDoc;
}
BOOL CGameMap::IsNotRegionFlag100()
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	if(!g_objGameMap.TestRegionType(posHero, 0x100))
		return true;
	if(g_objGameMap.TestRegionType(posHero, 0x80))
		return true;
	if(!(g_objGameMap.GetType() & 0x04))
		return true;
	if(g_objGameMap.GetType() & 0x10)
		return true;
	return false;
}
BOOL CGameMap::IsActionAllowed(int nAction)
{
	CMyPos posHero;
	g_objHero.GetPos(posHero);
	switch(nAction)
	{
	case 28:
		if(g_objGameMap.TestRegionType(posHero, 0x20) && !(g_objGameMap.GetType() & 0x400))
			return false;
		if((g_objGameMap.GetType() & 0x1000) && !(g_objGameMap.GetType() & 0x400))
			return false;
		break;
	case 70:
		if(g_objGameMap.TestRegionType(posHero, 0x20))
			return false;
		if((g_objGameMap.GetType() & 0x1000) || (g_objGameMap.GetType() & 0x80) || (g_objGameMap.GetType() & 0x400))
			return false;
		break;
	}
	return true;
}
BOOL	CGameMap::IsHeroEffectMap()
{
	return this->GetIDDoc() == 601;
}
