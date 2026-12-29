#if !defined(AFX_DLGSPECIALREPAIR_H__INCLUDED_)
#define AFX_DLGSPECIALREPAIR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgSpecialRepair : public CMyDialog
{
public:
	CDlgSpecialRepair(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetPickUpItemID( OBJID idItem );
	OBJID GetPickUpItemID();
private:
	void ResetInfo();

public:
	OBJID				m_idNpc ;
private:
	BOOL				m_bReady ;
	OBJID				m_idOre ;
	OBJID				m_idItem ;
	OBJID				m_idPickItem ;
	enum { IDD = 408 };
	CMyStatic	m_StaOre;
	CMyStatic	m_StaItem;
	CMyStatic	m_StaCost;
	CMyImage	m_ImgItem;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	CMyImage	m_ImgHammer;
	CMyImage	m_ImgOre;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnImgItem();
	afx_msg void OnImgOre();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSpecialRepairProbe ;
};

#endif
