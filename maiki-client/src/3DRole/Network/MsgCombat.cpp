#include "AllMsg.h"
#include "Hero.h"
#include "Pet.h"
#include "GamePlayerSet.h"
#include "3DGameMap.h"
#include "GameMsg.h"

CMsgCombat::CMsgCombat()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgCombat::~CMsgCombat()
{

}

BOOL CMsgCombat::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_COMBAT != this->GetType())
		return false;

	return true;
}

BOOL CMsgCombat::Create(OBJID id, DWORD dwData, USHORT usAction)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_COMBAT;
	m_pInfo->id			=id;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction;
	return true;
}

void CMsgCombat::Process(void* pInfo)
{
	switch(m_pInfo->usAction)
	{
	case 1:
		g_objHero.SetData54BC(m_pInfo->id);
		::PostCmd(CMD_NORMAL + 253);
		break;
	case 3:
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142254), 2005, 0xFF0000, 0, false);
		break;
	case 4:
		{
			RECT rcRegion = m_pInfo->rcRegion;
			g_objGameMap.SetPathRect(&rcRegion);
			g_objHero.m_dwData54D4 = m_pInfo->dwData;
			g_objHero.m_objEffect.Add("combatbegin", false, 0, 0, false);
			g_objHero.ClearPetTargets(0);
			::PostCmd(CMD_NORMAL + 254);
		}
		break;
	case 6:
		g_objHero.m_objEffect.Add("combathalt", false, 0, 0, false);
		g_objGameMap.SetPathRect(NULL);
		g_objHero.SetIDMyTarget(ID_NONE);
		g_objHero.SetIDWhoAttackMe(ID_NONE);
		g_objHero.ClearPetTargets(0);
		::PostCmd(CMD_NORMAL + 256);
		break;
	case 7:
		{
			CPet* pPet = g_objHero.GetPet(m_pInfo->id, 0);
			if (pPet)
				pPet->m_bFlag1224 = true;
		}
		break;
	case 8:
		{
			const char* pszEffect = NULL;
			if (m_pInfo->id == g_objHero.GetID())
				pszEffect = "combatwinner1";
			else if (m_pInfo->dwData == g_objHero.GetID())
				pszEffect = "combatloser1";
			if (pszEffect)
			{
				if (g_objHero.m_objEffect.TestEffect(pszEffect))
					break;
				g_objHero.m_objEffect.Add(pszEffect, false, 0, 0, false);
				g_objGameMap.SetPathRect(NULL);
				g_objHero.SetIDMyTarget(ID_NONE);
				g_objHero.SetIDWhoAttackMe(ID_NONE);
				g_objHero.ClearPetTargets(0);
				g_objHero.m_dwData54D4 = 0;
				::PostCmd(CMD_NORMAL + 255);
				break;
			}
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->id, true);
			if (pPlayer && !pPlayer->m_objEffect.TestEffect("combatwinner2"))
				pPlayer->m_objEffect.Add("combatwinner2", false, 0, pPlayer->GetLook(), false);
			pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->dwData, true);
			if (pPlayer && !pPlayer->m_objEffect.TestEffect("combatloser2"))
				pPlayer->m_objEffect.Add("combatloser2", false, 0, pPlayer->GetLook(), false);
		}
		break;
	default:
		break;
	}
}
