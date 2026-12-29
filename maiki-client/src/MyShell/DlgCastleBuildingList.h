#if !defined(AFX_DLGCASTLEBUILDINGLIST_H__INCLUDED_)
#define AFX_DLGCASTLEBUILDINGLIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "CastleObjSet.h"

const int	CASTLEBUILDINGLIST_ROWS	= 5 ;

class CDlgCastleBuildingList : public CMyDialog
{
public:
	virtual BOOL Show();
	void ShowPage();
	CDlgCastleBuildingList(CWnd* pParent = NULL);

	enum { IDD = 635 };
	CMyStatic	m_StaLevelTitle;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaLevel5;
	CMyStatic	m_StaLevel4;
	CMyStatic	m_StaLevel3;
	CMyStatic	m_StaLevel2;
	CMyStatic	m_StaLevel1;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaNameTitle;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyButton	m_BtnExamine5;
	CMyButton	m_BtnExamine4;
	CMyButton	m_BtnExamine3;
	CMyButton	m_BtnExamine2;
	CMyButton	m_BtnExamine1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnClose;
	int					m_nPage;
	VECTOR_CASTLEOBJ	m_setObj;
	CMyStatic*			m_pStaName[CASTLEBUILDINGLIST_ROWS];
	CMyStatic*			m_pStaLevel[CASTLEBUILDINGLIST_ROWS];
	CMyButton*			m_pBtnExamine[CASTLEBUILDINGLIST_ROWS];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ClearList();
	void ExamineRow(int nRow);

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnExamine1();
	afx_msg void OnBtnExamine2();
	afx_msg void OnBtnExamine3();
	afx_msg void OnBtnExamine4();
	afx_msg void OnBtnExamine5();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleBuildingListProbe ;
};

#endif
