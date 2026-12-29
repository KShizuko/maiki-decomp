#if !defined(AFX_DLGITEMLOCKLIST_H__INCLUDED_)
#define AFX_DLGITEMLOCKLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

const int	ITEMLOCKLIST_ROWS	= 10 ;

class CDlgItemLockList : public CMyDialog
{
public:
	CDlgItemLockList(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	OBJID	GetFocusItemID	();

public:
	enum { IDD = 679 };
	CMyStatic	m_StaTip;
	CMyStatic	m_StaPageNum;
	CMyStatic	m_StaItemName10;
	CMyStatic	m_StaItemName9;
	CMyStatic	m_StaItemName8;
	CMyStatic	m_StaItemName7;
	CMyStatic	m_StaItemName6;
	CMyStatic	m_StaItemName5;
	CMyStatic	m_StaItemName4;
	CMyStatic	m_StaItemName3;
	CMyStatic	m_StaItemName2;
	CMyStatic	m_StaItemName1;
	CMyImage	m_ImgItem10;
	CMyImage	m_ImgItem9;
	CMyImage	m_ImgItem8;
	CMyImage	m_ImgItem7;
	CMyImage	m_ImgItem6;
	CMyImage	m_ImgItem5;
	CMyImage	m_ImgItem4;
	CMyImage	m_ImgItem3;
	CMyImage	m_ImgItem2;
	CMyImage	m_ImgItem1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnLockAll;
	CMyButton	m_BtnLock10;
	CMyButton	m_BtnLock9;
	CMyButton	m_BtnLock8;
	CMyButton	m_BtnLock7;
	CMyButton	m_BtnLock6;
	CMyButton	m_BtnLock5;
	CMyButton	m_BtnLock4;
	CMyButton	m_BtnLock3;
	CMyButton	m_BtnLock2;
	CMyButton	m_BtnLock1;

	int			m_nPage ;
	CMyImage*	m_pImgItem[ITEMLOCKLIST_ROWS] ;
	CMyButton*	m_pBtnLock[ITEMLOCKLIST_ROWS] ;
	CMyStatic*	m_pStaItemName[ITEMLOCKLIST_ROWS] ;
	int			m_nLeftUpX ;
	int			m_nLeftUpY ;
	int			m_nRightUpX ;
	int			m_nRightUpY ;
	int			m_nLeftDownX ;
	int			m_nLeftDownY ;
	int			m_nRightDownX ;
	int			m_nRightDownY ;
	int			m_nRightOffset ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Reset		();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnLockAll();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgItemLockListProbe ;
};

#endif
