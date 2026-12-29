#if !defined(AFX_DLGCORPSAD_H__INCLUDED_)
#define AFX_DLGCORPSAD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include <string.h>

inline bool CorpsAdCanManage ( USHORT usRank )
{
	return usRank == 1000 || usRank == 990 || usRank == 920 ;
}

inline int CorpsAdButtonLeft ( const RECT& rect, int nNum )
{
	return ( rect.right - nNum * 100 - rect.left + 30 ) / 2 ;
}

class CDlgCorpsAd : public CMyDialog
{
public:
	CDlgCorpsAd(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	SetInfo () ;

private:
	void	ClearInfo () ;
	void	ArrangeButton ( int nNum ) ;
public:

	enum { IDD = 688 };
	CMyStatic	m_StaInfo;
	CMyEdit		m_EdtText;
	CMyButton	m_BtnAmend;
	CMyButton	m_BtnIncome;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnBid;

	CMyButton*	m_pBtnShow[4] ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBid();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnIncome();
	afx_msg void OnBtnAmend();
	DECLARE_MESSAGE_MAP()
};

#endif
