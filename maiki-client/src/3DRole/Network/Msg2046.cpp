#include "AllMsg.h"
#include "Hero.h"
#include "GameMsg.h"

CMsg2046::CMsg2046()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2046::~CMsg2046()
{

}

BOOL CMsg2046::Create(USHORT usAction, DWORD dwData)
{
	this->Init();
	m_pInfo->unMsgType	=_MSG_TYPE2046;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->usAction	=usAction;
	if (usAction == 5 || usAction == 7)
		m_pInfo->dwData[0]	=dwData;
	return true;
}

BOOL CMsg2046::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE2046 != this->GetType())
		return false;

	return true;
}

void CMsg2046::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 2:
		{
			int nAmount = (int)m_pInfo->dwData[0];
			if (nAmount <= 0)
				break;
			for (int i = 0; i < nAmount; i++)
				g_objHero.AddTaskState(m_pInfo->dwData[1 + i*2], m_pInfo->dwData[2 + i*2]);
			::PostCmd(CMD_NORMAL + 174);
		}
		break;
	case 4:
		{
			int nAmount = (int)m_pInfo->dwData[0];
			for (int i = 0; i < nAmount; i++)
				g_objHero.m_setTaskId.push_back(m_pInfo->dwData[1 + i]);
			::PostCmd(CMD_NORMAL + 174);
		}
		break;
	case 6:
		g_objHero.m_dwTaskData5080	=m_pInfo->dwData[0];
		g_objHero.m_dwTaskData5088	=m_pInfo->dwData[2];
		g_objHero.m_dwTaskData5084	=m_pInfo->dwData[1];
		::PostCmd(CMD_NORMAL + 174);
		break;
	case 8:
		if (m_pInfo->dwData[1] == 2)
		{
			g_objHero.DelTaskState(m_pInfo->dwData[0]);
			g_objGameMsg.AddMsg("已放弃该任务。");
			::PostCmd(CMD_NORMAL + 301);
		}
		else
			g_objGameMsg.AddMsg("该任务不存在。");
		break;
	case 10:
		g_objHero.SelectTask(m_pInfo->dwData[0]);
		g_objHero.DelTaskState(m_pInfo->dwData[0]);
		break;
	case 11:
		g_objHero.SetTaskState(m_pInfo->dwData[0], m_pInfo->dwData[1]);
		break;
	default:
		break;
	}
}
