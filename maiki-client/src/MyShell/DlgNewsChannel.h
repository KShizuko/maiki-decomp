#if !defined(AFX_DLGNEWSCHANNEL_H__INCLUDED_)
#define AFX_DLGNEWSCHANNEL_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyCheck.h"
#include "MyButton.h"

class CDlgNewsChannel : public CMyDialog
{
public:
	CDlgNewsChannel(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	ResetChannel	();
	void	SetShowNews		( BOOL bShow );
	int		GetChannel		( UINT uIndex );
	void	SetChannel		( int nIndex, int nValue );
	BOOL	IsAnyChannel	();

protected:
	void	OnChkChannel	( int nIndex );
	void	SetCheckPointer	();
	void	SetStaticPointer();
	void	LoadChecks		();
	void	SaveChecks		();
	void	SetChannelNames	();

public:
	CMyCheck*	m_pChkChannel[30];
	CMyStatic*	m_pStaChannel[30];
	int			m_nChannel[30];
	BOOL		m_bShowNews;

	enum { IDD = 599 };
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaAllLabel;
	CMyStatic	m_StaHideLabel;
	CMyCheck	m_ChkAll;
	CMyCheck	m_ChkHide;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaChannel1;
	CMyStatic	m_StaChannel2;
	CMyStatic	m_StaChannel3;
	CMyStatic	m_StaChannel4;
	CMyStatic	m_StaChannel5;
	CMyStatic	m_StaChannel6;
	CMyStatic	m_StaChannel7;
	CMyStatic	m_StaChannel8;
	CMyStatic	m_StaChannel9;
	CMyStatic	m_StaChannel10;
	CMyStatic	m_StaChannel11;
	CMyStatic	m_StaChannel12;
	CMyStatic	m_StaChannel13;
	CMyStatic	m_StaChannel14;
	CMyStatic	m_StaChannel15;
	CMyStatic	m_StaChannel16;
	CMyStatic	m_StaChannel17;
	CMyStatic	m_StaChannel18;
	CMyStatic	m_StaChannel19;
	CMyStatic	m_StaChannel20;
	CMyStatic	m_StaChannel21;
	CMyStatic	m_StaChannel22;
	CMyStatic	m_StaChannel23;
	CMyStatic	m_StaChannel24;
	CMyStatic	m_StaChannel25;
	CMyStatic	m_StaChannel26;
	CMyStatic	m_StaChannel27;
	CMyStatic	m_StaChannel28;
	CMyStatic	m_StaChannel29;
	CMyStatic	m_StaChannel30;
	CMyCheck	m_ChkChannel9;
	CMyCheck	m_ChkChannel8;
	CMyCheck	m_ChkChannel7;
	CMyCheck	m_ChkChannel6;
	CMyCheck	m_ChkChannel5;
	CMyCheck	m_ChkChannel4;
	CMyCheck	m_ChkChannel30;
	CMyCheck	m_ChkChannel3;
	CMyCheck	m_ChkChannel29;
	CMyCheck	m_ChkChannel28;
	CMyCheck	m_ChkChannel27;
	CMyCheck	m_ChkChannel26;
	CMyCheck	m_ChkChannel25;
	CMyCheck	m_ChkChannel24;
	CMyCheck	m_ChkChannel23;
	CMyCheck	m_ChkChannel22;
	CMyCheck	m_ChkChannel21;
	CMyCheck	m_ChkChannel20;
	CMyCheck	m_ChkChannel2;
	CMyCheck	m_ChkChannel19;
	CMyCheck	m_ChkChannel18;
	CMyCheck	m_ChkChannel17;
	CMyCheck	m_ChkChannel16;
	CMyCheck	m_ChkChannel15;
	CMyCheck	m_ChkChannel14;
	CMyCheck	m_ChkChannel13;
	CMyCheck	m_ChkChannel12;
	CMyCheck	m_ChkChannel11;
	CMyCheck	m_ChkChannel10;
	CMyCheck	m_ChkChannel1;
	CMyButton	m_BtnConfirm;
	CMyButton	m_BtnCancel;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnConfirm();
	afx_msg void OnChkAll();
	afx_msg void OnChkHide();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNewsChannelProbe ;
};

#endif
