#if !defined(AFX_DLGEUDBOOK_H__INCLUDED_)
#define AFX_DLGEUDBOOK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyCheck.h"
#include "MySlider.h"
#include "RoleEffect.h"
#include "3DSimpleRole.h"
#include "SayHello.h"
#include <vector>

struct EUDBOOK_ITEM
{
	DWORD	dwLevel;
	DWORD	dwExp;
	WORD	wFlag;
	RECT	rcExp;
	RECT	rcDirection;
	std::vector<RECT>	setSeal;
	int		nMode;
	int		nData40;
	DWORD	idType;
	int		nPlant[5];
	int		nWidth;
	int		nHeight;
	int		nPosX;
	int		nCurHeight;
	BOOL	bShake;
	DWORD	dwShakeEnd;
	BOOL	bNote[4];
	BOOL	bClose[4];
	BOOL	bFading[4];
	DWORD	dwNoteEnd[4];
};

struct EUDBOOK_STRIP
{
	BOOL	bDrag;
	int		nDragX;
	int		nSelect;
	int		nSelectLast;
	int		nBgStep;
	int		nBgOffset;
	int		nBgRange;
	int		nItemStep;
	int		nViewWidth;
	int		nViewHeight;
	int		nTotalWidth;
	int		nScrollStep;
	int		nScroll;
	DWORD	dwRiseEnd;
	std::vector<EUDBOOK_ITEM*>	setItem;
};

struct EUDBOOK_ROLE
{
	C3DSimpleRole	objRole;
	CRoleEffect		objEffectTop;
	CRoleEffect		objEffectBase;
	CSayHello		objSayHello;
};

struct EUDBOOK_SAY
{
	int		nIndex;
	int		nPosX;
	int		nPosY;
	int		nDir;
};

class CDlgEudBook : public CMyDialog
{
public:
	CDlgEudBook(CWnd* pParent = NULL);
	virtual ~CDlgEudBook();

	virtual BOOL Show();

	void	Open () ;
	void	CloseTypes () ;
	void	Build () ;
	void	PlayGrowth ( DWORD idType, int nType ) ;
	void	UpdateItem ( DWORD idType ) ;
	void	OpenSeal () ;
	char*	GetItemName ()	{ return m_szItemName ; }
	DWORD	GetLevel ()		{ return m_dwLevel ; }
	char*	GetTypeName ()	{ return m_szTypeName ; }
	DWORD	GetPlantbook ()	{ return m_dwPlantbook ; }
	DWORD	GetAskType ()	{ return m_idType ; }
	char*	GetPlantText ()					{ return m_szPlantText ; }
	void	SetSayTime ( DWORD dwTime )		{ m_dwSayTime = dwTime ; }

	RECT		m_rcLeft ;
	RECT		m_rcRight ;
	EUDBOOK_STRIP*	m_pStrip ;
	std::vector<EUDBOOK_ROLE*>	m_setRole ;
	std::vector<CRoleEffect*>	m_setLevelEffect ;
	CRoleEffect	m_objEffect[3] ;
	CMyCheck*	m_pChkType[3] ;
	char		m_szSort[16] ;
	char		m_szItemName[16] ;
	char		m_szTypeName[16] ;
	DWORD		m_dwLevel ;
	DWORD		m_idType ;
	DWORD		m_dwPlantbook ;
	DWORD		m_dwSayTime ;
	BYTE		m_dataUnused1AC[0x10] ;
	DWORD		m_dwCloseBegin[3] ;
	DWORD		m_dwUnused1C8 ;
	char		m_szPlantText[64] ;
	DWORD		m_idOpenType ;
	int			m_nOpenLevel ;
	int			m_nOpenIndex ;
	int			m_nOpenKind ;
	enum { IDD = 464 };
	CMySlider	m_Sli1609;
	CMyButton	m_Btn1583;
	CMyButton	m_Btn1582;
	CMyCheck	m_Chk2329;
	CMyCheck	m_Chk2330;
	CMyCheck	m_Chk2331;
	CMyStatic	m_Sta1863;
	CMyCheck	m_Chk2343;
	CMyCheck	m_Chk2338;
	CMyButton	m_Btn1113;
	CMyButton	m_Btn1180;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:
	void	ShowWidgets () ;
	void	ResetStrip () ;
	void	Clear () ;
	void	Process () ;
	void	ShowItems () ;
	void	ShowUncreated ( DWORD idType, int nPosX, int nPosY, int nPercent, int nAlpha ) ;
	void	SayRole ( UINT uIndex, const char* pszWords ) ;
	void	ShowInfo ( UINT uIndex, int nPosX, int nPosY ) ;
	void	Refresh () ;
	void	SelectType ( int nType ) ;
	void	UpdateSlider () ;
	void	Reserved () ;

	virtual BOOL OnInitDialog();
	afx_msg void OnChk2343();
	afx_msg void OnBtnHelp();
	afx_msg void OnChk2338();
	afx_msg void OnChk2329();
	afx_msg void OnChk2330();
	afx_msg void OnChk2331();
	afx_msg void OnBtnClose();
	afx_msg void OnTimer(UINT nIDEvent);
	DECLARE_MESSAGE_MAP()
};

#endif
