#if !defined(AFX_DLGHEAD_H__C3B20335_4721_4C43_A307_BF077BD05714__INCLUDED_)
#define AFX_DLGHEAD_H__C3B20335_4721_4C43_A307_BF077BD05714__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "MyProgress.h"
#include "RoleEffect.h"
#include "3DRoleData.h"
#include "MyDialog.h"

class CDlgHead : public CMyDialog
{
public:
	virtual BOOL Show();
	CDlgHead(CWnd* pParent = NULL);
	void AddEffect ( const char* pszEffect, bool bEverPlay, bool bForce );
	void ClearEffect ( const char* pszEffect );
	void ResetLayout ();
	void ChangePkMode ( bool bLock );
	void AddSoulEffect ( BOOL bSecond );
private:
	GlobalVariableInfo*	m_pSpVar ;
	DWORD				m_dwWarnTime ;
	CRoleEffect			m_objEffect ;
	CRoleEffect			m_objEffectDanger ;
public:
	DWORD				m_dwPkLockTime ;
private:
	CRect				m_rcPk ;
	DWORD				m_dwDataB0 ;
	DWORD				m_dwLastLife ;
	BYTE				m_btAlert ;
	CRect				m_rcTitle ;
	BYTE				m_btDataCC ;
	BYTE				m_btDataCD ;
public:
	enum { IDD = IDD_DIALOG_HEAD };
	CMyStatic	m_Sta1882;
	CMyStatic	m_Sta1881;
	CMyProgress	m_PrgCounsellor;
	CMyButton	m_BtnCurse;
	CMyButton	m_BtnAutoPet;
	CMyButton	m_BtnBless;
	CMyStatic	m_StaSp;
	CMyStatic	m_StaMp;
	CMyStatic	m_StaHp;
	CMyStatic	m_StaLevel;
	CMyStatic	m_StaIconMask;
	CMyProgress	m_PrgSp;
	CMyProgress	m_PrgSp2;
	CMyProgress	m_PrgMp;
	CMyProgress	m_PrgHp;
	CMyCheck	m_ChkPk;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgHeadB;
	CMyStatic	m_Sta1880;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ShowPkTip ();
	void UpdateInfo ();
	CMyPos ScreenToShow ( int nX, int nY );

	virtual BOOL OnInitDialog();
	afx_msg void OnChkPk();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnAutoPet();
	DECLARE_MESSAGE_MAP()

	friend struct DlgHeadProbe ;
};

#endif
