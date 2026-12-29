#if !defined(AFX_DLGDICELIST_H__FEFEE47F_5172_426C_B142_AA5E7A0D793D__INCLUDED_)
#define AFX_DLGDICELIST_H__FEFEE47F_5172_426C_B142_AA5E7A0D793D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyButton.h"
#include "MyList.h"

class CDlgDiceList : public CMyDialog
{
public:
	void SetDiceList();
	virtual BOOL Show();
	CDlgDiceList(CWnd* pParent = NULL);
private:
	enum { IDD = IDD_DIALOG_DICELIST };
	CMyButton	m_DiceListBtnHelp;
	CMyButton	m_DiceListBtnClose;
	CMyList	m_DiceListList;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnDiceListBtnHelp();
	afx_msg void OnDiceListBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgDiceListProbe ;
};

#endif
