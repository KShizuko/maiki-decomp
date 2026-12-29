#if !defined(AFX_DLGMINDCOMPETE_H__INCLUDED_)
#define AFX_DLGMINDCOMPETE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MyProgress.h"
#include "WebBrowser.h"
#include "RoleEffect.h"
#include <deque>
#include <string>

struct SPONSOR_INFO ;
struct SECRET_TEXT ;

const int	MINDCOMPETE_RANK_AMOUNT	= 3 ;

const float	MINDCOMPETE_EXP_RATE	= 0.0016666667f ;
const float	MINDCOMPETE_EXP_BASE	= 0.0004f ;

inline void CopyText ( char* pszDst, const char* pszSrc, int nSize )
{
	if ( !pszDst || !pszSrc || nSize <= 0 )
		return ;
	if ( ( int )strlen ( pszSrc ) >= nSize )
	{
		strncpy ( pszDst, pszSrc, nSize - 1 ) ;
		pszDst[nSize - 1] = 0 ;
	}
	else
		strcpy ( pszDst, pszSrc ) ;
}

class CDlgMindCompete : public CMyDialog
{
public:
	CDlgMindCompete(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	LoadSponsor		();
	void	SetMini			( bool bMini );
	bool	IsMini			();
	void	SetHeight		( int nHeight );
	int		GetHeight		();
	void	SetMaxHeight	( int nHeight );
	int		GetMaxHeight	();
	void	SetSlide		( int nSlide );
	void	UpdateQuiz		();
	void	SetAnswerResult	( int nResult, int nReserved );
	void	SlideUp			( int nFlag );
	void	StopFlash		();
	void	ShowSponsor		();
	void	ShowResult		( int nMode );
	void	ShowGift		( int nType );
	void	GetSponsorRect	( LPRECT lpHostRect, LPRECT lpAdRect );
	DWORD	IsActive		() { return m_bActive ; }

protected:
	DWORD			m_bActive ;
	BYTE			m_dlgData0E4[0xA0] ;
	SPONSOR_INFO*	m_pCurSponsor ;
	SPONSOR_INFO*	m_pSponsorAlone ;
	std::deque<SPONSOR_INFO*>	m_setSponsor ;
	std::deque<SPONSOR_INFO*>	m_setSponsorDefault ;
	bool			m_bMini ;
	bool			m_bShowSponsor ;
	CRoleEffect		m_objEffect ;
	CWebBrowser		m_Browser ;
	DWORD			m_dwData240 ;
	int				m_nHeight ;
	int				m_nMaxHeight ;
	int				m_nSlide ;
	int				m_nMode ;
	int				m_nNumWidth ;
	DWORD			m_dwData258 ;
	BOOL			m_bTimeFlash ;
	DWORD			m_dwTimeFlash ;
	DWORD			m_dwData264 ;
	DWORD			m_dwData268 ;
	DWORD			m_dwData26C ;
	DWORD			m_dwData270 ;
	DWORD			m_dwScore ;
	DWORD			m_dwData278 ;
	std::string		m_strSearchUrl ;
	SECRET_TEXT*	m_pSecret ;
	int				m_nResultMode ;
	int				m_nPosX ;
	int				m_nPosY ;
	int				m_nAnswerResult ;
	bool			m_bLastQuestion ;
	bool			m_bTimeOut ;
	DWORD			m_dwData2A4 ;
	DWORD			m_dwEffectTime ;
	int				m_nRank ;
	DWORD			m_dwData2B0 ;
	int				m_nAnswer ;
	bool			m_bRightFast ;
	bool			m_bGift ;
public:
	enum { IDD = 494 };
	CMyImage	m_ImgExpBall;
	CMyImage	m_ImgTextBg2;
	CMyButton	m_BtnSearch;
	CMyStatic	m_StaAnswerTip;
	CMyImage	m_ImgAd;
	CMyStatic	m_StaAd3;
	CMyStatic	m_StaAd2;
	CMyStatic	m_StaAd1;
	CMyStatic	m_StaAd;
	CMyStatic	m_StaQuestionAmount;
	CMyButton	m_BtnMini;
	CMyButton	m_BtnBooth;
	CMyImage	m_ImgTwoLine;
	CMyImage	m_ImgCallBoard;
	CMyImage	m_Img1457;
	CMyImage	m_Img1456;
	CMyButton	m_BtnRefer;
	CMyButton	m_BtnClose;
	CMyCheck	m_ChkAnswer4;
	CMyCheck	m_ChkAnswer3;
	CMyCheck	m_ChkAnswer2;
	CMyCheck	m_ChkAnswer1;
	CMyStatic	m_StaRank3;
	CMyStatic	m_StaRank2;
	CMyStatic	m_StaRank1;
	CMyStatic	m_StaScore;
	CMyStatic	m_StaAnswer4;
	CMyStatic	m_StaAnswer3;
	CMyStatic	m_StaAnswer2;
	CMyStatic	m_StaAnswer1;
	CMyStatic	m_StaQuestion;
	CMyStatic	m_StaTime;
	CMyProgress	m_PrgTime;
	CMyStatic	m_StaSelf1;
	CMyStatic	m_StaName1_1;
	CMyStatic	m_StaName1_2;
	CMyStatic	m_StaName1_3;
	CMyStatic	m_StaSelf2;
	CMyStatic	m_StaName2_1;
	CMyStatic	m_StaName2_2;
	CMyStatic	m_StaName2_3;
	CMyStatic	m_StaSelf3;
	CMyStatic	m_StaName3_1;
	CMyStatic	m_StaName3_2;
	CMyStatic	m_StaName3_3;
	CMyImage	m_ImgTextBg;
	CMyStatic	m_StaHistory;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	CMyStatic*		m_pStaRank[MINDCOMPETE_RANK_AMOUNT][MINDCOMPETE_RANK_AMOUNT] ;

	void	HideSponsor		();
	void	HideAll			();
	void	ClearAd			();
	void	ShowTimer		();
	void	ClearQuestion	();
	void	ShowQuestion	();
	void	UpdateScore		();
	void	ShowTop3		();
	void	SetMode			( int nMode );
	void	ClearResult		();
	void	ShowResultPage	();
	void	ShowRank		( int nMode );
	void	PickSponsor		();
	void	PlayFlash		( std::string strFile );
	void	ShowReward		( int nMode );

	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnMove(int x, int y);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnClose();
	afx_msg void OnBtnRefer();
	afx_msg void OnChkAnswer1();
	afx_msg void OnChkAnswer2();
	afx_msg void OnChkAnswer3();
	afx_msg void OnChkAnswer4();
	afx_msg void OnBtnBooth();
	afx_msg void OnBtnMini();
	afx_msg void OnBtnSearch();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMindCompeteProbe ;
};

#endif
