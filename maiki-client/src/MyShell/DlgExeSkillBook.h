#if !defined(AFX_DLGEXESKILLBOOK_H__INCLUDED_)
#define AFX_DLGEXESKILLBOOK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

class CMagic ;

const int EXESKILLBOOK_COLUMNS	= 4 ;

class CDlgExeSkillBook : public CMyDialog
{
public:
	CDlgExeSkillBook(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	PlayExercise	( OBJID idRole );

private:
	void	ShowTip			( int x, int y, int nType );
	void	ShowBar			( RECT* pRect, int nNow, int nHour );
	void	ShowColumn		( int nIndex );
	static void	GetHourResult	( CMagic* pMagic, int* pLevel, int* pExp, int* pNextExp );

public:
	enum { IDD = 686 };
	OBJID		m_idMagicType;
	OBJID		m_idPet;
	BOOL		m_bConceal;
	int			m_nBaseWidth;
	int			m_nColWidth;
	int			m_nColGap;
	int			m_nHeight;
	int			m_nColumns;
	int			m_nData100[EXESKILLBOOK_COLUMNS][2];
	int			m_nData120[EXESKILLBOOK_COLUMNS];
	int			m_nData130[EXESKILLBOOK_COLUMNS];
	DWORD		m_dwExeTime[EXESKILLBOOK_COLUMNS];
	CMyButton	m_BtnProgress4;
	CMyButton	m_BtnProgress3;
	CMyButton	m_BtnProgress2;
	CMyButton	m_BtnProgress1;
	CMyStatic	m_StaHour4;
	CMyStatic	m_StaHour3;
	CMyStatic	m_StaHour2;
	CMyStatic	m_StaHour1;
	CMyStatic	m_StaRole;
	CMyStatic	m_StaEudemon;
	CMyStatic	m_StaLevel4;
	CMyStatic	m_StaLevel3;
	CMyStatic	m_StaLevel2;
	CMyStatic	m_StaLevel1;
	CMyButton	m_BtnBook4;
	CMyButton	m_BtnBook3;
	CMyButton	m_BtnBook2;
	CMyButton	m_BtnBook1;
	CMyImage	m_ImgSkill;
	CMyButton	m_BtnConceal;
	CMyButton	m_BtnEnd;
	CMyButton	m_BtnChange;

	CMyButton*	m_pBtnProgress[EXESKILLBOOK_COLUMNS];
	CMyStatic*	m_pStaHour[EXESKILLBOOK_COLUMNS];
	CMyStatic*	m_pStaLevel[EXESKILLBOOK_COLUMNS];
	CMyButton*	m_pBtnBook[EXESKILLBOOK_COLUMNS];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnEnd();
	afx_msg void OnBtnConceal();
	afx_msg void OnBtnChange();
	afx_msg void OnBtnBook();
	DECLARE_MESSAGE_MAP()

	friend struct DlgExeSkillBookProbe ;
};

#endif
