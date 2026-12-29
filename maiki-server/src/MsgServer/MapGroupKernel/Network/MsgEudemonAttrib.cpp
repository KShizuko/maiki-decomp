#include "AllMsg.h"
#include "MsgEudemonAttrib.h"
#include "User.h"
#include "UserManager.h"
#include "MapGroup.h"

CMsgEudemonAttrib::CMsgEudemonAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgEudemonAttrib::~CMsgEudemonAttrib()
{
}

BOOL CMsgEudemonAttrib::Create(OBJID idEudemon, int nType, DWORD dwData, int nQueryType)
{
	IF_NOT (nType >= 0 && nType < EUDATTR_LAST)
		return false;

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(ST_EUDEMON_ATTRIB);
	m_unMsgType		= _MSG_EUDEMONATTRIB;

	m_pInfo->idEudemon	= idEudemon;
	m_pInfo->dwAttributeNum		= 0;
	m_pInfo->nQueryType	= nQueryType;

	if (nType >= 0 && nType < EUDATTR_LAST)
	{
		m_unMsgSize	+= sizeof(ST_EUDEMON_ATTRIB);
		m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeType	= nType;
		m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= dwData;
		m_pInfo->dwAttributeNum ++;
	}

	return true;
}

BOOL CMsgEudemonAttrib::Create(OBJID idEudemon, int nQueryType)
{
	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) - sizeof(ST_EUDEMON_ATTRIB);
	m_unMsgType		= _MSG_EUDEMONATTRIB;

	m_pInfo->idEudemon	= idEudemon;
	m_pInfo->dwAttributeNum		= 0;
	m_pInfo->nQueryType	= nQueryType;

	return true;
}
BOOL CMsgEudemonAttrib::Append(int nType, DWORD dwData)
{
	CHECKF(nType >= 0 && nType < EUDATTR_LAST);
	CHECKF(m_unMsgSize + sizeof(ST_EUDEMON_ATTRIB) < MAX_PACKETSIZE);

	m_unMsgSize		+= sizeof(ST_EUDEMON_ATTRIB);
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeType	= nType;
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= dwData;
	m_pInfo->dwAttributeNum ++;

	return true;
}

BOOL CMsgEudemonAttrib::AppendExp(int nType, I64 i64Exp)
{
	CHECKF(nType == EUDATTR_EXP);
	CHECKF(m_unMsgSize + sizeof(ST_EUDEMON_ATTRIB)*2 < MAX_PACKETSIZE);

	m_unMsgSize		+= sizeof(ST_EUDEMON_ATTRIB);
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeType	= nType;
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (DWORD)(i64Exp & 0xFFFFFFFF);
	m_pInfo->dwAttributeNum ++;

	m_unMsgSize		+= sizeof(ST_EUDEMON_ATTRIB);
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeType	= EUDATTR_EXP_HIGH;
	m_pInfo->setEudemonAttrib[m_pInfo->dwAttributeNum].dwAttributeData	= (DWORD)(i64Exp >> 32);
	m_pInfo->dwAttributeNum ++;

	return true;
}

BOOL CMsgEudemonAttrib::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_EUDEMONATTRIB != this->GetType())
		return false;

	return true;
}

void CMsgEudemonAttrib::Process(CGameSocket* pSocket)
{
#ifdef _DEBUGx
	::LogSave("Process msg: CMsgEudemonAttrib.");
#endif
}
