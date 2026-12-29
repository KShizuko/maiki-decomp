#include "windows.h"
#include "define.h"
#include "common.h"
#include "Agent.h"
#include "Mapgroup.h"

MYHEAP_IMPLEMENTATION(CAgent,s_heap)
CAgent::CAgent()
{

}

CAgent::~CAgent()
{

}

bool CAgent::Create(PROCESS_ID idProcess, OBJID idAgent)
{
	return CUser::Create(idProcess, SOCKET_NONE, idAgent, NULL);
}

bool CAgent::SendMsg(CNetMsg* pMsg)
{
	return MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(GetID(), pMsg);
}

bool CAgent::FullItem(int nItemType, DWORD dwData)
{

	for(int i = 0; i < _MAX_USERITEMSIZE; i++)
	{
		if(this->IsItemFull(nItemType, 0))
			return true;
		else
			this->AwardItem(nItemType, true, true, true, 0);
	}
	return true;
}
