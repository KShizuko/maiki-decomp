#include "AllMsg.h"

DWORD g_dwMsg2050Data[21];

CMsg2050::CMsg2050()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2050::~CMsg2050()
{

}

BOOL CMsg2050::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE2050 != this->GetType())
		return false;

	return true;
}

void CMsg2050::Process(void* pInfo)
{
	switch (m_pInfo->dwAction)
	{
	case 12:
		memcpy(g_dwMsg2050Data, m_pInfo->dwData, sizeof(g_dwMsg2050Data));
		::PostCmd(CMD_NORMAL + 418, 0);
		break;
	case 13:
		if (CPet* pPet = g_objHero.GetPetByItem(m_pInfo->idItem, 1))
			pPet->SetRecord145C((const PetRecord145C*)m_pInfo->dwData);
		::PostCmd(CMD_NORMAL + 418, 0);
		break;
	default:
		memcpy(g_dwMsg2050Data, m_pInfo->dwData, sizeof(g_dwMsg2050Data));
		::PostCmd(CMD_NORMAL + 201);
		break;
	}
}
