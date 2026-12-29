#include "AllMsg.h"
#include "FeatureHub.h"
#include "Hero.h"

CMsg1039::CMsg1039()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1039::~CMsg1039()
{

}

BOOL CMsg1039::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1039 == this->GetType();
}

void CMsg1039::Process(void* pInfo)
{
	if (m_pInfo->usAction != 1)
		return;

	for (int i = 0; i < m_pInfo->usAmount; i++)
	{
		FEATUREHUB_MEMBER* pElement = new (std::nothrow) FEATUREHUB_MEMBER;
		if (!pElement)
			return;
		pElement->id		= m_pInfo->setEntry[i].id;
		pElement->dwData4	= m_pInfo->setEntry[i].dwData24;
		pElement->bOnline	= (m_pInfo->setEntry[i].dwData24 != 0);
		pElement->strName	= m_pInfo->setEntry[i].szName;
		pElement->nData1C	= m_pInfo->setEntry[i].dwMode ? 16 : 8;
		pElement->fData20	= (float)(m_pInfo->setEntry[i].nData18 * (double)0.0016666667f);
		pElement->nData28	= m_pInfo->setEntry[i].dwData1C;
		pElement->fData24	= (float)(m_pInfo->setEntry[i].nData20 * (double)0.01f);
		if (m_pInfo->setEntry[i].dwMode == 0)
			FeatureHubQuery()->AddMemberB4(pElement);
		else if (m_pInfo->setEntry[i].dwMode == 1)
			FeatureHubQuery()->AddMemberC4(pElement);

		g_objHero.SetSchoolMemberData5C(m_pInfo->setEntry[i].id,
			(float)(m_pInfo->setEntry[i].nData18 * (double)0.0016666667f),
			m_pInfo->setEntry[i].dwData1C,
			(float)(m_pInfo->setEntry[i].nData20 * (double)0.01f));
	}

	if (m_pInfo->setEntry[0].dwMode == 0)
		::PostCmd(CMD_NORMAL + 888, 0);
	else if (m_pInfo->setEntry[0].dwMode == 1)
		::PostCmd(CMD_NORMAL + 883, 0);
}
