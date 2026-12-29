#if !defined(AFX_DLGMSG_H__2F09F147_268E_41EC_9B1C_B91079669EEF__INCLUDED_)
#define AFX_DLGMSG_H__2F09F147_268E_41EC_9B1C_B91079669EEF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyStatic.h"

class CDlgMsg : public CMyDialog
{
public:
	void PopupCurCheck( BYTE btCurChannel );
	virtual BOOL Show();
	CDlgMsg(CWnd* pParent = NULL);
	void UpdateList();
private:
	BYTE				m_btCurChannel ;
	int					m_nHeight ;
	int					m_nWidth ;
	BYTE				m_btCurShowLine ;
	BYTE				m_btCurPage ;
	BOOL				m_bLBtnDown ;
	CPoint				m_MousePnt ;
	char				m_szCurName[16] ;
	BYTE				m_btCurRow ;
	DWORD				m_dwFlashTime ;
	BYTE				m_bNewWhisper[7] ;
	BYTE				m_btDataB7[9] ;
	enum { IDD = IDD_DIALOG_MSG };
	CMyButton	m_BtnAddContact;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyCheck	m_ChkCur;
	CMyCheck	m_ChkFriend;
	CMyCheck	m_ChkNear;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnName7;
	CMyButton	m_BtnName6;
	CMyButton	m_BtnName5;
	CMyButton	m_BtnName4;
	CMyButton	m_BtnName3;
	CMyButton	m_BtnName2;
	CMyButton	m_BtnName1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnDel;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnAdd;
	CMyButton	m_BtnContacts;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void FlashRows();
	void ShowSelect();
	void SetRowName( const char* pszName, int nRow );
	void ClearRows();
	void SelectRow();

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnAdd();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDel();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnName1();
	afx_msg void OnBtnName2();
	afx_msg void OnBtnName3();
	afx_msg void OnBtnName4();
	afx_msg void OnBtnName5();
	afx_msg void OnBtnName6();
	afx_msg void OnBtnName7();
	afx_msg void OnBtnUp();
	afx_msg void OnChkNear();
	afx_msg void OnChkFriend();
	afx_msg void OnChkCur();
	afx_msg void OnBtnContacts();
	afx_msg void OnBtnAddContact();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMsgProbe ;
	friend class CMyShellDlg ;
};

#endif
