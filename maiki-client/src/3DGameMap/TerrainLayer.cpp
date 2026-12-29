#include "TerrainLayer.h"
#include "3DGameMap.h"
#include "Hero.h"
#include <new>

CTerrainLayer::CTerrainLayer()
{
	m_setPassage.clear();
	m_setRegion.clear();
	memset(m_szPuzzleFile, 0, sizeof(m_szPuzzleFile));
}
CTerrainLayer::~CTerrainLayer()
{
	this->ClearPassage();
	this->ClearRegion();
}
CTerrainLayer* CTerrainLayer::CreateNew()
{
	CTerrainLayer* pLayer = new (std::nothrow) CTerrainLayer;
	return  pLayer;
}
void CTerrainLayer::Show(CMyPos posShow)
{
	m_bmpPuzzle.Show(posShow.x, posShow.y);
}
void CTerrainLayer::Process(void* pInfo)
{
	int nViewportX, nViewportY;
	g_objGameMap.GetBgViewport(nViewportX, nViewportY);
	m_bmpPuzzle.PreLoad(nViewportX, nViewportY);
}
int  CTerrainLayer::GetType()
{
	return LAYER_TERRAIN;
}
void CTerrainLayer::LoadPuzzle(char* pszFile)
{
	if(!pszFile)
		return;
	strcpy(m_szPuzzleFile, pszFile);
	m_bmpPuzzle.Load(pszFile);
}
void CTerrainLayer::ClearPassage()
{
	int nAmount =  m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
			delete pInfo;
	}
	m_setPassage.clear();
}
void CTerrainLayer::AddPassage(CMyPos posMap, int nIndex)
{
	int nAmount = m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if(pInfo->nPosX == posMap.x && pInfo->nPosY == posMap.y)
			{
				pInfo->nIndex = nIndex;
				return;
			}
		}
	}

	PassageInfo* pInfo = new (std::nothrow) PassageInfo;
	if(pInfo)
	{
		pInfo->nPosX = posMap.x;
		pInfo->nPosY = posMap.y;
		pInfo->nIndex = nIndex;
		m_setPassage.push_back(pInfo);
	}
}
int  CTerrainLayer::GetExitIndex(CMyPos posCell)
{
	int nAmount = m_setPassage.size();
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo* pInfo = m_setPassage[i];
		if(pInfo)
		{
			if(pInfo->nPosX == posCell.x && pInfo->nPosY == posCell.y)
				return pInfo->nIndex;
		}
	}
	return -1;
}
void CTerrainLayer::LoadDataPassage(FILE* fp)
{
	if(!fp)
		return;
	int nAmount;
	fread(&nAmount, sizeof(int), 1, fp);
	for(int i = 0; i < nAmount; i++)
	{
		PassageInfo info;
		fread(&info, sizeof(PassageInfo), 1, fp);
		CMyPos posPassage;
		posPassage.x = info.nPosX;
		posPassage.y = info.nPosY;
		this->AddPassage(posPassage, info.nIndex);
		CMyPos posWorld;
		g_objGameMap.Cell2World(posPassage.x, posPassage.y, posWorld.x, posWorld.y);
		g_objGameMap.Add3DMapEffect(posWorld, "Exit");
	}
}
void CTerrainLayer::GetPuzzleSize(CMySize& infoSize)
{
	infoSize.iWidth = m_bmpPuzzle.GetWidth();
	infoSize.iHeight = m_bmpPuzzle.GetHeight();
}
int CTerrainLayer::GetPuzzleGrideSize()
{
	return m_bmpPuzzle.GetGrideSize();
}
void CTerrainLayer::ClearRegion()
{
	int nAmount = m_setRegion.size();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapRegion* pRegion = m_setRegion[i];
		SAFE_DELETE(pRegion);
	}
	m_setRegion.clear();
}
void CTerrainLayer::AddRegion(C2DMapRegion* pRegion)
{
	m_setRegion.push_back(pRegion);
}
int  CTerrainLayer::GetRegionAmount()
{
	return m_setRegion.size();
}
C2DMapRegion* CTerrainLayer::GetRegionByINdex(int nIndex)
{
	if(nIndex < 0 || nIndex >= (int)m_setRegion.size())
		return NULL;
	return m_setRegion[nIndex];
}

void CTerrainLayer::ProcessPuzzle()
{
	m_bmpPuzzle.Process();
}
CTerrainPuzzle::CTerrainPuzzle()
{
	strcpy(m_szFile, "");
	m_bTqTerrain		= false;
	m_setCartridge		= NULL;
	m_setBlastTrace		= NULL;
	for(int i = 0; i < 1024; i++)
	{
		m_setCartridgeJitter[i].cIndex		= (char) GetRandom(0x10);
		m_setCartridgeJitter[i].cOffsetX	= (char)(GetRandom(0x10) - 0x20);
		m_setCartridgeJitter[i].cOffsetY	= (char)(GetRandom(0x10) - 0x20);
		m_setBlastJitter[i].cIndex		= (char) GetRandom(0x10);
		m_setBlastJitter[i].cOffsetX	= (char)(GetRandom(0x20) - 0x40);
		m_setBlastJitter[i].cOffsetY	= (char)(GetRandom(0x20) - 0x40);
	}
	m_pMultiBmp = ::MultiBmpCreate();
}
CTerrainPuzzle::~CTerrainPuzzle()
{
	if(m_setCartridge)
		delete [] m_setCartridge;
	if(m_setBlastTrace)
		delete [] m_setBlastTrace;
	if(m_pMultiBmp)
		m_pMultiBmp->Release();
}
bool CTerrainPuzzle::Load(char* pszFile)
{
	if(!pszFile)
		return false;
	char szDrive[_MAX_DRIVE];
	char szDir[_MAX_DIR];
	char szName[_MAX_FNAME];
	char szExt[_MAX_EXT];
	_splitpath(pszFile, szDrive, szDir, szName, szExt);
	if(_stricmp(szExt, ".pul") != 0)
	{
		m_bTqTerrain = true;
		m_objTerrain.Load(pszFile);
	}
	else
	{
		m_bTqTerrain = false;
		m_bmpPuzzle.Load(pszFile);
	}
	strcpy(m_szFile, pszFile);
	this->Reset();
	return true;
}
void CTerrainPuzzle::Show(int nPosX, int nPosY)
{
	if(m_bTqTerrain)
		m_objTerrain.Show(-nPosX, -nPosY);
	else
		m_bmpPuzzle.Show(-nPosX, -nPosY, false, false);
	this->ShowBlastTrace(nPosX, nPosY);
	this->ShowCartridge(nPosX, nPosY);
}
int CTerrainPuzzle::GetWidth()
{
	if(m_bTqTerrain)
		return m_objTerrain.GetWidth();
	CMySize infoSize;
	m_bmpPuzzle.GetSize(infoSize);
	return infoSize.iWidth;
}
int CTerrainPuzzle::GetHeight()
{
	if(m_bTqTerrain)
		return m_objTerrain.GetHeight();
	CMySize infoSize;
	m_bmpPuzzle.GetSize(infoSize);
	return infoSize.iHeight;
}
void CTerrainPuzzle::SetGrideSize(int nSize)
{
	m_bmpPuzzle.SetGrideSize(nSize);
}
int CTerrainPuzzle::GetGrideSize()
{
	if(m_bTqTerrain)
		return 0x80;
	return m_bmpPuzzle.GetGrideSize();
}
void CTerrainPuzzle::Reset()
{
	if(m_setCartridge)
		delete [] m_setCartridge;
	if(m_setBlastTrace)
		delete [] m_setBlastTrace;
	int nBlockAmountX = ((DWORD)this->GetWidth() >> 9) + 1;
	int nBlockAmountY = ((DWORD)this->GetHeight() >> 9) + 1;
	int nAmount = nBlockAmountY * nBlockAmountX;
	m_setCartridge = new (std::nothrow) VECTOR_TRACE[nAmount];
	m_setBlastTrace = new (std::nothrow) VECTOR_TRACE[nAmount];
}
int CTerrainPuzzle::GetRandom(int nRange)
{
	static __int64 s_qwSeed = 0x2537;
	s_qwSeed = (s_qwSeed * 0x08088405 + 1) % 4294967296i64;
	return (int)((double)s_qwSeed * (1.0 / 4294967295.0) * nRange);
}
void CTerrainPuzzle::ShowBlastTrace(int nPosX, int nPosY)
{
}
void CTerrainPuzzle::ShowCartridge(int nPosX, int nPosY)
{
}
void CTerrainPuzzle::PreLoad(int nPosX, int nPosY)
{
	if(m_bTqTerrain)
		m_objTerrain.PreLoad(-nPosX, -nPosY);
}
void CTerrainPuzzle::Process()
{
	if(m_bTqTerrain)
		m_objTerrain.Process();
}
