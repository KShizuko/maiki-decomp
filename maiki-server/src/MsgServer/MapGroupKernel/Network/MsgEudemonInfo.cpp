#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "MsgEudemonInfo.h"

CMsgEudemonInfo::CMsgEudemonInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgEudemonInfo::~CMsgEudemonInfo()
{

}

BOOL CMsgEudemonInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_EUDEMONINFO != this->GetType())
		return false;

	return true;
}

BOOL CMsgEudemonInfo::Create(CEudemon* pEudemon, int nMode)
{
	if(!pEudemon)
		return false;

	this->Init();

	m_pInfo->id				= pEudemon->GetID();
	pEudemon->GetEffect(m_pInfo->dwEffect);

	m_pInfo->dwLookFace		= pEudemon->GetLookFace();
	CUser* pOwner = pEudemon->QueryOwnerUser();
	if(pOwner)
		m_pInfo->idOwner	= pOwner->GetID();
	m_pInfo->usLife			= pEudemon->GetLife();
	m_pInfo->usMaxLife		= pEudemon->GetMaxLife(1);
	m_pInfo->dwType			= pEudemon->GetType();
	m_pInfo->usPosX			= pEudemon->GetPosX();
	m_pInfo->usPosY			= pEudemon->GetPosY();
	m_pInfo->ucDir			= pEudemon->GetDir();
	m_pInfo->ucPose			= pEudemon->GetPose();
	m_pInfo->ucDamageType	= pEudemon->GetInt(EUD_DAMAGE_TYPE);
	m_pInfo->ucTalent[0]	= pEudemon->GetTalent1();
	m_pInfo->ucTalent[1]	= pEudemon->GetTalent2();
	m_pInfo->ucTalent[2]	= pEudemon->GetTalent3();
	m_pInfo->ucTalent[3]	= pEudemon->GetTalent4();
	m_pInfo->ucTalent[4]	= pEudemon->GetTalent5();
	m_pInfo->usCinnabar		= pEudemon->GetInt(EUD_CINNABAR);
	m_pInfo->ucMode			= nMode;

	EUD_CHART_INFO* pInfo = pEudemon->QueryChartInfo();
	IF_OK(pInfo)
	{
		m_pInfo->ucBestType		= pInfo->ucBestType;
		m_pInfo->ucBestRank		= pInfo->ucBestRank;
	}

	if(pEudemon->IsRebornOrEvolved())
		m_pInfo->dwStarLev	= pEudemon->GetStarLevel();
	else
		m_pInfo->dwStarLev	= 0;

	m_StrPacker.AddString(pEudemon->GetName());

	m_unMsgType	=_MSG_EUDEMONINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

void CMsgEudemonInfo::Process(void* pInfo)
{
}
