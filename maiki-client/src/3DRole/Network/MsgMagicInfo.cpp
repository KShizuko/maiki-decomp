#include "MsgMagicInfo.h"
#include "Hero.h"
#include "GamePlayerset.h"
#include "Pet.h"

CMsgMagicInfo::CMsgMagicInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicInfo::~CMsgMagicInfo()
{

}

BOOL CMsgMagicInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICINFO != this->GetType())
		return false;

	return true;
}

void CMsgMagicInfo::Process(void* pInfo)
{
	if (m_pInfo->idOwner == g_objHero.GetID())
	{
		g_objHero.AddMagic(m_pInfo->usType, m_pInfo->usLevel, m_pInfo->dwExp);
		if (g_objHero.m_bCanSetHelpTips)
			g_objHero.SetHelpTip(0,m_pInfo->usType,m_pInfo->usLevel);
		::PostCmd(CMD_NORMAL + 30);
		::PostCmd(CMD_NORMAL + 493, g_objHero.GetID());
		return;
	}

	CPet* pKept = g_objHero.GetPetKept(m_pInfo->idOwner);
	if (pKept)
	{
		pKept->AddMagic(m_pInfo->usType,m_pInfo->usLevel,m_pInfo->dwExp);
		::PostCmd(CMD_NORMAL + 30);
		return;
	}

	bool bCallPet = false;
	if (g_objHero.CheckPet(m_pInfo->idOwner))
	{
		CPlayer* pPlayer = (CPet*)g_objPlayerSet.GetPlayer(m_pInfo->idOwner);
		if (pPlayer)
		{
			bCallPet = true;
			CPet* pPet = (CPet*)pPlayer;
			pPet->AddMagic(m_pInfo->usType,m_pInfo->usLevel,m_pInfo->dwExp);
		}
	}
	CPet* pRole = g_objHero.GetPet(m_pInfo->idOwner, 0);
	if (pRole)
	{
		pRole->AddMagic(m_pInfo->usType,m_pInfo->usLevel,m_pInfo->dwExp);
		if (!bCallPet)
			::PostCmd(CMD_NORMAL + 315);
		::PostCmd(CMD_NORMAL + 493, pRole->GetID());
	}
	::PostCmd(CMD_NORMAL + 30);
}
