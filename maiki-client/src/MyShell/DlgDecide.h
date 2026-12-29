#if !defined(AFX_DLGDECIDE_H__INCLUDED_)
#define AFX_DLGDECIDE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include <vector>
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "RoleEffect.h"

struct DECIDE_KEYWORD
{
	char	szText[64] ;
	DWORD	dwColor ;
};

class CDlgDecide : public CMyDialog
{
public:
	CDlgDecide(CWnd* pParent = NULL);
	virtual BOOL Show();
	void SetInfo(int nType, const char* pszText, DWORD dwData, int nFlag);
private:
	int			m_nType;
	int			m_nFlag;
	char		m_szText[256];
	DWORD		m_dwEndTime;
	DWORD		m_dwData;
	CRoleEffect	m_objEffect;
	BOOL		m_bAgreeFocus;
	BOOL		m_bRefuseFocus;
	std::vector<DECIDE_KEYWORD>	m_setKeyword;
	char		m_szName[256];
	char		m_szSynName[256];

public:
	enum { IDD = 421 };
	CMyImage	m_ImgFamily4;
	CMyImage	m_ImgFamily3;
	CMyImage	m_ImgFamily2;
	CMyImage	m_ImgFamily1;
	CMyImage	m_ImgCombat4;
	CMyImage	m_ImgCombat3;
	CMyImage	m_ImgCombat2;
	CMyImage	m_ImgCombat1;
	CMyStatic	m_StaText;
	CMyImage	m_ImgTradeC;
	CMyImage	m_ImgTradeB;
	CMyImage	m_ImgTradeA;
	CMyImage	m_ImgTeamB2;
	CMyImage	m_ImgTeamB1;
	CMyImage	m_ImgTeamA3;
	CMyImage	m_ImgTeamA2;
	CMyImage	m_ImgTeamA1;
	CMyImage	m_ImgTeacherB2;
	CMyImage	m_ImgTeacherB1;
	CMyImage	m_ImgTeacherA3;
	CMyImage	m_ImgTeacherA2;
	CMyImage	m_ImgTeacherA1;
	CMyImage	m_ImgSynB3;
	CMyImage	m_ImgSynB2;
	CMyImage	m_ImgSynB1;
	CMyImage	m_ImgSynA3;
	CMyImage	m_ImgSynA2;
	CMyImage	m_ImgSynA1;
	CMyImage	m_ImgMarryB2;
	CMyImage	m_ImgMarryB1;
	CMyImage	m_ImgMarryA2;
	CMyImage	m_ImgMarryA1;
	CMyImage	m_ImgFriend;
	CMyButton	m_BtnMarryRefuse;
	CMyButton	m_BtnMarryAgree;
	CMyButton	m_BtnRefuse;
	CMyButton	m_BtnAgree;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ShowType(int nType);
	void	EnableImages(int nType, BOOL bEnable);
	void	HideImages();
	void	AddKeyword(const char* pszText, DWORD dwColor);
	int		ShowTextMLine(int nPosX, int nPosY, const char* pszText, int nLineWidth, int nFontSize, DWORD dwColor);

	afx_msg void OnBtnAgree();
	afx_msg void OnBtnMarryAgree();
	afx_msg void OnBtnMarryRefuse();
	afx_msg void OnBtnRefuse();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgDecideProbe ;
};

#endif
