#if !defined(AFX_DLGMONSTERMORPHRESULT_H__INCLUDED_)
#define AFX_DLGMONSTERMORPHRESULT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "3dsimplerole.h"

class CDlgMonsterMorphResult : public CMyDialog
{
public:
	CDlgMonsterMorphResult(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetResult(int nMode, BOOL bSuccess, int nLevel, int nQuality, int nStone, CString strStone, int nLuck, OBJID idMain,
				   OBJID idMinor, int nRebirth, BOOL bPackage, int nPackageLevel);
	void ClearResult();
	void SetStarEffect(BOOL bOn);

	int		m_nLevel;
	int		m_nQuality;
	int		m_nLuck;
	BYTE	m_btData6C;
	CString	m_strStone;
	OBJID	m_idMain;
	OBJID	m_idMinor;
	CPoint	m_posRole;
	CPoint	m_posText;
	int		m_nStone;
	BOOL	m_bResult;
	BOOL	m_bSuccess;
	BOOL	m_bPackage;
	BOOL	m_bStarEffect;
	int		m_nMode;
	int		m_nRebirth;
	int		m_nPackageLevel;
	C3DSimpleRole m_3dRole;

	enum { IDD = 418 };
	CMyStatic	m_StaSuccess;
	CMyStatic	m_StaMain;
	CMyStatic	m_StaName;
	CMyStatic	m_StaInfo;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaHead;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterMorphResultProbe ;
};

#endif
