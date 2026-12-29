#include "AllMsg.h"
#include "SynTotem.h"

CMsg2058::CMsg2058()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2058::~CMsg2058()
{

}

void CMsg2058::Create(OBJID idItem, USHORT usAction)
{
	this->Init();

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_TYPE2058;
	m_pInfo->info.idItem	=idItem;
	m_pInfo->usAction		=usAction;
}

BOOL CMsg2058::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2058 == this->GetType();
}

void CMsg2058::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		if (m_pInfo->usData6 != 1)
		{
			if (!g_objHero.QuerySynPrompt()->IsReady())
				g_objHero.QuerySynPrompt()->AddInfoQuiet(&m_pInfo->info);
			else
				g_objHero.QuerySynPrompt()->AddInfo(&m_pInfo->info);
		}
		g_objHero.QuerySynTotem()->AddItemInfo((const SynTotemItemInfo*)&m_pInfo->info);
		break;
	}
}
