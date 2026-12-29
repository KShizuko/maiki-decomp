#include "stdafx.h"
#include "myshell.h"
#include "DlgMercenaryMission.h"

#include <new>

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	MMS_LINE_HEIGHT		= 22 ;
const int	MMS_AWARD_HEIGHT	= 40 ;
const int	MMS_SCROLL_STEP		= 24 ;

CDlgMercenaryMission::CDlgMercenaryMission(CWnd* pParent )
	: CMyDialog(CDlgMercenaryMission::IDD, pParent)
{
	m_ptMouse.x = 0 ;
	m_ptMouse.y = 0 ;
	m_nScrollLine = 0 ;
	m_setMission.clear () ;
	CDlgMercenaryMission::LoadMission () ;
}


void CDlgMercenaryMission::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2022, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1477, m_BtnUp);
	DDX_Control(pDX, 2023, m_Slider);
	DDX_Control(pDX, 1478, m_BtnDown);
}

BEGIN_MESSAGE_MAP(CDlgMercenaryMission, CMyDialog)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1477, OnBtnUp)
	ON_BN_CLICKED(1478, OnBtnDown)
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

LRESULT CDlgMercenaryMission::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_VSCROLL )
	{
		m_nScrollLine = m_Slider.GetSliderValue () / MMS_LINE_HEIGHT ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMercenaryMission::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMercenaryMission::GetDlgRect ( rect ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61133 ) ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_Slider.Init ( rect.left, rect.top, "PublicBtnDrag", true, "PublicPageSash" ) ;
	m_Slider.SetOffset ( 3, 12 ) ;
	m_Slider.SetSliderWidth ( 209 ) ;
	m_strBg = "PetBG" ;

	return TRUE;
}

void CDlgMercenaryMission::OnBtnHelp()
{
}

void CDlgMercenaryMission::OnBtnClose()
{
	CDlgMercenaryMission::EnableWindow ( false ) ;
}

void CDlgMercenaryMission::OnBtnUp()
{
	m_Slider.SetSliderValue ( m_Slider.GetSliderValue () - MMS_SCROLL_STEP, TRUE ) ;
}

void CDlgMercenaryMission::OnBtnDown()
{
	m_Slider.SetSliderValue ( m_Slider.GetSliderValue () + MMS_SCROLL_STEP, TRUE ) ;
}

void CDlgMercenaryMission::LoadMission()
{
	char szIniFile[] = "ini/wen.ini" ;
	UINT uAmount = GetPrivateProfileInt ( "Header", "Amount", 0, szIniFile ) ;
	for ( UINT i = 0; i < uAmount; i++ )
	{
		char szSection[64] ;
		sprintf ( szSection, "Mission%d", i ) ;
#pragma push_macro("new")
#undef new
		MISSION_INFO* pMission = new ( std::nothrow ) MISSION_INFO ;
#pragma pop_macro("new")

		char szBuf[64] ;
		GetPrivateProfileString ( szSection, "Name", "NULL", szBuf, 64, szIniFile ) ;
		pMission->strName = szBuf ;
		GetPrivateProfileString ( szSection, "Order", "NULL", szBuf, 64, szIniFile ) ;
		pMission->strOrder = szBuf ;
		GetPrivateProfileString ( szSection, "RankPic", "NULL", szBuf, 64, szIniFile ) ;
		pMission->strRankPic = szBuf ;
		pMission->nTextLine = GetPrivateProfileInt ( szSection, "TextLine", 0, szIniFile ) ;
		pMission->nAwardLine = GetPrivateProfileInt ( szSection, "AwardLine", 0, szIniFile ) ;

		m_nMissionHeight = pMission->nTextLine * MMS_LINE_HEIGHT + pMission->nAwardLine * MMS_AWARD_HEIGHT ;
		m_Slider.SetMaxValue ( m_nMissionHeight ) ;

		char szKey[64] ;
		for ( int j = 0; j < pMission->nTextLine; j++ )
		{
			sprintf ( szKey, "Line%d", j ) ;
			GetPrivateProfileString ( szSection, szKey, "NULL", szBuf, 64, szIniFile ) ;
			std::string strLine = szBuf ;
			pMission->setLine.insert ( pMission->setLine.end (), 1, strLine ) ;
		}

		int nAward = GetPrivateProfileInt ( szSection, "AwardAmount", 0, szIniFile ) ;
		for ( int k = 0; k < nAward; k++ )
		{
			sprintf ( szKey, "Award%d", k ) ;
			DWORD idAward = GetPrivateProfileInt ( szSection, szKey, 0, szIniFile ) ;
			pMission->setAward.insert ( pMission->setAward.end (), 1, idAward ) ;
		}

		m_setMission.insert ( m_setMission.end (), 1, pMission ) ;
	}
}

void CDlgMercenaryMission::OnMouseMove(UINT nFlags, CPoint point)
{
	sprintf ( m_szMouse, "%d,%d", point.x, point.y ) ;
	m_ptMouse.x = point.x ;
	m_ptMouse.y = point.y ;

	CMyDialog::OnMouseMove(nFlags, point);
}
