#if !defined(AFX_DLGNPCFACE_H__F71206F5_1221_4BEE_ADB3_13E6B8E126A0__INCLUDED_)
#define AFX_DLGNPCFACE_H__F71206F5_1221_4BEE_ADB3_13E6B8E126A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgNpcFace : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgNpcFace(CWnd* pParent = NULL);
private:
	int					m_nMaleFaceAmount ;
	int					m_nFemaleFaceAmount ;
	int					m_nCurrentAmount ;
	int					m_uFocusImage ;
	OBJID				m_idShopNpc ;
public:
	void InsertNpcFace( int nImgIndex, int nFaceIndex );
	void InitNpcFace( BYTE btType );
	BOOL OpenFaceShop( OBJID idNpc );
	void ShowFacePrice( int nIndex );
	enum { IDD = IDD_DIALOG_NPCFACE };
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaPrice;
	CMyStatic	m_StaTitle;
	CMyButton	m_NpcFaceBtnUp;
	CMyButton	m_NpcFaceBtnDown;
	CMyImage	m_NpcFaceIma6;
	CMyImage	m_NpcFaceIma5;
	CMyImage	m_NpcFaceIma4;
	CMyImage	m_NpcFaceIma3;
	CMyImage	m_NpcFaceIma2;
	CMyImage	m_NpcFaceIma1;
	CMyButton	m_NpcFaceBtnClose;
	CMyButton	m_NpcFaceBtnAgree;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnNpcfaceIma1();
	afx_msg void OnNpcfaceIma2();
	afx_msg void OnNpcfaceIma3();
	afx_msg void OnNpcfaceIma4();
	afx_msg void OnNpcfaceIma5();
	afx_msg void OnNpcfaceIma6();
	afx_msg void OnNpcfaceBtnUp();
	afx_msg void OnNpcfaceBtnDown();
	afx_msg void OnNpcfaceBtnAgree();
	afx_msg void OnNpcfaceBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNpcFaceProbe ;
};

#endif
