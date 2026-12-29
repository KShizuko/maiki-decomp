#if !defined(AFX_DLGCORPSADBID_H__INCLUDED_)
#define AFX_DLGCORPSADBID_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include <stdlib.h>

inline int CorpsAdBidPrice ( const char* pszPrice )
{
	return ( int )_atoi64 ( pszPrice ) ;
}

inline int CorpsAdBidCheck ( int nPrice, DWORD dwMinBid, DWORD dwEmoney )
{
	if ( nPrice < ( int )dwMinBid )
		return 1 ;
	if ( dwEmoney < ( DWORD )nPrice )
		return 2 ;
	return 0 ;
}

class CDlgCorpsAdBid : public CMyDialog
{
public:
	CDlgCorpsAdBid(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void	SetInfo () ;

private:
	void	ClearInfo () ;
public:

	enum { IDD = 689 };
	CMyStatic	m_StaTip;
	CMyStatic	m_StaMinPrice;
	CMyStatic	m_StaPrice;
	CMyStatic	m_StaInfo;
	CMyEdit		m_EdtPrice;
	CMyEdit		m_EdtText;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnBid;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnBid();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()
};

#endif
