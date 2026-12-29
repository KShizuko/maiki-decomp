#include "CastleItem.h"
#include "MapGroup.h"
#include "User.h"
char	szCastleItemTable[]	= "cq_castleitem";
#include "Network/MsgCastleItem.h"
CCastleItem::CCastleItem()
{
	m_pData	= NULL;
}

CCastleItem::~CCastleItem()
{
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}
}

bool CCastleItem::CreateByRes(IRecordset* pRes)
{
	ASSERT(!m_pData);

	m_pData	= CGameCastleItemData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(pRes))
		return false;

	return true;
}
bool CCastleItem::CreateByInfo(const CastleItemInfo_t* pInfo)
{
	CHECKF(pInfo);
	CHECKF(NULL==m_pData);

	m_pData	= CGameCastleItemData::CreateNew();
	CHECKF(m_pData);
	IF_NOT(m_pData->Create(Database(), ID_NONE))
	{
		SAFE_RELEASE(m_pData);
		return false;
	}

	m_pData->SetInt(CASTLEITEMDATA_MAPID, pInfo->idMap);
	m_pData->SetInt(CASTLEITEMDATA_BUILDTYPE, pInfo->usBuildType);
	m_pData->SetInt(CASTLEITEMDATA_POSX, pInfo->usPosX);
	m_pData->SetInt(CASTLEITEMDATA_POSY, pInfo->usPosY);
	m_pData->SetInt(CASTLEITEMDATA_JOINDATE, pInfo->usJoinDate);
	m_pData->SetInt(CASTLEITEMDATA_LIFE, pInfo->ucLife);
	IF_NOT(m_pData->InsertRecord())
	{
		SAFE_RELEASE(m_pData);
		return false;
	}

	return true;
}

bool CCastleItem::DeleteRecord()
{
	CHECKF(m_pData);
	return m_pData->DeleteRecord();
}

void CCastleItem::SetInt(CASTLEITEMDATA idx, int nData, bool bUpdate)
{
	CHECK(m_pData);

	m_pData->SetInt(idx, nData);
	if(bUpdate)
		m_pData->Update();
}

bool CCastleItem::GetInfo(CastleItemInfo_t* pOutInfo)
{
	CHECKF(pOutInfo);

	pOutInfo->id			= GetID();
	pOutInfo->idMap			= GetInt(CASTLEITEMDATA_MAPID);
	pOutInfo->usBuildType	= (USHORT)GetInt(CASTLEITEMDATA_BUILDTYPE);
	pOutInfo->usPosX		= (USHORT)GetInt(CASTLEITEMDATA_POSX);
	pOutInfo->usPosY		= (USHORT)GetInt(CASTLEITEMDATA_POSY);
	return true;
}

void CCastleItem::SendInfo(CUser* pUser, USHORT usOperType)
{
	CHECK(pUser);

	CMsgCastleItem	msg;
	IF_OK(msg.Create(this, usOperType))
		pUser->BroadcastMapMsg(&msg, false);
}
