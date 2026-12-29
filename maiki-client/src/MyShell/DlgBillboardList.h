#if !defined(AFX_DLGBILLBOARDLIST_H__INCLUDED_)
#define AFX_DLGBILLBOARDLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "ScrollText.h"
#include <string>
#include <vector>

class CDlgBillboardList : public CMyDialog
{
public:
	CDlgBillboardList(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetAdInfo(const char* pszName, const char* pszText, int nBoard);
private:
	int			m_nData74;
public:
	int			m_nData78;
private:
	int			m_nData7C;

public:
	enum { IDD = 461 };
	CMyStatic	m_StaFrame3;
	CMyStatic	m_StaFrame2;
	CMyStatic	m_StaNum3;
	CMyStatic	m_StaNum2;
	CMyStatic	m_StaNum1;
	CMyStatic	m_StaFrame;
	CMyStatic	m_StaContent3;
	CMyStatic	m_StaContent2;
	CMyButton	m_BtnHelp3;
	CMyButton	m_BtnHelp2;
	CMyButton	m_BtnMyAd3;
	CMyButton	m_BtnMyAd2;
	CMyButton	m_BtnPublish3;
	CMyButton	m_BtnPublish2;
	CMyButton	m_BtnInstant3;
	CMyButton	m_BtnInstant2;
	CMyButton	m_BtnInstant1;
	CMyStatic	m_StaContent1;
	CMyButton	m_BtnHelp1;
	CMyButton	m_BtnMyAd1;
	CMyButton	m_BtnPublish1;
private:
	struct BoardInfo
	{
		char	szName[40];
		char	szText[120];
	};
	BoardInfo	m_infoBoard[3];
	CMyStatic*	m_pStaContent[3];
	char		m_szSelName[40];
	std::vector<std::string>	m_setText[3];
	std::string	m_strName[3];
	CScrollText	m_objScroll[3];
	CMyButton*	m_pBtnPublish[3];
	CMyButton*	m_pBtnMyAd[3];
	CMyButton*	m_pBtnInstant[3];
	CMyButton*	m_pBtnHelp[3];
	CMyStatic*	m_pStaFrame[3];

	void		SetSelName(const char* pszName);
	void		UpdateBoard(int nIndex);
	void		ShowFrames(IAni* pAni);

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnHelp1();
	afx_msg void OnBtnPublish1();
	afx_msg void OnBtnMyAd1();
	afx_msg void OnBtnInstant1();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnPublish2();
	afx_msg void OnBtnInstant2();
	afx_msg void OnBtnInstant3();
	afx_msg void OnBtnPublish3();
	afx_msg void OnBtnMyAd2();
	afx_msg void OnBtnMyAd3();
	afx_msg void OnBtnHelp2();
	afx_msg void OnBtnHelp3();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgBillboardListProbe ;
	friend class CMyShellDlg ;
};

#endif
