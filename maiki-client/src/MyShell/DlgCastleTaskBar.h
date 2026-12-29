#if !defined(AFX_DLGCASTLETASKBAR_H__INCLUDED_)
#define AFX_DLGCASTLETASKBAR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgCastleTaskBar : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	CDlgCastleTaskBar(CWnd* pParent = NULL);

	enum { IDD = 607 };
	CMyButton	m_BtnRemoveBg;
	CMyButton	m_BtnRemove10;
	CMyButton	m_BtnRemove9;
	CMyButton	m_BtnRemove8;
	CMyButton	m_BtnRemove7;
	CMyButton	m_BtnRemove6;
	CMyButton	m_BtnRemove5;
	CMyButton	m_BtnRemove4;
	CMyButton	m_BtnRemove3;
	CMyButton	m_BtnRemove2;
	CMyButton	m_BtnRemove1;
	CMyImage	m_ImgRemoveObj10;
	CMyImage	m_ImgRemoveObj9;
	CMyImage	m_ImgRemoveObj8;
	CMyImage	m_ImgRemoveObj7;
	CMyImage	m_ImgRemoveObj6;
	CMyImage	m_ImgRemoveObj5;
	CMyImage	m_ImgRemoveObj4;
	CMyImage	m_ImgRemoveObj3;
	CMyImage	m_ImgRemoveObj2;
	CMyImage	m_ImgRemoveObj1;
	CMyButton	m_BtnPlace10;
	CMyButton	m_BtnPlace9;
	CMyButton	m_BtnPlace8;
	CMyButton	m_BtnPlace7;
	CMyButton	m_BtnPlace6;
	CMyButton	m_BtnPlace5;
	CMyButton	m_BtnPlace4;
	CMyButton	m_BtnPlace3;
	CMyButton	m_BtnPlace2;
	CMyButton	m_BtnPlace1;
	CMyImage	m_ImgObj10;
	CMyImage	m_ImgObj9;
	CMyImage	m_ImgObj8;
	CMyImage	m_ImgObj7;
	CMyImage	m_ImgObj6;
	CMyImage	m_ImgObj5;
	CMyImage	m_ImgObj4;
	CMyImage	m_ImgObj3;
	CMyImage	m_ImgObj2;
	CMyImage	m_ImgObj1;
	CMyImage*	m_pImgObj[10] ;
	CMyButton*	m_pBtnPlace[10] ;
	CMyImage*	m_pImgRemoveObj[10] ;
	CMyButton*	m_pBtnRemove[10] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void OnClickButton(UINT nID);
	void OnRButtonUpWnd(HWND hWnd);

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleTaskBarProbe ;
};

#endif
