#if !defined(AFX_DLGMSGSEND_H__E0DC562A_93D9_42F1_86A7_1922BA5B68A9__INCLUDED_)
#define AFX_DLGMSGSEND_H__E0DC562A_93D9_42F1_86A7_1922BA5B68A9__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyImage.h"

class CDlgMsgSend : public CMyDialog
{
public:
	virtual BOOL Show ();
	CDlgMsgSend(CWnd* pParent = NULL);
private:
	OBJID				m_FriendID ;
	BYTE				m_btType ;
	DWORD				m_dwSendTime ;
public:
	void SetTargetFriend( const char* strName, BYTE btType );
	void InsertEmotion ( int nEmotion ) ;
	void SetMsgText ( const char* pszText ) ;
	enum { IDD = IDD_DIALOG_MSGSEND };
	CMyImage	m_ImgBk;
	CMyButton	m_BtnEmotion;
	CMyStatic	m_StaNameTip;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyEdit		m_MsgSendData;
	CMyButton	m_MsgSendSend;
	CMyStatic	m_MsgSendName;
	CMyButton	m_MsgSendClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void	AfterCreate		() ;
	virtual BOOL	IsCaptureKey	() ;

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnHelp();
	afx_msg void OnMsgsendCloseb();
	afx_msg void OnMsgsendSend();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnEmotion();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMsgSendProbe ;
};

#endif
