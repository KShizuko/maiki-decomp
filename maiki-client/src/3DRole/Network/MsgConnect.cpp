#include "AllMsg.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "Register.h"
#include "Entrance.h"
#include "Shop.h"

extern UINT g_uStatus;
extern DWORD g_dwVersion;

CMsgConnect::CMsgConnect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;

}

CMsgConnect::~CMsgConnect()
{

}

BOOL CMsgConnect::Create(OBJID idAccount, DWORD dwData, const char* pszInfo)
{
	if (!pszInfo || strlen(pszInfo) >= _MAX_NAMESIZE)
		return false;

	this->Init();

	m_pInfo->unMsgSize	=sizeof(MSG_Info);
	m_pInfo->unMsgType	=_MSG_CONNECT;

	m_pInfo->idAccount		=idAccount;
	m_pInfo->dwData			=dwData;
	strcpy(m_pInfo->szInfo, pszInfo);

	return true;
}

BOOL CMsgConnect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_CONNECT != this->GetType())
		return false;

	return true;
}

void CMsgConnect::Process(void* pInfo)
{
	if (m_pInfo->idAccount == ID_NONE)
	{
		char szInfo[256] = "";
		g_uStatus	=_STATUS_EXIT;
		g_objEntrance.ClearMsg();
		switch(m_pInfo->dwData)
		{
		case 1:		strcpy(szInfo, GameDataSetQuery()->GetStr(100401));	break;
		case 6:		strcpy(szInfo, GameDataSetQuery()->GetStr(100407));	break;
		case 7:		strcpy(szInfo, GameDataSetQuery()->GetStr(100408));	break;
		case 10:	strcpy(szInfo, GameDataSetQuery()->GetStr(100400));	break;
		case 11:	strcpy(szInfo, GameDataSetQuery()->GetStr(100402));	break;
		case 12:	strcpy(szInfo, GameDataSetQuery()->GetStr(100403));	break;
		case 20:	strcpy(szInfo, GameDataSetQuery()->GetStr(100406));	break;
		case 21:	strcpy(szInfo, GameDataSetQuery()->GetStr(100405));	break;
		case 22:	strcpy(szInfo, GameDataSetQuery()->GetStr(100404));	break;
		case 23:	strcpy(szInfo, GameDataSetQuery()->GetStr(100420));	break;
		case 999:	strcpy(szInfo, GameDataSetQuery()->GetStr(100409));	break;
		default:	strcpy(szInfo, m_pInfo->szInfo);					break;
		}
		char szMsg[256] = "";
		const OBJID idLoginInError = 100099;
		sprintf(szMsg, GameDataSetQuery()->GetStr(idLoginInError), szInfo);
		g_objEntrance.AddMsg(szMsg);
		return;
	}
	else
		g_objHero.m_idAccount	=m_pInfo->idAccount;

	DWORD dwEncyptCode = (((m_pInfo->idAccount << 25) | (m_pInfo->idAccount >> 7))
						+ ((m_pInfo->dwData << 21) | (m_pInfo->dwData >> 11))) ^ 0x6279;

	CMsgConnect msg;
	const char szVersionFile[]="res.dat";
	FILE* fp = fopen(szVersionFile, "r");
	DWORD dwRes = 0;
	if(fp)
	{
		if(fscanf(fp, "%d\n", &dwRes))
			fclose(fp);
	}
	if (msg.Create(m_pInfo->idAccount, dwRes, "res.dat"))
		msg.Send();

	{
		g_objNetwork.Destroy();

		if (!g_objNetwork.Init(m_pInfo->szInfo, _PORT_GAMESERVER))
		{
			g_uStatus	=_STATUS_EXIT;
			g_objEntrance.ClearMsg();
			const OBJID idConnectError = 100100;
			g_objEntrance.AddMsg(GameDataSetQuery()->GetStr(idConnectError));

			return;
		}
	}

	char szVersion[256] = "";
	sprintf(szVersion, "%u", g_dwVersion);
	if (msg.Create(m_pInfo->idAccount, m_pInfo->dwData, szVersion))
		msg.Send();

	g_objNetwork.ChangeCode(m_pInfo->dwData^dwEncyptCode);

	g_uStatus = _STATUS_LOGIN;
}
