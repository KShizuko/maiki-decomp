#include "AllMsg.h"
#include "basefunc.h"
#include "hero.h"
#include "gameplayerset.h"
#include "Entrance.h"
#include "GameDataSet.h"
#include "FeatureHub.h"
#include "3DRoleData.h"
#include <new>
CNetwork	g_objNetwork;
CHAR		g_szServerName[256] = "";
BOOL CNetwork::ProcessNetMsg()
{
	extern UINT g_uStatus;

		if (!m_pSocket || !m_pSocket->Check())
		{
			if (g_uStatus == _STATUS_NONE + 15)
			{
				FeatureHubQuery()->SetData4B4(1);
				this->Destroy();
				return FALSE;
			}

			g_uStatus	=_STATUS_EXIT;

			g_objEntrance.ClearMsg();

			char szMsg[256] = "";
			const OBJID idReConnect = 100116;
			strcpy(szMsg, GameDataSetQuery()->GetStr(idReConnect));
			g_objEntrance.AddMsg(szMsg);

			this->Destroy();
			return FALSE;
		}

		while (true)
		{
			char buffer[1024];
			int nSize	=sizeof(buffer);
			char* pbufMsg	=buffer;

			if (!m_pSocket->ReceiveMsg(pbufMsg, nSize))
				break;

			while (true)
			{
				DWORD	dwCurMsgSize	=CNetMsg::GetSize(pbufMsg, nSize);
				if((int)dwCurMsgSize > nSize || dwCurMsgSize <=0)
					break;

				CNetMsg* pMsg	=CNetMsg::CreateMsg(pbufMsg, dwCurMsgSize);
				if(pMsg)
				{
					int nMsgType	=pMsg->GetType();

				#ifndef _NOTUSETRY
					try {
				#endif
						pMsg->Process(NULL);
				#ifndef _NOTUSETRY

					}
					catch(_EXCEPTION_POINTERS e)
					{
						::LogMsg("catch error in process msg:%u.", nMsgType);

						char szDumpMsg[4096] = "";
						sprintf(szDumpMsg, "msg:%u ", nMsgType);
						BYTE* pBuf = (BYTE*)pMsg->GetBuf();
						pBuf += 4;

						int nSize = __min(pMsg->GetSize()-4, 256);
						for (int i=0; i<nSize; i++)
						{
							char szValue[256] = "";
							itoa(pBuf[i], szValue, 16);

							strcat(szValue, " ");
							strcat(szDumpMsg, szValue);
						}

						::LogMsg(szDumpMsg);
						::DumpError(e.ExceptionRecord, e.ContextRecord, szDumpMsg);
					}
				#endif

					m_dwBytesReceived += dwCurMsgSize;
				}

				pbufMsg	+=dwCurMsgSize;
				nSize	-=dwCurMsgSize;
				if(nSize <= 0)
					break;
			}

			if (g_uStatus == _STATUS_WAITING)
				break;
		}

		m_pSocket->Flush();
	return TRUE;
}

CNetwork::CNetwork()
{
	m_bReady		= false;
	m_pSocket		= NULL;
}

BOOL CNetwork::Init(const char* pszServerIP, int nServerPort)
{
	if(!pszServerIP || nServerPort<0)
		return false;

	this->Destroy();

	m_dwBytesReceived	= 0;
	m_dwBytesSend		= 0;

	m_pSocket = new (std::nothrow) CLoginSocket;
	if (!m_pSocket)
		return false;

	if(m_pSocket->Create((char*)pszServerIP, nServerPort))
	{
		this->m_bReady	=true;
		return true;
	}
	else
	{
		this->m_bReady	=false;
		return false;
	}

	m_dwMsgCount	= 0;
}

void CNetwork::Destroy()
{
	if(m_bReady)
	{
		m_pSocket->Flush();
		m_pSocket->Destroy();
		m_bReady	=false;
	}

	if(m_pSocket)
		delete m_pSocket;
	m_pSocket = NULL;
}

BOOL CNetwork::SendMsg(char* pbufMsg, DWORD dwSize)
{
	if(!m_bReady)
		return false;

	m_pSocket->m_nSendCheck1	= dwSize*dwSize;
	m_pSocket->m_nSendCheck2	= (dwSize+2)*dwSize;
	m_pSocket->m_nSendCheck3	= (dwSize+3)*(dwSize+2) + dwSize*2;
	BOOL bSucSend;
		bSucSend	=m_pSocket->SendMsg(pbufMsg, dwSize);

	if (RoleDataQuery()->IsTqLocal())
	{
		unsigned short usType = CNetMsg::GetType(pbufMsg, dwSize);
		if (usType == _MSG_WALK || usType == _MSG_WALKEX)
			g_objHero.Talk("CHECK", "CNetwork::SendMsgBuffer WALK", NULL, 0xffffff, _TXTATR_NORMAL, 0);
	}

	m_dwBytesSend += dwSize;

	this->AddMsgCount();

	return bSucSend;
}

DWORD CNetwork::GetMsgCount(void)
{
	if (m_dwMsgCount == 0)
		return 0;

	return m_dwMsgCount^g_objHero.GetID();
}

void CNetwork::	AddMsgCount	(int nAddValue )
{
	DWORD dwCount = this->GetMsgCount()+nAddValue;
	m_dwMsgCount = dwCount^g_objHero.GetID();
}

CNetMsg::CNetMsg()
{
	Init();
}

CNetMsg::~CNetMsg()
{

}

void CNetMsg::Init()
{
	memset(m_bufMsg, 0L, sizeof(m_bufMsg));
	m_unMsgSize	=0;
	m_unMsgType	=_MSG_NONE;
}

BOOL CNetMsg::IsValid(void)
{
	if(_MSG_NONE == this->GetType())
		return false;

	return true;
}

BOOL CNetMsg::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	if((unsigned short)dwMsgSize != GetSize(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_NONE == GetType(pbufMsg, dwMsgSize))
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CNetMsg::Process(void *pInfo)
{
	char szMsg[1024];
	sprintf(szMsg, "Process Msg:%d, Size:%d", m_unMsgType, m_unMsgSize);
	::LogMsg(szMsg);
}

void CNetMsg::Send(void)
{
#ifdef _MYDEBUG
	::LogMsg("SendMsg:%d, size:%d", m_unMsgType, m_unMsgSize);

#endif
	if (RoleDataQuery()->IsTqLocal())
	{
		unsigned short usType = CNetMsg::GetType(m_bufMsg, m_unMsgSize);
		if (usType == _MSG_WALK || usType == _MSG_WALKEX)
			g_objHero.Talk("CHECK", "CNetwork::SendMsg WALK", NULL, 0xffffff, _TXTATR_NORMAL, 0);
	}

    g_objNetwork.SendMsg(m_bufMsg, m_unMsgSize);
}

unsigned short	CNetMsg::GetType(char* pbufMsg, DWORD dwMsgSize)
{
	assert(pbufMsg);
	assert((int)dwMsgSize <= CNetMsg::GetMaxSize());

	unsigned short* pUnShort	=(unsigned short* )pbufMsg;
	return pUnShort[1];
}

unsigned short	CNetMsg::GetSize(char* pbufMsg, DWORD dwMsgSize)
{
	assert(pbufMsg);
	assert((int)dwMsgSize <= CNetMsg::GetMaxSize());

	unsigned short* pUnShort	=(unsigned short* )pbufMsg;
	return pUnShort[0];
}

CNetMsg* CNetMsg::CreateMsg(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg || (int)dwMsgSize > GetMaxSize())
		return NULL;

	assert((int)dwMsgSize == CNetMsg::GetSize(pbufMsg, dwMsgSize));

	static CMsg1142	s_Msg1142;
	static CMsgLogin	s_MsgLogin;
	static CMsgTalk	s_MsgTalk;
	static CMsgAction	s_MsgAction;
	static CMsg1128	s_Msg1128;
	static CMsgPlayer	s_MsgPlayer;
	static CMsg1118	s_Msg1118;
	static CMsgTick	s_MsgTick;
	static CMsgUserInfo	s_MsgUserInfo;
	static CMsgFriend	s_MsgFriend;
	static CMsg1126	s_Msg1126;
	static CMsg1127	s_Msg1127;
	static CMsgItem	s_MsgItem;
	static CMsgItemInfo	s_MsgItemInfo;
	static CMsgInteract	s_MsgInteract;
	static CMsgName	s_MsgName;
	static CMsgUserAttrib	s_MsgUserAttrib;
	static CMsgWalk	s_MsgWalk;
	static CMsgMapItem	s_MsgMapItem;
	static CMsgTrade	s_MsgTrade;
	static CMsgNpc	s_MsgNpc;
	static CMsgNpcInfo	s_MsgNpcInfo;
	static CMsgPackage	s_MsgPackage;
	static CMsgWeaponSkill	s_MsgWeaponSkill;
	static CMsgAccount	s_MsgAccount;
	static CMsgConnect	s_MsgConnect;
	static CMsgTeam	s_MsgTeam;
	static CMsgTeamMember	s_MsgTeamMember;
	static CMsgFlushExp	s_MsgFlushExp;
	static CMsgTaskDialog	s_MsgTaskDialog;
	static CMsgMagicEffect	s_MsgMagicEffect;
	static CMsgMagicInfo	s_MsgMagicInfo;
	static CMsgSyndicate	s_MsgSyndicate;
	static CMsgSyndicateAttributeInfo	s_MsgSyndicateAttributeInfo;
	static CMsgWeather	s_MsgWeather;
	static CMsgFriendInfo	s_MsgFriendInfo;
	static CMsgGemEmbed	s_MsgGemEmbed;
	static CMsgTime	s_MsgTime;
	static CMsgItemInfoEx	s_MsgItemInfoEx;
	static CMsgNpcInfoEX	s_MsgNpcInfoEX;
	static CMsgMapInfo	s_MsgMapInfo;
	static CMsgMessageBoard	s_MsgMessageBoard;
	static CMsgSynMemberInfo	s_MsgSynMemberInfo;
	static CMsgDice	s_MsgDice;
	static CMsgSyndicateInfo	s_MsgSyndicateInfo;
	static CMsgMagicIntone	s_MsgMagicIntone;
	static CMsgPetInfo	s_MsgPetInfo;
	static CMsgDataArray	s_MsgDataArray;
	static CMsgWalkEx	s_MsgWalkEx;
	static CMsgEudemonAttrib	s_MsgEudemonAttrib;
	static CMsgPlayerTask	s_MsgPlayerTask;
	static CMsgSchoolMember	s_MsgSchoolMember;
	static CMsgTaskList	s_MsgTaskList;
	static CMsgAnnounceInfo	s_MsgAnnounceInfo;
	static CMsgAnnounceList	s_MsgAnnounceList;
	static CMsgAuction	s_MsgAuction;
	static CMsgItemAttrib	s_MsgItemAttrib;
	static CMsgLoginReply	s_MsgLoginReply;
	static CMsgLoginAccountEx	s_MsgLoginAccountEx;
	static CMsgEudemonInfo	s_MsgEudemonInfo;
	static CMsgEudPackage	s_MsgEudPackage;
	static CMsg2046	s_Msg2046;
	static CMsg1119	s_Msg1119;
	static CMsgTeamMemberInfo	s_MsgTeamMemberInfo;
	static CMsg1123	s_Msg1123;
	static CMsg1124	s_Msg1124;
	static CMsgMercenary	s_MsgMercenary;
	static CMsgTeamPos	s_MsgTeamPos;
	static CMsg2050	s_Msg2050;
	static CMsgPath	s_MsgPath;
	static CMsg1129	s_Msg1129;
	static CMsg1130	s_Msg1130;
	static CMsgCombat	s_MsgCombat;
	static CMsg1132	s_Msg1132;
	static CMsg2051	s_Msg2051;
	static CMsg2053	s_Msg2053;
	static CMsg2052	s_Msg2052;
	static CMsg2054	s_Msg2054;
	static CMsg1133	s_Msg1133;
	static CMsg1031	s_Msg1031;
	static CMsg1028	s_Msg1028;
	static CMsgEffect	s_MsgEffect;
	static CMsg1134	s_Msg1134;
	static CMsg2057	s_Msg2057;
	static CMsg1059	s_Msg1059;
	static CMsg2056	s_Msg2056;
	static CMsgQuiz	s_MsgQuiz;
	static CMsg1091	s_Msg1091;
	static CMsg2059	s_Msg2059;
	static CMsg2058	s_Msg2058;
	static CMsg2060	s_Msg2060;
	static CMsg2061	s_Msg2061;
	static CMsg1032	s_Msg1032;
	static CMsg2062	s_Msg2062;
	static CMsg1033	s_Msg1033;
	static CMsg1135	s_Msg1135;
	static CMsg1136	s_Msg1136;
	static CMsg1137	s_Msg1137;
	static CMsg1138	s_Msg1138;
	static CMsg1139	s_Msg1139;
	static CMsg1140	s_Msg1140;
	static CMsg2063	s_Msg2063;
	static CMsg1034	s_Msg1034;
	static CMsg1035	s_Msg1035;
	static CMsgContactPerson	s_MsgContactPerson;
	static CMsg1037	s_Msg1037;
	static CMsg1038	s_Msg1038;
	static CMsg1039	s_Msg1039;
	static CMsg1040	s_Msg1040;
	static CMsg1041	s_Msg1041;
	static CMsg1042	s_Msg1042;
	static CMsg1043	s_Msg1043;
	static CMsg2065	s_Msg2065;
	static CMsg1053	s_Msg1053;

	CNetMsg* pMsg	=NULL;
	switch(CNetMsg::GetType(pbufMsg,dwMsgSize))
	{
	case _MSG_LOGIN:
		pMsg	=&s_MsgLogin;
		break;
	case _MSG_TALK:
		pMsg	=&s_MsgTalk;
		break;
	case _MSG_ACTION:
		pMsg	=&s_MsgAction;
		break;
	case _MSG_PLAYER:
		pMsg	=&s_MsgPlayer;
		break;
	case _MSG_TICK:
		pMsg	=&s_MsgTick;
		break;
	case _MSG_USERINFO:
		pMsg	=&s_MsgUserInfo;
		break;
	case _MSG_FRIEND:
		pMsg	=&s_MsgFriend;
		break;
	case _MSG_ITEM:
		pMsg	=&s_MsgItem;
		break;
	case _MSG_ITEMINFO:
		pMsg	=&s_MsgItemInfo;
		break;
	case _MSG_INTERACT:
		pMsg	=&s_MsgInteract;
		break;
	case _MSG_NAME:
		pMsg	=&s_MsgName;
		break;
	case _MSG_USERATTRIB:
		pMsg	=&s_MsgUserAttrib;
		break;
	case _MSG_WALK:
		pMsg	=&s_MsgWalk;
		break;
	case _MSG_TYPE1128:
		pMsg	=&s_Msg1128;
		break;
	case _MSG_TYPE1119:
		pMsg	=&s_Msg1119;
		break;
	case _MSG_PATH:
		pMsg	=&s_MsgPath;
		break;
	case _MSG_COMBAT:
		pMsg	=&s_MsgCombat;
		break;
	case _MSG_AUCTION:
		pMsg	=&s_MsgAuction;
		break;
	case _MSG_TYPE1130:
		pMsg	=&s_Msg1130;
		break;
	case _MSG_TYPE1129:
		pMsg	=&s_Msg1129;
		break;
	case _MSG_TYPE1126:
		pMsg	=&s_Msg1126;
		break;
	case _MSG_TYPE1127:
		pMsg	=&s_Msg1127;
		break;
	case _MSG_MERCENARY:
		pMsg	=&s_MsgMercenary;
		break;
	case _MSG_ANNOUNCE_INFO:
		pMsg	=&s_MsgAnnounceInfo;
		break;
	case _MSG_PLAYERTASK:
		pMsg	=&s_MsgPlayerTask;
		break;
	case _MSG_MESSAGESCHOOLMEMBER:
		pMsg	=&s_MsgSchoolMember;
		break;
	case _MSG_TASK_LIST:
		pMsg	=&s_MsgTaskList;
		break;
	case _MSG_ANNOUNCE_LIST:
		pMsg	=&s_MsgAnnounceList;
		break;
	case _MSG_ITEMATTRIB:
		pMsg	=&s_MsgItemAttrib;
		break;
	case _MSG_TYPE2046:
		pMsg	=&s_Msg2046;
		break;
	case _MSG_LOGINACCOUNTEX:
		pMsg	=&s_MsgLoginAccountEx;
		break;
	case _MSG_EUDEMONATTRIB:
		pMsg	=&s_MsgEudemonAttrib;
		break;
	case _MSG_SYNINFO:
		pMsg	=&s_MsgSyndicateInfo;
		break;
	case _MSG_MAGICINTONE:
		pMsg	=&s_MsgMagicIntone;
		break;
	case _MSG_EUDEMONINFO:
		pMsg	=&s_MsgEudemonInfo;
		break;
	case _MSG_EUDPACKAGE:
		pMsg	=&s_MsgEudPackage;
		break;
	case _MSG_TYPE2050:
		pMsg	=&s_Msg2050;
		break;
	case _MSG_TYPE1132:
		pMsg	=&s_Msg1132;
		break;
	case _MSG_WALKEX:
		pMsg	=&s_MsgWalkEx;
		break;
	case _MSG_MAPITEM:
		pMsg	=&s_MsgMapItem;
		break;
	case _MSG_TRADE:
		pMsg	=&s_MsgTrade;
		break;
	case _MSG_NPC:
		pMsg	=&s_MsgNpc;
		break;
	case _MSG_NPCINFO:
		pMsg	=&s_MsgNpcInfo;
		break;
	case _MSG_PACKAGE:
		pMsg	=&s_MsgPackage;
		break;
	case _MSG_WEAPONSKILL:
		pMsg	=&s_MsgWeaponSkill;
		break;
	case _MSG_ACCOUNT:
		pMsg	=&s_MsgAccount;
		break;
	case _MSG_CONNECT:
		pMsg	=&s_MsgConnect;
		break;
	case _MSG_TEAM:
		pMsg	=&s_MsgTeam;
		break;
	case _MSG_TEAMMEMBER:
		pMsg	=&s_MsgTeamMember;
		break;
	case _MSG_TEAMMEMBERINFO:
		pMsg	=&s_MsgTeamMemberInfo;
		break;
	case _MSG_TYPE1124:
		pMsg	=&s_Msg1124;
		break;
	case _MSG_TEAMPOS:
		pMsg	=&s_MsgTeamPos;
		break;
	case _MSG_FLUSHEXP:
		pMsg	=&s_MsgFlushExp;
		break;
	case _MSG_TASKDIALOG:
		pMsg	=&s_MsgTaskDialog;
		break;
	case _MSG_MAGICEFFECT:
		pMsg	=&s_MsgMagicEffect;
		break;
	case _MSG_MAGICINFO:
		pMsg	=&s_MsgMagicInfo;
		break;
	case _MSG_SYNDICATE:
		pMsg	=&s_MsgSyndicate;
		break;
	case _MSG_SYNATTRINFO:
		pMsg	=&s_MsgSyndicateAttributeInfo;
		break;
	case _MSG_WEATHER:
		pMsg	=&s_MsgWeather;
		break;
	case _MSG_FRIENDINFO:
		pMsg	=&s_MsgFriendInfo;
		break;
	case _MSG_GEMEMBED:
		pMsg	=&s_MsgGemEmbed;
		break;
	case _MSG_TIME:
		pMsg	=&s_MsgTime;
		break;
	case _MSG_ITEMINFOEX:
		pMsg	=&s_MsgItemInfoEx;
		break;
	case _MSG_NPCINFOEX:
		pMsg	=&s_MsgNpcInfoEX;
		break;
	case _MSG_MAPINFO:
		pMsg	=&s_MsgMapInfo;
		break;
	case _MSG_MESSAGEBOARD:
		pMsg	=&s_MsgMessageBoard;
		break;
	case _MSG_SYNMEMBERINFO:
		pMsg	=&s_MsgSynMemberInfo;
		break;
	case _MSG_DICE:
		pMsg	=&s_MsgDice;
		break;
	case _MSG_PETINFO:
		pMsg	=&s_MsgPetInfo;
		break;
	case _MSG_DATAARRAY:
		pMsg	=&s_MsgDataArray;
		break;
	case _MSG_LOGINREPLY:
		pMsg	=&s_MsgLoginReply;
		break;
	case _MSG_TYPE1118:
		pMsg	=&s_Msg1118;
		break;
	case _MSG_TYPE1123:
		pMsg	=&s_Msg1123;
		break;
	case _MSG_TYPE2051:
		pMsg	=&s_Msg2051;
		break;
	case _MSG_TYPE2053:
		pMsg	=&s_Msg2053;
		break;
	case _MSG_TYPE2052:
		pMsg	=&s_Msg2052;
		break;
	case _MSG_TYPE2054:
		pMsg	=&s_Msg2054;
		break;
	case _MSG_TYPE1133:
		pMsg	=&s_Msg1133;
		break;
	case _MSG_TYPE1031:
		pMsg	=&s_Msg1031;
		break;
	case _MSG_TYPE1028:
		pMsg	=&s_Msg1028;
		break;
	case _MSG_EFFECT:
		pMsg	=&s_MsgEffect;
		break;
	case _MSG_TYPE1134:
		pMsg	=&s_Msg1134;
		break;
	case _MSG_TYPE2057:
		pMsg	=&s_Msg2057;
		break;
	case _MSG_TYPE2056:
		pMsg	=&s_Msg2056;
		break;
	case _MSG_QUIZGAME:
		pMsg	=&s_MsgQuiz;
		break;
	case _MSG_TYPE2058:
		pMsg	=&s_Msg2058;
		break;
	case _MSG_TYPE2059:
		pMsg	=&s_Msg2059;
		break;
	case _MSG_TYPE2060:
		pMsg	=&s_Msg2060;
		break;
	case _MSG_TYPE2061:
		pMsg	=&s_Msg2061;
		break;
	case _MSG_TYPE2062:
		pMsg	=&s_Msg2062;
		break;
	case _MSG_TYPE1033:
		pMsg	=&s_Msg1033;
		break;
	case _MSG_TYPE1135:
		pMsg	=&s_Msg1135;
		break;
	case _MSG_TYPE1136:
		pMsg	=&s_Msg1136;
		break;
	case _MSG_TYPE1137:
		pMsg	=&s_Msg1137;
		break;
	case _MSG_TYPE1138:
		pMsg	=&s_Msg1138;
		break;
	case _MSG_TYPE1139:
		pMsg	=&s_Msg1139;
		break;
	case _MSG_TYPE1140:
		pMsg	=&s_Msg1140;
		break;
	case _MSG_TYPE2063:
		pMsg	=&s_Msg2063;
		break;
	case _MSG_TYPE1034:
		pMsg	=&s_Msg1034;
		break;
	case _MSG_TYPE1035:
		pMsg	=&s_Msg1035;
		break;
	case _MSG_TYPE1036:
		pMsg	=&s_MsgContactPerson;
		break;
	case _MSG_TYPE1037:
		pMsg	=&s_Msg1037;
		break;
	case _MSG_TYPE1038:
		pMsg	=&s_Msg1038;
		break;
	case _MSG_TYPE1039:
		pMsg	=&s_Msg1039;
		break;
	case _MSG_TYPE1040:
		pMsg	=&s_Msg1040;
		break;
	case _MSG_TYPE1041:
		pMsg	=&s_Msg1041;
		break;
	case _MSG_TYPE1042:
		pMsg	=&s_Msg1042;
		break;
	case _MSG_TYPE1043:
		pMsg	=&s_Msg1043;
		break;
	case _MSG_TYPE1053:
		pMsg	=&s_Msg1053;
		break;
	case _MSG_TYPE1142:
		pMsg	=&s_Msg1142;
		break;
	case _MSG_TYPE2065:
		pMsg	=&s_Msg2065;
		break;
	case _MSG_TYPE1059:
		pMsg	=&s_Msg1059;
		break;
	case _MSG_TYPE1091:
		pMsg	=&s_Msg1091;
		break;
	case _MSG_TYPE1032:
		pMsg	=&s_Msg1032;
		break;
	default:
		{
			char szMsg[128] = "";
			sprintf(szMsg, "Find NoUse Msg %d", CNetMsg::GetType(pbufMsg, dwMsgSize));
			::LogMsg(szMsg);
		}
		return NULL;
	}

	if(!pMsg)
		return NULL;

	if(!pMsg->Create(pbufMsg, dwMsgSize))
		return NULL;

#ifdef _MYDEBUG
	::LogMsg("\n--Receive Msg:%u, Size:%u", pMsg->GetType(), pMsg->GetSize());
#endif
	return pMsg;
}
