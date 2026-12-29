#if !defined(AFX_DLGPETANIMA_H__INCLUDED_)
#define AFX_DLGPETANIMA_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyCheck.h"
#include "MySlider.h"
#include "MyList.h"
#include <vector>

const int PETANIMA_PAGE_AMOUNT		= 8 ;
const int COUNSELLORTUTOR_TOPIC_AMOUNT	= 11 ;

struct PetAnimaInfo
{
	OBJID	idItem ;
	int		nData ;
};

class CDlgPetAnima : public CMyDialog
{
public:
	CDlgPetAnima(CWnd* pParent = NULL);

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	Refresh		();

private:
	void	Reset		();
	void	Select		( int nIndex );

public:
	enum { IDD = 485 };
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyButton	m_BtnReSign8;
	CMyButton	m_BtnReSign7;
	CMyButton	m_BtnReSign6;
	CMyButton	m_BtnReSign5;
	CMyButton	m_BtnReSign4;
	CMyButton	m_BtnReSign3;
	CMyButton	m_BtnReSign2;
	CMyButton	m_BtnReSign1;
	CMyButton	m_BtnRelease8;
	CMyButton	m_BtnRelease7;
	CMyButton	m_BtnRelease6;
	CMyButton	m_BtnRelease5;
	CMyButton	m_BtnRelease4;
	CMyButton	m_BtnRelease3;
	CMyButton	m_BtnRelease2;
	CMyButton	m_BtnRelease1;
	CMyButton	m_BtnBgPos;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose2;
	CMyStatic	m_StaStar8;
	CMyStatic	m_StaStar7;
	CMyStatic	m_StaStar6;
	CMyStatic	m_StaStar5;
	CMyStatic	m_StaStar4;
	CMyStatic	m_StaStar3;
	CMyStatic	m_StaStar2;
	CMyStatic	m_StaStar1;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyImage	m_ImgHead8;
	CMyImage	m_ImgHead7;
	CMyImage	m_ImgHead6;
	CMyImage	m_ImgHead5;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead1;
	CMyImage	m_ImgHead2;
	CMyButton	m_BtnSign1;
	CMyButton	m_BtnOK;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnSign8;
	CMyButton	m_BtnSign7;
	CMyButton	m_BtnSign6;
	CMyButton	m_BtnSign5;
	CMyButton	m_BtnSign4;
	CMyButton	m_BtnSign3;
	CMyButton	m_BtnSign2;
	int			m_nMode;
	char		m_szRelieved[32];
	char		m_szRelieve[32];
	char		m_szNameBg[32];
	char		m_szSign[32];
	char		m_szBtnOK[32];
	char		m_szBtnClose[32];
	char		m_szSigned[32];
	std::vector<PetAnimaInfo>	m_setInfo;
	OBJID		m_idChosen;
	CMyStatic*	m_pStaName[PETANIMA_PAGE_AMOUNT];
	CMyStatic*	m_pStaStar[PETANIMA_PAGE_AMOUNT];
	CMyButton*	m_pBtnSign[PETANIMA_PAGE_AMOUNT];
	CMyImage*	m_pImgHead[PETANIMA_PAGE_AMOUNT];
	CMyButton*	m_pBtnRelease[PETANIMA_PAGE_AMOUNT];
	CMyButton*	m_pBtnReSign[PETANIMA_PAGE_AMOUNT];
	int			m_nPage;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOK();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnPageL();
	afx_msg void OnBtnPageR();
	DECLARE_MESSAGE_MAP()

	friend struct DlgPetAnimaProbe ;
};

class CDlgCounsellorTutor : public CMyDialog
{
public:
	CDlgCounsellorTutor(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	SetTopic	( int nType );

private:
	void	ResetTopic	( int nType );
	void	CheckTopic	( int nIndex );
	void	ShowLines	( int x, int y );

public:
	enum { IDD = 658 };
	CMyStatic	m_StaPage;
	CMyButton	m_BtnPageR;
	CMyButton	m_BtnPageL;
	CMyImage	m_ImgFrame;
	CMySlider	m_Slider;
	CMyButton	m_BtnOK;
	CMyList		m_List;
	CMyStatic	m_StaTitle;
	CMyCheck	m_Chk3175;
	CMyCheck	m_Chk3173;
	CMyCheck	m_Chk3174;
	CMyCheck	m_Chk3176;
	CMyCheck	m_Chk3172;
	CMyCheck	m_Chk3178;
	CMyCheck	m_Chk3171;
	CMyCheck	m_Chk3177;
	CMyCheck	m_Chk3182;
	CMyCheck	m_Chk3183;
	CMyCheck	m_Chk3184;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	int			m_nPage;
	CMyCheck*	m_pChkTopic[COUNSELLORTUTOR_TOPIC_AMOUNT];
	int			m_nType;
	int			m_nLines;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnHelp();
	afx_msg void OnChk3182();
	afx_msg void OnChk3177();
	afx_msg void OnChk3171();
	afx_msg void OnChk3178();
	afx_msg void OnChk3172();
	afx_msg void OnChk3176();
	afx_msg void OnChk3174();
	afx_msg void OnChk3173();
	afx_msg void OnChk3175();
	afx_msg void OnChk3183();
	afx_msg void OnChk3184();
	afx_msg void OnBtnPageR();
	afx_msg void OnBtnPageL();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCounsellorTutorProbe ;
};

#endif
