#include "AllMsg.h"
#include "MsgPKItem.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "PKItemMgr.h"
CMsgPKItem::CMsgPKItem()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgPKItem::~CMsgPKItem()		{ }
BOOL CMsgPKItem::Create(USHORT usAction, OBJID idUser, const PKITEM_MSG_INFO* buf, int nSize, DWORD dwData)
{
	CHECKF(buf && nSize >= 0 && nSize <= 12);

	this->Init();
	m_unMsgType	=_MSG_PKITEM;
	m_unMsgSize	=nSize*sizeof(PKITEM_MSG_INFO) + sizeof(MSG_Info)-sizeof(PKITEM_MSG_INFO);

	m_pInfo->idUser		= idUser;
	m_pInfo->usAction	= usAction;
	m_pInfo->usAmount	= nSize;
	m_pInfo->dwData		= dwData;
	if(nSize > 0)
		memcpy(m_pInfo->setInfo, buf, nSize*sizeof(PKITEM_MSG_INFO));
	return true;
}
BOOL CMsgPKItem::Create(USHORT usAction, OBJID idUser, DWORD dwData, DWORD dwParam)
{
	CHECKF(usAction != MSG_PK_ITEM_TYPE_NONE);

	this->Init();
	m_pInfo->idUser		= idUser;
	m_pInfo->usAction	= usAction;
	m_pInfo->dwData		= dwData;
	m_pInfo->dwParam	= dwParam;

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_PKITEM;
	return true;
}
BOOL CMsgPKItem::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PKITEM != this->GetType())
		return false;

	return true;
}
void CMsgPKItem::Process(void* pInfo)
{
	try {
	CUser* pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	switch(m_pInfo->usAction)
	{
	case MSG_PK_ITEM_TYPE_QUERY_ITEM:
		PKItemMgr()->QueryItemList(pUser, m_pInfo->dwData, m_pInfo->dwParam, false);
		break;
	case MSG_PK_ITEM_TYPE_QUERY_ITEM_EX:
		PKItemMgr()->QueryItemList(pUser, m_pInfo->dwData, m_pInfo->dwParam, true);
		break;
	case MSG_PK_ITEM_TYPE_QUERY_DESTROY:
		PKItemMgr()->QueryDestroyList(pUser, m_pInfo->dwData, m_pInfo->dwParam, false);
		break;
	case MSG_PK_ITEM_TYPE_QUERY_DESTROY_EX:
		PKItemMgr()->QueryDestroyList(pUser, m_pInfo->dwData, m_pInfo->dwParam, true);
		break;
	case MSG_PK_ITEM_TYPE_REDEEM:
		PKItemMgr()->Redeem(pUser, m_pInfo->dwData);
		break;
	case MSG_PK_ITEM_TYPE_PRIZE:
		PKItemMgr()->Prize(pUser, m_pInfo->dwData);
		break;
	case MSG_PK_ITEM_TYPE_QUERY_SIZE:
		PKItemMgr()->QuerySize(pUser, m_pInfo->dwData);
		break;
	case MSG_PK_ITEM_TYPE_TIMEOUT:
		PKItemMgr()->ProcessTimeOut(pUser->GetID());
		break;
	default:
		LOGERROR("CMsgPKItem. Action[%d]", m_pInfo->usAction);
		break;
	}
	}catch(...)
	{
		::LogSave("switch(CMsgPKItem) Action [%d]", m_pInfo->usAction);
	}
}
