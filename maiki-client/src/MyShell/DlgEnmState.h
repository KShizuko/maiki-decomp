#if !defined(AFX_DLGENMSTATE_H__CED952E6_768B_4945_88F5_8C93B1831769__INCLUDED_)
#define AFX_DLGENMSTATE_H__CED952E6_768B_4945_88F5_8C93B1831769__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyImage.h"
#include "MyStatic.h"
#include "MyButton.h"
#include <string>

class CDlgEnmState : public CMyDialog
{
public:
	void SetStuInfo(char* szName);
	int m_iShowMode;
	virtual BOOL Show();
	void SetEnemyNull( char* strName );
	void SetEnemyState( char* strFriendName,int mode );
	std::string GetName() { return m_strName; }
	void SetPage(int nPage);

	CDlgEnmState(CWnd* pParent = NULL);
private:
	OBJID				m_idEnemy ;
	int					m_nPage ;
	BOOL				m_bBless ;
	std::string			m_strTip ;
	std::string			m_strName ;
	int					m_nPageHeight ;
	enum { IDD = IDD_DIALOG_ENMSTATE };
	CMyStatic	m_Sta1943;
	CMyStatic	m_Sta1944;
	CMyStatic	m_Sta3076;
	CMyImage	m_Img1433;
	CMyStatic	m_Sta3075;
	CMyButton	m_Btn2507;
	CMyButton	m_Btn1432;
	CMyStatic	m_Sta1219;
	CMyStatic	m_Sta3074;
	CMyStatic	m_Sta1217;
	CMyStatic	m_Sta1940;
	CMyStatic	m_Sta1218;
	CMyStatic	m_Sta1941;
	CMyStatic	m_Sta1220;
	CMyStatic	m_Sta1942;
	CMyStatic	m_Sta1215;
	CMyStatic	m_Sta1939;
	CMyButton	m_Btn1431;
	CMyStatic	m_Sta1211;
	CMyStatic	m_Sta1212;
	CMyStatic	m_Sta1936;
	CMyStatic	m_Sta1935;
	CMyStatic	m_Sta3073;
	CMyStatic	m_Sta1937;
	CMyStatic	m_Sta1933;
	CMyStatic	m_Sta1209;
	CMyStatic	m_Sta1210;
	CMyStatic	m_Sta1934;
	CMyStatic	m_Sta1213;
	CMyStatic	m_Sta3071;
	CMyStatic	m_Sta1214;
	CMyStatic	m_Sta3072;
	CMyStatic	m_Sta1216;
	CMyStatic	m_Sta1938;
	CMyButton	m_BtnExamine;
	CMyImage	m_ImgBusinessTime;
	CMyButton	m_BtnBless;
	CMyStatic	m_Sta1931;
	CMyStatic	m_Sta1930;
	CMyStatic	m_Sta1929;
	CMyStatic	m_Sta1928;
	CMyStatic	m_Sta1927;
	CMyStatic	m_Sta1926;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnTrack;
	CMyStatic	m_StaNobility;
	CMyImage	m_EnmStateImaface;
	CMyStatic	m_Sta6;
	CMyStatic	m_Sta5;
	CMyStatic	m_Sta1;
	CMyStatic	m_Sta2;
	CMyStatic	m_Sta3;
	CMyStatic	m_Sta4;
	CMyStatic	m_Sta7;
	CMyButton	m_EnmStateBtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnEnmstateBtnClose();
	afx_msg void OnBtnTrack();
	afx_msg void OnBtnExamine();
	afx_msg void OnBtnGraduate();
	afx_msg void OnBtnTeacCkgx();
	afx_msg void OnBtnTeacKaichu();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEnmStateProbe ;
};

#endif
