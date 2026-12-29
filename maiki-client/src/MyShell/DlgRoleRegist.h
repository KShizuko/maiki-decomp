#if !defined(MK_DLGROLEREGIST_H__INCLUDED_)
#define MK_DLGROLEREGIST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"

class CFlashStandIn ;

class CDlgRoleRegist : public CMyDialog
{
public:
	CDlgRoleRegist(CWnd* pParent = NULL);
	virtual ~CDlgRoleRegist();

	void	SetRoleType ( int nRoleType ) ;
	void	SetExit () ;
	void	SetAcnAndPsw ( const char* pszAccount, const char* pszPassword ) ;
	void	SetLoginError ( const char* pszError ) ;
	void	RegSuccess () ;

	static BOOL	GetRoleProfession ( int nRoleType, USHORT& usProfession )
	{
		switch ( nRoleType )
		{
		case 1:
		case 2:
			usProfession = 10 ;
			return true ;
		case 3:
		case 4:
			usProfession = 20 ;
			return true ;
		case 5:
		case 6:
			usProfession = 30 ;
			return true ;
		default:
			return false ;
		}
	}

private:
	char			m_szName[128];
	DWORD			m_dwLook;
	int				m_nRoleType;
	char			m_szAccount[128];
	char			m_szPassword[256];
	CFlashStandIn*	m_pFlash;

public:
	enum { IDD = 409 };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	RoleRegister () ;

	afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnFSCommand(LPCTSTR command, LPCTSTR args);
	DECLARE_MESSAGE_MAP()
	DECLARE_EVENTSINK_MAP()

	friend struct DlgRoleRegistProbe ;
};

#endif
