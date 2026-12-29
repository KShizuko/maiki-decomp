#include "AllMsg.h"
#include "MsgCastle.h"
#include "MapGroup.h"
#include "GameConfig.h"
#include "Castle.h"
CMsgCastle::CMsgCastle()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgCastle::~CMsgCastle()
{
}
BOOL CMsgCastle::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CASTLE != this->GetType())
		return false;

	return true;
}
bool CMsgCastle::Create(CCastle* pCastle, int nRelation)
{
	CHECKF(pCastle);

	this->Init();
	m_pInfo->idCastle		= pCastle->GetInt(CASTLEDATA_ID_);
	::SafeCopy(m_pInfo->szName, pCastle->GetStr(CASTLEDATA_Name), _MAX_NAMESIZE);
	m_pInfo->idCopyMapDoc	= pCastle->m_idCopyMapDoc;
	m_pInfo->ucType			= pCastle->GetInt(CASTLEDATA_TYPE);
	m_pInfo->ucLevel		= pCastle->GetInt(CASTLEDATA_Level);
	m_pInfo->ucRelation		= nRelation;
	m_pInfo->ucConfig2005	= ConfigSet()->GetType2005();
	m_pInfo->dwHappiness	= pCastle->GetInt(CASTLEDATA_HAPPINESS);
	m_pInfo->idOwner		= pCastle->GetInt(CASTLEDATA_OWNERID);
	m_pInfo->dwEudTotalStar	= pCastle->GetInt(CASTLEDATA_EUD_TOTAL_STAR);
	m_pInfo->dwPopulation	= pCastle->GetInt(CASTLEDATA_POPULATION);
	m_pInfo->dwMaxPopulation	= pCastle->GetInt(CASTLEDATA_MAX_POPULATION);
	m_pInfo->dwFood			= pCastle->GetInt(CASTLEDATA_FOOD);
	m_pInfo->dwMaxFood		= pCastle->GetInt(CASTLEDATA_MAX_FOOD);
	m_pInfo->ucCountTime	= pCastle->GetInt(CASTLEDATA_COUNT_TIME);
	m_pInfo->ucBuildOperTimes	= pCastle->GetInt(CASTLEDATA_BUILD_OPER_TIMES);

	m_unMsgType	=_MSG_CASTLE;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgCastle::Process(void* pInfo)
{
}
