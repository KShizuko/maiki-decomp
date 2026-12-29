#if !defined(AFX_MENUGROUP_H__07ED8FDF_E009_4EA8_9A33_BDAA228D7F2A__INCLUDED_)
#define AFX_MENUGROUP_H__07ED8FDF_E009_4EA8_9A33_BDAA228D7F2A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"

#include "MyCheck.h"
#include "MyButton.h"
#include "MyStatic.h"
const int MENU_GROUP_CLICK = 5000 ;
const int GEAR_CLICK	=	MENU_GROUP_CLICK + 1 ;
const int MONEY_CLICK	=	MENU_GROUP_CLICK + 2 ;
const int ITEM_CLICK	=	MENU_GROUP_CLICK + 3 ;
const int JOIN_CLICK	=	MENU_GROUP_CLICK + 4 ;
const int OTHER_CLICK	=	MENU_GROUP_CLICK + 5 ;

class CMenuGroup : public CMyDialog
{
public:
	void SetParentWnd ( CWnd* pParentWnd);
	void Show(int x, int y);
	CMenuGroup(CWnd* pParent = NULL);
	void SetEnable ( bool bEnable );

	BOOL				m_bCreate ;
private:
	CWnd*				m_ParentWnd ;
public:
	enum { IDD = IDD_MENU_GROUP };
	CMyStatic	m_StaOther;
	CMyCheck	m_GroupChkOther;
	CMyStatic	m_StaGem;
	CMyStatic	m_StaMoney;
	CMyStatic	m_StaEquip;
	CMyStatic	m_StaEudemon;
	CMyCheck	m_GroupChkJoin;
	CMyCheck	m_GroupChkStop;
	CMyCheck	m_GroupChkMoney;
	CMyCheck	m_GroupChkItem;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnGroupChkStop();
	afx_msg void OnGroupChkMoney();
	afx_msg void OnGroupChkItem();
	afx_msg void OnGroupChkJion();
	afx_msg void OnGroupChkOther();
	DECLARE_MESSAGE_MAP()

	friend struct MenuGroupProbe ;
};

#endif
