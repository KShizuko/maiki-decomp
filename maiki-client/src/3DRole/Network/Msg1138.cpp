#include "AllMsg.h"
#include "CastleManager.h"

CMsg1138::CMsg1138()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1138::~CMsg1138()
{

}

BOOL CMsg1138::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1138 == this->GetType();
}

void CMsg1138::Process(void* pInfo)
{
	for (int i = 0; i < m_pInfo->usAmount; i++)
	{
		CastleManagerQuery()->AddUnit(m_pInfo->setEntry[i].dwData, m_pInfo->setEntry[i].usData0, m_pInfo->setEntry[i].usData1, m_pInfo->setEntry[i].usData2);
	}

	if (m_pInfo->ucIndex != m_pInfo->ucLast)
	{
		CMsg1032 msg;
		if (msg.Create(3, g_objHero.GetID(), m_pInfo->ucIndex + 1, 0, 0, CastleManagerQuery()->GetCastleData(0), 0))
			msg.Send();
	}
	else
	{
		CastleManagerQuery()->Slot2();
	}
}
