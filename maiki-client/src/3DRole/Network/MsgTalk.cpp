#include "AllMsg.h"
#include "GamePlayerSet.h"
#include "Register.h"
#include "Entrance.h"
#include "Shop.h"
#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "SysTip.h"
#include <shellapi.h>
#include "FeatureHub.h"
#include "TalkLinkCheck.h"
#include "../Chat/IChatInfoManager.h"

extern UINT g_uStatus;

typedef struct {
	OBJID	idHero;
	DWORD	dwWordsColor;
	USHORT	unTxtAttribute;
	USHORT	unTxtStyle;
	DWORD	dwTime;
	DWORD	dwData10;
	DWORD	dwData14;
	DWORD	dwData;
	DWORD	dwSend;
	char	szSender[_MAX_NAMESIZE];
	char	szReceiver[_MAX_NAMESIZE];
	char	szEmotion[_MAX_NAMESIZE];
	char	szWords[_MAX_WORDSSIZE];
} TESTERMATE_INFO;

CMsgTalk::CMsgTalk()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgTalk::~CMsgTalk()
{

}

BOOL CMsgTalk::Create(char* pszSpeaker, char* pszHearer, char* pszWords, char* pszEmotion, DWORD dwColor, unsigned short unAttribute, unsigned short unStyle, DWORD dwData10)
{
	if(!pszSpeaker || strlen(pszSpeaker) > _MAX_NAMESIZE)
		return false;
	if(!pszHearer || strlen(pszHearer) > _MAX_NAMESIZE)
		return false;
	if(!pszWords || strlen(pszWords) > _MAX_WORDSSIZE)
		return false;
	if(pszEmotion && strlen(pszEmotion) > _MAX_NAMESIZE)
		return false;
	if(strchr(pszWords, '\n') && unStyle >= 2000 && unStyle <= 2017)
		return false;
	this->Init();

	m_pInfo->dwWordsColor	=dwColor;
	m_pInfo->unTxtAttribute	=unAttribute;
	m_pInfo->unTxtStyle		=unStyle;
	m_pInfo->dwTime			=::SysTimeGet();
	m_pInfo->dwData10		=dwData10;
	BOOL bSucMake	=true;
	bSucMake	&=m_StrPacker.AddString(pszSpeaker);
	bSucMake	&=m_StrPacker.AddString(pszHearer);
	bSucMake	&=m_StrPacker.AddString(pszEmotion);
	bSucMake	&=m_StrPacker.AddString(pszWords);

	m_pInfo->unMsgType	=_MSG_TALK;
	m_pInfo->unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	if(g_objHero.m_dwData63A4)
	{
		HWND hWnd = ::FindWindowA("#32770", "TesterMate");
		if(hWnd)
		{
			TESTERMATE_INFO info;
			info.dwWordsColor	=m_pInfo->dwWordsColor;
			info.unTxtAttribute	=m_pInfo->unTxtAttribute;
			info.unTxtStyle		=m_pInfo->unTxtStyle;
			info.dwTime			=m_pInfo->dwTime;
			info.dwData10		=m_pInfo->dwData10;
			info.dwData14		=m_pInfo->dwData14;
			info.idHero			=g_objHero.GetID();
			info.dwData			=g_objHero.m_dwData63A8;
			info.dwSend			=1;
			strncpy(info.szSender, pszSpeaker, 15);
			strncpy(info.szReceiver, pszHearer, 15);
			strncpy(info.szEmotion, pszEmotion, 15);
			strncpy(info.szWords, pszWords, 255);
			COPYDATASTRUCT cds;
			cds.dwData	=2001;
			cds.cbData	=sizeof(info);
			cds.lpData	=&info;
			::SendMessageA(hWnd, WM_COPYDATA, 0, (LPARAM)&cds);
		}
	}

	return bSucMake;
}

BOOL CMsgTalk::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;
	if((unsigned short)dwMsgSize != GetSize(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_TALK != GetType(pbufMsg, dwMsgSize))
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgTalk::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process MsgTalk, Sender:%s, Receiver:%s, Words:%s",
						szSender,
						szReceiver,
						szWords);
#endif
	char szSender[_MAX_NAMESIZE];
	char szReceiver[_MAX_NAMESIZE];
	char szEmotion[_MAX_NAMESIZE];
	char szWords[0x200];
	m_StrPacker.GetString(0, szSender, sizeof(szSender));
	m_StrPacker.GetString(1, szReceiver, sizeof(szReceiver));
	m_StrPacker.GetString(2, szEmotion, sizeof(szEmotion));
	m_StrPacker.GetString(3, szWords, sizeof(szWords));

	if(m_pInfo->unTxtAttribute != _TXTATR_GM && m_pInfo->unTxtAttribute != _TXTATR_SYSTEM)
		FeatureHubQuery()->MaskMutedWord(szWords);

	if(m_pInfo->unTxtAttribute == _TXTATR_NORMAL+17)
	{
		g_objHero.GetName();
		const char* pszWords = FeatureHubQuery()->FormatLink(szWords);
		if(pszWords)
		{
			szWords[0] = '\0';
			strcpy(szWords, pszWords);
		}
	}

	if(m_pInfo->unTxtAttribute == _TXTATR_TRACE)
	{
		if(_stricmp(szWords, "ip") == 0)
		{
			FeatureHubQuery()->SetIpInfo(0, 0, m_pInfo->dwWordsColor);
			FeatureHubQuery()->QueryIpInfo();
			::PostCmd(CMD_NORMAL + 649, 0);
			g_uStatus	=_STATUS_NONE + 13;
		}
		else if(_stricmp(szWords, "chgpwd") == 0)
		{
			::PostCmd(CMD_NORMAL + 648, 0);
			g_uStatus	=_STATUS_NONE + 13;
		}
		else if(_stricmp(szWords, "freeze") == 0)
		{
			::PostCmd(CMD_NORMAL + 647, 0);
			g_uStatus	=_STATUS_NONE + 13;
		}
		return;
	}
	else if(m_pInfo->unTxtAttribute == _TXTATR_NORMAL)
		m_pInfo->unTxtAttribute = _TXTATR_TALK;

	::CheckTalkLink(szWords);

	if(g_objHero.m_dwData63A4)
	{
		HWND hWnd = ::FindWindowA("#32770", "TesterMate");
		if(hWnd)
		{
			TESTERMATE_INFO info;
			info.dwWordsColor	=m_pInfo->dwWordsColor;
			info.unTxtAttribute	=m_pInfo->unTxtAttribute;
			info.unTxtStyle		=m_pInfo->unTxtStyle;
			info.dwTime			=m_pInfo->dwTime;
			info.dwData10		=m_pInfo->dwData10;
			info.dwData14		=m_pInfo->dwData14;
			info.idHero			=g_objHero.GetID();
			info.dwData			=g_objHero.m_dwData63A8;
			info.dwSend			=0;
			strncpy(info.szSender, szSender, 15);
			strncpy(info.szReceiver, szReceiver, 15);
			strncpy(info.szEmotion, szEmotion, 15);
			strncpy(info.szWords, szWords, 255);
			COPYDATASTRUCT cds;
			cds.dwData	=2001;
			cds.cbData	=sizeof(info);
			cds.lpData	=&info;
			::SendMessageA(hWnd, WM_COPYDATA, 0, (LPARAM)&cds);
		}
	}

	switch(m_pInfo->unTxtAttribute)
	{
	case _TXTATR_REGISTER:
		g_objRegister.AddMsg(szWords);
		break;
	case _TXTATR_ENTRANCE:
		g_objEntrance.AddMsg(szWords);
		break;
	case _TXTATR_SHOP:
		break;
	case _TXTATR_WEBPAGE:
		::ShellExecuteA(NULL, NULL, szWords, NULL, NULL, SW_SHOW);
		break;
	case _TXTATR_MESSAGEBOX:
		::PostCmd(CMD_NORMAL + 86);
		g_objHero.SetActionMessage(szWords);
		break;
	case _TXTATR_NORMAL+501:
		::PostCmd(CMD_NORMAL + 86, 1);
		g_objHero.SetActionMessage(szWords);
		break;
	case _TXTATR_REJECT:
		{
			if(strcmp(szWords, "a") == 0)
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100162));
			if(strcmp(szWords, "b") == 0)
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100161));
			if(strcmp(szWords, "c") == 0)
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100160));
			if (strcmp (szWords, "d") == 0)
				g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(100176));
			if (strcmp (szWords, "e") == 0)
				g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(100177));
		}
		break;
	case _TXTATR_NORMAL+18:
		{
			int nIndex = atoi(szEmotion);
			g_objHero.SetString53DC(nIndex - 1, szSender);
			g_objHero.SetString540C(nIndex - 1, szWords);
			::PostCmd(CMD_NORMAL + 249, nIndex);
			::PostCmd(CMD_NORMAL + 800, nIndex);
		}
		break;
	case _TXTATR_NORMAL+20:
		{
			CSysTip* pTip = g_objHero.QuerySysTip();
			if(pTip)
			{
				char szTip[127] = "";
				strncpy(szTip, szWords, sizeof(szTip) - 1);
				szTip[strlen(szTip)] = '\0';
				std::string str = szTip;
				pTip->SetText(str);
			}
		}
		break;
	case _TXTATR_NORMAL+21:
		{
			const char* pszMsg = g_objGameMsg.MakeSystemLine(szWords);
			if(pszMsg)
				g_objGameMsg.AddMsg(pszMsg, _TXTATR_SYSTEM, 0xFF0000, 0, 0, false);
		}
		break;
	case _TXTATR_NORMAL+22:
		g_objGameMsg.AddMsg(szWords, _TXTATR_NORMAL, 0xFF0000FF, 0x10, false, true);
		break;
	case _TXTATR_GHOST:
		if(g_objHero.TestStatus(USERSTATUS_GHOST) ||
			g_objHero.GetProfession()/10 == 13 ||
			g_objHero.IsTeamMember(szSender))
		{
			if(!g_objGameMsg.IsBlackName(szSender)
			&& !g_objGameMsg.IsBlackName(szReceiver)
			&& g_objGameMsg.GetChannelStatus(m_pInfo->unTxtAttribute))
			{
				BOOL bAdd = true;
				if(m_pInfo->unTxtAttribute == _TXTATR_PRIVATE && !g_objGameMsg.TestPriveteChannel(szSender))
					bAdd = false;
				if(bAdd)
				{
					g_objGameMsg.AddMsg(szSender,
						szReceiver,
						szEmotion,
						szWords,
						m_pInfo->dwWordsColor,
						m_pInfo->unTxtStyle,
						m_pInfo->unTxtAttribute,
						m_pInfo->dwTime);
					{
						CPlayer* pPlayer	=g_objPlayerSet.GetPlayer( szSender );
						if (pPlayer)
						{
							pPlayer->Say(szWords);
						}
					}
				}
			}
		}
		break;
	case _TXTATR_SYNANNOUNCEG:
	case _TXTATR_SYNANNOUNCEL:
		g_objHero.SetSyndicateAnnounce(szWords);
		break;
	case _TXTATR_LEAVEWORD:
		{
			CMsgAction msg;
			if(msg.Create(g_objHero.GetID(), 0, 0, 0, actionQueryLeaveWord))
				msg.Send();
			g_objGameMsg.AddMsg(szSender,
				szReceiver,
				szEmotion,
				szWords,
				m_pInfo->dwWordsColor,
				m_pInfo->unTxtStyle,
				m_pInfo->unTxtAttribute,
				m_pInfo->dwTime);
			DWORD dwData = 0;
			CFriend* pFriend = g_objHero.GetFriendByName(szSender, 0);
			if(!pFriend)
				pFriend = g_objHero.GetFriendByName(szSender, 1);
			if(!pFriend)
				dwData = m_pInfo->dwData14;
			::PostCmd(CMD_NEW_LEAVE_WORD, dwData);
			if(pFriend)
				ChaterInfoMgrQuery()->AddChatMsg(szSender, szReceiver, "null", m_pInfo->dwData14, 0, E_CHATSTATE_NODLG);
		}
		break;
	case _TXTATR_NORMAL+116:
		if(m_pInfo->dwData14 == 2)
		{
			CMsgAction msg;
			if(msg.Create(g_objHero.GetID(), 0, 0, 0, (USHORT)0x2684))
				msg.Send();
			FEATUREHUB_ENTRY16C info;
			if(sscanf(szWords, "%d %u %u", &info.nData0, &info.uData4, &info.uData8) == 3)
			{
				FeatureHubQuery()->AddEntry16C(&info);
			}
		}
		else
		{
			int nData0 = 0;
			UINT uData4 = 0, uData8 = 0;
			if(sscanf(szWords, "%d %u %u", &nData0, &uData4, &uData8) == 3)
			{
				FeatureHubQuery()->SetData15C(0, nData0, uData4, uData8, 1);
			}
			::PostCmd(CMD_NORMAL + 905, 0);
		}
		break;
	case _TXTATR_NORMAL+130:
		g_objHero.SetData1560(szWords);
		break;
	case _TXT_SYNWAR_FIRST:
		{
			g_objHero.ClearSynWarReport();
			g_objHero.AddSynWarReport(szWords);
			::PostCmd(CMD_FLASH_SYN_WAR_REPORT);
		}
		break;
	case _TXT_SYNWAR_NEXT:
		{
			g_objHero.AddSynWarReport(szWords);
			::PostCmd(CMD_FLASH_SYN_WAR_REPORT);
		}
		break;
	case _TXTATR_CRYOUT:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(szSender);
			if(!pPlayer)
			{
				if(strcmp(g_objHero.GetName(), szSender) == 0)
					pPlayer = &g_objHero;
			}
			if(pPlayer)
				pPlayer->SetCryOut(szWords, -1);
		}
		break;
	case _TXTATR_MSG_TRADE:
	case _TXTATR_MSG_FRIEND:
	case _TXTATR_MSG_TEAM:
	case _TXTATR_MSG_SYN:
	case _TXTATR_MSG_OTHER:
		{
			g_objHero.m_objBulletin.SetNote(szWords);
		}
		break;
	default:
		{
			BOOL bLink = (strstr(szWords, "HYLINK") != NULL);
			if(m_pInfo->unTxtAttribute == _TXTATR_NORMAL+17 || m_pInfo->unTxtAttribute == _TXTATR_TALK)
			{
				if(strcmp(GameDataSetQuery()->GetVersionInfo(), "English") != 0)
				{
					const char* pszAddr[20] = { "ｃｏｍ", "ｃoｍ", "ｃｏm", "ｃom", "cｏｍ", "coｍ", "cｏm", "com",
						"ｎｅｔ", "ｎeｔ", "ｎｅt", "ｎet", "nｅｔ", "neｔ", "nｅt", "net", "ｃｎ", "ｃn", "ｃｎ", "cn" };
					char szLower[0x200];
					strcpy(szLower, szWords);
					_strlwr(szLower);
					const char* pszUpper[6] = { "Ｃ", "Ｏ", "Ｍ", "Ｎ", "Ｅ", "Ｔ" };
					const char* pszSmall[6] = { "ｃ", "ｏ", "ｍ", "ｎ", "ｅ", "ｔ" };
					for(int i = 0; i < 6; i++)
					{
						char* p = strstr(szLower, pszUpper[i]);
						while(p)
						{
							memcpy(p, pszSmall[i], strlen(pszSmall[i]));
							p = strstr(p + strlen(pszSmall[i]), pszUpper[i]);
						}
					}
					for(int j = 0; j < 20; j++)
					{
						if(strstr(szLower, pszAddr[j]))
						{
							::PostCmd(CMD_NORMAL + 227, 9998);
							return;
						}
					}
				}
			}
			if(m_pInfo->unTxtAttribute == _TXTATR_NORMAL+17)
				::PostCmd(CMD_NORMAL + 227, 9999);
			if(!g_objGameMsg.IsBlackName(szSender)
			&& !g_objGameMsg.IsBlackName(szReceiver)
			&& g_objGameMsg.GetChannelStatus(m_pInfo->unTxtAttribute))
			{
				BOOL bAdd = true;
				if(m_pInfo->unTxtAttribute == _TXTATR_PRIVATE && !g_objGameMsg.TestPriveteChannel(szSender))
					bAdd = false;
				if(!bAdd)
					break;
				BOOL bNotSystem = false;
				if(_strnicmp(szSender, "SYSTEM", strlen("SYSTEM")) != 0)
				{
					if(_strnicmp(szReceiver, g_objHero.GetName(), _MAX_NAMESIZE) == 0)
					{
						g_objHero.AddChatCur(szSender, false);
						std::string strFind = " ";
						std::string strWords = szWords;
						this->RemoveString(strWords, strFind, 1);
						strFind = ".";
						this->RemoveString(strWords, strFind, 1);
						strFind = "_";
						this->RemoveString(strWords, strFind, 1);
						strFind = "　";
						this->RemoveString(strWords, strFind, 2);
						for (int i = 0; i < RoleDataQuery()->GetKeywordAmount(); i++)
						{
							const KeywordInfo* pInfo = RoleDataQuery()->GetKeywordInfoByIndex(i);
							if (pInfo && strstr(strWords.c_str(), pInfo->strKey.c_str()))
							{
								strcat(szWords, "^");
								strcat(szWords, ">");
								strcat(szWords, pInfo->strValue.c_str());
								break;
							}
						}
					}
					bNotSystem = true;
				}
				char szText[1024] = "";
				strcpy(szText, szWords);
				if(m_pInfo->dwData10 != 0xFFFFFFFF)
				{
					::AppendTalkMark(szText, m_pInfo->dwData10);
				}
				if(bNotSystem && (m_pInfo->unTxtAttribute == _TXTATR_TEAM || m_pInfo->unTxtAttribute == _TXTATR_PRIVATE))
				{
					char szChat[1024 + 16];
					if(bLink)
						strcpy(szChat, GameDataSetQuery()->GetStr(143369));
					else
					{
						strcpy(szChat, szText);
						if(m_pInfo->dwData10 != 0xFFFFFFFF)
						{
							strcpy(szChat, szText + strlen(szText) - 3);
							strcat(szChat, szText);
						}
					}
					ChaterInfoMgrQuery()->AddChatMsg(szSender, szReceiver, szChat, m_pInfo->dwData14, m_pInfo->unTxtAttribute != _TXTATR_PRIVATE, 0);
					::PostCmd(CMD_NORMAL + 600, 0);
				}
				if((m_pInfo->unTxtAttribute == _TXTATR_SYNDICATE && _strnicmp(szSender, "SYSTEM", strlen("SYSTEM")) == 0)
				|| m_pInfo->unTxtAttribute == _TXTATR_GM
				|| m_pInfo->unTxtAttribute == _TXTATR_SYSTEM)
				{
					const char* pszKey[1] = { "/rank" };
					char szBuf[1024] = "";
					for(int i = 0; i < 1; i++)
					{
						memset(szBuf, 0, sizeof(szBuf));
						char* pszCur = szText;
						char* p = strstr(szText, pszKey[i]);
						while(p)
						{
							*p = '\0';
							strcat(szBuf, pszCur);
							if(i == 0)
							{
								pszCur = p + strlen(pszKey[i]);
								int nRank = atoi(pszCur);
								const char* pszRank = CPlayer::GetRankName((USHORT)nRank, g_objHero.GetDataEBC());
								if(!pszRank)
									pszRank = "(unknow)";
								strcat(szBuf, pszRank);
								while(*pszCur && *pszCur >= '0' && *pszCur <= '9')
									pszCur++;
								p = strstr(pszCur, pszKey[i]);
							}
						}
						if(pszCur)
							strcat(szBuf, pszCur);
						strcpy(szText, szBuf);
					}
				}
				g_objGameMsg.AddMsg(szSender,
					szReceiver,
					szEmotion,
					szText,
					m_pInfo->dwWordsColor,
					m_pInfo->unTxtStyle,
					m_pInfo->unTxtAttribute,
					m_pInfo->dwTime);
				{
					CPlayer* pPlayer	=g_objPlayerSet.GetPlayer( szSender );
					if (pPlayer && !bLink && m_pInfo->unTxtAttribute != _TXTATR_NORMAL+17)
					{
						pPlayer->Say(szWords);
					}
				}
			}
		}
		break;
	}
}

void CMsgTalk::RemoveString(std::string& str, std::string strFind, int nCount)
{
	std::string::size_type pos;
	while ((pos = str.find(strFind)) != std::string::npos)
	{
		for (int i = nCount; i > 0; i--)
			str.erase(pos, 1);
	}
}
