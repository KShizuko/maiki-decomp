#include <windows.h>
#include <stddef.h>
#include <vector>
#include "BaseFunc.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "MapObj.h"
#include "Layer.h"
#include "typedef.h"
#include "I_MapData.h"
#include "TerrainObj.h"
#include "s_MapData.h"
#undef	private
#undef	protected

static_assert(offsetof(CMapObj, m_posCell) == 0x04, "");
static_assert(offsetof(CMapObj, m_nObjType) == 0x0C, "");
static_assert(sizeof(CMapObj) == 0x10, "");
static_assert(offsetof(CLayer, nTerrian) == 0x04, "");
static_assert(offsetof(CLayer, nAltitude) == 0x06, "");
static_assert(offsetof(CLayer, dwMask) == 0x08, "");
static_assert(sizeof(CLayer) == 0x0C, "");
static_assert(sizeof(IMapData) == 0x04, "");
static_assert(offsetof(CTerrainObjPart, m_szAniTitle) == 0x10, "");
static_assert(offsetof(CTerrainObjPart, m_szAniFile) == 0x50, "");
static_assert(offsetof(CTerrainObjPart, m_posOffset) == 0x150, "");
static_assert(offsetof(CTerrainObjPart, m_dwFrameInterval) == 0x158, "");
static_assert(offsetof(CTerrainObjPart, m_posSceneOffset) == 0x15C, "");
static_assert(offsetof(CTerrainObjPart, m_sizeBase) == 0x164, "");
static_assert(offsetof(CTerrainObjPart, m_setLayer) == 0x16C, "");
static_assert(offsetof(CTerrainObjPart, m_nThickness) == 0x178, "");
static_assert(offsetof(CTerrainObjPart, m_nHeight) == 0x17C, "");
static_assert(sizeof(CTerrainObjPart) == 0x180, "");
static_assert(offsetof(CTerrainObj, m_idOwner) == 0x10, "");
static_assert(offsetof(CTerrainObj, m_setPart) == 0x14, "");
static_assert(offsetof(CTerrainObj, m_szFileName) == 0x20, "");
static_assert(sizeof(CTerrainObj) == 0x124, "");
static_assert(offsetof(CSMapData, m_cx) == 0x04, "");
static_assert(offsetof(CSMapData, m_cy) == 0x08, "");
static_assert(offsetof(CSMapData, m_pCell) == 0x0C, "");
static_assert(offsetof(CSMapData, m_cell_num) == 0x10, "");
static_assert(offsetof(CSMapData, m_set2Layer) == 0x14, "");
static_assert(offsetof(CSMapData, m_setPassage) == 0x20, "");
static_assert(offsetof(CSMapData, m_setMapObj) == 0x2C, "");
static_assert(offsetof(CSMapData, m_bDDVersion) == 0x38, "");
static_assert(offsetof(CSMapData, m_nMapDoc) == 0x3C, "");
static_assert(sizeof(CSMapData) == 0x40, "");
static_assert(offsetof(CSLayer, nTerrian) == 0x04, "");
static_assert(offsetof(CSLayer, nAltitude) == 0x06, "");
static_assert(offsetof(CSLayer, dwMask) == 0x08, "");
static_assert(offsetof(CSLayer, nSurfaceAlt) == 0x0A, "");
static_assert(sizeof(CSLayer) == 0x0C, "");
static_assert(sizeof(PassageInfo) == 0x0C, "");
#endif