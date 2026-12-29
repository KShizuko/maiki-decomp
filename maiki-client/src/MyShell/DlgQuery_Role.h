#if !defined(AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_)
#define AFX_DLGQUERY_ROLE_H__7F2EE870_574F_4B36_890C_111149EC92EF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"

class CDlgQuery_Role : public CMyDialog
{
public:
	void Show ( int xPos, int yPos );
	CDlgQuery_Role(CWnd* pParent = NULL);
	void SetRoleInfo () ;
	void SetBlessInfo () ;

private:
	CPoint	m_DlgPnt ;
	int		m_nShowType ;
public:
	enum { IDD = IDD_DIALOG_QUERY_ROLE };
	CMyStatic	m_StaSoul;
	CMyStatic	m_StaSoulTitle;
	CMyImage	m_ImgExpBall;
	CMyButton	m_BtnBuyIcon;
	CMyStatic	m_StaBless;
	CMyStatic	m_StaBlessTitle;
	CMyButton	m_BtnBless;
	CMyButton	m_BtnDetail;
	CMyStatic	m_StaPotencyTitle;
	CMyStatic	m_StaPotency;
	CMyStatic	m_StaMana;
	CMyStatic	m_StaLife;
	CMyImage	m_ImgLansquenet;
	CMyImage	m_ImgNoble;
	CMyImage	m_ImgLansquenetTxt;
	CMyImage	m_ImgNoblesseTxt;
	CMyImage	m_ImgFace;
	CMyStatic	m_StaTutorLevTitle;
	CMyStatic	m_StaTutorLev;
	CMyStatic	m_StaTutorExpTitle;
	CMyStatic	m_StaTutorExp;
	CMyStatic	m_StaDefTitle;
	CMyStatic	m_StaPkTitle;
	CMyStatic	m_StaName;
	CMyStatic	m_StaManaTitle;
	CMyStatic	m_StaMagicDefTitle;
	CMyStatic	m_StaMagicDef;
	CMyStatic	m_StaMagicAtkTitle;
	CMyStatic	m_StaMagicAtk;
	CMyStatic	m_StaLifeTitle;
	CMyStatic	m_StaLevTitle;
	CMyStatic	m_StaHitTitle;
	CMyStatic	m_StaHit;
	CMyStatic	m_StaDodgeTitle;
	CMyStatic	m_StaDodge;
	CMyStatic	m_StaFereTitle;
	CMyStatic	m_StaAtkTitle;
	CMyStatic	m_StaAtk;
	CMyStatic	m_StaDef;
	CMyStatic	m_StaPk;
	CMyStatic	m_StaLev;
	CMyStatic	m_StaFere;
	CMyStatic	m_StaFamor;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBtnDetail();
	afx_msg void OnBtnBless();
	afx_msg void OnBtnBuyIcon();
	DECLARE_MESSAGE_MAP()

	friend struct DlgQuery_RoleProbe ;
};

#endif
