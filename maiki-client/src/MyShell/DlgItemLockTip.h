#if !defined(AFX_DLGITEMLOCKTIP_H__INCLUDED_)
#define AFX_DLGITEMLOCKTIP_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "DlgEnmState.h"
#include <string>

const int	ITEMLOCKTIP_ROWS	= 10 ;

class CDlgItemLockTip : public CMyDialog
{
public:
	CDlgItemLockTip(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Refresh				();
	void	RefreshItem			();
	void	RefreshPartner		();
	void	RefreshUnlock		();
	void	ShowPartnerState	();
	void	GetUnlockData		( DWORD* pidItem, DWORD* pidBinder );
	OBJID	GetFocusItemID		();
	int		GetFocusUnlock		()	{return m_nFocusUnlock;}
	std::string	GetPartnerName	()	{return m_strPartnerName;}

protected:
	void	ClearAll			();
	void	ClearUnlock			();
	void	ClearPartner		();
	void	ClearItem			();
	void	PlaceOk				( int nWidth );
	void	Layout				();
	void	PlacePanel			( int nMark, int x );
	void	UpdateOk			();
	OBJID	GetBinderID			();

public:
	enum { IDD = 676 };
	CMyStatic	m_StaLockTitle;
	CMyStatic	m_StaPageNum;
	CMyStatic	m_StaItemName10;
	CMyStatic	m_StaItemName9;
	CMyStatic	m_StaItemName8;
	CMyStatic	m_StaItemName7;
	CMyStatic	m_StaItemName6;
	CMyStatic	m_StaItemName5;
	CMyStatic	m_StaItemName4;
	CMyStatic	m_StaItemName3;
	CMyStatic	m_StaItemName2;
	CMyStatic	m_StaItemName1;
	CMyImage	m_ImgItem10;
	CMyImage	m_ImgItem9;
	CMyImage	m_ImgItem8;
	CMyImage	m_ImgItem7;
	CMyImage	m_ImgItem6;
	CMyImage	m_ImgItem5;
	CMyImage	m_ImgItem4;
	CMyImage	m_ImgItem3;
	CMyImage	m_ImgItem2;
	CMyImage	m_ImgItem1;
	CMyButton	m_BtnPrev;
	CMyButton	m_BtnNext;
	CMyButton	m_BtnLockAll;
	CMyButton	m_BtnLock10;
	CMyButton	m_BtnLock9;
	CMyButton	m_BtnLock8;
	CMyButton	m_BtnLock7;
	CMyButton	m_BtnLock6;
	CMyButton	m_BtnLock5;
	CMyButton	m_BtnLock4;
	CMyButton	m_BtnLock3;
	CMyButton	m_BtnLock2;
	CMyButton	m_BtnLock1;
	CMyStatic	m_StaPartnerOffline9;
	CMyStatic	m_StaPartnerOffline8;
	CMyStatic	m_StaPartnerOffline7;
	CMyStatic	m_StaPartnerOffline6;
	CMyStatic	m_StaPartnerOffline5;
	CMyStatic	m_StaPartnerOffline4;
	CMyStatic	m_StaPartnerOffline3;
	CMyStatic	m_StaPartnerOffline2;
	CMyStatic	m_StaPartnerOffline10;
	CMyStatic	m_StaPartnerOffline1;
	CMyStatic	m_StaPartnerName10;
	CMyStatic	m_StaPartnerName9;
	CMyStatic	m_StaPartnerName8;
	CMyStatic	m_StaPartnerName7;
	CMyStatic	m_StaPartnerName6;
	CMyStatic	m_StaPartnerName5;
	CMyStatic	m_StaPartnerName4;
	CMyStatic	m_StaPartnerName3;
	CMyStatic	m_StaPartnerName2;
	CMyStatic	m_StaPartnerName1;
	CMyStatic	m_StaUnlockName9;
	CMyStatic	m_StaUnlockName8;
	CMyStatic	m_StaUnlockName7;
	CMyStatic	m_StaUnlockName6;
	CMyStatic	m_StaUnlockName5;
	CMyStatic	m_StaUnlockName4;
	CMyStatic	m_StaUnlockName3;
	CMyStatic	m_StaUnlockName2;
	CMyStatic	m_StaUnlockName10;
	CMyStatic	m_StaUnlockName1;
	CMyStatic	m_StaUnlockPageNum;
	CMyStatic	m_StaPartnerPageNum;
	CMyImage	m_ImgPartner10;
	CMyImage	m_ImgPartner9;
	CMyImage	m_ImgPartner8;
	CMyImage	m_ImgPartner7;
	CMyImage	m_ImgPartner6;
	CMyImage	m_ImgPartner5;
	CMyImage	m_ImgPartner4;
	CMyImage	m_ImgPartner3;
	CMyImage	m_ImgPartner2;
	CMyImage	m_ImgPartner1;
	CMyButton	m_BtnPartnerRepeal10;
	CMyButton	m_BtnPartnerRepeal9;
	CMyButton	m_BtnPartnerRepeal8;
	CMyButton	m_BtnPartnerRepeal7;
	CMyButton	m_BtnPartnerRepeal6;
	CMyButton	m_BtnPartnerRepeal5;
	CMyButton	m_BtnPartnerRepeal4;
	CMyButton	m_BtnPartnerRepeal3;
	CMyButton	m_BtnPartnerRepeal2;
	CMyButton	m_BtnPartnerRepeal1;
	CMyButton	m_BtnUnlockRepeal9;
	CMyButton	m_BtnUnlockRepeal8;
	CMyButton	m_BtnUnlockRepeal7;
	CMyButton	m_BtnUnlockRepeal6;
	CMyButton	m_BtnUnlockRepeal5;
	CMyButton	m_BtnUnlockRepeal4;
	CMyButton	m_BtnUnlockRepeal3;
	CMyButton	m_BtnUnlockRepeal2;
	CMyButton	m_BtnUnlockRepeal10;
	CMyButton	m_BtnUnlockRepeal1;
	CMyButton	m_BtnUnlockPrev;
	CMyButton	m_BtnUnlockNext;
	CMyImage	m_ImgPartnerTick10;
	CMyImage	m_ImgPartnerTick9;
	CMyImage	m_ImgPartnerTick8;
	CMyImage	m_ImgPartnerTick7;
	CMyImage	m_ImgPartnerTick6;
	CMyImage	m_ImgPartnerTick5;
	CMyImage	m_ImgPartnerTick4;
	CMyImage	m_ImgPartnerTick3;
	CMyImage	m_ImgPartnerTick2;
	CMyImage	m_ImgPartnerTick1;
	CMyImage	m_ImgUnlockTick9;
	CMyImage	m_ImgUnlockTick8;
	CMyImage	m_ImgUnlockTick7;
	CMyImage	m_ImgUnlockTick6;
	CMyImage	m_ImgUnlockTick5;
	CMyImage	m_ImgUnlockTick4;
	CMyImage	m_ImgUnlockTick3;
	CMyImage	m_ImgUnlockTick2;
	CMyImage	m_ImgUnlockTick10;
	CMyImage	m_ImgUnlockTick1;
	CMyButton	m_BtnPartnerPrev;
	CMyButton	m_BtnPartnerNext;
	CMyImage	m_ImgUnlock9;
	CMyImage	m_ImgUnlock8;
	CMyImage	m_ImgUnlock7;
	CMyImage	m_ImgUnlock6;
	CMyImage	m_ImgUnlock5;
	CMyImage	m_ImgUnlock4;
	CMyImage	m_ImgUnlock3;
	CMyImage	m_ImgUnlock2;
	CMyImage	m_ImgUnlock10;
	CMyImage	m_ImgUnlock1;
	CMyStatic	m_StaTitle;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaUnlockTitle;
	CMyStatic	m_StaPartnerTitle;
	CMyButton	m_BtnOk;

	CMyImage*	m_pImgItem[ITEMLOCKTIP_ROWS];
	CMyStatic*	m_pStaItemName[ITEMLOCKTIP_ROWS];
	CMyButton*	m_pBtnLock[ITEMLOCKTIP_ROWS];
	CMyImage*	m_pImgUnlock[ITEMLOCKTIP_ROWS];
	CMyImage*	m_pImgUnlockTick[ITEMLOCKTIP_ROWS];
	CMyStatic*	m_pStaUnlockName[ITEMLOCKTIP_ROWS];
	CMyButton*	m_pBtnUnlockRepeal[ITEMLOCKTIP_ROWS];
	CMyImage*	m_pImgPartner[ITEMLOCKTIP_ROWS];
	CMyImage*	m_pImgPartnerTick[ITEMLOCKTIP_ROWS];
	CMyStatic*	m_pStaPartnerName[ITEMLOCKTIP_ROWS];
	CMyButton*	m_pBtnPartnerRepeal[ITEMLOCKTIP_ROWS];
	CMyStatic*	m_pStaPartnerOffline[ITEMLOCKTIP_ROWS];
	int			m_nUnlockPage ;
	int			m_nPartnerPage ;
	int			m_nItemPage ;
	std::string	m_strPartnerName ;
	CDlgEnmState	m_DlgEnmState ;
	int			m_nFocusUnlock ;
	OBJID		m_idUnlockItem ;
	OBJID		m_idBinder ;
	OBJID		m_idPartner ;
	int			m_nPanelWidth ;
	int			m_nPanelX ;
	int			m_nHeight ;
	int			m_nLeftUpX ;
	int			m_nLeftUpY ;
	int			m_nRightUpX ;
	int			m_nRightUpY ;
	int			m_nLeftDownX ;
	int			m_nLeftDownY ;
	int			m_nRightDownX ;
	int			m_nRightDownY ;
	int			m_nRightOffset ;
	int			m_nColItem[6] ;
	int			m_nColUnlock[7] ;
	int			m_nColPartner[7] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnOk();
	afx_msg void OnBtnPartnerNext();
	afx_msg void OnBtnPartnerPrev();
	afx_msg void OnBtnUnlockNext();
	afx_msg void OnBtnUnlockPrev();
	afx_msg void OnBtnLockAll();
	afx_msg void OnBtnNext();
	afx_msg void OnBtnPrev();
	DECLARE_MESSAGE_MAP()
};

#endif
