#if !defined(AFX_MENUGROUPINFO_H__INCLUDED_)
#define AFX_MENUGROUPINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyButton.h"

class CMenuGroupInfo : public CMyDialog
{
public:
	CMenuGroupInfo(CWnd* pParent = NULL);
	void Show ( int x, int y );
	void SetData68 ( int nData );
private:
	int			m_nData68;
public:
	BYTE		m_btMode;
	enum { IDD = 391 };
	CMyButton	m_BtnLeader;
	CMyButton	m_BtnKick;
	CMyButton	m_BtnChat;
	CMyButton	m_BtnFriend;
	CMyButton	m_BtnInfo;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnInfo();
	afx_msg void OnBtnFriend();
	afx_msg void OnBtnChat();
	afx_msg void OnBtnKick();
	afx_msg void OnBtnLeader();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct MenuGroupInfoProbe ;
};

#endif
