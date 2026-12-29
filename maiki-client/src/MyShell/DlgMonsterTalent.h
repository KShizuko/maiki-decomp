#if !defined(AFX_DLGMONSTERTALENT_H__INCLUDED_)
#define AFX_DLGMONSTERTALENT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyGrid.h"

class CDlgMonsterTalent : public CMyDialog
{
public:
	CDlgMonsterTalent(CWnd* pParent = NULL);
	virtual BOOL Show();
	OBJID GetMonster()	{return m_idItem;}
	void SetMonster(OBJID idItem);
	void OnTalentCoolDown(OBJID idPet, DWORD dwKey);

	OBJID	m_idItem;

	enum { IDD = 445 };
	CMyGrid		m_GriSkill;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
