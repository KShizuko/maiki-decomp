#include "AllMsg.h"
#include "Hero.h"

CMsgMercenary::CMsgMercenary()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMercenary::~CMsgMercenary()
{

}

BOOL CMsgMercenary::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_MERCENARY != this->GetType())
		return false;

	return true;
}

BOOL CMsgMercenary::Create(USHORT usAction, DWORD dwData, DWORD dwData2)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_MERCENARY;
	m_pInfo->usAction	=usAction;
	m_pInfo->dwData		=dwData;
	if(usAction != 1 && usAction != 5)
		m_pInfo->dwList[0] = dwData2;
	return true;
}

void CMsgMercenary::Process(void* pInfo)
{
	MYASSERT(m_pInfo);
	switch(m_pInfo->usAction)
	{
	case 2:
		if(m_pInfo && &m_pInfo->dwData && (int)m_pInfo->dwData > 0)
		{
			for(int i = 0; i < (int)m_pInfo->dwData; i++)
				g_objHero.AddData4E80(m_pInfo->dwList[i]);
			::PostCmd(CMD_NORMAL + 187);
		}
		break;
	case 6:
		g_objHero.m_dwData4E90 = m_pInfo->dwData;
		::PostCmd(CMD_NORMAL + 188, m_pInfo->dwData);
		break;
	default:
		break;
	}
}
