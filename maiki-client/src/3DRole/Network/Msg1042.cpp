#include "AllMsg.h"
#include "Magic.h"
#include "GamePlayerSet.h"

CMsg1042::CMsg1042()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1042::~CMsg1042()
{

}

BOOL CMsg1042::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1042 == this->GetType();
}

void CMsg1042::Process(void* pInfo)
{
	CPlayer* pUser = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if (!pUser)
		return;

	CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_pInfo->idTarget, false);
	if (!pTarget)
		return;

	if (m_pInfo->ucAction == 1)
	{
		MagicTypeInfo infoMagicType;
		if (!CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->idMagicType, m_pInfo->ucLevel, infoMagicType))
			return;
	}
}
