#if !defined(AFX_DLGLOGO_H__72D2DD02_CA8F_4BE6_BBF7_5AE4F03CAB56__INCLUDED_)
#define AFX_DLGLOGO_H__72D2DD02_CA8F_4BE6_BBF7_5AE4F03CAB56__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CDlgLogo : public CDialog
{
public:
	CDlgLogo(CWnd* pParent = NULL);
	HBRUSH			m_Hbr ;
	BOOL			m_bLoaded ;
	int				m_nData6C ;
	enum { IDD = IDD_DIALOG_LOGO };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	DECLARE_MESSAGE_MAP()

	BOOL LoadPicture ( const char* pszFile, CBitmap* pBmp ) ;
};

#endif
