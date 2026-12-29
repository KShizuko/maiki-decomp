#include "AllMsg.h"
#include "CastleManager.h"

CMsg1137::CMsg1137()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1137::~CMsg1137()
{

}

BOOL CMsg1137::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1137 == this->GetType();
}

void CMsg1137::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		CastleManagerQuery()->ChangeRole(m_pInfo->dwData, 0, m_pInfo->usData0, m_pInfo->usData1, m_pInfo->usData2);
		break;
	case 2:
		CastleManagerQuery()->DelUnit(m_pInfo->dwData);
		break;
	case 3:
		CastleManagerQuery()->MoveUnit(m_pInfo->dwData, m_pInfo->usData1, m_pInfo->usData2, m_pInfo->usData0 % 10);
		break;
	case 4:
		CastleManagerQuery()->ChangeUnitLevel(m_pInfo->dwData, m_pInfo->usData0 % 10);
		break;
	}
}
