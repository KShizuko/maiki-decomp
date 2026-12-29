#include "basefunc.h"
#include "Entrance.h"
#include "hero.h"
#include "allmsg.h"
#include "GameDataSet.h"
#include "Rc5_321216.h"
#include "EncryptData.h"
#include "GameLogin.h"
#include <new>

UINT	g_uStatus	=_STATUS_NONE;

unsigned char RC5PASSWORD_KEY[16] = {0x3C, 0xDC, 0xFE, 0xE8, 0xC4, 0x54, 0xD6, 0x7E,0x16, 0xA6, 0xF8, 0x1A, 0xE8, 0xD0, 0x38, 0xBE};

CGameLogin::CGameLogin()
{

}

CGameLogin::~CGameLogin()
{
	this->ClassEnd();
}

void CGameLogin::ClassEnd(void)
{
	char szEnd[32];
	strcpy(szEnd, "this is class end");
	m_dwData4	=0;
}

int CGameLogin::ConnectServer(const char* pszServer)
{
	g_objHero.Reset();

	char szServer[64] = "";
	strcpy(szServer, pszServer);
	int nPort = _PORT_ACCOUNTSERVER;
	char* pPort = strstr(szServer, ":");
	if (pPort)
	{
		*pPort = 0;
		nPort = atoi(pPort + 1);
	}

	if (g_objNetwork.Init(szServer, nPort))
		return 0;

	g_uStatus	=_STATUS_EXIT;
	g_objEntrance.ClearMsg();

	char szMsg[256] = "";
	strcpy(szMsg, GameDataSetQuery()->GetStr(10397));
	g_objEntrance.AddMsg(szMsg);

	::Sleep(1000);
	return -1;
}

int CGameLogin::GameLoginServerEx(unsigned long uType, CEncryptString* pAccount, CEncryptString* pPsw, const char* pszServerName)
{
	if (!pAccount || !pPsw)
	{
		::ErrorMsg("Wrong Param In GameLoginServerEx!");
		return -1;
	}

	int nType = 0;
	::IniDataGet("ini/oem.dat", "AccountSetup", "Type", nType);
	if (nType == 1)
	{
		char szAccount[256] = "";
		char szPsw[256] = "";
		pAccount->GetString(szAccount, 256);
		pPsw->GetString(szPsw, 256);
		if (strlen(szAccount) >= 128 || strlen(szPsw) > 128)
		{
			::ErrorMsg("invalid Account(128) or Psw(128), size too large!");
			return -1;
		}
		CMsg1060 msg;
		if (msg.Create(szAccount, szPsw, pszServerName))
			msg.Send();
	}
	if (nType != 0)
		return 0;

	char szPsw[32] = "";
	CRc5_321216* pRc5 = new (std::nothrow) CRc5_321216;
	if (!pRc5)
		return -1;
	pRc5->Rc5InitKey(RC5PASSWORD_KEY);
	pPsw->GetRc5String(pRc5, szPsw, 32);
	delete(pRc5);
	pRc5 = NULL;

	const char szVersionFile[]="res.dat";
	FILE* fp = fopen(szVersionFile, "r");
	char szRes[_MAX_NAMESIZE] = "ERROR";
	if(fp)
	{
		if(fscanf(fp, "%s\n", szRes))
			fclose(fp);
	}

	char szAccount[256] = "";
	pAccount->GetString(szAccount, 256);

	CMsg1091 msg;
	if (msg.Create(uType, szAccount, szPsw, pszServerName, szRes))
		msg.Send();
	return 0;
}

int CGameLogin::GameLoginServer(CEncryptString* pAccount, CEncryptString* pPsw, const char* pszServerName)
{
	if (!pAccount || !pPsw)
	{
		::ErrorMsg("Wrong Param In GameLoginServerEx!");
		return -1;
	}

	int nType = 0;
	::IniDataGet("ini/oem.dat", "AccountSetup", "Type", nType);
	if (nType == 1)
	{
		char szAccount[256] = "";
		char szPsw[256] = "";
		pAccount->GetString(szAccount, 256);
		pPsw->GetString(szPsw, 256);
		if (strlen(szAccount) >= 128 || strlen(szPsw) > 128)
		{
			::ErrorMsg("invalid Account or Psw, size > 128!");
			return -1;
		}
		CMsg1060 msg;
		if (msg.Create(szAccount, szPsw, pszServerName))
			msg.Send();
	}
	if (nType != 0)
		return 0;

	char szPsw[16] = "";
	CRc5_321216* pRc5 = new (std::nothrow) CRc5_321216;
	if (!pRc5)
		return -1;
	pRc5->Rc5InitKey(RC5PASSWORD_KEY);
	pPsw->GetRc5String(pRc5, szPsw, 16);
	delete(pRc5);
	pRc5 = NULL;

	char szAccount[256] = "";
	pAccount->GetString(szAccount, 256);

	CMsgAccount msg;
	if (msg.Create(szAccount, szPsw, pszServerName))
		msg.Send();
	return 0;
}

CMsg1059::CMsg1059()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1059::~CMsg1059()
{

}

BOOL CMsg1059::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE1059 == this->GetType();
}

void CMsg1059::Process(void* pInfo)
{
	srand(m_pInfo->dwSeed);
	for (DWORD i = 0; i < 16; i++)
		RC5PASSWORD_KEY[i]	=rand() % 256;
	::PostCmd(CMD_NORMAL + 1001, 0);
}

CMsg1091::CMsg1091()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg1091::~CMsg1091()
{

}

BOOL	CMsg1091::Create	(unsigned long uType, const char* pszAccount, const char* pszPsw, const char* pszServer, const char* szInfo)
{
	if (!pszAccount || strlen(pszAccount) >= _MAX_NAMESIZE_CLI)
		return false;

	if (!pszPsw)
		return false;

	if (!pszServer || strlen(pszServer) >= _MAX_NAMESIZE_CLI)
		return false;

	this->Init();

	strcpy(m_pInfo->szAccount, pszAccount);
	memcpy(m_pInfo->szPassword, pszPsw, _MAX_NAMESIZE_CLI);
	strcpy(m_pInfo->szServer, pszServer);
	m_pInfo->unType		=uType;
	strcpy(m_pInfo->szInfo, szInfo);
	m_pInfo->unMsgType	=_MSG_TYPE1091;
	m_pInfo->unMsgSize	=sizeof(MSG_Info);

	return true;
}

BOOL CMsg1091::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TYPE1091 != this->GetType())
		return false;

	return true;
}

void CMsg1091::Process(void* pInfo)
{
}
