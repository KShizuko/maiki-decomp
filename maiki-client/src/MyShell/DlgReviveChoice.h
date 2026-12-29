#if !defined(AFX_DLGREVIVECHOICE_H__INCLUDED_)
#define AFX_DLGREVIVECHOICE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

enum
{
	REVIVECHOICE_HERO	= 0,
	REVIVECHOICE_PET	= 1,
};

class CDlgReviveChoice : public CMyDialog
{
public:
	virtual BOOL Show();
	void Open(int nState, OBJID idItem);
	CDlgReviveChoice(CWnd* pParent = NULL);

	enum { IDD = 620 };
	CMyStatic	m_StaTip;
	CMyButton	m_BtnRevive;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnWait;
	OBJID		m_idDeadPet ;
	OBJID		m_idSubstitute ;
	int			m_nState ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void ResetInfo();
	bool FindSubstitute(OBJID* pidItem);
	bool FindReviveItem(OBJID* pidItem);

	afx_msg void OnBtnWait();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnRevive();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgReviveChoiceProbe ;
};

#endif
