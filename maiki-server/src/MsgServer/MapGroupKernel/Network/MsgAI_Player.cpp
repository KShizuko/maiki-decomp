#include "AllMsg.h"
#include "MsgAI_Player.h"
#include "User.h"
#include "GameMap.h"
CMsgAI_Player::CMsgAI_Player()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgAI_Player::~CMsgAI_Player()
{
}
bool CMsgAI_Player::Create(IRole* pRole)
{
	CHECKF(pRole);

	CUser*		pOwner	= pRole->QueryOwnerUser();
	CGameMap*	pMap	= pRole->GetMap();
	m_pInfo->id			= pRole->GetID();
	m_pInfo->idOwner	= pOwner ? pOwner->GetID() : ID_NONE;
	pRole->GetEffect(m_pInfo->setEffect);
	m_pInfo->dwLookFace	= pRole->GetLookFace();
	m_pInfo->usPosX		= pRole->GetPosX();
	m_pInfo->usPosY		= pRole->GetPosY();
	m_pInfo->ucDir		= pRole->GetDir();
	m_pInfo->ucPose		= pRole->GetPose();
	m_pInfo->idMap		= pMap ? pMap->GetID() : ID_NONE;
	BOOL bOK = m_StrPacker.AddString(pRole->GetName());
	CHECKF(bOK);

	m_unMsgType	=_MSG_AI_PLAYER;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}

BOOL CMsgAI_Player::Create(char* pbufMsg, DWORD dwMsgSize)
{
	return false;
}

void CMsgAI_Player::Process(void* pInfo)
{
}
