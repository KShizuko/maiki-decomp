#include "AllMsg.h"
#include "Hero.h"
#include "BitIdSet.h"

CMsg1132::CMsg1132()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1132::~CMsg1132()
{

}

bool CMsg1132::Create(const char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create((char*)pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1132 == this->GetType();
}

void CMsg1132::Process(void* pInfo)
{
	if (m_pInfo->usType >= 500 && m_pInfo->usType < 600)
	{
		g_objBitIdSet.SetTrainSkill(m_pInfo->usType, m_pInfo->usLevel + 1, m_pInfo->dwExp, m_pInfo->ucData10);
		::PostCmd(CMD_NORMAL + 602, m_pInfo->usType);
		return;
	}
	LifeSkillInfo infoLifeSkill;
	if (CLifeSkillData::GetLifeSkillInfo(m_pInfo->usType, m_pInfo->usLevel, infoLifeSkill))
	{
		g_objHero.AddLifeSkill(m_pInfo->usType, m_pInfo->usLevel, m_pInfo->dwExp);
		::PostCmd(CMD_NORMAL + 320);
	}
}
