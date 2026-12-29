#include "AllMsg.h"
#include "CastleManager.h"

CMsg1135::CMsg1135()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1135::~CMsg1135()
{

}

BOOL CMsg1135::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1135 == this->GetType();
}

void CMsg1135::Process(void* pInfo)
{
	CastleManagerQuery()->SetCastleData(0, m_pInfo->dwData0);
	CastleManagerQuery()->SetState(m_pInfo->ucState);
	CastleManagerQuery()->SetCastleData(1, m_pInfo->dwData1);
	CastleManagerQuery()->SetCastleData(2, m_pInfo->ucData2);
	CastleManagerQuery()->SetCastleData(3, m_pInfo->ucData3);
	for (int i = 0; i < 7; i++)
		CastleManagerQuery()->SetCastleData(4 + i, m_pInfo->dwData4[i]);
	CastleManagerQuery()->SetCastleData(11, m_pInfo->ucData11);
	CastleManagerQuery()->SetCastleText(0, m_pInfo->szName);
	CastleManagerQuery()->SetCastleData(12, m_pInfo->ucData12);
	CastleManagerQuery()->SetCastleData(13, m_pInfo->ucData13);

	CMsg1032 msg;
	if (msg.Create(2, g_objHero.GetID(), 0, 0, 0, m_pInfo->dwData0, 0))
		msg.Send();

	if (CastleManagerQuery()->IsState0() || CastleManagerQuery()->IsState1())
		::PostCmd(CMD_NORMAL + 1200, 1);
	::PostCmd(CMD_NORMAL + 849, 1);
}
