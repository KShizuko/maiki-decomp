#include "MsgFlushExp.h"
#include "Hero.h"
#include "BitIdSet.h"

CMsgFlushExp::CMsgFlushExp()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgFlushExp::~CMsgFlushExp()
{

}
BOOL CMsgFlushExp::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_FLUSHEXP != this->GetType())
		return false;
	
	return true;
}

void CMsgFlushExp::Process(void* pInfo)
{
	switch(m_pInfo->ucAction)
	{
	case MSGFLUSHEXP_WEAPONSKILL:
		{
			CWeaponSkill* pSkill = g_objHero.GetWeaponSkill(m_pInfo->usType);
			if(pSkill)
				pSkill->SetExp(m_pInfo->dwExp);

			::PostCmd(CMD_FLASHWEAPONSKILL);
		}
		break;

	case MSGFLUSHEXP_MAGIC:
		{
			if(m_pInfo->idPet >= CALLPETID_FIRST && m_pInfo->idPet <= CALLPETID_LAST)
			{
				CPet* pPet = g_objHero.GetPet(m_pInfo->idPet, 0);
				if(!pPet)
					return;
				CMagic* pMagic = pPet->GetMagic(m_pInfo->usType);
				if(!pMagic)
					return;
				pMagic->m_dwExp = m_pInfo->dwExp;
				return;
			}
			{
				int nAmount = g_objHero.GetMagicAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CMagic* pMagic = g_objHero.GetMagicByIndex(i);
					if(pMagic && pMagic->GetIDType() == m_pInfo->usType)
					{
						pMagic->m_dwExp = m_pInfo->dwExp;
						::PostCmd(CMD_FLASH_MAGIC_EXP);
						return;
					}
				}
			}
			{
				int nAmount = g_objHero.GetTeamMagicAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CMagic* pMagic = g_objHero.GetTeamMagicByIndex(i);
					if(pMagic && pMagic->GetIDType() == m_pInfo->usType)
					{
						pMagic->m_dwExp = m_pInfo->dwExp;
						::PostCmd(CMD_FLASH_MAGIC_EXP);
						return;
					}
				}
			}
			{
				int nAmount = g_objHero.GetXpSkillAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CMagic* pMagic = g_objHero.GetXpSkillByIndex(i);
					if(pMagic && pMagic->GetIDType() == m_pInfo->usType)
					{
						pMagic->m_dwExp = m_pInfo->dwExp;
						::PostCmd(CMD_FLASH_MAGIC_EXP);
					}
				}
			}

			{
				int nAmount = g_objHero.GetKongfuAmount();
				for(int i = 0; i < nAmount; i ++)
				{
					CMagic* pMagic = g_objHero.GetKongfuByIndex(i);
					if(pMagic && pMagic->GetIDType() == m_pInfo->usType)
					{
						pMagic->m_dwExp = m_pInfo->dwExp;
					}
				}
			}
		}
		break;
	case MSGFLUSHEXP_SKILL:
		if(m_pInfo->usType >= 500 && m_pInfo->usType < 600)
		{
			g_objBitIdSet.SetTrainSkillExp(m_pInfo->usType, m_pInfo->dwExp);
			::PostCmd(CMD_NORMAL + 602, m_pInfo->usType);
			return;
		}
		{
			CLifeSkill* pSkill = g_objHero.GetLifeSkill(m_pInfo->usType);
			if(pSkill)
				pSkill->m_dwExp = m_pInfo->dwExp;
		}
		break;
	default:
		break;
	}
}
