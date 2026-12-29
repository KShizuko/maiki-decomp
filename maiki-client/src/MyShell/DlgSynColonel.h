#if !defined(AFX_DLGSYNCOLONEL_H__INCLUDED_)
#define AFX_DLGSYNCOLONEL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MyImage.h"

class CDlgSynColonel : public CMyDialog
{
public:
	CDlgSynColonel(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh			();
	void	SetRank			();

protected:
	void	Reset			();
	void	SelectCheck		( int nIndex );
	USHORT	GetAssistRank	();
	bool	CheckMember		();

public:
	enum { IDD = 521 };
	CMyImage	m_ImgFull;
	CMyCheck	m_ChkAssist;
	CMyCheck	m_ChkFavorite;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaFavorite;
	CMyStatic	m_StaName;
	CMyStatic	m_StaDesc1;
	CMyStatic	m_StaAssist;
	CMyButton	m_BtnRefuse;
	CMyButton	m_BtnProbe;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnCancel;

	CMyCheck*	m_pChk[2];
	USHORT		m_usRank;
	OBJID		m_idMember;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnChkAssist();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnConfirm();
	afx_msg void OnBtnProbe();
	afx_msg void OnBtnRefuse();
	afx_msg void OnChkFavorite();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSynColonelProbe ;
};

#endif
