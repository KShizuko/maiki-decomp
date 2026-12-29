#if !defined(AFX_DLGGETAWARD_H__INCLUDED_)
#define AFX_DLGGETAWARD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <map>
#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "3DSimpleRole.h"

class CDlgGetAward : public CMyDialog
{
public:
	CDlgGetAward(CWnd* pParent = NULL);
	virtual BOOL Show();
	void DropItem( OBJID idItem );
private:
	void LoadAwardMask();
	BOOL TestAwardMask( int nType );

	OBJID		m_idItem;
	C3DSimpleRole	m_SimpleRole;
	int			m_nTurn;
	int			m_nRotate;
	BOOL		m_bItem;
	CPoint		m_RolePnt;
	std::map<int, int>	m_mapAwardMask;
	enum { IDD = 458 };
	CMyImage	m_ImgRole;
	CMyStatic	m_StaName;
	CMyStatic	m_StaType;
	CMyStatic	m_Sta2289;
	CMyStatic	m_Sta2292;
	CMyStatic	m_Sta2290;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnImgRole();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgGetAwardProbe ;
};

#endif
