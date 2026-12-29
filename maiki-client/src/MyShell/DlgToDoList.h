#if !defined(AFX_DLGTODOLIST_H__INCLUDED_)
#define AFX_DLGTODOLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyGrid.h"
#include "WebBrowser.h"
#include <string>

class CDlgToDoList : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	std::string GetAutoRun () { return m_strAutoRun ; }
	CDlgToDoList(CWnd* pParent = NULL);

	enum { IDD = 623 };
	CMyStatic	m_StaPage;
	CMyStatic	m_StaHelpPage;
	CMyStatic	m_StaHelp5;
	CMyStatic	m_StaHelp4;
	CMyStatic	m_StaHelp3;
	CMyStatic	m_StaHelp2;
	CMyStatic	m_StaHelp1;
	CMyImage	m_ImgAdvertisement;
	CMyButton	m_BtnHelpPrev;
	CMyButton	m_BtnHelpNext;
	CMyButton	m_BtnLink4;
	CMyButton	m_BtnLink3;
	CMyButton	m_BtnLink2;
	CMyButton	m_BtnLink1;
	CMyButton	m_BtnAction9;
	CMyButton	m_BtnAction8;
	CMyButton	m_BtnAction7;
	CMyButton	m_BtnAction6;
	CMyButton	m_BtnAction5;
	CMyButton	m_BtnAction4;
	CMyButton	m_BtnAction3;
	CMyButton	m_BtnAction2;
	CMyButton	m_BtnAction10;
	CMyButton	m_BtnAction1;
	CMyButton	m_BtnData35EC;
	CMyStatic	m_StaData3890;
	CMyStatic	m_StaData39E0;
	CMyButton	m_BtnWeb;
	CMyGrid		m_GriItem2;
	CMyGrid		m_GriItem1;
	CMyStatic	m_StaDataD83C;
	CMyStatic	m_StaDataD98C;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyStatic	m_StaItem9;
	CMyStatic	m_StaItem8;
	CMyStatic	m_StaItem7;
	CMyStatic	m_StaItem6;
	CMyStatic	m_StaItem5;
	CMyStatic	m_StaItem4;
	CMyStatic	m_StaItem3;
	CMyStatic	m_StaItem2;
	CMyStatic	m_StaItem10;
	CMyStatic	m_StaItem1;
	CMyButton	m_BtnCheck9;
	CMyButton	m_BtnCheck8;
	CMyButton	m_BtnCheck7;
	CMyButton	m_BtnCheck6;
	CMyButton	m_BtnCheck5;
	CMyButton	m_BtnCheck4;
	CMyButton	m_BtnCheck3;
	CMyButton	m_BtnCheck2;
	CMyButton	m_BtnCheck10;
	CMyButton	m_BtnCheck1;
	CMyGrid*	m_pGrid[2] ;
	int			m_nPage ;
	int			m_nHelpPage ;
	int			m_nHelpPageAmount ;
	DWORD		m_dwColorDone ;
	DWORD		m_dwColorOpen ;
	DWORD		m_dwColorShut ;
	CMyButton*	m_pBtnCheck[10] ;
	CMyStatic*	m_pStaItem[10] ;
	CMyStatic*	m_pStaData10D64[2] ;
	CMyStatic*	m_pStaHelp[5] ;
	CMyButton*	m_pBtnLink[4] ;
	CWebBrowser	m_Browser ;
	DWORD		m_dwData10DD0[4] ;
	CMyButton*	m_pBtnAction[10] ;
	std::string	m_strAutoRun ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ResetList();
	void ShowHelpLines();
	void ShowList();
	void OpenFeature(unsigned short usDlgID);

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnBtnHelpNext();
	afx_msg void OnBtnHelpPrev();
	DECLARE_MESSAGE_MAP()

	friend struct DlgToDoListProbe ;
};

#endif
