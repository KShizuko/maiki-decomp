#if !defined(AFX_DLGEIDOLONREQUEST_H__INCLUDED_)
#define AFX_DLGEIDOLONREQUEST_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "RoleEffect.h"

inline int EidolonRequestBase(int nRate)
{
	if (nRate >= 100)
		return 500;
	if (nRate >= 80)
		return (nRate - 80) * 100 / 20 + 400;
	if (nRate >= 70)
		return (nRate - 70) * 50 / 10 + 350;
	if (nRate >= 60)
		return (nRate - 60) * 50 / 10 + 300;
	return 250;
}

inline BOOL EidolonRequestTakesChar(UINT nChar, const char* pszText, int nBegin, int nEnd, bool bWhole)
{
	int nLen = strlen(pszText);
	if (nChar == 8)
		return nBegin == nEnd && nBegin == nLen;
	if (bWhole)
		return nChar >= '0' && nChar <= '9';
	if ((nChar < '0' || nChar > '9') && nChar != '.')
		return FALSE;
	const char* pszPoint = strchr(pszText, '.');
	if (pszPoint)
	{
		if (nChar == '.')
			return FALSE;
		if (strlen(pszPoint) > 3 && nBegin == nEnd && nBegin >= nLen - 3)
			return FALSE;
	}
	return TRUE;
}

class CDlgEidolonRequest : public CMyDialog
{
public:
	CDlgEidolonRequest(CWnd* pParent = NULL);
	virtual BOOL Show();
	BYTE GetDropList();
	BOOL TestDropList();
	void ResetInfo ( int nIndex, const char* pszValue );
	void SetImageType ( DWORD dwType );
	void SetType ( WORD wType );
	virtual void AfterCreate ();
	virtual BOOL IsCaptureKey ();
protected:
	DWORD	FormatFee ( int nType, char* pszPrice );
	bool	IsAutoFinish ();
	void	ResetPayMode ();
	DWORD	GetAutoPrice ( DWORD idType );
	int		GetDays ( DWORD dwPrice );
private:
	BYTE		m_btDropList;
	WORD		m_wType;
	WORD		m_wAttrib;
	CRoleEffect	m_objEffect;
	CPoint		m_ptEffect;
	BOOL		m_bResetGold;
	BOOL		m_bResetPoint;
	int			m_nSkipGold;
	int			m_nSkipPoint;
	BOOL		m_bDecimal;
	BYTE		m_btPriceType;
	int			m_nTipEdit;
	DWORD		m_dwImageType;
	DWORD		m_dwMinGold;
	DWORD		m_dwMinPoint;
	int			m_nRbnRank;
	__int64		m_i64AutoPrice;
	int			m_nRate;
	int			m_nPayMode;
	DWORD		m_idAttribType;
	DWORD		m_idRbnType;
	int			m_nHoldButton;
	BYTE		m_btNumberTyped;
	CMyCheck*	m_pChk[2];
	CMyStatic*	m_pSta[3];
public:

	enum { IDD = 462 };
	CMyButton	m_BtnMinus;
	CMyButton	m_BtnPlus;
	CMyStatic	m_StaDays;
	CMyStatic	m_StaGold;
	CMyStatic	m_StaPoint;
	CMyCheck	m_ChkGold;
	CMyCheck	m_ChkPoint;
	CMyStatic	m_StaAttrib;
	CMyStatic	m_StaType;
	CMyImage	m_ImgPoint;
	CMyImage	m_ImgGold;
	CMyEdit		m_EdtValue;
	CMyEdit		m_EdtGold;
	CMyEdit		m_EdtPoint;
	CMyStatic	m_StaFee;
	CMyStatic	m_StaText;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnOk;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	virtual void OnCancel();

protected:
	void	StepValue();
	void	CheckValue();
	BOOL	TestValueChar(UINT nChar);
	void	ShowTip(int x, int y);

	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnOk();
	afx_msg void OnChangeEdtPoint();
	afx_msg void OnChangeEdtGold();
	afx_msg void OnSetfocusEdtPoint();
	afx_msg void OnSetfocusEdtGold();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnChkPoint();
	afx_msg void OnChkGold();
	afx_msg void OnBtnCancel();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEidolonRequestProbe ;
};

#endif
