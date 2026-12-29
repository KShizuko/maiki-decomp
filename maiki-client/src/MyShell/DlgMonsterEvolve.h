#if !defined(AFX_DLGMONSTEREVOLVE_H__CF218F5E_7B1A_4163_B84A_CC9ABECD0D8F__INCLUDED_)
#define AFX_DLGMONSTEREVOLVE_H__CF218F5E_7B1A_4163_B84A_CC9ABECD0D8F__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "myimage.h"
#include "MyGrid.h"
#include "3dsimplerole.h"

class CDlgMonsterEvolve : public CMyDialog
{
public:
	friend class CDlgMain;
	friend class CMyShellDlg;
	CPoint	m_BeforePnt;
	CPoint	m_AfterPnt;
	BOOL	m_bPreview;
	virtual BOOL Show();
	void SetEvoMode(int nMode);
	BOOL CheckEvoMonster(OBJID idMonster);
	void EvolveEudemonOk();
	void InsertMonster(OBJID idMonster);
	void SelectMonster(OBJID idMonster);
	CDlgMonsterEvolve(CWnd* pParent = NULL);

	enum { IDD = 366 };
	CMyStatic	m_StaMonsterName;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgAfterEvolve;
	CMyImage	m_ImgMonster;
	CMyButton	m_BtnEvolve;
	CMyButton	m_BtnView;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyGrid		m_GridStone;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	OBJID m_IdMonster;
	int   m_nEvoMode;
	OBJID m_idNpc;
	C3DSimpleRole m_3dPetEvoBefore;
	C3DSimpleRole m_3dPetEvoAfter;
	OBJID m_idTypeBefore;
	OBJID m_idTypeAfter;

	virtual BOOL OnInitDialog();
	public:
	afx_msg void OnBtnView();
	protected:
	afx_msg void OnBtnMonster();
	afx_msg void OnBtnEvolve();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnClose();
	afx_msg void OnDoubleclickedImgMonster();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterEvolveProbe ;
};

#endif
