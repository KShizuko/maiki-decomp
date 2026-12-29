#include "typedef.h"
#include "s_MapData.h"
#include "TerrainObj.h"
#include "common.h"
#include "inifile.h"
#include "I_MapData.h"
#include "LOGFILE.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

const int	_MAX_TITLESIZE			= 128;

CSMapData::CSMapData()
{
	m_nMapDoc	= 0;
	m_cy		= 0;
	m_cx		= 0;
	m_pCell		= NULL;
	m_cell_num	= 0;
	m_setPassage.clear();
}
CSMapData::~CSMapData()
{
	this->ClearCell();
	this->ClearPassage();
	this->ClearMapObj();
	this->ClearLayerSet();
}
bool CSMapData::Create(int nMapDoc, LPCTSTR pszVersion)
{
	char	szField[256];
	sprintf(szField, "Map%d", nMapDoc);
	CIniFile	ini("ini\\gamemap.ini", szField);
	char	szFileName[256];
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
bool CSMapData::LoadPuzzle(char* pszFile)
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
	ASSERT(m_cx == m_cy);
	const int _CELL_WIDTH	= 64;
	const int _CELL_HEIGHT	= 32;
	int		_BLOCK_SIZE	= 256;
	if(m_bDDVersion)
		_BLOCK_SIZE	= 128;
	infoSize.cx	= (infoSize.cx * _BLOCK_SIZE) / _CELL_WIDTH;
	infoSize.cy	= (infoSize.cy * _BLOCK_SIZE) / _CELL_HEIGHT;

	int nDiagonalCells = m_cx / 2;
	int nTopFulCells	= (infoSize.cx/2) + ((nDiagonalCells-infoSize.cy)/2);
	int nLeftFulCells	= (infoSize.cy/2) + ((nDiagonalCells-infoSize.cx)/2);
	ASSERT(nTopFulCells + nLeftFulCells == nDiagonalCells);

	for(int y = 0; y < nTopFulCells; y++)
	{
		for(int x = 0; x < nTopFulCells - y; x++)
		{
			char* cell = GetCell(x, y);
			IF_OK(cell)
			{
				cell[0] |= 0x80;	cell[2] |= 0x80;
			}
			cell = GetCell((m_cx-1) - x, (m_cy-1) - y);
			IF_OK(cell)
			{
				cell[0] |= 0x80;	cell[2] |= 0x80;
			}
		}
	}
	for(int y = 0; y < nLeftFulCells; y++)
	{
		for(int x = 0; x < nLeftFulCells - y; x++)
		{
			char* cell = GetCell(x, (m_cy-1) - y);
			IF_OK(cell)
			{
				cell[0] |= 0x80;	cell[2] |= 0x80;
			}
			cell = GetCell((m_cx-1) - x, y);
			IF_OK(cell)
			{
				cell[0] |= 0x80;	cell[2] |= 0x80;
			}
		}
	}
#endif

	return true;
}
bool CSMapData::LoadSurfaceCellData(FILE_STREAM* fp)
{
	SIZE infoSize = {0, 0};
	fp->read(fp, &infoSize.cx, sizeof(UINT), 1);
	fp->read(fp, &infoSize.cy, sizeof(UINT), 1);
	m_cy		= infoSize.cy;
	m_cx		= infoSize.cx;
	m_cell_num	= infoSize.cx*infoSize.cy;
	m_pCell		= (char*)calloc(1, m_cell_num*SIZE_CELL);
	if(!m_pCell)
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

			IF_OK(idx < m_cell_num)
			{
				char* cell = m_pCell + (idx++)*SIZE_CELL;
				cell[0] |= 0x80;
				*(USHORT*)(cell+1) = (*(USHORT*)(cell+1) & 0x8000) | (data.nAlt & 0x7FFF);
				*(USHORT*)(cell+1) = ((data.dwMask != 0) << 15) | (*(USHORT*)(cell+1) & 0x7FFF);
			}
		}
		DWORD dwMapCheckData;
		fp->read(fp, &dwMapCheckData, sizeof(DWORD), 1);
		if(dwMapCheckData != dwCheckData)
			return false;
	}

	return true;
}
bool CSMapData::LoadDataPassage(FILE_STREAM* fp)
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
bool CSMapData::LoadTerrainItemData(FILE_STREAM* fp)
{
	CHECKF(fp);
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

				fp->read(fp, data, sizeof(DWORD), 1);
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
bool CSMapData::PlaceTerrainObj(CTerrainObj* pTerrainObj)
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
				CSLayer* pNewLayer = CSLayer::CreateNew();
				if(!pLayer || !pNewLayer)
					return false;
				POINT posCell = pPart->GetPos();
				posCell.x -= k;
				posCell.y -= j;
				char* cell = GetCell(posCell.x, posCell.y);
				CHECKF(cell);

				pNewLayer->dwMask = pLayer->dwMask;
				pNewLayer->nTerrian = pLayer->nTerrian;
				pNewLayer->nAltitude = pLayer->nAltitude + this->GetFloorAlt(posCell.x, posCell.y);
				pNewLayer->nSurfaceAlt = this->GetSurfaceAlt(posCell.x, posCell.y);
				AddLayer(cell, pNewLayer);
			}
		}
	}

	return true;
}
bool CSMapData::DisplaceTerrainObj(CTerrainObj* pTerrainObj)
{
	CHECKF(pTerrainObj);

	int nAmount = pTerrainObj->GetPartAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(i);
		CHECKF(pPart);
		SIZE sizePart = pPart->GetBase();
		for(int j = 0; j < sizePart.cy; j++)
		{
			for(int k = 0; k < sizePart.cx; k++)
			{
				POINT posCell = pPart->GetPos();
				posCell.x -= k;
				posCell.y -= j;
				char* cell = GetCell(posCell.x, posCell.y);
				CHECKF(cell);

				DelLayer(cell, LAYER_TOP);
			}
		}
	}

	return true;
}
void CSMapData::ClearCell()
{
	free(m_pCell);
}
void CSMapData::ClearPassage()
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		SAFE_DELETE(pInfo);
	}
	m_setPassage.clear();
}
void CSMapData::ClearMapObj()
{
	int nAmount =  m_setMapObj.size();
	for(int i = 0; i < nAmount; i++)
	{
		CTerrainObj* pInfo = m_setMapObj[i];
		SAFE_DELETE(pInfo);
	}
	m_setMapObj.clear();
}
void CSMapData::ClearLayerSet()
{
	int nAmount =  m_set2Layer.size();
	for(int i = 0; i < nAmount; i++)
	{
		for(int j = 0; j < m_set2Layer[i].size(); j++)
		{
			if(m_set2Layer[i][j])
				SAFE_RELEASE(m_set2Layer[i][j]);
		}
	}
	m_set2Layer.clear();
}
void CSMapData::AddPassage(const PassageInfo* pInfo)
{
	CHECK(pInfo);

	POINT	posCell;
	posCell.x	= pInfo->nPosX;
	posCell.y	= pInfo->nPosY;
	AddPassage(posCell, pInfo->nIndex);
}
void CSMapData::AddPassage(POINT posMap, int nIndex)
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
bool CSMapData::AddMapObj(CTerrainObj* pObj)
{
	CHECKF(pObj);

	m_setMapObj.push_back(pObj);

	return PlaceTerrainObj(pObj);
}

bool CSMapData::DelMapObj(int idx)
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

bool CSMapData::AddTerrainItem(OBJID idOwner, int nCellX, int nCellY, OBJID idTerrainItemType)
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

bool CSMapData::DelTerrainItem(OBJID idOwner)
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

void CSMapData::AddLayer(char* pCell, CSLayer* pLayer)
{
	int nIdxLayer = GetLayerIdx(pCell);
	CHECK(nIdxLayer == IDXLAYER_NONE || nIdxLayer < m_set2Layer.size());

	if(nIdxLayer == IDXLAYER_NONE)
	{
		for(int i = 0; i < m_set2Layer.size(); i++)
		{
			if(m_set2Layer.size() == 0)
			{
				SetLayerIdx(pCell, i);
				m_set2Layer[i].push_back(pLayer);
				return ;
			}
		}
		m_set2Layer.push_back(DEQUE_SLAYER());
		m_set2Layer[m_set2Layer.size()-1].push_back(pLayer);
		SetLayerIdx(pCell, m_set2Layer.size()-1);
	}
	else
		m_set2Layer[nIdxLayer].push_back(pLayer);
}

void CSMapData::DelLayer(char* pCell, int index)
{
	int idxLayer = GetLayerIdx(pCell);
	CHECK(index == LAYER_TOP || index > 0);
	CHECK(idxLayer != IDXLAYER_NONE);
	CHECK(idxLayer < m_set2Layer.size());

	int	idx;
	if(index == LAYER_TOP)
		idx	= m_set2Layer[idxLayer].size() - 1;
	else
		idx = index - 1;
	CSLayer* pLayer = m_set2Layer[idxLayer][idx];
	SAFE_RELEASE(pLayer);

	m_set2Layer[idxLayer].erase(m_set2Layer[idxLayer].begin() + idx);
}
char*  CSMapData::GetCell(int nIndex)
{
	if((nIndex < 0) || (nIndex >= m_cell_num))
		return NULL;
	return m_pCell + nIndex*SIZE_CELL;
}
char*  CSMapData::GetCell(int nCellX, int nCellY)
{
	return GetCell(POS2INDEX(nCellX, nCellY, m_cx, m_cy));
}
CSLayer* CSMapData::GetTopLayer(char* pCell)
{
	int nIndex = GetLayerIdx(pCell);
	if(nIndex == IDXLAYER_NONE)
		return NULL;
	CHECKF(nIndex >= 0 && nIndex < m_set2Layer.size());
	if(m_set2Layer[nIndex].size() == 0)
		return NULL;
	return m_set2Layer[nIndex][m_set2Layer[nIndex].size() - 1];
}

DWORD CSMapData::GetFloorMask(int nCellX, int nCellY)
{
	CHECKF(nCellX >= 0 && nCellX < m_cx);
	CHECKF(nCellY >= 0 && nCellY < m_cy);

	char* cell = m_pCell + (nCellY*m_cx + nCellX)*SIZE_CELL;
	if(cell[0] & 0x80)
		return *(USHORT*)(cell+1) >> 15;

	CSLayer* pLayer = GetTopLayer(cell);
	if(pLayer)
		return pLayer->dwMask;

	ASSERT(!"CSMapData::GetFloorMask");
	return MASK_MASK;
}

int CSMapData::GetFloorAttr(int nCellX, int nCellY)
{
	CHECKF(nCellX >= 0 && nCellX < m_cx);
	CHECKF(nCellY >= 0 && nCellY < m_cy);

	char* cell = m_pCell + (nCellY*m_cx + nCellX)*SIZE_CELL;
	if(cell[0] & 0x80)
		return DEFAULT_FLOORATTR;

	CSLayer* pLayer = GetTopLayer(cell);
	if(pLayer)
		return pLayer->nTerrian;

	ASSERT(!"CSMapData::GetFloorAttr");
	return DEFAULT_FLOORATTR;
}

int CSMapData::GetFloorAlt(int nCellX, int nCellY)
{
	CHECKF(nCellX >= 0 && nCellX < m_cx);
	CHECKF(nCellY >= 0 && nCellY < m_cy);

	char* cell = m_pCell + (nCellY*m_cx + nCellX)*SIZE_CELL;
	if(cell[0] & 0x80)
		return *(USHORT*)(cell+1) & 0x7FFF;

	CSLayer* pLayer = GetTopLayer(cell);
	if(pLayer)
		return pLayer->nAltitude;

	ASSERT(!"CSMapData::GetFloorAlt");
	return ALTITUDE_LIMIT;
}

int CSMapData::GetSurfaceAlt(int nCellX, int nCellY)
{
	CHECKF(nCellX >= 0 && nCellX < m_cx);
	CHECKF(nCellY >= 0 && nCellY < m_cy);

	char* cell = m_pCell + (nCellY*m_cx + nCellX)*SIZE_CELL;
	if(cell[0] & 0x80)
		return *(USHORT*)(cell+1) & 0x7FFF;

	CSLayer* pLayer = GetTopLayer(cell);
	if(pLayer)
		return pLayer->nSurfaceAlt;

	ASSERT(!"CSMapData::GetFloorAlt");
	return 0;
}

void CSMapData::IncRole(int nCellX, int nCellY, int nVal )
{
}

void CSMapData::DecRole(int nCellX, int nCellY, int nVal )
{
}

int CSMapData::GetRoleAmount(int nCellX, int nCellY)
{
	return 0;
}

int CSMapData::GetPassage(int x, int y)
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

	IMapData*	pObj = new CSMapData;
	CHECKF(pObj);
	if(!pObj->Create(nMapDoc, pszVersion))
	{
		SAFE_RELEASE(pObj);
		return NULL;
	}

	return pObj;
}
