#if !defined(AFX_DLGPOTENCYOTHER_H__INCLUDED_)
#define AFX_DLGPOTENCYOTHER_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CItem ;

class CDlgPotencyOther : public CMyDialog
{
public:
	CDlgPotencyOther(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetPotency ( DWORD dwData ) ;

	DWORD		m_dwData ;
	enum { IDD = 465 };
	CMyStatic	m_Sta2413;
	CMyStatic	m_Sta2221;
	CMyStatic	m_Sta2220;
	CMyButton	m_Btn2219;
	CMyStatic	m_Sta2369;
	CMyStatic	m_Sta2410;
	CMyImage	m_Img3264;
	CMyImage	m_Img3263;
	CMyImage	m_Img3262;
	CMyButton	m_Btn2213;
	CMyButton	m_Btn2214;
	CMyButton	m_Btn2218;
	CMyButton	m_Btn2216;
	CMyButton	m_Btn2217;
	CMyButton	m_Btn2215;
	CMyButton	m_Btn2212;
	CMyButton	m_Btn2211;
	CMyButton	m_Btn2210;
	CMyStatic	m_Sta2416;
	CMyStatic	m_Sta2412;
	CMyStatic	m_Sta2411;
	CMyStatic	m_Sta2415;
	CMyStatic	m_Sta2414;
	CMyStatic	m_Sta2417;
	CMyStatic	m_Sta2409;
	CMyStatic	m_Sta2403;
	CMyStatic	m_Sta2379;
	CMyStatic	m_Sta2405;
	CMyStatic	m_Sta2404;
	CMyStatic	m_Sta2406;
	CMyStatic	m_Sta2382;
	CMyStatic	m_Sta2408;
	CMyStatic	m_Sta2407;
	CMyStatic	m_Sta2394;
	CMyStatic	m_Sta2392;
	CMyStatic	m_Sta2388;
	CMyStatic	m_Sta2401;
	CMyStatic	m_Sta2397;
	CMyStatic	m_Sta2391;
	CMyStatic	m_Sta2387;
	CMyStatic	m_Sta2400;
	CMyStatic	m_Sta2396;
	CMyStatic	m_Sta2393;
	CMyStatic	m_Sta2389;
	CMyStatic	m_Sta2402;
	CMyStatic	m_Sta2398;
	CMyStatic	m_Sta2390;
	CMyStatic	m_Sta2386;
	CMyStatic	m_Sta2399;
	CMyStatic	m_Sta2395;
	CMyStatic	m_Sta2385;
	CMyStatic	m_Sta2384;
	CMyStatic	m_Sta2383;
	CMyStatic	m_Sta_54A0;
	CMyStatic	m_Sta2381;
	CMyStatic	m_Sta2380;
	CMyStatic	m_Sta_5890;
	CMyStatic	m_Sta2372;
	CMyStatic	m_Sta2371;
	CMyStatic	m_Sta2370;
	CMyStatic	m_Sta2378;
	CMyStatic	m_Sta2377;
	CMyStatic	m_Sta2376;
	CMyStatic	m_Sta2375;
	CMyStatic	m_Sta2374;
	CMyStatic	m_Sta2373;
	CMyStatic	m_Sta2367;
	CMyStatic	m_Sta2368;
	CMyStatic	m_Sta2366;
	CMyStatic	m_Sta2365;
	CMyButton	m_Btn1114;
	CMyButton	m_Btn1180;
	CMyStatic	m_Sta2363;
	CMyStatic	m_Sta2361;
	CMyStatic	m_Sta2364;
	CMyStatic	m_Sta2362;
	CMyStatic	m_Sta2360;
	CMyStatic	m_Sta2359;
	CMyStatic	m_Sta2345;
	CMyButton	m_Btn2234;
	CMyButton	m_Btn2235;
	CMyButton	m_Btn1113;
	CMyStatic	m_Sta1457;
	CMyStatic	m_Sta2336;
	CMyStatic	m_Sta2339;
	CMyStatic	m_Sta2338;
	CMyStatic	m_Sta2351;
	CMyStatic	m_Sta2350;
	CMyStatic	m_Sta2349;
	CMyStatic	m_Sta2337;
	CMyStatic	m_Sta2335;
	CMyStatic	m_Sta2334;
	CMyStatic	m_Sta2348;
	CMyStatic	m_Sta2347;
	CMyStatic	m_Sta2346;
	CMyStatic	m_Sta2333;
	CMyStatic	m_Sta2342;
	CMyStatic	m_Sta2341;
	CMyStatic	m_Sta2354;
	CMyStatic	m_Sta2353;
	CMyStatic	m_Sta2352;
	CMyStatic	m_Sta2340;
	CMyStatic	m_Sta2357;
	CMyStatic	m_Sta2356;
	CMyStatic	m_Sta2355;
	CMyStatic	m_Sta2358;
	CMyStatic	m_Sta2344;
	CMyStatic	m_Sta2343;
	CMyStatic*	m_pStaEudNameT[3] ;
	CMyStatic*	m_pStaEudName[3] ;
	CMyStatic*	m_pStaEudTypeT[3] ;
	CMyStatic*	m_pStaEudType[3] ;
	CMyStatic*	m_pStaStarT[3] ;
	CMyStatic*	m_pStaStar[3] ;
	CMyStatic*	m_pStaBonusT[3] ;
	CMyStatic*	m_pStaBonus[3] ;
	CMyStatic*	m_pStaGradeT[3] ;
	CMyStatic*	m_pStaGrade[3] ;
	CMyStatic*	m_pStaTalentT[3] ;
	CMyStatic*	m_pStaTalent[3] ;
	CMyStatic*	m_pStaTalentName[3] ;
	DWORD		m_dwColorTitle ;
	DWORD		m_dwColorValue ;
	DWORD		m_dwColorBonus ;
	DWORD		m_dwColorNone ;
	CMyStatic*	m_pStaCounsellor[3] ;
	CMyStatic*	m_pStaCounsellorT[3] ;
	CMyStatic*	m_pStaCounsellorBonus[3] ;

	public:
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);

protected:
	void	Reset () ;
	void	ShowEudemonRow ( int nIndex, BOOL bRanked ) ;
	void	SetEudemonRow ( int nIndex, UINT uRank, int nBonus, CItem* pItem, BOOL bRanked ) ;
	void	SetEudemonGrade ( int nIndex, UINT uRank ) ;
	int		GetTalentValue ( CItem* pItem, int nTalent ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnSecret2210();
	afx_msg void OnBtnSecret2211();
	afx_msg void OnBtnSecret2212();
	afx_msg void OnBtnSecret2215();
	afx_msg void OnBtnSecret2216();
	afx_msg void OnBtnSecret2214();
	afx_msg void OnBtnSecret2213();
	afx_msg void OnBtnSecret2219();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPotencyOtherProbe ;
};

#endif
