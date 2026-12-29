#if !defined(AFX_DLGEGGEXCHANGE_H__INCLUDED_)
#define AFX_DLGEGGEXCHANGE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "DlgDragHandle.h"

#include <string>
#include <vector>

typedef struct
{
	DWORD	dwData;
	OBJID	idType;
} EGG_CHOICE;
typedef std::vector<EGG_CHOICE>	VECTOR_EGGCHOICE;

class CDlgEggExchange : public CMyDialog
{
public:
	CDlgEggExchange(CWnd* pParent = NULL);

	virtual BOOL Show();

public:
	enum { IDD = 675 };
	CMyStatic	m_StaLine;
	CMyStatic	m_StaChoose;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnLocate2;
	CMyButton	m_BtnLocate1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	CDlgDragHandle	m_DlgDrag1;
	CDlgDragHandle	m_DlgDrag2;

	CRect		m_rcEggList;
	CRect		m_rcChoiceList;
	bool		m_bShowEggList;
	bool		m_bShowChoiceList;
	OBJID		m_idEgg;
	DWORD		m_dwChoiceData;
	OBJID		m_idChoiceType;
	int			m_nEggCol;
	int			m_nEggRow;
	int			m_nChoiceCol;
	int			m_nChoiceRow;
	int			m_nChoiceRows;
	DWORD		m_dwChangeCost;
	VECTOR_EGGCHOICE	m_setChoice[3];
	int			m_nDlgWidth;
	int			m_nDlgHeight;
	std::string	m_str1708;
	DWORD		m_dw1718;
	DWORD		m_dwCost;
	DWORD		m_dwEggCount;
	int			m_nMode;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	Reset			();
	bool	TestChoiceList	( bool bPick );
	bool	TestEggList		( bool bPick );
	void	ResetChoice		();
	void	BuildChoiceList	();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnCancel();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEggExchangeProbe ;
};

#endif
