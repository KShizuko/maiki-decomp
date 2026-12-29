#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "CorpsWar.h"
#include "3DRoleDataEx.h"

CMsgEffect::CMsgEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgEffect::~CMsgEffect()
{

}

BOOL CMsgEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!pbufMsg)
		return false;
	if ((unsigned short)dwMsgSize != CNetMsg::GetSize(pbufMsg, dwMsgSize))
		return false;
	if (_MSG_EFFECT != CNetMsg::GetType(pbufMsg, dwMsgSize))
		return false;
	memcpy(m_bufMsg, pbufMsg, dwMsgSize);

	return true;
}

void CMsgEffect::Process(void* pInfo)
{
	CPlayer* pRole = NULL;
	if (m_pInfo->usType == 8 || m_pInfo->usType == 9 || m_pInfo->usType == 10 || m_pInfo->usType == 11)
		pRole	=&g_objHero;
	else
		pRole	=g_objPlayerSet.GetPlayer(m_pInfo->idRole, true);
	if (pRole)
	{
		const char* pszEffect = RoleDataQueryEx()->GetMsgEffect(m_pInfo->usType);
		if (pszEffect)
		{
			if (m_pInfo->usType == 8 || m_pInfo->usType == 9 || m_pInfo->usType == 10 || m_pInfo->usType == 11)
			{
				if (pRole->m_objEffect.TestEffect(pszEffect))
					pRole->m_objEffect.DeleteByName(pszEffect);
			}
			pRole->m_objEffect.Add(pszEffect, 0, 0, pRole->GetLook(), 0);
		}
	}

	if (m_pInfo->usText > 0)
	{
		int nAmount = m_StrPacker.GetStrAmount();
		if (nAmount > 0)
		{
			const char* pszText = RoleDataQueryEx()->GetMsgEffectText(m_pInfo->usType, m_pInfo->usText - 1);
			if (!pszText)
				return;

			char szMsg[1024] = "";
			char szStr[6][256];
			memset(szStr, 0, sizeof(szStr));
			for (int i = 0; i < nAmount; i++)
			{
				if (i >= 6)
					break;
				m_StrPacker.GetString(i, szStr[i], 255);
			}

			switch (nAmount)
			{
			case 1:
				sprintf(szMsg, pszText, szStr[0]);
				break;
			case 2:
				sprintf(szMsg, pszText, szStr[0], szStr[1]);
				break;
			case 3:
				sprintf(szMsg, pszText, szStr[0], szStr[1], szStr[2]);
				break;
			case 4:
				sprintf(szMsg, pszText, szStr[0], szStr[1], szStr[2], szStr[3]);
				break;
			case 5:
				sprintf(szMsg, pszText, szStr[0], szStr[1], szStr[2], szStr[3], szStr[4]);
				break;
			case 6:
				sprintf(szMsg, pszText, szStr[0], szStr[1], szStr[2], szStr[3], szStr[4], szStr[5]);
				break;
			default:
				strcpy(szMsg, pszText);
				break;
			}

			if (m_pInfo->usType == 0x12 && nAmount == 2)
			{
				char szTip[256] = "";
				sprintf(szTip, GameDataSetQuery()->GetStr(161047), szStr[0], szStr[1]);
				CorpsWarQuery()->AddTip(std::string(szTip));
				g_objGameMsg.AddMsg(szMsg, _TXTATR_NORMAL, 0xFF0000FF, 0x10, false, true);
				::PostCmd(CMD_NORMAL + 873, 1);
			}
			else if (m_pInfo->usType == 0x13 && nAmount == 3)
			{
				char szTip[256] = "";
				sprintf(szTip, GameDataSetQuery()->GetStr(161048), szStr[0], szStr[1], szStr[2]);
				CorpsWarQuery()->AddTip(std::string(szTip));
				g_objGameMsg.AddMsg(szMsg, _TXTATR_NORMAL, 0xFF0000FF, 0x10, false, true);
				::PostCmd(CMD_NORMAL + 873, 1);
			}
			else
				g_objGameMsg.AddMsg(szMsg, _TXTATR_SYSTEM, _COLOR_SYSTEM_MESSAGE, _TXT_NORMAL, false, false);
		}
		else
		{
			const char* pszText = RoleDataQueryEx()->GetMsgEffectText(m_pInfo->usType, m_pInfo->usText - 1);
			if (pszText && strlen(pszText) > 0)
				g_objGameMsg.AddMsg(pszText, _TXTATR_SYSTEM, _COLOR_SYSTEM_MESSAGE, _TXT_NORMAL, false, false);
		}
	}
}
