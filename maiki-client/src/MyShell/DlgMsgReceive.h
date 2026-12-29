#if !defined(AFX_DLGMSGRECEIVE_H__33C5E3E1_31AD_49ED_AC24_CD19B9DABE80__INCLUDED_)
#define AFX_DLGMSGRECEIVE_H__33C5E3E1_31AD_49ED_AC24_CD19B9DABE80__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include <string>

class CDlgMsgReceive : public CMyDialog
{
public:
	void SetMsgReceiveName(const char* strName);
	void SetReceiveMsg();
	virtual BOOL Show();
	CDlgMsgReceive(CWnd* pParent = NULL);
	void SetType ( BYTE btType ) ;
	std::string GetMsgReceiveName () { return m_szReceiveName ; }
private:
	int					m_nCurIndex ;
public:
	BYTE				m_btType ;
private:
	char				m_szReceiveName[32] ;
	enum { IDD = IDD_DIALOG_MSGRECEIVE };
	CMyEdit		m_EdtMsgReceive;
	CMyStatic	m_StaNameTip;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyStatic	m_MsgReceiveTime;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyStatic	m_MsgReceiveName;
	CMyButton	m_MsgReceiveClose;
	CMyButton	m_MsgReceiveRevert ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void	AfterCreate		() ;

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnMsgreceiveCloseb();
	afx_msg void OnBtnHelp();
	afx_msg void OnMsgreceiveRevert();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMsgReceiveProbe ;
};

#endif
