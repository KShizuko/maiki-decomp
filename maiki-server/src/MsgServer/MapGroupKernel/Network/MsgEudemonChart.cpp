#include "AllMsg.h"
#include "MapGroup.h"
#include "Eudemon.h"
#include "MsgEudemonChart.h"
CMsgEudemonChart::CMsgEudemonChart()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgEudemonChart::~CMsgEudemonChart()
{
}
BOOL CMsgEudemonChart::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_EUDEMONCHART != this->GetType())
		return false;

	return true;
}
BOOL CMsgEudemonChart::Create(CEudemon* pEudemon)
{
	CHECKF(pEudemon);

	this->Init();

	m_pInfo->idItem		= pEudemon->GetItemID();
	m_pInfo->idOwner	= pEudemon->GetOwnerID();
	m_pInfo->setRank[0]	= pEudemon->QueryChartInfo()->setRank[0];
	m_pInfo->setRank[1]	= pEudemon->QueryChartInfo()->setRank[1];
	m_pInfo->setRank[2]	= pEudemon->QueryChartInfo()->setRank[2];
	m_pInfo->setRank[3]	= pEudemon->QueryChartInfo()->setRank[3];
	m_pInfo->setRank[4]	= pEudemon->QueryChartInfo()->setRank[4];
	m_pInfo->setRank[5]	= pEudemon->QueryChartInfo()->setRank[5];
	m_pInfo->setRank[6]	= pEudemon->QueryChartInfo()->setRank[6];
	m_pInfo->setRank[7]	= pEudemon->QueryChartInfo()->setRank[7];
	m_pInfo->setRank[8]	= pEudemon->QueryChartInfo()->setRank[8];
	m_pInfo->setRank[9]	= pEudemon->QueryChartInfo()->setRank[9];
	m_pInfo->setRank[10]	= pEudemon->QueryChartInfo()->setRank[10];
	m_pInfo->setRank[11]	= pEudemon->QueryChartInfo()->setRank[11];
	m_pInfo->setRank[12]	= pEudemon->QueryChartInfo()->setRank[12];
	m_pInfo->setRank[13]	= pEudemon->QueryChartInfo()->setRank[13];
	m_pInfo->setRank[14]	= pEudemon->QueryChartInfo()->setRank[14];
	m_pInfo->setRank[15]	= pEudemon->QueryChartInfo()->setRank[15];
	m_pInfo->setRank[16]	= pEudemon->QueryChartInfo()->setRank[16];
	m_pInfo->ucOfficialRank	= pEudemon->QueryChartInfo()->ucOfficialRank;

	m_unMsgType	=_MSG_EUDEMONCHART;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgEudemonChart::Process(void* pInfo)
{
	ASSERT(!"CMsgEudemonChart::Process()");
}
