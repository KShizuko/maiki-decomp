#include "stdafx.h"
#include "myshell.h"
#include "DlgBattleHint.h"

#include "Hero.h"
#include "Nobility.h"
#include "GameDataSetProvisional.h"
#include <math.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const float	BATTLEHINT_VALUE_EPSILON	= 0.000001f ;
const int	BATTLEHINT_SECOND_MAX		= 1000 ;

static float GetBattleValue ( const NobilityBattleInfo* pInfo )
{
	return *( const float* )&pInfo->dwData68 ;
}

CDlgBattleHint::CDlgBattleHint(CWnd* pParent )
	: CMyDialog(CDlgBattleHint::IDD, pParent)
{
}


void CDlgBattleHint::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1721, m_StaTime);
	DDX_Control(pDX, 3052, m_ImgBg);
	DDX_Control(pDX, 3051, m_StaPotency);
	DDX_Control(pDX, 1523, m_PrgTime);
}


BEGIN_MESSAGE_MAP(CDlgBattleHint, CMyDialog)
END_MESSAGE_MAP()

BOOL CDlgBattleHint::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_ImgBg.Show ( m_Pnt.x, m_Pnt.y ) ;
	NobilityBattleInfo* pInfo = g_objHero.QueryNobility ()->GetBattleInfo () ;
	if ( pInfo != NULL )
	{
		DWORD dwDuration = pInfo->dwDuration ;
		DWORD dwSecond = ( pInfo->dwBegin + dwDuration - ::TimeGet () ) / 1000 ;
		if ( dwDuration != 0 && !( fabs ( GetBattleValue ( pInfo ) ) < BATTLEHINT_VALUE_EPSILON )
			&& ( int )dwSecond >= 0 && ( int )dwSecond < BATTLEHINT_SECOND_MAX )
		{
			m_PrgTime.ResetValue ( 0, ( int )dwDuration / 1000 ) ;
			m_PrgTime.Show ( m_Pnt.x, m_Pnt.y, dwSecond, dwSecond, 0xFF, false ) ;
			char szText[256] ;
			memset ( szText, 0L, sizeof ( szText ) ) ;
			sprintf ( szText, "%d", dwSecond ) ;
			m_StaTime.SetWindowText ( szText ) ;
		}
		if ( fabs ( GetBattleValue ( pInfo ) ) < BATTLEHINT_VALUE_EPSILON )
		{
			EnableWindow ( false ) ;
			return false ;
		}
	}
	m_StaPotency.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTime.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

BOOL CDlgBattleHint::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaPotency.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTime.SetFontColor ( strtol ( GameDataSetQuery()->GetStr ( 160939 ), NULL, 16 ) ) ;
	m_ImgBg.Init ( rect.left, rect.top, "HintEmpty", 2, -1, "NULL" ) ;
	m_PrgTime.Init ( rect.left, rect.top, "HintFull", 0, 100, 10 ) ;
	m_strBg = "HintBG" ;

	return TRUE;
}

void CDlgBattleHint::Refresh()
{
	NobilityBattleInfo* pInfo = g_objHero.QueryNobility ()->GetBattleInfo () ;
	if ( pInfo == NULL )
		return ;
	if ( fabs ( GetBattleValue ( pInfo ) ) < BATTLEHINT_VALUE_EPSILON )
	{
		EnableWindow ( false ) ;
		return ;
	}
	char szText[256] ;
	memset ( szText, 0L, sizeof ( szText ) ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 160930 ), ( double )GetBattleValue ( pInfo ) ) ;
	m_StaPotency.SetWindowText ( szText ) ;
}
