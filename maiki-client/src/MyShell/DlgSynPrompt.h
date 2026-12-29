#if !defined(AFX_DLGSYNPROMPT_H__INCLUDED_)
#define AFX_DLGSYNPROMPT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

class CDlgSynPrompt : public CMyDialog
{
public:
	CDlgSynPrompt(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetPrompt		( int nType, int nIndex );
	void	RefreshNext		();
	void	ResetCheckIn	();

protected:
	void	Reset			();

public:
	enum { IDD = 515 };
	CMyStatic	m_StaTip8;
	CMyStatic	m_StaTip7;
	CMyStatic	m_StaTip6;
	CMyStatic	m_StaTip5;
	CMyStatic	m_StaTip4;
	CMyStatic	m_StaTip3;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTip1;
	CMyStatic	m_StaTip0;
	CMyButton	m_BtnOpen8;
	CMyButton	m_BtnOpen7;
	CMyButton	m_BtnOpen6;
	CMyButton	m_BtnOpen5;
	CMyButton	m_BtnOpen4;
	CMyButton	m_BtnOpen3;
	CMyButton	m_BtnOpen2;
	CMyButton	m_BtnOpen1;
	CMyButton	m_BtnOpen0;
	CMyButton	m_BtnNext8;
	CMyButton	m_BtnNext7;
	CMyButton	m_BtnNext6;
	CMyButton	m_BtnNext5;
	CMyButton	m_BtnNext4;
	CMyButton	m_BtnNext3;
	CMyButton	m_BtnNext2;
	CMyButton	m_BtnNext1;
	CMyButton	m_BtnNext0;
	CMyButton	m_BtnMore8;
	CMyButton	m_BtnMore7;
	CMyButton	m_BtnMore6;
	CMyButton	m_BtnMore5;
	CMyButton	m_BtnMore4;
	CMyButton	m_BtnMore3;
	CMyButton	m_BtnMore2;
	CMyButton	m_BtnMore1;
	CMyButton	m_BtnMore0;
	CMyButton	m_BtnClose8;
	CMyButton	m_BtnClose7;
	CMyButton	m_BtnClose6;
	CMyButton	m_BtnClose5;
	CMyButton	m_BtnClose4;
	CMyButton	m_BtnClose3;
	CMyButton	m_BtnClose2;
	CMyButton	m_BtnClose1;
	CMyButton	m_BtnClose0;

	CMyStatic*	m_pStaTip[9];
	CMyButton*	m_pBtnClose[9];
	CMyButton*	m_pBtnNext[9];
	CMyButton*	m_pBtnOpen[9];
	CMyButton*	m_pBtnMore[9];
	OBJID		m_idItem;
	int			m_nType;
	DWORD		m_dwPeriod;
	DWORD		m_dwTime;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSynPromptProbe ;
};

#endif
