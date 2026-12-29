#if !defined(AFX_DLGEXPBALL_H__INCLUDED_)
#define AFX_DLGEXPBALL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "3DSimpleRole.h"

class CDlgExpBall : public CMyDialog
{
public:
	CDlgExpBall(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetType( int nMode, int nData );
	BOOL DropItem( OBJID idItem );
	void SetExpResult();
	void SetTimes();
	void SetSpecialBall( int nSpecial );
	void DropBall( OBJID idItem );
private:
	void QueryExp();
	void ResetInfo();

	int			m_nPickTarget;
	int			m_nMode;
	BOOL		m_bTarget;
	BOOL		m_bBall;
	BOOL		m_bResult;
	OBJID		m_idBall;
	OBJID		m_idPet;
	C3DSimpleRole	m_SimpleRole;
	CPoint		m_RolePnt;
	__int64		m_i64Exp;
	int			m_nData120;
	BOOL		m_bSpecialBall;
	enum { IDD = 427 };
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnSwitch;
	CMyStatic	m_Sta2148;
	CMyStatic	m_StaBallExp;
	CMyStatic	m_Sta2153;
	CMyImage	m_ImgRole;
	CMyImage	m_ImgBall;
	CMyStatic	m_StaName;
	CMyStatic	m_StaResult;
	CMyStatic	m_Sta2150;
	CMyStatic	m_StaTimes;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnImgBall();
	afx_msg void OnImgRole();
	afx_msg void OnBtnSwitch();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgExpBallProbe ;
	friend class CMyShellDlg ;
};

#endif
