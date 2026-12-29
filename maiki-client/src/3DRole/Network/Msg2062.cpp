#include "AllMsg.h"
#include "FeatureHub.h"

CMsg2062::CMsg2062()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2062::~CMsg2062()
{

}

BOOL CMsg2062::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2062 == this->GetType();
}

void CMsg2062::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 0:
	case 1:
		{
			for (int i = 0; i < m_pInfo->usAmount; i++)
			{
				if (0 == m_pInfo->setEntry[i].ucFlag)
					FeatureHubQuery()->DelEntry08(m_pInfo->setEntry[i].idData);
				else
					FeatureHubQuery()->SetEntry08(m_pInfo->setEntry[i].idData, m_pInfo->setEntry[i].ucFlag, 1 == m_pInfo->usAction);
			}
		}
		break;
	case 2:
		FeatureHubQuery()->DelEntry08Marked();
		break;
	}
	::PostCmd(CMD_NORMAL + 638, 0);
}
