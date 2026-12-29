#include "AllMsg.h"
#include "MsgItemInfo.h"
#include "MapGroup.h"
#include "ItemType.h"
#include "Item.h"
#pragma	warning(disable:4786)

CMsgItemInfo::CMsgItemInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgItemInfo::~CMsgItemInfo()
{

}

BOOL CMsgItemInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ITEMINFO != this->GetType())
		return false;

	return true;
}
BOOL CMsgItemInfo::Create(CItem* pItem, int nAction , OBJID idUser , int nFlag )
{
	CHECKF(pItem);
	ItemInfoStruct info;
	CHECKF(pItem->GetInfo(&info));

	this->Init();

	m_pInfo->ucAction			= nAction;
	m_pInfo->idUser				= idUser;

	m_pInfo->id					= info.id;
	if(nAction != ITEMINFO_QUERY_OTHER && idUser != ID_NONE)
		m_pInfo->id					= idUser;
	m_pInfo->dwType				= info.idType;
	m_pInfo->ucPosition			= info.nPosition;
	m_pInfo->dwLocked			= info.nLocked;
	m_pInfo->ucIdent			= _ITEM_STATUS_NOT_IDENT;
	m_pInfo->ucMonopoly			= info.ucMonopoly;
	if(!pItem->IsNeedIdent())
	{
		m_pInfo->usAmount			= info.nAmount;
		m_pInfo->usAmountLimit		= info.nAmountLimit;
		m_pInfo->ucIdent			= info.nIdent;
		m_pInfo->ucGem1				= info.nGem1;
		m_pInfo->ucGem2				= info.nGem2;
		m_pInfo->ucMagic1			= info.nMagic1;
		m_pInfo->ucMagic2			= info.nMagic2;
		m_pInfo->ucMagic3			= info.nMagic3;
		m_pInfo->nData				= info.nData;

		m_pInfo->dwWarGhostExp = info.dwWarGhostExp;
		m_pInfo->dwGemAtkType = info.dwGemAtkType;
		m_pInfo->dwAvailabeTime = info.dwAvailabeTime;
		m_pInfo->ucEudemonAttack1	= info.ucEudemonAttack1;
		m_pInfo->ucEudemonAttack2	= info.ucEudemonAttack2;
		m_pInfo->ucEudemonAttack3	= info.ucEudemonAttack3;
		m_pInfo->ucEudemonAttack4	= info.ucEudemonAttack4;
		m_pInfo->ucSpecialEffect	= info.ucSpecialEffect;
	}
	else
	{
		m_pInfo->dwType					= CItem::HideTypeUnident(m_pInfo->dwType);
	}

	if (pItem->IsEudemon())
		m_StrPacker.AddString(pItem->GetStr(ITEMDATA_NAME));
	else if (pItem->IsEquipment() || pItem->IsWeapon())
		m_StrPacker.AddString(pItem->GetForgeName());

	m_pInfo->ucFlag				= nFlag;
	if(nFlag == 1)
		m_pInfo->ucIdent			|= 0x20;
	if(pItem->IsPlunder())
		m_pInfo->ucIdent			|= 0x40;

	m_unMsgType	=_MSG_ITEMINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1 + m_StrPacker.GetSize();

	return true;
}

void CMsgItemInfo::Process(void *pInfo)
{
	ASSERT(!"CMsgItemInfo::Process()");
	return;

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgItemInfo, id:%u", m_info.id);
#endif
}
