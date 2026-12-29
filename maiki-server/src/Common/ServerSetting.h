#ifndef	SERVERSETTING_H
#define	SERVERSETTING_H

#include <windows.h>

struct SERVER_SETTING
{
	char	szAccountIP[16];
	char	szServerName[16];
	char	szLoginName[16];
	char	szPassword[16];
	int		nAccountPort;
	char	szDbServer[16];
	char	szDbUser[32];
	char	szDbPassword[32];
	char	szDbName[16];
	DWORD	setMaxPlayer[7];
	int		nListenPort;
	bool	bShellDat;
};

const	int		SETTING_SERVERNAME	= 0x10;

char*		GetServerSetting	();
const char*	GetSettingKey		(int n);
bool		LoadServerSetting	();

#endif
