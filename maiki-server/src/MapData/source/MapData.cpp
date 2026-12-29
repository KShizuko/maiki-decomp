#include "typedef.h"
#include "MapData.h"
#include "TerrainObj.h"
#include "common.h"
#include "inifile.h"
#include "I_MapData.h"
#include "LOGFILE.h"
#include <math.h>
#include <stdlib.h>

const int	_MAX_TITLESIZE			= 128;

CMapData::CMapData()
{
	m_setPassage.clear();
	m_nMapDoc	= 0;
}
CMapData::~CMapData()
{
	this->ClearNodeSet();
	this->ClearCell();
	this->ClearPassage();
	this->ClearMapObj();
	this->ClearLayerSet();
}
bool CMapData::Create(int nMapDoc, LPCTSTR pszVersion)
{
	char	szField[256];
	sprintf(szField, "Map%d", nMapDoc);
	CIniFile	ini("ini\\gamemap.ini", szField);
	char	szFileName[256] = "";
	if(!ini.GetString(szFileName, "File", 256))
		return false;
	if(szFileName[0] == 0)
		return false;

	FILE_STREAM* fp = FileStreamFromFile(szFileName, "rb");
	if(!fp)
	{
		LOGERROR("Can't open map file [%s]", szFileName);
		return false;
	}

	m_nMapDoc	= nMapDoc;
	char szHeader[8];
	fp->read(fp, &szHeader, sizeof(char), 8);
	if(pszVersion)
		m_bDDVersion = true;

	char szPuzzle[_MAX_PATH];
	fp->read(fp, szPuzzle, sizeof(char), _MAX_PATH);
	if(	!this->LoadSurfaceCellData(fp)
		|| !this->LoadDataPassage(fp)
		|| !this->LoadTerrainItemData(fp)
		)
	{
		LOGERROR("Map file [%s]: loading its data failed!", szFileName);

		fp->close(fp);
		return false;
	}

	fp->close(fp);

	if(!this->LoadPuzzle(szPuzzle))
	{
		LOGERROR("Background file [%s]: loading its data failed!", szPuzzle);
		return false;
	}

	return true;
}
bool CMapData::LoadPuzzle(char* pszFile)
{
	if(!pszFile)
		return false;

	char szDrive[_MAX_DRIVE], szDir[_MAX_DIR], szFname[_MAX_FNAME], szExt[_MAX_EXT];
	_splitpath(pszFile, szDrive, szDir, szFname, szExt);
	bool bTqTerrain = (_stricmp(szExt, ".pul") != 0);

	FILE_STREAM* fp = FileStreamFromFile(pszFile, "rb");
	if(!fp)
		return false;
	SIZE infoSize;
	if(!bTqTerrain)
	{
		char szHeader[8]="";
		fp->read(fp, szHeader, 1, 8);
		char szAni[256];
		fp->read(fp, szAni, 1, 256);

		fp->read(fp, &infoSize.cx, sizeof(UINT), 1);
		fp->read(fp, &infoSize.cy, sizeof(UINT), 1);
	}
	else
	{
		char szHeader[16]="TqTerrain";
		fp->read(fp, szHeader, 1, 16);
		int nVersion = 1000;
		fp->read(fp, &nVersion, sizeof(int), 1);
		fp->read(fp, &infoSize.cx, sizeof(int), 1);
		fp->read(fp, &infoSize.cy, sizeof(int), 1);
		infoSize.cx	*= 2;
		infoSize.cy	*= 2;
	}
	fp->close(fp);

#define FULL_CELL
#ifdef	FULL_CELL
	ASSERT(m_sizeMap.cx == m_sizeMap.cy);
	const int _CELL_WIDTH	= 64;
	const int _CELL_HEIGHT	= 32;
	int		_BLOCK_SIZE	= 256;
	if(m_bDDVersion)
		_BLOCK_SIZE	= 128;
	infoSize.cx	= (infoSize.cx * _BLOCK_SIZE) / _CELL_WIDTH;
	infoSize.cy	= (infoSize.cy * _BLOCK_SIZE) / _CELL_HEIGHT;

	int nDiagonalCells = m_sizeMap.cx / 2;
	int nTopFulCells	= (infoSize.cx/2) + ((nDiagonalCells-infoSize.cy)/2);
	int nLeftFulCells	= (infoSize.cy/2) + ((nDiagonalCells-infoSize.cx)/2);
	ASSERT(nTopFulCells + nLeftFulCells == nDiagonalCells);

	for(int y = 0; y < nTopFulCells; y++)
	{
		for(int x = 0; x < nTopFulCells - y; x++)
		{
			CCell* pCell = GetCell(x, y);
			IF_OK(pCell)
				pCell->FullMask();
			 pCell = GetCell((m_sizeMap.cx-1) - x, (m_sizeMap.cy-1) - y);
			IF_OK(pCell)
				pCell->FullMask();
		}
	}
	for(int y = 0; y < nLeftFulCells; y++)
	{
		for(int x = 0; x < nLeftFulCells - y; x++)
		{
			CCell* pCell = GetCell(x, (m_sizeMap.cy-1) - y);
			IF_OK(pCell)
				pCell->FullMask();
			 pCell = GetCell((m_sizeMap.cx-1) - x, y);
			IF_OK(pCell)
				pCell->FullMask();
		}
	}
#endif

	return true;
}
bool CMapData::LoadSurfaceCellData(FILE_STREAM* fp)
{
	SIZE infoSize = {0, 0};
	fp->read(fp, &infoSize.cx, sizeof(UINT), 1);
	fp->read(fp, &infoSize.cy, sizeof(UINT), 1);
	m_sizeMap		= infoSize;
	IF_NOT(m_setCell.Create(infoSize.cx*infoSize.cy))
		return false;

	int i, j;
	int	idx = 0;
	for(i = 0; i < infoSize.cy; i++)
	{
		DWORD dwCheckData = 0;
		for(j = 0; j < infoSize.cx; j++)
		{
			struct { USHORT dwMask; USHORT nTerrian; SHORT nAlt; } data;
			fp->read(fp, &data, sizeof(data), 1);
			dwCheckData += data.dwMask * (data.nTerrian+i+1) + (data.nAlt+2)*(j+1+data.nTerrian);

			IF_OK(idx < m_setCell.size())
			{
				CCell* pCell = m_setCell[idx++];
				pCell->Create(data.nAlt, data.dwMask);
			}
		}
		DWORD dwMapCheckData;
		fp->read(fp, &dwMapCheckData, sizeof(DWORD), 1);
		if(dwMapCheckData != dwCheckData)
			return false;
	}

	return true;
}
bool CMapData::LoadDataPassage(FILE_STREAM* fp)
{
	if(!fp)
		return false;

	int nAmount;
	fp->read(fp, &nAmount, sizeof(int), 1);
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo info;

		fp->read(fp, &info, sizeof(PassageInfo), 1);
		AddPassage(&info);
	}

	return true;
}
bool CMapData::LoadTerrainItemData(FILE_STREAM* fp)
{
	if(!fp)
		return false;
	int nAmount = 0;
	fp->read(fp, &nAmount, sizeof(int), 1);
	
	for(int i = 0; i < nAmount; i++)
	{
		int nMapObjType;
		fp->read(fp, &nMapObjType, sizeof(int), 1);

		switch(nMapObjType)
		{
		case MAP_COVER:
			{
				char	data[_MAX_PATH];
				CHECKF(_MAX_TITLESIZE <= _MAX_PATH);
				fp->read(fp, data, sizeof(char), _MAX_PATH);
				fp->read(fp, data, sizeof(char), _MAX_TITLESIZE);
				
				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);
				
				fp->read(fp, data, sizeof(UINT), 1);
				fp->read(fp, data, sizeof(UINT), 1);
				
				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);
				
				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(DWORD), 1);
			}
			break;
		case MAP_TERRAIN:
			{
				char	szFileName[_MAX_PATH];
				POINT	posCell;
				fp->read(fp, szFileName, sizeof(char), _MAX_PATH);
				fp->read(fp, &posCell.x, sizeof(int), 1);
				fp->read(fp, &posCell.y, sizeof(int), 1);

				CTerrainObj* pTerrainObj = CTerrainObj::CreateNew(szFileName);
				if(!pTerrainObj)
					return false;

				pTerrainObj->SetPos(posCell);
				if(!this->AddMapObj(pTerrainObj))
					return false;
			}
			break;
		case MAP_SCENE:
			{
				char	data[_MAX_PATH];
				CHECKF(_MAX_TITLESIZE <= _MAX_PATH);

				fp->read(fp, data, sizeof(char), _MAX_PATH);
				fp->read(fp, data, sizeof(char), _MAX_TITLESIZE);

				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);

				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);

				fp->read(fp, data, sizeof(DWORD), 1);
				fp->read(fp, data, sizeof(DWORD), 1);
			}
			break;
		case MAP_3DEFFECT:
			{
				char	data[_MAX_PATH];
				CHECKF(64 <= _MAX_PATH);

				fp->read(fp, data, sizeof(char), 64);
				fp->read(fp, data, sizeof(POINT), 1);
			}
			break;
		case MAP_SOUND:
			{
				char	data[_MAX_PATH];
				CHECKF(_MAX_TITLESIZE <= _MAX_PATH);

				fp->read(fp, data, sizeof(char), _MAX_PATH);
				fp->read(fp, data, sizeof(POINT), 1);
				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);
				fp->read(fp, data, sizeof(int), 1);
			}
			break;
		case MAP_3DEFFECTNEW:
			{
				char	data[_MAX_PATH];
				CHECKF(64 <= _MAX_PATH);

				fp->read(fp, data, sizeof(char), 64);
				fp->read(fp, data, sizeof(POINT), 1);
				fp->read(fp, data, sizeof(float), 1);
				fp->read(fp, data, sizeof(float), 1);
				fp->read(fp, data, sizeof(float), 1);
				fp->read(fp, data, sizeof(float), 1);
				fp->read(fp, data, sizeof(float), 1);
				fp->read(fp, data, sizeof(float), 1);
			}
			break;
		default:
			return false;
		}
	}
	return true;
}
bool CMapData::PlaceTerrainObj(CTerrainObj* pTerrainObj)
{
	if(!pTerrainObj)
		return false;
	int nAmount = pTerrainObj->GetPartAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(i);
		if(!pPart)
			return false;
		SIZE sizePart = pPart->GetBase();
		for(int j = 0; j < sizePart.cy; j++)
		{
			for(int k = 0; k < sizePart.cx; k++)
			{
				CLayer* pLayer = pPart->GetLayer(k, j);
				CLayer* pNewLayer = CLayer::CreateNew();
				if(!pLayer || !pNewLayer)
					return false;
				POINT posCell = pPart->GetPos();
				posCell.x -= k;
				posCell.y -= j;
				CCell* pCell = GetCell(posCell.x, posCell.y);
				if(!pCell)
					return false;

				pNewLayer->dwMask = pLayer->dwMask;
				pNewLayer->nTerrian = pLayer->nTerrian;
				pNewLayer->nAltitude = pLayer->nAltitude + pCell->GetFloorAlt(m_set2Layer);
				pCell->AddLayer(m_set2Layer, pNewLayer);
			}
		}
	}

	return true;
}
bool CMapData::DisplaceTerrainObj(CTerrainObj* pTerrainObj)
{
	CHECKF(pTerrainObj);

	int nAmount = pTerrainObj->GetPartAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(i);
		ASSERT(pPart);
		if(!pPart)
			return false;
		SIZE sizePart = pPart->GetBase();
		for(int j = 0; j < sizePart.cy; j++)
		{
			for(int k = 0; k < sizePart.cx; k++)
			{
				POINT posCell = pPart->GetPos();
				posCell.x -= k;
				posCell.y -= j;
				CCell* pCell = GetCell(posCell.x, posCell.y);
				ASSERT(pCell);
				if(!pCell)
					return false;

				ASSERT(pCell->DelLayer(m_set2Layer));
			}
		}
	}

	return true;
}
void CMapData::ClearCell()
{
	m_setCell.clear();
}
void CMapData::ClearPassage()
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		SAFE_DELETE(pInfo);
	}
	m_setPassage.clear();
}
void CMapData::ClearMapObj()
{
	int nAmount =  m_setMapObj.size();
	for(int i = 0; i < nAmount; i++)
	{
		CTerrainObj* pInfo = m_setMapObj[i];
		SAFE_DELETE(pInfo);
	}
	m_setMapObj.clear();
}
void CMapData::ClearLayerSet()
{
	int nAmount =  m_set2Layer.size();
	for(int i = 0; i < nAmount; i++)
	{
		for(int j = 0; j < m_set2Layer[i].size(); j++)
		{
			if(m_set2Layer[i][j])
				delete	m_set2Layer[i][j];
		}
	}
	m_set2Layer.clear();
}
CCell*  CMapData::GetCell(int nIndex)
{
	int nAmount = m_setCell.size();
	if((nIndex < 0) || (nIndex >= nAmount))
		return NULL;
	return m_setCell[nIndex];
}
CCell*  CMapData::GetCell(int nCellX, int nCellY)
{
	return GetCell(POS2INDEX(nCellX, nCellY, m_sizeMap.cx, m_sizeMap.cy));
}
void CMapData::AddPassage(const PassageInfo* pInfo)
{
	CHECK(pInfo);

	POINT	posCell;
	posCell.x	= pInfo->nPosX;
	posCell.y	= pInfo->nPosY;
	AddPassage(posCell, pInfo->nIndex);
}
void CMapData::AddPassage(POINT posMap, int nIndex)
{
	{
		int nAmount =  m_setPassage.size();
		for(int i = 0; i < nAmount; i++)
		{
			PassageInfo* pInfo = m_setPassage[i];
			if(pInfo)
			{
				if((pInfo->nPosX == posMap.x) && (pInfo->nPosY == posMap.y))
				{
					pInfo->nIndex = nIndex;
					return;
				}
			}
		}
	}

	PassageInfo* pInfo = new PassageInfo;
	if(pInfo)
	{
		pInfo->nPosX = posMap.x;
		pInfo->nPosY = posMap.y;
		pInfo->nIndex = nIndex;
		m_setPassage.push_back(pInfo);
	}
}
void CMapData::DelPassage(POINT posMap)
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if((pInfo->nPosX == posMap.x) && (pInfo->nPosY == posMap.y))
			{
				SAFE_DELETE(pInfo);
				m_setPassage.erase(m_setPassage.begin()+i);
			}
		}
	}
}
int  CMapData::GetExitIndex(POINT posCell)
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if((pInfo->nPosX == posCell.x) && (pInfo->nPosY == posCell.y))
			{
				return pInfo->nIndex;
			}
		}
	}
	return -1;
}
bool CMapData::AddMapObj(CTerrainObj* pObj)
{
	CHECKF(pObj);

	m_setMapObj.push_back(pObj);

	return PlaceTerrainObj(pObj);
}

bool CMapData::DelMapObj(int idx)
{
	CHECKF(idx >= 0 && idx < m_setMapObj.size());

	CTerrainObj* pObj = m_setMapObj[idx];
	if(pObj && DisplaceTerrainObj(pObj))
	{
		SAFE_DELETE(pObj);
		m_setMapObj.erase(m_setMapObj.begin() + idx);
		return true;
	}

	return false;
}

bool CMapData::AddTerrainItem(OBJID idOwner, int nCellX, int nCellY, OBJID idTerrainItemType)
{
	CHECKF(idTerrainItemType != ID_NONE);

	char	szKey[256];
	sprintf(szKey, "NpcType%u", idTerrainItemType/10);
	CIniFile	ini("ini\\TerrainNpc.ini", szKey);
	char	szField[256];
	sprintf(szField, "Dir%u", idTerrainItemType%10);
	char	szFileName[256];
	if(!ini.GetString(szFileName, szField, 256))
	{
		LOGERROR("Can't find TerrainNpc[%d] in ini\\TerrainNpc.ini", idTerrainItemType);
		return NULL;
	}

	CTerrainObj* pObj = CTerrainObj::CreateNew(szFileName, idOwner);
	if(!pObj)
		return false;

	POINT	posCell;
	posCell.x	= nCellX;
	posCell.y	= nCellY;
	pObj->SetPos(posCell);

	if(!AddMapObj(pObj))
	{
		SAFE_DELETE(pObj);
		return false;
	}

	return true;
}

bool CMapData::DelTerrainItem(OBJID idOwner)
{
	for(int i = m_setMapObj.size()-1; i >= 0; i--)
	{
		CTerrainObj* pObj = m_setMapObj[i];
		if(pObj && pObj->GetOwnerID() == idOwner)
		{
			if(!DelMapObj(i))
				return false;
		}
	}

	return true;
}

int  CMapData::GetMapWidth()
{
	return m_sizeMap.cx;
}

int	 CMapData::GetMapHeight()
{
	return m_sizeMap.cy;
}

CCell* CMapData::QueryCell(int nCellX, int nCellY)
{
	CHECKF(nCellX >= 0 && nCellX < m_sizeMap.cx);
	CHECKF(nCellY >= 0 && nCellY < m_sizeMap.cy);

	return GetCell(nCellX, nCellY);
}

CCell* CMapData::QueryCell(POINT posCell)
{
	return QueryCell(posCell.x, posCell.y);
}

int CMapData::GetPassage(int x, int y)
{
	for(int i = 0; i < m_setPassage.size(); i++)
	{
		if(m_setPassage[i]->nPosX == x && m_setPassage[i]->nPosY == y)
		{
			return m_setPassage[i]->nIndex;
		}
	}

	return PASSAGE_NONE;
}

IMapData* IMapData::CreateNew(int nMapDoc, LPCTSTR pszVersion )
{
	CHECKF(nMapDoc != ID_NONE);

	IMapData*	pObj = new CMapData;
	CHECKF(pObj);
	if(!pObj->Create(nMapDoc, pszVersion))
	{
		SAFE_RELEASE(pObj);
		return NULL;
	}

	return pObj;
}
