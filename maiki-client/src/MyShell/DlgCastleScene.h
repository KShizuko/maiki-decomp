#if !defined(AFX_DLGCASTLESCENE_H__INCLUDED_)
#define AFX_DLGCASTLESCENE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyEdit.h"
#include "MyImage.h"
#include "MySlider.h"
#include "MyScrollButton.h"
#include "DlgCorpsAdBoard.h"
#include "RoleEffect.h"
#include "3DRoleDataEx.h"
#include <vector>
#include <map>

typedef std::map<SynCastleInfo*, CRoleEffect*>	MAP_CASTLESCENE_EFFECT;
typedef std::vector<SynCastleInfo*>				VECTOR_CASTLESCENE_INFO;

class CDlgCastleScene : public CMyDialog
{
public:
	CDlgCastleScene(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual void AfterCreate();
	virtual BOOL IsCaptureKey();

	void Refresh(int nMode, int nType);
	afx_msg void OnBtnDiplomacy();
	void RefreshAdBoard();
	void RefreshAffiche();
	void RefreshInstruct();
	void SetWait(bool bWait)	{ m_bWait = bWait ; }
	void ToggleDebug()			{ m_bDebug = !m_bDebug ; }

protected:
	void ClearInfo(int nType);
	void LoadBuilding();
	void ShowBackBuilding();
	void ShowBuilding();
	void SetButtonImage(int nType);
	void ClearEffect();
public:
	enum { IDD = 613 };
	CMyStatic	m_StaEmoney;
	CMyStatic	m_StaEmoneyData;
	CMyButton	m_BtnJobOrdain;
	CMyStatic	m_StaInstructText;
	CMyStatic	m_StaInstruct;
	CMyButton	m_BtnAfficheDetail;
	CMySlider	m_SliAffiche;
	CMyScrollButton	m_BtnAfficheDown;
	CMyScrollButton	m_BtnAfficheUp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnPage;
	CMyButton	m_BtnTotemAltar;
	CMyButton	m_BtnMagicGuild;
	CMyButton	m_BtnCorpsHall;
	CMyButton	m_BtnSoldierSmall;
	CMyButton	m_BtnSoldierBig;
	CMyButton	m_BtnCancelIssue;
	CMyButton	m_BtnIssue;
	CMyStatic	m_StaAfficheTime;
	CMyStatic	m_StaAfficheWriter;
	CMyStatic	m_StaHello;
	CMyStatic	m_StaAfficheTitle;
	CMyEdit		m_EdtAffiche;
	CMyButton	m_BtnHowUpCorpsGrade;
	CMyButton	m_BtnHowUpJob;
	CMyButton	m_BtnCorpsFrame;
	CMyButton	m_BtnAllOffer;
	CMyButton	m_BtnPersonnel;
	CMyButton	m_BtnAffichePos;
	CMyButton	m_BtnGetOut;
	CMyButton	m_BtnContribute;
	CMyButton	m_BtnDiplomacy;
	CMyButton	m_BtnMDetail;
	CMyStatic	m_StaPopulation;
	CMyStatic	m_StaPopulationText;
	CMyStatic	m_StaCorpsNameText;
	CMyStatic	m_StaCorpsLevel;
	CMyStatic	m_StaCorpsLevelText;
	CMyStatic	m_StaLeader;
	CMyStatic	m_StaLeaderText;
	CMyStatic	m_StaFund;
	CMyStatic	m_StaFundText;
	CMyStatic	m_StaPower;
	CMyStatic	m_StaPowerText;
	CMyStatic	m_StaRank;
	CMyStatic	m_StaRankText;
	CMyStatic	m_StaNameText;
	CMyStatic	m_StaMTreatment;
	CMyStatic	m_StaMTreatmentText;
	CMyStatic	m_StaMOffer;
	CMyStatic	m_StaMOfferText;
	CMyStatic	m_StaHTreatment;
	CMyStatic	m_StaHTreatmentText;
	CMyStatic	m_StaHOffer;
	CMyStatic	m_StaHOfferText;
	CMyImage	m_ImgCorpsBadge;
	CMyImage	m_ImgBadge;
	CMyImage	m_ImgFace;
	CMyButton	m_BtnRecruit;
	CMyButton	m_BtnMSecret;
	CMyButton	m_BtnMEudRegister;
	CMyButton	m_BtnMReconnoitre;
	CMyButton	m_BtnCorpsInfoPos;
	CMyButton	m_BtnSelfInfoPos;
	CMyButton	m_BtnHSecret;
	CMyButton	m_BtnHEudRegister;
	CMyButton	m_BtnHReconnoitre;
	CMyButton	m_BtnHDetail;
	CMyButton	m_BtnOffer;

	CRoleEffect					m_objEffect;
	VECTOR_CASTLESCENE_INFO		m_setEffectInfo;
	VECTOR_CASTLESCENE_INFO		m_setFrontInfo;
	VECTOR_CASTLESCENE_INFO		m_setBackInfo;
	bool						m_bPageDown;
	int							m_nMode;
	int							m_nType;
	bool						m_bWait;
	DWORD						m_dwWaitTime;
	bool						m_bDebug;
	bool						m_bLButton;
	bool						m_bRandom;
	CRect						m_rcFocus;
	bool						m_bAfficheDetail;
	MAP_CASTLESCENE_EFFECT		m_mapEffect;
	CDlgCorpsAdBoard			m_DlgAdBoard[3];

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOffer();
	afx_msg void OnBtnDetail();
	afx_msg void OnBtnReconnoitre();
	afx_msg void OnBtnEudRegister();
	afx_msg void OnBtnHSecret();
	afx_msg void OnBtnMSecret();
	afx_msg void OnBtnRecruit();
	afx_msg void OnBtnGetOut();
	afx_msg void OnBtnAllOffer();
	afx_msg void OnBtnPersonnel();
	afx_msg void OnBtnCorpsFrame();
	afx_msg void OnBtnHowUpJob();
	afx_msg void OnBtnHowUpCorpsGrade();
	afx_msg void OnBtnCancelIssue();
	afx_msg void OnBtnIssue();
	afx_msg void OnSetfocusEdtAffiche();
	afx_msg void OnBtnTotemAltar();
	afx_msg void OnBtnMagicGuild();
	afx_msg void OnBtnCorpsHall();
	afx_msg void OnBtnPage();
	afx_msg void OnBtnClose();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnBtnAfficheDetail();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	afx_msg void OnBtnJobOrdain();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCastleSceneProbe ;
};

#endif
