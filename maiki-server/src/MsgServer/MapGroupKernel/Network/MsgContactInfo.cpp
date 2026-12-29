#include "AllMsg.h"
#include "MsgContactInfo.h"
CMsgContactInfo::CMsgContactInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgContactInfo::~CMsgContactInfo()
{
}
BOOL CMsgContactInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CONTACTINFO != this->GetType())
		return false;

	return true;
}
bool CMsgContactInfo::Create(OBJID idUser, DWORD dwLookFace, UCHAR ucLev, UCHAR ucProfession, USHORT usPk, OBJID idSyn,
							 UCHAR ucNobilityRank, UCHAR ucMemberTitle, USHORT usSynRankShow, LPCTSTR szMate)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_CONTACTINFO;
	if(!idUser)
		return false;

	m_pInfo->idUser			= idUser;
	m_pInfo->dwLookFace		= dwLookFace;
	m_pInfo->ucLev			= ucLev;
	m_pInfo->ucProfession	= ucProfession;
	m_pInfo->usPk			= usPk;
	m_pInfo->idSyn			= idSyn;
	m_pInfo->ucNobilityRank	= ucNobilityRank;
	m_pInfo->ucMemberTitle	= ucMemberTitle;
	m_pInfo->usSynRankShow	= usSynRankShow;
	if(szMate)
		::SafeCopy(m_pInfo->szMate, szMate, _MAX_NAMESIZE);
	return true;
}
void CMsgContactInfo::Process(void* pInfo)
{
}
