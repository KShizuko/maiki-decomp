#if !defined(AFX_DLGNOBILITYTOP_H__INCLUDED_)
#define AFX_DLGNOBILITYTOP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

const int	NOBILITYTOP_LINES	= 5 ;

class CDlgNobilityTop : public CMyDialog
{
public:
	virtual BOOL Show();
	void Refresh();
	CDlgNobilityTop(CWnd* pParent = NULL);

	enum { IDD = 637 };
	CMyStatic	m_StaMoney5;
	CMyStatic	m_StaMoney4;
	CMyStatic	m_StaMoney3;
	CMyStatic	m_StaMoney2;
	CMyStatic	m_StaMoney1;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaPos5;
	CMyStatic	m_StaPos4;
	CMyStatic	m_StaPos3;
	CMyStatic	m_StaPos2;
	CMyStatic	m_StaPos1;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyImage	m_ImgChaw5;
	CMyImage	m_ImgChaw4;
	CMyImage	m_ImgChaw3;
	CMyImage	m_ImgChaw2;
	CMyImage	m_ImgChaw1;
	CMyButton	m_BtnMore;
	CMyStatic*	m_pStaPos[NOBILITYTOP_LINES];
	CMyImage*	m_pImgChaw[NOBILITYTOP_LINES];
	CMyStatic*	m_pStaName[NOBILITYTOP_LINES];
	CMyStatic*	m_pStaMoney[NOBILITYTOP_LINES];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void ClearList();

	afx_msg void OnBtnMore();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNobilityTopProbe ;
};

#endif
