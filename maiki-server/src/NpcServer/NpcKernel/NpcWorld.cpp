#include "windows.h"
#include "define.h"
#include "UserManager.h"
#include "NpcManager.h"
#include "MapManager.h"
#include "NpcWorld.h"
#include "AllMsg.h"
#include "Protocol.h"
#include "I_Shell.h"
#include "inifile.h"
#include "I_mydb.h"
#include "GameDatabase.h"
#include "BeautyManager.h"
#include "RoleInfoManager.h"

IKernel*	CreateNewKernel()
{
	return new CNpcWorld;
}

CNpcWorld*	CNpcWorld::m_pNpcWorld;
CBeautyManager*					g_pBeautyManager	= NULL;
ISingleObjSet2<CNpcType>*		g_pNpcTypeSet		= NULL;
ISingleObjSet2<CNpcGenerator>*	g_pNpcGenSet		= NULL;
CRoleInfoManager*				g_pRoleInfoManager	= NULL;

CNpcWorld::CNpcWorld() : m_nMonsterActiveLimit(0)
{
	m_pNpcManager		= NULL;
	m_pUserManager		= NULL;
	m_pMapManager		= NULL;
	m_pSynManager		= NULL;
	m_pGenManager		= NULL;

	m_pDatabase			= NULL;

	SetLoginState(STATE_NONE);
}

CNpcWorld::~CNpcWorld()
{
	if(m_pSynManager)
		SAFE_DELETE(m_pSynManager);
	if(m_pNpcManager)
		SAFE_DELETE(m_pNpcManager);
	if(m_pUserManager)
		SAFE_DELETE(m_pUserManager);
	if(m_pMapManager)
		SAFE_DELETE(m_pMapManager);
	if(m_pGenManager)
		SAFE_DELETE(m_pGenManager);

	SAFE_RELEASE(g_pBeautyManager);
	SAFE_RELEASE(g_pRoleInfoManager);

	SAFE_RELEASE(g_pNpcTypeSet);
	SAFE_RELEASE(g_pNpcGenSet);

	m_Global.Release();

	if(m_pDatabase)
		m_pDatabase->Release();
}

bool CNpcWorld::Create(IShell* pShell)
{
	CHECKF(pShell);
#ifdef	DUMP_DEBUG_MSG
	char	buf[256] = "syslog\dump ";
	::DateTime(buf + strlen(buf));
	strcpy(buf + 22, ".log");
	::DeleteFile(buf);
#endif

	m_pShell	= pShell;
	m_pNpcWorld	= this;
	m_timeoutLogin.Startup(RESEND_MSGLOGIN_SECS);
	m_tUpdateStateWin.Startup(UPDATESTATEWIN_SECS);

	PrintText("Open the database...");
	DB_INFO*	pInfo	= ::GetDbInfo();
	m_pDatabase		= ::CreateDatabase(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB, NULL);
	if(!m_pDatabase)
	{
		PrintText("ERROR: Can't open database!");
		return false;
	}

	CIniFile	ini(CONFIG_INI_FILENAME, "Database");
	ini.SetSection("System");
	m_nMonsterActiveLimit	= ini.GetInt("MONSTER_ACTIVE_LIMIT");
	if(m_nMonsterActiveLimit == 0)
		m_nMonsterActiveLimit	= 3333;

	IF_NOT(m_Global.Create())
		return false;

	PrintText("Create map set...");
	m_pMapManager	= new CMapManager;
	if(!m_pMapManager || !m_pMapManager->Create())
		return false;
	PrintText("Create player set...");
	m_pUserManager	= new CUserManager;
	if(!m_pUserManager || !m_pUserManager->Create())
		return false;
	PrintText("Create npc set...");
	m_pNpcManager	= new CNpcManager;
	if(!m_pNpcManager || !m_pNpcManager->Create())
		return false;
	PrintText("Create syn set...");
	m_pSynManager	= new CSynManager;
	if(!m_pSynManager || !m_pSynManager->Create())
		return false;

	m_pGenManager	= new CGenManager;
	IF_NOT(m_pGenManager && m_pGenManager->Create())
		return false;

	if(!m_pItemType->Create(m_pDatabase))
		return false;

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", _TBL_MONSTERTYPE);
	g_pNpcTypeSet	= CSingleObjSet2<CNpcType>::CreateNew(true);
	IF_NOT(g_pNpcTypeSet && g_pNpcTypeSet->Create(szSQL, m_pDatabase))
		return false;

	sprintf(szSQL, "SELECT * FROM %s", _TBL_GENERATOR);
	g_pNpcGenSet	= CSingleObjSet2<CNpcGenerator>::CreateNew(true);
	IF_NOT(g_pNpcGenSet && g_pNpcGenSet->Create(szSQL, m_pDatabase))
		return false;

	g_pBeautyManager	= new CBeautyManager;
	IF_NOT(g_pBeautyManager)
		return false;

	g_pRoleInfoManager	= new CRoleInfoManager;
	IF_NOT(g_pRoleInfoManager)
		return false;

	PrintText("<<<<<<<< Create NPC server kernel ok! >>>>>>>>");
	return true;
}

void CNpcWorld::ProcessMsg(OBJID idPacket, const char* pbufMsg, int nSize, OBJID idNpc)
{
	if(!pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return ;

#ifdef	PALED_DEBUG_X
		MSGBUF	szMsg;
		sprintf(szMsg, "VVV received message: %u, NpcID: %u", idPacket, idNpc);
		PrintText(szMsg);
#endif
	CNetMsg* pMsg	=CNetMsg::CreateMsg(idNpc, idPacket, pbufMsg, nSize);
	if(pMsg)
	{
		try {
			pMsg->Process(this);
		}
		catch(...)
		{
			LOGCATCH("CGameSocket::ProcessMsg()! MsgType:%d, NpcID:%u", idPacket, idNpc);
		}
		SAFE_DELETE(pMsg);
	}

	return;
}

void CNpcWorld::OnTimer(DWORD nCurr)
{
	if(!m_pShell->IsConnectOK())
		return ;

	if(m_nLoginState == STATE_NORMAL)
	{
		if(m_timeoutLogin.IsActive())
		{
			if(m_timeoutLogin.IsTimeOut(LOGIN_DELAY_SECS))
			{
				m_timeoutLogin.Clear();
				PrintText("Generator begin.");
			}
			return ;
		}

		m_pMapManager->OnTimer(nCurr);

		DEBUG_TRY
		m_pUserManager->OnTimer(nCurr);
		DEBUG_CATCH("UserManager::OnTimer")

		DEBUG_TRY
		m_pGenManager->OnTimer();
		DEBUG_CATCH("GenManager::OnTimer")

		m_pNpcManager->OnTimer(nCurr);

		if(m_tUpdateStateWin.ToNextTime())
		{
			int nAmount		= 0;
			int nGenAmount	= 0;
			int	nGenActive	= 0;
			for(int i = 0; i < g_pNpcGenSet->GetAmount(); i++)
			{
				CGenPtr pGen = g_pNpcGenSet->GetObjByIndex(i);
				if(pGen)
				{
					nAmount		+= pGen->GetAmount();
					nGenAmount	+= pGen->GetGenAmount();
					if(pGen->GetMaxNpc() > nGenAmount)
						nGenActive++;
				}
			}
			char	buf[STATESTR_SIZE];
			sprintf(buf, "player set in view range: %u\r\n"
							"npc set: %u(%u/%u)\r\n"
							"born from generator: %u\r\n"
							"born ok from generator: %u\r\n"
							"active generators: %u\r\n",
				UserManager()->QuerySet()->GetAmount(),
				NpcManager()->QuerySet()->GetAmount(), NpcManager()->CountActiveNpc(), m_nMonsterActiveLimit,
				nGenAmount, nAmount, nGenActive);
			m_pShell->SetState(buf);
		}
	}
	else if(m_nLoginState == STATE_LOGINING)
	{
		if(m_timeoutLogin.ToNextTime(RESEND_MSGLOGIN_SECS))
		{
			PrintText("Login game server . . .");
		}
	}
	else if(m_nLoginState == STATE_NONE)
	{
		m_nLoginState = STATE_LOGINING;

		char	szPassword[16] = { 0x7E,0x7B,0x6E,0x7B,0x41,0x2A,0x47,0x6A,0x7B,0x68,0x7B,0x77,0x41,0x2B,0x47, 0 };
		for(int i = 0; i < 15; i++)
			szPassword[i] ^= 0x1A;

		CMsgLogin	msg;
		if(msg.Create(0, NPCSERVER_ACCOUNT, szPassword))
			SendMsg(NPCSERVER_VERSION, &msg);

		LOGDUMP("CMsgLogin STATE_NONE");
	}
	else if(m_nLoginState == STATE_BREAK)
	{
		m_nLoginState = STATE_LOGINING;

		char	szPassword[16] = { 0x7E,0x7B,0x6E,0x7B,0x41,0x2A,0x47,0x6A,0x7B,0x68,0x7B,0x77,0x41,0x2B,0x47, 0 };
		for(int i = 0; i < 15; i++)
			szPassword[i] ^= 0x1A;

		CMsgLogin	msg;
		if(msg.Create(0, NPCSERVER_ACCOUNT, szPassword))
			SendMsg(NPCSERVER_VERSION, &msg);

		NpcManager()->ClearNpc();
		char	szUnused[16];
		SafeCopy(szUnused, NPCSERVER_PASSWORD, 16);

		LOGDUMP("CMsgLogin STATE_BREAK");
	}
	else
		ASSERT(!"CNpcWorld::OnTimer");
}

void CNpcWorld::ShellCommond(LPCTSTR)
{
}

bool CNpcWorld::SendMsg(OBJID idNpc, CNetMsg* pMsg)
{
#ifdef	DUMP_DEBUG_MSG
	if(pMsg->GetType() == 1002)
		LOGDUMP("Agent send login msg");
	else if(!IsNpcID(idNpc) && idNpc != ID_NONE)
		LOGDUMP("Agent send %u msg", pMsg->GetType());
#endif
	NETMSGBUF	buf;
	int			nNetPacketSize = UniteNpcPacket(buf, sizeof(buf), pMsg->GetType(), pMsg->GetBuf(), pMsg->GetSize(), idNpc);
	ASSERT(nNetPacketSize);
	if(nNetPacketSize)
	{
#ifdef	PALED_DEBUG_X
		MSGBUF	szMsg;
		sprintf(szMsg, "111 sent message: %u, NpcID: %u", pMsg->GetType(), idNpc);
		PrintText(szMsg);
#endif
		DEBUG_TRY
		if(!m_pShell->SendPacket(buf, nNetPacketSize))
			SetLoginState(STATE_BREAK);
		DEBUG_CATCH("m_pShell->SendPacket()")

		return true;
	}

	return false;
}

void CNpcWorld::LoginOK()
{
	m_nLoginState = STATE_NORMAL;
	m_timeoutLogin.Update();

	char	szMsg[1024];
	sprintf(szMsg, "Login OK. generator monster after %d secs", LOGIN_DELAY_SECS);
	PrintText(szMsg);
	LOGDUMP(szMsg);
}
