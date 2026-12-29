#include "AllMsg.h"
#include "MsgTotemPreview.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "Syndicate.h"
CMsgTotemPreview::CMsgTotemPreview()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgTotemPreview::~CMsgTotemPreview()
{
}
BOOL CMsgTotemPreview::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TOTEMPREVIEW != this->GetType())
		return false;

	return true;
}
bool CMsgTotemPreview::Create(const TOTEM_PREVIEW_INFO* pInfo, bool bQuery)
{
	CHECKF(pInfo && pInfo->idEudemon != ID_NONE);

	this->Init();
	m_unMsgType	=_MSG_TOTEMPREVIEW;
	m_pInfo->usAction	= TOTEMPREVIEW_QUERY;
	m_pInfo->usQuery	= bQuery;
	memcpy(&m_pInfo->info, pInfo, sizeof(TOTEM_PREVIEW_INFO));

	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}
void CMsgTotemPreview::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	IF_NOT(pUser)
		return;
	if(!pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return;
	}

	DEBUG_TRY
	switch(m_pInfo->usAction)
	{
	case TOTEMPREVIEW_QUERY:
		{
			CSyndicate* pSyn = pUser->GetSyndicate();
			IF_NOT(pSyn)
				return;
			pSyn->CheckRegister(pUser, m_pInfo->info.idEudemon, true);
		}
		break;
	}
	DEBUG_CATCH("CMsgTotemPreview::Process()")
}
