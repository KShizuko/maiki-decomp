#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "3DGameMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#define O(m) offsetof(GameMapProbe, m)
#define S(m) sizeof(((GameMapProbe*)0)->m)

struct GameMapProbe : CGameMap
{
    static void Check()
    {
        Assert::IsTrue(O(m_setMapLayer) == 0x8);
        Assert::IsTrue(O(m_sizeMap) == O(m_setMapLayer) + S(m_setMapLayer));
        Assert::IsTrue(O(m_szieWorld) == O(m_sizeMap) + 0x8);
        Assert::IsTrue(O(m_bCreate) == O(m_szieWorld) + 0x8);
        Assert::IsTrue(O(m_posOrigin) == O(m_bCreate) + 0x4);
        Assert::IsTrue(O(m_posView) == O(m_posOrigin) + 0x8);
        Assert::IsTrue(O(m_pCellInfo) == O(m_posView) + 0x8);
        Assert::IsTrue(O(m_posViewOffset) == O(m_pCellInfo) + 0x4);
        Assert::IsTrue(O(m_dwVersion) == O(m_posViewOffset) + 0x8);
        Assert::IsTrue(O(m_posPlayerMap) == O(m_dwVersion) + 0x4);
        Assert::IsTrue(O(m_bPlayerMap) == O(m_posPlayerMap) + 0x8);
        Assert::IsTrue(O(m_bShowMapObjInfo) == O(m_bPlayerMap) + 0x1564);
        Assert::IsTrue(O(m_bShowCell) == O(m_bShowMapObjInfo) + 0x4);
        Assert::IsTrue(O(m_rcPath) == O(m_bShowCell) + 0x4);
        Assert::IsTrue(O(m_pAStar) == O(m_rcPath) + 0x10);
        Assert::IsTrue(O(m_objItemManager) == O(m_pAStar) + 0x4);
        Assert::IsTrue(O(m_objTerrainObjManager) == O(m_objItemManager) + S(m_objItemManager));
        Assert::IsTrue(O(m_objCastleMapObjManager) == O(m_objTerrainObjManager) + S(m_objTerrainObjManager));
        Assert::IsTrue(O(m_objMagicEffectManager) == O(m_objCastleMapObjManager) + S(m_objCastleMapObjManager));
        Assert::IsTrue(O(m_objTerrainEffectManager) == O(m_objMagicEffectManager) + S(m_objMagicEffectManager));
        Assert::IsTrue(O(m_idMap) == O(m_objTerrainEffectManager) + S(m_objTerrainEffectManager));
        Assert::IsTrue(O(m_idDoc) == O(m_idMap) + 0x4);
        Assert::IsTrue(O(m_dwType) == O(m_idDoc) + 0x4);
        Assert::IsTrue(O(m_bShowMiniMap) == O(m_dwType) + 0x4);
        Assert::IsTrue(O(m_objRadar) == O(m_bShowMiniMap) + 0x4);
        Assert::IsTrue(O(m_dwMapARGB) == O(m_objRadar) + S(m_objRadar));
        Assert::IsTrue(O(m_szMapName) == O(m_dwMapARGB) + 0x4);
        Assert::IsTrue(O(m_bSnow) == O(m_szMapName) + 0x40);
        Assert::IsTrue(O(m_nScale) == O(m_bSnow) + 0x4);
        Assert::IsTrue(O(m_nScaleEx) == O(m_nScale) + 0x4);
        Assert::IsTrue(O(m_nRealScreenWidth) == O(m_nScaleEx) + 0x4);
        Assert::IsTrue(O(m_nRealScreenHeight) == O(m_nRealScreenWidth) + 0x4);
        Assert::IsTrue(O(m_dwBeginShowFriendPos) == O(m_nRealScreenHeight) + 0x4);
        Assert::IsTrue(O(m_posFriend) == O(m_dwBeginShowFriendPos) + 0x4);
        Assert::IsTrue(O(m_bRegionNameChangeCount) == O(m_posFriend) + 0x8);
        Assert::IsTrue(O(m_szRegionName) == O(m_bRegionNameChangeCount) + 0x4);
        Assert::IsTrue(O(m_szRegionEffect) == O(m_szRegionName) + 0x40);
        Assert::IsTrue(O(m_szRegionDes) == O(m_szRegionEffect) + 0x40);
        Assert::IsTrue(O(m_RegionNShowType) == O(m_szRegionDes) + 0x80);
        Assert::IsTrue(O(m_bShowRegionDes) == O(m_RegionNShowType) + 0x4);
        Assert::IsTrue(O(m_RegionDShowType) == O(m_bShowRegionDes) + 0x4);
        Assert::IsTrue(O(m_RegionDPos) == O(m_RegionDShowType) + 0x4);
        Assert::IsTrue(O(m_dwDesColor) == O(m_RegionDPos) + 0x4);
        Assert::IsTrue(O(m_dwNameColor) == O(m_dwDesColor) + 0x4);
        Assert::IsTrue(O(m_dwRegionShowTime) == O(m_dwNameColor) + 0x4);
        Assert::IsTrue(O(m_dwRegionEffectBegin) == O(m_dwRegionShowTime) + 0x4);
        Assert::IsTrue(O(m_bShowRegionEffect) == O(m_dwRegionEffectBegin) + 0x4);
        Assert::IsTrue(O(m_bShowGobalRegionEffect) == O(m_bShowRegionEffect) + 0x4);
        Assert::IsTrue(O(m_dwRegionNameChangeBegin) == O(m_bShowGobalRegionEffect) + 0x4);
        Assert::IsTrue(O(m_bShowExp) == O(m_dwRegionNameChangeBegin) + 0x4);
        Assert::IsTrue(O(m_i64OldExp) == ((O(m_bShowExp) + 0x4 + 7) & ~(size_t)7));
        Assert::IsTrue(O(m_dwTimeExpBegin) == O(m_i64OldExp) + 0x8);
        Assert::IsTrue(O(m_i64ShowExp) == O(m_dwTimeExpBegin) + 0x8);
        Assert::IsTrue(O(m_dwExpColor) == O(m_i64ShowExp) + 0x8);
        Assert::IsTrue(O(m_nExpColor) == O(m_dwExpColor) + 0x10);
        Assert::IsTrue(O(m_pRegionEffect) == O(m_nExpColor) + 0x4);
        Assert::IsTrue(O(m_setRegionData) == O(m_pRegionEffect) + 0x4);
        Assert::IsTrue(O(m_setIndexLayerInfo) == O(m_setRegionData) + S(m_setRegionData));
        Assert::IsTrue(O(m_mapCellLayer) == O(m_setIndexLayerInfo) + S(m_setIndexLayerInfo));
        Assert::IsTrue(O(ShakeEffectInfo) == O(m_mapCellLayer) + S(m_mapCellLayer));
        Assert::IsTrue(O(ScaleEffectInfo) == O(ShakeEffectInfo) + 0x14);
        Assert::IsTrue(O(ColorEffectInfo) == O(ScaleEffectInfo) + 0x18);
        Assert::IsTrue(O(m_InfoViewManager) == O(ColorEffectInfo) + 0x20);
        Assert::IsTrue(O(m_objSceneEffect) == O(m_InfoViewManager) + S(m_InfoViewManager));
        Assert::IsTrue(O(m_setRegionEffect) == O(m_objSceneEffect) + 0x2C);
        Assert::IsTrue(O(m_dwTimeRegionEffect) == O(m_setRegionEffect) + S(m_setRegionEffect));
        Assert::IsTrue(O(m_nCurRegionEffectIndex) == O(m_dwTimeRegionEffect) + 0x4);
        Assert::IsTrue(O(m_pSnow) == O(m_nCurRegionEffectIndex) + 0x4);
        Assert::IsTrue(O(m_posSnow) == O(m_pSnow) + 0x4);
        Assert::IsTrue(O(m_setMapDocType) == O(m_posSnow) + 0x20);
        Assert::IsTrue(O(m_bMapShowWeather) == O(m_setMapDocType) + S(m_setMapDocType));
        Assert::IsTrue(O(m_bBrume) == O(m_bMapShowWeather) + 0x4);
        Assert::IsTrue(O(m_pBrume) == O(m_bBrume) + 0x4);
        Assert::IsTrue(O(m_posBrume) == O(m_pBrume) + 0x4);
        Assert::IsTrue(O(m_bShowScreenInfo) == O(m_posBrume) + 0x20);
    }
};

static_assert(sizeof(CellLayerInfo) == 5, "");
static_assert(offsetof(CellLayerInfo, usTerrain) == 0 && offsetof(CellLayerInfo, ucMask) == 2 && offsetof(CellLayerInfo, sAltitude) == 3, "");
static_assert(std::is_same<VECTOR_INDEXLAYER::value_type, CellLayerInfo>::value && std::is_same<MAP_CELLLAYER::key_type, __int64>::value
    && std::is_same<MAP_CELLLAYER::mapped_type, CellLayerInfo>::value, "");
static_assert(std::is_same<DEQUE_CELL::value_type, unsigned short*>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetCell), unsigned short* (CGameMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::AddIndexLayer), unsigned short (CGameMap::*)(const CellLayerInfo&)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetGroundMask), BYTE (CGameMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::SetGroundMask), void (CGameMap::*)(int, int, BYTE)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetGroundAltitude), short (CGameMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetTerrain), unsigned short (CGameMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::SetBaseMask), void (CGameMap::*)(int, int, BYTE)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetBaseAltitude), short (CGameMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::AddCellLayer), void (CGameMap::*)(int, int, BYTE, short, unsigned short)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::DelCellLayer), void (CGameMap::*)(int, int)>::value, "");
static_assert(sizeof(MapDocTypeInfo) == 8, "");
static_assert(offsetof(GameMapFileInfo, fRoleScale) == offsetof(GameMapFileInfo, dwColor) + 4, "");
static_assert(offsetof(GameMapFileInfo, bSwitch) == offsetof(GameMapFileInfo, fRoleScale) + 4 && offsetof(GameMapFileInfo, strDaySound) == offsetof(GameMapFileInfo, bSwitch) + 4 && offsetof(GameMapFileInfo, strNightSound) == offsetof(GameMapFileInfo, strDaySound) + sizeof(std::string)
    && offsetof(GameMapFileInfo, dwDay) == offsetof(GameMapFileInfo, strNightSound) + sizeof(std::string) && offsetof(GameMapFileInfo, dwNight) == offsetof(GameMapFileInfo, dwDay) + 4 && offsetof(GameMapFileInfo, dwNightFall) == offsetof(GameMapFileInfo, dwDay) + 8
    && offsetof(GameMapFileInfo, dwDawn) == offsetof(GameMapFileInfo, dwDay) + 0xC && sizeof(GameMapFileInfo) == offsetof(GameMapFileInfo, dwDawn) + 4, "");
static_assert(std::is_same<decltype(&CGameMap::SetScale), void (CGameMap::*)(int, BOOL)>::value, "");
static_assert(std::is_polymorphic<CGameMap>::value, "");
static_assert(_NORMAL_SCALE == 128, "");
static_assert(_CELL_WIDTH == 64 && _CELL_HEIGHT == 32, "");
static_assert(std::is_same<decltype(&CGameMap::SetViewPos), void (CGameMap::*)(CMyPos, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::IsPosVisible), BOOL (CGameMap::*)(CMyPos, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetScale), int (CGameMap::*)()>::value, "");
static_assert(std::is_same<decltype(&CGameMap::Add3DMapEffect), C3DMapEffect* (CGameMap::*)(CMyPos, char*, BOOL, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::SetTerrainNpcDir), int (CGameMap::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetTerrainNpcDir), int (CGameMap::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetTerrainNpcPos), void (CGameMap::*)(OBJID, CMyPos&)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetTerrainNpcLook), int (CGameMap::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::IsTerrainNpcFocus), BOOL (CGameMap::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::FindPath), bool (CGameMap::*)(CPath&, CMyPos, CMyPos, DWORD, CAStar*)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::TestPath), bool (CGameMap::*)(CMapObj*, CMyPos, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetDirection), int (*)(int, int, int, int)>::value, "");

TEST_CLASS(ClientGameMapCellKey)
{
public:
    TEST_METHOD(XHighYLowZeroExtended)
    {
        Assert::IsTrue(CGameMap::CellKey(3, 5) == ((__int64)3 << 32 | 5));
        Assert::IsTrue(CGameMap::CellKey(0, -1) == (__int64)0xFFFFFFFF);
        Assert::IsTrue(CGameMap::CellKey(-1, 0) == (__int64)0xFFFFFFFF00000000ULL);
        Assert::IsTrue(CGameMap::CellKey(1, 0x7FFFFFFF) < CGameMap::CellKey(2, 0));
        Assert::IsTrue(CGameMap::CellKey(-1, 7) < CGameMap::CellKey(0, 0));
        Assert::IsTrue(CGameMap::CellKey(4, 1) < CGameMap::CellKey(4, -1));
    }
};

TEST_CLASS(ClientGameMapHeader)
{
public:
    TEST_METHOD(MembersFollowTheReferenceOrderWithoutTheAbsentOnes)
    {
        GameMapProbe::Check();
    }
};
