#include "AllMsg.h"
#include "NpcWorld.h"
#include "UserManager.h"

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

void CMsgEudemonInfo::Process(void *pInfo)
{
	char szName[_MAX_NAMESIZE]		="";

	m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);

	ST_USERINFO	info;
	memset(&info, 0, sizeof(ST_USERINFO));
	info.id				= m_pInfo->id;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	info.dwLookFace		= m_pInfo->dwLookFace;
	info.setEffect		= m_pInfo->setEffect;

	info.usPosX			= m_pInfo->usPosX;
	info.usPosY			= m_pInfo->usPosY;
	info.ucDir			= m_pInfo->ucDir;
	info.ucPose			= m_pInfo->ucPose;

	info.ucSizeAdd		= 0;
	int nTransLook	= info.dwLookFace / MASK_CHANGELOOK;
	if(nTransLook > 0)
		info.ucSizeAdd	= CUserManager::GetSizeAdd(nTransLook);

	CNpcPtr pNpc = NpcManager()->QueryNpc(this->GetNpcID());
	IF_NOT(pNpc)
	{
		LOGWARNING("CMsgPlayer: no NPC found for the message, the game server may have restarted.");
		return;
	}

	if(NpcManager()->QueryNpc(info.id))
		return ;

	OBJID idMap = pNpc->GetMapID();
	ASSERT(idMap);
	if(idMap == ID_NONE)
		return;

	CUserPtr pUser = UserManager()->QueryUser(info.id);
	if(pUser)
	{
		pUser->UpdateInfo(&info, idMap);
		return ;
	}

	pUser = CUser::CreateNew();
	CHECK(pUser);
	if(pUser->Create(&info, idMap))
	{
		UserManager()->QuerySet()->AddObj(pUser);
		return ;
	}
	else
	{
		pUser->ReleaseByOwner();
		ASSERT(!"pUser->Create()");
	}
}
