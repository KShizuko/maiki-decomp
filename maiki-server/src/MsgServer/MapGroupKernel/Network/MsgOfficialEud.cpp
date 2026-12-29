#include "AllMsg.h"
#include "MsgOfficialEud.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "User.h"
#include "EudemonOfficial.h"
CMsgOfficialEud::CMsgOfficialEud()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgOfficialEud::~CMsgOfficialEud()
{
}
BOOL CMsgOfficialEud::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_OFFICIALEUD != this->GetType())
		return false;

	return true;
}
bool CMsgOfficialEud::Create(USHORT usType, DWORD dwData)
{
	CHECKF(usType > MSG_OFFICIALEUD_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(MSG_PACKAGE_EUD_INFO);
	m_unMsgType	=_MSG_OFFICIALEUD;
	m_pInfo->dwData		= dwData;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;
	return true;
}
bool CMsgOfficialEud::CreateA(USHORT usType, OBJID idEudemon, DWORD dwData, int nSort)
{
	CHECKF(usType > MSG_OFFICIALEUD_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_OFFICIALEUD;
	m_pInfo->usAmount	= 1;
	m_pInfo->dwData		= dwData;
	m_pInfo->usType		= usType;
	m_pInfo->setInfo[m_pInfo->usAmount-1].id	= idEudemon;
	m_pInfo->setInfo[m_pInfo->usAmount-1].nSort	= nSort;
	return true;
}
bool CMsgOfficialEud::CreateB(USHORT usType, const MSG_PACKAGE_EUD_INFO* pInfo)
{
	CHECKF(usType > MSG_OFFICIALEUD_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_OFFICIALEUD;
	m_pInfo->dwData		= 0;
	m_pInfo->usAmount	= 0;
	m_pInfo->usType		= usType;
	if(pInfo)
	{
		MSG_PACKAGE_EUD_INFO& info = m_pInfo->setInfo[m_pInfo->usAmount];
		info.id				= pInfo->id;
		info.dwPart43			= pInfo->dwPart43;
		info.dwOfficialType	= pInfo->dwOfficialType;
		info.nStar			= pInfo->nStar;
		info.ucShowStar		= pInfo->ucShowStar;
		info.idOwner		= pInfo->idOwner;
		info.ucLevel		= pInfo->ucLevel;
		info.nSort			= pInfo->nSort;
		::SafeCopy(info.szName, pInfo->szName, _MAX_NAMESIZE);
		m_pInfo->usAmount++;
	}
	return true;
}
bool CMsgOfficialEud::Append(const MSG_PACKAGE_EUD_INFO* pInfo)
{
	CHECKF(m_unMsgSize + sizeof(MSG_PACKAGE_EUD_INFO) < MAX_PACKETSIZE && pInfo != NULL);

	m_unMsgSize	+= sizeof(MSG_PACKAGE_EUD_INFO);
	MSG_PACKAGE_EUD_INFO& info = m_pInfo->setInfo[m_pInfo->usAmount];
	info.id				= pInfo->id;
	info.dwPart43			= pInfo->dwPart43;
	info.dwOfficialType	= pInfo->dwOfficialType;
	info.nStar			= pInfo->nStar;
	info.ucShowStar		= pInfo->ucShowStar;
	info.idOwner		= pInfo->idOwner;
	info.ucLevel		= pInfo->ucLevel;
	info.nSort			= pInfo->nSort;
	::SafeCopy(info.szName, pInfo->szName, _MAX_NAMESIZE);
	m_pInfo->usAmount++;
	return true;
}
void CMsgOfficialEud::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	try {
	switch(m_pInfo->usType)
	{
	case MSG_OFFICIALEUD_QUERY_EUD_LIST:
		pUser->QueryEudemonOfficial()->SendEudList(m_pInfo->setInfo[0].id, m_pInfo->setInfo[0].dwPart43);
		break;
	case MSG_OFFICIALEUD_APPOINT:
		pUser->QueryEudemonOfficial()->Appoint(m_pInfo->setInfo[0].id, m_pInfo->setInfo[0].dwPart43);
		break;
	case MSG_OFFICIALEUD_DISMISS:
		pUser->QueryEudemonOfficial()->DismissAll(m_pInfo->setInfo[0].id);
		break;
	case MSG_OFFICIALEUD_QUERY_OFFICIAL_LIST:
		pUser->QueryEudemonOfficial()->SendOfficialList();
		break;
	}
	}catch(...)
	{
		::LogSave("switch(CMsgOfficialEud) TYPE [%d]", m_pInfo->usType);
	}
}
