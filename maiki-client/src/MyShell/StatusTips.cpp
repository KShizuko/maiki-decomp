#include "stdafx.h"
#include "MyShell.h"
#include "MyShellDlg.h"
#include "StatusTips.h"
#include "MyButton.h"
#include "ND_Bitmap.h"
#include "Hero.h"
#include "Item.h"
#include "Shop.h"
#include "GameMsg.h"
#include "Nobility.h"
#include "DefShare.h"
#include "MateInTeam.h"
#include "PotencyShare.h"
#include "SynPrompt.h"
#include "Instruct.h"
#include "FeatureHub.h"
#include "3DRoleDataEx.h"
#include "GameDataSet.h"
#include "CharmRank.h"
#include "MyGameDataImp.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include <algorithm>
#include <new>

extern CMyShellDlg* gpDlgShell ;

const int		STT_ON_AUTOPET		= 0xDF ;
const int		STT_ON_TIP40		= 0xFD ;
const int		STT_ON_TIP80		= 0xFB ;
const OBJID		STT_EXPBALL_TYPE	= 500001 ;
const int		STT_EXPBALL_SLOT	= 11 ;
const int		STT_ON_CHARMRANK	= 0x227 ;
const int		STT_ON_TIP4000000	= 0x219 ;
const int		STT_ON_TIP1000000	= 0x1F4 ;
const int		STT_ON_TIP400000000	= 0x257 ;

DWORD g_dwHistoryPage = 0 ;

static CRoleStatus StatusTipsLow(__int64 i64Low)
{
	CRoleStatus status;
	status.i64Low = i64Low;
	return status;
}

void CStatusTip1::Process()
{
	if ( g_objHero.GetData11D8 () )
		m_dwTime = g_objHero.GetData11E0 () ;
}

void CStatusTip1::UpdateFlash()
{
	DWORD dwEnd = g_objHero.GetData11D8 () ;
	DWORD dwNow = ::TimeGet () ;
	m_bFlash = ( dwEnd - dwNow <= 60000 ) ;
}

void CStatusTip2::Process()
{
	CItem* pItem = g_objHero.m_pEquipment[STT_EXPBALL_SLOT] ;
	if ( pItem != NULL )
		m_fData1C = ( float )( ( double )( int )pItem->GetData318 () * 0.0001f ) ;
}

void CStatusTip2::Show()
{
	CItem* pItem = g_objHero.m_pEquipment[STT_EXPBALL_SLOT] ;
	if ( pItem == NULL || !pItem->IsExpball () )
		return ;
	int nExp = ( int )pItem->GetData318 () ;
	if ( nExp < 0 || nExp > 1000000 )
		nExp = 0 ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "ExpBall", EXIGENCE_IMMEDIATE, 30000 ) ;
	if ( pAni == NULL )
		return ;
	CMySize size = pAni->GetSize ( 1 ) ;
	pAni->ShowEx ( 0, m_rc.left, m_rc.top, NULL, size.iWidth, size.iHeight, 0, 0 ) ;
	CRect rect ;
	rect.left = 0 ;
	rect.top = ( int )( ( double )size.iHeight - ( double )nExp * ( double )size.iHeight * ( double )1e-6f ) ;
	rect.right = size.iWidth ;
	rect.bottom = size.iHeight ;
	pAni->ShowEx ( 1, m_rc.left, m_rc.top + rect.top, &rect, size.iHeight, size.iHeight - rect.top, 150, 0 ) ;
	if ( g_objGameMap.IsRegionFlag2000 () || g_objHero.GetTeamMemberAmount () > 0 || g_objHero.IsDead () )
		pAni->ShowEx ( 2, m_rc.left, m_rc.top, NULL, size.iWidth, size.iHeight, 150, 0 ) ;
}

void CStatusTip4::OnClick()
{
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_AUTOPET, 1 ) ;
}

void CStatusTip8::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x0000000100000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip10::Show()
{
	this->ShowIconFlash () ;
}

void CStatusTip10::Process()
{
	double dValue = ( int )g_objHero.m_dwData52E0 ;
	m_fData1C = ( float )dValue ;
	if ( dValue == 100.0f )
		m_fData1C = 0 ;
}

void CStatusTip10::UpdateFlash()
{
	DWORD dwTime = g_objHero.m_dwData52DC ;
	if ( ::TimeGet () - dwTime < 5000 && m_fData1C == 0.0f )
		m_bFlash = true ;
	else
		m_bFlash = false ;
}

void CStatusTip10::SetData(CStatusTip* pOld)
{
	m_fData1C = pOld->m_fData1C ;
}

void CStatusTip20::SetData(CStatusTip* pOld)
{
	m_fData1C = pOld->m_fData1C ;
}

CStatusTip40::CStatusTip40()
	: m_bStart ( false ), m_dwStartTime ( 0 )
{
}

void CStatusTip40::Show()
{
	if ( !m_bStart )
	{
		m_bStart = true ;
		m_dwStartTime = ::TimeGet () ;
	}
	if ( ::TimeGet () - m_dwStartTime < 10000 )
	{
		this->ShowIcon () ;
		return ;
	}
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip40::BuildTip()
{
	if ( m_info.setNote.size () != 0 )
		SplitText ( m_info.setNote[0], m_setTip ) ;
}

void CStatusTip40::OnClick()
{
	if ( g_objHero.IsDead () )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141907 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP40, 0 ) ;
}

void CStatusTip80::Show()
{
	this->ShowIconFlash () ;
}

void CStatusTip80::Process()
{
	g_objHero.GetData5FF8And6000 ( m_dwData0A4, m_dwData0A0, m_dwData1116A4, m_dwData1116A0 ) ;
}

void CStatusTip80::BuildTip()
{
	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank == NULL )
		return ;
	int nRank[4] = { 0, 0, 0, 0 } ;
	pRank->GetRank ( &nRank[1], &nRank[0], &nRank[3], &nRank[2] ) ;
	DWORD dwData[4] = { m_dwData0A0, m_dwData0A4, m_dwData1116A0, m_dwData1116A4 } ;
	for ( int i = 0; i < 4; i++ )
	{
		char szTip[255] = "" ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 141913 + i ), dwData[i] ) ;
		const char* pszRank ;
		if ( nRank[i] > 0 )
		{
			char szRank[255] = "" ;
			sprintf ( szRank, GameDataSetQuery()->GetStr ( 141918 ), nRank[i] ) ;
			pszRank = szRank ;
			strcat ( szTip, pszRank ) ;
		}
		else
		{
			pszRank = GameDataSetQuery()->GetStr ( 141917 ) ;
			strcat ( szTip, pszRank ) ;
		}
		m_setTip.push_back ( std::string ( szTip ) ) ;
	}

	if ( ( int )m_dwData0A0 > 0 )
		m_setTip.push_back ( std::string ( GameDataSetQuery()->GetStr ( 141904 ) ) ) ;
	else if ( ( int )m_dwData0A4 > 0 || ( int )m_dwData1116A0 > 0 || ( int )m_dwData1116A4 > 0 )
	{
		if ( ( int )m_dwData0A0 > 0 || m_dwData1116A0 != 0 )
			m_setTip.push_back ( std::string ( GameDataSetQuery()->GetStr ( 141904 ) ) ) ;
		else
		{
			std::string strTip ( GameDataSetQuery()->GetStr ( 141906 ) ) ;
			SplitText ( strTip, m_setTip ) ;
		}
	}
	else
		m_setTip.push_back ( std::string ( GameDataSetQuery()->GetStr ( 141903 ) ) ) ;
}

void CStatusTip80::OnClick()
{
	CCharmRank* pRank = g_objHero.GetCharmRank () ;
	if ( pRank == NULL )
		return ;
	int nRedHistory = 0, nRedToday = 0, nWhiteHistory = 0, nWhiteToday = 0 ;
	pRank->GetRank ( &nRedHistory, &nRedToday, &nWhiteHistory, &nWhiteToday ) ;
	bool bRed = ( nRedHistory > 0 && nRedHistory <= 100 ) ;
	bool bWhite = ( nWhiteHistory > 0 && nWhiteHistory <= 100 ) ;
	if ( bRed && ( !bWhite || nWhiteHistory >= nRedHistory ) )
	{
		g_dwHistoryPage = nRedHistory / 10 + ( nRedHistory % 10 != 0 ? 1 : 0 ) ;
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_CHARMRANK, 1000 ) ;
		return ;
	}
	if ( bWhite )
	{
		g_dwHistoryPage = nWhiteHistory / 10 + ( nWhiteHistory % 10 != 0 ? 1 : 0 ) ;
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_CHARMRANK, 2000 ) ;
		return ;
	}
	if ( ( ( int )m_dwData0A0 > 0 || ( int )m_dwData0A4 > 0 || ( int )m_dwData1116A0 > 0 || ( int )m_dwData1116A4 > 0 ) && m_dwData0A8 < ::TimeGet () )
	{
		m_dwData0A8 = ::TimeGet () + 5000 ;
		::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP80, 0 ) ;
	}
}

void CStatusTip80::UpdateFlash()
{
	m_bFlash = g_objHero.m_dwData5338 ;
}

void CStatusTip200::Process()
{
	DWORD dwNow = ::TimeGet () ;
	if ( g_objHero.GetData54A0Total () > dwNow )
		m_dwTime = g_objHero.GetData54A0Total () - dwNow ;
	else
		m_dwTime = 0 ;
}

void CStatusTip200::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType ( g_objHero.m_dwData549C ) ;
	if ( pInfo != NULL )
	{
		char szTip[255] = "" ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 142203 ), pInfo->szMonster ) ;
		m_setTip.push_back ( std::string ( szTip ) ) ;
	}
}

void CStatusTip400::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x1000000000000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip800::Show()
{
	if ( m_dwData0A0 != 0 && g_objHero.GetData126C () )
	{
		DWORD dwTime = g_objHero.GetData1270 () ;
		if ( ::TimeGet () - dwTime >= 5000 && ::TimeGet () - m_dwData0A0 < 180000 )
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "GuardBabyDisable", EXIGENCE_IMMEDIATE, 30000 ) ;
			if ( pAni != NULL )
				pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
			return ;
		}
	}
	m_dwData0A0 = 0 ;
	this->ShowIconFlash () ;
}

void CStatusTip800::BuildTip()
{
	if ( m_dwData0A0 != 0 && g_objHero.GetData126C () )
	{
		char szTip[256] = "" ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 129031 ), g_objHero.GetData126C () / 100, g_objHero.GetData126C () % 100 ) ;
		std::string strTip ( szTip ) ;
		SplitText ( strTip, m_setTip ) ;
	}
	else
	{
		std::string strTip ( GameDataSetQuery()->GetStr ( 129030 ) ) ;
		SplitText ( strTip, m_setTip ) ;
	}
}

void CStatusTip800::UpdateFlash()
{
	if ( g_objHero.GetData1270 () )
	{
		DWORD dwTime = g_objHero.GetData1270 () ;
		if ( ::TimeGet () - dwTime <= 5000 )
		{
			m_bFlash = true ;
			if ( m_dwData0A0 == 0 )
				m_dwData0A0 = ::TimeGet () ;
			return ;
		}
	}
	m_bFlash = false ;
	g_objHero.SetData1270 ( 0 ) ;
}

void CStatusTip8000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x4000000000000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip1000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x40000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip2000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x10000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip4000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x20000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip8000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x0100000000000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip10000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( StatusTipsLow ( 8 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip10000000000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	char szTip[256] = "" ;
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( StatusTipsLow ( 8 ) ) ;
	if ( pData != NULL )
	{
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161590 ), pData->dwData4 ) ;
		m_setTip.push_back ( std::string ( szTip ) ) ;
	}
}

void CStatusTip20000000000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	char szTip[256] = "" ;
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( StatusTipsLow ( 0x10 ) ) ;
	if ( pData != NULL )
	{
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161493 ), pData->dwData4 ) ;
		m_setTip.push_back ( std::string ( szTip ) ) ;
	}
}

void CStatusTip20000000000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( StatusTipsLow ( 0x10 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip10000000::Process()
{
	NobilityBattleInfo* pBattle = g_objHero.QueryNobility ()->GetBattleInfo () ;
	if ( pBattle != NULL )
	{
		float fData = *( float* )&pBattle->dwData68 ;
		if ( !( 1e-6f > ( float )fabs ( fData ) ) )
			*( DWORD* )&m_fData1C = pBattle->dwData68 ;
	}
}

void CStatusTip400000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x0080000000000000 ) ) ;
	if ( pData != NULL )
	{
		DWORD dwNow = ::TimeGet () ;
		if ( pData->dwData0 > dwNow )
			m_dwTime = pData->dwData0 - dwNow ;
		else
			m_dwTime = 0 ;
	}
}

void CStatusTip4000000::OnClick()
{
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP4000000, 0 ) ;
}

void CStatusTip1000::Process()
{
	m_fData1C = ( float )( DWORD )g_objHero.QueryDefShare ()->GetDefShare () ;
}

void CStatusTip1000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 142423 ), ( int )m_fData1C ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	m_strData098 = g_objHero.QueryDefShare ()->GetDefMemberName () ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 142424 ), m_strData098.c_str () ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip2000::Process()
{
	m_fData1C = ( float )( DWORD )g_objHero.QueryDefShare ()->GetMDefShare () ;
}

void CStatusTip2000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 142425 ), ( int )m_fData1C ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	m_strData098 = g_objHero.QueryDefShare ()->GetMDefMemberName () ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 142426 ), m_strData098.c_str () ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip10000::Process()
{
	if ( g_objHero.QueryPotencyShare ()->IsSharing () )
		m_fData1C = ( float )( DWORD )g_objHero.QueryPotencyShare ()->GetPotency () ;
}

void CStatusTip10000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 160155 ), ( int )m_fData1C ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	char szName[255] = "" ;
	if ( g_objHero.QueryPotencyShare ()->IsSharing () )
		strcpy ( szName, g_objHero.QueryPotencyShare ()->GetMemberName () ) ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 160149 ), szName ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip20000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	if ( m_info.setNote.size () >= 2 )
	{
		if ( !g_objGameMap.IsMapTypeFlag10000000 () )
			SplitText ( m_info.setNote[0], m_setTip ) ;
		else
			SplitText ( m_info.setNote[1], m_setTip ) ;
	}
}

void CStatusTip1000000::Process()
{
	NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
	if ( pInfo == NULL )
		return ;
	if ( m_usData0A0 == pInfo->nTitle )
		return ;
	if ( pInfo->nTitle > 0 )
	{
		const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail ( pInfo->nTitle ) ;
		if ( pTitle != NULL )
		{
			m_info.strTitle.assign ( pTitle->strText2[0], 0, std::string::npos ) ;
			if ( g_objHero.m_objEffect.TestEffect ( pTitle->strText[3].c_str () ) )
				g_objHero.m_objEffect.DeleteByName ( pTitle->strText[3].c_str () ) ;
			g_objHero.m_objEffect.Add ( pTitle->strText[3].c_str (), false, 0, 0, false ) ;
			if ( g_objHero.m_objEffect.TestEffect ( pTitle->strText[4].c_str () ) )
				g_objHero.m_objEffect.DeleteByName ( pTitle->strText[4].c_str () ) ;
			g_objHero.m_objEffect.Add ( pTitle->strText[4].c_str (), false, 0, 0, false ) ;
		}
	}
	else
		m_info.strTitle = "KnightIcon_pm" ;
	m_usData0A0 = ( WORD )pInfo->nTitle ;
}

void CStatusTip1000000::BuildTip()
{
	INobility* pNobility = g_objHero.QueryNobility () ;
	if ( pNobility == NULL )
		return ;
	NobilityInfo* pInfo = pNobility->GetInfo () ;
	char szTip[255] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 127205 ), pInfo->i64Donation ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	if ( pInfo->nRank <= 0 )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 127206 ) ) ;
	else if ( pInfo->nRank > 50 )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 127215 ) ) ;
	else
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 127207 ), pInfo->nRank ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail ( pInfo->nTitle ) ;
	if ( pTitle != NULL )
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 127208 ), pTitle->strText[0].c_str () ) ;
	else
	{
		const char* pszNone = GameDataSetQuery()->GetStr ( 10550 ) ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 127208 ), pszNone ) ;
	}
	m_setTip.push_back ( std::string ( szTip ) ) ;
	if ( m_info.setNote.size () != 0 )
		SplitText ( m_info.setNote[0], m_setTip ) ;
}

void CStatusTip1000000::Show()
{
	if ( !m_ucData098 )
	{
		m_ucData098 = 1 ;
		m_dwData09C = ::TimeGet () ;
		NobilityInfo* pInfo = g_objHero.QueryNobility ()->GetInfo () ;
		if ( pInfo != NULL )
		{
			if ( pInfo->nTitle > 0 )
			{
				const ChawDetailInfo* pTitle = RoleDataQueryEx()->GetChawDetail ( pInfo->nTitle ) ;
				if ( pTitle != NULL )
					m_info.strTitle.assign ( pTitle->strText2[0], 0, std::string::npos ) ;
			}
			else
				m_info.strTitle = "KnightIcon_pm" ;
		}
	}
	if ( ::TimeGet () - m_dwData09C < 10000 )
	{
		this->ShowIcon () ;
		if ( g_objHero.GetLev () >= 70 )
			::ShowTipText ( GameDataSetQuery()->GetStr ( 161005 ), m_rc.left + 10, m_rc.bottom + 25, 14, 0xFFFFFF, 0 ) ;
		return ;
	}
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 2 ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip1000000::OnClick()
{
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP1000000, 0 ) ;
}

void CStatusTip80000::Process()
{
	CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x2000000000000000 ) ) ;
	if ( pData != NULL )
		m_dwTime = pData->dwData0 - ::TimeGet () ;
}

void CStatusTip800000::Process()
{
	if ( ( int )g_objHero.m_Info.dwData84 >= 25 )
		m_fData1C = 60.0f ;
	else
		m_fData1C = 30.0f ;
}

void CStatusTip2000000::BuildTip()
{
	CAntiAddiction* pAnti = g_objHero.QueryAntiAddiction () ;
	DWORD dwOnline = pAnti->GetOnlineTime () ;
	DWORD dwOffline = pAnti->GetOfflineTime () ;
	char szTip[256] ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 143481 ), dwOnline / 3600, dwOnline % 3600 / 60, dwOnline % 3600 % 60,
		dwOffline / 3600, dwOffline % 3600 / 60, dwOffline % 3600 % 60 ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
	int idStr = 143478 ;
	switch ( pAnti->GetState () )
	{
	case 1:
		idStr = 143479 ;
		break ;
	case 2:
		idStr = 143480 ;
		break ;
	}
	m_setTip.push_back ( std::string ( GameDataSetQuery()->GetStr ( idStr ) ) ) ;
}

void CStatusTip2000000::OnClick()
{
	if ( !g_objHero.QueryAntiAddiction ()->IsEnable () )
		return ;
	if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
		::PostCmd ( CMD_NORMAL + 859, 160899 ) ;
	else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
		::PostCmd ( CMD_NORMAL + 859, 160900 ) ;
	else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
		::PostCmd ( CMD_NORMAL + 859, 160905 ) ;
}

void CStatusTip2000000::Show()
{
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni == NULL )
		return ;
	CAntiAddiction* pAnti = g_objHero.QueryAntiAddiction () ;
	int nFrame = 0 ;
	pAnti->Process () ;
	switch ( pAnti->GetState () )
	{
	case 1:
		nFrame = 1 ;
		break ;
	case 2:
		nFrame = 2 ;
		break ;
	}
	int nAmount = pAni->GetFrameAmount () ;
	pAni->Show ( nFrame % nAmount, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip20000000::Show()
{
	switch ( m_dwData09C )
	{
	case 0:
		{
			IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
			if ( pAni != NULL )
				pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
		}
		return ;
	case 1:
	case 2:
		if ( ::TimeGet () - m_dwData0A0 <= 20000 )
		{
			this->ShowIcon () ;
			return ;
		}
		break ;
	case 3:
	case 4:
		if ( ::TimeGet () - m_dwData0A0 <= 60000 )
		{
			this->ShowIcon () ;
			return ;
		}
		break ;
	default:
		return ;
	}
	m_dwData09C = 0 ;
	m_ucData098 = 0 ;
}

void CStatusTip20000000::Process()
{
	if ( g_objHero.QueryInstruct ()->GetData1C () == 3 )
		g_objHero.QueryInstruct ()->SendMsgName95 () ;
	int nData = ( int )g_objHero.QueryInstruct ()->GetData10 () ;
	char szMsg[256] = "" ;
	m_fData1C = ( float )( ( double )nData * 0.01f ) ;
	if ( !m_ucData099 )
	{
		m_ucData099 = 1 ;
		g_objHero.QueryInstruct ()->SetData1C ( 0 ) ;
		g_objHero.QueryInstruct ()->SendMsgName95 () ;
		if ( ( int )m_fData1C >= 1 )
		{
			m_dwData09C = 1 ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160909 ), ( int )m_fData1C ) ;
			m_ucData098 = 1 ;
			m_dwData0A0 = ::TimeGet () ;
		}
	}
	else if ( g_objHero.QueryInstruct ()->GetData1C () == 4 )
	{
		if ( m_dwData09C == 3 )
		{
			g_objHero.QueryInstruct ()->SetData1C ( 0 ) ;
			return ;
		}
		m_dwData09C = 4 ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160912 ), ( int )m_fData1C ) ;
		g_objHero.QueryInstruct ()->SetData1C ( 0 ) ;
		m_ucData098 = 1 ;
		m_dwData0A0 = ::TimeGet () ;
	}
	else if ( g_objHero.QueryInstruct ()->GetData1C () == 2 && ( int )m_fData1C >= 1 )
	{
		m_dwData09C = 2 ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160913 ), ( int )m_fData1C ) ;
		g_objHero.QueryInstruct ()->SetData1C ( 0 ) ;
		m_ucData098 = 1 ;
		m_dwData0A0 = ::TimeGet () ;
	}
	else if ( g_objHero.QueryInstruct ()->GetData1C () == 3 )
	{
		m_dwData09C = 3 ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160912 ), ( int )m_fData1C ) ;
		g_objHero.QueryInstruct ()->SetData1C ( 0 ) ;
		m_ucData098 = 1 ;
		m_dwData0A0 = ::TimeGet () ;
	}
	else if ( g_objHero.QueryInstruct ()->GetData1C () == 0 )
	{
		if ( m_dwData09C != 0 && !m_ucData098 )
			m_dwData09C = 0 ;
	}
	if ( strlen ( szMsg ) != 0 )
		g_objGameMsg.AddMsg ( szMsg, 2005, 0xFF0000, 0, 0, 0 ) ;
}

void CStatusTip20000000::BuildTip()
{
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 160914 ), ( double )m_fData1C ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip20000000::OnClick()
{
	int nData = ( int )m_fData1C ;
	if ( g_objHero.IsDead () || g_objHero.IsGhost () )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160932 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( nData < 1 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160933 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( g_objHero.GetLev () < 100 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160934 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161056 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else
		::PostCmd ( CMD_NORMAL + 865, 0 ) ;
}

void CStatusTip40000000::Process()
{
	if ( !m_ucData098 && g_objHero.GetSyndicateRank () == 1000 && g_objHero.QueryInstruct ()->GetLegionTimes () >= 1 )
	{
		char szMsg[256] = "" ;
		m_ucData098 = 1 ;
		CInstruct* pInstruct = g_objHero.QueryInstruct () ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160916 ), pInstruct->GetLegionTimes () ) ;
		g_objGameMsg.AddMsg ( szMsg, 2005, 0xFF0000, 0, 0, 0 ) ;
	}
	m_fData1C = ( float )g_objHero.QueryInstruct ()->GetLegionTimes () ;
}

void CStatusTip40000000::BuildTip()
{
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 160915 ), ( int )m_fData1C ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip40000000::Show()
{
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip4000000::Show()
{
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip40000000::OnClick()
{
	int nData = ( int )m_fData1C ;
	if ( g_objHero.IsDead () || g_objHero.IsGhost () )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160932 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( nData < 1 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160933 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( g_objHero.GetLev () < 100 )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160934 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else if ( g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161056 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	else
		::PostCmd ( CMD_NORMAL + 866, 0 ) ;
}

void CStatusTip80000000::OnClick()
{
	::PostCmd ( CMD_NORMAL + 887, 0 ) ;
}

void CStatusTip80000000::BuildTip()
{
	DWORD dwData[2] = { 0, 0 } ;
	float fRate = 0 ;
	int nData54 = 0 ;
	g_objHero.QueryInstruct ()->GetData4CInfo ( dwData, &nData54, &fRate ) ;
	char szTip[256] = "" ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 145970 ), nData54, dwData[0], dwData[1], ( double )fRate ) ;
	std::string strTip ( szTip ) ;
	SplitText ( strTip, m_setTip ) ;
}

void CStatusTip400000000::Show()
{
	int nFrame = 0 ;
	WORD wLevel = ( WORD )FeatureHubQuery()->GetLevel35 () ;
	FEATUREHUB_DATA4C infoHub ;
	FeatureHubQuery()->GetData4C ( &infoHub ) ;
	if ( infoHub.nData4C <= 50 )
	{
		nFrame = ( infoHub.nData4C > 10 ) ? 1 : 0 ;
		if ( !( wLevel > 0 && g_objGameMap.IsNotMapTypeFlag40000000 () && !g_objHero.IsDead () && g_objHero.m_nMirrorLook == 0 ) )
			nFrame = 2 ;
	}
	else if ( ( int )g_objHero.GetNobilityRank () > 0 && ( int )g_objHero.GetNobilityRank () <= 3 )
	{
		if ( wLevel > 0 && g_objGameMap.IsNotMapTypeFlag40000000 () && !g_objHero.IsDead () && g_objHero.m_nMirrorLook == 0 )
			nFrame = 3 ;
		else
			nFrame = 4 ;
	}
	IAni* pAni = RoleDataQuery()->GetStatusIcon ( m_info.strTitle.c_str (), 0 ) ;
	if ( pAni != NULL )
		pAni->Show ( nFrame, m_rc.left, m_rc.top, 0, 0 ) ;
}

void CStatusTip800000000::BuildTip()
{
	m_setTip.push_back ( std::string ( GameDataSetQuery()->GetStr ( 161098 ) ) ) ;
	char szTip[256] = "" ;
	int nData = 0 ;
	if ( FeatureHubQuery()->GetDataA0 () >= 0 )
		nData = FeatureHubQuery()->GetDataA0 () ;
	sprintf ( szTip, GameDataSetQuery()->GetStr ( 161099 ), nData ) ;
	m_setTip.push_back ( std::string ( szTip ) ) ;
	strncpy ( szTip, GameDataSetQuery()->GetStr ( 161100 ), 255 ) ;
	szTip[255] = 0 ;
	{
		std::string strTip ( szTip ) ;
		SplitText ( strTip, m_setTip ) ;
	}
	strncpy ( szTip, GameDataSetQuery()->GetStr ( 161102 ), 255 ) ;
	szTip[255] = 0 ;
	{
		std::string strTip ( szTip ) ;
		SplitText ( strTip, m_setTip ) ;
	}
	int nAmount = MyGameDataImpQuery()->GetTutorTypeAmount () ;
	int nHalf = nAmount / 2 ;
	int i ;
	for ( i = 0; i < nHalf; i++ )
	{
		int nShare1 = 0, nShare2 = 0 ;
		TUTORTYPE_INFO* pType = MyGameDataImpQuery()->GetTutorType ( i + 1 ) ;
		if ( pType != NULL )
			nShare1 = pType->ucBattleShare ;
		pType = MyGameDataImpQuery()->GetTutorType ( i + 6 ) ;
		if ( pType != NULL )
			nShare2 = pType->ucBattleShare ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 161103 ), i + 1, nShare1, i + 1 + 5, nShare2 ) ;
		m_setTip.push_back ( std::string ( szTip ) ) ;
	}
	if ( nAmount % 2 != 0 )
	{
		TUTORTYPE_INFO* pType = MyGameDataImpQuery()->GetTutorType ( nHalf + 1 ) ;
		if ( pType != NULL )
		{
			sprintf ( szTip, GameDataSetQuery()->GetStr ( 161104 ), nHalf + 1, pType->ucBattleShare ) ;
			m_setTip.push_back ( std::string ( szTip ) ) ;
		}
	}
}

void CStatusTip400000000::OnClick()
{
	if ( !g_objGameMap.IsNotMapTypeFlag40000000 () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145952 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	if ( g_objHero.IsDead () || g_objHero.m_nMirrorLook != 0 )
		return ;
	FeatureHubQuery()->SendDataArrayDE () ;
	if ( ( WORD )FeatureHubQuery()->GetLevel35 () > 0 )
	{
		if ( FeatureHubQuery()->TestData25 () )
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP400000000, 0 ) ;
		else
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, STT_ON_TIP400000000, 5 ) ;
	}
}

void CStatusTip400000000::Process()
{
	m_fData1C = ( float )( WORD )FeatureHubQuery()->GetLevel35 () ;
}

void CStatusTip400000000::BuildTip()
{
	m_setTip.push_back ( m_info.strName ) ;
	this->AddTimeTip () ;
	if ( g_objHero.IsDead () )
	{
		std::string strTip ( GameDataSetQuery()->GetStr ( 145956 ) ) ;
		SplitText ( strTip, m_setTip ) ;
		return ;
	}
	if ( g_objHero.m_nMirrorLook != 0 )
	{
		std::string strTip ( GameDataSetQuery()->GetStr ( 145957 ) ) ;
		SplitText ( strTip, m_setTip ) ;
		return ;
	}
	FEATUREHUB_DATA4C infoHub ;
	FeatureHubQuery()->GetData4C ( &infoHub ) ;
	if ( infoHub.nData4C <= 10 )
		SplitText ( m_info.setNote.data ()[0], m_setTip ) ;
	else if ( infoHub.nData4C <= 50 )
		SplitText ( m_info.setNote.data ()[1], m_setTip ) ;
	else if ( ( int )g_objHero.GetNobilityRank () > 0 && ( int )g_objHero.GetNobilityRank () <= 3 )
		SplitText ( m_info.setNote.data ()[2], m_setTip ) ;
}

static CHeroStatusTips* s_pHeroStatusTips = NULL;

CHeroStatusTips* HeroStatusTipsQuery()
{
	if ( s_pHeroStatusTips == NULL )
		s_pHeroStatusTips = new ( std::nothrow ) CHeroStatusTips ( 1, "PublicSelectD" ) ;
	return s_pHeroStatusTips ;
}

void HeroStatusTipsDestroy()
{
	if ( s_pHeroStatusTips != NULL )
		delete s_pHeroStatusTips ;
	s_pHeroStatusTips = NULL ;
}

CHeroStatusTips::CHeroStatusTips(int nType, const char* pszName)
	: CStatusTips ( nType, pszName )
{
}

CHeroStatusTips::~CHeroStatusTips()
{
}

BOOL CHeroStatusTips::ReplaceTip(__int64 i64Flag, CStatusTip* pTip)
{
	for ( std::vector<CStatusTip*>::iterator it = m_setTip.begin (); it != m_setTip.end (); it++ )
	{
		CStatusTip* pOld = *it ;
		if ( pOld->m_info.i64Flag == i64Flag )
		{
			pTip->m_rc = pOld->m_rc ;
			pTip->m_info.nPriorityLevel = pOld->m_info.nPriorityLevel ;
			pTip->SetData ( pOld ) ;
			delete pOld ;
			*it = pTip ;
			return true ;
		}
	}
	return false ;
}

BOOL CHeroStatusTips::ChangeStatus(__int64 i64Old, __int64 i64New, const CHero::HeroMapValue& value)
{
	StatusTipsInfo* pInfo = RoleDataQuery()->GetStatusTipsByFlag ( i64New ) ;
	if ( pInfo == NULL )
		return false ;
	CStatusTip* pTip = this->CreateTip ( pInfo, &value ) ;
	g_objHero.SetMap1248 ( i64New, value ) ;
	g_objHero.EraseMap1248 ( i64Old ) ;
	return this->ReplaceTip ( i64Old, pTip ) ;
}

void CHeroStatusTips::CheckHeroStatus()
{
	CHero::HeroMapValue objData ;
	CHero::HeroMapValue objData2 ;

	if ( g_objHero.GetData11D8 () )
	{
		if ( !g_objHero.FindMap1248 ( 1 ) )
		{
			objData.dwData0 = g_objHero.GetData11E0 () ;
			g_objHero.SetMap1248 ( 1, objData ) ;
			g_objHero.m_dwData52DC = ::TimeGet () ;
		}
		else if ( g_objGameMap.IsRegionFlag2000 () )
		{
			if ( g_objHero.FindMap1248 ( 0x10 ) )
			{
				objData.dwData0 = 0 ;
				this->ChangeStatus ( 0x10, 0x20, objData ) ;
			}
			else if ( !g_objHero.FindMap1248 ( 0x20 ) )
			{
				objData.dwData0 = 0 ;
				g_objHero.SetMap1248 ( 0x20, objData ) ;
			}
		}
		else
		{
			if ( g_objHero.FindMap1248 ( 0x20 ) )
			{
				objData.dwData0 = 0 ;
				this->ChangeStatus ( 0x20, 0x10, objData ) ;
			}
			else if ( !g_objHero.FindMap1248 ( 0x10 ) )
			{
				objData.dwData0 = 0 ;
				g_objHero.SetMap1248 ( 0x10, objData ) ;
			}
		}
	}
	else
	{
		if ( g_objHero.FindMap1248 ( 1 ) )
			g_objHero.EraseMap1248 ( 1 ) ;
		if ( g_objHero.FindMap1248 ( 0x10 ) )
			g_objHero.EraseMap1248 ( 0x10 ) ;
		if ( g_objHero.FindMap1248 ( 0x20 ) )
			g_objHero.EraseMap1248 ( 0x20 ) ;
	}

	if ( g_objHero.QueryNobility ()->TestHeroStatus62 () )
	{
		if ( !g_objHero.FindMap1248 ( 0x8000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x8000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x8000000 ) )
		g_objHero.EraseMap1248 ( 0x8000000 ) ;

	if ( g_objHero.QueryNobility ()->TestHeroStatus63 () )
	{
		if ( !g_objHero.FindMap1248 ( 0x10000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x10000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x10000000 ) )
		g_objHero.EraseMap1248 ( 0x10000000 ) ;

	CItem* pBall = g_objHero.m_pEquipment[STT_EXPBALL_SLOT] ;
	if ( pBall != NULL && pBall->IsExpball () )
	{
		if ( !g_objHero.FindMap1248 ( 2 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 2, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 2 ) )
		g_objHero.EraseMap1248 ( 2 ) ;

	if ( g_objHero.GetData126C () )
	{
		if ( !g_objHero.FindMap1248 ( 0x800 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x800, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x800 ) )
	{
		DWORD dwTime = g_objHero.GetData1270 () ;
		if ( ::TimeGet () - dwTime > 5000 )
			g_objHero.EraseMap1248 ( 0x800 ) ;
	}

	if ( g_objHero.m_bData528C )
	{
		if ( !g_objHero.FindMap1248 ( 4 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 4, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 4 ) )
		g_objHero.EraseMap1248 ( 4 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x0000000100000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 8 ) )
		{
			CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x0000000100000000 ) ) ;
			if ( pData != NULL )
				objData.dwData0 = ::TimeGet () - pData->dwData0 ;
			g_objHero.SetMap1248 ( 8, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 8 ) )
		g_objHero.EraseMap1248 ( 8 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x0080000000000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x400000 ) )
		{
			CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x0080000000000000 ) ) ;
			if ( pData != NULL )
				objData.dwData0 = ::TimeGet () - pData->dwData0 ;
			g_objHero.SetMap1248 ( 0x400000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x400000 ) )
		g_objHero.EraseMap1248 ( 0x400000 ) ;

	if ( g_objHero.GetSex () == 1 )
	{
		if ( g_objHero.m_dwData5330 )
		{
			if ( !g_objHero.FindMap1248 ( 0x40 ) && g_objHero.GetLev () >= 50 )
				g_objHero.SetMap1248 ( 0x40, objData ) ;
		}
		else if ( g_objHero.FindMap1248 ( 0x40 ) )
			g_objHero.EraseMap1248 ( 0x40 ) ;
	}
	else if ( g_objHero.GetSex () == 2 )
	{
		if ( !g_objHero.FindMap1248 ( 0x80 ) )
			g_objHero.SetMap1248 ( 0x80, objData ) ;
	}

	if ( !g_objHero.FindMap1248 ( 0x100 ) )
	{
		DWORD dwSort = g_objHero.GetProfessionSort () ;
		if ( dwSort == 1 || dwSort == 3 )
			g_objHero.SetMap1248 ( 0x100, objData ) ;
	}

	if ( !g_objHero.FindMap1248 ( 0x1000000 ) )
		g_objHero.SetMap1248 ( 0x1000000, objData ) ;

	if ( g_objHero.m_dwData54A0 != 0 )
	{
		if ( !g_objHero.FindMap1248 ( 0x200 ) )
			g_objHero.SetMap1248 ( 0x200, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x200 ) )
		g_objHero.EraseMap1248 ( 0x200 ) ;

	if ( g_objHero.GetData63C4 () )
	{
		if ( !g_objHero.FindMap1248 ( 0x4000000 ) )
			g_objHero.SetMap1248 ( 0x4000000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x4000000 ) )
		g_objHero.EraseMap1248 ( 0x4000000 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x1000000000000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x400 ) )
		{
			CHero::HeroMapValue* pData = g_objHero.FindMap1238 ( CRoleStatus ( 0x1000000000000000 ) ) ;
			if ( pData != NULL )
			{
				objData.dwData0 = pData->dwData0 - ::TimeGet () ;
				g_objHero.SetMap1248 ( 0x400, objData ) ;
			}
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x400 ) )
		g_objHero.EraseMap1248 ( 0x400 ) ;

	CDefShare* pDefShare = g_objHero.QueryDefShare () ;
	if ( pDefShare->GetDefShare () )
	{
		if ( !g_objHero.FindMap1248 ( 0x1000 ) )
			g_objHero.SetMap1248 ( 0x1000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x1000 ) )
		g_objHero.EraseMap1248 ( 0x1000 ) ;
	if ( pDefShare->GetMDefShare () )
	{
		if ( !g_objHero.FindMap1248 ( 0x2000 ) )
			g_objHero.SetMap1248 ( 0x2000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x2000 ) )
		g_objHero.EraseMap1248 ( 0x2000 ) ;

	CMateInTeam* pMate = g_objHero.QueryMateInTeam () ;
	if ( pMate->IsMateInTeam () )
	{
		if ( g_objGameMap.IsMapTypeFlag8000000 () )
		{
			if ( g_objHero.FindMap1248 ( 0x4000 ) )
				this->ChangeStatus ( 0x4000, 0x0000000200000000, objData ) ;
			else if ( g_objHero.FindMap1248 ( 0x8000 ) )
				this->ChangeStatus ( 0x8000, 0x0000000200000000, objData ) ;
			else if ( !g_objHero.FindMap1248 ( 0x0000000200000000 ) )
				g_objHero.SetMap1248 ( 0x0000000200000000, objData2 ) ;
		}
		else if ( pMate->IsMateNear () )
		{
			if ( g_objHero.FindMap1248 ( 0x8000 ) )
				this->ChangeStatus ( 0x8000, 0x4000, objData ) ;
			else if ( g_objHero.FindMap1248 ( 0x0000000200000000 ) )
				this->ChangeStatus ( 0x0000000200000000, 0x4000, objData ) ;
			else if ( !g_objHero.FindMap1248 ( 0x4000 ) )
				g_objHero.SetMap1248 ( 0x4000, objData2 ) ;
		}
		else
		{
			if ( g_objHero.FindMap1248 ( 0x4000 ) )
				this->ChangeStatus ( 0x4000, 0x8000, objData ) ;
			else if ( g_objHero.FindMap1248 ( 0x0000000200000000 ) )
				this->ChangeStatus ( 0x0000000200000000, 0x8000, objData ) ;
			else if ( !g_objHero.FindMap1248 ( 0x8000 ) )
				g_objHero.SetMap1248 ( 0x8000, objData2 ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x4000 ) )
		g_objHero.EraseMap1248 ( 0x4000 ) ;
	else if ( g_objHero.FindMap1248 ( 0x8000 ) )
		g_objHero.EraseMap1248 ( 0x8000 ) ;
	else if ( g_objHero.FindMap1248 ( 0x0000000200000000 ) )
		g_objHero.EraseMap1248 ( 0x0000000200000000 ) ;

	if ( g_objHero.m_objTeam.GetMemberInfoAmount () )
	{
		CPotencyShare* pShare = g_objHero.QueryPotencyShare () ;
		if ( !g_objGameMap.IsMapTypeFlag10000000 () && pShare != NULL && pShare->IsFamilyLinked () )
		{
			if ( pShare->IsSharing () )
			{
				if ( g_objHero.FindMap1248 ( 0x40000 ) )
					this->ChangeStatus ( 0x40000, 0x10000, objData2 ) ;
				else if ( g_objHero.FindMap1248 ( 0x20000 ) )
					this->ChangeStatus ( 0x20000, 0x10000, objData2 ) ;
				else if ( !g_objHero.FindMap1248 ( 0x10000 ) )
					g_objHero.SetMap1248 ( 0x10000, objData2 ) ;
			}
			else
			{
				if ( g_objHero.FindMap1248 ( 0x10000 ) )
					this->ChangeStatus ( 0x10000, 0x40000, objData ) ;
				else if ( g_objHero.FindMap1248 ( 0x20000 ) )
					this->ChangeStatus ( 0x20000, 0x40000, objData ) ;
				else if ( !g_objHero.FindMap1248 ( 0x40000 ) )
					g_objHero.SetMap1248 ( 0x40000, objData ) ;
			}
		}
		else
		{
			if ( g_objHero.FindMap1248 ( 0x10000 ) )
				g_objHero.EraseMap1248 ( 0x10000 ) ;
			if ( g_objHero.FindMap1248 ( 0x40000 ) )
				g_objHero.EraseMap1248 ( 0x40000 ) ;
			if ( !g_objHero.FindMap1248 ( 0x20000 ) )
				g_objHero.SetMap1248 ( 0x20000, objData ) ;
		}
	}
	else
	{
		if ( g_objHero.FindMap1248 ( 0x10000 ) )
			g_objHero.EraseMap1248 ( 0x10000 ) ;
		if ( g_objHero.FindMap1248 ( 0x40000 ) )
			g_objHero.EraseMap1248 ( 0x40000 ) ;
		if ( g_objHero.FindMap1248 ( 0x20000 ) )
			g_objHero.EraseMap1248 ( 0x20000 ) ;
	}

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x2000000000000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x80000 ) )
		{
			if ( g_objHero.FindMap1248 ( 0x200000 ) )
				this->ChangeStatus ( 0x200000, 0x80000, objData ) ;
			else
				g_objHero.SetMap1248 ( 0x80000, objData ) ;
		}
	}
	else if ( g_objHero.HasLevelData14 ( g_objHero.GetLev () ) )
	{
		if ( g_objHero.FindMap1248 ( 0x80000 ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142530 ), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0 ) ;
			this->ChangeStatus ( 0x80000, 0x200000, objData ) ;
		}
		else
			g_objHero.SetMap1248 ( 0x200000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x80000 ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142530 ), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0 ) ;
		g_objHero.EraseMap1248 ( 0x80000 ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x200000 ) )
		g_objHero.EraseMap1248 ( 0x200000 ) ;

	if ( g_objHero.m_Info.idMountType != 0 )
	{
		if ( !g_objHero.FindMap1248 ( 0x800000 ) )
		{
			objData.dwData0 = ( int )g_objHero.m_Info.dwData84 < 25 ? 30000 : 60000 ;
			g_objHero.SetMap1248 ( 0x800000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x800000 ) )
		g_objHero.EraseMap1248 ( 0x800000 ) ;

	if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
	{
		if ( !g_objHero.FindMap1248 ( 0x2000000 ) )
			g_objHero.SetMap1248 ( 0x2000000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x2000000 ) )
		g_objHero.EraseMap1248 ( 0x2000000 ) ;

	int nCompatible = 0 ;
	RoleDataQueryEx()->GetCompatible ( "10004", &nCompatible ) ;
	if ( nCompatible == 1 )
	{
		if ( ( int )g_objHero.QueryInstruct ()->GetData10 () > 0 )
		{
			if ( !g_objHero.FindMap1248 ( 0x20000000 ) )
				g_objHero.SetMap1248 ( 0x20000000, objData ) ;
		}
		else if ( g_objHero.FindMap1248 ( 0x20000000 ) )
			g_objHero.EraseMap1248 ( 0x20000000 ) ;

		if ( g_objHero.GetSyndicateRank () == 1000 && g_objHero.QueryInstruct ()->GetLegionTimes () >= 1 )
		{
			if ( !g_objHero.FindMap1248 ( 0x40000000 ) )
				g_objHero.SetMap1248 ( 0x40000000, objData ) ;
		}
		else if ( g_objHero.FindMap1248 ( 0x40000000 ) )
			g_objHero.EraseMap1248 ( 0x40000000 ) ;

		if ( g_objHero.QueryInstruct ()->GetData4C () > 0 )
		{
			if ( !g_objHero.FindMap1248 ( 0x80000000 ) )
				g_objHero.SetMap1248 ( 0x80000000, objData ) ;
		}
		else if ( g_objHero.FindMap1248 ( 0x80000000 ) )
			g_objHero.EraseMap1248 ( 0x80000000 ) ;
	}

	FEATUREHUB_DATA4C infoHub ;
	FeatureHubQuery()->GetData4C ( &infoHub ) ;
	if ( infoHub.nData4C <= 50 || ( ( int )g_objHero.GetNobilityRank () > 0 && ( int )g_objHero.GetNobilityRank () <= 3 ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000000400000000 ) )
			g_objHero.SetMap1248 ( 0x0000000400000000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x0000000400000000 ) )
		g_objHero.EraseMap1248 ( 0x0000000400000000 ) ;

	if ( FeatureHubQuery()->IsDataA0AbovePotency () )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000000800000000 ) )
			g_objHero.SetMap1248 ( 0x0000000800000000, objData ) ;
	}
	else if ( g_objHero.FindMap1248 ( 0x0000000800000000 ) )
		g_objHero.EraseMap1248 ( 0x0000000800000000 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x40000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000001000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000001000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000001000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000001000000000 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x10000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000002000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000002000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000002000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000002000000000 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x20000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000004000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000004000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000004000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000004000000000 ) ;

	if ( g_objHero.TestStatus ( CRoleStatus ( 0x0100000000000000 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000008000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000008000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000008000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000008000000000 ) ;

	if ( g_objHero.TestStatus ( StatusTipsLow ( 8 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000010000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000010000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000010000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000010000000000 ) ;

	if ( g_objHero.TestStatus ( StatusTipsLow ( 0x10 ) ) )
	{
		if ( !g_objHero.FindMap1248 ( 0x0000020000000000 ) )
		{
			objData.dwData0 = 0 ;
			g_objHero.SetMap1248 ( 0x0000020000000000, objData ) ;
		}
	}
	else if ( g_objHero.FindMap1248 ( 0x0000020000000000 ) )
		g_objHero.EraseMap1248 ( 0x0000020000000000 ) ;
}

void CHeroStatusTips::UpdateTips()
{
	int nAmount = RoleDataQuery()->GetStatusTipsAmount () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		StatusTipsInfo* pInfo = RoleDataQuery()->GetStatusTipsByIndex ( i ) ;
		CHero::HeroMapValue* pData = g_objHero.FindMap1248 ( pInfo->i64Flag ) ;
		if ( this->HasTip ( pInfo->i64Flag ) )
		{
			if ( pData == NULL )
			{
				this->RemoveTip ( pInfo->i64Flag ) ;
				this->SortTips () ;
				this->ArrangeTips () ;
			}
		}
		else if ( pData != NULL )
		{
			this->RemoveTip ( pInfo->i64Flag ) ;
			m_setTip.push_back ( this->CreateTip ( pInfo, pData ) ) ;
			this->SortTips () ;
			this->ArrangeTips () ;
		}
	}
}

CStatusTip* CHeroStatusTips::CreateTip(StatusTipsInfo* pInfo, const CHero::HeroMapValue* pValue)
{
	if ( pInfo == NULL || pValue == NULL )
		return NULL ;
	CStatusTip* pTip ;
	switch ( pInfo->i64Flag )
	{
	case 0x001:			pTip = new ( std::nothrow ) CStatusTip1 ;			break ;
	case 0x002:			pTip = new ( std::nothrow ) CStatusTip2 ;			break ;
	case 0x004:			pTip = new ( std::nothrow ) CStatusTip4 ;			break ;
	case 0x008:			pTip = new ( std::nothrow ) CStatusTip8 ;			break ;
	case 0x010:			pTip = new ( std::nothrow ) CStatusTip10 ;			break ;
	case 0x020:			pTip = new ( std::nothrow ) CStatusTip20 ;			break ;
	case 0x040:			pTip = new ( std::nothrow ) CStatusTip40 ;			break ;
	case 0x080:			pTip = new ( std::nothrow ) CStatusTip80 ;			break ;
	case 0x200:			pTip = new ( std::nothrow ) CStatusTip200 ;			break ;
	case 0x400:			pTip = new ( std::nothrow ) CStatusTip400 ;			break ;
	case 0x800:			pTip = new ( std::nothrow ) CStatusTip800 ;			break ;
	case 0x1000:		pTip = new ( std::nothrow ) CStatusTip1000 ;		break ;
	case 0x2000:		pTip = new ( std::nothrow ) CStatusTip2000 ;		break ;
	case 0x10000:		pTip = new ( std::nothrow ) CStatusTip10000 ;		break ;
	case 0x20000:		pTip = new ( std::nothrow ) CStatusTip20000 ;		break ;
	case 0x80000:		pTip = new ( std::nothrow ) CStatusTip80000 ;		break ;
	case 0x400000:		pTip = new ( std::nothrow ) CStatusTip400000 ;		break ;
	case 0x800000:		pTip = new ( std::nothrow ) CStatusTip800000 ;		break ;
	case 0x1000000:		pTip = new ( std::nothrow ) CStatusTip1000000 ;		break ;
	case 0x2000000:		pTip = new ( std::nothrow ) CStatusTip2000000 ;		break ;
	case 0x4000000:		pTip = new ( std::nothrow ) CStatusTip4000000 ;		break ;
	case 0x8000000:		pTip = new ( std::nothrow ) CStatusTip8000000 ;		break ;
	case 0x10000000:	pTip = new ( std::nothrow ) CStatusTip10000000 ;	break ;
	case 0x20000000:	pTip = new ( std::nothrow ) CStatusTip20000000 ;	break ;
	case 0x40000000:	pTip = new ( std::nothrow ) CStatusTip40000000 ;	break ;
	case 0x80000000:	pTip = new ( std::nothrow ) CStatusTip80000000 ;	break ;
	case 0x0000000400000000:	pTip = new ( std::nothrow ) CStatusTip400000000 ;	break ;
	case 0x0000000800000000:	pTip = new ( std::nothrow ) CStatusTip800000000 ;	break ;
	case 0x0000001000000000:	pTip = new ( std::nothrow ) CStatusTip1000000000 ;	break ;
	case 0x0000002000000000:	pTip = new ( std::nothrow ) CStatusTip2000000000 ;	break ;
	case 0x0000004000000000:	pTip = new ( std::nothrow ) CStatusTip4000000000 ;	break ;
	case 0x0000008000000000:	pTip = new ( std::nothrow ) CStatusTip8000000000 ;	break ;
	case 0x0000010000000000:	pTip = new ( std::nothrow ) CStatusTip10000000000 ;	break ;
	case 0x0000020000000000:	pTip = new ( std::nothrow ) CStatusTip20000000000 ;	break ;
	default:			pTip = new ( std::nothrow ) CStatusTip ;			break ;
	}
	pTip->m_dwTime = pValue->dwData0 ;
	pTip->m_fData1C = ( float )( ( double )( int )pValue->dwData0 * 0.001f ) ;
	pTip->m_info = *pInfo ;
	return pTip ;
}
