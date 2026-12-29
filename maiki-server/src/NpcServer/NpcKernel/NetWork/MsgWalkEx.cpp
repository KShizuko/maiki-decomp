#include "AllMsg.h"
#include "npcworld.h"
#include "RoleInfoManager.h"

CMsgWalkEx::CMsgWalkEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWalkEx::~CMsgWalkEx()
{

}

BOOL CMsgWalkEx::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_WALKEX != this->GetType())
		return false;

	return true;
}

BOOL CMsgWalkEx::Create(OBJID idUser, USHORT usPosX, USHORT usPosY, UCHAR ucDir, UCHAR ucMode)
{
	if(idUser == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_WALKEX;

	m_pInfo->idUser		= idUser;
	m_pInfo->usPosX		= usPosX;
	m_pInfo->usPosY		= usPosY;
	m_pInfo->ucDir		= ucDir;
	m_pInfo->ucMode		= ucMode;
	return true;
}
void CMsgWalkEx::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgWalkEx, idUser:%u, dir:%u, mode:%u",
		m_pInfo->idUser, m_pInfo->ucDir, m_pInfo->ucMode);
#endif
	
	if(IsSceneID(m_pInfo->idUser))
	{
		ASSERT(!"CMsgWalkEx");
	}
	else if(IsNpcID(m_pInfo->idUser))
	{
	}
	else
	{
		CUserPtr pUser = UserManager()->QueryUser(m_pInfo->idUser);
		if(pUser)
		{
			CGameMap* pMap = pUser->GetMap();
			IF_OK(pMap)
			{
				if(pMap->IsValidPoint(m_pInfo->usPosX, m_pInfo->usPosY))
					pUser->SetPos(m_pInfo->usPosX, m_pInfo->usPosY);
			}
		}
		else
		{
			OBJID	idUser	= m_pInfo->idUser;
			if(g_pRoleInfoManager->Find(idUser))
				return;

			if((idUser >= PLAYER_ID_FIRST && idUser <= 1999999999) || (idUser >= 2000000000 && idUser <= 3899999999))
			{
				CMsgAction	msg;
				if(msg.Create(1, 0, 0, 0, actionUnknown153, idUser))
				{
					NpcWorld()->SendMsg(ID_NONE, &msg);
					g_pRoleInfoManager->Insert(idUser);
				}
			}
		}
	}
}
