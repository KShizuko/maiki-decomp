#if !defined(AFX_DLGEUDEMONORB_H__INCLUDED_)
#define AFX_DLGEUDEMONORB_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "3DSimpleRole.h"

struct ALCHEMY_INFO ;

class CDlgEudemonOrb : public CMyDialog
{
public:
	CDlgEudemonOrb(CWnd* pParent = NULL);

	virtual BOOL Show();

	int		GetFocusIndex	()	{ return m_nFocus ; }
	BOOL	SetItem			( OBJID idItem, int nPos );
	void	PutMaterial		( OBJID idItem, int nPos );
	void	StartCompose	( int nUnused );
	OBJID	GetCallItem		()	{ return m_idCall ; }
	OBJID	GetPetItem		()	{ return m_idPet ; }
	int		GetNeedLevel	( int nIndex );
	BOOL	GetNeedType		( int nIndex );

private:
	void	Reset			();
	void	CheckMaterial	( OBJID idItem, int nPos );
	void	ShowAni			( const char* pszAni, int x, int y, UINT uFrame, int nAlpha, DWORD dwShowWay );
	void	SetResult		( BOOL bResult );
	void	ShowResult		( int x, int y );
	void	SetPreview		( BOOL bPreview );
	void	ShowPreview		( int x, int y, bool bAfter );
	void	SetPet			();
	void	GetOrbEffect	( int nLevel, int nType, char* pszEffect );
	void	ShowRoleEffect	();
	void	SetMaterialState( int nAmount );
	void	ShowNeed		();
	int		GetMaterialAmount();
	void	ShowTip			( int x, int y, const char* pszText );

public:
	struct ORB_NEED
	{
		BOOL	bType ;
		int		nLevel ;
	} ;

	CMyImage*	m_pImgMaterial[6] ;
	CMyStatic*	m_pStaMaterial[6] ;
	int			m_nMaterialState[6] ;
	ORB_NEED	m_infoNeed[6] ;
	OBJID		m_idMaterial[6] ;
	OBJID		m_idPet ;
	int			m_nFocus ;
	OBJID		m_idCall ;
	BOOL		m_bReady ;
	DWORD		m_dwNeedTime ;
	DWORD		m_dwPutTime ;
	DWORD		m_dwComposeTime ;
	BOOL		m_bResult ;
	BOOL		m_bPreview ;
	int			m_nLevel ;
	DWORD		m_dwData ;
	int			m_nLevelAdd ;
	int			m_nRank ;
	int			m_nData274 ;
	DWORD		m_dwComposeDelay ;
	DWORD		m_dwPutDelay ;
	ALCHEMY_INFO*	m_pAlchemy ;
	C3DSimpleRole	m_SimpleRole ;
	BOOL		m_bCanCompose ;
	DWORD		m_dwCallTime ;
	enum { IDD = 683 };
	CMyStatic	m_StaArrow;
	CMyImage	m_ImgAfter;
	CMyImage	m_ImgBefore;
	CMyStatic	m_StaAfter;
	CMyStatic	m_StaBefore;
	CMyImage	m_ImgResult;
	CMyStatic	m_StaResultTitle;
	CMyStatic	m_StaResultUp;
	CMyStatic	m_StaResultOrb;
	CMyStatic	m_StaNeed6;
	CMyStatic	m_StaNeed5;
	CMyStatic	m_StaNeed4;
	CMyStatic	m_StaNeed3;
	CMyStatic	m_StaNeed2;
	CMyStatic	m_StaNeed1;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnClose;
	CMyButton	m_BtnCancel;
	CMyButton	m_BtnImme;
	CMyButton	m_BtnReturn;
	CMyStatic	m_StaRank;
	CMyImage	m_ImgMaterial6;
	CMyImage	m_ImgMaterial5;
	CMyImage	m_ImgMaterial4;
	CMyImage	m_ImgMaterial3;
	CMyImage	m_ImgMaterial2;
	CMyImage	m_ImgMaterial1;
	CMyImage	m_ImgRole;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnCancel();
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnImme();
	afx_msg void OnBtnClose();
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_MESSAGE_MAP()

	friend struct DlgEudemonOrbProbe ;
};

#endif
