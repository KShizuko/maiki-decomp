#if !defined(AFX_DLGEMBLEMBUY_H__650FD231_DD23_4D2C_9454_BC4F78B526E1__INCLUDED_)
#define AFX_DLGEMBLEMBUY_H__650FD231_DD23_4D2C_9454_BC4F78B526E1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"

#include "MyImage.h"
#include "MyButton.h"

class CDlgEmblemBuy : public CMyDialog
{
public:
	void InsertEmblem();
	int					m_nCurPage ;
private:
	int					m_nCurIndex ;
	enum { IDD = IDD_DIALOG_EMBLEMBUY };
	CMyButton	m_BtnOk;
	CMyImage	m_Img6;
	CMyImage	m_Img5;
	CMyImage	m_Img4;
	CMyImage	m_Img3;
	CMyImage	m_Img2;
	CMyImage	m_Img1;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnClose;

protected:

	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnClose();
	afx_msg void OnImgEmblem1();
	afx_msg void OnImgEmblem2();
	afx_msg void OnImgEmblem3();
	afx_msg void OnImgEmblem4();
	afx_msg void OnImgEmblem5();
	afx_msg void OnImgEmblem6();
	afx_msg void OnBtnOk();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEmblemBuyProbe ;
};

#endif
