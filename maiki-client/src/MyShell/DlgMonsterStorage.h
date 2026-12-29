#if !defined(AFX_DLGMONSTERSTORAGE_H__INCLUDED_)
#define AFX_DLGMONSTERSTORAGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "MyGrid.h"
#include "MySlider.h"
#include "DlgMonsterSkill.h"
#include "DlgMonsterDetail.h"
#include "DlgMonsterDetail2.h"

class CDlgMonsterStorage : public CMyDialog
{
public:
	CDlgMonsterStorage(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetMonsterList();
	void SetCurMonster(int nIndex);
	void ResetCurMonster();
	int  GetPickIndex();
	OBJID GetPickID();
	int  GetCurMonster()	{ return m_iCurMonster ; }
	void SetOpenMode(int nMode)	{ m_nOpenMode = nMode ; }

	int		m_nOpenMode;
	BYTE	m_btMode;
	CRect	m_rcRow[5];
	int		m_iCurMonster;
	int		m_nPage;
	int		m_nCurRow;
	OBJID	m_CurMonsterID;
	int		m_nPickIndex;
	BYTE	m_btSelectMask;
	CDlgMonsterSkill	m_DlgMonsterSkill;
	CDlgMonsterDetail	m_DlgMonsterDetail;
	CDlgMonsterDetail2	m_DlgMonsterDetail2;
private:
	CMyImage*	m_pImgHead[5];
	CMyEdit*	m_pEdtName[5];
	CMyImage*	m_pImgBg[5];
	CMyStatic*	m_pStaIdent[5];
	CMyStatic*	m_pStaLevel[5];
	CMyStatic*	m_pStaQuality[5];
	CMyImage*	m_pImgMood[5];
	CMyStatic*	m_pStaRebirth[5];
	CMyImage*	m_pImgRebirth[5];
	CMyImage*	m_pImgAffinity[5];
	CMyImage*	m_pImgCrown[5];
	CMyButton*	m_pBtnGetBack[5];
	CMyImage*	m_pImgCounsel[5];
	CMyImage*	m_pImgRefine[5];
public:
	enum { IDD = 434 };
	CMyImage	m_ImgRefine5;
	CMyImage	m_ImgRefine4;
	CMyImage	m_ImgRefine3;
	CMyImage	m_ImgRefine2;
	CMyImage	m_ImgRefine1;
	CMyImage	m_ImgCounsel5;
	CMyImage	m_ImgCounsel4;
	CMyImage	m_ImgCounsel3;
	CMyImage	m_ImgCounsel2;
	CMyImage	m_ImgCounsel1;
	CMyStatic	m_StaPageNum;
	CMyButton	m_BtnPrevPage;
	CMyButton	m_BtnNextPage;
	CMyImage	m_ImgBack2;
	CMyButton	m_BtnGetBack5;
	CMyButton	m_BtnGetBack4;
	CMyButton	m_BtnGetBack3;
	CMyButton	m_BtnGetBack2;
	CMyButton	m_BtnGetBack1;
	CMyImage	m_ImgCrown5;
	CMyImage	m_ImgCrown4;
	CMyImage	m_ImgCrown3;
	CMyImage	m_ImgCrown2;
	CMyImage	m_ImgCrown1;
	CMyImage	m_ImgAffinity5;
	CMyImage	m_ImgAffinity4;
	CMyImage	m_ImgAffinity3;
	CMyImage	m_ImgAffinity2;
	CMyImage	m_ImgAffinity1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyStatic	m_StaRebirth3;
	CMyStatic	m_StaRebirth2;
	CMyStatic	m_StaRebirth1;
	CMyStatic	m_StaRebirth4;
	CMyStatic	m_StaRebirth5;
	CMyImage	m_ImgRebirth1;
	CMyImage	m_ImgRebirth2;
	CMyImage	m_ImgRebirth3;
	CMyImage	m_ImgRebirth4;
	CMyImage	m_ImgRebirth5;
	CMyImage	m_ImgHead1;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgHead5;
	CMyImage	m_ImgMood1;
	CMyImage	m_ImgMood2;
	CMyImage	m_ImgMood3;
	CMyImage	m_ImgMood4;
	CMyImage	m_ImgMood5;
	CMyImage	m_ImgBg5;
	CMyImage	m_ImgBg4;
	CMyImage	m_ImgBg3;
	CMyImage	m_ImgBg2;
	CMyImage	m_ImgBg1;
	CMyEdit		m_EditMonster1;
	CMyEdit		m_EditMonster2;
	CMyEdit		m_EditMonster3;
	CMyEdit		m_EditMonster4;
	CMyEdit		m_EditMonster5;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaIdent1;
	CMyStatic	m_StaIdent2;
	CMyStatic	m_StaIdent3;
	CMyStatic	m_StaIdent4;
	CMyStatic	m_StaIdent5;
	CMyStatic	m_StaLevel1;
	CMyStatic	m_StaLevel2;
	CMyStatic	m_StaLevel3;
	CMyStatic	m_StaLevel4;
	CMyStatic	m_StaLevel5;
	CMyStatic	m_StaQuality1;
	CMyStatic	m_StaQuality2;
	CMyStatic	m_StaQuality3;
	CMyStatic	m_StaQuality4;
	CMyStatic	m_StaQuality5;
	CMyGrid		m_GriSkill;
	CMyCheck	m_ChkSkill;
	CMyCheck	m_ChkDetail;
	CMyButton	m_DropBtn;
	CMyCheck	m_ChkList;
	CMyButton	m_BtnHelp;
	CMyButton	m_CloseBtn;
	CMySlider	m_Slider;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void SelectMonster(int nRow);
	BOOL IsEvolved(int nIndex);
	BOOL IsRowValid(int nRow);
	void ShowSelect();
	BOOL IsAllEggs();
	void EnableRows(BYTE btEnable);
	void SetSkillGrid();
	void SetTitle(int nQuality, int nMode);
	void GetBack(int nIndex);

	virtual BOOL OnInitDialog();
	afx_msg void OnImgHead1();
	afx_msg void OnImgHead2();
	afx_msg void OnImgHead3();
	afx_msg void OnImgHead4();
	afx_msg void OnImgHead5();
	afx_msg void OnChkSkill();
	afx_msg void OnChkList();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDrop();
	afx_msg void OnChkDetail();
	afx_msg void OnBtnPagedown();
	afx_msg void OnBtnPageup();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnGetBack1();
	afx_msg void OnBtnGetBack2();
	afx_msg void OnBtnGetBack3();
	afx_msg void OnBtnGetBack4();
	afx_msg void OnBtnGetBack5();
	afx_msg void OnBtnNextPage();
	afx_msg void OnBtnPrevPage();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterStorageProbe ;
};

#endif
