#if !defined(AFX_DLGCANDIDATE_H__INCLUDED_)
#define AFX_DLGCANDIDATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"
#include "3DSimpleRole.h"

struct COUNSELLOR_INFO ;

const int CANDIDATE_PAGE_AMOUNT		= 5 ;
const int CANDIDATE_OFFICE_AMOUNT	= 11 ;

class CDlgCandidate : public CMyDialog
{
public:
	CDlgCandidate(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	SetList		( int nKind );
	void	ClearList	();
	void	SetAppoint	( bool bAppoint );
	void	SetPage		( int nPage );
	void	SetKind		( int nKind )	{ m_nKind = nKind ; }
	int		GetKind		()				{ return m_nKind ; }
	int		GetPage		()				{ return m_nPage ; }
	OBJID	GetChosen	()				{ return m_idChosen ; }

private:
	void	AppointEudemon	( int nRow );
	void	ShowOfficeTip	( int nOffice, int x, int y );
	void	ShowValue		( COUNSELLOR_INFO* pInfo, int x, int y );
	void	ShowEudemonTip	( int nIndex, int x, int y );
	void	ShowStar		( COUNSELLOR_INFO* pInfo, int x, int y );

public:
	enum { IDD = 659 };
	int			m_nPage;
	int			m_nKind;
	OBJID		m_idChosen;
	int			m_nOffice[CANDIDATE_PAGE_AMOUNT];
	bool		m_bAppoint;
	C3DSimpleRole	m_SimpleRole;
	OBJID		m_idOfficeDesc[CANDIDATE_OFFICE_AMOUNT];
	OBJID		m_idOfficeName[CANDIDATE_OFFICE_AMOUNT];
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnAppoint5;
	CMyButton	m_BtnAppoint4;
	CMyButton	m_BtnAppoint3;
	CMyButton	m_BtnAppoint2;
	CMyButton	m_BtnAppoint1;
	CMyImage	m_ImgListBg5;
	CMyImage	m_ImgListBg4;
	CMyImage	m_ImgListBg3;
	CMyImage	m_ImgListBg2;
	CMyImage	m_ImgListBg1;
	CMyImage	m_ImgMonsterHead5;
	CMyImage	m_ImgMonsterHead4;
	CMyImage	m_ImgMonsterHead3;
	CMyImage	m_ImgMonsterHead2;
	CMyImage	m_ImgMonsterHead1;
	CMyStatic	m_StaMonsterName5;
	CMyStatic	m_StaMonsterName4;
	CMyStatic	m_StaMonsterName3;
	CMyStatic	m_StaMonsterName2;
	CMyStatic	m_StaMonsterName1;
	CMyStatic	m_StaExp5;
	CMyStatic	m_StaExp4;
	CMyStatic	m_StaExp3;
	CMyStatic	m_StaExp2;
	CMyStatic	m_StaExp1;
	CMyStatic	m_StaLev5;
	CMyStatic	m_StaLev4;
	CMyStatic	m_StaLev3;
	CMyStatic	m_StaLev2;
	CMyStatic	m_StaLev1;
	CMyStatic	m_StaEffect5;
	CMyStatic	m_StaEffect4;
	CMyStatic	m_StaEffect3;
	CMyStatic	m_StaEffect2;
	CMyStatic	m_StaEffect1;
	CMyStatic	m_StaQuality5;
	CMyStatic	m_StaQuality4;
	CMyStatic	m_StaQuality3;
	CMyStatic	m_StaQuality2;
	CMyStatic	m_StaQuality1;
	CMyStatic	m_StaOfficial5;
	CMyStatic	m_StaOfficial4;
	CMyStatic	m_StaOfficial3;
	CMyStatic	m_StaOfficial2;
	CMyStatic	m_StaOfficial1;
	CMyStatic	m_StaPos5;
	CMyStatic	m_StaPos4;
	CMyStatic	m_StaPos3;
	CMyStatic	m_StaPos2;
	CMyStatic	m_StaPos1;
	CMyButton	m_BtnClose;
	CMyButton*	m_pBtnAppoint[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaMonsterName[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaEffect[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaLev[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaExp[CANDIDATE_PAGE_AMOUNT];
	CMyImage*	m_pImgMonsterHead[CANDIDATE_PAGE_AMOUNT];
	CMyImage*	m_pImgListBg[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaQuality[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaOfficial[CANDIDATE_PAGE_AMOUNT];
	CMyStatic*	m_pStaPos[CANDIDATE_PAGE_AMOUNT];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCandidateProbe ;
};

#endif
