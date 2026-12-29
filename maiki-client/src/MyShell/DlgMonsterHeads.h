#if !defined(AFX_DLGMONSTERHEADS_H__39D297D5_A47E_43DE_A97D_50B271D2FFCC__INCLUDED_)
#define AFX_DLGMONSTERHEADS_H__39D297D5_A47E_43DE_A97D_50B271D2FFCC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyProgress.h"
#include "RoleEffect.h"
#include <vector>

class CDlgMonsterHeads : public CMyDialog
{
private:
	BOOL m_bHeadClick1;
	BOOL m_bHeadClick2;
	BOOL m_bHeadClick3;
	BOOL m_bHeadClick4;

	BOOL m_bExpShow1;
	BOOL m_bExpShow2;
	BOOL m_bExpShow3;
	BOOL m_bExpShow4;
	CRect m_rcExp1;
	CRect m_rcExp2;
	CRect m_rcExp3;
	CRect m_rcExp4;

	DWORD  m_Hp1;
	DWORD  m_Hp2;
	DWORD  m_Hp3;
	DWORD  m_Hp4;

	DWORD  m_Exp1;
	DWORD  m_Exp2;
	DWORD  m_Exp3;
	DWORD  m_Exp4;

	DWORD  m_Xp1;
	DWORD  m_Xp2;
	DWORD  m_Xp3;
	DWORD  m_Xp4;

	bool	m_bAttached;

	std::vector<OBJID>	m_setMonsterHead;
	OBJID			m_setMonsterCall[12];

	CRoleEffect		m_EffectTip;
	DWORD			m_dwTipTime;
	CMyImage*		m_pImgHead[4];
	OBJID			m_idGenius;
	int				m_nGenius;
	int				m_nWidth;

	CMyPos GetEffectHeadPos(int x, int y);
public:
	BOOL KillMonster(OBJID idMonster);
	BOOL CallMonster(OBJID idMonster);
	void AddCallMonster(OBJID idMonster);
	void DelCallMonster(OBJID idMonster);
	void UpdataCallMonster();
	void FlashMonsterHeads();
	void FlashMonsterStatus();
	int  ShowProgressInfo();
	void ResetCallMonster();
	void AddEffect(char* szEffect, OBJID idPet);
	void ClearEffect();
	void UpdateMonsterHeads();
	void ArrangeMonsterHeads();
	bool GetCallGuidePos(int* pX, int* pY);
	bool GetNextGuidePos(int* pX, int* pY);
	bool GetHeadPos(int* pX, int* pY, OBJID idMonster);
	void LoadMonsterHeads();
	void SortMonsterHeads();
	void ShowLoyaltyEffect();
private:
	int		m_nPage;
	bool	m_bExpand;
	DWORD	m_dwData16C[2];
	BOOL	m_bFirstOut;
	CMyImage*		m_pHeadImg[4];
	CMyStatic*		m_pStaName[4];
	CMyStatic*		m_pStaExp[4];
	CMyProgress*	m_pPrgHp[4];
	CMyProgress*	m_pPrgExp[4];
	CMyProgress*	m_pPrgXp[4];
	CMyImage*		m_pImgBuy[4];
	CMyButton*		m_pBtnCall[4];
	CMyButton*		m_pBtnAttach[4];
	CMyImage*		m_pImgOrder[4];
	CMyButton*		m_pBtnGenius[4];
	CMyStatic*		m_pImgHeadBack[4];
	CMyStatic*		m_pStaLev[4];
	CMyButton*		m_pBtnRide[4];
	CMyStatic*		m_pStaXp[4];
	CMyStatic*		m_pStaHp[4];
	CRoleEffect*	m_pEffectHead[4];
public:

	CRoleEffect m_EffectHead1;
	CRoleEffect m_EffectHead2;
	CRoleEffect m_EffectHead3;
	CRoleEffect m_EffectHead4;

	void ReCallMonsters();
	void ResetMonsterHeads();
	void HideAttachBtns();
	void SetMonsterHeads(OBJID idMonster);
	virtual BOOL Show();
	CDlgMonsterHeads(CWnd* pParent = NULL);
	virtual ~CDlgMonsterHeads();

	enum { IDD = 363 };
	CMyButton	m_BtnRide4;
	CMyButton	m_BtnRide3;
	CMyButton	m_BtnRide2;
	CMyButton	m_BtnRide1;
	CMyImage	m_ImgBuy4;
	CMyImage	m_ImgBuy3;
	CMyImage	m_ImgBuy2;
	CMyImage	m_ImgBuy1;
	CMyImage	m_ImgOrder1;
	CMyImage	m_ImgOrder2;
	CMyImage	m_ImgOrder3;
	CMyImage	m_ImgOrder4;
	CMyButton	m_BtnGenius4;
	CMyButton	m_BtnGenius3;
	CMyButton	m_BtnGenius2;
	CMyButton	m_BtnGenius1;
	CMyStatic	m_StaLev4;
	CMyStatic	m_StaXp4;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaHp4;
	CMyStatic	m_StaExp4;
	CMyProgress	m_ProgressXp4;
	CMyProgress	m_ProgressHp4;
	CMyProgress	m_ProgressExp4;
	CMyStatic	m_ImgHeadBack4;
	CMyImage	m_ImgHead4;
	CMyButton	m_BtnCall4;
	CMyButton	m_BtnAttach4;
	CMyStatic	m_StaLev3;
	CMyStatic	m_StaLev2;
	CMyStatic	m_StaLev1;
	CMyStatic	m_StaXp1;
	CMyStatic	m_StaXp2;
	CMyStatic	m_StaXp3;
	CMyStatic	m_StaHp1;
	CMyStatic	m_StaHp2;
	CMyStatic	m_StaHp3;
	CMyStatic	m_StaExp1;
	CMyStatic	m_StaExp2;
	CMyStatic	m_StaExp3;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyProgress	m_ProgressXp3;
	CMyProgress	m_ProgressXp2;
	CMyProgress	m_ProgressXp1;
	CMyProgress	m_ProgressHp3;
	CMyProgress	m_ProgressHp2;
	CMyProgress	m_ProgressHp1;
	CMyProgress	m_ProgressExp3;
	CMyProgress	m_ProgressExp2;
	CMyProgress	m_ProgressExp1;
	CMyStatic	m_ImgHeadBack3;
	CMyStatic	m_ImgHeadBack2;
	CMyStatic	m_ImgHeadBack1;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead1;
	CMyButton	m_BtnCall3;
	CMyButton	m_BtnCall2;
	CMyButton	m_BtnCall1;
	CMyButton	m_BtnAttach3;
	CMyButton	m_BtnAttach2;
	CMyButton	m_BtnAttach1;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;
	CMyButton	m_BtnDisplay;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	bool CanCallMonster();
	void UpdateTyroHelp();
	void CheckGenius();
	void ShowMonsterTip();
	void ShowOrderTip();
	void OnDblClkHead(int nIndex);
	void SplitTipText(char* pszText, int nWidth, int** ppLine, int nMax, int* pnLines);
	void ShowTipText(int x, int y, char* pszText, int* pLine, int nLines, int nWidth, int nFontSize, DWORD dwColor);

	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnAttach1();
	afx_msg void OnBtnAttach2();
	afx_msg void OnBtnAttach3();
	afx_msg void OnBtnAttach4();
	afx_msg void OnBtnCall1();
	afx_msg void OnBtnCall2();
	afx_msg void OnBtnCall3();
	afx_msg void OnBtnCall4();
	afx_msg void OnImgHead1();
	afx_msg void OnImgHead2();
	afx_msg void OnImgHead3();
	afx_msg void OnImgHead4();
	afx_msg void OnBtnPageUp();
	afx_msg void OnBtnPageDown();
	afx_msg void OnBtnDisplay();
	afx_msg void OnBtnGenius1();
	afx_msg void OnBtnGenius2();
	afx_msg void OnBtnGenius3();
	afx_msg void OnBtnGenius4();
	afx_msg void OnBtnRide1();
	afx_msg void OnBtnRide2();
	afx_msg void OnBtnRide3();
	afx_msg void OnBtnRide4();
	DECLARE_MESSAGE_MAP()

	friend struct DlgMonsterHeadsProbe ;
};

#endif
