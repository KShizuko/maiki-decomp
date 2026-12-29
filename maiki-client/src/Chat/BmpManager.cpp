#include "BmpManager.h"
#include "Dib.h"
#include "BaseFunc.h"
#include <new>

CBmpManager	g_objBmpManager;

static const char*	s_pszAniFile[EBMP_MAX] =
{
	"ani\\chatface.ani",
	"ani\\chatEmotion.ani",
	"ani\\chat.ani",
	"ani\\chatItemEmotion.ani",
};

CBmpManager::CBmpManager()
{
}

CBmpManager::~CBmpManager()
{
}

void CBmpManager::Init()
{
	this->LoadAni();
	m_setEmotionTip.clear();
	this->LoadEmotionTip();
}

void CBmpManager::Destroy()
{
	this->ClearAllBmp();
	m_setEmotionTip.clear();
}

const char* GetFullPath(const char* pszFile)
{
	static char szPath[MAX_PATH];
	memset(szPath, 0, sizeof(szPath));

	char szDir[MAX_PATH] = "";
	::GetCurrentDirectoryA(MAX_PATH, szDir);
	strcat(szDir, "\\");
	strcpy(szPath, szDir);
	strcat(szPath, pszFile);
	return szPath;
}

void CBmpManager::LoadBmp(CAniFile* pAniFile, MAP_BMP* pMapBmp)
{
	VECTOR_ANIINFO& setAniInfo = pAniFile->GetAniInfo();
	for (VECTOR_ANIINFO::iterator it = setAniInfo.begin(); it != setAniInfo.end(); it++)
	{
		const char* pszIndex = it->strIndex.c_str();
		int nAmount = it->setFrame.size();
		for (int i = 0; i < nAmount; i++)
		{
			const char* pszFile = it->GetFrame(i);
			if (!pszFile)
				continue;

			CDib* pDib = new (std::nothrow) CDib;
			if (pDib->Load(GetFullPath(pszFile), true))
			{
				(*pMapBmp)[pszIndex].push_back(pDib);
			}
			else
			{
				(*pMapBmp)[pszIndex].push_back(NULL);
				::LogMsg("%s load failed!!!", pszFile);
			}
		}
	}
}

int CBmpManager::GetEmotionAmount(int nType)
{
	IF_NOT(nType >=EBMP_FACEICON && nType <EBMP_MAX)
		return 0;
	return m_mapBmp[nType].size();
}

const char* CBmpManager::GetEmotionTitle(int nIndex, int nType)
{
	IF_NOT(nType >=EBMP_FACEICON && nType <EBMP_MAX)
		return NULL;

	VECTOR_ANIINFO& AniInfo = m_aniFile[nType].GetAniInfo();
	IF_NOT(nIndex >=0 && nIndex < AniInfo.size())
		return NULL;
	return AniInfo[nIndex].strIndex.c_str();
}

void CBmpManager::ClearBmp(MAP_BMP* pMapBmp)
{
	for (MAP_BMP::iterator it = pMapBmp->begin(); it != pMapBmp->end(); it++)
	{
		std::vector<CDib*>& setBmp = it->second;
		for (std::vector<CDib*>::iterator itBmp = setBmp.begin(); itBmp != setBmp.end(); itBmp++)
		{
			CDib* pDib = *itBmp;
			if (pDib)
			{
				try
				{
					delete pDib;
				}
				catch (...)
				{
				}
			}
		}
		setBmp.clear();
	}
	pMapBmp->clear();
}

void CBmpManager::LoadAni()
{
	for (int i = 0; i < EBMP_MAX; i++)
		m_aniFile[i].Load(s_pszAniFile[i]);
	this->LoadBmp(&m_aniFile[EBMP_EMOTION], &m_mapBmp[EBMP_EMOTION]);
}

void CBmpManager::ClearAllBmp()
{
	for (int i = 0; i < EBMP_MAX; i++)
		this->ClearBmp(&m_mapBmp[i]);
}

void CBmpManager::LoadEmotionTip()
{
	m_setEmotionTip.clear();

	char szFile[] = "ini/EmotionIco.ini";
	FILE* fp = fopen(szFile, "r");
	if (!fp)
		return;

	char szLine[1024];
	while (fgets(szLine, 1023, fp))
	{
		int nId = 0;
		char szTip[128];
		if (2 == sscanf(szLine, "%d %s\n", &nId, szTip))
			m_setEmotionTip.push_back(std::string(szTip));
	}
	fclose(fp);
}

const char* CBmpManager::GetEmotionTip(int nIndex)
{
	IF_NOT(nIndex >=0 && nIndex< m_setEmotionTip.size())
		return NULL;
	return m_setEmotionTip[nIndex].c_str();
}
int CBmpManager::GetFrameAmount(const char* pszTitle, int nType)
{
	IF_NOT(pszTitle && strlen(pszTitle) > 0 && nType >= EBMP_FACEICON && nType < EBMP_MAX)
		return 0;
	ANI_INFO* pInfo = m_aniFile[nType].Find(pszTitle);
	if (!pInfo)
		return 0;
	return pInfo->setFrame.size();
}

CDib* CBmpManager::GetBmp(const char* pszTitle, int nFrame, int nType)
{
	IF_NOT(pszTitle && strlen(pszTitle) > 0 && nType >= EBMP_FACEICON && nType < EBMP_MAX)
		return NULL;

	CAniFile& aniFile = m_aniFile[nType];
	MAP_BMP& mapBmp = m_mapBmp[nType];
	MAP_BMP::iterator iter = mapBmp.find(pszTitle);
	if (iter != mapBmp.end())
	{
		std::vector<CDib*>& setBmp = iter->second;
		return setBmp[nFrame % setBmp.size()];
	}

	CDib* pBmp = NULL;
	int nAmount = aniFile.GetFrameAmount(pszTitle);
	for (int i = 0; i < nAmount; i++)
	{
		const char* pszFile = aniFile.GetFrame(pszTitle, i);
		if (!pszFile)
			continue;

		CDib* pDib = new (std::nothrow) CDib;
		bool bLoad = pDib->Load(GetFullPath(pszFile), true);
		if (bLoad)
		{
			mapBmp[pszTitle].push_back(pDib);
		}
		else
		{
			::LogMsg("%s load failed!!!", pszFile);
			mapBmp[pszTitle].push_back(NULL);
		}

		if (i == nFrame)
			pBmp = bLoad ? pDib : NULL;
	}
	return pBmp;
}

SIZE GetDibSize(CDib* pDib)
{
	SIZE size;
	size.cx = pDib->GetWidth();
	size.cy = pDib->GetHeight();
	return size;
}

HRGN CreateDibRgn(HBITMAP hBmp, SIZE sizeBmp, BMP_KEY key)
{
	HRGN hRgn = NULL;
	if (!hBmp)
		return hRgn;

	HDC hMemDC = ::CreateCompatibleDC(NULL);
	if (hMemDC)
	{
		BITMAPINFOHEADER RGB32BITSBITMAPINFO = {
				sizeof(BITMAPINFOHEADER),
				sizeBmp.cx,
				sizeBmp.cy,
				1,
				32,
				BI_RGB,
				0,
				0,
				0,
				0,
				0
		};
		VOID* pbits32;
		HBITMAP hbm32 = ::CreateDIBSection(hMemDC, (BITMAPINFO*)&RGB32BITSBITMAPINFO, DIB_RGB_COLORS, &pbits32, NULL, 0);
		HBITMAP holdBmp = NULL;
		if (hbm32 && (holdBmp = (HBITMAP)::SelectObject(hMemDC, hbm32)) != NULL)
		{
			HDC hDC = ::CreateCompatibleDC(hMemDC);
			if (hDC)
			{
				BITMAP bm32;
				::GetObjectA(hbm32, sizeof(bm32), &bm32);
				while (bm32.bmWidthBytes % 4)
					bm32.bmWidthBytes++;

				HBITMAP holdBmp2 = (HBITMAP)::SelectObject(hDC, hBmp);
				::BitBlt(hMemDC, 0, 0, sizeBmp.cx, sizeBmp.cy, hDC, 0, 0, SRCCOPY);

				DWORD maxRects = 100;
				HANDLE hData = ::GlobalAlloc(GMEM_MOVEABLE, sizeof(RGNDATAHEADER) + (sizeof(RECT) * maxRects));
				RGNDATA* pData = (RGNDATA*)::GlobalLock(hData);
				pData->rdh.iType = RDH_RECTANGLES;
				pData->rdh.dwSize = sizeof(RGNDATAHEADER);
				pData->rdh.nRgnSize = 0;
				pData->rdh.nCount = 0;
				::SetRect(&pData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0);

				BYTE lr = key.byFirst;
				BYTE lg = key.bySecond;
				BYTE lb = key.byThird;
				BYTE hr = min(0xff, (int)key.byFirst);
				BYTE hg = min(0xff, (int)key.bySecond);
				BYTE hb = min(0xff, (int)key.byThird);

				BYTE* p32 = (BYTE*)bm32.bmBits + (bm32.bmHeight - 1) * bm32.bmWidthBytes;
				for (int y = 0; y < sizeBmp.cy; y++)
				{
					for (int x = 0; x < sizeBmp.cx; x++)
					{
						int x0 = x;
						LONG* p = (LONG*)p32 + x;
						while (x < sizeBmp.cx)
						{
							BYTE b = GetRValue(*p);
							if (b >= lr && b <= hr)
							{
								b = GetGValue(*p);
								if (b >= lg && b <= hg)
								{
									b = GetBValue(*p);
									if (b >= lb && b <= hb)
										break;
								}
							}
							p++;
							x++;
						}

						if (x > x0)
						{
							if (pData->rdh.nCount >= maxRects)
							{
								::GlobalUnlock(hData);
								maxRects += 100;
								hData = ::GlobalReAlloc(hData, sizeof(RGNDATAHEADER) + (sizeof(RECT) * maxRects), GMEM_MOVEABLE);
								pData = (RGNDATA*)::GlobalLock(hData);
							}
							RECT* pr = (RECT*)&pData->Buffer;
							::SetRect(&pr[pData->rdh.nCount], x0, y, x, y+1);
							if (x0 < pData->rdh.rcBound.left)
								pData->rdh.rcBound.left = x0;
							if (y < pData->rdh.rcBound.top)
								pData->rdh.rcBound.top = y;
							if (x > pData->rdh.rcBound.right)
								pData->rdh.rcBound.right = x;
							if (y+1 > pData->rdh.rcBound.bottom)
								pData->rdh.rcBound.bottom = y+1;
							pData->rdh.nCount++;

							if (pData->rdh.nCount == 2000)
							{
								HRGN h = ::ExtCreateRegion(NULL, sizeof(RGNDATAHEADER) + (sizeof(RECT) * maxRects), pData);
								if (hRgn)
								{
									::CombineRgn(hRgn, hRgn, h, RGN_OR);
									::DeleteObject(h);
								}
								else
									hRgn = h;
								pData->rdh.nCount = 0;
								::SetRect(&pData->rdh.rcBound, MAXLONG, MAXLONG, 0, 0);
							}
						}
					}

					p32 -= bm32.bmWidthBytes;
				}

				HRGN h = ::ExtCreateRegion(NULL, sizeof(RGNDATAHEADER) + (sizeof(RECT) * maxRects), pData);
				if (hRgn)
				{
					::CombineRgn(hRgn, hRgn, h, RGN_OR);
					::DeleteObject(h);
				}
				else
					hRgn = h;

				::GlobalUnlock(hData);
				::GlobalFree(hData);
				::SelectObject(hDC, holdBmp2);
				::DeleteDC(hDC);
			}
			::SelectObject(hMemDC, holdBmp);
			::DeleteObject(hbm32);
		}
		::DeleteDC(hMemDC);
	}
	::DeleteObject(hBmp);
	return hRgn;
}
