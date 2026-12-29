#ifndef S_MAPDATA_HEAD
#define S_MAPDATA_HEAD
#include "I_MapData.h"
#include "s_Cell.h"
#include "TerrainObj.h"
#include "FileStream.h"
#include <vector>
using namespace std;
typedef struct
{
	int nPosX;
	int nPosY;
	int nIndex;
}PassageInfo;
typedef vector<PassageInfo* >  DEQUE_PASSAGE;

inline int POS2INDEX(int x, int y, int cx, int cy) { return (x + y*cx); }
inline int INDEX2X(int idx, int cx, int cy) { return (idx % cy); }
inline int INDEX2Y(int idx, int cx, int cy) { return (idx / cy); }

class CSLayer
{
public:
	unsigned short		nTerrian;
	short				nAltitude;
	unsigned short		dwMask;
	unsigned short		nSurfaceAlt;

public:
	CSLayer()						{ nSurfaceAlt = 0; dwMask = 0; nAltitude = 0; nTerrian = 0; }
	virtual ~CSLayer()				{}
	static CSLayer*	CreateNew()		{ return new CSLayer; }
	void	Release()				{ delete this; }
};
typedef vector<CSLayer* >  DEQUE_SLAYER;
typedef vector<DEQUE_SLAYER>  DEQUE2_SLAYER;

class CTerrainObj;
class CSMapData : public IMapData
{
public:
	CSMapData();
	virtual ~CSMapData();

protected:
	ULONG	Release()			{ delete this; return 0; }
	void	ReleaseByOwner()	{ delete this; }
	OBJID	GetID()				{ return m_nMapDoc; }
	bool	Create(int nMapDoc, LPCTSTR pszVersion);
protected:
	bool	AddTerrainItem(OBJID idOwner, int nCellX, int nCellY, OBJID idTerrainItemType);
	bool	DelTerrainItem(OBJID idOwner);
protected:
	int		GetMapWidth()		{ return m_cx; }
	int		GetMapHeight()		{ return m_cy; }
protected:
	int		GetPassage(int x, int y);
	bool	FindPath(PASSPATH0* pPathBuf, int nBufSize, POINT posSource, POINT posTarget, IRoleAttr* pAttr, int nEscapeSteps = 0)
	{
		ASSERT(!"Not support now.");
		return true;
	}
protected:
	int		GetFloorAttr	(int nCellX, int nCellY);
	DWORD	GetFloorMask	(int nCellX, int nCellY);
	int		GetFloorAlt		(int nCellX, int nCellY);
	int		GetSurfaceAlt	(int nCellX, int nCellY);
protected:
	void	IncRole			(int nCellX, int nCellY, int nVal = 1);
	void	DecRole			(int nCellX, int nCellY, int nVal = 1);
	int		GetRoleAmount	(int nCellX, int nCellY);

private:
	int				m_cx;
	int				m_cy;
	char*			m_pCell;
	int				m_cell_num;
	DEQUE2_SLAYER	m_set2Layer;
	DEQUE_PASSAGE	m_setPassage;
	DEQUE_TERRAINOBJ	m_setMapObj;

protected:
	auto_long		m_bDDVersion;
	int				m_nMapDoc;

protected:
	void ClearCell();
	void ClearPassage();
	void ClearMapObj();
	void ClearLayerSet();
protected:
	void AddPassage(const PassageInfo* pInfo);
	void AddPassage(POINT posMap, int nIndex);
	char* GetCell(int nCellX, int nCellY);
	char* GetCell(int nIndex);
	bool LoadSurfaceCellData(FILE_STREAM* fp);
	bool LoadDataPassage(FILE_STREAM* fp);
	bool LoadTerrainItemData(FILE_STREAM* fp);
	bool LoadPuzzle(char* pszFile);
	bool AddMapObj(CTerrainObj* pObj);
	bool DelMapObj(int idx);
	void AddLayer(char* pCell, CSLayer* pLayer);
	void DelLayer(char* pCell, int index);
	CSLayer* GetTopLayer(char* pCell);
private:
	bool PlaceTerrainObj(CTerrainObj* pTerrainObj);
	bool DisplaceTerrainObj(CTerrainObj* pTerrainObj);
};
#endif
