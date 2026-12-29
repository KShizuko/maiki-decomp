#if !defined(AFX_DLGTUTOR_H__INCLUDED_)
#define AFX_DLGTUTOR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MyList.h"
#include "DlgListPopup.h"
#include <string>

class CDlgTutor : public CMyDialog
{
public:
	CDlgTutor(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetMode			( int nMode );
	void	Refresh			();
	void	SetTab			( int nTab );
	void	ShowContribLabels	();
	bool	IsListA4		();
	bool	IsListB4		();
	bool	IsListC4		();
	void	ShowHoverTip	( CRect rect );
	void	SetListPage		( int nSort );
	void	NextListPage	( int nAmount );
	void	RefreshFriendExp	();
	std::string	GetMemberName	()	{ return m_strMemberName ; }
	void	SetMemberName	( std::string strName )	{ m_strMemberName = strName ; }

	enum { ROW_AMOUNT = 10, LEVEL_ROW_AMOUNT = 5, TAB_AMOUNT = 3, CROWN_AMOUNT = 3 };

public:
	enum { IDD = 652 };
	CMyButton	m_BtnClose2;
	CMyStatic	m_StaFriendExp;
	CMyImage	m_ImgFriendExpball;
	CMyButton	m_BtnFriendRank;
	CMyButton	m_BtnFriendClaim;
	CMyStatic	m_StaPageNumT;
	CMyStatic	m_StaBlessFull;
	CMyStatic	m_StaExpFull;
	CMyStatic	m_StaEudFull;
	CMyButton	m_BtnPageDownT;
	CMyButton	m_BtnPageUpT;
	CMyImage	m_ImgExpballL;
	CMyStatic	m_StaRankTitleBg;
	CMyButton	m_BtnUpgrade;
	CMyButton	m_BtnReturn;
	CMyStatic	m_StaGainTx;
	CMyStatic	m_StaGain;
	CMyStatic	m_StaLevelTx5;
	CMyStatic	m_StaLevelTx4;
	CMyStatic	m_StaLevelTx3;
	CMyStatic	m_StaLevelTx2;
	CMyStatic	m_StaLevelTx1;
	CMyStatic	m_StaLevel5;
	CMyStatic	m_StaLevel4;
	CMyStatic	m_StaLevel3;
	CMyStatic	m_StaLevel2;
	CMyStatic	m_StaLevel1;
	CMyImage	m_ImgLevelBall5_2;
	CMyImage	m_ImgLevelBall5_1;
	CMyImage	m_ImgLevelBall4_2;
	CMyImage	m_ImgLevelBall4_1;
	CMyImage	m_ImgLevelBall3_2;
	CMyImage	m_ImgLevelBall3_1;
	CMyImage	m_ImgLevelBall2_2;
	CMyImage	m_ImgLevelBall2_1;
	CMyImage	m_ImgLevelBall1_2;
	CMyImage	m_ImgLevelBall1_1;
	CMyButton	m_BtnMiji;
	CMyImage	m_ImgTip2Ball2;
	CMyImage	m_ImgTip2Ball1;
	CMyImage	m_ImgTutorExpball;
	CMyStatic	m_StaTip2;
	CMyStatic	m_StaTutorLevel;
	CMyStatic	m_StaTutorLevelTitle;
	CMyStatic	m_StaTutorExpTx;
	CMyStatic	m_StaTutorExp;
	CMyButton	m_BtnSos9;
	CMyButton	m_BtnSos8;
	CMyButton	m_BtnSos7;
	CMyButton	m_BtnSos6;
	CMyButton	m_BtnSos5;
	CMyButton	m_BtnSos4;
	CMyButton	m_BtnSos3;
	CMyButton	m_BtnSos2;
	CMyButton	m_BtnSos10;
	CMyButton	m_BtnSos1;
	CMyStatic	m_StaTipNoComment;
	CMyStatic	m_StaColIdentity;
	CMyStatic	m_StaColRank;
	CMyStatic	m_StaColContrib;
	CMyStatic	m_StaColName;
	CMyStatic	m_StaRankTitle;
	CMyStatic	m_StaPageNumL;
	CMyList		m_LstRank;
	CMyImage	m_ImgCrown3;
	CMyImage	m_ImgCrown1;
	CMyImage	m_ImgCrown2;
	CMyImage	m_ImgRowBall9;
	CMyImage	m_ImgRowBall8;
	CMyImage	m_ImgRowBall7;
	CMyImage	m_ImgRowBall6;
	CMyImage	m_ImgRowBall5;
	CMyImage	m_ImgRowBall4;
	CMyImage	m_ImgRowBall3;
	CMyImage	m_ImgRowBall2;
	CMyImage	m_ImgRowBall10;
	CMyImage	m_ImgRowBall1;
	CMyButton	m_BtnPageUpL;
	CMyButton	m_BtnPageDownL;
	CMyButton	m_BtnDropDown;
	CMyButton	m_BtnChat9;
	CMyButton	m_BtnChat8;
	CMyButton	m_BtnChat7;
	CMyButton	m_BtnChat6;
	CMyButton	m_BtnChat5;
	CMyButton	m_BtnChat3;
	CMyButton	m_BtnChat2;
	CMyButton	m_BtnChat10;
	CMyButton	m_BtnChat1;
	CMyButton	m_BtnChat4;
	CMyButton	m_BtnRankExp;
	CMyButton	m_BtnRankEud;
	CMyButton	m_BtnRankBless;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip1;
	CMyStatic	m_StaExpContribTx;
	CMyStatic	m_StaExpContrib;
	CMyStatic	m_StaEudContribTx;
	CMyStatic	m_StaEudContrib;
	CMyStatic	m_StaBlessContribTx;
	CMyStatic	m_StaBlessContrib;
	CMyCheck	m_ChkStudentRank;
	CMyCheck	m_ChkContrib;
	CMyCheck	m_ChkOnlineRank;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClaimExp;
	CMyButton	m_BtnClaimEud;
	CMyButton	m_BtnClaimBless;
	CMyButton	m_BtnClose;
	int			m_nPage;
	std::string	m_strChatName;
	std::string	m_strMemberName;
	CMyCheck*	m_pChkTab[TAB_AMOUNT];
	CMyButton*	m_pBtnChat[ROW_AMOUNT];
	CMyButton*	m_pBtnSos[ROW_AMOUNT];
	CMyImage*	m_pImgRowBall[ROW_AMOUNT];
	CMyImage*	m_pImgCrown[CROWN_AMOUNT];
	int			m_nMode;
	int			m_nNextMode;
	int			m_nData68;
	int			m_nData6C;
	int			m_nData70;
	int			m_nData74;
	OBJID		m_idMember;
	CMyStatic*	m_pStaLevel[ROW_AMOUNT];
	CMyStatic*	m_pStaLevelTx[ROW_AMOUNT];
	CMyImage*	m_pImgLevelBall[ROW_AMOUNT];
	int			m_nSort;
	CDlgListPopup	m_DlgSortA;
	CDlgListPopup	m_DlgSortB;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnClaimBless();
	afx_msg void OnBtnClaimEud();
	afx_msg void OnBtnClaimExp();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkContrib();
	afx_msg void OnChkOnlineRank();
	afx_msg void OnChkStudentRank();
	afx_msg void OnBtnRankExp();
	afx_msg void OnBtnRankEud();
	afx_msg void OnBtnRankBless();
	afx_msg void OnBtnDropDown();
	afx_msg void OnBtnPageDownL();
	afx_msg void OnBtnPageUp();
	afx_msg void OnDestroy();
	afx_msg void OnBtnMiji();
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnUpgrade();
	afx_msg void OnBtnPageDownT();
	afx_msg void OnBtnFriendClaim();
	afx_msg void OnBtnFriendRank();
	DECLARE_MESSAGE_MAP()

	friend struct DlgTutorProbe ;
};

#endif
