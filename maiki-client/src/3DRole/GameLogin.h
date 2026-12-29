#if !defined(AFX_GAMELOGIN_H__INCLUDED_)
#define AFX_GAMELOGIN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CEncryptString;

class CGameLogin
{
	friend struct GameLoginProbe;
public:
	CGameLogin();
	virtual ~CGameLogin();

public:
	int		ConnectServer		(const char* pszServer);
	int		GameLoginServerEx	(unsigned long uType, CEncryptString* pAccount, CEncryptString* pPsw, const char* pszServerName);
	int		GameLoginServer		(CEncryptString* pAccount, CEncryptString* pPsw, const char* pszServerName);

private:
	void	ClassEnd			(void);

private:
	DWORD	m_dwData4;
};

extern UINT				g_uStatus;
extern unsigned char	RC5PASSWORD_KEY[16];

#endif
