#if !defined(AFX_DLGSYNAPPOINT_H__INCLUDED_)
#define AFX_DLGSYNAPPOINT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyCheck.h"

const int	SYNAPPOINT_ROW_AMOUNT	= 6 ;
const int	SYNAPPOINT_FULL_AMOUNT	= 5 ;

class CDlgSynAppoint : public CMyDialog
{
public:
	CDlgSynAppoint(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	UpdateMember	();
	void	Appoint			();
	WORD	GetRank			() { return m_wRank ; }

protected:
	void	ResetMember		();
	void	SelectRank		( int nRow );
	void	QueryRankMember	();
	bool	CheckMember		();

public:
	enum { IDD = 499 };
	CMyStatic	m_StaAmount5;
	CMyStatic	m_StaAmount4;
	CMyStatic	m_StaAmount3;
	CMyStatic	m_StaAmount2;
	CMyStatic	m_StaPower5;
	CMyStatic	m_StaPower4;
	CMyStatic	m_StaPower3;
	CMyStatic	m_StaPower2;
	CMyStatic	m_StaPower1;
	CMyStatic	m_StaPower0;
	CMyStatic	m_StaAmount1;
	CMyStatic	m_StaAmount0;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnDetail5;
	CMyButton	m_BtnDetail4;
	CMyButton	m_BtnDetail3;
	CMyButton	m_BtnDetail2;
	CMyButton	m_BtnDetail1;
	CMyButton	m_BtnDetail0;
	CMyButton	m_BtnClose;
	CMyImage	m_ImgFull5;
	CMyCheck	m_ChkRank5;
	CMyStatic	m_StaRank5;
	CMyStatic	m_StaDesc5;
	CMyButton	m_BtnData2B1C;
	CMyImage	m_ImgFull4;
	CMyImage	m_ImgFull3;
	CMyImage	m_ImgFull2;
	CMyImage	m_ImgFull1;
	CMyStatic	m_StaDesc0;
	CMyStatic	m_StaRank1;
	CMyStatic	m_StaRank0;
	CMyStatic	m_StaMember;
	CMyStatic	m_StaRank3;
	CMyStatic	m_StaRank4;
	CMyStatic	m_StaRank2;
	CMyStatic	m_StaDesc4;
	CMyStatic	m_StaDesc3;
	CMyStatic	m_StaDesc2;
	CMyStatic	m_StaDesc1;
	CMyCheck	m_ChkRank1;
	CMyCheck	m_ChkRank0;
	CMyCheck	m_ChkRank3;
	CMyCheck	m_ChkRank4;
	CMyCheck	m_ChkRank2;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnCancel;

protected:
	WORD			m_wRank ;
	CMyCheck*		m_pChkRank[SYNAPPOINT_ROW_AMOUNT] ;
	CMyImage*		m_pImgFull[SYNAPPOINT_FULL_AMOUNT] ;
	DWORD			m_dwData4DB8 ;
public:
	OBJID			m_idMember ;
protected:
	int			m_nRank[SYNAPPOINT_ROW_AMOUNT] ;
	CMyStatic*		m_pStaRank[SYNAPPOINT_ROW_AMOUNT] ;
	CMyStatic*		m_pStaPower[SYNAPPOINT_ROW_AMOUNT] ;
	CMyStatic*		m_pStaDesc[SYNAPPOINT_ROW_AMOUNT] ;
	CMyStatic*		m_pStaAmount[SYNAPPOINT_ROW_AMOUNT] ;
	CMyButton*		m_pBtnDetail[SYNAPPOINT_ROW_AMOUNT] ;
	char			m_szDesc[SYNAPPOINT_ROW_AMOUNT][256] ;
	char			m_szPower[SYNAPPOINT_ROW_AMOUNT][256] ;
	char			m_szTip[SYNAPPOINT_ROW_AMOUNT][256] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnOk();
	afx_msg void OnChkRank2();
	afx_msg void OnChkRank4();
	afx_msg void OnChkRank3();
	afx_msg void OnChkRank0();
	afx_msg void OnChkRank1();
	afx_msg void OnChkRank5();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()

	friend struct DlgSynAppointProbe ;
};

#endif
