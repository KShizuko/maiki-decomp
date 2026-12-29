#include "AllMsg.h"
#include "MsgCastleAttrib.h"
CMsgCastleAttrib::CMsgCastleAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgCastleAttrib::~CMsgCastleAttrib()
{
}
bool CMsgCastleAttrib::Create(OBJID idCastle)
{
	this->Init();
	m_unMsgSize	=5;
	m_unMsgType	=_MSG_CASTLEATTRIB;
	m_pInfo->idCastle	= idCastle;
	m_pInfo->ucAmount	= 0;
	return true;
}
bool CMsgCastleAttrib::Append(int nType, DWORD dwValue)
{
	CHECKF(nType > 0);
	CHECKF(m_unMsgSize + sizeof(CastleAttrib_t) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(CastleAttrib_t);
	m_pInfo->setAttrib[m_pInfo->ucAmount].ucType	= nType;
	m_pInfo->setAttrib[m_pInfo->ucAmount].dwValue	= dwValue;
	m_pInfo->ucAmount++;
	return true;
}
BOOL CMsgCastleAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CASTLEATTRIB != this->GetType())
		return false;

	return true;
}
void CMsgCastleAttrib::Process(void* pInfo)
{
	::LogSave("invalid msg CMsgCastleAttrib.");
}
