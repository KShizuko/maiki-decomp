#include "3DMagicMapItem.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include <new>
#undef SAFE_DELETE
#define SAFE_DELETE(p) { if(p) delete p; p=NULL; }

C3DMagicMapItem::C3DMagicMapItem()
{
	m_pUnit = NULL;
	m_nMoment = 0;
	memset(m_szStart, 0, sizeof(m_szStart));
	memset(m_szLast, 0, sizeof(m_szLast));
	memset(m_szEnd, 0, sizeof(m_szEnd));
}

C3DMagicMapItem::~C3DMagicMapItem()
{
	SAFE_DELETE(m_pUnit);
}
void C3DMagicMapItem::Show(void* pInfo)
{
	if(!m_pUnit || m_strName.size() == 0 || m_nMoment >= 2)
		return;
	CMyPos posWorld = m_pUnit->GetPos();
	CMyPos posScr;
	g_objGameMap.World2Screen(posWorld.x, posWorld.y, posScr.x, posScr.y);
	int nFontSize = CMyBitmap::GetFontSize();
	int nLen = m_strName.size();
	CMyPos posShow = {posScr.x, posScr.y - m_nNameHeight};
	g_objGameMap.MapScaleShowPos(posShow.x, posShow.y);
	posShow.x += -nFontSize/2*nLen/2;
	DWORD dwShadow = 0;
	if((m_dwNameColor & 0xff0000) < 0x200000 && (m_dwNameColor & 0xff00) < 0x2000 && (m_dwNameColor & 0xff) < 0x20)
		dwShadow = 0xaaaaaa;
	CMyPos posShadow = {posShow.x + 1, posShow.y + 1};
	g_objGameMap.m_InfoViewManager.AddStringView((char*)m_strName.c_str(), posShadow, dwShadow);
	g_objGameMap.m_InfoViewManager.AddStringView((char*)m_strName.c_str(), posShow, m_dwNameColor);
}
void C3DMagicMapItem::Process(void* pInfo)
{
	BOOL* pbOver = (BOOL*)pInfo;
	*pbOver = false;
	switch(m_nMoment)
	{
	case 0:
		{
			if(strcmp(m_szStart, "NULL") == 0)
				m_nMoment = 1;
			if(!m_pUnit)
			{
				m_pUnit = CTerainEffectUnit::CreateNew(m_szStart);
				if(!m_pUnit)
					m_nMoment = 1;
				else
				{
					CMyPos posWorld;
					g_objGameMap.Cell2World(m_posCell.x, m_posCell.y, posWorld.x, posWorld.y);
					m_pUnit->SetPos(posWorld);
					if(m_pUnit->Process())
					{
						m_nMoment = 1;
						SAFE_DELETE(m_pUnit);
					}
				}
			}
			else
			{
				if(m_pUnit->Process())
				{
					m_nMoment = 1;
					SAFE_DELETE(m_pUnit);
				}
			}
		}
		break;
	case 1:
		{
			if(strcmp(m_szLast, "NULL") == 0)
				m_nMoment = 2;
			if(!m_pUnit)
			{
				m_pUnit = CTerainEffectUnit::CreateNew(m_szLast);
				if(!m_pUnit)
					m_nMoment = 2;
				else
				{
					CMyPos posWorld;
					g_objGameMap.Cell2World(m_posCell.x, m_posCell.y, posWorld.x, posWorld.y);
					m_pUnit->SetPos(posWorld);
					if(m_pUnit->Process())
					{
						m_nMoment = 2;
						SAFE_DELETE(m_pUnit);
					}
				}
			}
			else
			{
				if(m_pUnit->Process())
				{
					m_nMoment = 2;
					SAFE_DELETE(m_pUnit);
				}
			}
		}
		break;
	case 2:
		{
			if(strcmp(m_szLast, "NULL") == 0)
				m_nMoment = 3;
			if(!m_pUnit)
			{
				m_pUnit = CTerainEffectUnit::CreateNew(m_szEnd);
				if(!m_pUnit)
					m_nMoment = 3;
				else
				{
					CMyPos posWorld;
					g_objGameMap.Cell2World(m_posCell.x, m_posCell.y, posWorld.x, posWorld.y);
					m_pUnit->SetPos(posWorld);
					if(m_pUnit->Process())
					{
						m_nMoment = 3;
						SAFE_DELETE(m_pUnit);
					}
				}
			}
			else
			{
				if(m_pUnit->Process())
				{
					m_nMoment = 3;
					SAFE_DELETE(m_pUnit);
				}
			}
		}
		break;
	case 3:
		{
			*pbOver = true;
		}
	}
	if(m_pUnit && g_objGameMap.IsPosVisible(m_posCell, 2))
		g_objGameMap.ApplyObjShow(this);
}
void C3DMagicMapItem::SetBgPos(CMyPos posBg)
{
	m_posBg = posBg;
}
void C3DMagicMapItem::GetBgPos(CMyPos& posBg)
{
	posBg = m_posBg;
}
BOOL C3DMagicMapItem::IsFocus()
{
	return false;
}
void C3DMagicMapItem::SetPos(CMyPos posCell)
{
	CMyPos posWorld;
	g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, m_posBg.x, m_posBg.y);
	C3DMapObj::SetPos(posCell);
}
BOOL C3DMagicMapItem::Create(OBJID idType, OBJID id)
{
	MapMagicItemInfo* pInfo = RoleDataQuery()->GetMapMagicItemInfo(idType);
	if(!pInfo)
		return false;
	char szDir[]="ini/tme/";
	m_id = id;
	sprintf(m_szStart, "%s%s", szDir, pInfo->szStart);
	sprintf(m_szLast, "%s%s", szDir, pInfo->szLast);
	sprintf(m_szEnd, "%s%s", szDir, pInfo->szEnd);
	m_strName = pInfo->szName;
	m_dwNameColor = pInfo->dwNameColor;
	m_nNameHeight = pInfo->nNameHeight;
	return true;
}
C3DMagicMapItem* C3DMagicMapItem::CreateNew(OBJID idType, OBJID id)
{
	C3DMagicMapItem* pItem = new (std::nothrow) C3DMagicMapItem;
	if(!pItem)
		return NULL;
	if(!pItem->Create(idType, id))
	{
		SAFE_DELETE(pItem);
		return NULL;
	}
	return pItem;
}
