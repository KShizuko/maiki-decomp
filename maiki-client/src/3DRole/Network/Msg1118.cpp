#include "AllMsg.h"
#include "Hero.h"
#include "Magic.h"

CMsg1118::CMsg1118()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1118::~CMsg1118()
{

}

BOOL CMsg1118::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1118 == this->GetType();
}

BOOL CMsg1118::CreateSkill(USHORT usAction, DWORD dwMagic0, DWORD dwMagic1, DWORD dwMagic2, DWORD dwMagic3, OBJID idSkill)
{
	m_pInfo->unMsgSize	=0;
	m_pInfo->unMsgType	=0;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1118;
	m_pInfo->usAction	=usAction;
	m_pInfo->idSkill	=idSkill;
	m_pInfo->dwMagic[0]	=dwMagic0;
	m_pInfo->dwMagic[1]	=dwMagic1;
	m_pInfo->dwMagic[2]	=dwMagic2;
	m_pInfo->dwMagic[3]	=dwMagic3;
	return true;
}

BOOL CMsg1118::Create(USHORT usAction, OBJID idUser, OBJID idSkill)
{
	m_pInfo->unMsgSize	=0;
	m_pInfo->unMsgType	=0;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1118;
	m_pInfo->usAction	=usAction;
	m_pInfo->idUser		=idUser;
	if (idSkill)
		m_pInfo->idSkill	=idSkill;
	return true;
}

BOOL CMsg1118::Create(USHORT usAction, OBJID idUser, OBJID idTarget, USHORT usPosX, USHORT usPosY, OBJID idSkill)
{
	if (idUser == ID_NONE)
		return false;
	m_pInfo->unMsgSize	=0;
	m_pInfo->unMsgType	=0;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE1118;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwTime		=::TimeGet();
	m_pInfo->usCheck	=(USHORT)((::RandGet(256, false) + ((m_pInfo->dwTime & 0xFF) << 8)) ^ 0x3721);
	m_pInfo->idUser		=idUser;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->usPosX		=usPosX;
	m_pInfo->usPosY		=usPosY;
	m_pInfo->idSkill	=idSkill;
	return true;
}

void CMsg1118::Process(void* pInfo)
{
	int nAction = m_pInfo->usAction;
	if (nAction < 0 || nAction > 1)
		return;

	CombieSkillInfo* pSkill = new CombieSkillInfo;
	pSkill->idSkill		=m_pInfo->idSkill;
	pSkill->idMagic[0]	=m_pInfo->dwMagic[0];
	pSkill->idMagic[1]	=m_pInfo->dwMagic[1];
	pSkill->idMagic[2]	=m_pInfo->dwMagic[2];
	pSkill->idMagic[3]	=m_pInfo->dwMagic[3];

	DWORD dwDelay = 0, dwMpCost = 0, dwPotential = 0;
	MagicTypeInfo infoMagic;
	if (m_pInfo->dwMagic[0] && CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->dwMagic[0], 0, infoMagic))
	{
		if (infoMagic.dwDelay > 0)
			dwDelay = infoMagic.dwDelay;
		dwMpCost	= infoMagic.dwMpCost;
		dwPotential	= infoMagic.dwPotential;
	}
	for (int i = 1; i < 4; i++)
	{
		if (m_pInfo->dwMagic[i] && CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->dwMagic[i], 0, infoMagic))
		{
			if (infoMagic.dwDelay > dwDelay)
				dwDelay = infoMagic.dwDelay;
			dwMpCost	+= infoMagic.dwMpCost;
			dwPotential	+= infoMagic.dwPotential;
		}
	}
	pSkill->dwPotential	=dwPotential;
	pSkill->dwDelay		=dwDelay;
	pSkill->dwMpCost	=dwMpCost;
	g_objHero.AddCombieSkill(pSkill);
}
