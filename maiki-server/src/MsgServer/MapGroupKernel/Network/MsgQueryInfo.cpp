#include "AllMsg.h"
#include "MsgQueryInfo.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Item.h"
#include "EudStorageSet.h"
#include "EudemonFunc.h"
#include "MsgEudPackage.h"
#include "MsgItemInfo.h"
CMsgQueryInfo::CMsgQueryInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgQueryInfo::~CMsgQueryInfo()
{
}
BOOL CMsgQueryInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_QUERYINFO != this->GetType())
		return false;
	return true;
}
bool CMsgQueryInfo::Create(int nKind, USHORT usQueryType, DWORD dwData, OBJID idTarget)
{
	if(!nKind)
		return false;

	this->Init();
	m_pInfo->ucKind			= (UCHAR)nKind;
	m_pInfo->usQueryType	= usQueryType;
	m_pInfo->dwData			= dwData;
	m_pInfo->idTarget		= idTarget;
	m_unMsgType	=_MSG_QUERYINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
bool CMsgQueryInfo::Create(int nKind, USHORT usQueryType, LPCTSTR szStr, OBJID idTarget)
{
	if(!nKind || !szStr)
		return false;

	this->Init();
	m_pInfo->ucKind			= (UCHAR)nKind;
	m_pInfo->usQueryType	= usQueryType;
	m_pInfo->dwData			= 0;
	m_pInfo->idTarget		= idTarget;
	m_StrPacker.AddString(szStr);
	m_unMsgType	=_MSG_QUERYINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
bool CMsgQueryInfo::AppendString(LPCTSTR szStr)
{
	if(!szStr)
		return false;

	m_StrPacker.AddString(szStr);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);
	return true;
}
void CMsgQueryInfo::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	char szOwner[256];
	m_StrPacker.GetString(0, szOwner, sizeof(szOwner));
	switch(m_pInfo->ucKind)
	{
	case MSGQUERYINFO_EUDEMON:
		{
			CUser* pOwner = UserManager()->GetUser(szOwner);
			char szName[_MAX_NAMESIZE] = "";
			if(m_StrPacker.GetStrAmount() > 1)
				m_StrPacker.GetString(1, szName, _MAX_NAMESIZE);
			if(!pOwner)
			{
				pUser->SendSysMsg("%s is offline; unable to view the info of eudemon %s.", szOwner, szName);
				return;
			}
			CEudStorageSet* pEudStorageSet = pOwner->QueryEudStorageSet();
			if(!pEudStorageSet)
				return;
			CItem* pItem = pEudStorageSet->QueryItem(m_pInfo->idTarget, ID_NONE);
			if(!pItem)
			{
				pUser->SendSysMsg("Eudemon %s does not belong to %s; unable to view its info.", szName, szOwner);
				return;
			}
			SendQueryInfo(pUser, pItem, m_pInfo->usQueryType, pOwner->GetID());
		}
		break;
	case MSGQUERYINFO_ITEM:
		{
			CUser* pOwner = UserManager()->GetUser(szOwner);
			char szName[_MAX_NAMESIZE] = "";
			if(m_StrPacker.GetStrAmount() > 1)
				m_StrPacker.GetString(1, szName, _MAX_NAMESIZE);
			if(!pOwner)
			{
				pUser->SendSysMsg("%s is offline; unable to view the info of item %s.", szOwner, szName);
				return;
			}
			CItem* pItem = pOwner->GetEquipItem(m_pInfo->idTarget);
			if(!pItem)
				pItem = pOwner->QueryPackage()->GetItem(m_pInfo->idTarget);
			if(!pItem)
				pItem = pOwner->QueryUserStorage()->GetItemByID(m_pInfo->idTarget);
			if(!pItem)
			{
				pUser->SendSysMsg("Item %s does not belong to %s; unable to view its info.", szName, szOwner);
				return;
			}
			SendQueryInfo(pUser, pItem, m_pInfo->usQueryType, ID_NONE);
		}
		break;
	}
}
void CMsgQueryInfo::SendQueryInfo(CUser* pUser, CItem* pItem, USHORT usQueryType, OBJID idOwner)
{
	CHECK(pUser && pItem);
	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
	if(CItem::IsEudemon(idType))
	{
		EUDPACKAGE_RECORD	info;
		if(!::FillEudPackageRecord(&info, pItem, 0, false))
			return;
		CMsgEudPackage	msg;
		IF_OK(msg.CreateHead(usQueryType, idOwner, ID_NONE ))
		{
			msg.Append(&info);
			pUser->SendMsg(&msg);
		}
	}
	else
	{
		CMsgItemInfo	msg;
		IF_OK(msg.Create(pItem, usQueryType))
			pUser->SendMsg(&msg);
	}
}
