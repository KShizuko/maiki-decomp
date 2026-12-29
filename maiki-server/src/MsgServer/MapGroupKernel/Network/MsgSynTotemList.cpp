#include "AllMsg.h"
#include "MsgSynTotemList.h"
CMsgSynTotemList::CMsgSynTotemList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgSynTotemList::~CMsgSynTotemList()
{
}
BOOL CMsgSynTotemList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	ASSERT(!"CMsgSynTotemList::Create");
	return false;
}
bool CMsgSynTotemList::Create(int nData, int nPgAmount, USHORT usData, int nListType, OBJID idSyn, int nData2)
{

	CHECKF(nListType == TOTEM_LIST_MEMBER || nListType == TOTEM_LIST_BATTLE);

	this->Init();
	m_pInfo->usListType	= nListType;
	m_pInfo->nData		= nData;
	m_pInfo->nPgAmount	= nPgAmount;
	m_pInfo->usData		= usData;
	m_pInfo->sAmount	= 0;
	m_pInfo->nData2		= nData2;
	m_pInfo->idSyn		= idSyn;

	m_unMsgType	=_MSG_SYNTOTEMLIST;
	m_unMsgSize	=sizeof(MSG_Info) - (nListType == TOTEM_LIST_BATTLE ? sizeof(TOTEM_BATTLE_INFO) : sizeof(TOTEM_MEMBER_INFO));
	return true;
}
bool CMsgSynTotemList::Append(const TOTEM_MEMBER_INFO* pInfo)
{
	memcpy(&m_pInfo->setMember[m_pInfo->sAmount], pInfo, sizeof(TOTEM_MEMBER_INFO));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(TOTEM_MEMBER_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
bool CMsgSynTotemList::Append(const TOTEM_BATTLE_INFO* pInfo)
{
	memcpy(&m_pInfo->setBattle[m_pInfo->sAmount], pInfo, sizeof(TOTEM_BATTLE_INFO));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(TOTEM_BATTLE_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
void CMsgSynTotemList::Process(void* pInfo)
{
	ASSERT(!"CMsgSynTotemList::Process");
}
