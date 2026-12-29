#if !defined(AFX_DLGMERCENARYMISSION_H__INCLUDED_)
#define AFX_DLGMERCENARYMISSION_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "MyDialog.h"
#include "MyButton.h"
#include "MySlider.h"
#include "MyStatic.h"

struct MISSION_INFO
{
	int							nTextLine ;
	int							nAwardLine ;
	std::string					strName ;
	std::string					strOrder ;
	std::string					strRankPic ;
	std::vector<std::string>	setLine ;
	std::vector<DWORD>			setAward ;
};

class CDlgMercenaryMission : public CMyDialog
{
public:
	CDlgMercenaryMission(CWnd* pParent = NULL);
private:
	CPoint				m_ptMouse ;
	char				m_szMouse[132] ;
	int					m_nMissionHeight ;
	int					m_nScrollLine ;
	int					m_nCurMission ;
	enum { IDD = 404 };
	CMySlider	m_Slider;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaTitle;
	std::vector<MISSION_INFO*>	m_setMission ;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void LoadMission();

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMercenaryMissionProbe ;
};

#endif
