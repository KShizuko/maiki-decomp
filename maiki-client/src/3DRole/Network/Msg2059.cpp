#include "AllMsg.h"
#include "Hero.h"
#include "Friend.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include <stdio.h>
#include <string.h>

CMsg2059::CMsg2059()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2059::~CMsg2059()
{

}

BOOL CMsg2059::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2059 == this->GetType();
}

void CMsg2059::Create(USHORT usAction, OBJID idFriend)
{
	this->Init();
	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TYPE2059;
	m_pInfo->usAction	=usAction;
	m_pInfo->info.idFriend	=idFriend;
}

void CMsg2059::Process(void* pInfo)
{
	if (!m_pInfo)
		return;

	switch (m_pInfo->usAction)
	{
	case 1:
		{
			char szMsg[256] = "";
			MSG_Friend info = m_pInfo->info;
			sprintf(szMsg, GameDataSetQuery()->GetStr(129905), info.szName);
			g_objHero.SetIdFriendLastApply(info.idFriend, 1);
			g_objHero.SetFriendLastApplyInfo(szMsg, 1);
			g_objHero.SetNameFriendLastApply(info.szName, 1);
			::PostCmd(CMD_FRIEND_APPLY, 1);
		}
		break;
	case 2:
		{
			MSG_Friend info = m_pInfo->info;
			CFriend* pFriend = g_objHero.GetFriend(info.idFriend, 1);
			if (!pFriend)
			{
				pFriend = CFriend::CreateNew(info.idFriend, info.szName, 0, info.ucOnline);
			}
			else
			{
				if (info.ucOnline)
					pFriend->Online();
				else
					pFriend->Offline();
			}
			if (!pFriend)
				break;
			g_objHero.AddFriend(pFriend, 1);
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(100102), g_objHero.GetName(), pFriend->GetName());
			g_objHero.SetFriendLastAcceptInfo(szMsg, 1);
			::PostCmd(CMD_FRIEND_ACCEPT, 0);
		}
		break;
	case 4:
		{
			char szMsg[256] = "";
			CFriend* pFriend = g_objHero.GetFriend(m_pInfo->info.idFriend, 1);
			if (!m_pInfo->info.ucOnline)
			{
				int idStr = 129907;
				if (pFriend && pFriend->GetData08() > 0)
					idStr = 129918;
				sprintf(szMsg, GameDataSetQuery()->GetStr(idStr), m_pInfo->info.szName);
				g_objHero.SetActionMessage(szMsg);
				::PostCmd(CMD_NORMAL + 86, 0);
			}
			else
			{
				int idStr = 129906;
				if (pFriend && pFriend->GetData08() > 0)
					idStr = 129919;
				sprintf(szMsg, GameDataSetQuery()->GetStr(idStr), m_pInfo->info.szName);
				g_objGameMsg.AddMsg(szMsg);
			}
			g_objHero.DelFriend(m_pInfo->info.idFriend, 1);
			FeatureHubQuery()->RemoveEntry254(m_pInfo->info.idFriend);
		}
		break;
	case 5:
		{
			if (g_objHero.m_bData11C0)
				::PostCmd(CMD_NORMAL + 308, 0);
			MSG_Friend info = m_pInfo->info;
			CFriend* pFriend = g_objHero.GetFriend(info.idFriend, 1);
			if (!pFriend)
			{
				pFriend = CFriend::CreateNew(info.idFriend, info.szName, info.dwLookFace, info.ucOnline);
			}
			else
			{
				if (info.ucOnline)
					pFriend->Online();
				else
					pFriend->Offline();
			}
			if (!pFriend)
				break;
			pFriend->SetData08(info.dwData04);
			g_objHero.AddFriend(pFriend, 1);
		}
		break;
	case 7:
		{
			MSG_Friend info = m_pInfo->info;
			CFriend* pFriend = g_objHero.GetFriend(info.idFriend, 1);
			if (!pFriend)
				break;
			DWORD dwLookFace = info.dwLookFace;
			pFriend->Online();
			pFriend->SetLook(dwLookFace%1000);
			pFriend->SetRace((dwLookFace%1000+1)/2);
			pFriend->SetFace((dwLookFace/10000)%1000);
			::PostCmd(CMD_FLASHFRIENDLIST, 0);
			int nFriendData08 = pFriend->GetData08();
			OBJID idStr = 129912;
			if (nFriendData08 > 0)
				idStr = 129916;
			if (strcmp(pFriend->GetName(), g_objHero.GetMate()) != 0)
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idStr), pFriend->GetName());
		}
		break;
	case 8:
		{
			MSG_Friend info = m_pInfo->info;
			CFriend* pFriend = g_objHero.GetFriend(info.idFriend, 1);
			if (!pFriend)
				break;
			pFriend->Offline();
			::PostCmd(CMD_FLASHFRIENDLIST, 0);
			int nFriendData08 = pFriend->GetData08();
			OBJID idStr = 129913;
			if (nFriendData08 > 0)
				idStr = 129917;
			if (strcmp(pFriend->GetName(), g_objHero.GetMate()) != 0)
				g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idStr), pFriend->GetName());
		}
		break;
	case 9:
		g_objHero.DelFriend(m_pInfo->info.idFriend, 1);
		break;
	}
}
