#if !defined(AFX_DLGADEDIT_H__INCLUDED_)
#define AFX_DLGADEDIT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include <string>

const int	ADEDIT_TEXT_MAX			= 80 ;
const int	ADEDIT_MARKED_MAX		= 250 ;

class CDlgAdEdit : public CMyDialog
{
public:
	CDlgAdEdit(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	const char*	GetSendText	();
	void		InsertFace	( int nFace );
	bool		AddName		( const char* pszName );

protected:
	void		SendText	( const char* pszText );
	void		SetTip		( const char* pszTip );
	bool		CheckOneName( const char* pszText );

	std::string		m_strText ;
	std::string		m_strSend ;
	int				m_nNameCount ;
public:
	enum { IDD = 672 };
	CMyStatic	m_StaTip;
	CMyEdit		m_EditText;
	CMyButton	m_BtnFace;
	CMyButton	m_BtnEnemy;
	CMyButton	m_BtnBoothNum;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnFace();
	afx_msg void OnBtnEnemy();
	afx_msg void OnBtnBoothNum();
	DECLARE_MESSAGE_MAP()

	friend struct DlgAdEditProbe ;
};

#endif
