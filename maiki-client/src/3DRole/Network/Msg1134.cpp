#include "AllMsg.h"
#include "Hero.h"

CMsg1134::CMsg1134()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1134::~CMsg1134()
{

}

BOOL CMsg1134::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1134 == this->GetType();
}

void CMsg1134::Process(void* pInfo)
{
	if (m_pInfo->sAmount <= 0)
		return;

	VEC_RECORDMAPINFO setRecord;
	for (int i = 0; i < m_pInfo->sAmount; i++)
	{
		RecordMapInfo info;
		info.dwData0	=m_pInfo->setRecord[i].dwData0;
		info.strName4	=m_pInfo->setRecord[i].szName4;
		info.strName14	=m_pInfo->setRecord[i].szName14;
		info.dwData24	=m_pInfo->setRecord[i].dwData24;
		info.dwData28	=m_pInfo->setRecord[i].dwData28;
		setRecord.push_back(info);
	}

	IRecordMap* pObj = g_objHero.QueryRecordMap();
	if (pObj)
		pObj->AddRecordSet(m_pInfo->dwData8, setRecord);

	g_objHero.SetData6308(m_pInfo->dwDataC);
	::PostCmd(CMD_NORMAL + 804, 0);
}
