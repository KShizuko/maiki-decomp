#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "GameMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

bool	IsRectIntersect(const RECT* pRect1, const RECT* pRect2, RECT* pRectOut);
void	MakeViewRect(int x, int y, RECT* pRect);

struct CLocalFakeMapData : public IMapData
{
	CLocalFakeMapData(int w, int h) : m_w(w), m_h(h), m_setMask(w*h, 0), m_setAlt(w*h, 0), m_nInc(0), m_nDec(0)		{}
	virtual ULONG	Release()												{ return 0; }
	virtual void	ReleaseByOwner()										{}
	virtual OBJID	GetID()													{ return 1; }
	virtual bool	Create(int nMapDoc, LPCTSTR pszVersion)					{ return true; }
	virtual bool	AddTerrainItem(OBJID idOwner, int nCellX, int nCellY, OBJID idTerrainItemType)		{ return false; }
	virtual bool	DelTerrainItem(OBJID idOwner)							{ return false; }
	virtual int		GetMapWidth()											{ return m_w; }
	virtual int		GetMapHeight()											{ return m_h; }
	virtual int		GetPassage(int x, int y)								{ return -1; }
	virtual bool	FindPath(PASSPATH0* pPathBuf, int nBufSize, POINT posSource, POINT posTarget, IRoleAttr* pAttr, int nEscapeSteps = 0)		{ return false; }
	virtual int		GetFloorAttr	(int nCellX, int nCellY)				{ return 0; }
	virtual DWORD	GetFloorMask	(int nCellX, int nCellY)				{ return m_setMask[nCellY*m_w + nCellX]; }
	virtual int		GetFloorAlt		(int nCellX, int nCellY)				{ return m_setAlt[nCellY*m_w + nCellX]; }
	virtual int		GetSurfaceAlt	(int nCellX, int nCellY)				{ return 0; }
	virtual void	IncRole			(int nCellX, int nCellY, int nVal = 1)	{ m_nInc += nVal; }
	virtual void	DecRole			(int nCellX, int nCellY, int nVal = 1)	{ m_nDec += nVal; }
	virtual int		GetRoleAmount	(int nCellX, int nCellY)				{ return 99; }
	int m_w, m_h;	std::vector<DWORD> m_setMask;	std::vector<int> m_setAlt;	int m_nInc, m_nDec;
};

struct CLocalMapView : public CGameMap
{
	CLocalMapView(IMapData* pMapData)
	{
		m_pMapData	= pMapData;
		m_nCellSize	= GetWidth() * GetHeight();
		m_pDataEx	= (BYTE*)calloc(1, m_nCellSize);
		m_setBlock.resize(GetWidthOfBlock());
		for(int i = 0; i < (int)m_setBlock.size(); i++)
			m_setBlock[i].resize(GetHeightOfBlock());
	}
	~CLocalMapView()		{}
	CGameBlock*	BlockAt(int x, int y)		{ return &m_setBlock[x][y]; }
	BYTE		CellByte(int idx)		{ return m_pDataEx[idx]; }
	using CGameMap::AddDataEx;	using CGameMap::DelDataEx;	using CGameMap::GetDataEx;	using CGameMap::QueryBlockPtr;	using CGameMap::CollectNewBlock;
	using CGameMap::AddUser;	using CGameMap::DelUser;	using CGameMap::GetUserAmount;	using CGameMap::FindStandPos;
};

TEST_CLASS(CoreGameMapRectTests)
{
public:
	TEST_METHOD(IntersectIsInclusiveAndWritesTheCommonRect)
	{
		RECT a = { 0, 0, 10, 10 }, b = { 10, 5, 20, 20 }, out = { -1, -1, -1, -1 };
		Assert::IsTrue(IsRectIntersect(&a, &b, &out));
		Assert::AreEqual(10L, out.left);	Assert::AreEqual(5L, out.top);	Assert::AreEqual(10L, out.right);	Assert::AreEqual(10L, out.bottom);
		RECT c = { 11, 0, 20, 10 };
		Assert::IsFalse(IsRectIntersect(&a, &c, &out));
		Assert::AreEqual(10L, out.left);
		Assert::IsTrue(IsRectIntersect(&a, &b, NULL));
	}
	TEST_METHOD(ViewRectIs27CellsEachWay)
	{
		RECT r;
		MakeViewRect(100, 50, &r);
		Assert::AreEqual(73L, r.left);	Assert::AreEqual(23L, r.top);	Assert::AreEqual(127L, r.right);	Assert::AreEqual(77L, r.bottom);
	}
};

TEST_CLASS(CoreGameMapRecordTests)
{
public:
	TEST_METHOD(MemRecordAnswersItsThirteenColumns)
	{
		NewMapInfo info;
		memset(&info, 0, sizeof(info));
		strcpy(info.szName, "copy");	info.nMapDoc = 3;	info.nType = 4;	info.nOwnerType = 17;	info.idOwner = 6;	info.nMapGroup = 7;
		info.idLikeMap = 18;	info.nLinkX = 19;	info.nLinkY = 20;	info.nPortalX = 12;	info.nPortalY = 13;	info.idRebornMap = 14;
		info.nRebornPortal = 15;	info.nResLev = 16;
		CMemGameMapData data;
		Assert::IsTrue(data.Create(&info));
		const int setIdx[] = { 3, 4, 6, 7, 12, 13, 14, 15, 16, 17, 18, 19, 20 };
		for(int i = 0; i < sizeof(setIdx)/sizeof(setIdx[0]); i++)
			Assert::AreEqual(setIdx[i], data.GetInt((GAMEMAPDATA)setIdx[i]));
		Assert::AreEqual("copy", data.GetStr(GAMEMAPDATA_NAME));
		data.SetInt(GAMEMAPDATA_LINK_X, 77);
		Assert::AreEqual(77, data.GetInt(GAMEMAPDATA_LINK_X));
		Assert::AreEqual(19, info.nLinkX);
	}
};

TEST_CLASS(CoreGameMapCellTests)
{
public:
	TEST_METHOD(CellFlagsAddAndClearBits)
	{
		CLocalFakeMapData file(40, 30);
		CLocalMapView map(&file);
		map.AddDataEx(5, 7, 2);
		map.AddDataEx(5, 7, 1);
		Assert::AreEqual((int)3, (int)map.GetDataEx(5, 7));
		Assert::AreEqual((int)0, (int)map.GetDataEx(6, 7));
		Assert::AreEqual((int)3, (int)map.CellByte(7*40 + 5));
		map.DelDataEx(5, 7, 2);
		Assert::AreEqual((int)1, (int)map.GetDataEx(5, 7));
	}
	TEST_METHOD(FlagTwoBlocksStandingAndMoving)
	{
		CLocalFakeMapData file(40, 30);
		CLocalMapView map(&file);
		Assert::IsTrue(map.IsStandEnable(3, 3));
		Assert::IsTrue(map.IsMoveEnable(3, 3));
		map.AddDataEx(3, 3, 1);
		Assert::IsTrue(map.IsStandEnable(3, 3));
		map.AddDataEx(3, 3, 2);
		Assert::IsFalse(map.IsStandEnable(3, 3));
		Assert::IsFalse(map.IsMoveEnable(3, 3));
		Assert::IsFalse(map.IsMoveEnable(2, 2, 3, 3, 100));
		file.m_setMask[4*40 + 4] = 1;
		Assert::IsFalse(map.IsStandEnable(4, 4));
		Assert::IsFalse(map.IsMoveEnable(4, 4));
		Assert::IsFalse(map.IsStandEnable(-1, 0));
		Assert::IsFalse(map.IsMoveEnable(40, 0));
	}
	TEST_METHOD(ClimbCapIsTheTargetMinusTheSource)
	{
		CLocalFakeMapData file(40, 30);
		CLocalMapView map(&file);
		file.m_setAlt[1*40 + 1] = 10;	file.m_setAlt[1*40 + 2] = 15;
		Assert::IsTrue(map.IsMoveEnable(1, 1, 2, 1, 5));
		Assert::IsFalse(map.IsMoveEnable(1, 1, 2, 1, 4));
		Assert::IsTrue(map.IsMoveEnable(2, 1, 1, 1, -5));
	}
	TEST_METHOD(FindStandPosAnswersAStandingCellAtOnce)
	{
		CLocalFakeMapData file(40, 30);
		CLocalMapView map(&file);
		POINT pos = { 0, 0 };
		Assert::IsTrue(map.FindStandPos(8, 9, 5, &pos));
		Assert::AreEqual(8L, pos.x);	Assert::AreEqual(9L, pos.y);
	}
};

TEST_CLASS(CoreGameMapBlockTests)
{
public:
	TEST_METHOD(CheckedBlockIsTheCellsBlock)
	{
		CLocalFakeMapData file(54, 36);
		CLocalMapView map(&file);
		Assert::IsTrue(map.QueryBlockPtr(0, 0) == map.BlockAt(0, 0));
		Assert::IsTrue(map.QueryBlockPtr(17, 18) == map.BlockAt(0, 1));
		Assert::IsTrue(map.QueryBlockPtr(53, 35) == map.BlockAt(2, 1));
	}
	TEST_METHOD(NewBlocksOfEachDirectionInTheBinarysOrder)
	{
		CLocalFakeMapData file(54, 54);
		CLocalMapView map(&file);
		const int setExpect[8][5][2] = {
			{ {1,2}, {0,2}, {2,2}, {-1,-1}, {-1,-1} },
			{ {0,1}, {0,0}, {0,2}, {1,2}, {2,2} },
			{ {0,1}, {0,0}, {0,2}, {-1,-1}, {-1,-1} },
			{ {0,1}, {0,0}, {0,2}, {1,0}, {2,0} },
			{ {1,0}, {0,0}, {2,0}, {-1,-1}, {-1,-1} },
			{ {1,0}, {0,0}, {2,0}, {2,1}, {2,2} },
			{ {2,1}, {2,0}, {2,2}, {-1,-1}, {-1,-1} },
			{ {2,1}, {2,0}, {2,2}, {1,2}, {0,2} },
		};
		for(int nDir = 0; nDir < 8; nDir++)
		{
			std::vector<CGameBlock*> setBlock;
			map.CollectNewBlock(setBlock, 20, 20, nDir);
			int n = 0;
			while(n < 5 && setExpect[nDir][n][0] >= 0)
			{
				Assert::IsTrue(n < (int)setBlock.size());
				Assert::IsTrue(setBlock[n] == map.BlockAt(setExpect[nDir][n][0], setExpect[nDir][n][1]));
				n++;
			}
			Assert::AreEqual(n, (int)setBlock.size());
		}
		std::vector<CGameBlock*> setNone;
		map.CollectNewBlock(setNone, 20, 20, 8);
		Assert::AreEqual(0, (int)setNone.size());
	}
	TEST_METHOD(NewBlocksStopAtTheMapsEdges)
	{
		CLocalFakeMapData file(54, 54);
		CLocalMapView map(&file);
		std::vector<CGameBlock*> setBlock;
		map.CollectNewBlock(setBlock, 0, 0, 1);
		Assert::AreEqual(2, (int)setBlock.size());
		Assert::IsTrue(setBlock[0] == map.BlockAt(0, 1) && setBlock[1] == map.BlockAt(1, 1));
		setBlock.clear();
		map.CollectNewBlock(setBlock, 53, 53, 0);
		Assert::AreEqual(0, (int)setBlock.size());
	}
};

TEST_CLASS(CoreGameMapUserTests)
{
public:
	TEST_METHOD(UserMapKeepsEachIdOnce)
	{
		CLocalFakeMapData file(18, 18);
		CLocalMapView map(&file);
		map.AddUser(1001);	map.AddUser(1002);	map.AddUser(1001);
		Assert::AreEqual(2, map.GetUserAmount(false));
		map.DelUser(1001);	map.DelUser(1003);
		Assert::AreEqual(1, map.GetUserAmount(false));
	}
};

#ifdef	NDEBUG
static_assert(offsetof(CGameMap, m_dwRegionTypeMask) == 0x1C && offsetof(CGameMap, m_pDataEx) == 0x2C && offsetof(CGameMap, m_nCellSize) == 0x30, "");
static_assert(offsetof(CGameMap, m_nEraseDelay) == 0x38 && offsetof(CGameMap, m_tEraseStart) == 0x3C && offsetof(CGameMap, m_nEraseState) == 0x40 && offsetof(CGameMap, m_i64CopyKey) == 0x48, "");
static_assert(offsetof(CGameMap, m_idProcess) == 0x50 && offsetof(CGameMap, m_setUser) == 0x54, "");
#endif
