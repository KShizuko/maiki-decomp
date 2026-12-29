#if !defined(AFX_DLGNPCHAIR_H__INCLUDED_)
#define AFX_DLGNPCHAIR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"

class CDlgNpcHair : public CMyDialog
{
public:
	CDlgNpcHair(CWnd* pParent = NULL);
	virtual BOOL Show();
	BOOL OpenHairShop( OBJID idNpc );
	void InitHair( int nSex );
private:
	void InsertHair( int nImgIndex, int nHairIndex );
	void ClearHair();
	void ShowHair();
	void SelectColor( int nColor );

	int					m_nRotate ;
	int					m_nTurn ;
	OBJID				m_idShopNpc ;
	int					m_nMaleHairAmount ;
	int					m_nFemaleHairAmount ;
	int					m_nCurrentAmount ;
	int					m_nColor ;
	WORD				m_usFocusHair ;

public:
	enum { IDD = 389 };
	CMyCheck	m_ChkColor8;
	CMyCheck	m_ChkColor7;
	CMyCheck	m_ChkColor6;
	CMyCheck	m_ChkColor5;
	CMyCheck	m_ChkColor4;
	CMyCheck	m_ChkColor3;
	CMyCheck	m_ChkColor2;
	CMyCheck	m_ChkColor1;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyImage	m_ImgHair8;
	CMyImage	m_ImgHair7;
	CMyImage	m_ImgHair6;
	CMyImage	m_ImgHair5;
	CMyImage	m_ImgHair4;
	CMyImage	m_ImgHair3;
	CMyImage	m_ImgHair2;
	CMyImage	m_ImgHair1;
	CMyStatic	m_Sta1933;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaPrice;
	CMyImage	m_ImgBg;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnUp();
	virtual BOOL OnInitDialog();
	afx_msg void OnImgHair1();
	afx_msg void OnImgHair2();
	afx_msg void OnImgHair3();
	afx_msg void OnImgHair4();
	afx_msg void OnImgHair5();
	afx_msg void OnImgHair6();
	afx_msg void OnImgHair7();
	afx_msg void OnImgHair8();
	afx_msg void OnChkColor1();
	afx_msg void OnChkColor2();
	afx_msg void OnChkColor3();
	afx_msg void OnChkColor4();
	afx_msg void OnChkColor5();
	afx_msg void OnChkColor6();
	afx_msg void OnChkColor7();
	afx_msg void OnChkColor8();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNpcHairProbe ;
};

#endif
