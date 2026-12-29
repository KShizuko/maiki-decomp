#include "stdafx.h"
#include "myshell.h"
#include "DlgHead.h"

#include "Hero.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "GameDataSetProvisional.h"
#include "StatusTips.h"
#include "Counsellor.h"
#include "AutoRun.h"
#include "MyGameDataImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	HED_ON_AUTOPET		= 0xDF ;
const DWORD	HED_PROFESSION_20	= 20 ;
const DWORD	HED_PROFESSION_30	= 30 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
static void HeadPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgHead::CDlgHead(CWnd* pParent )
	: CMyDialog(CDlgHead::IDD, pParent)
{
	m_dwDataB0 = 0 ;
	m_dwLastLife = 0 ;
	m_btAlert = 0 ;
	m_dwPkLockTime = 0 ;
	m_btDataCC = 0 ;
	m_btDataCD = 0 ;
	m_dwWarnTime = 0 ;
}


void CDlgHead::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1882, m_Sta1882);
	DDX_Control(pDX, 1881, m_Sta1881);
	DDX_Control(pDX, 1527, m_PrgCounsellor);
	DDX_Control(pDX, 1900, m_BtnCurse);
	DDX_Control(pDX, 1899, m_BtnAutoPet);
	DDX_Control(pDX, 1898, m_BtnBless);
	DDX_Control(pDX, 1678, m_StaSp);
	DDX_Control(pDX, 1677, m_StaMp);
	DDX_Control(pDX, 1441, m_StaHp);
	DDX_Control(pDX, 1879, m_StaLevel);
	DDX_Control(pDX, 1897, m_StaIconMask);
	DDX_Control(pDX, 1526, m_PrgSp2);
	DDX_Control(pDX, 1525, m_PrgSp);
	DDX_Control(pDX, 1524, m_PrgMp);
	DDX_Control(pDX, 1523, m_PrgHp);
	DDX_Control(pDX, 1896, m_ChkPk);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_IMG_HEADB, m_ImgHeadB);
	DDX_Control(pDX, 1880, m_Sta1880);
}

BEGIN_MESSAGE_MAP(CDlgHead, CMyDialog)
	ON_BN_CLICKED(1896, OnChkPk)
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(1899, OnBtnAutoPet)
END_MESSAGE_MAP()

LRESULT CDlgHead::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_dwWarnTime = 0 ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgHead::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgHead::GetDlgRect ( rect ) ;

	m_nSlideFrom = 3 ;

	m_ImgHeadB.Init ( rect.left, rect.top, NULL, FACE_IMAGE ) ;

	m_StaIconMask.Init ( rect.left, rect.top, 1, "MainRoleIconMask" ) ;
	m_StaIconMask.InsertImage () ;
	m_ChkPk.Init ( rect.left, rect.top, "PkMode", 5 ) ;
	m_BtnBless.Init ( rect.left, rect.top, "bless2" ) ;
	m_BtnCurse.Init ( rect.left, rect.top, "" ) ;
	m_BtnAutoPet.Init ( rect.left, rect.top, "AutoPet" ) ;
	m_Sta1880.Init ( rect.left, rect.top ) ;
	m_BtnBless.EnableWindow ( false ) ;
	m_BtnCurse.EnableWindow ( false ) ;
	m_BtnAutoPet.EnableWindow ( false ) ;
	m_Sta1880.EnableWindow ( false ) ;

	m_StaTitle.Init ( rect.left, rect.top ) ;
	m_StaTitle.SetFontType ( 0 ) ;
	m_StaTitle.SetStaticPosType ( 1 ) ;
	m_StaTitle.SetFontColor ( 0xC69608 ) ;
	m_StaLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaHp.Init ( rect.left, rect.top ) ;
	m_StaMp.Init ( rect.left, rect.top ) ;
	m_StaSp.Init ( rect.left, rect.top ) ;
	m_Sta1881.Init ( rect.left, rect.top ) ;
	m_Sta1882.Init ( rect.left, rect.top ) ;

	m_PrgHp.Init ( rect.left, rect.top, "ProgressHp", 0, 100, 10 ) ;
	m_PrgMp.Init ( rect.left, rect.top, "ProgressMp", 0, 100, 10 ) ;
	m_PrgSp.Init ( rect.left, rect.top, "ProgressSp", 0, 100, 10 ) ;
	m_PrgCounsellor.Init ( rect.left, rect.top, "counsellor-thew", 0, 100, 10 ) ;
	m_PrgSp2.Init ( rect.left, rect.top, "ProgressSp2", 0, 100, 10 ) ;

	CRect rectChk ;
	m_ChkPk.GetWindowRect ( rectChk ) ;
	m_rcPk.left = rectChk.left - rect.left ;
	m_rcPk.top = rectChk.top - rect.top ;
	m_rcPk.right = rectChk.right - rect.left ;
	m_rcPk.bottom = rectChk.bottom - rect.top + 10 ;
	m_StaTitle.GetWindowRect ( m_rcTitle ) ;
	m_rcTitle.OffsetRect ( -rect.left, -rect.top ) ;

	m_pSpVar = RoleDataQuery()->GetGlobalVariable ( 0, 2 ) ;

	m_strBg = "MainRoleInfo" ;

	return TRUE;
}

CMyPos CDlgHead::ScreenToShow(int nX, int nY)
{
	CMyPos posWorld, posShow;
	g_objGameMap.Screen2World(nX, nY, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posShow.x, posShow.y);
	return posShow;
}

BOOL CDlgHead::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;

	m_objEffectDanger.Process () ;
	CMyPos posShow = this->ScreenToShow ( 9, 7 ) ;
	m_objEffectDanger.Show ( posShow.x, posShow.y, NULL ) ;

	this->UpdateInfo () ;

	if ( g_objHero.GetProfession () == HED_PROFESSION_30 )
		m_strBg = "MainRoleInfo03" ;
	else
		m_strBg = "MainRoleInfo" ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( ( g_objHero.GetProfession () == HED_PROFESSION_20 ) ? 0 : 1, m_Pnt.x, m_Pnt.y ) ;

	m_ImgHeadB.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaIconMask.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;

	m_PrgHp.Show ( m_Pnt.x, m_Pnt.y, g_objHero.GetData ( CPlayer::_PLAYER_LIFE ), g_objHero.GetData ( CPlayer::_PLAYER_CURRENTLIFE ), 255, false ) ;
	if ( g_objHero.GetProfession () != HED_PROFESSION_20 )
		m_PrgMp.Show ( m_Pnt.x, m_Pnt.y, g_objHero.GetData ( CPlayer::_PLAYER_MANA ), g_objHero.GetCurMana (), 255, false ) ;

	DWORD dwSp = g_objHero.GetPhysicalForce () ;
	if ( m_pSpVar != NULL )
	{
		if ( dwSp <= ( DWORD )m_pSpVar->nData[1] )
			m_PrgSp.AddEffect ( "interface190", true ) ;
		else if ( dwSp > ( DWORD )m_pSpVar->nData[3] && dwSp < 100 )
			m_PrgSp.AddEffect ( "interface191", true ) ;
		else
			m_PrgSp.DelEffect ( "" ) ;
	}
	int nAdd = 0 ;
	COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( 8 ) ;
	if ( pInfo != NULL )
	{
		COUNSELLOR_SHOW show ;
		show.nPosX		= 0 ;
		show.nPosY		= 0 ;
		show.nOffsetX	= 0 ;
		show.fValue		= 0 ;
		show.bFloat		= false ;
		show.bPercent	= false ;
		CounsellorQuery ()->GetShow ( pInfo, &show, 0 ) ;
		if ( show.fValue > 0 )
			nAdd = ( int )show.fValue ;
	}
	if ( dwSp > 100 )
	{
		m_PrgCounsellor.ResetValue ( 0, 150 ) ;
		if ( dwSp <= ( DWORD )( nAdd + 100 ) )
		{
			m_PrgSp.Show ( m_Pnt.x, m_Pnt.y, 100, 100, 255, false ) ;
			m_PrgCounsellor.Show ( m_Pnt.x, m_Pnt.y, dwSp - 100, dwSp - 100, 255, false ) ;
		}
		else if ( g_objHero.GetData11D8 () )
		{
			int nRest = ( int )( nAdd - dwSp + 200 ) ;
			if ( nRest > nAdd * 100 / 150 )
			{
				m_PrgSp2.ResetValue ( 0, 100 ) ;
				m_PrgSp2.Show ( m_Pnt.x, m_Pnt.y, 100, 100, 255, false ) ;
				m_PrgSp.Show ( m_Pnt.x, m_Pnt.y, nRest, nRest, 255, false ) ;
				m_PrgCounsellor.Show ( m_Pnt.x, m_Pnt.y, nAdd, nAdd, 255, false ) ;
			}
			else
			{
				m_PrgSp2.Show ( m_Pnt.x, m_Pnt.y, 100, 100, 255, false ) ;
				m_PrgCounsellor.Show ( m_Pnt.x, m_Pnt.y, nRest * 150 / 100, nRest * 150 / 100, 255, false ) ;
			}
		}
	}
	else
		m_PrgSp.Show ( m_Pnt.x, m_Pnt.y, dwSp, dwSp, 255, false ) ;
	m_ChkPk.Show ( m_Pnt.x, m_Pnt.y ) ;

	CPoint pt ;
	::GetCursorPos ( &pt ) ;

	m_btAlert = 0 ;
	if ( g_objHero.GetData ( CPlayer::_PLAYER_LIFE ) != m_dwLastLife )
	{
		if ( m_dwLastLife > g_objHero.GetData ( CPlayer::_PLAYER_LIFE )
				&& g_objHero.GetData ( CPlayer::_PLAYER_LIFE ) * 3 <= g_objHero.GetMaxLife () )
			m_btAlert = 1 ;
		else
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( g_objHero.m_idWhoAttackMe, false ) ;
			if ( pPlayer != NULL && pPlayer->IsPlayer () && g_objHero.GetPkMode () == PKMODE_MONSTERONLY )
				m_btAlert = 2 ;
		}
		m_dwLastLife = g_objHero.GetData ( CPlayer::_PLAYER_LIFE ) ;
	}
	if ( m_btAlert == 1 )
	{
		if ( !m_objEffect.TestEffect ( "interface006" ) )
		{
			m_objEffect.Clear () ;
			m_objEffect.Add ( "interface006" ) ;
		}
	}
	else if ( m_btAlert == 2 )
	{
		if ( !m_objEffect.TestEffect ( "PK-Alert" ) )
		{
			m_objEffect.Clear () ;
			m_objEffect.Add ( "PK-Alert" ) ;
		}
	}

	CAutoRun* pAutoRun = g_objHero.QueryAutoRun () ;
	if ( pAutoRun->IsRunning () )
	{
		if ( pAutoRun->IsMoving () )
		{
			this->ClearEffect ( "autorun_wait" ) ;
			this->AddEffect ( "autorun", false, false ) ;
		}
		else
		{
			this->ClearEffect ( "autorun" ) ;
			this->AddEffect ( "autorun_wait", false, false ) ;
		}
	}

	if ( g_objHero.GetProfession () == HED_PROFESSION_30 )
	{
		IAni* pAniEnergy = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
															"Maingnosisenergy",
															EXIGENCE_IMMEDIATE ) ;
		if ( pAniEnergy != NULL )
		{
			DWORD dwMax = g_objHero.GetData ( 17 ) ;
			DWORD dwCur = g_objHero.GetData ( 3 ) ;
			if ( dwCur > 0 )
			{
				if ( dwMax <= 1 )
					dwMax = 1 ;
				float fHeight = ( float )( ( double )( __int64 )dwCur / ( int )dwMax * 32.0f ) ;
				CMyBitmap* pFrame = pAniEnergy->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rc ;
					::GetWindowRect ( m_Sta1881.m_hWnd, rc ) ;
					CDlgHead::ScreenToClient ( rc ) ;
					int nWidth = pFrame->GetWidth () ;
					RECT rcSrc ;
					rcSrc.left = 0 ;
					rcSrc.top = ( int )( 32.0f - fHeight ) ;
					rcSrc.right = nWidth ;
					rcSrc.bottom = 32 ;
					pAniEnergy->ShowEx ( 0, rc.left + m_Pnt.x, ( int )( ( m_Pnt.y + rc.top ) + ( 32.0f - fHeight ) ), &rcSrc,
										 nWidth, 32 - ( int )( 32.0f - fHeight ), 0, 0 ) ;
				}
			}
		}
		IAni* pAniIcon = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  "MaingnosisenergyL",
														  EXIGENCE_IMMEDIATE ) ;
		if ( pAniIcon != NULL )
		{
			CRect rc ;
			::GetWindowRect ( m_Sta1882.m_hWnd, rc ) ;
			CDlgHead::ScreenToClient ( rc ) ;
			pAniIcon->Show ( 0, rc.left + m_Pnt.x, m_Pnt.y + rc.top, 0, 0 ) ;
		}
		CRect rcTip ;
		::GetWindowRect ( m_Sta1882.m_hWnd, rcTip ) ;
		rcTip.right = rcTip.left + 32 ;
		rcTip.bottom = rcTip.top + 32 ;
		if ( ::PtInRect ( rcTip, pt ) )
		{
			CDlgHead::ScreenToClient ( rcTip ) ;
			char szTip[256] = "" ;
			DWORD dwMaxTip = g_objHero.GetData ( 17 ) ;
			DWORD dwCurTip = g_objHero.GetData ( 3 ) ;
			sprintf ( szTip, GameDataSetQuery()->GetStr ( 146095 ), dwCurTip, dwMaxTip ) ;
			ShowTipText ( szTip, rcTip.left + m_Pnt.x, rcTip.top + m_Pnt.y + 65, strlen ( szTip ) / 2 + 1, 0xFFFFFF, 0 ) ;
		}
	}

	int nIndex = -1 ;
	CRect rc ;
	m_PrgHp.GetWindowRect ( rc ) ;
	if ( rc.PtInRect ( pt ) )
		nIndex = 0 ;
	if ( g_objHero.GetProfession () != HED_PROFESSION_20 )
	{
		m_PrgMp.GetWindowRect ( rc ) ;
		if ( rc.PtInRect ( pt ) )
			nIndex = 1 ;
	}
	m_PrgSp.GetWindowRect ( rc ) ;
	if ( rc.PtInRect ( pt ) )
		nIndex = 2 ;
	m_ChkPk.GetWindowRect ( rc ) ;
	if ( rc.PtInRect ( pt ) || m_dwPkLockTime >= ::TimeGet () )
		nIndex = 3 ;

	switch ( nIndex )
	{
	case 0:
		{
			char szText[64] = "" ;
			sprintf ( szText, "HP:%d/%d", g_objHero.GetData ( CPlayer::_PLAYER_LIFE ), g_objHero.GetMaxLife () ) ;
			CMyStatic* pSta = ( g_objHero.GetProfession () == HED_PROFESSION_20 ) ? &m_StaMp : &m_StaHp ;
			pSta->SetWindowText ( szText ) ;
			pSta->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		break ;
	case 1:
		if ( g_objHero.GetProfession () != HED_PROFESSION_20 )
		{
			char szText[64] = "" ;
			sprintf ( szText, "MP:%d/%d", g_objHero.GetData ( CPlayer::_PLAYER_MANA ), g_objHero.GetMaxMana () ) ;
			m_StaMp.SetWindowText ( szText ) ;
			m_StaMp.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		break ;
	case 2:
		{
			char szText[64] = "" ;
			sprintf ( szText, "SP:%d/%d", g_objHero.GetPhysicalForce (), g_objHero.GetPlayerInfo()->dwMaxPhysicalForce ) ;
			m_StaSp.SetWindowText ( szText ) ;
			m_StaSp.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		break ;
	case 3:
		this->ShowPkTip () ;
		break ;
	}

	m_objEffect.Process () ;
	posShow = this->ScreenToShow ( m_Pnt.x + 9, m_Pnt.y + 7 ) ;
	m_objEffect.Show ( posShow.x, posShow.y, NULL ) ;
	return true ;
}

void CDlgHead::ShowPkTip()
{
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  "PkModeSash01",
													  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni != NULL )
		ShowAni->Show ( m_ChkPk.GetCheckValue (), m_Pnt.x + 20, m_Pnt.y + 55 ) ;

	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	char szTip[256] = "" ;
	switch ( m_ChkPk.GetCheckValue () )
	{
	case 0:
		strncpy ( szTip, GameDataSetQuery()->GetStr ( 61124 ), 255 ) ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 61125 ) ) ;
		break ;
	case 1:
		strncpy ( szTip, GameDataSetQuery()->GetStr ( 61126 ), 255 ) ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 61127 ) ) ;
		break ;
	case 2:
		strncpy ( szTip, GameDataSetQuery()->GetStr ( 61128 ), 255 ) ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 61129 ) ) ;
		break ;
	case 3:
		strncpy ( szTip, GameDataSetQuery()->GetStr ( 61130 ), 255 ) ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 61131 ) ) ;
		break ;
	case 4:
		strncpy ( szTip, GameDataSetQuery()->GetStr ( 161050 ), 255 ) ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 161051 ) ) ;
		break ;
	}

	int nLine = 1 ;
	for ( UINT i = 0; i < strlen ( szTip ); i += 28 )
	{
		char szLine[29] ;
		memset ( szLine, 0, sizeof ( szLine ) ) ;
		strncpy ( szLine, szTip + i, 28 ) ;
		szLine[strlen ( szLine )] = 0 ;
		CMyBitmap::ShowString ( m_Pnt.x + 32, m_Pnt.y + 85 + ( sizeFont.iHeight + 2 ) * nLine, 0xFFFFFFFF, szLine ) ;
		nLine++ ;
	}
}

void CDlgHead::OnChkPk()
{
	g_objHero.SetPkMode ( m_ChkPk.GetCheckValue (), true ) ;
}

void CDlgHead::UpdateInfo()
{
	m_PrgHp.ResetValue ( 0, g_objHero.GetMaxLife () ) ;
	m_PrgMp.ResetValue ( 0, g_objHero.GetMaxMana () ) ;
	m_PrgSp.ResetValue ( 0, 100 ) ;
	m_ImgHeadB.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), 2 ) ;

	char szLevel[32] = "" ;
	_itoa ( g_objHero.GetLev (), szLevel, 10 ) ;
	char szOld[32] ;
	m_StaLevel.GetWindowText ( szOld, 32 ) ;
	if ( strcmp ( szOld, "" ) != 0 && strcmp ( szLevel, szOld ) != 0 )
	{
		if ( !m_objEffect.TestEffect ( "interface002" ) )
		{
			m_objEffect.Clear () ;
			m_objEffect.Add ( "interface005" ) ;
		}
	}
	m_StaLevel.SetWindowText ( szLevel ) ;
	m_StaTitle.SetWindowText ( g_objHero.GetName () ) ;

	if ( g_objHero.GetData ( CPlayer::_PLAYER_LIFE ) > 0
			&& g_objHero.GetData ( CPlayer::_PLAYER_LIFE ) * 100 / g_objHero.GetMaxLife () < 30 )
	{
		if ( !m_objEffectDanger.TestEffect ( "Danger" ) )
		{
			m_objEffectDanger.Add ( "Danger" ) ;
			if ( gpDlgShell )
				HeadPlaySoundEvent ( 10108 ) ;
		}
		if ( m_dwWarnTime < ::TimeGet () )
		{
			m_dwWarnTime += 3000 ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127055 ) ) ;
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127055 ) ) ;
		}
	}

	if ( g_objHero.m_idWhoAttackMe != 0 && ::TimeGet () - g_objHero.m_dwTimeWhoAttackMe < 3000 )
	{
		OBJID idAttacker = g_objHero.m_idWhoAttackMe ;
		if ( ( idAttacker >= PLAYER_ID_FIRST && idAttacker <= PLAYER_ID_LAST )
				|| ( idAttacker >= CALLPETID_FIRST && idAttacker <= CALLPETID_LAST ) )
		{
			if ( !m_objEffectDanger.TestEffect ( "Danger" ) )
			{
				m_objEffectDanger.Add ( "Danger" ) ;
				if ( gpDlgShell )
					HeadPlaySoundEvent ( 10108 ) ;
			}
		}
	}
}

void CDlgHead::AddEffect(const char* pszEffect, bool bEverPlay, bool bForce)
{
	if ( !m_objEffect.TestEffect ( pszEffect ) || bForce )
	{
		m_objEffect.Add ( pszEffect ) ;
		if ( bEverPlay )
			m_objEffect.EverPlay () ;
	}
}

void CDlgHead::ClearEffect(const char* pszEffect)
{
	if ( pszEffect != NULL && strlen ( pszEffect ) != 0 )
	{
		if ( m_objEffect.TestEffect ( pszEffect ) )
			m_objEffect.DeleteByName ( pszEffect ) ;
	}
	else
		m_objEffect.Clear () ;
}

void CDlgHead::ResetLayout()
{
	if ( g_objHero.GetProfession () == HED_PROFESSION_20 )
	{
		m_StaTitle.MoveWindow ( m_rcTitle.left, m_rcTitle.top, m_rcTitle.right - m_rcTitle.left, m_rcTitle.bottom - m_rcTitle.top, false ) ;
		m_StaTitle.m_IntPoint.x = m_rcTitle.left ;
		m_StaTitle.m_IntPoint.y = m_rcTitle.top ;
		CRect rc ;
		m_PrgHp.GetWindowRect ( rc ) ;
		m_PrgHp.MoveWindow ( 105, 46, rc.right - rc.left, rc.bottom - rc.top, false ) ;
		m_PrgHp.SetIntPoint ( 105, 46 ) ;
	}
	else
	{
		CRect rc = m_rcTitle ;
		rc.OffsetRect ( -4, -11 ) ;
		m_StaTitle.MoveWindow ( rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, false ) ;
		m_StaTitle.m_IntPoint.x = rc.left ;
		m_StaTitle.m_IntPoint.y = rc.top ;
		m_PrgHp.GetWindowRect ( rc ) ;
		m_PrgHp.MoveWindow ( 105, 35, rc.right - rc.left, rc.bottom - rc.top, false ) ;
		m_PrgHp.SetIntPoint ( 105, 35 ) ;
	}
	CMyDialog::EnableWindow ( true ) ;
}

void CDlgHead::ChangePkMode(bool bLock)
{
	if ( bLock )
		m_dwPkLockTime = ::TimeGet () + 3000 ;
	m_ChkPk.GetCheckValue () ;
	if ( m_ChkPk.GetCheckValue () < 4 )
		m_ChkPk.SetCheckValue ( m_ChkPk.GetCheckValue () + 1 ) ;
	else
		m_ChkPk.SetCheckValue ( 0 ) ;
	g_objHero.SetPkMode ( m_ChkPk.GetCheckValue (), true ) ;
}

void CDlgHead::AddSoulEffect(BOOL bSecond)
{
	if ( bSecond )
		m_objEffect.Add ( "hunpo02" ) ;
	else
		m_objEffect.Add ( "hunpo01" ) ;
}

void CDlgHead::OnBtnAutoPet()
{
	CDlgHead::GetParent ()->PostMessage ( WM_MY_MESSAGE, HED_ON_AUTOPET, 1 ) ;
}

void CDlgHead::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgHead::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgHead::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		if ( HeroStatusTipsQuery()->ProcessClick () )
			return true ;
		if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
		{
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			CRect rc ;
			m_ChkPk.GetWindowRect ( rc ) ;
			if ( rc.PtInRect ( pt ) )
				return true ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}
