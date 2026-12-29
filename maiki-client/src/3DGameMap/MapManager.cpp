#include "3DGameMap.h"
#include "3DMapEffect.h"
void CGameMap::AddMapItem(OBJID idMapItem, OBJID idItemType, USHORT usFlag, CMyPos posCell)
{
	m_objItemManager.AddMapItem(idMapItem, idItemType, usFlag, posCell);
}
void CGameMap::DelMapItem(OBJID idMapItem)
{
	m_objItemManager.DelMapItem(idMapItem);
}
C3DMapEffect* CGameMap::Add3DMapEffect(CMyPos posWorld, char* pszIndex, BOOL bDelSelf, BOOL bAlwaysShow)
{
	if (!pszIndex)
		return NULL;
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if (!pLayer)
		return NULL;
	C3DMapEffect* pEffect = C3DMapEffect::CreateNew(posWorld, pszIndex, bDelSelf, false, bAlwaysShow);
	if(pEffect)
		pLayer->AddMapObj(pEffect);
	return pEffect;
}
void CGameMap::Del3DMapEffect(C3DMapEffect* pEffect)
{
	CInteractiveLayer* pLayer = this->GetInteractiveLayer();
	if (pLayer)
		pLayer->Del3DMapEffect(pEffect);
}
MapItemInfo* CGameMap::GetFocusMapItem(CMyPos& posCell)
{
	return m_objItemManager.GetFocusItem(posCell);
}
void CGameMap::AddTerrainNpc(int nType, int nDir, OBJID id, CMyPos posCell)
{
	m_objTerrainObjManager.AddNpc(nType, nDir, id, posCell);
}
void CGameMap::DeleteTerrainNpc(OBJID id)
{
	m_objTerrainObjManager.Delete(id);
}
int CGameMap::SetTerrainNpcDir(OBJID id, int nDir)
{
	return m_objTerrainObjManager.SetDir(id, nDir);
}
int CGameMap::GetTerrainNpcDir(OBJID id)
{
	return m_objTerrainObjManager.GetDir(id);
}
void CGameMap::SetTerrainNpcPos(OBJID id, CMyPos posCell)
{
	m_objTerrainObjManager.SetPos(id, posCell);
}
void CGameMap::GetTerrainNpcPos(OBJID id, CMyPos& posCell)
{
	m_objTerrainObjManager.GetPos(id, posCell);
}
int CGameMap::GetTerrainNpcLook(OBJID id)
{
	return m_objTerrainObjManager.GetLook(id);
}
OBJID CGameMap::GetFocusTerrainNpc()
{
	return m_objTerrainObjManager.GetFocus();
}
BOOL CGameMap::IsTerrainNpcFocus(OBJID id)
{
	return m_objTerrainObjManager.IsFocus(id);
}
BOOL CGameMap::AddCastleMapObj(OBJID idType, int nDir, OBJID id, int nPosX, int nPosY, int nKind)
{
	return m_objCastleMapObjManager.AddMapObj(idType, nDir, id, nPosX, nPosY, nKind);
}
BOOL CGameMap::AddCastleRole(CRole* pRole, OBJID id, OBJID idType, int nPosX, int nPosY, int nKind)
{
	return m_objCastleMapObjManager.AddRole(pRole, id, idType, nPosX, nPosY, nKind);
}
BOOL CGameMap::DelCastleMapObj(OBJID id)
{
	return m_objCastleMapObjManager.DelObj(id);
}
int CGameMap::SetCastleMapObjDir(OBJID id, int nDir)
{
	return m_objCastleMapObjManager.SetDir(id, nDir);
}
int CGameMap::GetCastleMapObjDir(OBJID id)
{
	return m_objCastleMapObjManager.GetDir(id);
}
void CGameMap::SetCastleMapObjPos(OBJID id, int nPosX, int nPosY)
{
	m_objCastleMapObjManager.SetPos(id, nPosX, nPosY);
}
void CGameMap::GetCastleMapObjPos(OBJID id, CMyPos& posCell)
{
	m_objCastleMapObjManager.GetPos(id, posCell);
}
BOOL CGameMap::IsCastleMapObjFocus(OBJID id)
{
	return m_objCastleMapObjManager.IsFocus(id);
}
void CGameMap::SetCastleMapObjARGB(OBJID id, DWORD dwARGB)
{
	m_objCastleMapObjManager.SetARGB(id, dwARGB);
}
void CGameMap::ShowCastleMapObj()
{
	m_objCastleMapObjManager.Show();
}
BOOL CGameMap::CanPlaceCastleMapObj()
{
	return m_objCastleMapObjManager.CanPlace();
}
void CGameMap::ClearCastleMapObj()
{
	m_objCastleMapObjManager.Clear();
}
