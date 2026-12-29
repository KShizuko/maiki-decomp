#if !defined(AFX_DLGMONSTERNPC_H__97BCF4F2_78B9_4B26_B543_F9F280E9B4D1__INCLUDED_)
#define AFX_DLGMONSTERNPC_H__97BCF4F2_78B9_4B26_B543_F9F280E9B4D1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"

class CDlgMonsterNpc : public CMyDialog
{
public:

	enum { IDD = IDD_DIALOG_MONSTERNPC };
	CMyButton	m_BtnOpenHatch;
	CMyButton	m_BtnOpenDepot;
	CMyButton	m_BtnImprove;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnAlive;

protected:
	OBJID m_IdNpc;

	afx_msg void OnBtnClose();
	afx_msg void OnBtnAlive();
	afx_msg void OnBtnImprove();
	afx_msg void OnBtnOpendepot();
	afx_msg void OnBtnOpenhatch();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterNpcProbe ;
};

#endif
