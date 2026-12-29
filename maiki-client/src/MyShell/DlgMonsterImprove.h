#if !defined(AFX_DLGMONSTERIMPROVE_H__0A156A3E_2170_4F26_9832_8E8E9F1B5E3C__INCLUDED_)
#define AFX_DLGMONSTERIMPROVE_H__0A156A3E_2170_4F26_9832_8E8E9F1B5E3C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyStatic.h"

class CDlgMonsterImprove : public CMyDialog
{
public:
	void SetPickUpMonsterId(OBJID idMonster);
	OBJID GetSoulStoneID();
	void InsertMonster(OBJID idMonster);
	void SetDlgMode(int nMode);
	virtual BOOL Show();
	CDlgMonsterImprove(CWnd* pParent = NULL);

	enum { IDD = 341 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnCancel;
	CMyStatic	m_StaNpcInfo;
	CMyImage	m_ImgSoulStone;
	CMyImage	m_ImgNpcFace;
	CMyImage	m_ImgMonster;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnAliveImp;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	DWORD m_dwNpcFace;
	int m_nDlgMode;
	OBJID m_IdMonster;
	OBJID m_IdSoulStone;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnAliveimp();
	afx_msg void OnBtnClose();
	afx_msg void OnImgMonster();
	afx_msg void OnImgSoulstone();
	afx_msg void OnDoubleclickedImgMonster();
	afx_msg void OnDoubleclickedImgSoulstone();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
private:
	int m_nIconRealID;

	friend struct DlgMonsterImproveProbe ;
};

#endif
