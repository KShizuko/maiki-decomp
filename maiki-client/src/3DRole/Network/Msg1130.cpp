#include "AllMsg.h"
#include "Hero.h"

CMsg1130::CMsg1130()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1130::~CMsg1130()
{

}

BOOL CMsg1130::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	if(_MSG_TYPE1130 != this->GetType())
		return false;

	return true;
}

void CMsg1130::Process(void* pInfo)
{
	if (m_pInfo->usPage == 0)
	{
		if (m_pInfo->usType == 1)
			g_objHero.ClearRecord543C();
		else if (m_pInfo->usType == 2)
			g_objHero.ClearRecord546C();
	}

	for (int i = 0; i < m_pInfo->sAmount; i++)
	{
		const RecordInfo& info = m_pInfo->setRecord[i];
		CHero::ListRecord infoRecord;
		infoRecord.dwID		= info.dwID;
		infoRecord.strData1C = info.szText24;
		infoRecord.strData0C = info.szText10;
		infoRecord.wData6	= info.usData20;
		infoRecord.wData4	= info.usData8;
		infoRecord.dwData8	= info.dwData0C;
		if (m_pInfo->usType == 1)
			g_objHero.AddRecord543C(infoRecord);
		else
			g_objHero.AddRecord546C(infoRecord);
	}

	if (m_pInfo->usPage == 1)
	{
		if (m_pInfo->usType == 1)
			::PostCmd(CMD_NORMAL + 247, m_pInfo->dwData);
		else
			::PostCmd(CMD_NORMAL + 248, m_pInfo->dwData);
	}
}
