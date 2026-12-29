#if !defined(AFX_DLGEIDOLONRANK_H__INCLUDED_)
#define AFX_DLGEIDOLONRANK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyButton.h"
#include "MyStatic.h"
#include "Item.h"
#include <vector>
#include <string>

const int	EIDOLONRANK_STA_AMOUNT = 34 ;
const int	EIDOLONRANK_BTN_AMOUNT = 16 ;

typedef struct
{
	int		nPlace ;
	DWORD	dwType ;
	char	szName[128] ;
	char	szText[128] ;
}EIDOLON_RANK_QUERY ;

class CDlgEidolonRank : public CMyDialog
{
public:
	CDlgEidolonRank(CWnd* pParent = NULL);
	virtual BOOL Show ();
	void ClearInfo ();
	void SetInfo ( int nIndex, int nList );
	void OnBtnClose ();
	void GetQueryInfo ( int* pPlace, DWORD* pType, std::string& strName, std::string& strText );
private:
	CMyStatic*			m_pStaRank[EIDOLONRANK_STA_AMOUNT] ;
	CMyButton*			m_pBtnQuery[EIDOLONRANK_BTN_AMOUNT] ;
public:
	int					m_nIndex ;
private:
	std::vector<EIDOLON_RANK_QUERY>	m_setQuery ;
public:
	EIDOLON_RANK_QUERY	m_infoQuery ;
	int					m_nList ;
	enum { IDD = 433 };
	CMyButton	m_Btn2278;
	CMyButton	m_Btn2276;
	CMyButton	m_Btn2280;
	CMyButton	m_Btn2272;
	CMyButton	m_Btn2270;
	CMyButton	m_Btn2274;
	CMyButton	m_Btn2281;
	CMyButton	m_Btn2273;
	CMyButton	m_Btn2277;
	CMyButton	m_Btn2275;
	CMyButton	m_Btn2279;
	CMyButton	m_Btn2271;
	CMyButton	m_Btn2269;
	CMyButton	m_Btn2238;
	CMyButton	m_Btn2237;
	CMyButton	m_Btn2299;
	CMyStatic	m_Sta2256;
	CMyStatic	m_Sta2254;
	CMyStatic	m_Sta2252;
	CMyStatic	m_Sta2250;
	CMyStatic	m_Sta2248;
	CMyStatic	m_Sta2246;
	CMyStatic	m_Sta2244;
	CMyStatic	m_Sta2242;
	CMyStatic	m_Sta2268;
	CMyStatic	m_Sta2266;
	CMyStatic	m_Sta2264;
	CMyStatic	m_Sta2262;
	CMyStatic	m_Sta2260;
	CMyStatic	m_Sta2258;
	CMyStatic	m_Sta2240;
	CMyStatic	m_Sta2255;
	CMyStatic	m_Sta2253;
	CMyStatic	m_Sta2251;
	CMyStatic	m_Sta2249;
	CMyStatic	m_Sta2247;
	CMyStatic	m_Sta2245;
	CMyStatic	m_Sta2243;
	CMyStatic	m_Sta2241;
	CMyStatic	m_Sta2267;
	CMyStatic	m_Sta2265;
	CMyStatic	m_Sta2263;
	CMyStatic	m_Sta2261;
	CMyStatic	m_Sta2259;
	CMyStatic	m_Sta2257;
	CMyStatic	m_Sta2239;
	CMyStatic	m_StaTypeText;
	CMyStatic	m_StaType;
	CMyStatic	m_Sta2234;
	CMyStatic	m_Sta2233;
	CMyStatic	m_StaNameText;
	CMyStatic	m_StaName;
	CMyStatic	m_Sta2232;
	CMyStatic	m_Sta2231;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnOk;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void GetRankName ( int idRank, char* pszName, int nSize );
	void SetRankRow ( char* szText, int nRow, int idRank, CItem* pItem, unsigned short (CItem::*pfnGetPlace)(), CMyButton* pBtn,
					  int idQueryName, DWORD dwType ) ;
	void OnBtnQuery ( int nIndex ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtn2299();
	afx_msg void OnBtn2237();
	afx_msg void OnBtn2238();
	afx_msg void OnBtn2269();
	afx_msg void OnBtn2270();
	afx_msg void OnBtn2271();
	afx_msg void OnBtn2272();
	afx_msg void OnBtn2273();
	afx_msg void OnBtn2274();
	afx_msg void OnBtn2275();
	afx_msg void OnBtn2276();
	afx_msg void OnBtn2277();
	afx_msg void OnBtn2278();
	afx_msg void OnBtn2279();
	afx_msg void OnBtn2280();
	afx_msg void OnBtn2281();
	DECLARE_MESSAGE_MAP()

	friend struct DlgEidolonRankProbe ;
};

#endif
