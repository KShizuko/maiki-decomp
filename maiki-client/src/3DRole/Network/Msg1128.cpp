#include "Msg1128.h"
#include "Hero.h"
#include "FeatureHub.h"

CMsg1128::CMsg1128()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1128::~CMsg1128()
{

}

BOOL CMsg1128::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1128 != this->GetType())
		return false;

	return true;
}

void CMsg1128::Process(void* pInfo)
{
	if (m_pInfo->usPage == 0)
		g_objHero.ClearListRecord(0);

	for (int i = 0; i < m_pInfo->sAmount; i++)
	{
		CHero::ListRecord info;
		info.dwID		= m_pInfo->setRecord[i].dwID;
		info.dwData8	= m_pInfo->setRecord[i].dwData8;
		info.strData1C	= FeatureHubQuery()->FormatLinkName(m_pInfo->setRecord[i].szData20);
		info.strData0C	= m_pInfo->setRecord[i].szData0C;
		info.wData6		= m_pInfo->setRecord[i].usData1C;
		info.wData4		= m_pInfo->setRecord[i].usData4;
		g_objHero.AddListRecord(info, 0);
	}

	if (m_pInfo->usPage == 1)
		::PostCmd(CMD_NORMAL + 227, m_pInfo->dwData);
}
