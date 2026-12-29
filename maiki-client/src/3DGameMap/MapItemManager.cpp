#include "MapItemManager.h"
#include "3DGamemap.h"
#include "Hero.h"
CMapItemManager::CMapItemManager()
{
	m_dwFlagBegin = (DWORD)-1;
	m_dwLastDisappear = 0;
}

CMapItemManager::~CMapItemManager()
{
	this->Destroy();
}
void CMapItemManager::Process()
{
	CMyPos posHero = g_objHero.GetAlignPos();

	int nAmount = m_setItemInfo.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		if(pInfo)
		{
			if(posHero.x > 0 && posHero.y > 0)
			{
				if(g_objGameMap.Outof9Block(posHero, pInfo->posCell))
				{
					CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
					if(pLayer)
					{
						pLayer->DelObj(pInfo->pMapItem, 1);
					}

					m_setItemInfo.erase(m_setItemInfo.begin()+i);
					SAFE_DELETE(pInfo);
				}
			}
		}
	}
}
void CMapItemManager::ProcessFlagItem()
{
	DWORD dwNow = ::TimeGet();
	VECTOR_MAPITEMINFO::iterator it = m_setItemInfo.begin();
	while(it != m_setItemInfo.end())
	{
		MapItemInfo* pInfo = *it;
		if(pInfo)
		{
			if((pInfo->usFlag & 2) == 2 && dwNow - m_dwFlagBegin > 3000 && dwNow - m_dwLastDisappear > 1000)
			{
				m_dwLastDisappear = dwNow;
				pInfo->pMapItem->AddEffect("ArmDisappear");
				pInfo->pMapItem->AddEffect("DistrainWord");
				pInfo->pMapItem->SetDisappear();
				it = m_setItemInfo.erase(it);
			}
			else
				it++;
		}
	}
	if(this->GetFlagItemAmount() <= 0)
		m_dwFlagBegin = (DWORD)-1;
}
short CMapItemManager::GetFlagItemAmount()
{
	int nFlagAmount = 0;
	int nAmount = m_setItemInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		if((m_setItemInfo[i]->usFlag & 2) == 2)
			nFlagAmount++;
	}
	return (short)nFlagAmount;
}

void CMapItemManager::AddMapItem(OBJID idMapItem, OBJID idItemType, USHORT usFlag, CMyPos posCell)
{
	int nAmount = m_setItemInfo.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		if (idMapItem == pInfo->idMapItem)
			return;
	}

	if(this->GetFlagItemAmount() == 0 && (usFlag & 2) == 2)
		m_dwFlagBegin = ::TimeGet();

	MapItemInfo* pInfo = new (std::nothrow) MapItemInfo;
	MYASSERT(pInfo);

	pInfo->pMapItem		= C2DMapItem::CreateNew(posCell, idMapItem, idItemType);
	pInfo->idItemType	= idItemType;
	pInfo->idMapItem	= idMapItem;
	pInfo->posCell		= posCell;
	pInfo->usFlag		= usFlag;
	if(!pInfo->pMapItem)
	{
		SAFE_DELETE(pInfo);
		return;
	}

	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if(pLayer)
		pLayer->AddMapObj(pInfo->pMapItem);

	m_setItemInfo.push_back(pInfo);
}
void CMapItemManager::DelMapItem(OBJID idMapItem)
{
	int nAmount = m_setItemInfo.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		if((pInfo) && (pInfo->idMapItem == idMapItem))
		{
			CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
			if(pLayer)
			{
				pLayer->DelObj(pInfo->pMapItem, 1);
			}

			m_setItemInfo.erase(m_setItemInfo.begin()+i);
			SAFE_DELETE(pInfo);
			break;
		}
	}
}
void CMapItemManager::Destroy()
{
	int nAmount = m_setItemInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		SAFE_DELETE(pInfo);
	}
	m_setItemInfo.clear();
}
MapItemInfo* CMapItemManager::GetFocusItem(CMyPos& posCell)
{
	CMyPos posMouse;
	::MouseCheck(posMouse.x, posMouse.y);
	g_objGameMap.MapScaleMousePos(posMouse.x, posMouse.y);
	int nAmount = m_setItemInfo.size();
	DWORD dwDist = 9999999;
	const DWORD dwFocusRange = 32;
	MapItemInfo* pFocusInfo = NULL;
	for(int i = 0; i < nAmount; i ++)
	{
		MapItemInfo* pInfo = m_setItemInfo[i];
		if(pInfo)
		{
			CMyPos posCenter;
			g_objGameMap.Cell2Screen(pInfo->posCell.x, pInfo->posCell.y, posCenter.x, posCenter.y);
			DWORD dwMyDist = (posMouse.x - posCenter.x) * 
								(posMouse.x - posCenter.x) + 
								(posMouse.y - posCenter.y) * 
								(posMouse.y - posCenter.y);

			pInfo->pMapItem->BeShowName(false);
			if((dwMyDist < dwFocusRange * dwFocusRange) && (dwMyDist < dwDist))
			{
				dwDist = dwMyDist;
				pFocusInfo = pInfo;
			}
		}
	}
	if(pFocusInfo)
	{
		pFocusInfo->pMapItem->BeShowName(true);
		posCell = pFocusInfo->posCell;
	}

	return pFocusInfo;
}
