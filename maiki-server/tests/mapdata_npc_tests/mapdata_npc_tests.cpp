#include <afx.h>
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifndef	MK_NPCSERVER
#error	the NPC server's build: MK_NPCSERVER
#endif

#include "typedef.h"
#include "T_CompactObjSet.h"

struct CTestCompact	{ int a; char b[3]; };

TEST_CLASS(CompactObjSetTests)
{
public:
	TEST_METHOD(CreatedZeroedAndIndexed)
	{
		CompactObjSet<CTestCompact> set;
		set.clear();
		Assert::IsTrue(set.Create(4));
		Assert::AreEqual(4, set.size());
		Assert::AreEqual(0, set[3]->a);
		set[2]->a = 7;
		Assert::AreEqual((int)sizeof(CTestCompact) * 2, (int)((char*)set[2] - (char*)set[0]));
		Assert::AreEqual(7, set[2]->a);
		set.clear();
		Assert::AreEqual(0, set[2]->a);
	}
};

#include "Cell.h"

TEST_CLASS(CellTests)
{
public:
	TEST_METHOD(TheBaseFloor)
	{
		CCell cell(CLayer::CreateNew());
		DEQUE2_LAYER set2Layer;
		Assert::IsTrue(cell.Create(-3, 1));
		Assert::AreEqual(-3, cell.GetFloorAlt(set2Layer));
		Assert::AreEqual((DWORD)1, cell.GetFloorMask(set2Layer));
		Assert::AreEqual(0, cell.GetFloorAttr(set2Layer));
		Assert::AreEqual(0x7FFD, cell.GetSurfaceAlt());
		Assert::AreEqual(0, cell.GetRoleAmount());
	}

	TEST_METHOD(LayersOnTop)
	{
		CCell cell(CLayer::CreateNew());
		DEQUE2_LAYER set2Layer;
		cell.Create(4, 0);
		CLayer* pLayer = CLayer::CreateNew();
		pLayer->nTerrian = 6;
		pLayer->nAltitude = 9;
		pLayer->dwMask = 1;
		cell.AddLayer(set2Layer, pLayer);
		Assert::AreEqual(1, (int)set2Layer.size());
		Assert::AreEqual(9, cell.GetFloorAlt(set2Layer));
		Assert::AreEqual(6, cell.GetFloorAttr(set2Layer));
		Assert::AreEqual((DWORD)1, cell.GetFloorMask(set2Layer));
		Assert::IsTrue(cell.DelLayer(set2Layer));
		Assert::AreEqual(0, (int)set2Layer[0].size());
		Assert::AreEqual(4, cell.GetFloorAlt(set2Layer));
		Assert::AreEqual((DWORD)0, cell.GetFloorMask(set2Layer));
	}
};

#include "I_MapData.h"

static void	MapTestOutPath(char* szPath, const char* pszName)
{
	strcpy(szPath, __FILE__);
	char* p = strrchr(szPath, '\\');
	strcpy(p ? p+1 : szPath, "out");
	::CreateDirectoryA(szPath, NULL);
	strcat(szPath, "\\");
	strcat(szPath, pszName);
}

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

TEST_CLASS(NpcMapDataTests)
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
		Assert::AreEqual(21, pMap->GetFloorAlt(1, 2));
		pMap->Release();
	}

	TEST_METHOD(RolesAreCounted)
	{
		CMapTestWorld world;
		IMapData* pMap = IMapData::CreateNew(7, (LPCTSTR)true);
		Assert::IsNotNull(pMap);
		pMap->IncRole(1, 1);
		pMap->IncRole(1, 1, 2);
		Assert::AreEqual(3, pMap->GetRoleAmount(1, 1));
		pMap->DecRole(1, 1, 5);
		Assert::AreEqual(3, pMap->GetRoleAmount(1, 1));
		pMap->DecRole(1, 1);
		Assert::AreEqual(2, pMap->GetRoleAmount(1, 1));
		Assert::AreEqual(0, pMap->GetRoleAmount(2, 2));
		pMap->Release();
	}

	TEST_METHOD(APathBetweenOpenCells)
	{
		CMapTestWorld world;
		IMapData* pMap = IMapData::CreateNew(7, (LPCTSTR)true);
		Assert::IsNotNull(pMap);
		char buf[0x58];
		PASSPATH0* pPath = (PASSPATH0*)buf;
		POINT posSource = { 1, 1 }, posTarget = { 2, 2 };
		Assert::IsTrue(pMap->FindPath(pPath, sizeof(buf), posSource, posTarget, NULL, 0));
		Assert::AreEqual(1L, pPath->posStart.x);
		Assert::AreEqual(1L, pPath->posStart.y);
		Assert::AreEqual(2L, pPath->posStop.x);
		Assert::AreEqual(2L, pPath->posStop.y);
		Assert::IsTrue(pPath->nSize >= 1);
		pMap->Release();
	}

	TEST_METHOD(AnUnknownMapIsNull)
	{
		CMapTestWorld world;
		Assert::IsNull(IMapData::CreateNew(8, (LPCTSTR)true));
	}
};
