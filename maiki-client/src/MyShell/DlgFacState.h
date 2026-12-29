#if !defined(AFX_DLGFACSTATE_H__C43FC724_0665_4433_8B60_19691EB69718__INCLUDED_)
#define AFX_DLGFACSTATE_H__C43FC724_0665_4433_8B60_19691EB69718__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"
#include <string>

class CDlgFacState : public CMyDialog
{
public:
	void SetFacState( const char* strMemName, int nMode );
	virtual BOOL Show();
	void ResetInfo();
	CDlgFacState(CWnd* pParent = NULL);
private:
	enum { IDD = IDD_DIALOG_FACSTATE };
	CMyButton	m_BtnAddress;
	CMyButton	m_BtnPrivateChat;
	CMyStatic	m_Sta1794;
	CMyButton	m_BtnBless;
	CMyStatic	m_Sta1932;
	CMyStatic	m_Sta1931;
	CMyStatic	m_Sta1930;
	CMyStatic	m_Sta1929;
	CMyStatic	m_Sta1928;
	CMyStatic	m_Sta1927;
	CMyStatic	m_StaTitle;
	CMyStatic	m_Sta5;
	CMyButton	m_BtnHelp;
	CMyImage	m_ImgFace;
	CMyStatic	m_StaSynJob;
	CMyStatic	m_StaProsition;
	CMyStatic	m_StaPk;
	CMyStatic	m_StaNobility;
	CMyStatic	m_StaName;
	CMyStatic	m_StaMate;
	CMyStatic	m_StaLevel;
	CMyButton	m_BtnClose;
public:
	char		m_szName[16];
private:
	bool		m_bBless;
public:
	bool		m_bSelf;
private:
	std::string	m_strTip;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnFacstateBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPrivateChat();
	afx_msg void OnBtnAddress();
	DECLARE_MESSAGE_MAP()

	friend struct DlgFacStateProbe ;
};

#endif
