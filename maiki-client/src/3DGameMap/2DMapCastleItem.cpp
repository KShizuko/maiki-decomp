#include "2DMapCastleItem.h"
#include "3DGameMap.h"
#include "InteractiveLayer.h"
#include "GameDataSet.h"
#include "ND_Bitmap.h"

C2DMapCastleItem::C2DMapCastleItem()
{
	m_nFrameIndex = 0;
	m_dwTimeBegin = ::TimeGet();
	m_posCell.x = 0;
	m_posCell.y = 0;
	m_posOffset.x = 0;
	m_posOffset.y = 0;
	m_sizeBase.iWidth = 1;
	m_sizeBase.iHeight = 1;
	m_nData3C = 1;
	m_dwFrameInterval = 200;
	m_dwARGB = 0xFFFFFFFF;
}

C2DMapCastleItem::~C2DMapCastleItem()
{
}

void C2DMapCastleItem::Show(void* pInfo)
{
	IAni* pAni = GameDataSetQuery()->GetDataAni(m_strAniFile.c_str(), m_strAniTitle.c_str(), EXIGENCE_NORMAL, 30000);
	if (!pAni)
		return;
	int nAmount = pAni->GetFrameAmount();
	if (m_dwFrameInterval == 0)
		m_dwFrameInterval = 1;
	m_nFrameIndex = ((::TimeGet() - m_dwTimeBegin) / m_dwFrameInterval) % nAmount;
	CMyBitmap* pBmp = pAni->GetFrame(m_nFrameIndex);
	if (!pBmp)
		return;

	CMyPos posWorld, posScr, posShow;
	g_objGameMap.Cell2World(m_posCell.x, m_posCell.y, posWorld.x, posWorld.y);
	g_objGameMap.World2Screen(posWorld.x, posWorld.y, posScr.x, posScr.y);
	posShow.x = m_posOffset.x + posScr.x;
	posShow.y = m_posOffset.y + posScr.y;
	g_objGameMap.MapScaleShowPos(posShow.x, posShow.y);

	unsigned char ucA, ucR, ucG, ucB;
	ucA = m_dwARGB >> 24;
	ucR = (unsigned char)(m_dwARGB >> 16);
	ucG = (unsigned char)(m_dwARGB >> 8);
	ucB = (unsigned char)m_dwARGB;
	pBmp->SetColor(ucA, ucR, ucG, ucB);

	CMySize sizeBmp;
	pBmp->GetSize(sizeBmp.iWidth, sizeBmp.iHeight);
	sizeBmp.iWidth = g_objGameMap.GetScale() * sizeBmp.iWidth / _NORMAL_SCALE;
	sizeBmp.iHeight = g_objGameMap.GetScale() * sizeBmp.iHeight / _NORMAL_SCALE;
	pBmp->ShowEx(posShow.x, posShow.y, NULL, sizeBmp.iWidth, sizeBmp.iHeight, 0, 0, 0);
}

void C2DMapCastleItem::Process(void* pInfo)
{
	if (g_objGameMap.IsPosVisible(m_posCell, 8))
	{
		CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
		if (pLayer)
			pLayer->ApplyShow(this);
	}
}

void C2DMapCastleItem::SetOffset(int nOffsetX, int nOffsetY)
{
	m_posOffset.x = nOffsetX;
	m_posOffset.y = nOffsetY;
}

CMyPos C2DMapCastleItem::GetOffset()
{
	return m_posOffset;
}

int C2DMapCastleItem::GetObjType()
{
	return 20;
}

BOOL C2DMapCastleItem::IsFocus()
{
	IAni* pAni = GameDataSetQuery()->GetDataAni(m_strAniFile.c_str(), m_strAniTitle.c_str(), EXIGENCE_NORMAL, 30000);
	if (!pAni)
		return false;
	CMyBitmap* pBmp = pAni->GetFrame(m_nFrameIndex);
	if (!pBmp)
		return false;

	CMyPos posMouse;
	::MouseCheck(posMouse.x, posMouse.y);
	g_objGameMap.MapScaleMousePos(posMouse.x, posMouse.y);
	CMyPos posCell;
	this->GetPos(posCell);
	CMyPos posWorld, posScr;
	g_objGameMap.Cell2World(posCell.x, posCell.y, posWorld.x, posWorld.y);
	g_objGameMap.World2Screen(posWorld.x, posWorld.y, posScr.x, posScr.y);
	posScr.x += this->GetOffset().x;
	posScr.y += this->GetOffset().y;
	CMyPos posPoint;
	posPoint.x = posMouse.x - posScr.x;
	posPoint.y = posMouse.y - posScr.y;
	return !pBmp->IsTransparent(posPoint);
}

void C2DMapCastleItem::SetData3C(int nData)
{
	m_nData3C = nData;
}

BOOL C2DMapCastleItem::Create(const char* pszAniFile, const char* pszAniTitle)
{
	if (!pszAniFile || !pszAniTitle)
		return false;
	m_strAniFile = pszAniFile;
	m_strAniTitle = pszAniTitle;
	return true;
}

void C2DMapCastleItem::SetBase(CMySize infoSize)
{
	m_sizeBase = infoSize;
}

void C2DMapCastleItem::GetBase(CMySize& infoSize)
{
	infoSize = m_sizeBase;
}
