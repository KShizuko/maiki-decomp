#include "AllMsg.h"
#include "FeatureHub.h"

CMsg1038::CMsg1038()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1038::~CMsg1038()
{

}

BOOL CMsg1038::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1038 == this->GetType();
}

void CMsg1038::Process(void* pInfo)
{
	FEATUREHUB_MEMBER* pElement = new (std::nothrow) FEATUREHUB_MEMBER;
	if (!pElement)
		return;
	pElement->id		= m_pInfo->id;
	pElement->strName	= m_pInfo->szName;
	pElement->dwData4	= m_pInfo->dwData1C;
	pElement->bOnline	= (m_pInfo->dwData1C != 0);
	pElement->nData1C	= m_pInfo->dwData4 ? 16 : 8;
	pElement->fData20	= (float)(m_pInfo->nData20 * (double)0.0016666667f);
	pElement->nData28	= (int)m_pInfo->usData24;
	pElement->fData24	= (float)((int)m_pInfo->usData26 * (double)0.01f);
	FeatureHubQuery()->AddMemberA4(pElement);
}
