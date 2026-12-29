#include "stdafx.h"
#include "myshell.h"
#include "DlgOfflineExercise.h"

#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"
#include "CastleManager.h"
#include "BaseFunc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	OEX_EXERCISE_CONTINUE	= 0x81 ;
const int	OEX_DLG_EXERCISE		= 0x03 ;
const int	OEX_EXERCISE_OK			= 0x1ED ;

const int	OEX_TABLE_QUERY		= 1 ;
const int	OEX_TABLE_CONFIRM	= 2 ;

const int	OEX_CASTLE_EXERCISE	= 2 ;

CDlgOfflineExercise::CDlgOfflineExercise(CWnd* pParent )
	: CMyDialog(CDlgOfflineExercise::IDD, pParent)
{
	m_nExeTime = 0 ;
	m_nPayTime = 0 ;
	m_nBlessTime = 0 ;
	m_dwData78[0] = 0 ;
	m_dwData78[1] = 0 ;
	for ( int i = 0; i < 12; i++ )
	{
		m_pStaPetName[i] = NULL ;
		m_pStaPetExp[i] = NULL ;
	}
}


void CDlgOfflineExercise::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2279, m_StaPetName12);
	DDX_Control(pDX, 2278, m_StaPetName11);
	DDX_Control(pDX, 2277, m_StaPetName10);
	DDX_Control(pDX, 2276, m_StaPetName9);
	DDX_Control(pDX, 2283, m_StaPetExp12);
	DDX_Control(pDX, 2282, m_StaPetExp11);
	DDX_Control(pDX, 2281, m_StaPetExp10);
	DDX_Control(pDX, 2280, m_StaPetExp9);
	DDX_Control(pDX, 2275, m_StaResult3);
	DDX_Control(pDX, 2274, m_StaSlideBg);
	DDX_Control(pDX, 2273, m_StaResult2);
	DDX_Control(pDX, 2271, m_StaBlessCost);
	DDX_Control(pDX, 2270, m_StaBless);
	DDX_Control(pDX, 2272, m_StaBlessMoney);
	DDX_Control(pDX, 2269, m_StaLine);
	DDX_Control(pDX, 2229, m_StaTitle);
	DDX_Control(pDX, 2247, m_SliderTime);
	DDX_Control(pDX, 2248, m_StaResult1);
	DDX_Control(pDX, 2241, m_StaTimeAdjust);
	DDX_Control(pDX, 2239, m_StaBalance);
	DDX_Control(pDX, 2238, m_StaBalanceBg);
	DDX_Control(pDX, 2243, m_StaCost);
	DDX_Control(pDX, 2242, m_StaCostBg);
	DDX_Control(pDX, 2240, m_StaMoney1);
	DDX_Control(pDX, 2244, m_StaMoney2);
	DDX_Control(pDX, 2236, m_StaTime);
	DDX_Control(pDX, 2235, m_StaTimeBg);
	DDX_Control(pDX, 2258, m_StaHeroExp);
	DDX_Control(pDX, 2249, m_StaHero);
	DDX_Control(pDX, 2259, m_StaPetExp1);
	DDX_Control(pDX, 2260, m_StaPetExp2);
	DDX_Control(pDX, 2261, m_StaPetExp3);
	DDX_Control(pDX, 2262, m_StaPetExp4);
	DDX_Control(pDX, 2263, m_StaPetExp5);
	DDX_Control(pDX, 2264, m_StaPetExp6);
	DDX_Control(pDX, 2265, m_StaPetExp7);
	DDX_Control(pDX, 2266, m_StaPetExp8);
	DDX_Control(pDX, 2250, m_StaPetName1);
	DDX_Control(pDX, 2251, m_StaPetName2);
	DDX_Control(pDX, 2252, m_StaPetName3);
	DDX_Control(pDX, 2253, m_StaPetName4);
	DDX_Control(pDX, 2254, m_StaPetName5);
	DDX_Control(pDX, 2255, m_StaPetName6);
	DDX_Control(pDX, 2256, m_StaPetName7);
	DDX_Control(pDX, 2257, m_StaPetName8);
	DDX_Control(pDX, 2237, m_StaClock);
	DDX_Control(pDX, 2246, m_BtnTimeRight);
	DDX_Control(pDX, 2245, m_BtnTimeLeft);
	DDX_Control(pDX, 2268, m_BtnContinue);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, 2267, m_BtnPay);
}

BEGIN_MESSAGE_MAP(CDlgOfflineExercise, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2267, OnBtnPay)
	ON_BN_CLICKED(2268, OnBtnContinue)
	ON_BN_CLICKED(2245, OnBtnTimeLeft)
	ON_BN_CLICKED(2246, OnBtnTimeRight)
END_MESSAGE_MAP()

LRESULT CDlgOfflineExercise::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgOfflineExercise::OnBtnClose () ;
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgOfflineExercise::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgOfflineExercise::GetDlgRect ( rect ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_BtnOk.Init ( rect.left, rect.top, "ExeConfirm" ) ;
	m_BtnContinue.Init ( rect.left, rect.top, "ExeContinue" ) ;
	m_BtnPay.Init ( rect.left, rect.top, "PayDown" ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( NULL ) ;

	m_SliderTime.Init ( rect.left, rect.top, "PublicBtnDrag", 0, "NULL" ) ;
	CRect rectSlider ;
	::GetWindowRect ( m_SliderTime.m_hWnd, rectSlider ) ;
	m_SliderTime.SetSliderWidth ( rectSlider.right - rectSlider.left ) ;
	m_SliderTime.SetMaxValue ( 100 ) ;

	m_StaSlideBg.SetWindowText ( NULL ) ;
	m_StaSlideBg.Init ( rect.left, rect.top, 0, NULL, "ResultSeleteBG" ) ;

	m_BtnTimeRight.Init ( rect.left, rect.top, "ResultSeleteR" ) ;
	m_BtnTimeLeft.Init ( rect.left, rect.top, "ResultSeleteL" ) ;

	m_StaResult1.Init ( rect.left, rect.top, 3 ) ;
	m_StaResult1.SetWindowText ( NULL ) ;
	m_StaResult2.Init ( rect.left, rect.top, 3 ) ;
	m_StaResult2.SetWindowText ( NULL ) ;
	m_StaResult3.Init ( rect.left, rect.top, 3 ) ;
	m_StaResult3.SetWindowText ( GameDataSetQuery()->GetStr ( 143530 ) ) ;
	m_StaResult1.SetFontName ( 1 ) ;
	m_StaResult2.SetFontName ( 1 ) ;
	m_StaResult3.SetFontName ( 1 ) ;

	m_StaTimeAdjust.Init ( rect.left, rect.top, 3 ) ;
	m_StaTimeAdjust.SetWindowText ( NULL ) ;

	m_StaTimeBg.Init ( rect.left, rect.top, 0, NULL, "ExeTimeBG01" ) ;
	m_StaTimeBg.SetWindowText ( NULL ) ;
	m_StaTime.Init ( rect.left, rect.top ) ;
	m_StaBalanceBg.Init ( rect.left, rect.top, 0, NULL, "ExeMoneyBG02" ) ;
	m_StaBalanceBg.SetWindowText ( NULL ) ;
	m_StaMoney1.Init ( rect.left, rect.top, 0, NULL, "PublicBtnMoney04" ) ;
	m_StaCostBg.Init ( rect.left, rect.top, 0, NULL, "ExeMoneyBG01" ) ;
	m_StaCostBg.SetWindowText ( NULL ) ;
	m_StaMoney2.Init ( rect.left, rect.top, 0, NULL, "PublicBtnMoney04" ) ;
	m_StaBless.Init ( rect.left, rect.top, 0, NULL, "ExeBlessBG" ) ;
	m_StaBless.SetWindowText ( NULL ) ;
	m_StaBlessCost.SetWindowText ( "0" ) ;
	m_StaCost.Init ( rect.left, rect.top ) ;
	m_StaBlessCost.Init ( rect.left, rect.top ) ;
	m_StaBalance.Init ( rect.left, rect.top ) ;
	m_StaLine.Init ( rect.left, rect.top, 0, NULL, "ExeLine" ) ;
	m_StaClock.Init ( rect.left, rect.top, 0, NULL, "ExerciseClock" ) ;
	m_StaHero.Init ( rect.left, rect.top, 3 ) ;
	m_StaHero.SetFontName ( 1 ) ;
	m_StaHero.SetWindowText ( GameDataSetQuery()->GetStr ( 141118 ) ) ;

	m_StaHeroExp.Init ( rect.left, rect.top ) ;
	m_StaPetExp1.Init ( rect.left, rect.top ) ;
	m_StaPetExp2.Init ( rect.left, rect.top ) ;
	m_StaPetExp3.Init ( rect.left, rect.top ) ;
	m_StaPetExp4.Init ( rect.left, rect.top ) ;
	m_StaPetExp5.Init ( rect.left, rect.top ) ;
	m_StaPetExp6.Init ( rect.left, rect.top ) ;
	m_StaPetExp7.Init ( rect.left, rect.top ) ;
	m_StaPetExp8.Init ( rect.left, rect.top ) ;
	m_StaPetExp9.Init ( rect.left, rect.top ) ;
	m_StaPetExp10.Init ( rect.left, rect.top ) ;
	m_StaPetExp11.Init ( rect.left, rect.top ) ;
	m_StaPetExp12.Init ( rect.left, rect.top ) ;
	m_StaPetName1.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName2.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName3.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName4.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName5.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName6.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName7.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName8.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName9.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName10.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName11.Init ( rect.left, rect.top, 3 ) ;
	m_StaPetName12.Init ( rect.left, rect.top, 3 ) ;

	m_pStaPetName[0] = &m_StaPetName1 ;
	m_pStaPetName[1] = &m_StaPetName2 ;
	m_pStaPetName[2] = &m_StaPetName3 ;
	m_pStaPetName[3] = &m_StaPetName4 ;
	m_pStaPetName[4] = &m_StaPetName5 ;
	m_pStaPetName[5] = &m_StaPetName6 ;
	m_pStaPetName[6] = &m_StaPetName7 ;
	m_pStaPetName[7] = &m_StaPetName8 ;
	m_pStaPetName[8] = &m_StaPetName9 ;
	m_pStaPetName[9] = &m_StaPetName10 ;
	m_pStaPetName[10] = &m_StaPetName11 ;
	m_pStaPetName[11] = &m_StaPetName12 ;
	m_pStaPetExp[1] = &m_StaPetExp2 ;
	m_pStaPetExp[2] = &m_StaPetExp3 ;
	m_pStaPetExp[3] = &m_StaPetExp4 ;
	m_pStaPetExp[4] = &m_StaPetExp5 ;
	m_pStaPetExp[5] = &m_StaPetExp6 ;
	m_pStaPetExp[6] = &m_StaPetExp7 ;
	m_pStaPetExp[7] = &m_StaPetExp8 ;
	m_pStaPetExp[8] = &m_StaPetExp9 ;
	m_pStaPetExp[9] = &m_StaPetExp10 ;
	m_pStaPetExp[10] = &m_StaPetExp11 ;
	m_pStaPetExp[0] = &m_StaPetExp1 ;
	m_pStaPetExp[11] = &m_StaPetExp12 ;
	for ( int i = 0; i < 12; i++ )
		m_pStaPetName[i]->SetFontName ( 1 ) ;

	m_StaTime.SetWindowText ( NULL ) ;
	m_StaLine.SetWindowText ( NULL ) ;
	m_StaClock.SetWindowText ( NULL ) ;
	m_StaMoney1.SetWindowText ( NULL ) ;
	m_StaMoney2.SetWindowText ( NULL ) ;
	m_StaCost.SetWindowText ( NULL ) ;
	m_StaBlessMoney.SetWindowText ( NULL ) ;
	m_StaBalance.SetWindowText ( NULL ) ;

	m_SliderTime.EnableWindow ( false ) ;
	m_StaSlideBg.EnableWindow ( false ) ;
	m_BtnTimeRight.EnableWindow ( false ) ;
	m_BtnTimeLeft.EnableWindow ( false ) ;
	m_StaTimeAdjust.EnableWindow ( false ) ;

	m_strBg = "ExerciseBG" ;

	return TRUE;
}

void CDlgOfflineExercise::ClearPetNames()
{
	m_StaHeroExp.SetWindowText ( "" ) ;
	for ( int i = 0; i < 12; i++ )
	{
		m_pStaPetName[i]->SetWindowText ( "" ) ;
		m_pStaPetExp[i]->SetWindowText ( "" ) ;
	}
}

void CDlgOfflineExercise::OnBtnClose()
{
	EnableWindow ( false ) ;
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141129 ), 0x7D5, 0xFF0000, 0, 0, 0 ) ;
}

int CDlgOfflineExercise::GetExeTime()
{
	return m_nBlessTime + m_nPayTime ;
}

void CDlgOfflineExercise::OnBtnOk()
{
	g_objHero.ActTable ( OEX_TABLE_CONFIRM, CDlgOfflineExercise::GetExeTime () ) ;
	CDlgOfflineExercise::GetParent ()->PostMessage ( WM_MY_MESSAGE, OEX_EXERCISE_OK, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgOfflineExercise::OnBtnPay()
{
	int nType = 0 ;
	::IniDataGet ( "ini/oem.dat", "AccountSetup", "Type", nType ) ;
	if ( nType == 0 )
	{
		if ( strcmp ( GameDataSetQuery()->GetStr ( 141128 ), "" ) != 0 )
			::ShellExecute ( m_hWnd, NULL, GameDataSetQuery()->GetStr ( 141128 ), NULL, NULL, SW_SHOW ) ;
	}
	else
	{
		char szUrl[256] = "" ;
		if ( ::IniStrGet ( "./ini/oem.dat", "VipLink", "URL", szUrl ) && szUrl[0] != 0 )
			::ShellExecute ( m_hWnd, NULL, szUrl, NULL, NULL, SW_SHOW ) ;
	}
	CDlgOfflineExercise::GetParent ()->PostMessage ( WM_MY_MESSAGE, OEX_EXERCISE_CONTINUE, OEX_DLG_EXERCISE ) ;
	EnableWindow ( false ) ;
}

void CDlgOfflineExercise::OnBtnContinue()
{
	CastleManagerQuery ()->SendCmd29Zero () ;
	CastleManagerQuery ()->SetData24C ( OEX_CASTLE_EXERCISE ) ;
}

void CDlgOfflineExercise::OpenExercise(int nExeTime, int nBlessTime, BOOL bFlag)
{
	EnableWindow ( true ) ;
	m_nBlessTime = nBlessTime ;
	m_nExeTime = nExeTime ;
	m_nPayTime = 0 ;
	CDlgOfflineExercise::RequestExp () ;
	CDlgOfflineExercise::ClearPetNames () ;

	int nAmount = g_objHero.GetListItemAmount ( 0 ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		if ( i >= 12 )
			break ;
		CItem* pItem = g_objHero.GetListItem ( i, 0 ) ;
		if ( pItem )
			m_pStaPetName[i]->SetWindowText ( pItem->GetMonsterName () ) ;
	}

	char szMsg[256] ;
	int nTableTime = g_objHero.m_dwTableParam[2] * 10 ;
	int nTime = m_nExeTime + nTableTime ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141131 ), nTime / 60, nTime % 60 ) ;
	m_StaResult1.SetWindowText ( szMsg ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141132 ), nTableTime / 60, nTableTime % 60 ) ;
	m_StaResult2.SetWindowText ( szMsg ) ;
}

BOOL CDlgOfflineExercise::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTimeBg.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTime.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaResult1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHeroExp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHero.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < 12; i++ )
		{
			m_pStaPetName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaPetExp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_StaClock.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnContinue.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPay.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaResult2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaResult3.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgOfflineExercise::RequestExp()
{
	g_objHero.ActTable ( OEX_TABLE_QUERY, CDlgOfflineExercise::GetExeTime () ) ;
}

void CDlgOfflineExercise::SetExpResult(int nTable)
{
	char szMsg[256] ;
	int nTime = m_nBlessTime + m_nPayTime ;
	_itoa ( nTime / 15, szMsg, 10 ) ;
	m_StaCost.SetWindowText ( szMsg ) ;
	_itoa ( m_nPayTime / 15, szMsg, 10 ) ;
	m_StaBlessCost.SetWindowText ( szMsg ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141120 ), nTime / 60, nTime % 60 ) ;
	m_StaTime.SetWindowText ( szMsg ) ;

	{
		int nLevel = g_objHero.GetLev () ;
		double dPercent = 0 ;
		__int64 i64Next = g_objHero.GetNextLevelExp ( 0, g_objHero.GetLev () ) ;
		__int64 i64Exp = g_objHero.GetExp () ;
		if ( i64Next != 0 )
			dPercent = ( double )i64Exp / ( double )i64Next ;
		float fLevel = ( int )( ( dPercent + nLevel ) * 1000.0f ) * 0.001f ;
		float fNext = fLevel ;
		if ( nTable > 0 )
		{
			TableRecord* pRecord = g_objHero.FindTableRecord ( nTable, 0, false ) ;
			if ( pRecord == NULL )
			{
				g_objHero.ActTable ( OEX_TABLE_QUERY, nTable ) ;
				return ;
			}
			fNext = pRecord->fValue * 0.001f ;
		}
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141122 ), fLevel, fNext ) ;
		m_StaHeroExp.SetWindowText ( szMsg ) ;
	}

	int nAmount = g_objHero.GetListItemAmount ( 0 ) ;
	for ( int i = 0; i < nAmount; i++ )
	{
		if ( i >= 12 )
			break ;
		CItem* pItem = g_objHero.GetListItem ( i, 0 ) ;
		if ( pItem == NULL )
			continue ;
		int nLevel = pItem->GetAmountLimit () ;
		double dPercent = 0 ;
		__int64 i64Next = g_objHero.GetNextLevelExp ( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData31C : 1, nLevel ) ;
		if ( i64Next != 0 )
		{
			__int64 i64Exp = 0 ;
			if ( pItem->QueryEudemonInfo () )
				i64Exp = ( ( __int64 )pItem->QueryEudemonInfo ()->m_dwData34 << 32 ) | pItem->QueryEudemonInfo ()->m_dwData30 ;
			dPercent = ( double )Int64MulDiv ( i64Exp, i64Next, 100000 ) * 0.00001 ;
		}
		float fLevel = ( int )( ( dPercent + nLevel ) * 1000.0f ) * 0.001f ;
		float fNext = fLevel ;
		if ( nTable > 0 )
		{
			TableRecord* pRecord = g_objHero.FindTableRecord ( nTable, pItem->GetID (), true ) ;
			if ( pRecord != NULL )
				fNext = pRecord->fValue * 0.001f ;
		}
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141122 ), fLevel, fNext ) ;
		m_pStaPetExp[i]->SetWindowText ( szMsg ) ;
	}
}

BOOL CDlgOfflineExercise::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgOfflineExercise::OnBtnTimeLeft()
{
}

void CDlgOfflineExercise::OnBtnTimeRight()
{
}
