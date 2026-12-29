#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "GameDataSet.h"

CMsgTeamMemberInfo::CMsgTeamMemberInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamMemberInfo::~CMsgTeamMemberInfo()
{

}

BOOL CMsgTeamMemberInfo::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!pMsgBuf)
		return false;
	if ((USHORT)dwSize != CNetMsg::GetSize(pMsgBuf, dwSize))
		return false;
	if (_MSG_TEAMMEMBERINFO != CNetMsg::GetType(pMsgBuf, dwSize))
		return false;
	memcpy(m_bufMsg, pMsgBuf, dwSize);
	return true;
}

void CMsgTeamMemberInfo::Process(void* pInfo)
{
	MYASSERT(m_pInfo);
	switch(m_pInfo->usAction)
	{
	case 0:
		{
			TeamMemberInfo* pLeader = g_objHero.GetTeamMemberInfo(0);
			if (pLeader && m_pInfo->idMember == pLeader->id)
				g_objHero.m_dwData1D70 = m_pInfo->dwData;
		}
		break;
	case 1:
		g_objHero.SetTeamDataE4(m_pInfo->dwData, (UCHAR)(m_pInfo->ucData + 1));
		::PostCmd(CMD_NORMAL + 179, 0x1E);
		break;
	case 2:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idMember, true);
			if (pPlayer)
				pPlayer->m_byB8C[2] = (char)m_pInfo->dwData;
		}
		break;
	case 3:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idMember, true);
			if (pPlayer)
				pPlayer->SetUcF7C((UCHAR)m_pInfo->dwData);
		}
		break;
	case 4:
		{
			BOOL bOn = false, bOff = false;
			char szOn[256], szOff[256];
			strcpy(szOn, GameDataSetQuery()->GetStr(61178));
			strcpy(szOff, GameDataSetQuery()->GetStr(61179));
			const struct { DWORD dwBit; int nOn, nOff; OBJID idStr; } setChoice[4] =
			{
				{1, 0x33, 0x32, 61162},
				{2, 0x51, 0x50, 10313},
				{4, 0x47, 0x46, 61164},
				{8, 0x5B, 0x5A, 61165},
			};
			for (int i = 0; i < 4; i++)
			{
				if (m_pInfo->dwData & setChoice[i].dwBit)
				{
					::PostCmd(CMD_NORMAL + 179, setChoice[i].nOn);
					bOn = true;
					strcat(szOn, " ");
					strcat(szOn, GameDataSetQuery()->GetStr(setChoice[i].idStr));
				}
				else
				{
					::PostCmd(CMD_NORMAL + 179, setChoice[i].nOff);
					bOff = true;
					strcat(szOff, " ");
					strcat(szOff, GameDataSetQuery()->GetStr(setChoice[i].idStr));
				}
			}
			if (m_pInfo->dwData & 0x10)
			{
				::PostCmd(CMD_NORMAL + 179, 0x3D);
				bOn = true;
				strcat(szOn, " ");
				strcat(szOn, GameDataSetQuery()->GetStr(61166));
				if (bOff)
					strcat(szOn, szOff);
				g_objGameMsg.AddMsg(szOn);
			}
			else
			{
				::PostCmd(CMD_NORMAL + 179, 0x3C);
				strcat(szOff, " ");
				strcat(szOff, GameDataSetQuery()->GetStr(61166));
				if (bOn)
				{
					strcat(szOn, szOff);
					g_objGameMsg.AddMsg(szOn);
				}
				else
					g_objGameMsg.AddMsg(szOff);
			}
		}
		break;
	case 6:
		{
			TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(m_pInfo->idMember);
			if (pInfo)
			{
				pInfo->usData32 = (USHORT)m_pInfo->dwData;
				::PostCmd(CMD_NORMAL + 179, 0x1E);
			}
		}
		break;
	default:
		break;
	}
}
