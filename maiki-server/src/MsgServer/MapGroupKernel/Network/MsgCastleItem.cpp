#include "AllMsg.h"
#include "MsgCastleItem.h"
#include "CastleItem.h"
CMsgCastleItem::CMsgCastleItem()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgCastleItem::~CMsgCastleItem()
{
}
BOOL CMsgCastleItem::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_CASTLEITEM != this->GetType())
		return false;
	return true;
}
bool CMsgCastleItem::Create(CCastleItem* pItem, USHORT usOperType)
{
	CHECKF(pItem);

	CastleItemInfo_t	info;
	if(!pItem->GetInfo(&info))
		return false;

	m_pInfo->idMap			= info.idMap;
	m_pInfo->idItem			= info.id;
	m_pInfo->usOperType		= usOperType;
	m_pInfo->usBuildType	= info.usBuildType;
	m_pInfo->usPosX			= info.usPosX;
	m_pInfo->usPosY			= info.usPosY;

	m_unMsgType	=_MSG_CASTLEITEM;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgCastleItem::Process(void* pInfo)
{
}
