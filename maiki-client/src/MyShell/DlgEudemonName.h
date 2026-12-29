#if !defined(AFX_DLGEUDEMONNAME_H__INCLUDED_)
#define AFX_DLGEUDEMONNAME_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "MyButton.h"
#include "3DSimpleRole.h"

class CDlgEudemonName : public CMyDialog
{
public:
	CDlgEudemonName(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	SetMsg		( const char* pszMsg, int nType );
	void	HideNames	();
	void	SetResult	( int nIndex, int nResult );

private:
	void	Reset		();
	void	ShowBg		( int x, int y, int nAlpha );

public:
	enum { IDD = 678 };
	C3DSimpleRole	m_SimpleRole;
	DWORD		m_dwPetType;
	DWORD		m_dwMsgTime;
	DWORD		m_dwMsgColor;
	DWORD		m_dwHideTime;
	int			m_nResult[2];
	int			m_nMsgType;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaMsg;
	CMyImage	m_ImgEud2;
	CMyImage	m_ImgEud1;
	CMyImage	m_ImgBg;
	CMyEdit		m_EdtName2;
	CMyEdit		m_EdtName1;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnNoName;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnNoName();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudemonNameProbe ;
};

#endif
