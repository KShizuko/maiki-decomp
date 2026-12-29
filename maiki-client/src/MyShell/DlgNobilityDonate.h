#if !defined(AFX_DLGNOBILITYDONATE_H__INCLUDED_)
#define AFX_DLGNOBILITYDONATE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "MyEdit.h"
#include "MyCheck.h"
#include <string>

const int	NOBILITYDONATE_TITLES	= 6 ;

struct NOBILITY_RULE
{
	int			nPlaces ;
	std::string	strCondition ;
	int			nLevel ;
} ;

const __int64	NOBILITY_DONATION_MIN	= 3000000 ;

inline __int64 NobilityNeed ( __int64 i64Threshold, __int64 i64Donation )
{
	__int64 i64Need = i64Threshold - i64Donation ;
	return i64Need < NOBILITY_DONATION_MIN ? NOBILITY_DONATION_MIN : i64Need + 1 ;
}

inline int NobilityTabsByRank ( int nRank, int* pFrom, int* pTab )
{
	if ( nRank == 0 )
	{
		*pFrom = 6 ;
		*pTab = 5 ;
		return 7 ;
	}
	if ( nRank == 1 || nRank == 2 )
	{
		*pFrom = 0 ;
		*pTab = -1 ;
		return 1 ;
	}
	*pFrom = nRank == 3 ? 1 : nRank - 2 ;
	*pTab = *pFrom - 1 ;
	return nRank == 3 ? 1 : nRank - 1 ;
}

class CDlgNobilityDonate : public CMyDialog
{
public:
	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();
	void Refresh();
	void GetDonation(__int64* pi64Donation, DWORD* pdwEmoney);
	CDlgNobilityDonate(CWnd* pParent = NULL);

	int			m_nChange;

	enum { IDD = 510 };
	CMyButton	m_BtnChatEffect;
	CMyStatic	m_StaUnused;
	CMyStatic	m_StaInfo;
	CMyStatic	m_StaRule6;
	CMyStatic	m_StaRule5;
	CMyStatic	m_StaRule4;
	CMyStatic	m_StaRule3;
	CMyStatic	m_StaRule2;
	CMyStatic	m_StaRule1;
	CMyCheck	m_ChkViscount;
	CMyCheck	m_ChkBaron;
	CMyCheck	m_ChkKing;
	CMyCheck	m_ChkMarquis;
	CMyCheck	m_ChkDuke;
	CMyCheck	m_ChkEarl;
	CMyButton	m_BtnCloseX;
	CMyButton	m_BtnHelp;
	CMyEdit		m_EditDonation;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnList;
	CMyButton	m_BtnDonate;
	CMyStatic	m_StaTip;
	int				m_nTitle;
	NOBILITY_RULE	m_infoRule[NOBILITYDONATE_TITLES];
	CMyStatic*		m_pStaRule[NOBILITYDONATE_TITLES];
	CMyCheck*		m_pChkTitle[NOBILITYDONATE_TITLES];
	__int64			m_i64Donation;
	int				m_nEmoney;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void ResetInfo();
	void SetTab(int nTab);

	virtual BOOL OnInitDialog();
	afx_msg void OnChangeEditDonation();
	afx_msg void OnBtnDonate();
	afx_msg void OnBtnList();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnChkEarl();
	afx_msg void OnBtnCloseX();
	afx_msg void OnChkDuke();
	afx_msg void OnChkMarquis();
	afx_msg void OnChkKing();
	afx_msg void OnChkBaron();
	afx_msg void OnChkViscount();
	afx_msg void OnBtnChatEffect();
	DECLARE_MESSAGE_MAP()

	friend struct DlgNobilityDonateProbe ;
};

#endif
