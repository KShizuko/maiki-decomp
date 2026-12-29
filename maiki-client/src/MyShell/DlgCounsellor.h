#if !defined(AFX_DLGCOUNSELLOR_H__INCLUDED_)
#define AFX_DLGCOUNSELLOR_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "MyButton.h"
#include "RoleEffect.h"
#include "3DSimpleRole.h"
#include <string>

const int COUNSELLOR_SLOT_AMOUNT	= 11 ;

class CDlgCounsellor : public CMyDialog
{
public:
	CDlgCounsellor(CWnd* pParent = NULL);
	virtual ~CDlgCounsellor();

	virtual BOOL Show();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	void	UpdateSlots			();
	void	ClearChoice			( int nKind );
	void	ShowAppointEffect	( int nKind );
	void	ShowRelieveEffect	( int nKind );

private:
	void		ResetSlots		();
	CPoint		ScreenToBg		( int x, int y );
	void		SetSlotTitle	( int nKind );
	void		RelieveSlot		( int nKind );
	void		ChooseChange	( int nKind );
	void		AskSecret		( int nKind );
	void		ChooseAppoint	( int nKind );
	const char*	GetSlotHelp		( int nKind );
	void		ShowSlotTip		( int x, int y );
	void		AskCrown		( int nKind );
	void		UpdateInfo		();
	void		ArrangeSlots	( int nColumns );

public:
	enum { IDD = 656 };
	CRoleEffect		m_objEffect;
	C3DSimpleRole	m_SimpleRole;
	int			m_nFocus;
	int			m_nChosen;
	std::string	m_strData184;
	OBJID		m_idDesc[COUNSELLOR_SLOT_AMOUNT];
	OBJID		m_idHelp[COUNSELLOR_SLOT_AMOUNT];
	OBJID		m_idName[COUNSELLOR_SLOT_AMOUNT];
	int			m_nAmount;
	CRect		m_rcClose;
	CRect		m_rcHelp;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaJsTitle9;
	CMyStatic	m_StaName9;
	CMyStatic	m_StaLev_Star9;
	CMyImage	m_ImgEffect9;
	CMyImage	m_ImgJsBG9;
	CMyButton	m_BtnSet9;
	CMyButton	m_BtnSecret9;
	CMyButton	m_BtnRemove9;
	CMyImage	m_ImgHead9;
	CMyImage	m_ImgCrown9;
	CMyButton	m_BtnChange9;
	CMyStatic	m_StaJsTitle10;
	CMyStatic	m_StaName10;
	CMyStatic	m_StaLev_Star10;
	CMyImage	m_ImgEffect10;
	CMyImage	m_ImgJsBG10;
	CMyButton	m_BtnSet10;
	CMyButton	m_BtnSecret10;
	CMyButton	m_BtnRemove10;
	CMyImage	m_ImgHead10;
	CMyImage	m_ImgCrown10;
	CMyButton	m_BtnChange10;
	CMyStatic	m_StaJsTitle11;
	CMyStatic	m_StaName11;
	CMyStatic	m_StaLev_Star11;
	CMyImage	m_ImgEffect11;
	CMyImage	m_ImgJsBG11;
	CMyButton	m_BtnSet11;
	CMyButton	m_BtnSecret11;
	CMyButton	m_BtnRemove11;
	CMyImage	m_ImgHead11;
	CMyImage	m_ImgCrown11;
	CMyButton	m_BtnChange11;
	CMyStatic	m_StaName8;
	CMyStatic	m_StaName7;
	CMyStatic	m_StaName6;
	CMyStatic	m_StaName5;
	CMyStatic	m_StaName4;
	CMyStatic	m_StaName3;
	CMyStatic	m_StaName2;
	CMyStatic	m_StaName1;
	CMyButton	m_BtnHelp;
	CMyImage	m_ImgJsBG8;
	CMyImage	m_ImgJsBG7;
	CMyImage	m_ImgJsBG6;
	CMyImage	m_ImgJsBG5;
	CMyImage	m_ImgJsBG4;
	CMyImage	m_ImgJsBG3;
	CMyImage	m_ImgJsBG2;
	CMyImage	m_ImgJsBG1;
	CMyStatic	m_StaJsTitle8;
	CMyStatic	m_StaJsTitle7;
	CMyStatic	m_StaJsTitle6;
	CMyStatic	m_StaJsTitle5;
	CMyStatic	m_StaJsTitle4;
	CMyStatic	m_StaJsTitle3;
	CMyStatic	m_StaJsTitle2;
	CMyStatic	m_StaJsTitle1;
	CMyButton	m_BtnSet8;
	CMyButton	m_BtnSet7;
	CMyButton	m_BtnSet6;
	CMyButton	m_BtnSet5;
	CMyButton	m_BtnSet4;
	CMyButton	m_BtnSet3;
	CMyButton	m_BtnSet2;
	CMyButton	m_BtnSet1;
	CMyButton	m_BtnRemove8;
	CMyButton	m_BtnRemove7;
	CMyButton	m_BtnRemove6;
	CMyButton	m_BtnRemove5;
	CMyButton	m_BtnRemove4;
	CMyButton	m_BtnRemove3;
	CMyButton	m_BtnRemove2;
	CMyButton	m_BtnRemove1;
	CMyImage	m_ImgHead8;
	CMyImage	m_ImgHead7;
	CMyImage	m_ImgHead6;
	CMyImage	m_ImgHead5;
	CMyImage	m_ImgHead4;
	CMyImage	m_ImgHead3;
	CMyImage	m_ImgHead2;
	CMyImage	m_ImgHead1;
	CMyButton	m_BtnChange8;
	CMyButton	m_BtnChange7;
	CMyButton	m_BtnChange6;
	CMyButton	m_BtnChange5;
	CMyButton	m_BtnChange4;
	CMyButton	m_BtnChange3;
	CMyButton	m_BtnChange2;
	CMyButton	m_BtnChange1;
	CMyImage	m_ImgCrown8;
	CMyImage	m_ImgCrown7;
	CMyImage	m_ImgCrown6;
	CMyImage	m_ImgCrown5;
	CMyImage	m_ImgCrown4;
	CMyImage	m_ImgCrown3;
	CMyImage	m_ImgCrown2;
	CMyImage	m_ImgCrown1;
	CMyButton	m_BtnSecret8;
	CMyButton	m_BtnSecret7;
	CMyButton	m_BtnSecret6;
	CMyButton	m_BtnSecret5;
	CMyButton	m_BtnSecret4;
	CMyButton	m_BtnSecret3;
	CMyButton	m_BtnSecret2;
	CMyButton	m_BtnSecret1;
	CMyStatic	m_StaLev_Star8;
	CMyStatic	m_StaLev_Star7;
	CMyStatic	m_StaLev_Star6;
	CMyStatic	m_StaLev_Star5;
	CMyStatic	m_StaLev_Star4;
	CMyStatic	m_StaLev_Star3;
	CMyStatic	m_StaLev_Star2;
	CMyStatic	m_StaLev_Star1;
	CMyImage	m_ImgEffect8;
	CMyImage	m_ImgEffect7;
	CMyImage	m_ImgEffect6;
	CMyImage	m_ImgEffect5;
	CMyImage	m_ImgEffect4;
	CMyImage	m_ImgEffect3;
	CMyImage	m_ImgEffect2;
	CMyImage	m_ImgEffect1;
	CMyButton	m_BtnClose;
	CMyButton*	m_pBtnSet[COUNSELLOR_SLOT_AMOUNT];
	CMyButton*	m_pBtnChange[COUNSELLOR_SLOT_AMOUNT];
	CMyButton*	m_pBtnRemove[COUNSELLOR_SLOT_AMOUNT];
	CMyImage*	m_pImgHead[COUNSELLOR_SLOT_AMOUNT];
	CMyImage*	m_pImgJsBG[COUNSELLOR_SLOT_AMOUNT];
	CMyStatic*	m_pStaJsTitle[COUNSELLOR_SLOT_AMOUNT];
	CMyImage*	m_pImgCrown[COUNSELLOR_SLOT_AMOUNT];
	CMyButton*	m_pBtnSecret[COUNSELLOR_SLOT_AMOUNT];
	CMyStatic*	m_pStaLev_Star[COUNSELLOR_SLOT_AMOUNT];
	bool		m_bStar[COUNSELLOR_SLOT_AMOUNT];
	CMyImage*	m_pImgEffect[COUNSELLOR_SLOT_AMOUNT];
	int			m_nState[COUNSELLOR_SLOT_AMOUNT];
	bool		m_bChosen[COUNSELLOR_SLOT_AMOUNT];
	CMyStatic*	m_pStaName[COUNSELLOR_SLOT_AMOUNT];

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	DECLARE_MESSAGE_MAP()
};

#endif
