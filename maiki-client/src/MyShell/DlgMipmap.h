#if !defined(AFX_DLGMIPMAP_H__89EA4D28_B9C6_41BA_911C_F2B753893F6B__INCLUDED_)
#define AFX_DLGMIPMAP_H__89EA4D28_B9C6_41BA_911C_F2B753893F6B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"

class CDlgMipmap : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgMipmap(CWnd* pParent = NULL);
private:
	OBJID				m_MapID ;
public:
	void OpenBigmap();
	void EnableAlcBtn(bool bEnable);
	void SetAlcMode(bool bThing);
	void SetCastleText(const char* pszText);
	enum { IDD = IDD_DIALOG_MIPMAP };
	CMyStatic	m_StaTime;
	CMyButton	m_BtnExePeople;
	CMyButton	m_BtnExeCarryMaster;
	CMyStatic	m_StaCastle;
	CMyButton	m_BtnAlc;
	CMyButton	m_BtnAutoPath;
	CMyButton	m_BtnViewchg;
	CMyButton	m_BtnBigout;
	CMyStatic	m_StaPosy;
	CMyStatic	m_StaPosx;
	CMyStatic	m_StaName;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	int m_iMipmapmode;
	int m_nPathMode;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnViewchg();
	afx_msg void OnBtnBigout();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnAutoPath();
	afx_msg void OnBtnAlc();
	afx_msg void OnBtnExeCarryMaster();
	afx_msg void OnBtnExePeople();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMipmapProbe ;
};

#endif
