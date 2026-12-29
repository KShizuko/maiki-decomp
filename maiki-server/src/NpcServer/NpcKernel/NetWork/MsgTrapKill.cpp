#include "AllMsg.h"
#include "NpcWorld.h"
#include "Npc.h"

CMsgTrapKill::CMsgTrapKill()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTrapKill::~CMsgTrapKill()
{

}

void CMsgTrapKill::Process(void *pInfo)
{
	if (!pInfo)
		return;

	INpc* pNpc	= NpcManager()->QueryNpc(m_pInfo->idNpc);
	if (!pNpc)
		return ;

	switch(m_pInfo->usAction)
	{
	case 6:
		{
			CNpc* pMonster = NULL;
			if(pNpc->QueryInterface(OBJ_NPC, (void**)&pMonster))
				pMonster->ChangeTrapKillUser(m_pInfo->idTarget, m_pInfo->usPosX, m_pInfo->usPosY);
		}
		break;

	default:
		::LogSave("ERROR: CMsgTrapKill::Process() internal exception");
	}
}
