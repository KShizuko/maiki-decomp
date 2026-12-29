#if !defined(AFX_DLGHUANSHENG_H__INCLUDED_)
#define AFX_DLGHUANSHENG_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include <vector>

class CItem ;

const int	HUANSHENG_ROWS		= 5 ;

class CDlgHuanSheng : public CMyDialog
{
public:
	CDlgHuanSheng(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh		();

public:
	enum { IDD = 671 };
	CMyImage	m_ImgRank5;
	CMyImage	m_ImgRank4;
	CMyImage	m_ImgRank3;
	CMyImage	m_ImgRank2;
	CMyImage	m_ImgRank1;
	CMyStatic	m_StaPreviewTi5;
	CMyStatic	m_StaPreviewTi4;
	CMyStatic	m_StaPreviewTi3;
	CMyStatic	m_StaPreviewTi2;
	CMyStatic	m_StaPreviewTi1;
	CMyStatic	m_StaPreview5;
	CMyStatic	m_StaPreview4;
	CMyStatic	m_StaPreview3;
	CMyStatic	m_StaPreview2;
	CMyStatic	m_StaPreview1;
	CMyStatic	m_StaPlace5;
	CMyStatic	m_StaPlace4;
	CMyStatic	m_StaPlace3;
	CMyStatic	m_StaPlace2;
	CMyStatic	m_StaPlace1;
	CMyStatic	m_StaLev5;
	CMyStatic	m_StaLev4;
	CMyStatic	m_StaLev3;
	CMyStatic	m_StaLev2;
	CMyStatic	m_StaLev1;
	CMyStatic	m_StaReborned5;
	CMyStatic	m_StaReborned4;
	CMyStatic	m_StaReborned3;
	CMyStatic	m_StaReborned2;
	CMyStatic	m_StaReborned1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaRebornTimesTx5;
	CMyStatic	m_StaRebornTimesTx4;
	CMyStatic	m_StaRebornTimesTx3;
	CMyStatic	m_StaRebornTimesTx2;
	CMyStatic	m_StaRebornTimesTx1;
	CMyStatic	m_StaRebornTimesTi5;
	CMyStatic	m_StaRebornTimesTi4;
	CMyStatic	m_StaRebornTimesTi3;
	CMyStatic	m_StaRebornTimesTi2;
	CMyStatic	m_StaRebornTimesTi1;
	CMyStatic	m_StaScoreTi5;
	CMyStatic	m_StaScoreTi4;
	CMyStatic	m_StaScoreTi3;
	CMyStatic	m_StaScoreTi2;
	CMyStatic	m_StaScoreTi1;
	CMyStatic	m_StaQualityTx5;
	CMyStatic	m_StaQualityTx4;
	CMyStatic	m_StaQualityTx3;
	CMyStatic	m_StaQualityTx2;
	CMyStatic	m_StaQualityTx1;
	CMyStatic	m_StaQualityTi5;
	CMyStatic	m_StaQualityTi4;
	CMyStatic	m_StaQualityTi3;
	CMyStatic	m_StaQualityTi2;
	CMyStatic	m_StaQualityTi1;
	CMyStatic	m_StaPageNum;
	CMyStatic	m_StaNameTx5;
	CMyStatic	m_StaNameTx4;
	CMyStatic	m_StaNameTx3;
	CMyStatic	m_StaNameTx2;
	CMyStatic	m_StaNameTx1;
	CMyStatic	m_StaNameTi5;
	CMyStatic	m_StaNameTi4;
	CMyStatic	m_StaNameTi3;
	CMyStatic	m_StaNameTi2;
	CMyStatic	m_StaNameTi1;
	CMyImage	m_ImgHead5;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead1;
	CMyImage	m_ImgBg5;
	CMyImage	m_ImgBg4;
	CMyImage	m_ImgBg3;
	CMyImage	m_ImgBg2;
	CMyImage	m_ImgBg1;
	CMyButton	m_BtnUp;
	CMyButton	m_BtnDown;
	CMyButton	m_BtnReborn5;
	CMyButton	m_BtnReborn4;
	CMyButton	m_BtnReborn3;
	CMyButton	m_BtnReborn2;
	CMyButton	m_BtnReborn1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	CMyStatic*	m_pStaNameTi[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaQualityTi[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaRebornTimesTi[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaNameTx[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaQualityTx[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaRebornTimesTx[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaScoreTi[HUANSHENG_ROWS] ;
	CMyButton*	m_pBtnReborn[HUANSHENG_ROWS] ;
	CMyImage*	m_pImgHead[HUANSHENG_ROWS] ;
	CMyImage*	m_pImgBg[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaReborned[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaPlace[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaPreviewTi[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaPreview[HUANSHENG_ROWS] ;
	CMyStatic*	m_pStaLev[HUANSHENG_ROWS] ;
	DWORD		m_dwData84A4[HUANSHENG_ROWS] ;
	int			m_nPageAmount ;
	int			m_nPage ;
	std::vector<CItem*>	m_setItem ;
	DWORD		m_dwData84D0 ;
	int			m_nPreview[HUANSHENG_ROWS] ;
	int			m_nTipX ;
	int			m_nTipY ;
	int			m_nTipWidth ;
	DWORD		m_dwTipColor ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearRows	();
	void	ShowBigNum	( CPoint* pPos, const char* pszNum );

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDown();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgHuanShengProbe ;
};

#endif
