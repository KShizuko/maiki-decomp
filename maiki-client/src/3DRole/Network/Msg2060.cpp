#include "AllMsg.h"

CMsg2060::CMsg2060()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2060::~CMsg2060()
{

}

bool CMsg2060::Create(USHORT usAction, DWORD dwData, DWORD dwData2)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE2060;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=dwData;
	m_pInfo->dwData		=dwData2;

	return true;
}

BOOL CMsg2060::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2060 == this->GetType();
}

void CMsg2060::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 2:
		{
			g_objHero.QueryNobility()->SetData04(m_pInfo->dwData2);
			g_objHero.QueryNobility()->ClearRank();
			for (int i = 0; i < m_pInfo->sAmount; i++)
			{
				ENTRY_INFO info;
				info.dwData20	=m_pInfo->setEntry[i].usData20;
				info.dwData		=m_pInfo->setEntry[i].dwData24 + 1;
				info.i64Data	=m_pInfo->setEntry[i].i64Data;
				info.strName	=m_pInfo->setEntry[i].szName;
				g_objHero.QueryNobility()->AddRank(&info);
			}
			::PostCmd(CMD_NORMAL + 871, 0);
			::PostCmd(CMD_NORMAL + 435, m_pInfo->dwData);
		}
		break;
	}
}
