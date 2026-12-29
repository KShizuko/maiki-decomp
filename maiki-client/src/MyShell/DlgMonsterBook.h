#if !defined(AFX_DLGMONSTERBOOK_H__INCLUDED_)
#define AFX_DLGMONSTERBOOK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyCheck.h"
#include <vector>
#include <string>

class CDlgMonsterBook : public CMyDialog
{
public:
	CDlgMonsterBook(CWnd* pParent = NULL);
	virtual BOOL Show();
	void Open();

	int		m_nPage;
	int		m_nPageAmount;
	int		m_nKind;
	std::string	m_setData6C;
	CMyImage*	m_pImgIcon[4];
	CMyStatic*	m_pStaName[4];
	CMyStatic*	m_pStaSubject[4];
	CMyStatic*	m_pStaCount[4];
	CMyImage*	m_pImgBack[4];

	enum { IDD = 2328 };
	CMyCheck	m_ChkEncyclopedia;
	CMyCheck	m_ChkEudBook;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnShell;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnLeft;
	CMyImage	m_ImgIcon4;
	CMyImage	m_ImgIcon3;
	CMyImage	m_ImgIcon2;
	CMyImage	m_ImgIcon1;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnOre;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnRight;
	CMyStatic	m_StaSubject4;
	CMyStatic	m_StaSubject3;
	CMyStatic	m_StaSubject2;
	CMyStatic	m_StaSubject1;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyButton	m_BtnHerb;
	CMyStatic	m_StaCount4;
	CMyStatic	m_StaCount3;
	CMyStatic	m_StaCount2;
	CMyStatic	m_StaCount1;
	CMyButton	m_BtnFish;
	CMyButton	m_BtnButterfly;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgBack4;
	CMyImage	m_ImgBack3;
	CMyImage	m_ImgBack2;
	CMyImage	m_ImgBack1;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ClearPage();
	void SetPage();
	void ShowMonsterTip(DWORD idMonster, CPoint* pPos);

	afx_msg void OnBtnClose();
	afx_msg void OnBtnButterfly();
	afx_msg void OnBtnFish();
	afx_msg void OnBtnHerb();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnOre();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnShell();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkEncyclopedia();
	afx_msg void OnChkEudBook();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend class CDlgMain ;
	friend struct DlgMonsterBookProbe ;
};

#endif
