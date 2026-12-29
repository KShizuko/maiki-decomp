#if !defined(AFX_DLGSKILL_SKILLCOMBIE_H__INCLUDED_)
#define AFX_DLGSKILL_SKILLCOMBIE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyGrid.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "Hero.h"

class CDlgSkill_SkillCombie : public CMyDialog
{
public:
	void SetCombieGrid ( int nType ) ;
	void SaveCombieGrid ( ) ;
	virtual BOOL Show ( ) ;
	CDlgSkill_SkillCombie(CWnd* pParent = NULL);
	int			m_nPage ;
	BYTE		m_btCombieFlag[10] ;
	CombieSkillInfo*	m_pCombieSkill ;

	enum { IDD = 376 };
	CMyGrid		m_GridCombie ;
	CMyStatic	m_StaTitle ;
	CMyButton	m_BtnHelp ;
	CMyButton	m_BtnOk ;
	CMyButton	m_BtnNext ;
	CMyButton	m_BtnPrev ;
	CMyButton	m_BtnClose ;
	CMyButton	m_BtnCancel ;
	CMyImage	m_ImgSash1 ;
	CMyImage	m_ImgSash2 ;
	CMyImage	m_ImgSash3 ;
	CMyImage	m_ImgSash4 ;
	CMyImage	m_ImgSash5 ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnOk();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
