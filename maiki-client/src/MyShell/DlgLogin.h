#if !defined(AFX_DLGLOGIN_H__CFBF876A_07F8_4B55_AF0F_F3ABB3ABDD4A__INCLUDED_)
#define AFX_DLGLOGIN_H__CFBF876A_07F8_4B55_AF0F_F3ABB3ABDD4A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <deque>
#include <string>
#include <vector>

#include "MyDialog.h"
#include "GameInput.h"
#include "EncryptData.h"

class CFlashStandIn ;

typedef struct
{
	int			nIndex;
	char		szName[64];
	char		szServerName[64];
	char		szIp[32];
} LOGINSERVERINFO ;

typedef struct
{
	int			nIndex;
	char		szName[64];
	std::deque<LOGINSERVERINFO>	setServer;
} LOGINGROUPINFO ;

typedef struct
{
	char		szServerName[64];
	char		szOnline[16];
	char		szData50[16];
	char		szData60[2];
} ONLINESTATUSINFO ;

class CDlgLogin : public CMyDialog
{
public:
	CDlgLogin(CWnd* pParent = NULL);
	BOOL	LoginGame () ;
	BOOL	SendLogin () ;
	BOOL	ResetLogin () ;
	void	SetServerStatus () ;
	void	DestroyFlash () ;
	void	SetGivenAccount ( const char* pszAccount ) { m_strGivenAccount = pszAccount ; }
	void	SetGivenPassword ( const char* pszPassword ) { m_strGivenPassword = pszPassword ; }
	void	SetVariable ( LPCTSTR pszName, LPCTSTR pszValue ) ;

	int		GetRandKey () { return m_nRandKeyNext ; }
	void	SetRandKey ( int nKey ) { m_nRandKeyNext = 0 ; m_nRandKey = nKey ; m_GameInputStr.m_bRandKey = nKey ; }
	void	TickRandKey () { this->SetRandKey ( this->GetRandKey () ) ; m_nRandKey = 0 ; }

	static void	ClampSelect ( int& nPos, int nLength ) ;
	static void	XorText ( char* pszText, int nLength, const char* pszKey ) ;
	static BOOL	CipherAccount ( char* pszText, DWORD dwSize, BOOL bEncode ) ;
	static BOOL	RemoveAccount ( std::deque<std::string>& setAccount, const char* pszAccount ) ;
	static void	RecordAccount ( std::deque<std::string>& setAccount, const char* pszAccount ) ;
	static int	JoinAccount ( const std::deque<std::string>& setAccount, char* pszRecord ) ;
	static void	FormatServerStatus ( char* pszStatus, int nGroup, LOGINGROUPINFO& infoGroup, std::deque<ONLINESTATUSINFO>& setOnlineStatus ) ;

	int			m_nCurGroup;
	int			m_nCurServer;
	int			m_nCurrentFocus;
	int			m_nSelBegin;
	int			m_nSelEnd;
	int			m_nCompatible10005;
	char		m_szServerIp[64];
	char		m_szServerName[64];
	char		m_szGroupName[64];
	CEncryptString	m_strAccount;
	CEncryptString	m_strPassword;
	CEncryptString	m_strLastAccount;
	BOOL		m_bShow;
	DWORD		m_dwLoginTime;
	BOOL		m_bLogin;
	DWORD		m_dwLoginDelay;
	CGameInputStr	m_GameInputStr;
	int			m_nOpenAssist;
	BOOL		m_bGivenAccount;
private:
	CString		m_strGivenAccount;
	CString		m_strGivenPassword;
	CString		m_strServerFile;
	CString		m_strStatusUrl;
public:
	BOOL		m_bEncode;
	int			m_nRandKey;
	int			m_nRandKeyNext;
private:
	DWORD		m_dwPassVarKey;
	BOOL		m_bFullTip;
	int			m_nInputResult;
	DWORD		m_dwData11E8;
	DWORD		m_dwData11EC;
	BYTE*		m_pBuf11F0;
	std::deque<ONLINESTATUSINFO>	m_setOnlineStatus;
	std::deque<std::string>			m_setAccount;
	std::deque<LOGINGROUPINFO>		m_setGroup;
	int			m_nOnlineAmount;
public:
	BOOL		m_bData1288;
	CFlashStandIn*	m_pFlash;

public:

	enum { IDD = 379 };

	virtual BOOL	Show () { return TRUE ; }
	virtual BOOL	IsCaptureKey () { return m_bShow ; }

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	BOOL	GetOnlineStatus () ;
	void	LoadServer ( const char* pszFile ) ;
	void	LoadServerEx ( const char* pszFile ) ;
	bool	GetGroupName ( int nGroup, char* pszName ) ;
	bool	GetServerName ( int nGroup, int nServer, char* pszName ) ;
	bool	GetServerLoginName ( int nGroup, int nServer, char* pszName ) ;
	bool	GetServerIp ( int nGroup, int nServer, char* pszIp ) ;
	BOOL	GetServerUrl ( std::vector<std::string>& setUrl ) ;
	BOOL	DownloadServer () ;
	void	ClearServer () ;
	void	ProcessInput () ;
	void	ProcessPassword () ;
	void	InitLogin () ;
	void	SetVersion () ;
	void	SetServerList () ;
	char*	GetPassVarName ( char* pszName ) ;
	void	SetPassStars ( int nLength ) ;
	void	SelectServer ( LPCTSTR pszArgs ) ;
	void	EnterGame () ;
	void	RecordAccountCmd ( char* pszAccount ) ;
	void	ClearAccountCmd ( char* pszAccount ) ;
	void	TextSelect () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnFSCommand(LPCTSTR command, LPCTSTR args);
	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

	friend struct DlgLoginProbe ;
};

extern const char*	g_pszPasswordMask ;
extern BOOL			g_bCmdServer ;

#endif
