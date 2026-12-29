#include "allmsg.h"
#include "MsgAiNpcInfo.h"
#include "MapGroup.h"
#include "NpcManager.h"

CMsgMonsterInfo::CMsgMonsterInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMonsterInfo::~CMsgMonsterInfo()
{

}

BOOL CMsgMonsterInfo::Create(const ST_CREATENEWNPC* pInfo)
{

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_AINPCINFO;

	m_pInfo->id			= pInfo->id;
	m_pInfo->usAction	= pInfo->usAction;
	m_pInfo->usType		= pInfo->usType;
	m_pInfo->idMap		= pInfo->idMap;
	m_pInfo->usPosX		= pInfo->usPosX;
	m_pInfo->usPosY		= pInfo->usPosY;
	m_pInfo->idGen		= pInfo->idData;
	m_pInfo->idOwner	= pInfo->idOwner;
	m_pInfo->ucOwnerType= pInfo->ucOwnerType;
	m_pInfo->nData		= pInfo->nData;
	m_pInfo->ucUnknown1E	= pInfo->ucUnknown1D;
	m_pInfo->ucAiType		= pInfo->ucUnknown1E;

	if(pInfo->usAction == MSGAINPCINFO_CREATEMORE)
	{
		int nSize = pInfo->nData * sizeof(GEN_INFO);
		if((DWORD)(nSize + sizeof(MSG_Info)) >= _MAX_MSGSIZE)
			return false;
		memcpy(m_pInfo->setInfo, (const char*)pInfo + sizeof(ST_CREATENEWNPC), nSize);
		m_unMsgSize	+= nSize;
	}

	return true;
}

BOOL CMsgMonsterInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgMonsterInfo::Process(void* pSocket)
{
	if(!IsNpcMsg())
		return;

	if(m_pInfo->usAction == MSGAINPCINFO_CREATEMORE)
	{
		NpcManager()->CreateMonsterEx((const ST_CREATENEWNPC*)m_pInfo);
		return;
	}

	ST_CREATENEWNPC	info;
	memset(&info, 0, sizeof(ST_CREATENEWNPC));
	info.id				= m_pInfo->id;
	info.usAction		= m_pInfo->usAction;
	info.usType			= m_pInfo->usType;
	info.idMap			= m_pInfo->idMap;
	info.usPosX			= m_pInfo->usPosX;
	info.usPosY			= m_pInfo->usPosY;
	info.idData			= m_pInfo->idGen;
	info.idOwner		= m_pInfo->idOwner;
	info.ucOwnerType	= (unsigned char)m_pInfo->ucOwnerType;
	info.nData			= m_pInfo->nData;
	info.ucUnknown1D	= (m_pInfo->ucUnknown1E != 0);
	info.ucUnknown1E	= m_pInfo->ucAiType;
	NpcManager()->CreateMonster(&info);
}
