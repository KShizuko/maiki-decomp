#if !defined(AFX_DLGGROUP_H__11D93147_8947_47E5_B993_3A2FE54D533E__INCLUDED_)
#define AFX_DLGGROUP_H__11D93147_8947_47E5_B993_3A2FE54D533E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
const	int	TEAM_MODE_NONE		=	0 ;
const	int	TEAM_MODE_LEADER	=	1 ;
const	int	TEAM_MODE_MEMBER	=	2 ;
#include <vector>
#include <string>
#include "MyDialog.h"
#include "MyImage.h"
#include "MyButton.h"
#include "MyProgress.h"
#include "MenuGroupInfo.h"

class CDlgGroup : public CMyDialog
{
public:
	void SetGroupContain();
	OBJID GetGroupImgID(int nIndex) {return m_PlayerID[nIndex];}
	void ShowTeamMemberPosition(int nIndex,CPoint posPosition);
	virtual BOOL Show ();
	virtual void BeforeClose ();
	virtual void AfterOpen ();
	CDlgGroup(CWnd* pParent = NULL);
	UINT		m_uTeamMode ;
	BYTE		m_btOwnerPos ;
	CRect		m_ImgRect[4] ;
	int			m_nSearchMode ;
	BOOL		m_bHideMembers ;
	std::vector<DWORD>	m_setData ;
	BYTE		m_btShowType ;
	CMenuGroupInfo	m_MenuGroupInfo ;
	DWORD		m_dwData0F40[8] ;
private:
	float		m_fFrameStep ;
	DWORD		m_dwLastShowTime ;
	OBJID		m_PlayerID[5] ;
	UINT		m_uFocusPlayer ;
	BYTE		m_btMenuIndex ;
	int			m_nPntX ;
	CMyImage*		m_pImgBack[4] ;
	CMyImage*		m_pImgFace[4] ;
	CMyImage*		m_pImgDock[4] ;
	CMyProgress*	m_pPrgHp[4] ;
	CMyImage*		m_pImgNobility[4] ;
	std::string		m_strNobility[4] ;
	DWORD			m_dwSearchTime ;
public:
	enum { IDD = IDD_DIALOG_GROUP };
	CMyButton		m_GroupBtnSearch ;
	CMyImage		m_Img3069 ;
	CMyImage		m_Img3068 ;
	CMyImage		m_Img3067 ;
	CMyImage		m_Img3066 ;
	CMyImage		m_Img1098 ;
	CMyImage		m_Img1097 ;
	CMyImage		m_Img1096 ;
	CMyImage		m_Img1095 ;
	CMyImage		m_Img1090 ;
	CMyImage		m_Img1094 ;
	CMyImage		m_Img1924 ;
	CMyImage		m_Img1923 ;
	CMyImage		m_Img1922 ;
	CMyImage		m_Img1921 ;
	CMyProgress		m_PrgHp4 ;
	CMyProgress		m_PrgHp3 ;
	CMyProgress		m_PrgHp2 ;
	CMyProgress		m_PrgHp1 ;
	CMyButton	m_GroupBtn5;
	CMyButton	m_GroupBtn3;
	CMyImage		m_GroupImg1 ;
	CMyImage		m_GroupImg2 ;
	CMyImage		m_GroupImg3 ;
	CMyImage		m_GroupImg4 ;
	CMyButton		m_GroupBtn1 ;
	CMyButton		m_GroupBtn2 ;
	CMyButton		m_GroupBtn4 ;
	CMyButton		m_GroupUnlayBtn ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	void SetFocusPlayer(int nIndex);
	OBJID GetMouseInMember();
	void TeamDismiss();
	void ShowMemberName();
	void ShowButtons();
	void SetButtonRgn();
	void ResetRgn();
	void SetShowType(BYTE btType);
	void ShowMemberMenu(BYTE btIndex);
	BYTE GetMenuIndex();

	virtual BOOL OnInitDialog();
	afx_msg void OnGroupBtn1();
	afx_msg void OnGroupBtn2();
	afx_msg void OnGroupChk3();
	afx_msg void OnGroupBtn4();
	afx_msg void OnGroupImg1();
	afx_msg void OnGroupImg2();
	afx_msg void OnGroupImg3();
	afx_msg void OnGroupImg4();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnGroupBtn5();
	afx_msg void OnGroupImg1DblClk();
	afx_msg void OnGroupImg2DblClk();
	afx_msg void OnGroupImg3DblClk();
	afx_msg void OnGroupImg4DblClk();
	afx_msg void OnGroupBtnSearch();
	DECLARE_MESSAGE_MAP()
protected:
	DWORD m_dwFocusTime;

	friend struct DlgGroupProbe ;
};

#endif
