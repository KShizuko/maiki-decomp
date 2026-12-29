#if !defined(AFX_DLGSTARBREED_H__INCLUDED_)
#define AFX_DLGSTARBREED_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include "MyProgress.h"
#include "RoleEffect.h"
#include "3DSimpleRole.h"

const int	STARBREED_MODE_20	= 1 ;
const int	STARBREED_MODE_21	= 2 ;
const int	STARBREED_STARS		= 5 ;

class CDlgStarBreed : public CMyDialog
{
public:
	CDlgStarBreed(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Reset			();
	void	Refresh			();
	void	SetPet			( OBJID idItem );
	void	AddProgress		( int nMode, int nAmount );
	void	UpdateBars		();
	int		GetProgress20	( bool bAdd );
	void	SetOffer		( bool bOffer );
	void	TakePet			();
	int		GetStar			()	{ return m_nStar ; }
	void	SetStar			( int nStar ) ;
	OBJID	GetPetItemID	()	{ return m_idPetItem ; }

public:
	enum { IDD = 665 };
	int			m_nMode ;
	DWORD		m_dwColor[5] ;
	int			m_nData0F8 ;
	DWORD		m_dwAnimBegin ;
	bool		m_bAnim ;
	int			m_nAnimX ;
	int			m_nAnimCurX ;
	int			m_nAnimY ;
	int			m_nProgress21 ;
	int			m_nProgress20 ;
	int			m_nAverage ;
	int			m_nShow21 ;
	int			m_nShow20 ;
	int			m_nAdd21 ;
	int			m_nAdd20 ;
	bool		m_bAdd21 ;
	bool		m_bAdd20 ;
	float		m_fStep21 ;
	float		m_fStep20 ;
	float		m_fStep138 ;
	CRoleEffect		m_objEffect ;
	C3DSimpleRole	m_SimpleRole150 ;
	DWORD		m_dwData1D8 ;
	OBJID		m_idPetItem ;
	DWORD		m_dwTextBegin ;
	DWORD		m_dwData1E4 ;
	bool		m_bOffer ;
	C3DSimpleRole	m_SimpleRole ;
	DWORD		m_dwStarBegin[STARBREED_STARS] ;
	DWORD		m_dwHeadBegin ;
	DWORD		m_dwShowBegin ;
	DWORD		m_dwTakeBegin ;
	DWORD		m_dwTakeEnd ;
	int			m_nTakeDelay ;
	int			m_nStarDelay ;
	int			m_nTakeEffect ;
	bool		m_bShowPet ;
	int			m_nStar ;
	CMyStatic	m_StaAdd ;
	CMyImage	m_ImgRole ;
	CMyImage	m_ImgStar5 ;
	CMyImage	m_ImgStar4 ;
	CMyImage	m_ImgStar3 ;
	CMyImage	m_ImgStar2 ;
	CMyImage	m_ImgStar1 ;
	CMyImage	m_ImgHead ;
	CMyStatic	m_Sta21 ;
	CMyStatic	m_Sta20 ;
	CMyProgress	m_Prg21 ;
	CMyProgress	m_Prg20 ;
	CMyStatic	m_StaPay ;
	CMyButton	m_BtnPay ;
	CMyButton	m_BtnHelp ;
	CMyButton	m_BtnClose ;
	CMyImage*	m_pImgStar[STARBREED_STARS] ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ClearAll		();
	void	UpdatePay		();
	void	SetStars		( int nProgress );
	void	ShowStarEffect	( int nProgress );
	void	ShowAnim		( int nX, int nY, int nMode, DWORD dwStep );
	void	OnSelect20		();

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnPay();
	afx_msg void OnBtnClose();
	afx_msg void OnImgHead();
	DECLARE_MESSAGE_MAP()

	friend struct DlgStarBreedProbe ;
};

#endif
