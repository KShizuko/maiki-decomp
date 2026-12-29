#include "AllMsg.h"
#include "MsgMagicFieldList.h"
CMsgMagicFieldList::CMsgMagicFieldList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgMagicFieldList::~CMsgMagicFieldList()
{
}
bool CMsgMagicFieldList::Create(BYTE btAction, MK_MAGICFIELD_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(btAction != actionMgcFieldNone);

	this->Init();
	m_pInfo->btAction	= btAction;
	m_pInfo->sAmount	= 0;
	m_unMsgSize	=4;
	m_unMsgType	=_MSG_MAGICFIELDLIST;
	return AppendMember(pInfo);
}
bool CMsgMagicFieldList::CreateHead(BYTE btAction)
{
	CHECKF(btAction != actionMgcFieldNone);

	this->Init();
	m_pInfo->btAction	= btAction;
	m_pInfo->sAmount	= 0;
	m_unMsgSize	=4;
	m_unMsgType	=_MSG_MAGICFIELDLIST;
	return true;
}
bool CMsgMagicFieldList::AppendMember(MK_MAGICFIELD_INFO* pInfo)
{
	CHECKF(pInfo);

	memcpy(&m_pInfo->setInfo[m_pInfo->sAmount], pInfo, sizeof(MK_MAGICFIELD_INFO));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(MK_MAGICFIELD_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
BOOL CMsgMagicFieldList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICFIELDLIST != this->GetType())
		return false;

	return true;
}

void CMsgMagicFieldList::Process(void* pInfo)
{
	ASSERT("CMsgMagicFieldList::Process()");
}
