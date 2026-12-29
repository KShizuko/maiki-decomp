#if !defined(AFX_DLGMONSTER_H__227D9936_2845_4E23_9D6F_A43CE7A80C0A__INCLUDED_)
#define AFX_DLGMONSTER_H__227D9936_2845_4E23_9D6F_A43CE7A80C0A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyCheck.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyEdit.h"
#include "MyGrid.h"
#include "MyButton.h"
#include "MySlider.h"
#include "3DSimpleRole.h"
#include "RoleEffect.h"
#include <vector>
#include "DlgEidolonSac.h"
#include "DlgMonsterSkill.h"
#include "DlgMonsterDetail.h"
#include "DlgMonsterDetail2.h"

class CDlgMonster : public CMyDialog
{
public:
	friend class CMyShellDlg;
	friend class CDlgMain;
	OBJID GetCurMonsterID();
	void DropMonster();
	void ResetMonsterDlg();
	void SetMonsterList();
	void SetCurMonster(int nIndex);
	int  GetCurMonster();
	void ClearMonsterList();
	void CancelRename();
	void RenameMonster(char* szName);
	BOOL CanEvolve(int nIndex);
	virtual BOOL Show();
	virtual void AfterCreate();
	void StartEvolveAll();
	BOOL CanEvolveAll2();
	void UseExpball(int nMode);
	void SetCheckIn(BOOL bCheckIn);
	void SetContrast(BOOL bContrast);
	void SetTrade(BOOL bTrade);
	void RegisterMonster(int nRow);
	static void RideEudemon(OBJID idItem);
	BOOL HasForgetFocus();
	void ShowClockFresh(OBJID idItem);
	void SetData301FC(BYTE btData);
	void SetData30208(BYTE btData);
	void SetData1E0(DWORD dwData);
	void SetData1E4(OBJID idData);
	void SetData30209(BYTE btData);

	CDlgMonster(CWnd* pParent = NULL);
	BYTE	m_btMode;
	std::vector<OBJID>	m_setData0E4;
	DWORD	m_dwDataF4;
	DWORD	m_dwDataF8;
	int		m_iCurMonster;
	void	SetCurMonsterIndex(int nIndex);
private:
	BYTE	m_btData68[8];
public:
	void	SetListType(int nListType);
	int		m_nListType;
	int		m_nPage;
	int		m_nCurRow;
private:
	BYTE	m_btData114;
public:
	BYTE	m_btData115;
	std::vector<DWORD>	m_setData118;
	std::vector<DWORD>	m_setData128;
	DWORD	m_dwData138;
	int		m_nData13C;
	DWORD	m_dwData140;
	DWORD	m_dwData144;
	DWORD	m_dwData148;
	DWORD	m_dwData14C;
	DWORD	m_dwData150;
	DWORD	m_dwData154;
	int		m_nData158;
	DWORD	m_dwData15C;
	char	m_szAniLocked[64];
	char	m_szAniNewLocked[64];
	DWORD	m_dwData1E0;
	OBJID	m_idData1E4;
	BOOL	m_bForgetFocus[5];
	CDlgMonsterSkill	m_DlgMonsterSkill;
	CDlgEidolonSac	m_DlgEidolonSac;
	CDlgMonsterDetail	m_DlgMonsterDetail;
	CDlgMonsterDetail2	m_DlgMonsterDetail2;
private:
	CMyButton*	m_pBtnContrast[4];
	CMyButton*	m_pBtnPurchase[4];
	CMyButton*	m_pBtnEvolve[4];
	CMyImage*	m_pImgHead[4];
	CMyEdit*	m_pEdtName[4];
	CMyButton*	m_pBtnCall[4];
	CMyImage*	m_pImgBg[4];
	CMyStatic*	m_pStaIdent[4];
	CMyStatic*	m_pStaLevel[4];
	CMyStatic*	m_pStaQuality[4];
	CMyImage*	m_pImgMood[4];
	CMyStatic*	m_pStaRebirth[4];
	CMyImage*	m_pImgRebirth[4];
	CMyImage*	m_pImgSuspicious[4];
	CMyButton*	m_pBtnAttach[4];
public:
	CMyImage*	m_pImgCrown[4];
private:
	CMyImage*	m_pImgAffinity[4];
	CMyButton*	m_pBtnRename[4];
	CMyButton*	m_pBtnCheckIn[4];
	CMyButton*	m_pBtnEudStone[4];
	CMyButton*	m_pBtnTrade[4];
	CMyButton*	m_pBtnAppraise[4];
	CMyImage*	m_pImgLock[4];
	CMyImage*	m_pImgBound[4];
	CMyImage*	m_pImgUnbind[4];
	CMyButton*	m_pBtnRegister[4];
	CMyButton*	m_pBtnRide[4];
	CMyButton*	m_pBtnForget[5];
	CMyButton*	m_pBtnEnrol[4];
	CMyImage*	m_pImgCounsel[4];
	CMyButton*	m_pBtnMagicFix[4];
	CMyImage*	m_pImgRefine[4];
	CMyImage*	m_pImgSpecialBuy[4];
	BOOL		m_bMagicFixed[4];
	CMyButton*	m_pBtnTotem[4];
public:
	enum { IDD = IDD_DIALOG_MONSTER };
	CMyImage	m_ImgSpecialBuy4;
	CMyImage	m_ImgSpecialBuy3;
	CMyImage	m_ImgSpecialBuy2;
	CMyImage	m_ImgSpecialBuy1;
	CMyButton	m_BtnTotem4;
	CMyButton	m_BtnTotem3;
	CMyButton	m_BtnTotem2;
	CMyButton	m_BtnTotem1;
	CMyImage	m_ImgRefine4;
	CMyImage	m_ImgRefine3;
	CMyImage	m_ImgRefine1;
	CMyImage	m_ImgRefine2;
	CMyButton	m_BtnMagicFix4;
	CMyButton	m_BtnMagicFix3;
	CMyButton	m_BtnMagicFix2;
	CMyButton	m_BtnMagicFix1;
	CMyImage	m_ImgCounsel4;
	CMyImage	m_ImgCounsel3;
	CMyImage	m_ImgCounsel2;
	CMyImage	m_ImgCounsel1;
	CMyCheck	m_ChkCounsel;
	CMyImage	m_ImgSuspicious4;
	CMyImage	m_ImgSuspicious3;
	CMyImage	m_ImgSuspicious2;
	CMyImage	m_ImgSuspicious1;
	CMyButton	m_BtnEnrol4;
	CMyButton	m_BtnEnrol3;
	CMyButton	m_BtnEnrol2;
	CMyButton	m_BtnEnrol1;
	CMyButton	m_BtnForget4;
	CMyButton	m_BtnForget3;
	CMyButton	m_BtnForget2;
	CMyButton	m_BtnForget5;
	CMyButton	m_BtnForget1;
	CMyStatic	m_StaPageNum;
	CMyButton	m_BtnUpRoll;
	CMyImage	m_ImgUnbind4;
	CMyImage	m_ImgUnbind3;
	CMyImage	m_ImgUnbind2;
	CMyImage	m_ImgUnbind1;
	CMyButton	m_BtnRide1;
	CMyButton	m_BtnRide2;
	CMyButton	m_BtnRide3;
	CMyButton	m_BtnRide4;
	CMyButton	m_BtnRegister4;
	CMyButton	m_BtnRegister3;
	CMyButton	m_BtnRegister2;
	CMyButton	m_BtnRegister1;
	CMyImage	m_ImgBound4;
	CMyImage	m_ImgBound3;
	CMyImage	m_ImgBound2;
	CMyImage	m_ImgBound1;
	CMyButton	m_BtnContrast3;
	CMyButton	m_BtnContrast4;
	CMyButton	m_BtnContrast2;
	CMyButton	m_BtnContrast1;
	CMyImage	m_ImgLock4;
	CMyImage	m_ImgLock3;
	CMyImage	m_ImgLock2;
	CMyImage	m_ImgLock1;
	CMyButton	m_BtnAppraise4;
	CMyButton	m_BtnAppraise3;
	CMyButton	m_BtnAppraise2;
	CMyButton	m_BtnAppraise1;
	CMyButton	m_BtnPurchase4;
	CMyButton	m_BtnPurchase3;
	CMyButton	m_BtnPurchase2;
	CMyButton	m_BtnPurchase1;
	CMyButton	m_BtnTrade4;
	CMyButton	m_BtnTrade3;
	CMyButton	m_BtnTrade2;
	CMyButton	m_BtnTrade1;
	CMyButton	m_BtnEudStone4;
	CMyButton	m_BtnEudStone3;
	CMyButton	m_BtnEudStone2;
	CMyButton	m_BtnEudStone1;
	CMyImage	m_ImgBack2;
	CMyButton	m_BtnCheckIn4;
	CMyButton	m_BtnCheckIn3;
	CMyButton	m_BtnCheckIn2;
	CMyButton	m_BtnCheckIn1;
	CMyButton	m_BtnDownRoll;
	CMyButton	m_BtnRename4;
	CMyButton	m_BtnRename3;
	CMyButton	m_BtnRename2;
	CMyButton	m_BtnRename1;
	CMyImage	m_ImgAffinity4;
	CMyImage	m_ImgAffinity3;
	CMyImage	m_ImgAffinity2;
	CMyImage	m_ImgAffinity1;
	CMyButton	m_BtnEvolveAll;
	CMyImage	m_ImgCrown4;
	CMyImage	m_ImgCrown3;
	CMyImage	m_ImgCrown2;
	CMyImage	m_ImgCrown1;
	CMyButton	m_Btn129D4;
	CMyButton	m_Btn12C88;
	CMyButton	m_Btn12F3C;
	CMyButton	m_Btn131F0;
	CMyButton	m_BtnAttach1;
	CMyButton	m_BtnAttach2;
	CMyButton	m_BtnAttach3;
	CMyButton	m_BtnAttach4;
	CMyButton	m_BtnCall4;
	CMyButton	m_BtnCall3;
	CMyButton	m_BtnCall2;
	CMyButton	m_BtnCall1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyStatic	m_StaRebirth3;
	CMyStatic	m_StaRebirth2;
	CMyStatic	m_StaRebirth1;
	CMyStatic	m_StaRebirth4;
	CMyImage	m_ImgRebirth1;
	CMyImage	m_ImgRebirth2;
	CMyImage	m_ImgRebirth3;
	CMyImage	m_ImgRebirth4;
	CMyImage	m_ImgHead1;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgMood1;
	CMyImage	m_ImgMood2;
	CMyImage	m_ImgMood3;
	CMyImage	m_ImgMood4;
	CMyImage	m_ImgBg4;
	CMyImage	m_ImgBg3;
	CMyImage	m_ImgBg2;
	CMyImage	m_ImgBg1;
	CMyEdit		m_EditMonster1;
	CMyEdit		m_EditMonster2;
	CMyEdit		m_EditMonster3;
	CMyEdit		m_EditMonster4;
	CMyButton	m_BtnEvolve1;
	CMyButton	m_BtnEvolve2;
	CMyButton	m_BtnEvolve3;
	CMyButton	m_BtnEvolve4;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaIdent1;
	CMyStatic	m_StaIdent2;
	CMyStatic	m_StaIdent3;
	CMyStatic	m_StaIdent4;
	CMyStatic	m_StaLevel1;
	CMyStatic	m_StaLevel2;
	CMyStatic	m_StaLevel3;
	CMyStatic	m_StaLevel4;
	CMyStatic	m_StaQuality1;
	CMyStatic	m_StaQuality2;
	CMyStatic	m_StaQuality3;
	CMyStatic	m_StaQuality4;
	CMyGrid		m_GriSkill;
	CMyCheck	m_ChkSkill;
	CMyCheck	m_ChkDetail;
	CMyButton	m_DropBtn;
	CMyCheck	m_ChkList;
	CMyCheck	m_ChkBook;
	CMyButton	m_BtnHelp;
	CMyButton	m_CloseBtn;
	CMySlider	m_Slider;
	CMyButton	m_BtnPageUp;
	CMyButton	m_BtnPageDown;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	OBJID m_CurMonsterID;
	C3DSimpleRole m_objSimpleRole;
	DWORD	m_dwData301B0;
	int		m_nPageAmount;

	BOOL IsRowValid(int nRow);
	void CallMonster(int nRow);
	void AttachMonster(int nRow);
	void SelectMonster(int nRow);
	void EvolveMonster(int nRow);
	BOOL IsEvolved(int nIndex);
	void SetSkillGrid();
	void ShowSelect();
	void EnableRows(BYTE btEnable);
	void OnMonsterDrop();
	void ShowEggTip();
	void CheckEvolveAll();
	void PushData0E4(DWORD dwData);
	void QueryCrown(OBJID idItem, int nIndex);
	BOOL CallEvolveMonster(OBJID idItem);
	void KillEvolveMonsters();
	BOOL CanEvolveAll();
	void PostRowItem(int nRow, int nMode);
	void PostItemMode(int nMode, OBJID idItem);
	void UseEudStone(int nRow);
	BOOL FindExpball(int nMode);
	BOOL FindExpcrystal();
	BOOL CallExpballTarget();
	BOOL CheckExpcrystalTarget();
	BOOL CheckExpballTarget();
	void OnRenameRow(int nRow);
	void AppraiseMonster(int nRow);
	void PurchaseMonster(int nRow);
	void ForgetTalent(int nIndex);
	BOOL FindSpecialExpball();

	afx_msg void OnBtnAttach1();
	afx_msg void OnBtnAttach2();
	afx_msg void OnBtnAttach3();
	afx_msg void OnBtnAttach4();
	afx_msg void OnImgHead1();
	afx_msg void OnImgHead2();
	afx_msg void OnImgHead3();
	afx_msg void OnImgHead4();
	afx_msg void OnBtnCall1();
	afx_msg void OnBtnCall2();
	afx_msg void OnBtnCall3();
	afx_msg void OnBtnCall4();
	afx_msg void OnBtnEvolve1();
	afx_msg void OnBtnEvolve2();
	afx_msg void OnBtnEvolve3();
	afx_msg void OnBtnEvolve4();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnChkSkill();
	afx_msg void OnChkBook();
public:
	afx_msg void OnChkList();
protected:
	afx_msg void OnBtnClose();
	afx_msg void OnBtnDrop();
	afx_msg void OnChkDetail();
	afx_msg void OnBtnPagedown();
	afx_msg void OnBtnPageup();
	afx_msg void OnBtnPrev();
	afx_msg void OnBtnNext();
	afx_msg void OnImgCrown1();
	afx_msg void OnImgCrown2();
	afx_msg void OnImgCrown3();
	afx_msg void OnImgCrown4();
	afx_msg void OnBtnEvolveAll();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnRename1();
	afx_msg void OnBtnRename2();
	afx_msg void OnBtnPurchase4();
	afx_msg void OnBtnPurchase3();
	afx_msg void OnBtnPurchase1();
	afx_msg void OnBtnPurchase2();
	afx_msg void OnBtnRename3();
	afx_msg void OnBtnRename4();
	afx_msg void OnBtnDownRoll();
	afx_msg void OnBtnCheckIn1();
	afx_msg void OnBtnCheckIn2();
	afx_msg void OnBtnCheckIn3();
	afx_msg void OnBtnCheckIn4();
	afx_msg void OnBtnTrade1();
	afx_msg void OnBtnTrade2();
	afx_msg void OnBtnTrade3();
	afx_msg void OnBtnTrade4();
	afx_msg void OnBtnTotem1();
	afx_msg void OnBtnTotem2();
	afx_msg void OnBtnTotem3();
	afx_msg void OnBtnTotem4();
	afx_msg void OnBtnEudStone1();
	afx_msg void OnBtnEudStone2();
	afx_msg void OnBtnEudStone3();
	afx_msg void OnBtnEudStone4();
	afx_msg void OnBtnAppraise1();
	afx_msg void OnBtnAppraise2();
	afx_msg void OnBtnAppraise3();
	afx_msg void OnBtnAppraise4();
	afx_msg void OnBtnContrast1();
	afx_msg void OnBtnContrast2();
	afx_msg void OnBtnContrast3();
	afx_msg void OnBtnContrast4();
	afx_msg void OnBtnRegister1();
	afx_msg void OnBtnRegister2();
	afx_msg void OnBtnRegister3();
	afx_msg void OnBtnRegister4();
	afx_msg void OnBtnRide1();
	afx_msg void OnBtnRide2();
	afx_msg void OnBtnRide3();
	afx_msg void OnBtnRide4();
	afx_msg void OnBtnUpRoll();
	afx_msg void OnBtnForget1();
	afx_msg void OnBtnForget2();
	afx_msg void OnBtnForget3();
	afx_msg void OnBtnForget4();
	afx_msg void OnBtnForget5();
	afx_msg void OnChkCounsel();
	afx_msg void OnImgCounsel();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
private:
	CRect				m_PrgMonstName[4];
	DWORD				m_dwData301F8;
	BYTE				m_btData301FC;
	DWORD				m_dwData30200;
	int					m_nAniFrames;
	BYTE				m_btData30208;
	BYTE				m_btData30209;
	CRoleEffect			m_objEffect;
	std::vector<OBJID>	m_setData30220;
	int					m_nData30230;
	int					m_nData30234;

	friend struct DlgMonsterProbe ;
};

#endif
