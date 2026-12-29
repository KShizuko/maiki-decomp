#if !defined(AFX_DLGEUDEMONREBIRTH_H__INCLUDED_)
#define AFX_DLGEUDEMONREBIRTH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgEudemonRebirth : public CMyDialog
{
public:
	CDlgEudemonRebirth(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	ResetRows		();
	void	Refresh			();
	void	Claim			( int nIndex, int nMode );
	void	SetRowColor		( int nRow, DWORD dwLabelColor, DWORD dwTextColor );
	int		GetMaxAmount	( OBJID idItem );
	void	ShowClaimEffect	();
	OBJID	GetHoverItemID	();

	enum { ROW_AMOUNT = 5 };

public:
	enum { IDD = 651 };
	CMyStatic	m_StaClaimTx5;
	CMyStatic	m_StaClaim5;
	CMyStatic	m_StaRebirthTx5;
	CMyStatic	m_StaRebirth5;
	CMyStatic	m_StaQuality5;
	CMyStatic	m_StaQualityTx5;
	CMyImage	m_ImgBack5;
	CMyImage	m_ImgHead5;
	CMyButton	m_BtnOne5;
	CMyButton	m_BtnMax5;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead1;
	CMyImage	m_ImgBack4;
	CMyImage	m_ImgBack3;
	CMyImage	m_ImgBack2;
	CMyImage	m_ImgBack1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaStock;
	CMyStatic	m_StaRebirthTx4;
	CMyStatic	m_StaRebirth4;
	CMyStatic	m_StaRebirthTx3;
	CMyStatic	m_StaRebirth3;
	CMyStatic	m_StaRebirthTx2;
	CMyStatic	m_StaRebirth2;
	CMyStatic	m_StaRebirthTx1;
	CMyStatic	m_StaRebirth1;
	CMyStatic	m_StaQualityTx4;
	CMyStatic	m_StaQuality4;
	CMyStatic	m_StaQualityTx3;
	CMyStatic	m_StaQuality3;
	CMyStatic	m_StaQualityTx2;
	CMyStatic	m_StaQuality2;
	CMyStatic	m_StaQualityTx1;
	CMyStatic	m_StaQuality1;
	CMyStatic	m_StaPage;
	CMyStatic	m_StaClaimTx4;
	CMyStatic	m_StaClaim4;
	CMyStatic	m_StaClaimTx3;
	CMyStatic	m_StaClaim3;
	CMyStatic	m_StaClaimTx2;
	CMyStatic	m_StaClaim2;
	CMyStatic	m_StaClaimTx1;
	CMyStatic	m_StaClaim1;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnOne4;
	CMyButton	m_BtnOne3;
	CMyButton	m_BtnOne2;
	CMyButton	m_BtnOne1;
	CMyButton	m_BtnMax4;
	CMyButton	m_BtnMax3;
	CMyButton	m_BtnMax2;
	CMyButton	m_BtnMax1;
	CMyButton	m_BtnClose;
	CMyStatic*	m_pStaQuality[ROW_AMOUNT];
	CMyStatic*	m_pStaQualityTx[ROW_AMOUNT];
	CMyStatic*	m_pStaRebirth[ROW_AMOUNT];
	CMyStatic*	m_pStaRebirthTx[ROW_AMOUNT];
	CMyStatic*	m_pStaClaim[ROW_AMOUNT];
	CMyStatic*	m_pStaClaimTx[ROW_AMOUNT];
	CMyButton*	m_pBtnOne[ROW_AMOUNT];
	CMyButton*	m_pBtnMax[ROW_AMOUNT];
	CMyImage*	m_pImgBack[ROW_AMOUNT];
	CMyImage*	m_pImgHead[ROW_AMOUNT];
	int			m_nPage;
	int			m_nLastPage;
	int			m_nRow;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnPageUp();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudemonRebirthProbe ;
};

#endif
