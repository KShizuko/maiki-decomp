#include "MessagePort.h"
#include "AllMsg.h"
#include "MsgResumePlayer.h"
#include "UserList.h"
#include "logfile.h"
using namespace world_kernel;
#include "WorldKernel.h"
CMsgResumePlayer::CMsgResumePlayer()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgResumePlayer::~CMsgResumePlayer()
{

}

BOOL CMsgResumePlayer::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_RESUMEPLAYER != this->GetType())
		return false;

	return true;
}

bool CMsgResumePlayer::Create(OBJID idAccount, USHORT usLev, USHORT usProfession, LPCTSTR pszName)
{
	CHECKF(pszName);
	this->Init();
	m_pInfo->idAccount		= idAccount;
	m_pInfo->usLev			= usLev;
	m_pInfo->usProfession	= usProfession;
	SafeCopy(m_pInfo->szName, pszName, _MAX_NAMESIZE);

	m_unMsgType	=_MSG_RESUMEPLAYER;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}

void CMsgResumePlayer::Process(void* pInfo)
{
	CHECK(pInfo);

	if(!g_UserList.ResumePlayer(GetSocketID(), m_pInfo->idAccount))
	{
		CMsgTalk msg;
		IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, ROLE_RESUME_ERR_STR, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendMsg(&msg);
		LOGERROR("ResumePlayer failed idSocket[%u] idAccount[%u]", GetSocketID(), m_pInfo->idAccount);
		GameWorld()->KickOutAccount(m_pInfo->idAccount, "");
		GameWorld()->KickOutSocket(GetSocketID());
	}
}
