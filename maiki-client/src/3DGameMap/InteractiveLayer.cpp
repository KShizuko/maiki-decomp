#pragma warning(disable:4786)
#include <new>
#include "InteractiveLayer.h"
#include "2DMapCoverObj.h"
#include "2DMapTerrainObj.h"
#include "Hero.h"
#include "3DMapEffect.h"
#include "3DMapEffectNew.h"
#include "3DGameMap.h"
#include "3DMapSimpleObj.h"
#include "MapSound.h"
CInteractiveLayer::CInteractiveLayer()
{
	m_setMapObj.clear();
}
CInteractiveLayer::~CInteractiveLayer()
{
	this->ClearMapObj();
}
void CInteractiveLayer::Show(CMyPos posShow)
{
	BOOL bShowHero = false;

	g_objGameMap.ShowCastleMapObj();
	int nAmount = m_setMapObjShow.size();
	for(int i = 0; i < nAmount; i++)
	{
		CMapObj* pObj = m_setMapObjShow[i];
		if(pObj)
		{
			pObj->GetObjType();
			if(pObj->GetObjType() != MAP_TERRAIN_PART && pObj->GetObjType() != 20 && pObj->GetObjType() != MAP_PLAYER)
			{
				if(pObj->GetObjType() == MAP_ROLE ||
					pObj->GetObjType() == MAP_HERO ||
					pObj->GetObjType() == MAP_PUZZLE ||
					pObj->GetObjType() == MAP_3DEFFECT ||
					pObj->GetObjType() == MAP_3DEFFECTNEW)
					pObj->SetARGB(0xffffffff);
				else
					pObj->SetARGB(g_objGameMap.GetARGB());
			}
			pObj->Show(NULL);
		}
	}
	m_setMapObjShow.clear();
}
void CInteractiveLayer::Process(void* pInfo)
{
	m_setMapObjShow.clear();
	int nAmount = m_setMapObj.size();
	int i;
	for(i = 0; i < nAmount; i++)
	{
		CMapObj* pObj = m_setMapObj[i];
		if(pObj && pObj->GetObjType() == MAP_TERRAIN)
		{
			C2DMapTerrainObj* pTerrainObj =  (C2DMapTerrainObj*)pObj;
			if(pTerrainObj)
				pTerrainObj->Process(pInfo);
		}	 
	}
	
	for(i = nAmount-1; i >= 0; i--)
	{		
		CMapObj* pObj = m_setMapObj[i];
		if(pObj && pObj->GetObjType() == MAP_TERRAIN)
			continue;
		switch(pObj->GetObjType())
		{
		case MAP_COVER:
			{
				CMyPos pos;
				g_objHero.GetWorldPos(pos);
				C2DMapCoverObj* pCoverObj =  (C2DMapCoverObj*)pObj;
				if(pCoverObj)
					pCoverObj->Process(&pos);
			}
			break;
		case MAP_TERRAIN:
			break;

		case MAP_HERO:
			{
				CHero* pHero =  (CHero*)pObj;
				if(pHero)
					pHero->Process(pInfo);
			}
			break;
			
		case MAP_PLAYER:
			{
			 
				CPlayer* pPlayer =  (CPlayer*)pObj;
				if(pPlayer)
					pPlayer->Process(pInfo);
			}			
			break;

		case MAP_3DSIMPLE:
			{
				C3DMapSimpleObj* p3DMapSimpleObj = (C3DMapSimpleObj*) pObj;
				pObj->Process(NULL);
				if(p3DMapSimpleObj->IsDie())
				{
					this->DelObj(p3DMapSimpleObj, 1);
				}
			}
			break;
			
		case MAP_3DEFFECT:
		case MAP_3DEFFECTNEW:
			{
				BOOL bOver;
				pObj->Process(&bOver);
				if(bOver)
					this->DelObj(pObj, 1);
			}
			break;
		case MAP_3DMAGICMAPITEM:
			{
				BOOL bOver;
				pObj->Process(&bOver);
				if(bOver)
					this->DelObj(pObj, 1);
			}
			break;
		case MAP_3DNPC:
			{
				pObj->Process(NULL);
			}
			break;
		case MAP_SOUND:
			{
				pObj->Process(NULL);
			}
			break;
		default:
			pObj->Process(NULL);
			break;
		}		
	}
}
int  CInteractiveLayer::GetType()
{
	return LAYER_INTERACTIVE;
}
CInteractiveLayer* CInteractiveLayer::CreateNew()
{
	CInteractiveLayer* pLayer = new (std::nothrow) CInteractiveLayer;
	return pLayer;
}
void CInteractiveLayer::ClearMapObj()
{
	int nAmount = m_setMapObj.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMapObj* pObj = m_setMapObj[i];
		if(!pObj)
			continue;
		
		BOOL bDel = true;
		if((pObj->GetObjType() == MAP_HERO) ||
			(pObj->GetObjType() == MAP_PLAYER))
			bDel = false;
		
		if(bDel)
			SAFE_DELETE(pObj);
	}
	m_setMapObj.clear();
	m_setMapObjShow.clear();
}
void CInteractiveLayer::AddMapObj(CMapObj* pObj)
{
	if(!pObj)
		return;

	DWORD dwAmount = m_setMapObj.size();
	for(DWORD i = 0; i < dwAmount; i++)
	{
		if(m_setMapObj[i] == pObj)
		{
			this->DelObj(pObj, 1);
			break;
		}
	}
	m_setMapObj.push_back(pObj);
	if(pObj->GetObjType() == MAP_TERRAIN)
	{
		C2DMapTerrainObj* pTerrainObj = (C2DMapTerrainObj*)pObj;
		this->PlaceTerrainObj(pTerrainObj);
	}
}
void CInteractiveLayer::DelObj(CMapObj* pObj, BOOL bDelShow)
{
	if(!pObj)
		return;
	int nAmount = m_setMapObj.size();
	for(int i = nAmount-1; i >= 0; i--)
	{
		CMapObj* pMyObj = m_setMapObj[i];
		if(pMyObj == pObj)
		{
			m_setMapObj.erase(m_setMapObj.begin()+i);
			if(pObj->GetObjType() == MAP_TERRAIN)
			{
				C2DMapTerrainObj* pTerrainObj = (C2DMapTerrainObj*)pObj;
				this->DisplaceTerrainObj(pTerrainObj);
			}
			BOOL bDel = true;
			if((pObj->GetObjType() == MAP_HERO) ||
				(pObj->GetObjType() == MAP_PLAYER))
				bDel = false;

			if(bDel)
			{
				if(bDelShow)
				{
					for(int j = m_setMapObjShow.size()-1; j >= 0; j--)
					{
						if(m_setMapObjShow[j] == pObj)
							m_setMapObjShow.erase(m_setMapObjShow.begin()+j);
					}
				}
				SAFE_DELETE(pObj);
			}
			return;
		}
	}
}
void CInteractiveLayer::LoadDataLayer(FILE* fp)
{
	if(!fp)
		return;
	int nAmount = 0;
	fread(&nAmount, sizeof(int), 1, fp);
	
	for(int i = 0; i < nAmount; i++)
	{
		int nMapObjType;
		fread(&nMapObjType, sizeof(int), 1, fp);
		
		switch(nMapObjType)
		{
		case MAP_COVER:
			{
				C2DMapCoverObj* pCoverObj = new (std::nothrow) C2DMapCoverObj;
				if(pCoverObj)
				{
					pCoverObj->LoadDataObj(fp);
					this->AddMapObj(pCoverObj);
				}
			}
			break;
		case MAP_TERRAIN:
			{
				C2DMapTerrainObj* pTerrainObj = new (std::nothrow) C2DMapTerrainObj;
				if(pTerrainObj)
				{
					pTerrainObj->LoadData(fp);
					this->AddMapObj(pTerrainObj);
				}
			}
			break;
		case MAP_SOUND:
			{
				CMapSound* pObj = new (std::nothrow) CMapSound;
				if(pObj)
				{
					pObj->LoadDataObj(fp);
					this->AddMapObj(pObj);
				}
			}
			break;
		case MAP_3DEFFECT:
			{
				C3DMapEffect* pEffect = new (std::nothrow) C3DMapEffect;
				if(pEffect)
				{
					pEffect->LoadDataObj(fp);
					this->AddMapObj(pEffect);
				}
			}
			break;
		case MAP_3DEFFECTNEW:
			{
				C3DMapEffectNew* pEffect = new (std::nothrow) C3DMapEffectNew;
				if(pEffect)
				{
					pEffect->LoadDataObj(fp);
					this->AddMapObj(pEffect);
				}
			}
			break;
		default:
			break;
		}
	}
	
	
}
C2DMapTerrainObjPart*  CInteractiveLayer::Get2DFocusMapTerrainObjPart()
{
	DEQUE_MAPOBJ setPartObj;
	setPartObj.clear();
	int nAmount = m_setMapObj.size();
	for(int k = 0; k < nAmount; k++)
	{
		CMapObj* pObj = m_setMapObj[k];
		if(pObj && pObj->GetObjType() == MAP_TERRAIN)
		{
			C2DMapTerrainObj* pTerrainObj = (C2DMapTerrainObj*)pObj;
			int nPartAmount = pTerrainObj->GetPartAmount();
			for(int l = 0; l < nPartAmount; l++)
			{
				C2DMapTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(l);	
				if(pPart)
				{
					CMyPos posPart;
					pPart->GetPos(posPart);
					if(g_objGameMap.IsPosVisible(posPart))
					{
						setPartObj.push_back(pPart);
					}
				}
			}			
		}
	}

	DEQUE_MAPOBJ setPartTest;
	setPartTest.clear();
	int nPartAmount = setPartObj.size();
	for(int j = 0; j < nPartAmount; j++)
	{
		C2DMapTerrainObjPart* pPart = (C2DMapTerrainObjPart*)setPartObj[j];	
		this->ApplyShow(pPart, setPartTest);
	}
	setPartObj.clear();

	C2DMapTerrainObjPart* pReturn = NULL; 
	int nTestPartAmount = setPartTest.size();
	int nFocusAmount = 0;
	for(int n = 0; n < nTestPartAmount; n++)
	{
		C2DMapTerrainObjPart* pPart = (C2DMapTerrainObjPart*)setPartTest[n];
		if(pPart && pPart->IsFocus())
		{
			pReturn = pPart;
			nFocusAmount ++;
		}
	}
	setPartTest.clear();
	return pReturn;
}

void CInteractiveLayer::ApplyShow(CMapObj* pNewObj)
{
	if(!pNewObj)
		return;
	UINT i;
	DWORD dwSize	=m_setMapObjShow.size();
	if(pNewObj->GetObjType() != MAP_TERRAIN_PART)
	{
		for(i = 0; i < dwSize; i++)
		{
			CMapObj* pObj =  m_setMapObjShow[i];
			if(pObj && pObj->GetObjType() == MAP_TERRAIN_PART)
			{
				C2DMapTerrainObjPart* pPart = (C2DMapTerrainObjPart*)pObj;
				CMyPos posCell;
				pNewObj->GetPos(posCell);
				if(pPart)
				{
					if(pPart->InMyBase(posCell))
					{
						pPart->AddObj(pNewObj);
						return;
					}
				}
			}
			
		}
	}
	CMyPos posNewObj;
	pNewObj->GetPos(posNewObj);
	int nNewObjX = posNewObj.x;
	int nNewObjY = posNewObj.y;

	int nOverLayAfter = -1;
	for(i=0; i<dwSize; i++)
	{

		CMapObj* pOldObj	=m_setMapObjShow[i];
		if(!pOldObj)
			continue;
CMyPos posOldObj;
		pOldObj->GetPos(posOldObj);
		int nOldObjX = posOldObj.x;
		int nOldObjY = posOldObj.y;
		
		CMySize sizeOldObj, sizeNewObj;
		g_objGameMap.GetMapObjSize(sizeOldObj, pOldObj);
		g_objGameMap.GetMapObjSize(sizeNewObj, pNewObj);
	 
		if ((nNewObjX-sizeNewObj.iWidth+1)-nOldObjX > 0 ||
			(nOldObjX-sizeOldObj.iWidth+1)-nNewObjX > 0)
		{
			
			if ((nNewObjY-sizeNewObj.iHeight+1)-nOldObjY > 0 ||
				(nOldObjY-sizeOldObj.iHeight+1)-nNewObjY > 0)
			{
			}
			else
			{
				if (nNewObjX < nOldObjX) 
				{
					int bInsert =i;
					for(int n=i-1;n>=0;n--)
					{
						CMapObj* pObj	=m_setMapObjShow[n];
						if (!pObj)
							continue;
					 
						CMyPos posOldObj;
						pObj->GetPos(posOldObj);
						int nObjX = posOldObj.x;
						int nObjY = posOldObj.y;					 
						if((nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY < nObjX+nObjY) && n>nOverLayAfter)
							bInsert = n;
						else
						{					
							break;
						}
					}
					nOverLayAfter=-1;
					m_setMapObjShow.insert(m_setMapObjShow.begin()+bInsert, pNewObj);
					break;
				}
				else
				{
					nOverLayAfter = i;
					for(int n=i+1;n<dwSize;n++)
					{
						CMapObj* pObj	=m_setMapObjShow[n];
						if (!pObj)
							continue;
						CMyPos posOldObj;
						pObj->GetPos(posOldObj);
						int nObjX = posOldObj.x;
						int nObjY = posOldObj.y;

						if(nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY > nObjX+nObjY)
							nOverLayAfter = n;
						else
						{						
							break;;
						}
					}
				}
			}
		}
		else
		{
			if (nNewObjY < nOldObjY)
			{
				int bInsert =i;
				for(int n=i-1;n>=0;n--)
				{
					CMapObj* pObj	=m_setMapObjShow[n];
					if (!pObj)
						continue;
					CMyPos posOldObj;
					pObj->GetPos(posOldObj);
					int nObjX = posOldObj.x;
					int nObjY = posOldObj.y;

					if((nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY < nObjX+nObjY) && n>nOverLayAfter)
						bInsert = n;
					else
					{				
						break;
					}
				}
				nOverLayAfter = -1;
				m_setMapObjShow.insert(m_setMapObjShow.begin()+bInsert, pNewObj);
				break;
			}	
			else
			{
				nOverLayAfter =i;
				for(int n=i+1;n<dwSize;n++)
				{
					CMapObj* pObj	=m_setMapObjShow[n];
					if (!pObj)
						continue;
					CMyPos posOldObj;
					pObj->GetPos(posOldObj);
					int nObjX = posOldObj.x;
					int nObjY = posOldObj.y;

					if(nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY > nObjX+nObjY)
						nOverLayAfter = n;
					else
					{				 
						break;
					}
				}				
			}
		}				
	}
	if(nOverLayAfter!=-1)
	{
		if(nOverLayAfter >=m_setMapObjShow.size()-1)
			m_setMapObjShow.push_back(pNewObj);
		else
			m_setMapObjShow.insert(m_setMapObjShow.begin()+nOverLayAfter + 1, pNewObj);
	}
	else
	{	
		if (i >= dwSize)
		{
			int n;
			for (n=0; n<dwSize; n++)
			{
				CMapObj* pOldObj	=m_setMapObjShow[n];
				if (!pOldObj)
					continue;
				CMyPos posOldObj;
				pOldObj->GetPos(posOldObj);
				int nOldObjX = posOldObj.x;
				int nOldObjY = posOldObj.y;
		
				if (nNewObjX+nNewObjY < nOldObjX+nOldObjY)
				{
					m_setMapObjShow.insert(m_setMapObjShow.begin()+n, pNewObj);
					break;
				}
			}
			if(n>=dwSize)
				m_setMapObjShow.push_back(pNewObj);
		}
	}	
}

void CInteractiveLayer::ApplyShow(CMapObj* pNewObj, DEQUE_MAPOBJ& m_setApply)
{
	if(!pNewObj)
		return;
	UINT i;
	DWORD dwSize	=m_setApply.size();
	if(pNewObj->GetObjType() != MAP_TERRAIN_PART)
	{
		for(i = 0; i < dwSize; i++)
		{
			CMapObj* pObj =  m_setApply[i];
			if(pObj && pObj->GetObjType() == MAP_TERRAIN_PART)
			{
				C2DMapTerrainObjPart* pPart = (C2DMapTerrainObjPart*)pObj;
				CMyPos posCell;
				pNewObj->GetPos(posCell);
				if(pPart)
				{
					if(pPart->InMyBase(posCell))
					{
						pPart->AddObj(pNewObj);
						return;
					}
				}
			}
			
		}
	}
	CMyPos posNewObj;
	pNewObj->GetPos(posNewObj);
	int nNewObjX = posNewObj.x;
	int nNewObjY = posNewObj.y;
	int nOverLayAfter=-1;
	
	for(i=0; i<dwSize; i++)
	{
		CMapObj* pOldObj	=m_setApply[i];
		if(!pOldObj)
			continue;
CMyPos posOldObj;
		pOldObj->GetPos(posOldObj);
		int nOldObjX = posOldObj.x;
		int nOldObjY = posOldObj.y;
		
		CMySize sizeOldObj, sizeNewObj;
		g_objGameMap.GetMapObjSize(sizeOldObj, pOldObj);
		g_objGameMap.GetMapObjSize(sizeNewObj, pNewObj);

		if ((nNewObjX-sizeNewObj.iWidth+1)-nOldObjX > 0 ||
			(nOldObjX-sizeOldObj.iWidth+1)-nNewObjX > 0)
		{
			
			if ((nNewObjY-sizeNewObj.iHeight+1)-nOldObjY > 0 ||
				(nOldObjY-sizeOldObj.iHeight+1)-nNewObjY > 0)
			{
			}
			else
			{
				if (nNewObjX < nOldObjX) 
				{
					int bInsert =i;
					for(int n=i-1;n>=0;n--)
					{
						CMapObj* pObj	=m_setApply[n];
						if (!pObj)
							continue;
					 
						CMyPos posOldObj;
						pObj->GetPos(posOldObj);
						int nObjX = posOldObj.x;
						int nObjY = posOldObj.y;

					 
						if((nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY < nObjX+nObjY) && n>nOverLayAfter)
							bInsert = n;
						else
							break;
					}
					
					m_setApply.insert(m_setApply.begin()+bInsert, pNewObj);
					break;
				}
				else
				{
					nOverLayAfter = i;
					for(int n=i+1;n<dwSize;n++)
					{
						CMapObj* pObj	=m_setApply[n];
						if (!pObj)
							continue;
						CMyPos posOldObj;
						pObj->GetPos(posOldObj);
						int nObjX = posOldObj.x;
						int nObjY = posOldObj.y;

						if(nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY > nObjX+nObjY)
							nOverLayAfter = n;
						else
							break;
					}
				}
			}
		}
		else
		{
			if (nNewObjY < nOldObjY)
			{
				int bInsert =i;
				for(int n=i-1;n>=0;n--)
				{
					CMapObj* pObj	=m_setApply[n];
					if (!pObj)
						continue;
					CMyPos posOldObj;
					pObj->GetPos(posOldObj);
					int nObjX = posOldObj.x;
					int nObjY = posOldObj.y;

					if((nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY < nObjX+nObjY) && n>nOverLayAfter)
						bInsert = n;
					else
						break;
				}
				
				m_setApply.insert(m_setApply.begin()+bInsert, pNewObj);
				break;
			}	
			else
			{
				nOverLayAfter =i;
				for(int n=i+1;n<dwSize;n++)
				{
					CMapObj* pObj	=m_setApply[n];
					if (!pObj)
						continue;
					CMyPos posOldObj;
					pObj->GetPos(posOldObj);
					int nObjX = posOldObj.x;
					int nObjY = posOldObj.y;

					if(nOldObjX+nOldObjY == nObjX+nObjY || nNewObjX+nNewObjY > nObjX+nObjY)
						nOverLayAfter = n;
					else
						break;
				}
				
			}
		}			
		
	}
	if(nOverLayAfter!=-1)
	{
		if(nOverLayAfter >=m_setApply.size()-1)
			m_setApply.push_back(pNewObj);
		else
			m_setApply.insert(m_setApply.begin()+nOverLayAfter + 1, pNewObj);
	}
	else
	{	
		if (i >= dwSize)
		{
			int n;
			for (n=0; n<dwSize; n++)
			{
				CMapObj* pOldObj	=m_setApply[n];
				if (!pOldObj)
					continue;
				CMyPos posOldObj;
				pOldObj->GetPos(posOldObj);
				int nOldObjX = posOldObj.x;
				int nOldObjY = posOldObj.y;
		
				if (nNewObjX+nNewObjY < nOldObjX+nOldObjY)
				{
					m_setApply.insert(m_setApply.begin()+n, pNewObj);
					break;
				}
			}
			if(n>=dwSize)
				m_setApply.push_back(pNewObj);
		}
	}	
}
void CInteractiveLayer::PlaceTerrainObj(C2DMapTerrainObj* pTerrainObj)
{
	if(!pTerrainObj)
		return;
	if(!pTerrainObj->GetFixed())
		return;
	int nAmount = pTerrainObj->GetPartAmount();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(i);
		if(!pPart)
			return;
		CMySize sizePart;
		pPart->GetBase(sizePart);
		for(int j = 0; j < sizePart.iHeight; j++)
		{
			for(int k = 0; k < sizePart.iWidth; k++)
			{
				CLayer* pLayer = pPart->GetLayer(k, j);
				if(!pLayer)
					continue;
				CMyPos posCell;
				pPart->GetPos(posCell);
				posCell.x -= k;
				posCell.y -= j;
				short sAltitude = g_objGameMap.GetBaseAltitude(posCell.x, posCell.y);
				g_objGameMap.AddCellLayer(posCell.x, posCell.y, pLayer->usMask, (short)(pLayer->sAltitude + sAltitude), pLayer->usTerrain);
			}
		}
	}
}
void CInteractiveLayer::DisplaceTerrainObj(C2DMapTerrainObj* pTerrainObj)
{
	if(!pTerrainObj)
		return;
	if(!pTerrainObj->GetFixed())
		return;
	int nAmount = pTerrainObj->GetPartAmount();
	for(int i = 0; i < nAmount; i++)
	{
		C2DMapTerrainObjPart* pPart = pTerrainObj->GetPartByIndex(i);
		if(!pPart)
			return;
		CMySize sizePart;
		pPart->GetBase(sizePart);
		for(int j = 0; j < sizePart.iHeight; j++)
		{
			for(int k = 0; k < sizePart.iWidth; k++)
			{
				CMyPos posCell;
				pPart->GetPos(posCell);
				posCell.x -= k;
				posCell.y -= j;
				g_objGameMap.DelCellLayer(posCell.x, posCell.y);
			}
		}
	}
}
void CInteractiveLayer::Del3DMapEffect(C3DMapEffect* pEffect)
{
	int nAmount = m_setMapObj.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		CMapObj* pObj = m_setMapObj[i];
		if(pObj && (pObj->GetObjType() == MAP_3DEFFECT || pObj->GetObjType() == MAP_3DEFFECTNEW) && pEffect == pObj)
		{
			pEffect->Die();
			return;
		}
	}
}
int CInteractiveLayer::GetObjAmount()
{
	return m_setMapObj.size();
}
CMapObj* CInteractiveLayer::GetObjByIndex(int nIndex)
{
	if((nIndex<0) || (nIndex >= m_setMapObj.size()))
		return NULL;
	return m_setMapObj[nIndex];
}
OBJID CInteractiveLayer::Get3DMapItem(CMyPos posCell)
{
	int nAmount = m_setMapObj.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMapObj* pObj = m_setMapObj[i];
		CMyPos posObj;
		pObj->GetPos(posObj);
		if((pObj->GetObjType() == MAP_3DITEM || pObj->GetObjType() == MAP_2DITEM) && posObj.x == posCell.x && posObj.y == posCell.y)
			return *(OBJID*)((char*)pObj + 0x18);
	}
	return ID_NONE;
}
