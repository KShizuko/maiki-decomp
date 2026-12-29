#if !defined(AFX_DLGNOBILITYLIST_H__INCLUDED_)
#define AFX_DLGNOBILITYLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "MyCheck.h"

const int	NOBILITYLIST_RANK_LINES	= 10 ;
const int	NOBILITYLIST_TITLE_TABS	= 6 ;

class CDlgNobilityList : public CMyDialog
{
public:
	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();
	void Refresh();
	void ShowRank(int nPage);
	void GetDonation(__int64* pi64Donation, DWORD* pdwEmoney);
	CDlgNobilityList(CWnd* pParent = NULL);

	int			m_nPage;
	CRect		m_rcDlg;
	CMyStatic*	m_pStaRank[NOBILITYLIST_RANK_LINES];

	enum { IDD = 512 };
	CMyStatic	m_StaTip;
	CMyButton	m_BtnCloseShort;
	CMyButton	m_BtnCloseX;
	CMyStatic	m_StaSelf;
	CMyStatic	m_StaInfo;
	CMyImage	m_ImgSelf;
	CMyImage	m_ImgRank9;
	CMyImage	m_ImgRank8;
	CMyImage	m_ImgRank7;
	CMyImage	m_ImgRank6;
	CMyImage	m_ImgRank5;
	CMyImage	m_ImgRank4;
	CMyImage	m_ImgRank3;
	CMyImage	m_ImgRank2;
	CMyImage	m_ImgRank10;
	CMyImage	m_ImgRank1;
	CMyEdit		m_EditDonation;
	CMyCheck	m_ChkViscount;
	CMyCheck	m_ChkBaron;
	CMyCheck	m_ChkKing;
	CMyCheck	m_ChkMarquis;
	CMyCheck	m_ChkDuke;
	CMyButton	m_BtnDonate;
	CMyButton	m_BtnChatEffect;
	CMyCheck	m_ChkEarl;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaRank1;
	CMyStatic	m_StaRank2;
	CMyStatic	m_StaRank3;
	CMyStatic	m_StaRank4;
	CMyStatic	m_StaRank5;
	CMyStatic	m_StaRank6;
	CMyStatic	m_StaRank7;
	CMyStatic	m_StaRank8;
	CMyStatic	m_StaRank9;
	CMyStatic	m_StaRank10;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnPrev;
	CMyCheck*	m_pChkTitle[NOBILITYLIST_TITLE_TABS];
	CMyImage*	m_pImgRank[NOBILITYLIST_RANK_LINES];
	int			m_nTitle;
	int			m_nChange;
	__int64		m_i64Donation;
	int			m_nEmoney;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ResetInfo();
	void SetTab(int nTab);

	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditDonation();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkEarl();
	afx_msg void OnBtnDonate();
	afx_msg void OnBtnChatEffect();
	afx_msg void OnChkDuke();
	afx_msg void OnChkMarquis();
	afx_msg void OnChkKing();
	afx_msg void OnChkBaron();
	afx_msg void OnChkViscount();
	afx_msg void OnBtnCloseX();
	afx_msg void OnBtnCloseShort();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNobilityListProbe ;
};

#endif
