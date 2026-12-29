#if !defined(AFX_DLGGEMINLAY_H__F2F7A57B_DE0B_4448_8AE5_548D2EE87E0E__INCLUDED_)
#define AFX_DLGGEMINLAY_H__F2F7A57B_DE0B_4448_8AE5_548D2EE87E0E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgGemInlay : public CMyDialog
{
public:
	CDlgGemInlay(CWnd* pParent = NULL);
	virtual BOOL Show();
	void BackoutGem();
	OBJID GetMouseMoveId();
private:
	void ResetInfo();

public:
	OBJID		m_idPickUpItem;
	void SetPickUpItemID( OBJID idItem )	{ m_idPickUpItem = idItem ; }
private:
	int			m_nBackoutType;
	OBJID		m_idItem;
	OBJID		m_idGem1;
	WORD		m_wGem1;
	OBJID		m_idGem2;
	WORD		m_wGem2;
public:
	enum { IDD = 375 };
	CMyStatic	m_Sta1460;
	CMyStatic	m_Sta1459;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgGemBk2;
	CMyImage	m_ImgGemBk1;
	CMyImage	m_ImgItem;
	CMyImage	m_ImgGem2;
	CMyImage	m_ImgGem1;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnBackout;
	CMyButton	m_BtnEnchase;
	CMyButton	m_BtnHelp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnCancel();

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnEnchase();
	afx_msg void OnBtnBackout();
	afx_msg void OnImgItem();
	afx_msg void OnImgGem1();
	afx_msg void OnBtnCancel();
	afx_msg void OnImgGem2();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgGemInlayProbe ;
};

#endif
