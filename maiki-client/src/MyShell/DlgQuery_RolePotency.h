#if !defined(AFX_DLGQUERY_ROLEPOTENCY_H__INCLUDED_)
#define AFX_DLGQUERY_ROLEPOTENCY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"

class CDlgQuery_RolePotency : public CMyDialog
{
public:
	CDlgQuery_RolePotency(CWnd* pParent = NULL);
	virtual BOOL Show ( ) ;
	void ClearPotency ( ) ;
	void SetPotency ( ) ;
	void OpenPotency ( DWORD dwData ) ;

	DWORD		m_dwOpenData ;
	enum { IDD = 429 };
	CMyStatic	m_StaCastleValue;
	CMyStatic	m_StaCastlePotency;
	CMyStatic	m_StaCastleTitle;
	CMyStatic	m_StaEquipBonus;
	CMyImage	m_ImgBar5;
	CMyImage	m_ImgBar4;
	CMyImage	m_ImgBar3;
	CMyImage	m_ImgBar2;
	CMyImage	m_ImgBar1;
	CMyButton	m_BtnSecret4;
	CMyButton	m_BtnSecret3;
	CMyButton	m_BtnSecret2;
	CMyButton	m_BtnSecret1;
	CMyStatic	m_StaSetCount;
	CMyStatic	m_StaSetCountValue;
	CMyStatic	m_StaDouble;
	CMyStatic	m_StaOtherPotency;
	CMyStatic	m_StaOtherValue;
	CMyStatic	m_StaOther;
	CMyButton	m_BtnDetail;
	CMyStatic	m_StaSetLevel;
	CMyStatic	m_StaBonusHead;
	CMyStatic	m_StaBonusLine;
	CMyStatic	m_StaSuperGemTitle;
	CMyStatic	m_StaSuperGemValue;
	CMyStatic	m_StaSuperGem;
	CMyStatic	m_StaSuperGemPotency;
	CMyStatic	m_StaGemValue;
	CMyStatic	m_StaGemPotency;
	CMyStatic	m_StaGem;
	CMyStatic	m_StaGemTitle;
	CMyStatic	m_StaTotal;
	CMyStatic	m_StaHoles;
	CMyStatic	m_StaAddition;
	CMyStatic	m_StaLev;
	CMyStatic	m_StaTotalTitle;
	CMyStatic	m_StaBaseHead;
	CMyStatic	m_StaHolesTitle;
	CMyStatic	m_StaAdditionTitle;
	CMyStatic	m_StaQualityTitle;
	CMyStatic	m_StaLevTitle;
	CMyStatic	m_StaBaseLine;
	CMyStatic	m_StaPetRank3;
	CMyStatic	m_StaPetRank2;
	CMyStatic	m_StaPetRank1;
	CMyStatic	m_StaPetName3;
	CMyStatic	m_StaPetName2;
	CMyStatic	m_StaPetName1;
	CMyStatic	m_StaHolesValue;
	CMyStatic	m_StaAdditionValue;
	CMyStatic	m_StaQualityValue;
	CMyStatic	m_StaLevValue;
	CMyStatic	m_StaPetPotency3;
	CMyStatic	m_StaPetPotency2;
	CMyStatic	m_StaPetPotency1;
	CMyStatic	m_StaHolesPotency;
	CMyStatic	m_StaAdditionPotency;
	CMyStatic	m_StaQualityPotency;
	CMyStatic	m_StaLevPotency;
	CMyStatic	m_StaPetPotencyTitle3;
	CMyStatic	m_StaPetPotencyTitle2;
	CMyStatic	m_StaPetPotencyTitle1;
	CMyButton	m_BtnOk;
	CMyStatic	m_StaTitle;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	afx_msg void OnBtnHelp();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnDetail();
	afx_msg void OnBtnSecret1();
	afx_msg void OnBtnSecret2();
	afx_msg void OnBtnSecret3();
	afx_msg void OnBtnSecret4();
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
};

#endif
