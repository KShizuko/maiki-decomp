#if !defined(AFX_DLGMPCBOOTH_H__A803F2DE_2B13_431F_B74D_491D80E2CD71__INCLUDED_)
#define AFX_DLGMPCBOOTH_H__A803F2DE_2B13_431F_B74D_491D80E2CD71__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgMpcBooth : public CMyDialog
{
public:
	int GetMouseMoveIndex();
	void ClearMpcBooteh();
	void SetMpcBooth();
	void SetPickUpState ( BOOL bPickUp, OBJID nIconRealID);
	virtual BOOL Show();
	void OpenBooth();
	void OpenSignBooth();
	void UpdateRemoteBtn();
	CDlgMpcBooth(CWnd* pParent = NULL);
	OBJID				m_nCurRealID ;
	int					m_nCurChangeIndex ;
private:
	BOOL				m_bPickUp ;
	OBJID				m_nIconRealID ;
	int					m_nCurBase ;
	int					m_nCurPage ;
	enum { IDD = IDD_DIALOG_MPCBOOTH };
	CMyButton	m_BtnMyStall;
	CMyImage	m_ImgBoothIcon;
	CMyStatic	m_StaRemoteTime;
	CMyStatic	m_StaRemoteOff;
	CMyStatic	m_StaRemoteOn;
	CMyButton	m_BtnRemote;
	CMyImage	m_ImgBoothNo;
	CMyButton	m_BtnReckoning;
	CMyStatic	m_StaStolen1;
	CMyStatic	m_StaStolen2;
	CMyStatic	m_StaStolen3;
	CMyStatic	m_StaStolen4;
	CMyStatic	m_StaSign;
	CMyStatic	m_StaSignName;
	CMyStatic	m_StaSignKind;
	CMyButton	m_BtnBuy;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaName;
	CMyImage	m_ImgMoney4;
	CMyImage	m_ImgMoney3;
	CMyImage	m_ImgMoney2;
	CMyImage	m_ImgMoney1;
	CMyButton	m_BtnCloseBooth;
	CMyStatic	m_StaPrice1;
	CMyStatic	m_StaPrice2;
	CMyStatic	m_StaPrice3;
	CMyStatic	m_StaPrice4;
	CMyImage	m_MpcBoothImaGood1;
	CMyImage	m_MpcBoothImaGood2;
	CMyImage	m_MpcBoothImaGood3;
	CMyImage	m_MpcBoothImaGood4;
	CMyButton	m_BtnChange1;
	CMyButton	m_BtnChange2;
	CMyButton	m_BtnChange3;
	CMyButton	m_BtnChange4;
	CMyButton	m_BtnGetBack1;
	CMyButton	m_BtnGetBack2;
	CMyButton	m_BtnGetBack3;
	CMyButton	m_BtnGetBack4;
	CMyButton	m_MpcBoothBtnUp;
	CMyButton	m_MpcBoothBtnHawk;
	CMyButton	m_MpcBoothBtnDown;
	CMyButton	m_MpcBoothBtnCloseS;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnMpcboothBtnCloses();
	afx_msg void OnMpcboothBtnUp();
	afx_msg void OnMpcboothBtnDown();
	afx_msg void OnMpcboothBtnHawk();
	afx_msg void OnMpcboothBtnGetback1();
	afx_msg void OnMpcboothBtnGetback2();
	afx_msg void OnMpcboothBtnGetback3();
	afx_msg void OnMpcboothBtnGetback4();
	afx_msg void OnMpcboothImaGood1();
	afx_msg void OnMpcboothImaGood2();
	afx_msg void OnMpcboothImaGood3();
	afx_msg void OnMpcboothImaGood4();
	afx_msg void OnBtnClosebooth();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnBtnBuy();
	afx_msg void OnBtnReckoning();
	afx_msg void OnBtnRemote();
	afx_msg void OnBtnMyStall();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMpcBoothProbe ;
	friend class CMyShellDlg ;
};

#endif
