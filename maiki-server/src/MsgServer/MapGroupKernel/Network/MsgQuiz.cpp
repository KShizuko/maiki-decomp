#include "AllMsg.h"
#include "MsgQuiz.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "QuizManager.h"
#include "PresentExpBall.h"
CMsgQuiz::CMsgQuiz()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgQuiz::~CMsgQuiz()
{
}
BOOL CMsgQuiz::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_QUIZ != this->GetType())
		return false;

	return true;
}
BOOL CMsgQuiz::CreateHead(int nType)
{
	if(!nType)
		return false;

	this->Init();
	m_pInfo->ucType	= nType;
	m_unMsgType	=_MSG_QUIZ;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgQuiz::CreateHead(int nType, DWORD dwData)
{
	if(!nType)
		return false;

	this->Init();
	m_pInfo->ucType	= nType;
	m_pInfo->dwData	= dwData;
	m_unMsgType	=_MSG_QUIZ;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgQuiz::CreateHead(int nType, DWORD dwData, USHORT usData, UCHAR ucParam)
{
	if(!nType)
		return false;

	this->Init();
	m_pInfo->ucType		= nType;
	m_pInfo->dwData		= dwData;
	m_pInfo->usData		= usData;
	m_pInfo->ucParam	= ucParam;
	m_unMsgType	=_MSG_QUIZ;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}
BOOL CMsgQuiz::AppendStr(LPCTSTR pszStr, USHORT usData)
{
	CHECKF(pszStr);
	m_pInfo->usData	= usData;
	m_StrPacker.AddString(pszStr);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);
	return true;
}
bool CMsgQuiz::AppendBuf(const char* pBuf, int nLen)
{
	CHECKF(pBuf && nLen);
	int nMsgSize = sizeof(MSG_Info)-1+nLen;
	CHECKF(nMsgSize < MAX_PACKETSIZE);

	m_pInfo->usBufLen	= nLen;
	m_unMsgSize	=nMsgSize;
	memcpy(m_pInfo->szBuf, pBuf, nLen);
	return true;
}
bool CMsgQuiz::AppendBuf2(const char* pBuf, int nLen)
{
	CHECKF(pBuf && nLen && m_pInfo->usBufLen);
	int nMsgSize = sizeof(MSG_Info)-1+m_pInfo->usBufLen+nLen;
	CHECKF(nMsgSize < MAX_PACKETSIZE);

	m_pInfo->usBufLen2	= nLen;
	m_unMsgSize	=nMsgSize;
	memcpy(m_pInfo->szBuf+m_pInfo->usBufLen, pBuf, nLen);
	return true;
}
void CMsgQuiz::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	char szBuf[256];
	m_StrPacker.GetString(0, szBuf, sizeof(szBuf));

	try {
	switch(m_pInfo->ucType)
	{
	case MSGQUIZ_ANSWER:
		QuizManager()->Answer(pUser, m_pInfo->dwData, m_pInfo->ucParam);
		break;
	case MSGQUIZ_QUIT:
		QuizManager()->Quit(pUser);
		break;
	case MSGQUIZ_EXPBALL_ANSWER:
		PresentExpBall()->Answer(pUser, m_pInfo->ucParam);
		break;
	case MSGQUIZ_EXPBALL_MK20:
		PresentExpBall()->QuitUser(pUser);
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGQUIZ) TYPE [%d] ID [%u]", m_pInfo->ucType, m_pInfo->dwData);
	}
}
