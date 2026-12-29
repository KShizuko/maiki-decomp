#if !defined(AFX_DLGCORPSADBOARD_H__INCLUDED_)
#define AFX_DLGCORPSADBOARD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"

inline void CorpsAdBoardText ( char (&szText)[512], int nState, const std::string& strText, const std::string& strName )
{
	memset ( szText, 0, sizeof ( szText ) ) ;
	if ( nState == 2 )
	{
		if ( strText.size () > 0 && strName.size () > 0 )
			sprintf ( szText, "%s : %s", strName.c_str (), strText.c_str () ) ;
		else
			strncpy ( szText, strText.c_str (), 511 ) ;
	}
}

class CDlgCorpsAdBoard : public CMyDialog
{
public:
	CDlgCorpsAdBoard(CWnd* pParent = NULL);

	BOOL	Show ( int nX, int nY ) ;
	void	SetAd ( OBJID idAd, int nState, const std::string& strText ) ;

	enum { IDD = 694 };
	CMyStatic	m_StaText;
	CMyButton	m_BtnDetail;

	OBJID		m_idAd;
	int			m_nState;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDetail();
	DECLARE_MESSAGE_MAP()
};

#endif
