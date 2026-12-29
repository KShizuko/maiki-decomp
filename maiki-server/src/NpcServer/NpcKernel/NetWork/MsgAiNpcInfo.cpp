#include "allmsg.h"
#include "Npc.h"
#include "NpcWorld.h"

CMsgAiNpcInfo::CMsgAiNpcInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAiNpcInfo::~CMsgAiNpcInfo()
{

}

BOOL CMsgAiNpcInfo::Create(int nAction, OBJID idNpc, OBJID idGen, int nType,
							OBJID idMap, int nPosX, int nPosY,
							UCHAR ucUnknown1E, UCHAR ucAiType,
							int nData)
{
	CHECKF(nAction == MSGAINPCINFO_CREATENEW);

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_AINPCINFO;

	m_pInfo->id			= idNpc;
	m_pInfo->usAction	= nAction;
	m_pInfo->usType		= nType;
	m_pInfo->idMap		= idMap;
	m_pInfo->usPosX		= nPosX;
	m_pInfo->usPosY		= nPosY;
	m_pInfo->idGen		= idGen;
	m_pInfo->idOwner	= ID_NONE;
	m_pInfo->ucOwnerType= OWNER_NONE;
	m_pInfo->nData		= nData;
	m_pInfo->ucUnknown1E	= ucUnknown1E;
	m_pInfo->ucAiType		= ucAiType;

	return true;
}

BOOL CMsgAiNpcInfo::Create(int nAction, OBJID idGen, int nType, OBJID idMap, int nNum, vector<GEN_INFO>& setInfo)
{
	CHECKF(nAction == MSGAINPCINFO_CREATEMORE);
	CHECKF(nNum > 0 && setInfo.size() >= nNum);

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_AINPCINFO;

	m_pInfo->id			= ID_NONE;
	m_pInfo->usAction	= nAction;
	m_pInfo->usType		= nType;
	m_pInfo->idMap		= idMap;
	m_pInfo->usPosX		= 0;
	m_pInfo->usPosY		= 0;
	m_pInfo->idGen		= idGen;
	m_pInfo->idOwner	= ID_NONE;
	m_pInfo->ucOwnerType= OWNER_NONE;
	m_pInfo->nData		= nNum;
	if(setInfo.size())
	{
		CHECKF(m_unMsgSize + MAX_GENMORE*sizeof(GEN_INFO) < _MAX_MSGSIZE);
		CHECKF(nNum > 1 && nNum <= MAX_GENMORE);
		for(int i = 0; i < nNum; i++)
			m_pInfo->setInfo[i]	= setInfo[i];
		m_unMsgSize	+= nNum*sizeof(GEN_INFO);
	}

	return true;
}

BOOL CMsgAiNpcInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgAiNpcInfo::Process(CGameSocket* pSocket)
{
#ifdef _MYDEBUG
	::LogSave("Process CMsgAiNpcInfo: ID:0x:%x, Type:%d, LookType:%d, CellX:%d, CellY:%d, Name:%s",
				m_pInfo->id	, m_pInfo->usType,
				m_pInfo->usLook, m_pInfo->usCellX, 
				m_pInfo->usCellY, m_pInfo->szName);
#endif

	if (!pSocket)
		return;

	if(m_pInfo->usAction == MSGAINPCINFO_CREATENEW)
	{
		if(NpcManager()->QuerySet()->GetObj(m_pInfo->id))
		{
			return;
		}

		CNpc*	pNpc = CNpc::CreateNew();
		CHECK(pNpc);
		if(pNpc->Create(m_pInfo->id, m_pInfo->usType, m_pInfo->idMap, m_pInfo->usPosX, m_pInfo->usPosY, m_pInfo->idGen, 
						m_pInfo->idOwner, m_pInfo->ucOwnerType, m_pInfo->nData, m_pInfo->ucAiType))
		{
			NpcManager()->QuerySet()->AddObj(Cast<INpc>(pNpc));
			return ;
		}
		pNpc->ReleaseByOwner();
	}
	else if(m_pInfo->usAction == MSGAINPCINFO_CREATEMORE)
	{
		for(int i = 0; i < m_pInfo->nData; i++)
		{
			OBJID	idNpc	= m_pInfo->setInfo[i].id;
			if(NpcManager()->QuerySet()->GetObj(idNpc))
			{
				return;
			}

			CNpc*	pNpc = CNpc::CreateNew();
			CHECK(pNpc);
			if(pNpc->Create(idNpc, m_pInfo->usType, m_pInfo->idMap, m_pInfo->setInfo[i].usPosX, m_pInfo->setInfo[i].usPosY, m_pInfo->idGen, 
							m_pInfo->idOwner, m_pInfo->ucOwnerType, m_pInfo->nData, 0))
				NpcManager()->QuerySet()->AddObj(Cast<INpc>(pNpc));
			else
				pNpc->ReleaseByOwner();
		}
	}
}
