#if !defined(AFX_MSGSERVERDLG_H__2770DC74_B31B_4419_8F62_919970CD2D80__INCLUDED_)
#define AFX_MSGSERVERDLG_H__2770DC74_B31B_4419_8F62_919970CD2D80__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "typedef.h"
#include "InternetPort.h"
#include "TimeOut.h"
#include "I_Shell.h"
#include "StackDump.h"
#include <vector>
using namespace std;

enum {
		SHELLSTATE_NONE,
		SHELLSTATE_INIT,
		SHELLSTATE_RUNNING,
		SHELLSTATE_CLOSEKERNEL,
		SHELLSTATE_WAITKERNEL,
		SHELLSTATE_CLOSING,
		SHELLSTATE_END,
};

class	IMessagePort;
class	CMapGroupThread;
class	CSocketThread;
class	CWorldThread;
class	CDBThread;
class CMsgServerDlg : public CDialog
{
public:
	bool LoadConfigIni();
	bool ProcessMsg(OBJID idPacket, void* pMsg, int nType, int nSource);
	void PrintText(LPCTSTR szMsg);
	bool Process();
	bool ProcessInterMsg();
	BOOL ReadVersionInfo(LPCTSTR szFile);
	CMsgServerDlg(CWnd* pParent = NULL);

	CSeTranslator	m_xTranslator;

	enum { IDD = IDD_MSGSERVER_DIALOG };
	CString	m_sKernelState;
	CString	m_sShellState;
	CString	m_sTalk;
	CString	m_sText;

	VS_FIXEDFILEINFO	m_FileInfo;
	CString	m_strCompanyName;
	CString	m_strFileDescription;
	CString	m_strFileVersion;
	CString	m_strInternalName;
	CString	m_strLegalCopyright;
	CString	m_strOriginalFileName;
	CString	m_strProductName;
	CString	m_strProductVersion;
	CString	m_strComments;
	CString	m_strLegalTrademarks;
	CString	m_strPrivateBuild;
	CString	m_strSpecialBuild;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	NAMESTR		m_szServer;
	char m_szStartServer[20];
	long m_nLogoutPlayers;
	long m_nLoginPlayers;
	CTimeOut m_tStat5Min;
	CTimeOut m_tStat;
	CTimeOut m_tCloseKernel;
	typedef	vector<CMapGroupThread*>	MAPGROUP_SET;
	MAPGROUP_SET m_setMapGroupThread;
	CDBThread* m_pDbThread;
	CSocketThread* m_pSocketThread;
	CWorldThread* m_pWorldThread;
	IMessagePort* m_pMsgPort;
	IMessagePort* m_pInterPort;
	int m_nTextLines;
	int m_nState;
	int m_nAllPlayers;
	int m_nMaxPlayers;
	HICON m_hIcon;

	STAT_STRUCT m_stat;
	HANDLE	m_hMutexThread;
	HANDLE	m_hMutexServer;

	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnTimer(UINT nIDEvent);
	virtual void OnCancel();
	afx_msg void OnSend();
	DECLARE_MESSAGE_MAP()
};

#endif
