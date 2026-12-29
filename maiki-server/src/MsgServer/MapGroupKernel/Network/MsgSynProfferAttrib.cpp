#include "AllMsg.h"
#include "MsgSynProfferAttrib.h"
CMsgSynProfferAttrib::CMsgSynProfferAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgSynProfferAttrib::~CMsgSynProfferAttrib()
{
}
BOOL CMsgSynProfferAttrib::Create(OBJID idUser, USHORT usType, DWORD dwData)
{
	CHECKF(usType > SYN_PROFFER_NONE);

	this->Init();
	m_unMsgType	=_MSG_SYNPROFFERATTRIB;
	m_unMsgSize	=8;
	m_pInfo->idUser		= idUser;
	m_pInfo->dwAmount	= 0;

	m_unMsgSize	+= sizeof(ST_SYNPROFFERATTRIB);
	m_pInfo->setAttrib[m_pInfo->dwAmount].usType	= usType;
	m_pInfo->setAttrib[m_pInfo->dwAmount].dwData	= dwData;
	m_pInfo->dwAmount++;
	return true;
}
BOOL CMsgSynProfferAttrib::Append(USHORT usType, DWORD dwData)
{
	CHECKF(usType > SYN_PROFFER_NONE);
	CHECKF(m_unMsgSize + sizeof(ST_SYNPROFFERATTRIB) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(ST_SYNPROFFERATTRIB);
	m_pInfo->setAttrib[m_pInfo->dwAmount].usType	= usType;
	m_pInfo->setAttrib[m_pInfo->dwAmount].dwData	= dwData;
	m_pInfo->dwAmount++;
	return true;
}
BOOL CMsgSynProfferAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_SYNPROFFERATTRIB != this->GetType())
		return false;

	return true;
}
void CMsgSynProfferAttrib::Process(void* pInfo)
{
	::LogSave("invalid msg CMsgUserAttrib.");
}
