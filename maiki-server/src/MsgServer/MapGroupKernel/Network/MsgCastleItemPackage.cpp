#include "AllMsg.h"
#include "MsgCastleItemPackage.h"
CMsgCastleItemPackage::CMsgCastleItemPackage()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgCastleItemPackage::~CMsgCastleItemPackage()
{
}
BOOL CMsgCastleItemPackage::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CASTLEITEMPACKAGE != this->GetType())
		return false;

	return true;
}
bool CMsgCastleItemPackage::Create(int nPage, int nLastPage)
{
	this->Init();
	m_pInfo->ucPage		= nPage;
	m_pInfo->ucLastPage	= nLastPage;
	m_pInfo->usAmount	= 0;

	m_unMsgType	=_MSG_CASTLEITEMPACKAGE;
	m_unMsgSize	=4;
	return true;
}
bool CMsgCastleItemPackage::Append(CastleItemInfo_t* pInfo)
{
	CHECKF(pInfo);
	CHECKF(m_unMsgSize + sizeof(CastleItemInfo_t) <= MAX_PACKETSIZE);
	CHECKF(m_pInfo->usAmount < 20);

	memcpy(&m_pInfo->setItem[m_pInfo->usAmount], pInfo, sizeof(CastleItemInfo_t));
	m_pInfo->usAmount++;
	m_unMsgSize	+= sizeof(CastleItemInfo_t);
	return true;
}
void CMsgCastleItemPackage::Process(void* pInfo)
{
}
