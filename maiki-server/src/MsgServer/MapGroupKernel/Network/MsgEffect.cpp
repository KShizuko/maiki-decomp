#include "AllMsg.h"
#include "MsgEffect.h"
CMsgEffect::CMsgEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
CMsgEffect::~CMsgEffect()
{
}
bool CMsgEffect::Create(USHORT usType, OBJID idRole)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EFFECT;
	m_pInfo->usType	= usType;
	m_pInfo->idRole	= idRole;
	return true;
}
bool CMsgEffect::CreateA(USHORT usType, OBJID idRole, USHORT usStrIndex)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EFFECT;
	m_pInfo->usType		= usType;
	m_pInfo->idRole		= idRole;
	m_pInfo->usStrIndex	= usStrIndex;
	return true;
}
bool CMsgEffect::Create(USHORT usType, OBJID idRole, USHORT usStrIndex, const char* pszStr1, const char* pszStr2)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EFFECT;
	m_pInfo->usType		= usType;
	m_pInfo->idRole		= idRole;
	m_pInfo->usStrIndex	= usStrIndex;
	if(pszStr1 && !AppendString(pszStr1))
		return false;
	if(pszStr2)
		return AppendString(pszStr2);
	return true;
}
bool CMsgEffect::AppendString(const char* szStr)
{
	CHECKF(szStr && szStr[0]);

	BOOL bRet = m_StrPacker.AddString(szStr);
	if(bRet)
		m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return bRet != FALSE;
}
BOOL CMsgEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_EFFECT != this->GetType())
		return false;

	return true;
}
void CMsgEffect::Process(void* pInfo)
{
	ASSERT(!"CMsgEffect::Process");
}
