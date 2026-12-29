#include "AllMsg.h"
#include "Msg2050.h"
#include "EudemonFunc.h"
CMsg2050::CMsg2050()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsg2050::~CMsg2050()
{
}
void CMsg2050::Create(OBJID idEudemon, const SCORE_INFO* pScore)
{
	this->Init();
	m_pInfo->idEudemon	= idEudemon;
	memcpy(m_pInfo->setScore, pScore, sizeof(m_pInfo->setScore));
	m_unMsgType	=_MSG_2050;
	m_unMsgSize	=sizeof(MSG_Info);
}
void CMsg2050::Create(OBJID idEudemon, DWORD dwData, const SCORE_INFO* pScore)
{
	this->Init();
	m_pInfo->idEudemon	= idEudemon;
	m_pInfo->dwData		= dwData;
	memcpy(m_pInfo->setScore, pScore, sizeof(m_pInfo->setScore));

	m_unMsgType	=_MSG_2050;
	m_unMsgSize	=sizeof(MSG_Info);
}
