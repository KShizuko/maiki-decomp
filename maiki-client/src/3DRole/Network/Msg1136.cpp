#include "AllMsg.h"
#include "CastleManager.h"

CMsg1136::CMsg1136()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1136::~CMsg1136()
{

}

BOOL CMsg1136::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1136 == this->GetType();
}

void CMsg1136::Process(void* pInfo)
{
	for (int i = 0; i < 22; i++)
		CastleManagerQuery()->SetObjByDigits(i, m_pInfo->dwData[i]);

	CMsg1032 msg;
	if (msg.Create(3, g_objHero.GetID(), 0, 0, 0, CastleManagerQuery()->GetCastleData(0), 0))
		msg.Send();
}
