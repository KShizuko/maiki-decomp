#include "MsgSynMemberInfo.h"
#include "Hero.h"
#include "GameDataSet.h"

CMsgSynMemberInfo::CMsgSynMemberInfo()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
}

CMsgSynMemberInfo::~CMsgSynMemberInfo()
{

}

BOOL CMsgSynMemberInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNMEMBERINFO != this->GetType())
		return false;
	return true;
}
BOOL CMsgSynMemberInfo::Create(char* pszName)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_SYNMEMBERINFO;
	if(!pszName && strlen(pszName) >= _MAX_NAMESIZE)
		return false;
	strcpy(m_pInfo->szName, pszName);
	return true;
}
void CMsgSynMemberInfo::Process(void* pInfo)
{
	SynMemberInfo* pMyInfo = g_objHero.GetReturnSynMemberInfo();

	pMyInfo->ucLevel		=m_pInfo->ucLevel;
	pMyInfo->usRank		=m_pInfo->usRank;
	pMyInfo->ucProfession	=m_pInfo->ucProfession;
	pMyInfo->ucNobilityRank	=m_pInfo->ucNobilityRank;
	pMyInfo->sPk			=m_pInfo->sPk;
	pMyInfo->dwLookFace		=m_pInfo->dwLookFace;
	pMyInfo->dwData4C		=m_pInfo->dwData34;
	strcpy(pMyInfo->szMate, m_pInfo->szMate);
	pMyInfo->dwData44[3]	=m_pInfo->ucData35;
	pMyInfo->dwData54		=m_pInfo->ucData34;

	::PostCmd(CMD_OPEN_FLASH_SYN_MEMBER_INFO);
}
