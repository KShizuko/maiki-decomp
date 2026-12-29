#include "AllMsg.h"
#include "MsgNpcMercenaryMission.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "User.h"
#include "Npc.h"
#include "NpcMercenaryMission.h"

CMsgNpcMercenaryMission::CMsgNpcMercenaryMission()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_unMsgType	=_MSG_NPCMERCENARYMISSION;
}

CMsgNpcMercenaryMission::~CMsgNpcMercenaryMission()
{
}

void CMsgNpcMercenaryMission::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	CNpc* pNpc = NULL;

	IRole* pRole = RoleManager()->QueryRole(*(OBJID*)(m_pInfo->setData));
	IF_NOT(pRole)
		return;

	IF_NOT(pRole->QueryObj(OBJ_NPC,IPP_OF(pNpc)))
		return;
	IF_NOT(pNpc)
		return;

	IF_NOT(pNpc->IsMercenaryMissionNpc())
		return;

	CNpcMercenaryMission* pINpcMercenaryMission = pNpc->QueryMercenaryMission();
	IF_NOT(pINpcMercenaryMission)
		return;

	switch(m_pInfo->usAction)
	{
	case ACTION_MISSION_LIST_QUERY:
		pINpcMercenaryMission->SendMissionList(pUser);
		break;
	case ACTION_MISSION_ACCEPT:
		pINpcMercenaryMission->AcceptMission(pUser, *(OBJID*)(m_pInfo->setData + 4));
		break;
	case ACTION_MISSION_ONE_QUERY:
		pINpcMercenaryMission->SendMission(pUser);
		break;
	default:
		ASSERT(false);
		break;
	}
}

bool CMsgNpcMercenaryMission::Create(USHORT usAction, const void* pData, USHORT usSize)
{
	IF_NOT(CMsgNpcMercenaryMission::ACTION_MIN<usAction)
		return false;
	IF_NOT(CMsgNpcMercenaryMission::ACTION_MAX>usAction)
		return false;

	this->Init();
	m_unMsgType	=_MSG_NPCMERCENARYMISSION;
	m_pInfo->usAction	=usAction;
	m_unMsgSize	=sizeof(USHORT);
	if(usSize > 0)
	{
		memcpy(m_pInfo->setData, pData, usSize);
		m_unMsgSize	+= usSize;
	}
	return true;
}
