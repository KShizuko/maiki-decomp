#include "MsgTeam.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "MsgItem.h"
#include "Item.h"

CMsgTeam::CMsgTeam()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
}

CMsgTeam::~CMsgTeam()
{

}

BOOL CMsgTeam::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;
	if((unsigned short)dwMsgSize != GetSize(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_TEAM != GetType(pbufMsg, dwMsgSize))
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

BOOL CMsgTeam::Create(OBJID idPlayer, int nAction)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_TEAM;

	m_pInfo->idPlayer = idPlayer;
	m_pInfo->unAction = nAction;
	return true;
}

static void ClearHeroRadarMark()
{
	int nAmount = (int)g_objHero.m_setRadarMark.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(g_objHero.m_setRadarMark[i])
			delete g_objHero.m_setRadarMark[i];
		g_objHero.m_setRadarMark[i] = NULL;
	}
	g_objHero.m_setRadarMark.clear();
}
static void ShowTeamAccess(OBJID idFormat, OBJID idArg, int nData)
{
	const char* pszArg = GameDataSetQuery()->GetStr(idArg);
	g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idFormat), pszArg);
	::PostCmd(CMD_NORMAL + 179, nData);
}
void CMsgTeam::Process(void* pInfo)
{
		switch(m_pInfo->unAction)
		{
		case _MSGTEAM_APPLYJOIN:
			{
				if(g_objHero.SetTeamLastApply(m_pInfo->idPlayer))
				{
					if(g_objHero.m_bAutoJoin)
					{
						g_objHero.TeamAgreeApply();
						return;
					}
					::PostCmd(CMD_TEAMAPPLY);
				}
			}
			break;
		case _MSGTEAM_LEAVE:
		case _MSGTEAM_LEAVE23:
			{
				if(g_objHero.GetID() == m_pInfo->idPlayer)
				{
					g_objHero.ClearTeamMember();
					g_objHero.m_dwData1D70 = 0;
					ClearHeroRadarMark();
					OBJID idLeaveTeam = 100107;
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idLeaveTeam));
					::PostCmd(CMD_NORMAL + 801);
					return;
				}
				char szName[_MAX_NAMESIZE] = "";
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(m_pInfo->idPlayer);
				if(pInfo)
				{
					strcpy(szName, pInfo->szName);
					char szMsg[256];
					OBJID idLeaveTeam = 100108;
					sprintf(szMsg, GameDataSetQuery()->GetStr(idLeaveTeam), pInfo->szName);
					g_objGameMsg.AddMsg(szMsg);
					g_objHero.DelTeamMember(m_pInfo->idPlayer);
				}
				::PostCmd(CMD_FLASHTEAM);
				if(m_pInfo->unAction == _MSGTEAM_LEAVE23)
				{
					TeamMemberInfo* pLeader = g_objHero.GetTeamMemberInfo(0);
					if(pLeader)
					{
						char szMsg[256];
						if(pLeader->id == g_objHero.GetID())
							sprintf(szMsg, GameDataSetQuery()->GetStr(0xEF0C), szName);
						else
							sprintf(szMsg, GameDataSetQuery()->GetStr(0xEF0D), szName, pLeader->szName);
						g_objGameMsg.AddMsg(szMsg);
					}
					g_objHero.ClearTeamData();
					::PostCmd(CMD_NORMAL + 175, 0x1E);
				}
				::PostCmd(CMD_NORMAL + 179, 0x1E);
			}
			break;
		case _MSGTEAM_DISMISS:
			{
				g_objHero.ClearTeamMember();
				ClearHeroRadarMark();
				const OBJID idDismiss = 100109;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idDismiss));
				::PostCmd(CMD_NORMAL + 300);
			}
			break;
		case _MSGTEAM_KICKOUT:
			{
				if(g_objHero.GetID() == m_pInfo->idPlayer)
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(0xEF0E));
					g_objHero.ClearTeamMember();
					::PostCmd(CMD_NORMAL + 179, 0x1E);
					return;
				}
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfoByID(m_pInfo->idPlayer);
				if(pInfo)
				{
					char szMsg[256];
					sprintf(szMsg, GameDataSetQuery()->GetStr(0xEF0F), pInfo->szName);
					g_objGameMsg.AddMsg(szMsg);
				}
				g_objHero.DelTeamMember(m_pInfo->idPlayer);
				::PostCmd(CMD_FLASHTEAM);
				::PostCmd(CMD_NORMAL + 179, 0x1E);
			}
			break;
		case _MSGTEAM_CLOSETEAM:
			{
				g_objHero.CloseTeam();
				const OBJID idClose = 100112;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idClose));
				::PostCmd(CMD_NORMAL + 179, 0x28);
			}
			break;
		case _MSGTEAM_OPENTEAM:
			{
				g_objHero.OpenTeam();
				const OBJID idOpen = 100113;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idOpen));
				::PostCmd(CMD_NORMAL + 179, 0x29);
			}
			break;
		case _MSGTEAM_CLOSEMONEYACCESS:	ShowTeamAccess(0xEF13, 0xEF11, 0x32);	break;
		case _MSGTEAM_OPENMONEYACCESS:	ShowTeamAccess(0xEF13, 0xEF12, 0x33);	break;
		case _MSGTEAM_CLOSEITEMACCESS:	ShowTeamAccess(0xEF14, 0xEF11, 0x3C);	break;
		case _MSGTEAM_OPENITEMACCESS:	ShowTeamAccess(0xEF14, 0xEF12, 0x3D);	break;
		case _MSGTEAM_CLOSEGEMACCESS:	ShowTeamAccess(0xEF15, 0xEF11, 0x46);	break;
		case _MSGTEAM_OPENGEMACCESS:	ShowTeamAccess(0xEF15, 0xEF12, 0x47);	break;
		case _MSGTEAM_CLOSEACCESS17:	ShowTeamAccess(0xEF16, 0xEF11, 0x50);	break;
		case _MSGTEAM_OPENACCESS18:		ShowTeamAccess(0xEF16, 0xEF12, 0x51);	break;
		case _MSGTEAM_CLOSEACCESS19:	ShowTeamAccess(0xEF17, 0xEF11, 0x5A);	break;
		case _MSGTEAM_OPENACCESS20:		ShowTeamAccess(0xEF17, 0xEF12, 0x5B);	break;
		case _MSGTEAM_AUTOJOINOFF:		ShowTeamAccess(0xEF10, 0xEF11, 0x0A);	break;
		case _MSGTEAM_AUTOJOINON:		ShowTeamAccess(0xEF10, 0xEF12, 0x0B);	break;
		case _MSGTEAM_SWAPLEADER22:
			{
				g_objHero.ClearTeamData();
				g_objHero.TeamSwapLeader(m_pInfo->idPlayer);
				::PostCmd(CMD_FLASHTEAM);
				::PostCmd(CMD_NORMAL + 179, 0x1E);
			}
			break;
		case _MSGTEAM_SETEXP30:
			g_objHero.m_objTeam.SetExp(((__int64)m_pInfo->dwData0C << 32) | m_pInfo->idPlayer, 0);
			break;
		case _MSGTEAM_MEMBEREXP31:
			{
				if(!m_pInfo)
					break;
				if(g_objHero.m_objTeam.GetExp() == 0)
					break;
				g_objHero.m_objTeam.SetExp(-1, 1);
				const DWORD* pPair = (const DWORD*)&m_pInfo->idPlayer;
				for(int i = 0; i < m_pInfo->usAmount; i++)
					g_objHero.m_objTeam.SetMemberExp(pPair[i*3], ((__int64)pPair[i*3+2] << 32) | pPair[i*3+1]);
				if(g_objHero.GetTeamMemberAmount() == 0 || (DWORD)g_objHero.GetLev() < 70 || g_objHero.IsDead())
					break;
				for(int j = 0; j < g_objHero.GetItemAmount(); j++)
				{
					CItem* pItem = g_objHero.GetItemByIndex(j);
					if(pItem && pItem->GetTypeID() == 0xC5C1B)
					{
						CMsgItem msg;
						if(msg.Create(g_objHero.GetID(), ITEMACT_DATA1268))
							msg.Send();
						return;
					}
				}
			}
			break;
		case _MSGTEAM_ACTION32:
			if(g_objHero.GetID() == m_pInfo->idPlayer && g_objHero.TestStatus(USERSTATUS_XPFULL))
				::PostCmd(CMD_NORMAL + 192, 3);
			break;
		case _MSGTEAM_ACTION33:
			if(g_objHero.GetID() == m_pInfo->idPlayer && g_objHero.TestStatus(USERSTATUS_XPFULL))
				::PostCmd(CMD_NORMAL + 192, 4);
			break;
		}
}
