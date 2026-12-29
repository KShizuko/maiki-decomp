#if !defined(AFX_DLGBOOTHINFO_H__INCLUDED_)
#define AFX_DLGBOOTHINFO_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
inline int BoothInfoFirstX(int nLeft, int nRight, int nAmount)
{
	return (nRight - nAmount * 66 - nLeft + 6) / 2;
}
inline int BoothInfoNextX(int nX, int nWidth, int nAmount, int nIndex)
{
	return nX + nWidth + (nAmount == 4 && nIndex == 0 ? 14 : 6);
}

class CDlgBoothInfo : public CMyDialog
{
public:
	CDlgBoothInfo(CWnd* pParent = NULL);
	virtual BOOL Show();
	void UpdateInfo();
	void LayoutButtons(int nAmount);
private:
	int			m_nData6C;

public:
	enum { IDD = 455 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaText5;
	CMyStatic	m_StaText4;
	CMyStatic	m_StaText3;
	CMyStatic	m_StaText2;
	CMyStatic	m_StaText1;
	CMyButton	m_BtnUserInvest;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnFactionInvest;
	CMyButton	m_BtnDrop;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnBuy;
	CMyButton*	m_pBtnShown[4];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnBuy();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDrop();
	afx_msg void OnBtnFactionInvest();
	afx_msg void OnBtnUserInvest();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBoothInfoProbe ;
};

#endif
