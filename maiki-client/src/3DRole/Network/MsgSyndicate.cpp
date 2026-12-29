#include "MsgSyndicate.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleDataEx.h"
#include "SynPrompt.h"
#include "SynTotem.h"

CMsgSyndicate::CMsgSyndicate()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
	m_sName.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgSyndicate::~CMsgSyndicate()
{

}

BOOL CMsgSyndicate::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNDICATE != this->GetType())
		return false;
	return true;
}
BOOL CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_SYNDICATE;

	m_pInfo->usAction = usAction;
	m_pInfo->idTarget = idTarget;
	return true;
}
BOOL CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget, OBJID idFealty)
{
	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_SYNDICATE;

	m_pInfo->usAction = usAction;
	m_pInfo->idTarget = idTarget;
	m_pInfo->idFealty = idFealty;
	return true;
}
BOOL CMsgSyndicate::Create(unsigned short usAction,  char* szName, OBJID idTarget)
{
	this->Init();

	m_sName.AddString(szName);
	m_pInfo->idTarget = idTarget;

	m_pInfo->usAction = usAction;

	m_pInfo->unMsgType = _MSG_SYNDICATE;
	m_pInfo->unMsgSize = sizeof(MSG_Info)-1+m_sName.GetSize();

	return true;
}
BOOL CMsgSyndicate::Create(unsigned short usAction, char* pMsgBuf)
{
	this->Init();
	m_sName.AddString(pMsgBuf);
	m_pInfo->usAction = usAction;

	m_pInfo->unMsgType = _MSG_SYNDICATE;
	m_pInfo->unMsgSize = sizeof(MSG_Info)-1+m_sName.GetSize();

	return true;
}
void CMsgSyndicate::Process(void* pInfo)
{
	switch(m_pInfo->usAction)
	{
	case APPLY_JOIN:
		{
			::PostCmd(CMD_NORMAL + 32);
			g_objHero.SetLastSyndicateApplyID(m_pInfo->idTarget);
		}
		break;
	case INVITE_JOIN:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idTarget);
			if(pPlayer)
			{
				::PostCmd(CMD_NORMAL + 33);
				g_objHero.SetLastSyndicateApplyID(m_pInfo->idTarget);
				g_objHero.SetLastSyndicateID(pPlayer->GetSydicateID());
			}
		}
		break;
	case CLEAR_ALLY:
		{
			if (m_pInfo->idTarget)
				g_objHero.DelSynRecord2640(m_pInfo->idTarget);
			::PostCmd(CMD_NORMAL + 808, 0);
		}
		break;
	case CLEAR_ANTAGONIZE:
		{
			if (m_pInfo->idTarget)
				g_objHero.DelSynRecord2650(m_pInfo->idTarget);
			::PostCmd(CMD_NORMAL + 809, 0);
		}
		break;
	case SET_SYN:
		{
			char szName[_MAX_NAMESIZE]="";
			char szLeaderName[_MAX_NAMESIZE]="";
			if (m_sName.GetStrAmount())
			{
				m_sName.GetString(0,szName,_MAX_NAMESIZE);
				m_sName.GetString(1,szLeaderName,_MAX_NAMESIZE);
			}
			if (m_pInfo->idFealty)
				g_objPlayerSet.AddSyndicate(m_pInfo->idTarget,m_pInfo->idFealty,szName,szLeaderName,SYNDICATE_SUB);
			else
				g_objPlayerSet.AddSyndicate(m_pInfo->idTarget,m_pInfo->idFealty,szName,szLeaderName,SYNDICATE_SELF);

			if (g_objHero.GetSydicateID() == ID_NONE)
				break;
			char* pszSyndicate = g_objHero.GetSyndicate();
			if (!pszSyndicate || strlen(pszSyndicate) == 0)
				break;
			g_objHero.QuerySynPrompt()->SendName0C(pszSyndicate);
		}
		break;
	case SET_WHITE_SYN:
		g_objPlayerSet.SetWhiteSynId(m_pInfo->idTarget);
		break;
	case SET_BLACK_SYN:
		g_objPlayerSet.SetBlackSynId(m_pInfo->idTarget);
		break;
	case DESTROY_SYN:
		g_objHero.DelSynRecord(m_pInfo->idTarget);
		g_objPlayerSet.DestroySyndicate(m_pInfo->idTarget);
		break;
	case SET_MANTLE:
		g_objPlayerSet.SetMantle(m_pInfo->idTarget, m_pInfo->dwData);
		break;
	case APPLY_ALLY:
		{
			g_objHero.SetLastSynAlly(m_pInfo->dwData);
			::PostCmd(CMD_NORMAL + 164);
		}
		break;
	case SYN_SET_PUBLISHTIME:
		{
			if (m_pInfo->idTarget == g_objHero.GetSydicateID())
			{
				g_objHero.SetSyndicateAnnounceTime(m_pInfo->idFealty);
				::PostCmd(CMD_NORMAL + 44);
			}
			else
			{
				g_objHero.SetData65C4(m_pInfo->idFealty);
				::PostCmd(CMD_NORMAL + 44, 1);
			}
		}
		break;
	case KICKOUT_MEMBER_INFO_QUERY :
		{
			if (m_sName.GetStrAmount()>0)
			{
				for(int i=0;i<m_sName.GetStrAmount();i++)
				{
					char szName[_MAX_NAMESIZE]="";
					m_sName.GetString(i,szName,_MAX_NAMESIZE);
					g_objHero.AddSynKickDoc(szName);
				}
			}
			::PostCmd(CMD_NORMAL + 150);
		}
		break;
	case SYN_ACTION_120:
		{
			char szName[_MAX_NAMESIZE] = {0};
			if (m_sName.GetStrAmount())
			{
				m_sName.GetString(0, szName, _MAX_NAMESIZE);
				g_objHero.SetData1844(szName);
			}
			g_objHero.SetData183C(m_pInfo->idTarget);
			g_objHero.SetData1840((USHORT)m_pInfo->idFealty);
			::PostCmd(CMD_NORMAL + 612, 0);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_121:
		{
			USHORT usRank = (USHORT)m_pInfo->idFealty;
			char* pszRank = CPlayer::GetRankName(usRank, g_objHero.GetDataEBC());
			if (m_pInfo->idTarget == g_objHero.GetID())
			{
				if (pszRank)
				{
					char szMsg[255] = {0};
					ISynTotem* pTotem = g_objHero.QuerySynTotem();
					IGameDataSet* pDataSet = GameDataSetQuery();
					int nPower = pTotem->GetTotemPower(usRank);
					sprintf(szMsg, pDataSet->GetStr(143173), pszRank, nPower);
					g_objGameMsg.AddMsg(szMsg);
				}
			}
			else
			{
				switch (usRank)
				{
				case 510:
				case 511:
				case 610:
				case 611:
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143172));
						char szName[_MAX_NAMESIZE] = {0};
						m_sName.GetString(0, szName, _MAX_NAMESIZE);
						g_objHero.SetDataED4(szName);
					}
					break;
				}
			}
			g_objHero.UpdateSynMemberRank(m_pInfo->idTarget, (USHORT)m_pInfo->idFealty);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_125:
		{
			if (m_pInfo->idFealty == g_objHero.GetID())
			{
				switch ((USHORT)g_objHero.GetSyndicateRank())
				{
				case 840:
				case 850:
				case 880:
				case 890:
				case 920:
				case 980:
				case 990:
					g_objHero.SetDataED4(NULL);
					break;
				}
			}
			g_objHero.UpdateSynMemberRank(m_pInfo->idTarget, 200);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case KICKOUT_MEMBER:
		{
			g_objHero.DelSynMember(m_pInfo->idTarget);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_137:
		{
			char szName[_MAX_NAMESIZE] = {0};
			if (m_sName.GetStrAmount()>0)
			{
				m_sName.GetString(0, szName, _MAX_NAMESIZE);
				g_objHero.SetData1844(szName);
			}
			g_objHero.SetData183C(m_pInfo->idTarget);
			g_objHero.SetData1840((USHORT)m_pInfo->idFealty);
			::PostCmd(CMD_NORMAL + 826, 0);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_138:
		{
			char szMsg[256] = {0};
			if (m_pInfo->idTarget == g_objHero.GetID())
			{
				char* pszRank = CPlayer::GetRankName(603, g_objHero.GetDataEBC());
				if (pszRank)
				{
					sprintf(szMsg, GameDataSetQuery()->GetStr(160557), pszRank);
					g_objGameMsg.AddMsg(szMsg);
					if (m_sName.GetStrAmount()>0)
					{
						char szNum[128] = {0};
						m_sName.GetString(0, szNum, sizeof(szNum));
						int nRank = atoi(szNum);
						g_objHero.UpdateSynMemberRank(m_pInfo->idFealty, (USHORT)nRank);
					}
				}
				g_objHero.SendName114();
				g_objHero.SendName115();
			}
			else if (m_sName.GetStrAmount()>0)
			{
				char szNum[128] = {0};
				m_sName.GetString(0, szNum, sizeof(szNum));
				int nRank = atoi(szNum);
				char* pszRank = CPlayer::GetRankName((USHORT)nRank, g_objHero.GetDataEBC());
				if (pszRank)
				{
					DWORD dwPower = RoleDataQueryEx()->GetTotemPower((USHORT)nRank);
					ISynTotem* pTotem = g_objHero.QuerySynTotem();
					IGameDataSet* pDataSet = GameDataSetQuery();
					int nData94 = pTotem->GetData94();
					sprintf(szMsg, pDataSet->GetStr(160558), pszRank, nData94 * (int)dwPower / 100);
					g_objGameMsg.AddMsg(szMsg);
					g_objHero.UpdateSynMemberRank(g_objHero.GetID(), (USHORT)nRank);
				}
			}
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_140:
		{
			g_objHero.UpdateSynMemberRank(m_pInfo->idTarget, 200);
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	case SYN_ACTION_141:
		{
			g_objHero.UpdateSynMemberRank(m_pInfo->idTarget, 200);
			g_objHero.SendName114();
			g_objHero.SendName115();
			::PostCmd(CMD_NORMAL + 613, 0);
		}
		break;
	}
}
