#if !defined(AFX_DLGPATHFIND_H__INCLUDED_)
#define AFX_DLGPATHFIND_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include <string>
#include <vector>
#include "3DRoleDataEx.h"

struct PATH_MENU_ITEM
{
	RECT				rc ;
	MapDestinationInfo	info ;
};

class CDlgPathFind : public CMyDialog
{
public:
	CDlgPathFind(CWnd* pParent = NULL);
	virtual ~CDlgPathFind();

	virtual BOOL Show();

protected:
	void	ShowMenu	() ;
	void	ShowSubMenu	() ;
	void	ShowTip		() ;
	void	ShowItems	( std::vector<PATH_MENU_ITEM>& setItem ) ;
	void	ShowBottom	( int x, int y ) ;
	void	OpenSubMenu	( DWORD idParent, int x, int y ) ;
	void	LoadMenu	( OBJID idMap ) ;

	BOOL						m_bTipShow ;
	std::string					m_strTip ;
	int							m_nTipX ;
	int							m_nTipY ;
	BOOL						m_bPressed ;
	BOOL						m_bNone ;
	DWORD						m_idSubParent ;
	OBJID						m_idMap ;
	DWORD						m_dwHoverTime ;
public:
	int							m_nDestX ;
	int							m_nDestY ;
	std::string					m_strDest ;
protected:
	RECT						m_rcRgn ;
	std::vector<PATH_MENU_ITEM>	m_setMenu ;
	std::vector<PATH_MENU_ITEM>	m_setSubMenu ;
	PATH_MENU_ITEM				m_itemData158 ;

public:
	enum { IDD = 477 };
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyStatic	m_StaTitle;
	CMyImage	m_ImgAnchor;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnClose();
	afx_msg void OnCaptureChanged(CWnd* pWnd);
	DECLARE_MESSAGE_MAP()

	friend struct DlgPathFindProbe ;
};

#endif
