#include "AllMsg.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "Entrance.h"

extern UINT g_uStatus;

extern DWORD	g_dwVersion;

CMsgLoginReply::CMsgLoginReply()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgLoginReply::~CMsgLoginReply()
{

}

BOOL CMsgLoginReply::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_LOGINREPLY != this->GetType())
		return false;

	return true;
}

void CMsgLoginReply::Process(void* pInfo)
{
	if (m_pInfo->idAccount == ID_NONE)
	{
		char szInfo[256] = "";
		g_uStatus	=_STATUS_EXIT;
		g_objEntrance.ClearMsg();
		switch(m_pInfo->dwData)
		{
		case 1:		strcpy(szInfo, GameDataSetQuery()->GetStr(100401));
			g_objEntrance.AddMsg(szInfo);
			::PostCmd(CMD_NORMAL + 2000, 0);
			return;
		case 6:		strcpy(szInfo, GameDataSetQuery()->GetStr(100407));	break;
		case 7:		strcpy(szInfo, GameDataSetQuery()->GetStr(100408));	break;
		case 10:	strcpy(szInfo, GameDataSetQuery()->GetStr(100400));	break;
		case 11:	strcpy(szInfo, GameDataSetQuery()->GetStr(100402));	break;
		case 12:	strcpy(szInfo, GameDataSetQuery()->GetStr(100403));	break;
		case 20:	strcpy(szInfo, GameDataSetQuery()->GetStr(100406));	break;
		case 21:	strcpy(szInfo, GameDataSetQuery()->GetStr(100405));	break;
		case 22:	strcpy(szInfo, GameDataSetQuery()->GetStr(100404));	break;
		case 23:	strcpy(szInfo, GameDataSetQuery()->GetStr(100420));	break;
		case 24:
			::PostCmd(CMD_NORMAL + 647, 0);
			g_uStatus	=_STATUS_NONE + 13;
			return;
		case 999:	strcpy(szInfo, GameDataSetQuery()->GetStr(100409));	break;
		default:	strcpy(szInfo, m_pInfo->szInfo);					break;
		}
		g_objEntrance.AddMsg(szInfo);
		return;
	}
	else
		g_objHero.m_idAccount	=m_pInfo->idAccount;

	DWORD dwEncyptCode = (((m_pInfo->idAccount << 25) | (m_pInfo->idAccount >> 7))
						+ ((m_pInfo->dwData << 21) | (m_pInfo->dwData >> 11))) ^ 0x6279;

	CMsgConnect msg;
	const char szVersionFile[]="res.dat";
	FILE* fp = fopen(szVersionFile, "r");
	char szRes[_MAX_NAMESIZE] = "ERROR";
	if(fp)
	{
		if(fscanf(fp, "%s\n", szRes))
		fclose(fp);
	}
	if (msg.Create(m_pInfo->idAccount, 0, szRes))
		msg.Send();

	{
		g_objNetwork.Destroy();

		if (!g_objNetwork.Init(m_pInfo->szInfo, m_pInfo->nServePort))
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
	g_objHero.Set91ID(m_pInfo->dwUin);
}
