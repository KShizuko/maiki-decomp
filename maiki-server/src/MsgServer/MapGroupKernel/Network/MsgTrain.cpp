#include "AllMsg.h"
#include "MsgTrain.h"
CMsgTrain::CMsgTrain()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgTrain::~CMsgTrain()
{
}
bool CMsgTrain::Create(UCHAR ucType, OBJID idRole, OBJID idMagicType, UCHAR ucLevel, OBJID idTarget)
{
	CHECKF(ucType > MSG_TRAIN_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TRAIN;
	m_pInfo->ucType			= ucType;
	m_pInfo->idRole			= idRole;
	m_pInfo->idMagicType	= idMagicType;
	m_pInfo->ucLevel		= ucLevel;
	m_pInfo->idTarget		= idTarget;
	return true;
}
BOOL CMsgTrain::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	return true;
}
void CMsgTrain::Process(void* pInfo)
{
}
