#include "AllMsg.h"
#include "Hero.h"
#include "ContactPerson.h"
#include "GameMsg.h"
#include "GameDataSet.h"
CMsgContactPerson::CMsgContactPerson()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgContactPerson::~CMsgContactPerson()
{
}
BOOL CMsgContactPerson::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return true;
	return _MSG_TYPE1036 == this->GetType();
}
bool CMsgContactPerson::Create(USHORT usAction, OBJID idTarget, const char* pszName)
{
	MYASSERT(pszName);

	m_pInfo->usAction	=usAction;
	m_pInfo->idTarget	=idTarget;
	if (pszName)
		m_StrPacker.AddString(pszName);
	m_pInfo->unMsgType	=_MSG_TYPE1036;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}

void CMsgContactPerson::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case 1:
		{
			char szName[256] = "";
			m_StrPacker.GetString(0, szName, 256);
			g_objHero.SetContactApplyName(szName);
			::PostCmd(CMD_NORMAL + 452, (int)m_pInfo->idTarget);
		}
		break;
	case 3:
		{
			char szName[256] = "";
			m_StrPacker.GetString(0, szName, 256);
			CContactPerson* pContact = CContactPerson::CreateNew(m_pInfo->idTarget, szName, 1);
			if (!pContact)
				break;
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(127347), pContact->GetName());
			g_objGameMsg.AddMsg(szMsg);
			g_objHero.AddContact(pContact);
		}
		break;
	case 6:
		g_objHero.DelContact(m_pInfo->idTarget, false);
		break;
	default:
		break;
	}
}
