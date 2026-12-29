#if !defined(AFX_DLGCORPSTOTEM_H__INCLUDED_)
#define AFX_DLGCORPSTOTEM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MySlider.h"
#include "3DSimpleRole.h"
#include "RoleEffect.h"
#include "SayHello.h"
#include <vector>

struct TOTEM_PILLAR
{
	C3DSimpleRole	objRole;
	CRoleEffect		objEffect;
	CRoleEffect		objStar;
	CRoleEffect		setLevel[6];
	CRoleEffect		objBase;
	CSayHello		objSayHello;
};

struct TOTEM_COLUMN
{
	int		nCount;
	RECT	rcParticular;
	RECT	rc14;
	RECT	rcTurnOn;
	RECT	rcAddHold;
	int		nAnim;
	BYTE	uc48;
	BYTE	ucCreated;
	int		idEntry;
	int		nData50;
	int		nData54;
	int		nData58;
	int		nData5C;
	int		nData60;
	int		nData64;
	int		nWidth;
	int		nHeightMax;
	int		nX;
	int		nHeight;
	bool	bFlash;
	DWORD	dwFlashEnd;
};

struct TOTEM_LAYOUT
{
	bool	bDrag;
	int		nDragX;
	int		nHover;
	int		nTip;
	int		nBgStep;
	int		nBgX;
	int		nBgRange;
	int		nColWidth;
	int		nViewWidth;
	int		nViewHeight;
	int		nTotalWidth;
	int		nStep;
	int		nPos;
	DWORD	dwTimeEnd;
	std::vector<TOTEM_COLUMN*>	setColumn;
};

class CDlgCorpsTotem : public CMyDialog
{
public:
	CDlgCorpsTotem(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	Open ( int nMode ) ;
	void	Refresh () ;
	void	Highlight ( OBJID idEntry ) ;

	enum { IDD = 610 };
	CMyButton	m_BtnSecret;
	CMyStatic	m_StaType;
	CMySlider	m_Slider;
	CMyButton	m_BtnWarrior;
	CMyButton	m_BtnCity;
	CMyButton	m_BtnSpecial;
	CMyButton	m_BtnRight;
	CMyButton	m_BtnLeft;
	CMyButton	m_BtnMage;
	CMyButton	m_BtnQuery;
	CMyButton	m_BtnRegister;
	CMyButton	m_BtnHelp;
	CMyButton	m_BtnRanking;
	CMyButton	m_BtnClose;

	OBJID		m_idHighlight ;
	bool		m_bHighlight ;
	int			m_nData22E0 ;
	CRoleEffect	m_objEffect[3] ;
	std::vector<CRoleEffect*>	m_setEudEffect ;
	std::vector<TOTEM_PILLAR*>	m_setPillar ;
	TOTEM_LAYOUT*	m_pLayout ;
	char		m_szType[128] ;
	RECT		m_rcLeft ;
	RECT		m_rcRight ;
	int			m_nType ;
	int			m_nMode ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

public:
	virtual ~CDlgCorpsTotem();

protected:
	void	Layout () ;
	void	BuildPillars () ;
	void	ShowPillars () ;
	void	ShowEudemon () ;
	void	Release () ;
	void	ShowIcon ( OBJID idEntry, int x, int y, int nPercent, int nAlpha ) ;
	void	ShowTip ( int nIndex, int x, int y ) ;
	void	UpdateSlider () ;
	void	ShowFrame () ;
	void	RefreshHighlight () ;
	bool	IsRecentDate ( DWORD dwDate ) ;

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnClose();
	afx_msg void OnBtnRanking();
	afx_msg void OnBtnHelp();
	afx_msg void OnBtnRegister();
	afx_msg void OnBtnQuery();
	afx_msg void OnBtnMage();
	afx_msg void OnBtnLeft();
	afx_msg void OnBtnRight();
	afx_msg void OnBtnSpecial();
	afx_msg void OnBtnCity();
	afx_msg void OnBtnWarrior();
	afx_msg void OnBtnSecret();
	DECLARE_MESSAGE_MAP()

	friend struct DlgCorpsTotemProbe ;
};

#endif
