#include "allmsg.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "Npc.h"
#include "NpcManager.h"
#include "MsgNpcInfo.h"
#include "User.h"
#include "UserManager.h"
#include "GameAction.h"

CMsgNpcInfo::CMsgNpcInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgNpcInfo::~CMsgNpcInfo()
{

}

BOOL CMsgNpcInfo::CreateA(CNpc* pNpc)
{
	this->Init();
	m_pInfo->id			= pNpc->GetID();
	m_pInfo->usType		= pNpc->GetType();
	m_pInfo->usSort		= pNpc->GetSort();
	m_pInfo->dwLook		= pNpc->GetShowLookFace();
	m_pInfo->usCellX	= pNpc->GetPosX();
	m_pInfo->usCellY	= pNpc->GetPosY();
	m_pInfo->cLength	= pNpc->GetLength();
	m_pInfo->cFat		= pNpc->GetFat();
	m_pInfo->dwData		= pNpc->GetInt(NPCDATA_DATA0);

	m_StrPacker.AddString(pNpc->GetName());
	m_StrPacker.AddString(pNpc->GetInt(NPCDATA_OWNERTYPE) ? pNpc->GetStr(NPCDATA_OWNER_NAME) : pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME));
	if(pNpc->GetInt(NPCDATA_OWNERTYPE) == 1 && m_pInfo->dwData != 0 && (pNpc->GetType() == 47 || pNpc->GetType() == 48))
		m_StrPacker.AddString(pNpc->GetStr(NPCDATA_DATASTR));
	m_unMsgType	=_MSG_NPCINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}

BOOL CMsgNpcInfo::CreateB(CNpc* pNpc)
{
	CHECKF(pNpc);

	this->Init();

	m_pInfo->id			= pNpc->GetID();
	m_pInfo->usType		= pNpc->GetType();
	m_pInfo->usSort		= pNpc->GetSort();
	m_pInfo->dwLook		= pNpc->GetLookFace();
	m_pInfo->usCellX	= pNpc->GetPosX();
	m_pInfo->usCellY	= pNpc->GetPosY();
	m_pInfo->cLength	= pNpc->GetLength();
	m_pInfo->cFat		= pNpc->GetFat();
	m_pInfo->dwData		= pNpc->GetInt(NPCDATA_DATA0);

	if(pNpc->GetType() == 127)
	{
		m_StrPacker.AddString(pNpc->GetName());
		char szOwnerType[16];
		sprintf(szOwnerType, "%u", pNpc->GetInt(NPCDATA_OWNERTYPE));
		m_StrPacker.AddString(szOwnerType);
		m_StrPacker.AddString(pNpc->GetStr(NPCDATA_OWNER_NAME));
		m_StrPacker.AddString(pNpc->GetStr(NPCDATA_DATASTR));
	}

	m_unMsgType	=_MSG_NPCINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgNpcInfo::Create(CNpc* pNpc)
{
	this->Init();

	m_pInfo->id			= pNpc->GetID();
	m_pInfo->usType		= pNpc->GetType();
	m_pInfo->usSort		= pNpc->GetSort();
	m_pInfo->dwLook		= pNpc->GetLookFace();
	m_pInfo->usCellX	= pNpc->GetPosX();
	m_pInfo->usCellY	= pNpc->GetPosY();
	m_pInfo->cLength	= pNpc->GetLength();
	m_pInfo->cFat		= pNpc->GetFat();
	m_pInfo->dwData		= pNpc->GetInt(NPCDATA_DATA0);

	m_unMsgType	=_MSG_NPCINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgNpcInfo::Create(OBJID id, int nType, int nSort, int nLookFace, int nCellX, int nCellY, int nLength, int nFat, const char* pszName , DWORD dwData )
{
	this->Init();

	m_pInfo->id			= id;
	m_pInfo->usType		= (unsigned short)nType;
	m_pInfo->usSort		= (unsigned short)nSort;
	m_pInfo->dwLook		= nLookFace;
	m_pInfo->usCellX	= (unsigned short)nCellX;
	m_pInfo->usCellY	= (unsigned short)nCellY;
	m_pInfo->cLength	= (char)nLength;
	m_pInfo->cFat		= (char)nFat;
	m_pInfo->dwData		= dwData;

	if(pszName)
	{
		m_StrPacker.AddString(pszName);
	}

	m_unMsgType	=_MSG_NPCINFO;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgNpcInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgNpcInfo::Process(CGameSocket* pSocket)
{
#ifdef _MYDEBUG
	::LogSave("Process CMsgNpcInfo: ID:0x:%x, Type:%d, LookType:%d, CellX:%d, CellY:%d, Name:%s",
				m_pInfo->id	, m_pInfo->ucType,
				m_pInfo->usLook, m_pInfo->usCellX,
				m_pInfo->usCellY, m_pInfo->szName);

#endif
	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	MSGBUF	szMsg;
	sprintf(szMsg, "%d %d %u %d %d",
			m_pInfo->usCellX, m_pInfo->usCellY,
			m_pInfo->dwLook, m_pInfo->usType, m_pInfo->usSort);

	OBJID	idTaskItem = pUser->GetTaskItemID();
	if(idTaskItem == ID_NONE)
		return ;
	CItem* pItem = pUser->GetItem(idTaskItem);
	if(!pItem)
		return ;

	OBJID idAction = pUser->GetTaskItemActionID();
	if(idAction == ID_NONE)
		return ;

	GameAction()->ProcessAction(idAction, pUser, NULL, pItem, szMsg, 0);
}
