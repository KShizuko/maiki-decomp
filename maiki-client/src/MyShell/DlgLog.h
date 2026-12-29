#if !defined(AFX_DLGLOG_H__F300D4BA_C329_4DCF_B231_3DEBAFA1B728__INCLUDED_)
#define AFX_DLGLOG_H__F300D4BA_C329_4DCF_B231_3DEBAFA1B728__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyButton.h"

class CDlgLog : public CDialog
{
public:
	void ResetBk( int nMode );
	void SetLog( BYTE btType );
	void PopupCurChannel(int nChannels);
	void SelectChannel(int nChannel);
	CDlgLog(CWnd* pParent = NULL);
	DWORD			m_dwNextLogTime ;
	HBRUSH			m_Hbr ;
	HBRUSH			m_EdtHbr ;
	BOOL			m_bFirst ;
	int				m_nLastLine ;
	int				m_nLogChannel ;
	HBITMAP			m_hBmpBk ;
	HBITMAP			m_hBmpClose ;
	HBITMAP			m_hBmpCloseClick ;
	HBITMAP			m_hBmpHelp ;
	HBITMAP			m_hBmpHelpClick ;
	HBITMAP			m_hBmpAll ;
	HBITMAP			m_hBmpAllClick ;
	HBITMAP			m_hBmpG ;
	HBITMAP			m_hBmpGClick ;
	HBITMAP			m_hBmpS ;
	HBITMAP			m_hBmpSClick ;
	HBITMAP			m_hBmpFrd ;
	HBITMAP			m_hBmpFrdClick ;
	HBITMAP			m_hBmpTeam ;
	HBITMAP			m_hBmpTeamClick ;
	HBITMAP			m_hBmpFac ;
	HBITMAP			m_hBmpFacClick ;
	HBITMAP			m_hBmpSys ;
	HBITMAP			m_hBmpSysClick ;
	HBITMAP			m_hBmpMy ;
	HBITMAP			m_hBmpMyClick ;
	HBITMAP			m_hBmpDel ;
	HBITMAP			m_hBmpDelAll ;
	bool			m_bScrollClick ;
	enum { IDD = IDD_DIALOG_LOG };
	CMyButton	m_LogHelp;
	CButton	m_LogSys;
	CButton	m_LogMy;
	CButton	m_LogTeam;
	CButton	m_LogS;
	CButton	m_LogG;
	CButton	m_LogFrd;
	CButton	m_LogFac;
	CButton	m_LogAll;
	CButton	m_LogClose;
	CButton	m_LogDelAll;
	CButton	m_LogDel;
	CButton	m_LogRecord;
	CEdit		m_LogData;
	CComboBox	m_LogFile;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void LoadBk(int nMode);
	void DestroyBk();

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnSelchangeLogFile();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnLogDel();
	afx_msg void OnLogDelall();
	afx_msg void OnLogRecord();
	afx_msg void OnLogClose();
	afx_msg void OnLogLogg();
	afx_msg void OnLogLogs();
	afx_msg void OnLogLogfac();
	afx_msg void OnLogLogfrd();
	afx_msg void OnLogLogteam();
	afx_msg void OnLogLogall();
	afx_msg void OnLogLogsys();
	afx_msg void OnLogLogmy();
	afx_msg void OnLogHelp();
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnDropdownLogFile();
	DECLARE_MESSAGE_MAP()

	friend struct DlgLogProbe ;
};

#endif
