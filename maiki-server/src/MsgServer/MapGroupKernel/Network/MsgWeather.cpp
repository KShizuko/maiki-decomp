#include "AllMsg.h"
#include "MsgWeather.h"
#include "Weather.h"
#include "logfile.h"

CMsgWeather::CMsgWeather()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWeather::~CMsgWeather()
{
}

BOOL	CMsgWeather::Create (int nType, int nParticle, int nDir, DWORD nColor, BYTE ucData)
{
	if(nType <= WEATHER_NONE || nType >= WEATHER_ALL
				|| nParticle < 0 || nParticle >= MAX_WEATHER_INTENSITY
				|| nDir < 0 || nDir >= MAX_WEATHER_DIR)
	{
		ASSERT(!"CMsgWeather::Create()");
		return false;
	}

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_WEATHER;

	m_pInfo->nType		= nType;
	m_pInfo->nIntensity	= nParticle;
	m_pInfo->nDir		= nDir;
	m_pInfo->dwColor	= nColor;	m_pInfo->ucData	= ucData;

	return true;
}
BOOL	CMsgWeather::Create (const char* pszType, BYTE ucData)
{
	if(!pszType)
		return false;

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_WEATHER;

	m_pInfo->nType		= strtol(pszType, NULL, 16);
	m_pInfo->nIntensity	= 0;
	m_pInfo->nDir		= 0;
	m_pInfo->dwColor	= 0;	m_pInfo->ucData	= ucData;

	return true;
}

BOOL	CMsgWeather::Create		(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_WEATHER != this->GetType())
		return false;

	return true;
}

void	CMsgWeather::Process		(CGameSocket* pSocket)
{

	ASSERT(!"CMsgWeather::Process()");
}
