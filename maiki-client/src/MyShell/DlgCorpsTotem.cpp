#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsTotem.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "RecordMap.h"
#include "SynTotem.h"
#include "Player.h"
#include "BitIdSet.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "SayHello.h"
#include "GameDataSetProvisional.h"
#include <new>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgCorpsTotem::CDlgCorpsTotem(CWnd* pParent )
	: CMyDialog(CDlgCorpsTotem::IDD, pParent)
{
	m_bHighlight = false ;
	memset ( m_szType, 0, sizeof ( m_szType ) ) ;
	m_nData22E0 = -1 ;
	m_nMode = -1 ;
	m_pLayout = NULL ;
	m_nType = 1 ;
	m_idHighlight = 0 ;
}

CDlgCorpsTotem::~CDlgCorpsTotem()
{
	this->Release () ;
}


void CDlgCorpsTotem::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1584, m_BtnSecret);
	DDX_Control(pDX, 1863, m_StaType);
	DDX_Control(pDX, 1609, m_Slider);
	DDX_Control(pDX, 2532, m_BtnWarrior);
	DDX_Control(pDX, 2539, m_BtnCity);
	DDX_Control(pDX, 2534, m_BtnSpecial);
	DDX_Control(pDX, 1583, m_BtnRight);
	DDX_Control(pDX, 1582, m_BtnLeft);
	DDX_Control(pDX, 2533, m_BtnMage);
	DDX_Control(pDX, 2538, m_BtnQuery);
	DDX_Control(pDX, 2536, m_BtnRegister);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2535, m_BtnRanking);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCorpsTotem, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2535, OnBtnRanking)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2536, OnBtnRegister)
	ON_BN_CLICKED(2538, OnBtnQuery)
	ON_BN_CLICKED(2533, OnBtnMage)
	ON_BN_CLICKED(1582, OnBtnLeft)
	ON_BN_CLICKED(1583, OnBtnRight)
	ON_BN_CLICKED(2534, OnBtnSpecial)
	ON_BN_CLICKED(2539, OnBtnCity)
	ON_BN_CLICKED(2532, OnBtnWarrior)
	ON_BN_CLICKED(1584, OnBtnSecret)
END_MESSAGE_MAP()

void CDlgCorpsTotem::OnBtnClose()
{
	if ( m_nMode == 1 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 469, 0 ) ;
	else
		this->EnableWindow ( false ) ;
}

void CDlgCorpsTotem::OnBtnRanking()
{
	g_objHero.ClearRecord2780 () ;
	if ( m_nMode == 0 )
		g_objHero.SendName106 ( 5, 0 ) ;
	else if ( m_nMode == 1 )
	{
		g_objHero.QuerySynAttr ( g_objHero.m_idData6360 ) ;
		g_objHero.SendName111 ( 5, g_objHero.m_idData6360, 0 ) ;
	}
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 471, 5 ) ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 555, 0 ) ;
}

void CDlgCorpsTotem::OnBtnHelp()
{
}

void CDlgCorpsTotem::OnBtnRegister()
{
	if ( m_nMode == 0 )
		::PostCmd ( CMD_NORMAL + 421, 0 ) ;
}

void CDlgCorpsTotem::OnBtnQuery()
{
	if ( m_nMode == 0 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 544, 0 ) ;
}

void CDlgCorpsTotem::OnBtnLeft()
{
}

void CDlgCorpsTotem::OnBtnRight()
{
}

void CDlgCorpsTotem::OnBtnMage()
{
	strncpy ( m_szType, GameDataSetQuery()->GetStr ( 160067 ), 127 ) ;
	m_nType = 2 ;
	if ( !g_objHero.QuerySynTotem ()->HasEudemon ( 2 ) )
	{
		if ( m_nMode == 0 )
			g_objHero.QuerySynTotem ()->SendAction266F ( 2 ) ;
		else if ( m_nMode == 1 )
			g_objHero.QuerySynTotem ()->SendAction2679 ( 2, g_objHero.m_idData6360 ) ;
		return ;
	}
	this->Refresh () ;
}

void CDlgCorpsTotem::OnBtnSpecial()
{
	strncpy ( m_szType, GameDataSetQuery()->GetStr ( 160666 ), 127 ) ;
	m_nType = 3 ;
	if ( !g_objHero.QuerySynTotem ()->HasEudemon ( 3 ) )
	{
		if ( m_nMode == 0 )
			g_objHero.QuerySynTotem ()->SendAction266F ( 3 ) ;
		else if ( m_nMode == 1 )
			g_objHero.QuerySynTotem ()->SendAction2679 ( 3, g_objHero.m_idData6360 ) ;
		return ;
	}
	this->Refresh () ;
}

void CDlgCorpsTotem::OnBtnCity()
{
	::PostCmd ( CMD_NORMAL + 834, m_nMode ) ;
	this->EnableWindow ( false ) ;
}

void CDlgCorpsTotem::OnBtnWarrior()
{
	strncpy ( m_szType, GameDataSetQuery()->GetStr ( 160068 ), 127 ) ;
	m_nType = 1 ;
	if ( !g_objHero.QuerySynTotem ()->HasEudemon ( 1 ) )
	{
		if ( m_nMode == 0 )
			g_objHero.QuerySynTotem ()->SendAction266F ( 1 ) ;
		else if ( m_nMode == 1 )
			g_objHero.QuerySynTotem ()->SendAction2679 ( 1, g_objHero.m_idData6360 ) ;
		return ;
	}
	this->Refresh () ;
}

BOOL CDlgCorpsTotem::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaType.Init(rect.left, rect.top, 3);
	m_StaType.SetFontType(2);
	m_BtnWarrior.Init(rect.left, rect.top, "EudWarriorEud");
	m_BtnMage.Init(rect.left, rect.top, "EudMagicEud");
	m_BtnSpecial.Init(rect.left, rect.top, "EudSpecialEud");
	m_BtnRanking.Init(rect.left, rect.top, "EudOfferTaxis");
	m_BtnRegister.Init(rect.left, rect.top, "EudRegister");
	m_BtnQuery.Init(rect.left, rect.top, "CheckIninQuire");
	m_BtnCity.Init(rect.left, rect.top, "FactionCity");
	m_BtnClose.Init(rect.left, rect.top, "nsclose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnLeft.Init(rect.left, rect.top, "PublicSelectL");
	m_BtnRight.Init(rect.left, rect.top, "PublicSelectR");

	m_Slider.Init(rect.left, rect.top, "PublicBtnDrag");
	CRect rcSlider;
	::GetWindowRect(m_Slider.m_hWnd, rcSlider);
	m_Slider.SetSliderWidth(rcSlider.right - rcSlider.left - 20);
	m_Slider.SetMaxValue(100);

	m_BtnSecret.Init(rect.left, rect.top, "Encyclopedia-1");

	m_strBg = "EudBookRiseBG";
	return TRUE;
}

void CDlgCorpsTotem::Refresh ()
{
	if ( m_bHighlight )
	{
		m_bHighlight = false ;
		this->RefreshHighlight () ;
		return ;
	}
	this->Layout () ;
	this->BuildPillars () ;
}

void CDlgCorpsTotem::Layout ()
{
	this->Release () ;
	if ( m_pLayout == NULL )
	{
		m_pLayout = new ( std::nothrow ) TOTEM_LAYOUT ;
		if ( m_pLayout == NULL )
			return ;
	}
	m_pLayout->nBgStep = strtol ( GameDataSetQuery()->GetStr ( 160657 ), NULL, 16 ) ;
	m_pLayout->nBgRange = strtol ( GameDataSetQuery()->GetStr ( 160658 ), NULL, 16 ) ;
	m_pLayout->nBgX = 0 ;
	m_pLayout->nStep = strtol ( GameDataSetQuery()->GetStr ( 160659 ), NULL, 16 ) ;
	m_pLayout->nPos = 0 ;
	m_pLayout->nTotalWidth = 0 ;
	m_pLayout->nDragX = 0 ;
	m_pLayout->nHover = -1 ;
	m_pLayout->nTip = -1 ;
	m_pLayout->dwTimeEnd = 0 ;
	m_pLayout->bDrag = false ;
	m_pLayout->nColWidth = 0x78 ;
	m_Slider.SetSliderValue ( 0, TRUE ) ;

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_rcLeft.left = rect.left ;
	m_rcLeft.top = rect.top + 0x26 ;
	m_rcLeft.right = rect.left + 0x14 ;
	m_rcLeft.bottom = rect.bottom - 0x26 ;
	m_rcRight.left = rect.right - 0x14 ;
	m_rcRight.top = rect.top + 0x26 ;
	m_rcRight.right = rect.right ;
	m_rcRight.bottom = rect.bottom - 0x26 ;
	m_pLayout->nViewWidth = rect.right - rect.left ;
	m_pLayout->nViewHeight = rect.bottom - rect.top - 0x26 ;
	m_StaType.SetWindowText ( NULL ) ;
	m_bHighlight = false ;
	m_idHighlight = 0 ;
}

void CDlgCorpsTotem::Open ( int nMode )
{
	if ( g_objHero.QueryStateFlag ()->CheckState () == 0 )
		g_objHero.QueryStateFlag ()->SetState ( 1 ) ;
	g_objHero.QuerySynTotem ()->ClearAllEudemon () ;
	if ( nMode == 0 )
		g_objHero.QuerySynTotem ()->SendAction266F ( 1 ) ;
	else if ( nMode == 1 )
		g_objHero.QuerySynTotem ()->SendAction2679 ( nMode, g_objHero.m_idData6360 ) ;
	strncpy ( m_szType, GameDataSetQuery()->GetStr ( 160068 ), 127 ) ;
	m_nType = 1 ;
	m_nMode = nMode ;
}

BOOL CDlgCorpsTotem::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return true ;
	if ( m_pLayout == NULL )
		return true ;

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	int nWidth = rect.right - rect.left ;
	int nHeight = rect.bottom - rect.top ;
	CRect rcSrc ;
	rcSrc.top = 0 ;
	rcSrc.left = m_pLayout->nBgX ;
	rcSrc.right = ( m_pLayout->nBgX + m_pLayout->nViewWidth > 0x400 ) ? 0x400 : m_pLayout->nViewWidth + m_pLayout->nBgX ;
	rcSrc.bottom = nHeight ;
	pShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y, &rcSrc, rcSrc.right - rcSrc.left, nHeight ) ;
	if ( m_pLayout->nBgX + nWidth > 0x400 )
	{
		CRect rcWrap ;
		rcWrap.left = 0 ;
		rcWrap.top = 0 ;
		rcWrap.right = m_pLayout->nViewWidth - rcSrc.right + rcSrc.left ;
		rcWrap.bottom = rcSrc.top + nHeight ;
		pShowAni->ShowEx ( 0, m_Pnt.x - rcSrc.left + rcSrc.right, m_Pnt.y, &rcWrap, rcWrap.right, nHeight ) ;
	}

	IAni* pUpAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		"Up",
		EXIGENCE_IMMEDIATE );
	if ( pUpAni != NULL )
		pUpAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( m_Pnt.x - 15, m_Pnt.y, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	char szEffect[64] = "" ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		sprintf ( szEffect, "backeffect%02d", i ) ;
		if ( !m_objEffect[i].TestEffect ( szEffect ) )
			m_objEffect[i].Add ( szEffect, 0, 0, 0, 0 ) ;
		m_objEffect[i].Process () ;
		m_objEffect[i].Show ( nBgX, nBgY, NULL ) ;
	}
	this->ShowFrame () ;
	this->ShowEudemon () ;
	this->ShowPillars () ;
	return true ;
}

void CDlgCorpsTotem::BuildPillars ()
{
	UCHAR ucType = 0 ;
	if ( m_nMode == 0 )
	{
		ucType = g_objHero.GetDataEBC () ;
		m_BtnQuery.EnableWindow ( 1 ) ;
		m_BtnRegister.EnableWindow ( 1 ) ;
	}
	else if ( m_nMode == 1 )
	{
		ucType = g_objHero.GetSynInfo6328Data37 () ;
		m_BtnQuery.EnableWindow ( 0 ) ;
		m_BtnRegister.EnableWindow ( 0 ) ;
	}
	char szText[256] = "" ;
	IGameDataSet* pDataSet = GameDataSetQuery () ;
	char* pszRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szText, pDataSet->GetStr ( 160665 ), pszRank ) ;
	m_StaType.SetWindowText ( szText ) ;

	int nAmount = RoleDataQueryEx ()->GetSynTotemPillar ( m_szType ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		TOTEM_COLUMN* pColumn = new ( std::nothrow ) TOTEM_COLUMN ;
		TOTEM_PILLAR* pPillar = new ( std::nothrow ) TOTEM_PILLAR ;
		if ( pColumn == NULL || pPillar == NULL )
			return ;
		m_setPillar.push_back ( pPillar ) ;
		pColumn->rcParticular.left = 0 ;
		pColumn->rcParticular.right = 0 ;
		pColumn->rcParticular.top = 0 ;
		pColumn->rcParticular.bottom = 0 ;
		pColumn->rc14.left = 0 ;
		pColumn->rc14.bottom = 0 ;
		pColumn->rc14.right = 0 ;
		pColumn->rc14.top = 0 ;
		pColumn->rcTurnOn.left = 0 ;
		pColumn->rcTurnOn.right = 0 ;
		pColumn->rcTurnOn.top = 0 ;
		pColumn->rcTurnOn.bottom = 0 ;
		pColumn->rcAddHold.left = 0 ;
		pColumn->rcAddHold.right = 0 ;
		pColumn->rcAddHold.top = 0 ;
		pColumn->rcAddHold.bottom = 0 ;
		pColumn->bFlash = false ;
		int idEntry = RoleDataQueryEx ()->GetSynTotemPillarData2 ( m_szType, i ) ;
		DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( idEntry ) ;
		SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
		if ( pInfo == NULL || m_pLayout == NULL )
			continue ;
		pColumn->idEntry = idEntry ;
		pColumn->nX = m_pLayout->nColWidth * i + 0x32 ;
		pColumn->uc48 = 1 ;
		pColumn->nHeight = 0 ;
		pColumn->nAnim = 1 ;
		pColumn->nWidth = 0x19 ;
		pColumn->ucCreated = pInfo->ucData18 ;
		pColumn->nCount = 0 ;
		if ( pInfo->ucData18 )
		{
			int nCount = pInfo->dwData10 + pInfo->dwData8 ;
			if ( nCount == 0 )
				pColumn->nHeightMax = 0x2D ;
			else
				pColumn->nHeightMax = ( nCount < 8 ? nCount : 8 ) * 50 ;
			pColumn->nCount = nCount ;
			if ( nCount == 8 )
				m_setPillar[i]->objEffect.Add ( "TJ03", 0, 0, 0, 0 ) ;
			else if ( nCount >= 5 )
				m_setPillar[i]->objEffect.Add ( "TJ02", 0, 0, 0, 0 ) ;
			else
				m_setPillar[i]->objEffect.Add ( "TJ01", 0, 0, 0, 0 ) ;
		}
		else
		{
			pColumn->nHeightMax = 0x1E ;
			m_setPillar[i]->objEffect.Add ( "TJ01", 0, 0, 0, 0 ) ;
		}
		RoleDataQueryEx ()->GetSynTotemPillarData3 ( pColumn->idEntry, &pColumn->nData50, &pColumn->nData54, &pColumn->nData58,
			&pColumn->nData5C, &pColumn->nData60, &pColumn->nData64 ) ;
		m_pLayout->setColumn.push_back ( pColumn ) ;
		m_pLayout->nTotalWidth += 0x78 ;
	}
	m_pLayout->nTotalWidth += 0x32 ;
	m_pLayout->dwTimeEnd = ::TimeGet () + 1500 ;
}

#pragma runtime_checks ( "u", off )
void CDlgCorpsTotem::ShowPillars ()
{
	IAni* pPillarAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		"newpillar",
		EXIGENCE_IMMEDIATE );
	if ( pPillarAni == NULL )
		return ;
	if ( m_pLayout == NULL )
		return ;
	POINT ptDlg ;
	::GetCursorPos ( &ptDlg ) ;
	POINT ptShell = ptDlg ;
	::ScreenToClient ( gpDlgShell->GetSafeHwnd (), &ptShell ) ;
	::ScreenToClient ( this->GetSafeHwnd (), &ptDlg ) ;

	int nHover = -1 ;
	int nTipX, nTipY ;
	for ( int j = 0 ; j < (int)m_pLayout->setColumn.size () ; j++ )
	{
		TOTEM_COLUMN* pCol = m_pLayout->setColumn[j] ;
		if ( pCol == NULL )
			continue ;
		if ( pCol->bFlash && pCol->dwFlashEnd < ::TimeGet () )
			pCol->bFlash = false ;
		int nIconPct = 100 ;
		int nShake = 0 ;
		if ( pCol->bFlash )
			nShake = ::RandGet ( 3, 0 ) ;

		int nX0, nY0, nShown ;
		if ( pCol->nX < m_pLayout->nPos )
		{
			CRect rcSrc ;
			rcSrc.left = m_pLayout->nPos - pCol->nX ;
			rcSrc.right = pCol->nWidth ;
			rcSrc.bottom = pCol->nHeight ;
			rcSrc.top = 0 ;
			pPillarAni->ShowEx ( 0, nShake + m_Pnt.x, m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y, &rcSrc,
				pCol->nWidth - m_pLayout->nPos + pCol->nX, pCol->nHeight ) ;
			nX0 = m_Pnt.x ;
			nY0 = m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y ;
			nIconPct = ( pCol->nX - m_pLayout->nPos + pCol->nWidth ) * 100 / 25 ;
			nShown = rcSrc.right - rcSrc.left ;
		}
		else if ( pCol->nWidth + pCol->nX > m_pLayout->nPos + m_pLayout->nViewWidth )
		{
			CRect rcSrc ;
			rcSrc.right = m_pLayout->nPos - pCol->nX + m_pLayout->nViewWidth ;
			rcSrc.left = 0 ;
			rcSrc.top = 0 ;
			rcSrc.bottom = pCol->nHeight ;
			pPillarAni->ShowEx ( 0, pCol->nX - m_pLayout->nPos + nShake + m_Pnt.x, m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y,
				&rcSrc, m_pLayout->nPos - pCol->nX + m_pLayout->nViewWidth, pCol->nHeight ) ;
			nX0 = pCol->nX - m_pLayout->nPos + m_Pnt.x ;
			nY0 = m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y ;
			nShown = pCol->nWidth ;
		}
		else
		{
			CRect rcSrc ;
			rcSrc.left = 0 ;
			rcSrc.top = 0 ;
			rcSrc.right = pCol->nWidth ;
			rcSrc.bottom = pCol->nHeight ;
			pPillarAni->ShowEx ( 0, pCol->nX - m_pLayout->nPos + nShake + m_Pnt.x, m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y,
				&rcSrc, pCol->nWidth, pCol->nHeight ) ;
			nX0 = pCol->nX - m_pLayout->nPos + m_Pnt.x ;
			nY0 = m_pLayout->nViewHeight - pCol->nHeight + m_Pnt.y ;
			nShown = rcSrc.right - rcSrc.left ;
		}
		if ( m_pLayout->nTip != -1 && m_pLayout->nTip == j )
		{
			nTipY = nY0 ;
			nTipX = nX0 ;
		}

		DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( pCol->idEntry ) ;
		SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
		if ( pInfo == NULL )
			continue ;
		int nEffectX = nX0 - 15 ;
		if ( pCol->nX < m_pLayout->nPos )
			nEffectX = pCol->nX - m_pLayout->nPos ;
		int nWorldX, nWorldY, nBgX, nBgY ;
		g_objGameMap.Screen2World ( nEffectX, nY0, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		if ( m_setPillar[j] != NULL )
		{
			if ( (int)( pInfo->dwData8 + pInfo->dwData10 ) >= 8 )
			{
				if ( !m_setPillar[j]->objEffect.TestEffect ( "TJ04" ) )
					m_setPillar[j]->objEffect.Add ( "TJ04", 0, 0, 0, 0 ) ;
			}
			m_setPillar[j]->objEffect.Show ( nBgX, nBgY, NULL ) ;
			g_objGameMap.Screen2World ( nEffectX + 0x14,
				m_pLayout->nViewHeight - pCol->nData64 - pCol->nHeight + m_Pnt.y + 0x2D, nWorldX, nWorldY ) ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			if ( (int)pInfo->dwDataC >= 100 )
			{
				if ( !m_setPillar[j]->objStar.TestEffect ( "hundredstar" ) )
					m_setPillar[j]->objStar.Add ( "hundredstar", 0, 0, 0, 0 ) ;
			}
			m_setPillar[j]->objStar.Show ( nBgX, nBgY, NULL ) ;
			if ( (int)pInfo->dwData10 > 0 )
			{
				int nRise = 0x32 - nY0 ;
				int nLevelY = nY0 ;
				for ( int k = 0 ; k < (int)pInfo->dwData10 ; k++, nLevelY += 0x32 )
				{
					if ( k * 0x14 >= 0x78 )
						break ;
					if ( pCol->nHeight < nRise + nLevelY )
						continue ;
					g_objGameMap.Screen2World ( nEffectX + 0x16, nLevelY, nWorldX, nWorldY ) ;
					g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
					if ( this->IsRecentDate ( pInfo->dwData14 ) )
					{
						if ( !m_setPillar[j]->setLevel[k].TestEffect ( "current1" ) )
							m_setPillar[j]->setLevel[k].Add ( "current1", 0, 0, 0, 0 ) ;
					}
					else
					{
						if ( !m_setPillar[j]->setLevel[k].TestEffect ( "current2" ) )
							m_setPillar[j]->setLevel[k].Add ( "current2", 0, 0, 0, 0 ) ;
					}
					m_setPillar[j]->setLevel[k].Show ( nBgX, nBgY, NULL ) ;
				}
			}
			g_objGameMap.Screen2World ( nX0 - 15, m_pLayout->nViewHeight + m_Pnt.y, nWorldX, nWorldY ) ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			m_setPillar[j]->objBase.Show ( nBgX, nBgY, NULL ) ;
		}

		CRect rcDlg ;
		CMyDialog::GetDlgRect ( rcDlg ) ;
		if ( !pInfo->ucData18 && g_objHero.GetSyndicateRank () >= 900 && g_objHero.m_ucData6364 == 1 )
		{
			if ( pCol->nX < m_pLayout->nPos )
				pCol->rcTurnOn.left = pCol->nX - m_pLayout->nPos + 0x19 ;
			else
				pCol->rcTurnOn.left = nX0 + 0x19 ;
			pCol->rcTurnOn.right = pCol->rcTurnOn.left + 0x2D ;
			pCol->rcTurnOn.top = rcDlg.bottom - rcDlg.top + m_Pnt.y - 0x3F ;
			pCol->rcTurnOn.bottom = pCol->rcTurnOn.top + 0x19 ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
				"TurnOn",
				EXIGENCE_IMMEDIATE );
			if ( pAni != NULL )
			{
				if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && ::PtInRect ( &pCol->rcTurnOn, ptShell ) )
					pAni->Show ( 1, pCol->rcTurnOn.left, pCol->rcTurnOn.top ) ;
				else
					pAni->Show ( 0, pCol->rcTurnOn.left, pCol->rcTurnOn.top ) ;
			}
		}
		else if ( pInfo->ucData18 )
		{
			pCol->rcParticular.right = nX0 ;
			pCol->rcParticular.left = nX0 - 0x2D ;
			pCol->rcParticular.top = rcDlg.bottom - rcDlg.top + m_Pnt.y - 0x3F ;
			pCol->rcParticular.bottom = pCol->rcParticular.top + 0x19 ;
			IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
				"NSParticular",
				EXIGENCE_IMMEDIATE );
			if ( pAni != NULL )
			{
				if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && ::PtInRect ( &pCol->rcParticular, ptShell ) )
					pAni->Show ( 1, pCol->rcParticular.left, pCol->rcParticular.top ) ;
				else
					pAni->Show ( 0, pCol->rcParticular.left, pCol->rcParticular.top ) ;
			}
			if ( g_objHero.GetSyndicateRank () >= 900 && (int)pInfo->dwData8 < 8 && g_objHero.m_ucData6364 == 1 )
			{
				int nLeft ;
				if ( pCol->nX < m_pLayout->nPos )
					nLeft = pCol->nX - m_pLayout->nPos ;
				else
					nLeft = nX0 ;
				pCol->rcAddHold.left = nLeft + 0x19 ;
				pCol->rcAddHold.right = pCol->rcAddHold.left + 0x2D ;
				pCol->rcAddHold.top = rcDlg.bottom - rcDlg.top + m_Pnt.y - 0x3F ;
				pCol->rcAddHold.bottom = pCol->rcAddHold.top + 0x19 ;
				IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
					"addhold",
					EXIGENCE_IMMEDIATE );
				if ( pAni != NULL )
				{
					if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && ::PtInRect ( &pCol->rcAddHold, ptShell ) )
						pAni->Show ( 1, pCol->rcAddHold.left, pCol->rcAddHold.top ) ;
					else
						pAni->Show ( 0, pCol->rcAddHold.left, pCol->rcAddHold.top ) ;
				}
			}
		}

		if ( pInfo->ucData18 )
		{
			int nPetX = pCol->nData5C - pCol->nWidth + nShown + nX0 ;
			int nPetY = nY0 - pCol->nData58 + pCol->nData60 ;
			float fAlpha = 1.0f ;
			if ( m_pLayout->dwTimeEnd >= ::TimeGet () )
				fAlpha = (float)( (__int64)(DWORD)( ::TimeGet () + ( 1500 - m_pLayout->dwTimeEnd ) ) * 0.00066666666f ) ;
			if ( m_setPillar[j] != NULL )
			{
				CMyPos posPet = { nPetX, nPetY } ;
				m_setPillar[j]->objRole.ShowPet ( (DWORD)pCol->idEntry % 10000, posPet, 0, 0, pCol->nData50, fAlpha ) ;
			}
		}
		else
		{
			int nAlpha = 0xFF ;
			if ( m_pLayout->dwTimeEnd >= ::TimeGet () )
				nAlpha = (int)( (__int64)(DWORD)( ::TimeGet () + ( 1500 - m_pLayout->dwTimeEnd ) ) * 0.17f ) ;
			this->ShowIcon ( pCol->idEntry, nX0 - 5, nY0 - 0x28, nIconPct, nAlpha ) ;
		}

		if ( nHover == -1 )
		{
			CRect rcPet ;
			rcPet.left = pCol->nX - ( pCol->nData54 - 0x19 ) / 2 - m_pLayout->nPos ;
			rcPet.right = pCol->nData54 + rcPet.left - 0x14 ;
			rcPet.top = m_pLayout->nViewHeight - pCol->nData58 - pCol->nHeight ;
			rcPet.bottom = pCol->nData58 + rcPet.top ;
			if ( ::PtInRect ( &rcPet, ptDlg ) )
			{
				nHover = j ;
				m_pLayout->nHover = j ;
			}
		}
	}

	if ( m_pLayout->nTip != -1 )
	{
		int nEudX = nTipX - 15 ;
		for ( int i = 0 ; i < (int)m_setEudEffect.size () ; i++ )
		{
			int nWorldX, nWorldY, nBgX, nBgY ;
			g_objGameMap.Screen2World ( nEudX, nTipY, nWorldX, nWorldY ) ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			if ( i == 0 )
				nEudX += 1 ;
			else
				nEudX += 0x10 ;
			m_setEudEffect[i]->Process () ;
			m_setEudEffect[i]->Show ( nBgX, nBgY, NULL ) ;
		}
	}
	if ( nHover != -1 )
	{
		TOTEM_COLUMN* pCol = m_pLayout->setColumn[nHover] ;
		this->ShowTip ( nHover, pCol->nX - ( pCol->nData54 - 0x19 ) / 2 - m_pLayout->nPos + pCol->nData54,
			m_pLayout->nViewHeight - pCol->nHeight ) ;
	}
	else
	{
		m_pLayout->nHover = -1 ;
		m_pLayout->nTip = -1 ;
	}
}
#pragma runtime_checks ( "", restore )

void CDlgCorpsTotem::ShowEudemon ()
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	if ( !m_pLayout->bDrag && m_pLayout->nViewWidth < m_pLayout->nTotalWidth )
	{
		if ( ::PtInRect ( &m_rcLeft, pt ) )
		{
			int nPos = m_pLayout->nPos - m_pLayout->nStep ;
			if ( nPos > 0 )
			{
				m_pLayout->nPos = nPos ;
				int nBgX = m_pLayout->nBgX - m_pLayout->nBgStep ;
				if ( nBgX > 0 )
					m_pLayout->nBgX = nBgX ;
				else
					m_pLayout->nBgX = 0x400 ;
				this->UpdateSlider () ;
			}
		}
		else if ( ::PtInRect ( &m_rcRight, pt ) )
		{
			int nPos = m_pLayout->nStep + m_pLayout->nPos ;
			if ( m_pLayout->nViewWidth + nPos < m_pLayout->nTotalWidth )
			{
				m_pLayout->nPos = nPos ;
				int nBgX = m_pLayout->nBgStep + m_pLayout->nBgX ;
				m_pLayout->nBgX = ( nBgX >= 0x400 ) ? 0 : nBgX ;
				this->UpdateSlider () ;
			}
		}
	}
	if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && m_pLayout->nViewWidth < m_pLayout->nTotalWidth )
	{
		RECT rcBtn ;
		::GetWindowRect ( m_BtnLeft.m_hWnd, &rcBtn ) ;
		if ( ::PtInRect ( &rcBtn, pt ) )
		{
			int nPos = m_pLayout->nPos - m_pLayout->nStep ;
			if ( nPos > 0 )
			{
				m_pLayout->nPos = nPos ;
				int nBgX = m_pLayout->nBgX - m_pLayout->nBgStep ;
				if ( nBgX > 0 )
					m_pLayout->nBgX = nBgX ;
				else
					m_pLayout->nBgX = 0x400 ;
				this->UpdateSlider () ;
			}
		}
		else
		{
			::GetWindowRect ( m_BtnRight.m_hWnd, &rcBtn ) ;
			if ( ::PtInRect ( &rcBtn, pt ) )
			{
				int nPos = m_pLayout->nStep + m_pLayout->nPos ;
				if ( m_pLayout->nViewWidth + nPos < m_pLayout->nTotalWidth )
				{
					m_pLayout->nPos = nPos ;
					int nBgX = m_pLayout->nBgStep + m_pLayout->nBgX ;
					m_pLayout->nBgX = ( nBgX >= 0x400 ) ? 0 : nBgX ;
					this->UpdateSlider () ;
				}
			}
		}
	}
	if ( m_pLayout == NULL )
		return ;
	for ( int i = 0 ; i < (int)m_pLayout->setColumn.size () ; i++ )
	{
		if ( m_pLayout->setColumn[i]->nHeight != m_pLayout->setColumn[i]->nHeightMax )
		{
			if ( m_pLayout->setColumn[i]->nAnim == 2 )
			{
				int nStep = strtol ( GameDataSetQuery()->GetStr ( 129336 ), NULL, 16 ) ;
				if ( nStep <= 0 )
					nStep = 3 ;
				m_pLayout->setColumn[i]->nHeight -= nStep ;
				if ( m_pLayout->setColumn[i]->nHeight < m_pLayout->setColumn[i]->nHeightMax )
				{
					m_pLayout->setColumn[i]->nHeight = m_pLayout->setColumn[i]->nHeightMax ;
					m_pLayout->setColumn[i]->nAnim = 0 ;
				}
			}
			else if ( m_pLayout->setColumn[i]->nAnim == 1 )
			{
				int nStep = strtol ( GameDataSetQuery()->GetStr ( 129336 ), NULL, 16 ) ;
				if ( nStep <= 0 )
					nStep = 3 ;
				m_pLayout->setColumn[i]->nHeight += nStep ;
				if ( m_pLayout->setColumn[i]->nHeight > m_pLayout->setColumn[i]->nHeightMax )
				{
					m_pLayout->setColumn[i]->nHeight = m_pLayout->setColumn[i]->nHeightMax ;
					m_pLayout->setColumn[i]->nAnim = 0 ;
				}
			}
		}
		if ( m_setPillar[i] != NULL )
		{
			m_setPillar[i]->objEffect.Process () ;
			m_setPillar[i]->objStar.Process () ;
			m_setPillar[i]->objBase.Process () ;
			for ( int k = 0 ; k < 6 ; k++ )
				m_setPillar[i]->setLevel[k].Process () ;
		}
	}
	if ( m_pLayout->nHover == -1 || m_pLayout->nHover == m_pLayout->nTip )
		return ;
	m_pLayout->nTip = m_pLayout->nHover ;
	for ( int i = 0 ; i < (int)m_setEudEffect.size () ; i++ )
	{
		if ( m_setEudEffect[i] != NULL )
			delete m_setEudEffect[i] ;
		m_setEudEffect[i] = NULL ;
	}
	m_setEudEffect.clear () ;
	CRoleEffect* pEffect = new ( std::nothrow ) CRoleEffect ;
	if ( pEffect == NULL )
		return ;
	DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( m_pLayout->setColumn[m_pLayout->nTip]->idEntry ) ;
	SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
	if ( pInfo != NULL && pInfo->ucData18 )
	{
		pEffect->Add ( "Lveffect", 0, 0, 0, 0 ) ;
		pEffect->Add ( "TJ05", 0, 0, 0, 0 ) ;
		m_setEudEffect.push_back ( pEffect ) ;
		char szFig[64] = "" ;
		char szNum[64] = "" ;
		sprintf ( szNum, "%d", pInfo->dwDataC ) ;
		for ( UINT i = 0 ; i < strlen ( szNum ) ; i++ )
		{
			sprintf ( szFig, "fig%c", szNum[i] ) ;
			CRoleEffect* pFig = new ( std::nothrow ) CRoleEffect ;
			pFig->Add ( szFig, 0, 0, 0, 0 ) ;
			m_setEudEffect.push_back ( pFig ) ;
		}
		return ;
	}
	pEffect->Add ( "uncreated", 0, 0, 0, 0 ) ;
	pEffect->Add ( "TJ05", 0, 0, 0, 0 ) ;
	m_setEudEffect.push_back ( pEffect ) ;
}

void CDlgCorpsTotem::Release ()
{
	if ( m_pLayout != NULL )
	{
		for ( int i = 0 ; i < (int)m_pLayout->setColumn.size () ; i++ )
		{
			if ( m_pLayout->setColumn[i] != NULL )
				delete m_pLayout->setColumn[i] ;
			m_pLayout->setColumn[i] = NULL ;
		}
		m_pLayout->setColumn.clear () ;
		if ( m_pLayout != NULL )
			delete m_pLayout ;
		m_pLayout = NULL ;
	}
	for ( int i = 0 ; i < (int)m_setEudEffect.size () ; i++ )
	{
		if ( m_setEudEffect[i] != NULL )
			delete m_setEudEffect[i] ;
		m_setEudEffect[i] = NULL ;
	}
	m_setEudEffect.clear () ;
	for ( int i = 0 ; i < (int)m_setPillar.size () ; i++ )
	{
		m_setPillar[i]->objEffect.Clear () ;
		m_setPillar[i]->objRole.Reset () ;
		if ( m_setPillar[i] != NULL )
			delete m_setPillar[i] ;
		m_setPillar[i] = NULL ;
	}
	m_setPillar.clear () ;
}

void CDlgCorpsTotem::ShowIcon ( OBJID idEntry, int x, int y, int nPercent, int nAlpha )
{
	char szType[256] = "" ;
	OBJID idType = ( idEntry % 10000 / 10 + 108000 ) * 10 ;
	sprintf ( szType, "%u", idType ) ;
	IAni* pAni = RoleDataQuery ()->GetItemMinIcon ( idType, 0 ) ;
	if ( pAni == NULL )
		return ;
	int nFrame = 0 ;
	if ( pAni->GetFrameAmount () > 1 )
	{
		int nAmount = pAni->GetFrameAmount () ;
		nFrame = ::TimeGet () / 100 % (DWORD)nAmount ;
	}
	CMyBitmap* pBmp = pAni->GetFrame ( nFrame ) ;
	if ( pBmp == NULL )
		return ;
	int nWidth, nHeight ;
	pBmp->GetSize ( nWidth, nHeight ) ;
	int nScale = 100 ;
	if ( nWidth != 0 )
		nScale = 4000 / nWidth ;
	CRect rcSrc ;
	rcSrc.left = ( 100 - nPercent ) * nWidth / 100 ;
	rcSrc.top = 0 ;
	rcSrc.right = nWidth ;
	rcSrc.bottom = nHeight ;
	pBmp->ShowEx ( x, y, &rcSrc, nScale * nWidth / 100 * nPercent / 100, nScale * nHeight / 100, nAlpha ) ;
}

void CDlgCorpsTotem::ShowTip ( int nIndex, int x, int y )
{
	if ( m_pLayout == NULL )
		return ;
	TOTEM_COLUMN* pCol = m_pLayout->setColumn[ (DWORD)nIndex % m_pLayout->setColumn.size () ] ;
	if ( pCol == NULL )
		return ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( pCol->idEntry ) ;
	SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
	if ( pInfo == NULL )
		return ;
	char szText[256] = "" ;
	int nChars = 0x10 ;
	std::vector<std::string> setLine ;
	int nLines ;
	if ( pInfo->ucData18 )
	{
		sprintf ( szText, "%s", g_objBitIdSet.GetEudBookDes ( pCol->idEntry, 1 ) ) ;
		CutText ( std::string ( szText ), 16, &setLine ) ;
		nLines = (int)setLine.size () + 3 ;
	}
	else
	{
		nLines = 3 ;
		int nLen = (int)strlen ( RoleDataQueryEx ()->GetSynTotemPillarData1 ( m_szType, nIndex ) ) / 2 ;
		if ( nLen < 5 )
			nLen = 5 ;
		nChars = nLen + 5 ;
	}
	int nY = m_Pnt.y + y ;
	int nTextW = sizeFont.iWidth * nChars ;
	int nX = m_Pnt.x + x ;
	if ( x + nTextW * 2 + 4 > m_pLayout->nViewWidth - 0x0A )
		nX = ( -2 - nTextW ) * 2 - m_pLayout->setColumn[nIndex]->nData54 + m_Pnt.x + x ;
	if ( y + ( sizeFont.iHeight + 2 ) * nLines + 4 > m_pLayout->nViewHeight - 5 )
		nY = m_pLayout->nViewHeight - ( sizeFont.iHeight + 2 ) * nLines + m_Pnt.y ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		"DialogNorMsg",
		EXIGENCE_IMMEDIATE );
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rcSrc ( 0, 0, nBmpWidth, nBmpHeight ) ;
			pAni->ShowEx ( 0, nX, nY, &rcSrc, sizeFont.iWidth * nChars * 2 + 4,
				( sizeFont.iHeight + 2 ) * nLines + 4 ) ;
		}
	}
	nY += 2 ;
	nX += 2 ;
	sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 160660 ) ) ;
	CMyBitmap::ShowString ( nX, nY, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText ) ;
	int nLabelW = (int)strlen ( szText ) * sizeFont.iWidth ;
	sprintf ( szText, "%s", RoleDataQueryEx ()->GetSynTotemPillarData1 ( m_szType, nIndex ) ) ;
	CMyBitmap::ShowString ( nLabelW + nX, nY, strtol ( GameDataSetQuery()->GetStr ( 160071 ), NULL, 16 ), szText ) ;
	nY = nY + sizeFont.iHeight + 2 ;
	sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129263 ) ) ;
	CMyBitmap::ShowString ( nX, nY, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText ) ;
	nLabelW = (int)strlen ( szText ) * sizeFont.iWidth ;
	sprintf ( szText, "%s", m_szType ) ;
	OBJID idColor ;
	if ( strcmp ( m_szType, GameDataSetQuery()->GetStr ( 160068 ) ) == 0 )
		idColor = 129257 ;
	else if ( strcmp ( m_szType, GameDataSetQuery()->GetStr ( 160067 ) ) == 0 )
		idColor = 129280 ;
	else
		idColor = 129281 ;
	CMyBitmap::ShowString ( nLabelW + nX, nY, strtol ( GameDataSetQuery()->GetStr ( idColor ), NULL, 16 ), szText ) ;
	if ( pInfo->ucData18 )
	{
		nY = nY + sizeFont.iHeight + 2 ;
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 160662 ) ) ;
		CMyBitmap::ShowString ( nX, nY, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText ) ;
		int nValueX = (int)strlen ( szText ) * sizeFont.iWidth ;
		sprintf ( szText, "%d", pInfo->dwDataC ) ;
		CMyBitmap::ShowString ( nValueX + nX, nY, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText ) ;
		int nAfterX = nValueX + (int)strlen ( szText ) * sizeFont.iWidth ;
		if ( (int)pInfo->dwDataC >= 100 )
		{
			sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129322 ) ) ;
			CMyBitmap::ShowString ( nAfterX + nX, nY, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText ) ;
		}
		for ( UINT i = 0 ; i < setLine.size () ; i++ )
		{
			nY = nY + sizeFont.iHeight + 2 ;
			const char* pszLine = setLine[i].c_str () ;
			CMyBitmap::ShowString ( nX, nY, strtol ( GameDataSetQuery()->GetStr ( 160078 ), NULL, 16 ), pszLine ) ;
		}
	}
	else
	{
		nY = nY + sizeFont.iHeight + 2 ;
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 160663 ) ) ;
		CMyBitmap::ShowString ( nX + 0x0A, nY, strtol ( GameDataSetQuery()->GetStr ( 129279 ), NULL, 16 ), szText ) ;
	}
}

void CDlgCorpsTotem::UpdateSlider ()
{
	if ( m_pLayout == NULL )
		return ;
	int nRange = m_pLayout->nTotalWidth - m_pLayout->nViewWidth ;
	if ( nRange <= 0 )
		return ;
	int nValue = (int)( (double)( m_pLayout->nPos * 100 ) / nRange ) ;
	if ( nValue > 0 )
		m_Slider.SetSliderValue ( nValue, TRUE ) ;
}

BOOL CDlgCorpsTotem::PreTranslateMessage(MSG* pMsg)
{
	if ( m_pLayout != NULL )
	{
		POINT pt ;
		::GetCursorPos ( &pt ) ;
		RECT rcSlider ;
		::GetWindowRect ( m_Slider.m_hWnd, &rcSlider ) ;
		if ( ::PtInRect ( &rcSlider, pt ) && m_pLayout->nViewWidth > m_pLayout->nTotalWidth )
			return TRUE ;
		CRect rcDlg ;
		CMyDialog::GetDlgRect ( rcDlg ) ;
		rcDlg.top += 0x26 ;
		rcDlg.bottom -= 0x26 ;
		if ( ::PtInRect ( &rcDlg, pt ) )
		{
			if ( pMsg->message == WM_LBUTTONDOWN )
			{
				m_pLayout->bDrag = true ;
				m_pLayout->nDragX = pt.x ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
			else if ( pMsg->message == WM_LBUTTONUP )
			{
				m_pLayout->bDrag = false ;
				POINT ptShell = pt ;
				::ScreenToClient ( gpDlgShell->GetSafeHwnd (), &ptShell ) ;
				for ( int j = 0 ; j < (int)m_pLayout->setColumn.size () ; j++ )
				{
					DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( m_pLayout->setColumn[j]->idEntry ) ;
					SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
					if ( pInfo == NULL )
						continue ;
					if ( ::PtInRect ( &m_pLayout->setColumn[j]->rcTurnOn, ptShell ) )
					{
						if ( g_objHero.GetSyndicateRank () < 900 )
							continue ;
						int nFund = g_objHero.QuerySynTotem ()->GetActiveFund () ;
						if ( (__int64)(DWORD)nFund > g_objHero.GetSyndicateFund () )
							GetParent ()->PostMessage ( WM_MY_MESSAGE, 543, 0 ) ;
						else
							GetParent ()->PostMessage ( WM_MY_MESSAGE, 414, pInfo->idKey ) ;
						continue ;
					}
					if ( ::PtInRect ( &m_pLayout->setColumn[j]->rcParticular, ptShell ) )
					{
						if ( g_objHero.m_ucData6364 == 1 )
							g_objHero.QuerySynTotem ()->SendAction2670 ( pInfo->idKey, 1 ) ;
						else if ( g_objHero.m_ucData6364 == 2 )
							g_objHero.QuerySynTotem ()->SendAction267A ( pInfo->idKey, 1, g_objHero.m_idData6360 ) ;
						GetParent ()->PostMessage ( WM_MY_MESSAGE, 546, pInfo->idKey ) ;
						return TRUE ;
					}
					if ( ::PtInRect ( &m_pLayout->setColumn[j]->rcAddHold, ptShell ) )
					{
						if ( (int)pInfo->dwData10 > 0 )
							GetParent ()->PostMessage ( WM_MY_MESSAGE, 430, pInfo->idKey ) ;
						else
							GetParent ()->PostMessage ( WM_MY_MESSAGE, 431, pInfo->idKey ) ;
					}
				}
			}
			else if ( pMsg->message == WM_MOUSEMOVE )
			{
				if ( m_pLayout->bDrag && m_pLayout->nViewWidth < m_pLayout->nTotalWidth )
				{
					int nDelta = pt.x - m_pLayout->nDragX ;
					if ( m_pLayout->nViewWidth + m_pLayout->nPos + nDelta > m_pLayout->nTotalWidth )
						m_pLayout->nPos = m_pLayout->nTotalWidth - m_pLayout->nViewWidth ;
					else
					{
						int nPos = nDelta + m_pLayout->nPos ;
						m_pLayout->nPos = ( nPos < 0 ) ? 0 : nPos ;
					}
					m_pLayout->nBgX = m_pLayout->nPos * m_pLayout->nBgRange / m_pLayout->nTotalWidth ;
					this->UpdateSlider () ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

LRESULT CDlgCorpsTotem::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			CStateFlag* pFlagFrom = g_objHero.QueryStateFlag () ;
			CStateFlag* pFlagTo = g_objHero.QueryStateFlag () ;
			pFlagTo->SetState ( pFlagFrom->GetData08 () ) ;
			this->Release () ;
			m_bHighlight = false ;
			m_idHighlight = 0 ;
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 554, 0 ) ;
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 632, 0 ) ;
		}
	}
	else if ( message == WM_HSCROLL )
	{
		if ( wParam == 0x64 && m_pLayout != NULL && m_pLayout->nViewWidth < m_pLayout->nTotalWidth )
		{
			int nValue = m_Slider.GetSliderValue () ;
			m_pLayout->nPos = ( m_pLayout->nTotalWidth - m_pLayout->nViewWidth ) * nValue / 100 ;
			m_pLayout->nBgX = m_pLayout->nPos * m_pLayout->nBgRange / m_pLayout->nTotalWidth ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgCorpsTotem::ShowFrame ()
{
	if ( !m_bCreated )
		return ;
	if ( !m_bShow )
		return ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "guage", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 0x3EE, m_Pnt.y + 0x14 ) ;
	IAni* pDirAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "EudBookDirection", EXIGENCE_IMMEDIATE ) ;
	if ( pDirAni != NULL )
	{
		pDirAni->Show ( 1, m_Pnt.x, m_Pnt.y + 0x1F6 ) ;
		pDirAni->Show ( 2, m_Pnt.x, m_Pnt.y ) ;
		pDirAni->Show ( 3, m_Pnt.x + 0x3FD, m_Pnt.y ) ;
	}
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PowerPoint5", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 0x3C5, m_Pnt.y - rect.top + rect.bottom - 0x12A ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PowerPoint6", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 0x3C5, m_Pnt.y - rect.top + rect.bottom - 0x15C ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PowerPoint7", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 0x3C5, m_Pnt.y - rect.top + rect.bottom - 0x18E ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PowerPoint8", EXIGENCE_IMMEDIATE ) ;
	if ( pAni != NULL )
		pAni->Show ( 0, m_Pnt.x + 0x3C5, m_Pnt.y - rect.top + rect.bottom - 0x1C0 ) ;

	m_StaType.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnWarrior.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnMage.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSpecial.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRanking.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRegister.IsWindowEnabled () )
		m_BtnRegister.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnQuery.IsWindowEnabled () )
		m_BtnQuery.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCity.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Slider.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnSecret.Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgCorpsTotem::OnBtnSecret()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 540, 0 ) ;
}

void CDlgCorpsTotem::Highlight ( OBJID idEntry )
{
	if ( m_pLayout == NULL )
		return ;
	int i = 0 ;
	for ( ; i < (int)m_pLayout->setColumn.size () ; i++ )
	{
		if ( idEntry == (OBJID)m_pLayout->setColumn[i]->idEntry )
			break ;
	}
	if ( i >= (int)m_pLayout->setColumn.size () )
		return ;
	if ( m_setPillar[i] != NULL )
	{
		m_setPillar[i]->objEffect.Add ( "eudbook_uplev", 0, 0, 0, 0 ) ;
		m_setPillar[i]->objBase.Add ( "eud_move", 0, 0, 0, 0 ) ;
	}
	if ( m_pLayout->setColumn[i] != NULL )
	{
		m_pLayout->setColumn[i]->bFlash = true ;
		m_pLayout->setColumn[i]->dwFlashEnd = ::TimeGet () + 1500 ;
	}
	m_idHighlight = idEntry ;
}

void CDlgCorpsTotem::RefreshHighlight ()
{
	if ( m_pLayout == NULL )
		return ;
	if ( m_idHighlight == 0 )
		return ;
	int i = 0 ;
	for ( ; i < (int)m_pLayout->setColumn.size () ; i++ )
	{
		if ( m_idHighlight == (OBJID)m_pLayout->setColumn[i]->idEntry )
			break ;
	}
	if ( i >= (int)m_pLayout->setColumn.size () )
		return ;
	DWORD dwKey = RoleDataQueryEx ()->GetTotemPoleKey ( m_idHighlight ) ;
	SynTotemEudemon* pInfo = g_objHero.QuerySynTotem ()->FindEudemon ( m_nType, dwKey ) ;
	if ( pInfo == NULL )
		return ;
	TOTEM_COLUMN* pCol = m_pLayout->setColumn[i] ;
	if ( pCol == NULL )
		return ;
	DWORD dwCount = pInfo->dwData8 + pInfo->dwData10 ;
	if ( !( pInfo->ucData18 && !pCol->ucCreated ) )
	{
		if ( dwCount <= (DWORD)pCol->nCount )
		{
			if ( dwCount >= (DWORD)pCol->nCount )
				return ;
		}
	}
	if ( dwCount == 0 )
	{
		pCol->nHeightMax = 0x2D ;
		m_setPillar[i]->objEffect.Add ( "TJ01", 0, 0, 0, 0 ) ;
	}
	else
	{
		pCol->nHeightMax = ( (int)dwCount < 8 ? (int)dwCount : 8 ) * 50 ;
		if ( dwCount == 8 )
			m_setPillar[i]->objEffect.Add ( "TJ03", 0, 0, 0, 0 ) ;
		else if ( (int)dwCount >= 5 )
			m_setPillar[i]->objEffect.Add ( "TJ02", 0, 0, 0, 0 ) ;
		else
			m_setPillar[i]->objEffect.Add ( "TJ01", 0, 0, 0, 0 ) ;
	}
	if ( pInfo->ucData18 && !pCol->ucCreated )
	{
		pCol->nAnim = 1 ;
		pCol->rcParticular.left = 0 ;
		pCol->rcParticular.right = 0 ;
		pCol->rcParticular.top = 0 ;
		pCol->rcParticular.bottom = 0 ;
		pCol->rc14.left = 0 ;
		pCol->rc14.bottom = 0 ;
		pCol->rc14.right = 0 ;
		pCol->rc14.top = 0 ;
		pCol->rcTurnOn.left = 0 ;
		pCol->rcTurnOn.right = 0 ;
		pCol->rcTurnOn.top = 0 ;
		pCol->rcTurnOn.bottom = 0 ;
		pCol->rcAddHold.left = 0 ;
		pCol->rcAddHold.right = 0 ;
		pCol->rcAddHold.top = 0 ;
		pCol->rcAddHold.bottom = 0 ;
		pCol->nCount = dwCount ;
		pCol->ucCreated = pInfo->ucData18 ;
		return ;
	}
	if ( pInfo->dwData8 + pInfo->dwData10 > (DWORD)pCol->nCount )
	{
		pCol->nAnim = 1 ;
		pCol->nCount = dwCount ;
		pCol->ucCreated = pInfo->ucData18 ;
		return ;
	}
	if ( pInfo->dwData8 + pInfo->dwData10 < (DWORD)pCol->nCount )
		pCol->nAnim = 2 ;
	pCol->nCount = dwCount ;
	pCol->ucCreated = pInfo->ucData18 ;
}

bool CDlgCorpsTotem::IsRecentDate ( DWORD dwDate )
{
	int nMonth = dwDate % 10000 / 100 ;
	int nDay = dwDate % 100 ;
	struct tm* pTime = ::ServerTime () ;
	if ( pTime->tm_mon + 1 == nMonth && pTime->tm_mday == nDay )
		return true ;
	pTime = ::ServerTimeAfter ( 86400 ) ;
	if ( pTime->tm_mon + 1 == nMonth && pTime->tm_mday == nDay )
		return true ;
	return false ;
}
