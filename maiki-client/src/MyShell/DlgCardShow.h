#if !defined(AFX_DLGCARDSHOW_H__INCLUDED_)
#define AFX_DLGCARDSHOW_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyImage.h"
#include "FeatureHub.h"

struct CARDSHOW_ITEM
{
	OBJID		idCard;
	DWORD		dwBegin;
	DWORD		dwFlags;
	int			nFocus;
	DWORD		dwNumber;

	CARDSHOW_ITEM()
	{
		idCard = 0 ;
		dwBegin = ::TimeGet () ;
		dwFlags = 0 ;
		nFocus = 0 ;
		dwNumber = 0 ;
	}
};
typedef std::deque<CARDSHOW_ITEM>	DEQUE_CARDSHOW;

struct CARDSHOW_ORDER
{
	CMyImage*	pImg;
	int			nIndex;
};

typedef std::map<UINT, FEATUREHUB_ENTRY328>	MAP_CARDTIMER;

inline int CardNumberLow ( DWORD dwNumber )
{
	return dwNumber & 0xFFFF ;
}
inline int CardNumberHigh ( DWORD dwNumber )
{
	return ( int )dwNumber >> 16 ;
}

class CDlgCardShow : public CMyDialog
{
public:
	CDlgCardShow(CWnd* pParent = NULL);

	virtual BOOL Show();

	void	AddCard			( OBJID idCard, DWORD dwNumber );
	void	SetShowParam	( DWORD dwLife, int nStepNear, int nStepFar, int nWidthNear, DWORD dwData );
	void	SetTimeParam	( DWORD dwLife, DWORD dwShowDelay, DWORD dwElapse )
	{
		m_dwLife = dwLife ;
		m_dwShowDelay = dwShowDelay ;
		m_dwElapse = dwElapse ;
	}

private:
	void	HideCards		();
	void	AddItem			( OBJID idCard, DWORD dwNumber );
	void	ShowFocus		( int nIndex, BOOL bFocus );
	void	Layout			();
	void	ShowAppearEffect();
	void	ShowLeaveEffect	();
	void	SetOrder		( int nIndex );
	UINT	NextTimerId		();
	void	FlushTimer		();

public:
	enum { IDD = 681 };
	CMyStatic	m_StaDataNew;
	CMyStatic	m_StaData;
	CMyImage	m_ImgCard3;
	CMyImage	m_ImgCard2;
	CMyImage	m_ImgCard1;

	int			m_nStepNear;
	int			m_nStepFar;
	int			m_nWidthNear;
	DWORD		m_dwElapse;
	DWORD		m_dwShowDelay;
	int			m_nCardWidth;
	int			m_nCardHeight;
	int			m_nPosX;
	int			m_nPosY;
	DWORD		m_dwLife;
	DEQUE_CARDSHOW	m_setCard;
	CMyImage*	m_pImgCard[3];
	CARDSHOW_ORDER	m_setOrder[3];
	CRoleEffect	m_objAppearEffect[3];
	POINT		m_ptAppearEffect[3];
	CRoleEffect	m_objLeaveEffect[3];
	POINT		m_ptLeaveEffect[3];
	UINT		m_uTimerId;
	MAP_CARDTIMER	m_mapTimer;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	DECLARE_MESSAGE_MAP()

	friend struct DlgCardShowProbe ;
};

#endif
