#if !defined(AFX_DLGSYNNAME_H__INCLUDED_)
#define AFX_DLGSYNNAME_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyList.h"
#include <string>

class CDlgSynName : public CMyDialog
{
public:
	CDlgSynName(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetRank			( USHORT usRank );
	void	Reset			();
	USHORT		GetRank ()		{ return m_usRank ; }
	std::string	GetName ()		{ return m_strName ; }

public:
	enum { IDD = 522 };
	CMyStatic	m_StaCount;
	CMyStatic	m_StaPlace;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgMark8;
	CMyImage	m_ImgMark7;
	CMyImage	m_ImgMark6;
	CMyImage	m_ImgMark5;
	CMyImage	m_ImgMark4;
	CMyImage	m_ImgMark3;
	CMyImage	m_ImgMark2;
	CMyImage	m_ImgMark1;
	CMyImage	m_ImgMark9;
	CMyImage	m_ImgMark0;
	CMyButton	m_BtnReturn;
	CMyStatic	m_StaName;
	CMyStatic	m_StaGrade;
	CMyList		m_LstMember;
	CMyButton	m_BtnRefuse;
	CMyButton	m_BtnClose;

	DWORD		m_dwData24F4;
	OBJID		m_idMember;
	int			m_nSelIndex;
	USHORT		m_usRank;
	OBJID		m_idTarget;
	int			m_nMode;
	std::string	m_strName;
	bool		m_bList603;
	DWORD		m_dwData2520;
	CMyImage*	m_pImgMark[10];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnClose();
	afx_msg void OnBtnRefuse();
	afx_msg void OnBtnReturn();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSynNameProbe ;
};

#endif
