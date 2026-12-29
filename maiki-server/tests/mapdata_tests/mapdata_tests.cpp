#include <afx.h>
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MapDataBuildTests)
{
public:
	TEST_METHOD(IsWin32)	{ Assert::AreEqual(4u, (unsigned)sizeof(void*)); }
};

#include "MapObj.h"

struct CTestMapObj : public CMapObj
{
	CTestMapObj()	{ SetObjType(MAP_SCENE); }
};

TEST_CLASS(MapObjTests)
{
public:
	TEST_METHOD(PositionAndType)
	{
		CTestMapObj obj;
		POINT pos = { 12, -3 };
		obj.SetPos(pos);
		Assert::AreEqual(12L, obj.GetPos().x);
		Assert::AreEqual(-3L, obj.GetPos().y);
		Assert::AreEqual((int)MAP_SCENE, obj.GetObjType());
	}

	TEST_METHOD(TypeNumbers)
	{
		Assert::AreEqual(1, (int)MAP_TERRAIN);
		Assert::AreEqual(3, (int)MAP_SCENE);
		Assert::AreEqual(4, (int)MAP_COVER);
		Assert::AreEqual(10, (int)MAP_3DEFFECT);
		Assert::AreEqual(15, (int)MAP_SOUND);
		Assert::AreEqual(19, (int)MAP_3DEFFECTNEW);
	}
};
#include "Layer.h"

TEST_CLASS(LayerTests)
{
public:
	TEST_METHOD(ANewLayerIsZero)
	{
		CLayer* pLayer = CLayer::CreateNew();
		Assert::IsNotNull(pLayer);
		Assert::AreEqual(0, (int)pLayer->nTerrian);
		Assert::AreEqual(0, (int)pLayer->nAltitude);
		Assert::AreEqual(0, (int)pLayer->dwMask);
		pLayer->nAltitude = -5;
		Assert::AreEqual(-5, (int)pLayer->nAltitude);
		delete pLayer;
	}
};
#include "typedef.h"
#include "I_MapData.h"

TEST_CLASS(MapDataInterfaceTests)
{
public:
	TEST_METHOD(Constants)
	{
		Assert::AreEqual(-1, PASSAGE_NONE);
		Assert::IsTrue(ID_NONE == 0);
	}
};
#include "TerrainObj.h"

#include "s_Cell.h"

TEST_CLASS(MapCellTests)
{
public:
	TEST_METHOD(AFloorCellHasNoLayer)
	{
		char cell[SIZE_CELL] = { (char)0x80, 0x34, 0x12 };
		Assert::AreEqual(IDXLAYER_NONE, GetLayerIdx(cell));
	}

	TEST_METHOD(SetThenGet)
	{
		char cell[SIZE_CELL] = { (char)0xC5, 0x34, 0x12 };
		SetLayerIdx(cell, 0xBEEF);
		Assert::AreEqual(0x45, (int)(unsigned char)cell[0]);
		Assert::AreEqual(0xBEEF, GetLayerIdx(cell));
		Assert::AreEqual(0xEF, (int)(unsigned char)cell[1]);
	}
};
#include "s_MapData.h"

TEST_CLASS(MapLayerTests)
{
public:
	TEST_METHOD(ANewLayerIsZero)
	{
		CSLayer* pLayer = CSLayer::CreateNew();
		Assert::IsNotNull(pLayer);
		Assert::AreEqual(0, (int)pLayer->nTerrian + pLayer->nAltitude + pLayer->dwMask + pLayer->nSurfaceAlt);
		pLayer->Release();
	}
};
#include <stdio.h>
#include <string.h>

static void	MapTestOutPath(char* szPath, const char* pszName)
{
	strcpy(szPath, __FILE__);
	char* p = strrchr(szPath, '\\');
	strcpy(p ? p+1 : szPath, "out");
	::CreateDirectoryA(szPath, NULL);
	strcat(szPath, "\\");
	strcat(szPath, pszName);
}

static void	WriteTestPart(FILE* fp, int cx, int cy, int nFirstMask)
{
	char szAni[256] = "ani\\part.ani";
	char szTitle[64] = "part";
	fwrite(szAni, 1, 256, fp);
	fwrite(szTitle, 1, 64, fp);
	int head[9] = { 3, 4, 150, cx, cy, 40, -1, 2, 7 };
	fwrite(head, 4, 9, fp);
	for(int i = 0; i < cx*cy; i++)
	{
		int layer[3] = { nFirstMask + i, 10 + i, -20 - i };
		fwrite(layer, 4, 3, fp);
	}
}

TEST_CLASS(TerrainObjPartTests)
{
public:
	TEST_METHOD(ReadsAPart)
	{
		char szPath[MAX_PATH];
		MapTestOutPath(szPath, "part.bin");
		FILE* fp = fopen(szPath, "wb");
		WriteTestPart(fp, 2, 3, 1);
		fclose(fp);
		fp = fopen(szPath, "rb");
		CTerrainObjPart* pPart = CTerrainObjPart::CreateNew(fp);
		fclose(fp);
		::DeleteFileA(szPath);
		Assert::IsNotNull(pPart);
		Assert::AreEqual(2L, pPart->GetBase().cx);
		Assert::AreEqual(3L, pPart->GetBase().cy);
		Assert::AreEqual(-1L, pPart->GetSceneOffset().x);
		Assert::AreEqual(7, pPart->GetHeight());
		Assert::AreEqual(0, strcmp(pPart->GetAniTitle(), "part"));
		CLayer* pLayer = pPart->GetLayer(1, 2);
		Assert::IsNotNull(pLayer);
		Assert::AreEqual(6, (int)pLayer->dwMask);
		Assert::AreEqual(15, (int)pLayer->nTerrian);
		Assert::AreEqual(-25, (int)pLayer->nAltitude);
		Assert::IsNull(pPart->GetLayer(0, 3));
		Assert::IsNull(pPart->GetLayer(-1, 0));
		Assert::AreEqual((int)CMapObj::TERRAIN_LEAF, pPart->GetObjType());
		delete pPart;
	}

	TEST_METHOD(NoFileNoPart)
	{
		Assert::IsNull(CTerrainObjPart::CreateNew(NULL));
	}
};
TEST_CLASS(TerrainObjTests)
{
public:
	TEST_METHOD(ReadsAnObject)
	{
		char szPath[MAX_PATH];
		MapTestOutPath(szPath, "obj.bin");
		FILE* fp = fopen(szPath, "wb");
		int nParts = 2;
		fwrite(&nParts, 4, 1, fp);
		WriteTestPart(fp, 1, 1, 1);
		WriteTestPart(fp, 2, 1, 5);
		fclose(fp);
		CTerrainObj* pObj = CTerrainObj::CreateNew(szPath, 77);
		::DeleteFileA(szPath);
		Assert::IsNotNull(pObj);
		Assert::IsTrue(pObj->GetOwnerID() == 77);
		Assert::AreEqual(2, pObj->GetPartAmount());
		Assert::AreEqual(2L, pObj->GetPartByIndex(1)->GetBase().cx);
		Assert::IsNull(pObj->GetPartByIndex(2));
		Assert::IsNull(pObj->GetPartByIndex(-1));
		POINT pos = { 10, 20 };
		pObj->SetPos(pos);
		Assert::AreEqual(9L, pObj->GetPartByIndex(0)->GetPos().x);
		Assert::AreEqual(22L, pObj->GetPartByIndex(1)->GetPos().y);
		Assert::AreEqual((int)CMapObj::TERRAIN_TREE, pObj->GetObjType());
		delete pObj;
	}

	TEST_METHOD(NoNameNoObject)
	{
		Assert::IsNull(CTerrainObj::CreateNew(NULL));
	}
};
#include "I_MapData.h"

class CMapTestWorld
{
public:
	CMapTestWorld()
	{
		::GetCurrentDirectoryA(MAX_PATH, m_szOld);
		char szDir[MAX_PATH];
		MapTestOutPath(szDir, "world");
		::CreateDirectoryA(szDir, NULL);
		::SetCurrentDirectoryA(szDir);
		::CreateDirectoryA("ini", NULL);
		FILE* fp = fopen("ini\\gamemap.ini", "w");
		fputs("[Map7]\nFile=test.map\n", fp);
		fclose(fp);
		fp = fopen("ini\\TerrainNpc.ini", "w");
		fputs("[NpcType1]\nDir2=tree.obj\n", fp);
		fclose(fp);
		WriteMap();
		WriteBackground();
		WriteTree();
	}
	~CMapTestWorld()
	{
		::DeleteFileA("ini\\gamemap.ini");
		::DeleteFileA("ini\\TerrainNpc.ini");
		::RemoveDirectoryA("ini");
		::DeleteFileA("test.map");
		::DeleteFileA("test.pul");
		::DeleteFileA("tree.obj");
		::SetCurrentDirectoryA(m_szOld);
	}
	static void WriteMap()
	{
		FILE* fp = fopen("test.map", "wb");
		char szHeader[8] = "MAP";
		fwrite(szHeader, 1, 8, fp);
		char szPuzzle[MAX_PATH] = "test.pul";
		fwrite(szPuzzle, 1, MAX_PATH, fp);
		int cx = 4, cy = 4;
		fwrite(&cx, 4, 1, fp);
		fwrite(&cy, 4, 1, fp);
		for(int i = 0; i < cy; i++)
		{
			DWORD dwCheck = 0;
			for(int j = 0; j < cx; j++)
			{
				USHORT mask = (j == 3), terrain = 1;
				SHORT alt = (SHORT)(10*i + j);
				fwrite(&mask, 2, 1, fp);
				fwrite(&terrain, 2, 1, fp);
				fwrite(&alt, 2, 1, fp);
				dwCheck += mask * (terrain+i+1) + (alt+2)*(j+1+terrain);
			}
			fwrite(&dwCheck, 4, 1, fp);
		}
		int nPassages = 1;
		fwrite(&nPassages, 4, 1, fp);
		int passage[3] = { 1, 2, 5 };
		fwrite(passage, 4, 3, fp);
		int nItems = 0;
		fwrite(&nItems, 4, 1, fp);
		fclose(fp);
	}
	static void WriteBackground()
	{
		FILE* fp = fopen("test.pul", "wb");
		char szHeader[8] = "PUZZLE";
		fwrite(szHeader, 1, 8, fp);
		char szAni[256] = "ani\\test.ani";
		fwrite(szAni, 1, 256, fp);
		UINT cx = 1, cy = 1;
		fwrite(&cx, 4, 1, fp);
		fwrite(&cy, 4, 1, fp);
		fclose(fp);
	}
	static void WriteTree()
	{
		FILE* fp = fopen("tree.obj", "wb");
		int nParts = 1;
		fwrite(&nParts, 4, 1, fp);
		char szAni[256] = "ani\\tree.ani", szTitle[64] = "tree";
		fwrite(szAni, 1, 256, fp);
		fwrite(szTitle, 1, 64, fp);
		int head[9] = { 0, 0, 100, 1, 1, 40, 0, 0, 0 };
		fwrite(head, 4, 9, fp);
		int layer[3] = { 1, 9, 3 };
		fwrite(layer, 4, 3, fp);
		fclose(fp);
	}
protected:
	char	m_szOld[MAX_PATH];
};

TEST_CLASS(MapDataTests)
{
public:
	TEST_METHOD(LoadsAMap)
	{
		CMapTestWorld world;
		IMapData* pMap = IMapData::CreateNew(7, (LPCTSTR)true);
		Assert::IsNotNull(pMap);
		Assert::IsTrue(pMap->GetID() == 7);
		Assert::AreEqual(4, pMap->GetMapWidth());
		Assert::AreEqual(4, pMap->GetMapHeight());
		Assert::AreEqual(21, pMap->GetFloorAlt(1, 2));
		Assert::AreEqual(21, pMap->GetSurfaceAlt(1, 2));
		Assert::AreEqual(0, pMap->GetFloorAttr(1, 2));
		Assert::IsTrue(pMap->GetFloorMask(1, 1) == 0);
		Assert::IsTrue(pMap->GetFloorMask(3, 2) == 1);
		Assert::AreEqual(5, pMap->GetPassage(1, 2));
		Assert::AreEqual(PASSAGE_NONE, pMap->GetPassage(2, 1));
		Assert::AreEqual(0, pMap->GetRoleAmount(1, 1));
		pMap->Release();
	}

	TEST_METHOD(TheEdgesAreMasked)
	{
		CMapTestWorld world;
		IMapData* pMap = IMapData::CreateNew(7, (LPCTSTR)true);
		Assert::IsNotNull(pMap);
		Assert::IsTrue(pMap->GetFloorMask(0, 3) == 1);
		Assert::IsTrue(pMap->GetFloorMask(0, 2) == 1);
		Assert::IsTrue(pMap->GetFloorMask(2, 0) == 1);
		Assert::IsTrue(pMap->GetFloorMask(0, 0) == 0);
		Assert::IsTrue(pMap->GetFloorMask(1, 2) == 0);
		pMap->Release();
	}

	TEST_METHOD(ATerrainItemCoversItsCell)
	{
		CMapTestWorld world;
		IMapData* pMap = IMapData::CreateNew(7, (LPCTSTR)true);
		Assert::IsNotNull(pMap);
		Assert::IsTrue(pMap->AddTerrainItem(9, 1, 2, 12));
		Assert::IsTrue(pMap->GetFloorMask(1, 2) == 1);
		Assert::AreEqual(9, pMap->GetFloorAttr(1, 2));
		Assert::AreEqual(24, pMap->GetFloorAlt(1, 2));
		Assert::AreEqual(21, pMap->GetSurfaceAlt(1, 2));
		Assert::IsTrue(pMap->DelTerrainItem(9));
		pMap->Release();
	}

	TEST_METHOD(AnUnknownMapIsNull)
	{
		CMapTestWorld world;
		Assert::IsNull(IMapData::CreateNew(8, (LPCTSTR)true));
	}
};