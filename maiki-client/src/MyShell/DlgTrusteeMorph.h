#if !defined(AFX_DLGTRUSTEEMORPH_H__INCLUDED_)
#define AFX_DLGTRUSTEEMORPH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "3DSimpleRole.h"

class CDlgTrusteeMorph : public CMyDialog
{
public:
	CDlgTrusteeMorph(CWnd* pParent = NULL);

	void	Reset		() ;
	void	Refresh		() ;
	void	ClearWait	() ;

	int		GetMode		()	{ return 0 ; }
	BOOL	IsClover	()	{ return m_bClover != 0 ; }
	DWORD	GetLimit	()	{ return m_dwLimit ; }
	DWORD	GetScore	()	{ return m_dwScore ; }
	DWORD	GetLuck		()	{ return m_dwLuck ; }
	DWORD	GetData226C	()	{ return m_dwData226C ; }
	OBJID	GetItemID	()	{ return m_idItem ; }


protected:
	void	ShowTime	() ;

public:
	enum { IDD = 482 };
	CMyStatic	m_StaStonePlus;
	CMyStatic	m_StaClover;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTrustee;
	CMyStatic	m_StaNeedScore;
	CMyStatic	m_StaMainScore;
	CMyStatic	m_StaStone;
	CMyStatic	m_StaMorphCount;
	CMyStatic	m_StaName;
	CMyStatic	m_StaBg;
	CMyStatic	m_StaUsedScore;
	CMyButton	m_BtnMorph;
	CMyButton	m_BtnClover;
	CMyButton	m_BtnLocate;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnRetake;
	CMyButton	m_BtnContinue;
	CMyButton	m_BtnClose;

protected:
	C3DSimpleRole	m_SimpleRole ;
	OBJID		m_idItem ;
	BOOL		m_bClover ;
	BOOL		m_bTrusteed ;
	DWORD		m_dwLimit ;
	DWORD		m_dwScore ;
	DWORD		m_dwLuck ;
	DWORD		m_dwData226C ;
public:
	BOOL	m_bWaitResult ;
	DWORD	m_dwSelLimit ;
protected:

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
public:
	virtual BOOL Show () ;

protected:

	afx_msg void OnBtnRetake();
	afx_msg void OnBtnContinue();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClover();
	afx_msg void OnBtnMorph();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTrusteeMorphProbe ;
};

#endif
