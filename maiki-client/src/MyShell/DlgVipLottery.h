#if !defined(AFX_DLGVIPLOTTERY_H__INCLUDED_)
#define AFX_DLGVIPLOTTERY_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include "MyDialog.h"
#include "MyStatic.h"
#include "MyButton.h"
#include "MyImage.h"
#include <deque>
#include <algorithm>

const int LOTTERY_COL_AMOUNT = 5 ;
const int LOTTERY_LINE_AMOUNT = 3 ;
const int LOTTERY_PRICE = 28 ;
const int LOTTERY_ITEM_WIDTH = 64 ;

const int LOTTERY_STATE_WAIT = 0 ;
const int LOTTERY_STATE_ASKED = 1 ;
const int LOTTERY_STATE_BOX = 2 ;
const int LOTTERY_STATE_ROLL = 3 ;
const int LOTTERY_STATE_PRIZE = 4 ;

const int LOTTERY_MOVE_BOX = 0 ;
const int LOTTERY_MOVE_ROLL = 1 ;
const int LOTTERY_MOVE_PRIZE = 2 ;

struct LOTTERY_MOVE
{
	LOTTERY_MOVE () : idItem ( 0 ), dwStart ( 0 ), dwDelay ( 0 ), dwTime ( 0 ), nX0 ( 0 ), nY0 ( 0 ), nX1 ( 0 ), nY1 ( 0 ),
		fSpeedX ( 1.0f ), fSpeedY ( 1.0f ), fAddX ( 0 ), fAddY ( 1.0f ), fShrink ( 1.0f ) {}

	int		nType ;
	DWORD	idItem ;
	DWORD	dwStart ;
	DWORD	dwDelay ;
	DWORD	dwTime ;
	int		nX0, nY0 ;
	int		nX1, nY1 ;
	float	fSpeedX, fSpeedY ;
	float	fAddX, fAddY ;
	float	fShrink ;
};

inline void LotterySetMove ( LOTTERY_MOVE& stMove, int nType, DWORD idItem, int nX0, int nY0, int nX1, int nY1, DWORD dwDelay, DWORD dwTime )
{
	stMove.nType = nType ;
	stMove.idItem = idItem ;
	stMove.dwDelay = dwDelay ;
	stMove.dwTime = dwTime ;
	stMove.nX0 = nX0 ;
	stMove.nY0 = nY0 ;
	stMove.nX1 = nX1 ;
	stMove.nY1 = nY1 ;
	stMove.fSpeedX = ( float )( ( nX1 - nX0 ) / ( double )dwTime ) ;
	if ( nType == LOTTERY_MOVE_BOX )
	{
		stMove.fSpeedY = ( float )( ( nY1 - nY0 ) / ( double )dwTime ) ;
		stMove.fShrink = 1.0f ;
	}
	else if ( nType == LOTTERY_MOVE_PRIZE )
	{
		stMove.fAddY = ( float )( ( nY1 - nY0 ) / ( ( double )( dwTime * dwTime ) * 0.5f ) ) ;
		stMove.fShrink = ( float )( 32.0f / ( double )dwTime ) ;
	}
}

inline void LotteryRollSpeed ( int nRound, DWORD dwTime, float& fSpeed, float& fAdd )
{
	int nLength = nRound * 256 + 15 ;
	fSpeed = ( float )( -nLength * 2 / ( double )dwTime ) ;
	fAdd = ( float )( fabs ( ( double )fSpeed ) / ( double )dwTime ) ;
}

inline int LotteryRollX ( const LOTTERY_MOVE& stMove, DWORD dwTime )
{
	return ( int )( ( ( double )dwTime * stMove.fAddX * 0.5f + stMove.fSpeedX ) * dwTime + stMove.nX0 ) ;
}

inline BOOL LotteryIsRollOver ( const LOTTERY_MOVE& stMove, DWORD dwTime )
{
	return ( double )dwTime * stMove.fAddX + stMove.fSpeedX > 1e-6f ;
}

inline CPoint LotteryMovePoint ( const LOTTERY_MOVE& stMove, DWORD dwTime )
{
	CPoint pnt ( 0, 0 ) ;
	if ( stMove.nType == LOTTERY_MOVE_BOX )
	{
		pnt.x = ( int )( ( double )dwTime * stMove.fSpeedX + stMove.nX0 ) ;
		pnt.y = ( int )( ( double )dwTime * stMove.fSpeedY + stMove.nY0 ) ;
	}
	else if ( stMove.nType == LOTTERY_MOVE_PRIZE )
	{
		pnt.x = ( int )( ( double )dwTime * stMove.fSpeedX + stMove.nX0 ) ;
		pnt.y = ( int )( ( double )dwTime * stMove.fAddY * dwTime * 0.5 + stMove.nY0 ) ;
	}
	return pnt ;
}

inline void LotteryLimitPoint ( const LOTTERY_MOVE& stMove, CPoint& pnt )
{
	if ( ( stMove.fSpeedX > 0 && pnt.x > stMove.nX1 ) || ( stMove.fSpeedX < 0 && pnt.x < stMove.nX1 ) )
		pnt.x = stMove.nX1 ;
	if ( ( stMove.fSpeedY > 0 && pnt.y > stMove.nY1 ) || ( stMove.fSpeedY < 0 && pnt.y < stMove.nY1 ) )
		pnt.y = stMove.nY1 ;
}

inline int LotterySize ( const LOTTERY_MOVE& stMove, DWORD dwTime )
{
	if ( fabs ( ( double )stMove.fShrink - 1.0f ) >= 1e-6f )
		return ( int )( 64.0f - ( double )dwTime * stMove.fShrink ) ;
	return LOTTERY_ITEM_WIDTH ;
}

inline void LotteryMakeRoll ( std::deque<DWORD>& setItem, std::deque<DWORD>& setRoll, int nNum, DWORD idPrize )
{
	std::random_shuffle ( setItem.begin (), setItem.end () ) ;
	if ( ( DWORD )nNum <= setItem.size () )
	{
		for ( std::deque<DWORD>::iterator it = setItem.begin (); it != setItem.begin () + nNum; ++it )
			setRoll.push_back ( *it ) ;
	}
	else
	{
		do
		{
			DWORD dwAmount = ( DWORD )nNum < setItem.size () ? ( DWORD )nNum : ( DWORD )setItem.size () ;
			for ( std::deque<DWORD>::iterator it = setItem.begin (); it != setItem.begin () + dwAmount; ++it )
				setRoll.push_back ( *it ) ;
			nNum -= setItem.size () ;
		} while ( nNum > 0 ) ;
	}
	setRoll.pop_back () ;
	setRoll.push_back ( idPrize ) ;
	for ( int i = 0; i < 2; i++ )
	{
		std::random_shuffle ( setItem.begin (), setItem.end () ) ;
		setRoll.push_back ( *setItem.begin () ) ;
	}
}

class CDlgVipLottery : public CMyDialog
{
public:
	CDlgVipLottery(CWnd* pParent = NULL);

	virtual BOOL Show();
	void	SetInfo () ;
	void	RefreshChance () ;
	void	SetPrize ( OBJID idPrize ) ;

protected:
	void	ClearInfo () ;
	void	StopRoll () ;
	void	ShowLamp () ;
	void	ShowNewBox () ;
	void	ShowFocus () ;
	void	AddMove ( int nType, OBJID idItem, int nX0, int nY0, int nX1, int nY1, DWORD dwDelay, DWORD dwTime ) ;
	void	ProcessMove () ;
	BOOL	IsRollOver ( DWORD dwTime ) ;
	char*	GetItemAni ( OBJID idItem ) ;
	void	ShowChance () ;
	void	EnableBox ( BOOL bEnable ) ;
	void	RemoveMove ( int nType ) ;
	BOOL	IsBoxPicked () ;
	BOOL	TakePrize () ;
	BOOL	ShowMove ( LOTTERY_MOVE* pMove, CPoint* pPnt, DWORD dwTime ) ;
	BOOL	IsInRoll ( int nX, int nY, LOTTERY_MOVE* pMove ) ;
	void	LimitPoint ( LOTTERY_MOVE* pMove, CPoint* pPnt ) ;
	void	StartBox () ;
	BOOL	MakeRoll ( std::deque<DWORD>& setItem, std::deque<DWORD>& setRoll, int nNum ) ;
	void	StartRoll () ;

public:
	enum { IDD = 700 };
	CMyButton	m_BtnX;
	CMyButton	m_BtnHelp;
	CMyStatic	m_StaPrizeName;
	CMyStatic	m_StaEmoney;
	CMyImage	m_ImgChance;
	CMyStatic	m_StaTip;
	CMyStatic	m_StaChance;
	CMyImage	m_ImgPrize;
	CMyButton	m_BtnBox15;
	CMyButton	m_BtnBox14;
	CMyButton	m_BtnBox13;
	CMyButton	m_BtnBox12;
	CMyButton	m_BtnBox11;
	CMyButton	m_BtnBox10;
	CMyButton	m_BtnBox9;
	CMyButton	m_BtnBox8;
	CMyButton	m_BtnBox7;
	CMyButton	m_BtnBox6;
	CMyButton	m_BtnBox5;
	CMyButton	m_BtnBox4;
	CMyButton	m_BtnBox3;
	CMyButton	m_BtnBox2;
	CMyButton	m_BtnBox1;
	CMyButton	m_BtnReturn;
	CMyButton	m_BtnClose;

	std::deque<LOTTERY_MOVE>	m_setMove ;
	int			m_nState ;
	CPoint		m_ptLamp ;
	CPoint		m_ptFocus ;
	CPoint		m_ptNewBox ;
	CPoint		m_ptChance ;
	CPoint		m_ptMiddle ;
	CPoint		m_ptBag ;
	CPoint		m_ptRollEnd ;
	char		m_szBoxAni[LOTTERY_COL_AMOUNT][256] ;
	char		m_szNewBoxEffect[LOTTERY_COL_AMOUNT][256] ;
	char		m_szRollEffect[LOTTERY_COL_AMOUNT][256] ;
	CMyButton*	m_pBtnBox[LOTTERY_COL_AMOUNT][LOTTERY_LINE_AMOUNT] ;
	CRoleEffect	m_objLamp ;
	CRoleEffect	m_objNewBox ;
	CRoleEffect	m_objFocus ;
	int			m_nCol ;
	int			m_nLine ;
	int			m_nChance ;
	OBJID		m_idPrize ;
	int			m_nData4B78 ;
	int			m_nData4B7C ;
	DWORD		m_dwRollDelay ;
	DWORD		m_dwBoxTime ;
	DWORD		m_dwPrizeDelay ;
	DWORD		m_dwRollTime ;
	DWORD		m_dwPrizeTime ;
	int			m_nRollRound ;
	BOOL		m_bTaken ;
	CPoint		m_ptBox ;
	DWORD		m_dwData4BA4 ;

	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

protected:

	virtual BOOL OnInitDialog();
	afx_msg void OnBtnReturn();
	afx_msg void OnBtnClose();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnX();
	afx_msg void OnBtnHelp();
	DECLARE_MESSAGE_MAP()
};

#endif
