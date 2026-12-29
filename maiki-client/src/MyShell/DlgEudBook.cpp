#include "stdafx.h"
#include "myshell.h"
#include "DlgEudBook.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "RecordMap.h"
#include "SynPrompt.h"
#include "Instruct.h"
#include "Item.h"
#include "BitIdSet.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"
#include <new>

extern char	g_strControlAni[32] ;
extern CMyShellDlg* gpDlgShell ;
extern CBitIdSet	g_objBitIdSet ;

CDlgEudBook::CDlgEudBook(CWnd* pParent )
	: CMyDialog(CDlgEudBook::IDD, pParent)
{
	m_pStrip = NULL ;
	memset ( m_szSort, 0, sizeof ( m_szSort ) ) ;
	memset ( m_szItemName, 0, sizeof ( m_szItemName ) ) ;
	memset ( m_szTypeName, 0, sizeof ( m_szTypeName ) ) ;
	memset ( m_szPlantText, 0, sizeof ( m_szPlantText ) ) ;
	m_dwSayTime = 0 ;
	m_idOpenType = 0 ;
	m_nOpenIndex = 0 ;
	m_nOpenKind = 0 ;
	m_nOpenLevel = 70 ;
	memset ( m_szSort, 0, sizeof ( DWORD ) ) ;
	memset ( m_dwCloseBegin, 0, sizeof ( m_dwCloseBegin ) ) ;
}

CDlgEudBook::~CDlgEudBook()
{
	this->Clear () ;
	if ( m_pStrip )
		delete m_pStrip ;
	m_pStrip = NULL ;
}


void CDlgEudBook::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1609, m_Sli1609);
	DDX_Control(pDX, 1583, m_Btn1583);
	DDX_Control(pDX, 1582, m_Btn1582);
	DDX_Control(pDX, 2329, m_Chk2329);
	DDX_Control(pDX, 2330, m_Chk2330);
	DDX_Control(pDX, 2331, m_Chk2331);
	DDX_Control(pDX, 1863, m_Sta1863);
	DDX_Control(pDX, 2343, m_Chk2343);
	DDX_Control(pDX, 2338, m_Chk2338);
	DDX_Control(pDX, 1113, m_Btn1113);
	DDX_Control(pDX, 1180, m_Btn1180);
}


BEGIN_MESSAGE_MAP(CDlgEudBook, CMyDialog)
	ON_BN_CLICKED(2343, OnChk2343)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2338, OnChk2338)
	ON_BN_CLICKED(2329, OnChk2329)
	ON_BN_CLICKED(2330, OnChk2330)
	ON_BN_CLICKED(2331, OnChk2331)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_TIMER()
END_MESSAGE_MAP()

LRESULT CDlgEudBook::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x12B, 0x79 ) ;
			for ( UINT i = 0 ; i < m_setRole.size () ; i++ )
				m_setRole[i]->objRole.SetIndex ( -1 ) ;
			CMyDialog::ArrangeTop () ;
		}
		else
		{
			::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0xBF, 0x79 ) ;
			this->CloseTypes () ;
			CStateFlag* pFlag = g_objHero.QueryStateFlag () ;
			CStateFlag* pFlag2 = g_objHero.QueryStateFlag () ;
			pFlag2->SetState ( pFlag->GetData08 () ) ;
			CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x278, 0 ) ;
		}
	}
	else if ( message == WM_HSCROLL && wParam == 0 && m_pStrip && m_pStrip->nViewWidth < m_pStrip->nTotalWidth )
	{
		int nValue = m_Sli1609.GetSliderValue () ;
		m_pStrip->nScroll = ( m_pStrip->nTotalWidth - m_pStrip->nViewWidth ) * nValue / 100 ;
		m_pStrip->nBgOffset = m_pStrip->nScroll * m_pStrip->nBgRange / m_pStrip->nTotalWidth ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgEudBook::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni && m_pStrip )
	{
		CRect rect ;
		CMyDialog::GetDlgRect ( rect ) ;
		int nWidth = rect.right - rect.left ;
		int nHeight = rect.bottom - rect.top ;
		rect.left = m_pStrip->nBgOffset ;
		rect.top = 0 ;
		int nRight ;
		if ( m_pStrip->nBgOffset + m_pStrip->nViewWidth > 0x400 )
			nRight = 0x400 ;
		else
			nRight = m_pStrip->nViewWidth + m_pStrip->nBgOffset ;
		int nShowHeight = nHeight - 0x1A ;
		rect.right = nRight ;
		rect.bottom = nHeight ;
		pShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y + 0x1A, &rect, nRight - rect.left, nShowHeight, 0, 0 ) ;
		if ( m_pStrip->nBgOffset + nWidth > 0x400 )
		{
			CRect rect2 ;
			rect2.left = 0 ;
			rect2.top = 0 ;
			rect2.right = m_pStrip->nViewWidth - rect.right + rect.left ;
			rect2.bottom = rect.top + nHeight ;
			pShowAni->ShowEx ( 0, rect.right - rect.left + m_Pnt.x, m_Pnt.y + 0x1A, &rect2, rect2.right, nShowHeight, 0, 0 ) ;
		}
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "EudBookDirection", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( m_Pnt.x, m_Pnt.y, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	char szEffect[64] = "" ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		sprintf ( szEffect, "backeffect%02d", i ) ;
		if ( !m_objEffect[i].TestEffect ( szEffect ) )
			m_objEffect[i].Add ( szEffect ) ;
		m_objEffect[i].Process () ;
		m_objEffect[i].Show ( nBgX, nBgY, NULL ) ;
	}
	this->Process () ;
	this->ShowItems () ;
	return true ;
}

void CDlgEudBook::ShowWidgets ()
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "staff_guage", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x3EE, m_Pnt.y + 0x14 ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "EudBookDirection", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		pAni->Show ( 1, m_Pnt.x, m_Pnt.y + 0x1F6 ) ;
		pAni->Show ( 2, m_Pnt.x, m_Pnt.y ) ;
		pAni->Show ( 3, m_Pnt.x + 0x3FD, m_Pnt.y ) ;
	}
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "lev50", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x3D4, m_Pnt.y + 0x12C ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "lev70", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x3D4, m_Pnt.y + 0xE1 ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "lev80", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x3D4, m_Pnt.y + 0xB6 ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "lev100", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, m_Pnt.x + 0x3D0, m_Pnt.y + 0x6E ) ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		if ( m_pChkType[i]->IsWindowEnabled () )
			m_pChkType[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_Btn1113.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1180.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1863.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Chk2343.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Chk2338.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1583.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1582.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sli1609.Show ( m_Pnt.x, m_Pnt.y ) ;
}

BOOL CDlgEudBook::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_Btn1113.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_Btn1180.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_Chk2329.Init ( rect.left, rect.top, "", 2, "NULL" ) ;
	m_Chk2330.Init ( rect.left, rect.top, "", 2, "NULL" ) ;
	m_Chk2331.Init ( rect.left, rect.top, "", 2, "NULL" ) ;
	m_pChkType[2] = &m_Chk2331 ;
	m_pChkType[0] = &m_Chk2329 ;
	m_pChkType[1] = &m_Chk2330 ;
	m_Chk2343.Init ( rect.left, rect.top, "EudBook-1", 2, "NULL" ) ;
	m_Chk2338.Init ( rect.left, rect.top, "Encyclopedia-1", 2, "NULL" ) ;
	m_Sta1863.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1863.SetFontType ( 2 ) ;
	m_Sta1863.SetWindowText ( GameDataSetQuery()->GetStr ( 129261 ) ) ;
	m_Btn1582.Init ( rect.left, rect.top, "PublicSelectL", 0, 0, "NULL", 0 ) ;
	m_Btn1583.Init ( rect.left, rect.top, "PublicSelectR", 0, 0, "NULL", 0 ) ;
	m_Sli1609.Init ( rect.left, rect.top, "PublicBtnDrag", 0, "NULL" ) ;
	m_Sli1609.SetSliderWidth ( 648 ) ;
	m_Sli1609.SetMaxValue ( 100 ) ;
	m_strBg = "EudBookRiseBG" ;
	return TRUE;
}

void CDlgEudBook::OnChk2343()
{
	m_Chk2343.SetCheckValue ( 1 ) ;
}

void CDlgEudBook::OnChk2338()
{
	::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x126, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgEudBook::OnBtnHelp()
{
}

void CDlgEudBook::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgEudBook::OnTimer(UINT nIDEvent)
{
}

void CDlgEudBook::Reserved ()
{
}

void CDlgEudBook::Open ()
{
	if ( !g_objHero.QueryStateFlag ()->CheckState () )
		g_objHero.QueryStateFlag ()->SetState ( 1 ) ;
	EnableWindow ( true ) ;
	m_Chk2343.SetCheckValue ( 1 ) ;
	m_Chk2338.SetCheckValue ( 0 ) ;
	g_objBitIdSet.GetMonsterPlantSortAmount () ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		m_pChkType[i]->EnableWindow ( true ) ;
		const char* pszTitle = g_objBitIdSet.GetMonsterPlantSortTitle ( i ) ;
		if ( pszTitle == NULL || _stricmp ( pszTitle, "null" ) == 0 )
			continue ;
		const char* pszName = g_objBitIdSet.GetMonsterPlantSortName ( pszTitle ) ;
		if ( pszName == NULL || _stricmp ( pszName, "null" ) == 0 )
			continue ;
		char szName[40] = "" ;
		strcpy ( szName, pszName ) ;
		m_pChkType[i]->ChangeImage ( szName ) ;
		const char* pszSort ;
		DWORD dwProfession = g_objHero.GetProfession () ;
		if ( dwProfession == 10 )
			pszSort = GameDataSetQuery()->GetStr ( 160067 ) ;
		else if ( dwProfession == 20 )
			pszSort = GameDataSetQuery()->GetStr ( 160068 ) ;
		else
			pszSort = GameDataSetQuery()->GetStr ( 160067 ) ;
		if ( pszSort && strcmp ( pszSort, pszTitle ) == 0 )
		{
			for ( int j = 0 ; j < 3 ; j++ )
				m_pChkType[j]->SetCheckValue ( 0 ) ;
			m_pChkType[i]->SetCheckValue ( 1 ) ;
		}
	}
	const char* pszSort ;
	DWORD dwProfession = g_objHero.GetProfession () ;
	if ( dwProfession == 10 )
		pszSort = GameDataSetQuery()->GetStr ( 160067 ) ;
	else if ( dwProfession == 20 )
		pszSort = GameDataSetQuery()->GetStr ( 160068 ) ;
	else
		pszSort = GameDataSetQuery()->GetStr ( 160067 ) ;
	if ( pszSort && _stricmp ( pszSort, "null" ) )
	{
		strcpy ( m_szSort, pszSort ) ;
		this->Refresh () ;
	}
}

void CDlgEudBook::CloseTypes ()
{
	for ( int i = 0 ; i < 3 ; i++ )
		m_pChkType[i]->EnableWindow ( false ) ;
	this->ResetStrip () ;
}

void CDlgEudBook::ResetStrip ()
{
	if ( m_pStrip == NULL )
	{
		m_pStrip = new ( std::nothrow ) EUDBOOK_STRIP ;
		if ( m_pStrip == NULL )
			::ErrorMsg ( "SKY_BARRIER CREATE ERROR" ) ;
	}
	m_pStrip->nBgStep = strtol ( GameDataSetQuery()->GetStr ( 129259 ), NULL, 16 ) ;
	m_pStrip->nBgRange = strtol ( GameDataSetQuery()->GetStr ( 129260 ), NULL, 16 ) ;
	m_pStrip->nBgOffset = 0 ;
	m_pStrip->nScrollStep = strtol ( GameDataSetQuery()->GetStr ( 129258 ), NULL, 16 ) ;
	m_pStrip->nScroll = 0 ;
	m_pStrip->nTotalWidth = 0 ;
	m_pStrip->nDragX = 0 ;
	m_pStrip->nSelect = -1 ;
	m_pStrip->nSelectLast = -1 ;
	m_pStrip->dwRiseEnd = 0 ;
	m_pStrip->bDrag = 0 ;
	m_pStrip->nItemStep = 100 ;
	m_Sli1609.SetSliderValue ( 0, true ) ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_rcLeft.left = rect.left ;
	m_rcLeft.right = rect.left + 0x14 ;
	m_rcLeft.top = rect.top + 0x26 ;
	m_rcRight.top = rect.top + 0x26 ;
	m_rcLeft.bottom = rect.bottom - 0x26 ;
	m_rcRight.right = rect.right ;
	m_rcRight.left = rect.right - 0x14 ;
	m_rcRight.bottom = rect.bottom - 0x26 ;
	m_pStrip->nViewWidth = rect.right - rect.left ;
	m_pStrip->nViewHeight = rect.bottom - rect.top - 0x26 ;
	memset ( m_dwCloseBegin, 0, sizeof ( m_dwCloseBegin ) ) ;
}

void CDlgEudBook::Clear ()
{
	if ( m_pStrip )
	{
		for ( UINT i = 0 ; i < m_pStrip->setItem.size () ; i++ )
		{
			EUDBOOK_ITEM* pItem = m_pStrip->setItem[i] ;
			if ( pItem )
				delete pItem ;
			m_pStrip->setItem[i] = NULL ;
		}
		m_pStrip->setItem.clear () ;
	}
	UINT i ;
	for ( i = 0 ; i < m_setLevelEffect.size () ; i++ )
	{
		if ( m_setLevelEffect[i] )
			delete m_setLevelEffect[i] ;
		m_setLevelEffect[i] = NULL ;
	}
	m_setLevelEffect.clear () ;
	for ( i = 0 ; i < m_setRole.size () ; i++ )
	{
		m_setRole[i]->objEffectTop.Clear () ;
		m_setRole[i]->objRole.SetIndex ( -1 ) ;
		EUDBOOK_ROLE* pRole = m_setRole[i] ;
		if ( pRole )
			delete pRole ;
		m_setRole[i] = NULL ;
	}
	m_setRole.clear () ;
}

void CDlgEudBook::Process ()
{
	if ( m_pStrip == NULL )
		return ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( m_pStrip->bDrag == 0 && m_pStrip->nViewWidth < m_pStrip->nTotalWidth )
	{
		if ( ::PtInRect ( &m_rcLeft, pt ) )
		{
			int nScroll = m_pStrip->nScroll - m_pStrip->nScrollStep ;
			if ( nScroll > 0 )
			{
				m_pStrip->nScroll = nScroll ;
				int nBg = m_pStrip->nBgOffset - m_pStrip->nBgStep ;
				if ( nBg > 0 )
					m_pStrip->nBgOffset = nBg ;
				else
					m_pStrip->nBgOffset = 0x400 ;
				this->UpdateSlider () ;
			}
		}
		else if ( ::PtInRect ( &m_rcRight, pt ) )
		{
			int nScroll = m_pStrip->nScrollStep + m_pStrip->nScroll ;
			if ( m_pStrip->nViewWidth + nScroll < m_pStrip->nTotalWidth )
			{
				m_pStrip->nScroll = nScroll ;
				int nBg = m_pStrip->nBgStep + m_pStrip->nBgOffset ;
				m_pStrip->nBgOffset = ( nBg >= 0x400 ) ? 0 : nBg ;
				this->UpdateSlider () ;
			}
		}
	}
	if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && m_pStrip->nViewWidth < m_pStrip->nTotalWidth )
	{
		CRect rcBtn ;
		::GetWindowRect ( m_Btn1582.m_hWnd, &rcBtn ) ;
		if ( ::PtInRect ( &rcBtn, pt ) )
		{
			int nScroll = m_pStrip->nScroll - m_pStrip->nScrollStep ;
			if ( nScroll > 0 )
			{
				m_pStrip->nScroll = nScroll ;
				int nBg = m_pStrip->nBgOffset - m_pStrip->nBgStep ;
				if ( nBg > 0 )
					m_pStrip->nBgOffset = nBg ;
				else
					m_pStrip->nBgOffset = 0x400 ;
				this->UpdateSlider () ;
			}
		}
		else
		{
			::GetWindowRect ( m_Btn1583.m_hWnd, &rcBtn ) ;
			if ( ::PtInRect ( &rcBtn, pt ) )
			{
				int nScroll = m_pStrip->nScrollStep + m_pStrip->nScroll ;
				if ( m_pStrip->nViewWidth + nScroll < m_pStrip->nTotalWidth )
				{
					m_pStrip->nScroll = nScroll ;
					int nBg = m_pStrip->nBgStep + m_pStrip->nBgOffset ;
					m_pStrip->nBgOffset = ( nBg >= 0x400 ) ? 0 : nBg ;
					this->UpdateSlider () ;
				}
			}
		}
	}
	if ( m_pStrip == NULL )
		return ;
	for ( UINT i = 0 ; i < m_pStrip->setItem.size () ; i++ )
	{
		if ( m_pStrip->setItem[i]->nCurHeight != m_pStrip->setItem[i]->nHeight )
		{
			if ( m_pStrip->setItem[i]->nMode == 2 )
			{
				int nStep = strtol ( GameDataSetQuery()->GetStr ( 129336 ), NULL, 16 ) ;
				if ( nStep <= 0 )
					nStep = 3 ;
				m_pStrip->setItem[i]->nCurHeight -= nStep ;
				if ( m_pStrip->setItem[i]->nCurHeight < m_pStrip->setItem[i]->nHeight )
				{
					m_pStrip->setItem[i]->nCurHeight = m_pStrip->setItem[i]->nHeight ;
					m_pStrip->setItem[i]->nMode = 0 ;
				}
			}
			else if ( m_pStrip->setItem[i]->nMode == 1 )
			{
				int nStep = strtol ( GameDataSetQuery()->GetStr ( 129336 ), NULL, 16 ) ;
				if ( nStep <= 0 )
					nStep = 3 ;
				m_pStrip->setItem[i]->nCurHeight += nStep ;
				if ( m_pStrip->setItem[i]->nCurHeight > m_pStrip->setItem[i]->nHeight )
				{
					m_pStrip->setItem[i]->nCurHeight = m_pStrip->setItem[i]->nHeight ;
					m_pStrip->setItem[i]->nMode = 0 ;
				}
			}
		}
		if ( m_setRole[i] )
		{
			m_setRole[i]->objEffectTop.Process () ;
			m_setRole[i]->objEffectBase.Process () ;
		}
	}
	if ( m_pStrip->nSelect == -1 || m_pStrip->nSelect == m_pStrip->nSelectLast )
		return ;
	m_pStrip->nSelectLast = m_pStrip->nSelect ;
	UINT j ;
	for ( j = 0 ; j < m_setLevelEffect.size () ; j++ )
	{
		if ( m_setLevelEffect[j] )
			delete m_setLevelEffect[j] ;
		m_setLevelEffect[j] = NULL ;
	}
	m_setLevelEffect.clear () ;
	CRoleEffect* pEffect = new ( std::nothrow ) CRoleEffect ;
	TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( m_pStrip->setItem[m_pStrip->nSelectLast]->idType ) ;
	if ( pInfo == NULL )
	{
		pEffect->Add ( "uncreated" ) ;
		pEffect->Add ( "TJ05" ) ;
		m_setLevelEffect.push_back ( pEffect ) ;
		return ;
	}
	pEffect->Add ( "Lveffect" ) ;
	pEffect->Add ( "TJ05" ) ;
	m_setLevelEffect.push_back ( pEffect ) ;
	char szName[64] = "" ;
	char szLevel[64] = "" ;
	sprintf ( szLevel, "%d", pInfo->dwLevel ) ;
	for ( UINT k = 0 ; k < strlen ( szLevel ) ; k++ )
	{
		sprintf ( szName, "fig%c", szLevel[k] ) ;
		CRoleEffect* pDigit = new ( std::nothrow ) CRoleEffect ;
		pDigit->Add ( szName ) ;
		m_setLevelEffect.push_back ( pDigit ) ;
	}
}

void CDlgEudBook::Build ()
{
	this->Clear () ;
	int nAmount = g_objBitIdSet.GetMonsterPlantAmount ( m_szSort ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		EUDBOOK_ITEM* pItem = new ( std::nothrow ) EUDBOOK_ITEM ;
		for ( int k = 0 ; k < 3 ; k++ )
		{
			pItem->bNote[k] = 0 ;
			pItem->bClose[k] = 0 ;
			pItem->bFading[k] = 0 ;
			pItem->dwNoteEnd[k] = 0 ;
		}
		EUDBOOK_ROLE* pRole = new ( std::nothrow ) EUDBOOK_ROLE ;
		if ( pItem == NULL || pRole == NULL )
			return ;
		m_setRole.push_back ( pRole ) ;
		pItem->rcExp.left = 0 ;
		pItem->rcExp.right = 0 ;
		pItem->rcExp.top = 0 ;
		pItem->rcExp.bottom = 0 ;
		pItem->rcDirection.left = 0 ;
		pItem->rcDirection.bottom = 0 ;
		pItem->rcDirection.top = 0 ;
		pItem->rcDirection.right = 0 ;
		pItem->bShake = 0 ;
		pItem->setSeal.clear () ;
		DWORD idType = g_objBitIdSet.GetMonsterPlantId ( m_szSort, i ) ;
		TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( idType ) ;
		if ( m_pStrip == NULL )
			continue ;
		pItem->idType = idType ;
		pItem->nPosX = m_pStrip->nItemStep * i + 0x14 ;
		pItem->nData40 = 1 ;
		pItem->nCurHeight = 0 ;
		pItem->nMode = 1 ;
		pItem->nWidth = 0x37 ;
		pItem->dwExp = 0 ;
		pItem->dwLevel = 0 ;
		pItem->wFlag = 0 ;
		if ( pInfo )
		{
			int nExp = CBitIdSet::GetEudBookExpData ( pInfo->dwLevel ) ;
			pItem->nHeight = pInfo->dwLevel << 2 ;
			if ( nExp != 0 )
				pItem->nHeight = ( int ) ( ( double ) ( __int64 ) pInfo->dwExp / nExp * 4.0f + pItem->nHeight ) ;
			pItem->dwExp = pInfo->dwExp ;
			pItem->dwLevel = pInfo->dwLevel ;
			pItem->wFlag = ( WORD ) pInfo->ucFlag ;
			int nLevel = pInfo->dwLevel ;
			if ( nLevel == 100 )
				m_setRole[i]->objEffectTop.Add ( "TJ03" ) ;
			else if ( nLevel >= 70 )
				m_setRole[i]->objEffectTop.Add ( "TJ02" ) ;
			else
				m_setRole[i]->objEffectTop.Add ( "TJ01" ) ;
		}
		else
		{
			pItem->nHeight = 0x1E ;
			m_setRole[i]->objEffectTop.Add ( "TJ01" ) ;
		}
		RECT rcSeal ;
		rcSeal.left = 0 ;
		rcSeal.top = 0 ;
		rcSeal.right = 0 ;
		rcSeal.bottom = 0 ;
		pItem->setSeal.push_back ( rcSeal ) ;
		pItem->setSeal.push_back ( rcSeal ) ;
		pItem->setSeal.push_back ( rcSeal ) ;
		RoleDataQueryEx()->GetMonsterPlantData ( pItem->idType, &pItem->nPlant[0], &pItem->nPlant[1], &pItem->nPlant[2], &pItem->nPlant[3],
			&pItem->nPlant[4] ) ;
		m_pStrip->setItem.push_back ( pItem ) ;
		m_pStrip->nTotalWidth += 100 ;
	}
	if ( m_pStrip )
	{
		m_pStrip->nTotalWidth += 0x14 ;
		m_pStrip->dwRiseEnd = ::TimeGet () + 1500 ;
	}
}

#pragma runtime_checks ( "u", off )
void CDlgEudBook::ShowItems ()
{
	IAni* pPillar = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "pillar", EXIGENCE_IMMEDIATE ) ;
	if ( pPillar == NULL || m_pStrip == NULL )
		return ;
	int nSelect = -1 ;
	int nKind = 0 ;
	int nHover = -1 ;
	CPoint ptCursor ;
	::GetCursorPos ( &ptCursor ) ;
	CPoint ptMain = ptCursor ;
	::ScreenToClient ( gpDlgShell->GetSafeHwnd (), &ptMain ) ;
	::ScreenToClient ( this->GetSafeHwnd (), &ptCursor ) ;
	std::vector<EUDBOOK_SAY> setSay ;
	setSay.clear () ;
	int nSelX, nSelY ;
	for ( UINT i = 0 ; i < m_pStrip->setItem.size () ; i++ )
	{
		EUDBOOK_ITEM* pItem = m_pStrip->setItem[i] ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->nWidth + pItem->nPosX < m_pStrip->nScroll || pItem->nPosX > m_pStrip->nViewWidth + m_pStrip->nScroll )
		{
			pItem->rcDirection.right = 0 ;
			pItem->rcDirection.left = 0 ;
			pItem->rcExp.right = 0 ;
			pItem->rcExp.left = 0 ;
			continue ;
		}
		if ( nHover == -1 )
		{
			if ( ::PtInRect ( &m_pStrip->setItem[i]->rcExp, ptMain ) )
			{
				nKind = 1 ;
				nHover = i ;
			}
			else if ( ::PtInRect ( &m_pStrip->setItem[i]->rcDirection, ptMain ) )
			{
				nKind = ( m_pStrip->setItem[i]->dwLevel < 100 ) ? 3 : 2 ;
				nHover = i ;
			}
			else if ( pItem->dwLevel >= 65 && ::PtInRect ( &m_pStrip->setItem[i]->setSeal[0], ptMain ) )
			{
				nKind = 4 ;
				nHover = i ;
			}
			else if ( pItem->dwLevel >= 75 && ::PtInRect ( &m_pStrip->setItem[i]->setSeal[1], ptMain ) )
			{
				nKind = 5 ;
				nHover = i ;
			}
			else if ( pItem->dwLevel >= 90 && ::PtInRect ( &m_pStrip->setItem[i]->setSeal[2], ptMain ) )
			{
				if ( g_objHero.GetLev () >= 132 )
				{
					nKind = 7 ;
					if ( !( m_pStrip->setItem[i]->wFlag & 4 ) )
						nKind = 6 ;
				}
				else
					nKind = 6 ;
				nHover = i ;
			}
		}
		if ( pItem->bShake && pItem->dwShakeEnd < ::TimeGet () )
			pItem->bShake = 0 ;
		int nPercent = 100 ;
		int nShake = 0 ;
		if ( pItem->bShake )
			nShake = ::RandGet ( 3, false ) ;
		int nPosX, nPosY, nShowWidth ;
		if ( pItem->nPosX < m_pStrip->nScroll )
		{
			CRect rc ;
			rc.left = m_pStrip->nScroll - pItem->nPosX ;
			rc.top = 0 ;
			rc.right = pItem->nWidth ;
			rc.bottom = pItem->nCurHeight ;
			pPillar->ShowEx ( 0, m_Pnt.x + nShake, m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y, &rc,
				pItem->nWidth - m_pStrip->nScroll + pItem->nPosX, pItem->nCurHeight, 0, 0 ) ;
			nPosX = m_Pnt.x ;
			nPosY = m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y ;
			nPercent = ( pItem->nWidth - m_pStrip->nScroll + pItem->nPosX ) * 100 / 55 ;
			nShowWidth = rc.right - rc.left ;
		}
		else if ( pItem->nWidth + pItem->nPosX > m_pStrip->nScroll + m_pStrip->nViewWidth )
		{
			CRect rc ;
			rc.left = 0 ;
			rc.top = 0 ;
			rc.right = m_pStrip->nScroll - pItem->nPosX + m_pStrip->nViewWidth ;
			rc.bottom = pItem->nCurHeight ;
			pPillar->ShowEx ( 0, m_Pnt.x - m_pStrip->nScroll + pItem->nPosX + nShake, m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y, &rc,
				m_pStrip->nScroll - pItem->nPosX + m_pStrip->nViewWidth, pItem->nCurHeight, 0, 0 ) ;
			nPosX = m_Pnt.x - m_pStrip->nScroll + pItem->nPosX ;
			nPosY = m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y ;
			nShowWidth = pItem->nWidth ;
		}
		else
		{
			CRect rc ;
			rc.left = 0 ;
			rc.top = 0 ;
			rc.right = pItem->nWidth ;
			rc.bottom = pItem->nCurHeight ;
			pPillar->ShowEx ( 0, m_Pnt.x - m_pStrip->nScroll + pItem->nPosX + nShake, m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y, &rc,
				pItem->nWidth, pItem->nCurHeight, 0, 0 ) ;
			nPosX = m_Pnt.x - m_pStrip->nScroll + pItem->nPosX ;
			nPosY = m_pStrip->nViewHeight - pItem->nCurHeight + m_Pnt.y ;
			nShowWidth = rc.right - rc.left ;
		}
		if ( m_pStrip->nSelectLast != -1 && m_pStrip->nSelectLast == ( int ) i )
		{
			nSelX = nPosX ;
			nSelY = nPosY ;
		}

		std::string strAni ;
		CRect rcDlg ;
		CMyDialog::GetDlgRect ( rcDlg ) ;
		pItem->rcDirection.left = nShowWidth - pItem->nWidth + nPosX + 0x21 ;
		pItem->rcDirection.right = pItem->rcDirection.left + 0x19 ;
		pItem->rcDirection.top = m_Pnt.y - rcDlg.top + rcDlg.bottom - 0x41 ;
		pItem->rcDirection.bottom = pItem->rcDirection.top + 0x1B ;
		if ( pItem->dwLevel >= 100 )
			strAni = "Directionfeed03" ;
		else if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && ::PtInRect ( &pItem->rcDirection, ptMain ) )
			strAni = "Directionfeed02" ;
		else
			strAni = "Directionfeed01" ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, strAni.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
			pAni->Show ( 0, pItem->rcDirection.left, pItem->rcDirection.top ) ;
		TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( pItem->idType ) ;
		int nWorldX, nWorldY, nBgX, nBgY ;
		g_objGameMap.Screen2World ( nPosX, nPosY, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		if ( m_setRole[i] )
		{
			if ( pInfo && pInfo->dwLevel == 100
				&& !m_setRole[i]->objEffectTop.TestEffect ( "TJ03" )
				&& !m_setRole[i]->objEffectTop.TestEffect ( "TJ04" ) )
				m_setRole[i]->objEffectTop.Add ( "TJ04" ) ;
			m_setRole[i]->objEffectTop.Show ( nBgX, nBgY, NULL ) ;
			g_objGameMap.Screen2World ( nPosX, m_pStrip->nViewHeight + m_Pnt.y, nWorldX, nWorldY ) ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			m_setRole[i]->objEffectBase.Show ( nBgX, nBgY, NULL ) ;
		}
		if ( pInfo )
		{
			if ( ( int ) pInfo->dwLevel >= 70 && nShowWidth >= pItem->nWidth )
			{
				pItem->rcExp.left = nPosX + 5 ;
				pItem->rcExp.right = pItem->rcExp.left + 0x19 ;
				if ( pItem->rcDirection.left < pItem->rcExp.right )
					pItem->rcExp.right = pItem->rcExp.left ;
				else
				{
					pItem->rcExp.top = m_Pnt.y - rcDlg.top + rcDlg.bottom - 0x41 ;
					pItem->rcExp.bottom = pItem->rcExp.top + 0x1B ;
					if ( ( ::GetKeyState ( VK_LBUTTON ) & 0xFF00 ) && ::PtInRect ( &pItem->rcExp, ptMain ) )
						strAni = "EudbookExp02" ;
					else
						strAni = "EudbookExp01" ;
					pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, strAni.c_str (), EXIGENCE_IMMEDIATE ) ;
					if ( pAni )
						pAni->Show ( 0, pItem->rcExp.left, pItem->rcExp.top ) ;
				}
			}
			else
			{
				pItem->rcExp.left = 0 ;
				pItem->rcExp.right = 0 ;
				pItem->rcExp.top = 0 ;
				pItem->rcExp.bottom = 0 ;
			}
			if ( pItem->dwLevel >= 65 && pItem->nCurHeight < 0x104 && pItem->nCurHeight >= 0xFC && !( pItem->wFlag & 1 )
				&& m_setRole[i] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note_70" ) )
				m_setRole[i]->objEffectBase.Add ( "eud_note_70" ) ;

			if ( pItem->dwLevel >= 65 && pItem->nCurHeight >= 0x104 && !( pItem->wFlag & 1 ) )
			{
				pItem->setSeal[0].left = nShowWidth + nPosX - 0x0F ;
				pItem->setSeal[0].right = pItem->setSeal[0].left + 0x1A ;
				pItem->setSeal[0].top = m_pStrip->nViewHeight + m_Pnt.y - 0x118 ;
				pItem->setSeal[0].bottom = pItem->setSeal[0].top + 0x1A ;
				if ( pItem->bClose[0] )
				{
					if ( !m_setRole[i]->objEffectBase.TestEffect ( "eud_close01" ) )
					{
						m_setRole[i]->objEffectBase.Add ( "eud_close01" ) ;
						pItem->bClose[0] = 0 ;
						m_dwCloseBegin[0] = ::TimeGet () ;
						pItem->bFading[0] = 1 ;
					}
				}
				else if ( !pItem->bNote[0] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note" ) )
				{
					m_setRole[i]->objEffectBase.Add ( "eud_note" ) ;
					pItem->bNote[0] = 1 ;
					pItem->bFading[0] = 0 ;
					pItem->dwNoteEnd[0] = ::TimeGet () + 1500 ;
				}
				int nAlpha = 0xFF ;
				if ( pItem->bFading[0] )
				{
					if ( ::TimeGet () - m_dwCloseBegin[0] > 1500 )
					{
						pItem->wFlag |= 1 ;
						nAlpha = 2 ;
					}
					else
						nAlpha = ( int ) ( ( 1.0f - ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () - m_dwCloseBegin[0] ) * 0.00066666666f ) * 255.0f ) ;
				}
				else if ( pItem->bNote[0] && pItem->dwNoteEnd[0] >= ::TimeGet () )
					nAlpha = ( int ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - pItem->dwNoteEnd[0] ) ) * 0.17f ) ;
				pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Enclev70", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
				{
					if ( pItem->dwLevel >= 70 )
					{
						if ( nAlpha )
							pAni->Show ( 1, pItem->setSeal[0].left, pItem->setSeal[0].top, nAlpha ) ;
					}
					else if ( nAlpha )
						pAni->Show ( 0, pItem->setSeal[0].left, pItem->setSeal[0].top, nAlpha ) ;
				}
			}
			else
			{
				pItem->setSeal[0].right = 0 ;
				pItem->setSeal[0].left = 0 ;
			}

			if ( pItem->dwLevel >= 75 && pItem->nCurHeight < 0x12C && pItem->nCurHeight >= 0x124 && !( pItem->wFlag & 2 )
				&& m_setRole[i] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note_80" ) )
				m_setRole[i]->objEffectBase.Add ( "eud_note_80" ) ;
			if ( pItem->dwLevel >= 75 && pItem->nCurHeight >= 0x12C && !( pItem->wFlag & 2 ) )
			{
				pItem->setSeal[1].left = nShowWidth + nPosX - 0x0F ;
				pItem->setSeal[1].right = pItem->setSeal[1].left + 0x1A ;
				pItem->setSeal[1].top = m_pStrip->nViewHeight + m_Pnt.y - 0x140 ;
				pItem->setSeal[1].bottom = pItem->setSeal[1].top + 0x1A ;
				if ( pItem->bClose[1] )
				{
					if ( !m_setRole[i]->objEffectBase.TestEffect ( "eud_close02" ) )
					{
						m_setRole[i]->objEffectBase.Add ( "eud_close02" ) ;
						pItem->bClose[1] = 0 ;
						m_dwCloseBegin[1] = ::TimeGet () ;
						pItem->bFading[1] = 1 ;
					}
				}
				else if ( !pItem->bNote[1] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note01" ) )
				{
					m_setRole[i]->objEffectBase.Add ( "eud_note01" ) ;
					pItem->bNote[1] = 1 ;
					pItem->bFading[1] = 0 ;
					pItem->dwNoteEnd[1] = ::TimeGet () + 1500 ;
				}
				int nAlpha = 0xFF ;
				if ( pItem->bFading[1] )
				{
					if ( ::TimeGet () - m_dwCloseBegin[1] > 1500 )
					{
						pItem->wFlag |= 2 ;
						nAlpha = 2 ;
					}
					else
						nAlpha = ( int ) ( ( 1.0f - ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () - m_dwCloseBegin[1] ) * 0.00066666666f ) * 255.0f ) ;
				}
				else if ( pItem->bNote[1] && pItem->dwNoteEnd[1] >= ::TimeGet () )
					nAlpha = ( int ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - pItem->dwNoteEnd[1] ) ) * 0.17f ) ;
				pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Enclev80", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
				{
					if ( pItem->dwLevel >= 80 )
					{
						if ( nAlpha )
							pAni->Show ( 1, pItem->setSeal[1].left, pItem->setSeal[1].top, nAlpha ) ;
					}
					else if ( nAlpha )
						pAni->Show ( 0, pItem->setSeal[1].left, pItem->setSeal[1].top, nAlpha ) ;
				}
			}
			else
			{
				pItem->setSeal[1].right = 0 ;
				pItem->setSeal[1].left = 0 ;
			}

			if ( pItem->dwLevel >= 90 && pItem->nCurHeight < 0x168 && pItem->nCurHeight >= 0x160 && !( pItem->wFlag & 4 )
				&& m_setRole[i] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note_100" ) )
				m_setRole[i]->objEffectBase.Add ( "eud_note_100" ) ;
			if ( pItem->dwLevel >= 90 && pItem->nCurHeight >= 0x168 && !( pItem->wFlag & 4 ) )
			{
				pItem->setSeal[2].left = nShowWidth + nPosX - 0x0F ;
				pItem->setSeal[2].right = pItem->setSeal[2].left + 0x1A ;
				pItem->setSeal[2].top = m_pStrip->nViewHeight + m_Pnt.y - 0x190 ;
				pItem->setSeal[2].bottom = pItem->setSeal[2].top + 0x1A ;
				if ( pItem->bClose[2] )
				{
					if ( !m_setRole[i]->objEffectBase.TestEffect ( "eud_close03" ) )
					{
						m_setRole[i]->objEffectBase.Add ( "eud_close03" ) ;
						pItem->bClose[2] = 0 ;
						m_dwCloseBegin[2] = ::TimeGet () ;
						pItem->bFading[2] = 1 ;
					}
				}
				else if ( !pItem->bNote[2] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note02" ) )
				{
					m_setRole[i]->objEffectBase.Add ( "eud_note02" ) ;
					pItem->bNote[2] = 1 ;
					pItem->bFading[2] = 0 ;
					pItem->dwNoteEnd[2] = ::TimeGet () + 1500 ;
				}
				int nAlpha = 0xFF ;
				if ( pItem->bFading[2] )
				{
					if ( ::TimeGet () - m_dwCloseBegin[2] > 1500 )
					{
						pItem->wFlag |= 4 ;
						nAlpha = 2 ;
					}
					else
						nAlpha = ( int ) ( ( 1.0f - ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () - m_dwCloseBegin[2] ) * 0.00066666666f ) * 255.0f ) ;
				}
				else if ( pItem->bNote[2] && pItem->dwNoteEnd[2] >= ::TimeGet () )
					nAlpha = ( int ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - pItem->dwNoteEnd[2] ) ) * 0.17f ) ;
				pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Enclev100", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
				{
					if ( pItem->dwLevel >= 100 )
					{
						if ( nAlpha )
							pAni->Show ( 1, pItem->setSeal[2].left, pItem->setSeal[2].top, nAlpha ) ;
					}
					else if ( nAlpha )
						pAni->Show ( 0, pItem->setSeal[2].left, pItem->setSeal[2].top, nAlpha ) ;
				}
			}
			else
			{
				pItem->setSeal[2].right = 0 ;
				pItem->setSeal[2].left = 0 ;
			}

			if ( pItem->dwLevel >= 100 && ( pItem->wFlag & 4 ) )
			{
				if ( pItem->nCurHeight < 0x168 && pItem->nCurHeight >= 0x160 && !( pItem->wFlag & 8 )
					&& m_setRole[i] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note_100" ) )
					m_setRole[i]->objEffectBase.Add ( "eud_note_100" ) ;
				if ( pItem->nCurHeight >= 0x168 && !( pItem->wFlag & 8 ) )
				{
					pItem->setSeal[2].left = nShowWidth + nPosX - 0x0F ;
					pItem->setSeal[2].right = pItem->setSeal[2].left + 0x1A ;
					pItem->setSeal[2].top = m_pStrip->nViewHeight + m_Pnt.y - 0x190 ;
					pItem->setSeal[2].bottom = pItem->setSeal[2].top + 0x1A ;
					if ( pItem->bClose[2] )
					{
						if ( !m_setRole[i]->objEffectBase.TestEffect ( "eud_close03" ) )
						{
							m_setRole[i]->objEffectBase.Add ( "eud_close03" ) ;
							pItem->bClose[2] = 0 ;
							m_dwCloseBegin[2] = ::TimeGet () ;
							pItem->bFading[2] = 1 ;
						}
					}
					else if ( !pItem->bNote[2] && !m_setRole[i]->objEffectBase.TestEffect ( "eud_note02" ) )
					{
						m_setRole[i]->objEffectBase.Add ( "eud_note02" ) ;
						pItem->bNote[2] = 1 ;
						pItem->bFading[2] = 0 ;
						pItem->dwNoteEnd[2] = ::TimeGet () + 1500 ;
					}
					int nAlpha = 0xFF ;
					if ( pItem->bFading[2] )
					{
						if ( ::TimeGet () - m_dwCloseBegin[2] > 1500 )
						{
							pItem->wFlag |= 8 ;
							nAlpha = 2 ;
						}
						else
							nAlpha = ( int ) ( ( 1.0f - ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () - m_dwCloseBegin[2] ) * 0.00066666666f ) * 255.0f ) ;
					}
					else if ( pItem->bNote[2] && pItem->dwNoteEnd[2] >= ::TimeGet () )
						nAlpha = ( int ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - pItem->dwNoteEnd[2] ) ) * 0.17f ) ;
					pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Enclev50", EXIGENCE_IMMEDIATE ) ;
					if ( pAni )
					{
						if ( pItem->dwLevel >= 100 )
						{
							if ( nAlpha )
								pAni->Show ( 1, pItem->setSeal[2].left, pItem->setSeal[2].top, nAlpha ) ;
						}
						else if ( nAlpha )
							pAni->Show ( 0, pItem->setSeal[2].left, pItem->setSeal[2].top, nAlpha ) ;
					}
				}
				else
				{
					pItem->setSeal[2].right = 0 ;
					pItem->setSeal[2].left = 0 ;
				}
			}

			int nRoleY = nPosY - pItem->nPlant[2] + pItem->nPlant[4] ;
			int nRoleX = pItem->nPlant[3] - pItem->nWidth + nShowWidth + nPosX ;
			float fAlpha = 1.0f ;
			if ( m_pStrip->dwRiseEnd >= ::TimeGet () )
				fAlpha = ( float ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - m_pStrip->dwRiseEnd ) ) * 0.00066666666f ) ;
			if ( m_setRole[i] )
			{
				CMyPos posRole = { nRoleX, nRoleY } ;
				m_setRole[i]->objRole.ShowPet ( pItem->idType % 10000, posRole, 0, 0, pItem->nPlant[0], fAlpha ) ;
			}
		}
		else
		{
			int nAlpha = 0xFF ;
			if ( m_pStrip->dwRiseEnd >= ::TimeGet () )
				nAlpha = ( int ) ( ( double ) ( __int64 ) ( DWORD ) ( ::TimeGet () + ( 1500 - m_pStrip->dwRiseEnd ) ) * 0.17f ) ;
			this->ShowUncreated ( pItem->idType, nPosX + 8, nPosY - 0x28, nPercent, nAlpha ) ;
		}

		if ( nSelect == -1 )
		{
			CRect rc ;
			rc.left = -( ( pItem->nPlant[1] - 0x37 ) / 2 ) - m_pStrip->nScroll + pItem->nPosX ;
			rc.top = m_pStrip->nViewHeight - pItem->nCurHeight - pItem->nPlant[2] ;
			rc.bottom = pItem->nPlant[2] + rc.top ;
			rc.right = rc.left + pItem->nPlant[1] - 0x14 ;
			if ( ::PtInRect ( &rc, ptCursor ) )
			{
				nSelect = i ;
				m_pStrip->nSelect = i ;
			}
		}
		int nDir = 0 ;
		int nSayX = nPosX + 2 ;
		if ( nSayX - 0x78 < m_Pnt.x )
		{
			nDir = 4 ;
			nSayX = nSayX + pItem->nWidth - 7 ;
		}
		int nSayY = nPosY - pItem->nPlant[2] / 2 - 0x5F ;
		if ( nSayY < m_Pnt.y + 0x18 )
			nSayY = m_Pnt.y + 0x18 ;
		if ( m_setRole[i] )
		{
			EUDBOOK_SAY infoSay ;
			infoSay.nIndex = i ;
			infoSay.nPosX = nSayX ;
			infoSay.nPosY = nSayY ;
			infoSay.nDir = nDir ;
			setSay.push_back ( infoSay ) ;
		}

		if ( !( ::GetKeyState ( VK_LBUTTON ) & 0xFF80 ) )
			continue ;
		if ( !::PtInRect ( &m_pStrip->setItem[i]->setSeal[0], ptMain )
			&& !::PtInRect ( &m_pStrip->setItem[i]->setSeal[1], ptMain )
			&& !::PtInRect ( &m_pStrip->setItem[i]->setSeal[2], ptMain ) )
			continue ;
		if ( pItem->dwLevel < 70 )
			continue ;
		if ( g_objHero.GetNextLevelExp ( 0, g_objHero.GetLev () ) == 0 )
		{
			CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1AB, 0x270F ) ;
			continue ;
		}
		if ( g_objHero.IsDead () || g_objHero.IsGhost () )
		{
			char szMsg[256] = "" ;
			strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160369 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
			continue ;
		}
		int nNeed = 0 ;
		int nSeal = 0 ;
		if ( ::PtInRect ( &m_pStrip->setItem[i]->setSeal[0], ptMain ) )
		{
			nNeed = 70 ;
			nSeal = 0 ;
		}
		else if ( ::PtInRect ( &m_pStrip->setItem[i]->setSeal[1], ptMain ) )
		{
			nNeed = 80 ;
			nSeal = 1 ;
		}
		else if ( ::PtInRect ( &m_pStrip->setItem[i]->setSeal[2], ptMain ) )
		{
			nNeed = 100 ;
			nSeal = 2 ;
		}
		if ( pItem->dwLevel < ( DWORD ) nNeed )
			continue ;
		if ( g_objHero.GetLev () < ( DWORD ) ( nNeed + 10 ) )
		{
			CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1AB, nNeed ) ;
			continue ;
		}
		if ( nNeed >= 100 && ( pItem->wFlag & 4 ) )
		{
			if ( g_objHero.GetLev () < 132 )
			{
				CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1A2, 0 ) ;
				continue ;
			}
			if ( g_objHero.GetMoney () < 100000 )
			{
				CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1A0, 0 ) ;
				continue ;
			}
			if ( ( UINT )g_objHero.QueryInstruct ()->GetMask90Digit ( 5 ) >= 5 )
			{
				CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1A1, 0 ) ;
				continue ;
			}
			nNeed = 132 ;
		}
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
				::PostCmd ( ::CMD_NORMAL + 859, 160895 ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
			{
				m_idOpenType = pItem->idType ;
				m_nOpenLevel = nNeed ;
				m_nOpenIndex = i ;
				m_nOpenKind = nSeal ;
				CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x251, 0 ) ;
			}
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
			{
				m_idOpenType = pItem->idType ;
				m_nOpenLevel = nNeed ;
				m_nOpenIndex = i ;
				m_nOpenKind = nSeal ;
				CDlgEudBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x251, 1 ) ;
			}
		}
		else
		{
			g_objHero.SendAction2673 ( pItem->idType, ( USHORT ) nNeed ) ;
			pItem->bClose[nSeal] = 1 ;
		}
		memset ( m_szPlantText, 0, sizeof ( m_szPlantText ) ) ;
		strcpy ( m_szPlantText, g_objBitIdSet.GetMonsterPlantText ( m_szSort, i ) ) ;
	}

	this->ShowWidgets () ;
	for ( UINT s = 0 ; s < setSay.size () ; s++ )
		m_setRole[setSay[s].nIndex]->objSayHello.ShowWords ( setSay[s].nPosX, setSay[s].nPosY, setSay[s].nDir, 1 ) ;
	if ( m_pStrip->nSelectLast != -1 )
	{
		for ( UINT k = 0 ; k < m_setLevelEffect.size () ; k++ )
		{
			int nWorldX, nWorldY, nBgX, nBgY ;
			g_objGameMap.Screen2World ( nSelX, nSelY, nWorldX, nWorldY ) ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			if ( k == 0 )
				nSelX += 1 ;
			else
				nSelX += 0x10 ;
			m_setLevelEffect[k]->Process () ;
			m_setLevelEffect[k]->Show ( nBgX, nBgY, NULL ) ;
		}
	}
	if ( nSelect != -1 )
	{
		this->ShowInfo ( nSelect,
			m_pStrip->setItem[nSelect]->nPlant[1] - ( m_pStrip->setItem[nSelect]->nPlant[1] - 0x37 ) / 2 + m_pStrip->setItem[nSelect]->nPosX - m_pStrip->nScroll,
			m_pStrip->nViewHeight - m_pStrip->setItem[nSelect]->nCurHeight ) ;
	}
	else
	{
		m_pStrip->nSelect = -1 ;
		m_pStrip->nSelectLast = -1 ;
	}
	this->Reserved () ;
	if ( nHover == -1 )
		return ;
	std::string strTip ;
	switch ( nKind )
	{
	case 1:
		strTip = GameDataSetQuery()->GetStr ( 129270 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->rcExp.left - 8, m_pStrip->setItem[nHover]->rcExp.top, 6, 0xFFFFFFFF, 0 ) ;
		break ;
	case 2:
		strTip = g_objBitIdSet.GetMonsterPlantText ( m_szSort, nHover ) ;
		strTip += GameDataSetQuery()->GetStr ( 129273 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->rcDirection.left - 8, m_pStrip->setItem[nHover]->rcDirection.top, 10, 0xFFFFFFFF, 0 ) ;
		break ;
	case 3:
		strTip = GameDataSetQuery()->GetStr ( 129274 ) ;
		strTip += g_objBitIdSet.GetMonsterPlantText ( m_szSort, nHover ) ;
		strTip += GameDataSetQuery()->GetStr ( 129275 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->rcDirection.left - 8, m_pStrip->setItem[nHover]->rcDirection.top, 10, 0xFFFFFFFF, 0 ) ;
		break ;
	case 4:
		if ( m_pStrip->setItem[nHover]->dwLevel >= 70 )
			strTip = GameDataSetQuery()->GetStr ( 129276 ) ;
		else
			strTip = GameDataSetQuery()->GetStr ( 160402 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->setSeal[0].left, m_pStrip->setItem[nHover]->setSeal[0].top, 10, 0xFFFFFFFF, 0 ) ;
		if ( !m_objEffect[0].TestEffect ( "EUD_70" ) )
			m_objEffect[0].Add ( "EUD_70" ) ;
		break ;
	case 5:
		if ( m_pStrip->setItem[nHover]->dwLevel >= 80 )
			strTip = GameDataSetQuery()->GetStr ( 160400 ) ;
		else
			strTip = GameDataSetQuery()->GetStr ( 160403 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->setSeal[1].left, m_pStrip->setItem[nHover]->setSeal[1].top, 10, 0xFFFFFFFF, 0 ) ;
		if ( !m_objEffect[0].TestEffect ( "EUD_80" ) )
			m_objEffect[0].Add ( "EUD_80" ) ;
		break ;
	case 6:
		if ( m_pStrip->setItem[nHover]->dwLevel >= 100 )
		{
			if ( m_pStrip->setItem[nHover]->wFlag & 4 )
				strTip = GameDataSetQuery()->GetStr ( 146081 ) ;
			else
				strTip = GameDataSetQuery()->GetStr ( 160401 ) ;
		}
		else
			strTip = GameDataSetQuery()->GetStr ( 160404 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->setSeal[2].left, m_pStrip->setItem[nHover]->setSeal[2].top - 0x2D, 10, 0xFFFFFFFF, 0 ) ;
		if ( !m_objEffect[0].TestEffect ( "EUD_100" ) )
			m_objEffect[0].Add ( "EUD_100" ) ;
		break ;
	case 7:
		strTip = GameDataSetQuery()->GetStr ( 146080 ) ;
		ShowTipText ( strTip.c_str (), m_pStrip->setItem[nHover]->setSeal[2].left, m_pStrip->setItem[nHover]->setSeal[2].top - 0x2D, 10, 0xFFFFFFFF, 0 ) ;
		if ( !m_objEffect[0].TestEffect ( "EUD_100" ) )
			m_objEffect[0].Add ( "EUD_100" ) ;
		break ;
	}
}
#pragma runtime_checks ( "", restore )

void CDlgEudBook::ShowUncreated ( DWORD idType, int nPosX, int nPosY, int nPercent, int nAlpha )
{
	char szIcon[256] = "" ;
	DWORD idIcon = ( idType % 10000 / 10 + 108000 ) * 10 ;
	sprintf ( szIcon, "%u", idIcon ) ;
	IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( idIcon, 0 ) ;
	if ( pIcon == NULL )
		return ;
	int nFrame = 0 ;
	if ( pIcon->GetFrameAmount () > 1 )
	{
		int nAmount = pIcon->GetFrameAmount () ;
		nFrame = ( ::TimeGet () / 100 ) % ( UINT ) nAmount ;
	}
	CMyBitmap* pBmp = pIcon->GetFrame ( nFrame ) ;
	if ( pBmp == NULL )
		return ;
	int nWidth, nHeight ;
	pBmp->GetSize ( nWidth, nHeight ) ;
	int nZoom = 100 ;
	if ( nWidth )
		nZoom = 4000 / nWidth ;
	CRect rc ;
	rc.left = ( 100 - nPercent ) * nWidth / 100 ;
	rc.top = 0 ;
	rc.right = nWidth ;
	rc.bottom = nHeight ;
	pBmp->ShowEx ( nPosX, nPosY, &rc, nWidth * nZoom / 100 * nPercent / 100, nZoom * nHeight / 100, nAlpha, 0, 0 ) ;
}

void CDlgEudBook::SayRole ( UINT uIndex, const char* pszWords )
{
	if ( ::TimeGet () - m_dwSayTime < 6000 )
		return ;
	if ( uIndex < m_setRole.size () && m_setRole[uIndex] )
		m_setRole[uIndex]->objSayHello.SetWords ( pszWords, 6000, 1.0f ) ;
}

void CDlgEudBook::ShowInfo ( UINT uIndex, int nPosX, int nPosY )
{
	if ( m_pStrip == NULL )
		return ;
	EUDBOOK_ITEM* pItem = m_pStrip->setItem[uIndex % m_pStrip->setItem.size ()] ;
	if ( pItem == NULL )
		return ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( pItem->idType ) ;
	char szText[256] = "" ;
	int nChars = 16 ;
	std::vector<std::string> setLine ;
	int nLines ;
	if ( pInfo )
	{
		int nBase = ( ( int ) pInfo->dwLevel < 100 ) + 3 ;
		sprintf ( szText, "%s", g_objBitIdSet.GetEudBookDes ( pItem->idType, pInfo->dwLevel ) ) ;
		CutText ( szText, 16, &setLine ) ;
		nLines = nBase + setLine.size () ;
	}
	else
	{
		nLines = 3 ;
		int nHalf = strlen ( g_objBitIdSet.GetMonsterPlantText ( m_szSort, uIndex ) ) / 2 ;
		if ( nHalf < 5 )
			nHalf = 5 ;
		nChars = nHalf + 5 ;
	}
	int nPntY = m_Pnt.y ;
	int y = m_Pnt.y + nPosY ;
	int nWidth = sizeFont.iWidth * nChars ;
	int nPntX = m_Pnt.x ;
	int x = m_Pnt.x + nPosX ;
	if ( nPosX + nWidth * 2 + 4 > m_pStrip->nViewWidth - 0x0A )
		x = ( -2 - nWidth ) * 2 - m_pStrip->setItem[uIndex]->nPlant[1] + nPntX + nPosX ;
	int nHeight = ( sizeFont.iHeight + 2 ) * nLines ;
	if ( nHeight + nPosY + 4 > m_pStrip->nViewHeight - 5 )
		y = m_pStrip->nViewHeight - nHeight + nPntY ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nBmpHeight = pBmp->GetHeight () ;
			int nBmpWidth = pBmp->GetWidth () ;
			CRect rc ;
			rc.left = 0 ;
			rc.top = 0 ;
			rc.right = nBmpWidth ;
			rc.bottom = nBmpHeight ;
			pAni->ShowEx ( 0, x, y, &rc, sizeFont.iWidth * nChars * 2 + 4, ( sizeFont.iHeight + 2 ) * nLines + 4, 0, 0 ) ;
		}
	}
	y += 2 ;
	x += 2 ;
	sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129262 ) ) ;
	CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
	int nOffset = strlen ( szText ) * sizeFont.iWidth ;
	sprintf ( szText, "%s", g_objBitIdSet.GetMonsterPlantText ( m_szSort, uIndex ) ) ;
	CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160071 ) , NULL, 16 ), szText, NULL, 0, 0 ) ;
	y = y + sizeFont.iHeight + 2 ;
	sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129263 ) ) ;
	CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
	nOffset = strlen ( szText ) * sizeFont.iWidth ;
	sprintf ( szText, "%s", m_szSort ) ;
	DWORD dwColor ;
	if ( strcmp ( m_szSort, GameDataSetQuery()->GetStr ( 160068 ) ) == 0 )
		dwColor = strtol ( GameDataSetQuery()->GetStr ( 129257 ), NULL, 16 ) ;
	else if ( strcmp ( m_szSort, GameDataSetQuery()->GetStr ( 160067 ) ) == 0 )
		dwColor = strtol ( GameDataSetQuery()->GetStr ( 129280 ), NULL, 16 ) ;
	else
		dwColor = strtol ( GameDataSetQuery()->GetStr ( 129281 ), NULL, 16 ) ;
	CMyBitmap::ShowString ( nOffset + x, y, dwColor, szText, NULL, 0, 0 ) ;
	y = y + sizeFont.iHeight + 2 ;
	if ( pInfo )
	{
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129264 ) ) ;
		CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
		nOffset = strlen ( szText ) * sizeFont.iWidth ;
		if ( ( int ) pInfo->dwLevel < 100 )
		{
			sprintf ( szText, "%d", pInfo->dwLevel ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160073 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
			nOffset += strlen ( szText ) * sizeFont.iWidth ;
			sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129265 ) ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160074 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
			y = y + sizeFont.iHeight + 2 ;
			sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129266 ) ) ;
			CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 129256 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
			nOffset = strlen ( szText ) * sizeFont.iWidth ;
			sprintf ( szText, "%u", pInfo->dwExp ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160075 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
			nOffset += strlen ( szText ) * sizeFont.iWidth ;
			sprintf ( szText, "%s", "/" ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160074 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
			nOffset += strlen ( szText ) * sizeFont.iWidth ;
			int nExp = CBitIdSet::GetEudBookExpData ( pInfo->dwLevel ) ;
			sprintf ( szText, "%u", nExp ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160076 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
		}
		else
		{
			sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129267 ) ) ;
			CMyBitmap::ShowString ( nOffset + x, y, strtol ( GameDataSetQuery()->GetStr ( 160121 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
		}
		for ( UINT k = 0 ; k < setLine.size () ; k++ )
		{
			y = y + sizeFont.iHeight + 2 ;
			const char* pszLine = setLine[k].c_str () ;
			CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 160078 ), NULL, 16 ), pszLine, NULL, 0, 0 ) ;
		}
	}
	else
	{
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 129268 ) ) ;
		CMyBitmap::ShowString ( x, y, strtol ( GameDataSetQuery()->GetStr ( 129279 ), NULL, 16 ), szText, NULL, 0, 0 ) ;
	}
}

void CDlgEudBook::Refresh ()
{
	if ( m_szSort != NULL )
	{
		this->ResetStrip () ;
		this->Build () ;
	}
}

void CDlgEudBook::OnChk2329()
{
	this->SelectType ( 0 ) ;
}

void CDlgEudBook::OnChk2330()
{
	this->SelectType ( 1 ) ;
}

void CDlgEudBook::OnChk2331()
{
	this->SelectType ( 2 ) ;
}

void CDlgEudBook::SelectType ( int nType )
{
	if ( !m_pChkType[nType]->GetCheckValue () )
	{
		m_pChkType[nType]->SetCheckValue ( 1 ) ;
		return ;
	}
	for ( int i = 0 ; i < 3 ; i++ )
		m_pChkType[i]->SetCheckValue ( 0 ) ;
	m_pChkType[nType]->SetCheckValue ( 1 ) ;
	const char* pszTitle = g_objBitIdSet.GetMonsterPlantSortTitle ( nType ) ;
	if ( pszTitle && _stricmp ( pszTitle, "null" ) )
	{
		strcpy ( m_szSort, pszTitle ) ;
		const char* pszName = g_objBitIdSet.GetMonsterPlantSortName ( pszTitle ) ;
		if ( pszName && _stricmp ( pszName, "null" ) )
		{
			char szName[40] = "" ;
			strcpy ( szName, pszName ) ;
			m_pChkType[nType]->ChangeImage ( szName ) ;
		}
	}
	this->Refresh () ;
}

BOOL CDlgEudBook::PreTranslateMessage(MSG* pMsg)
{
	if ( m_pStrip )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		CRect rcSlider ;
		::GetWindowRect ( m_Sli1609.m_hWnd, &rcSlider ) ;
		if ( ::PtInRect ( &rcSlider, pt ) && m_pStrip->nViewWidth > m_pStrip->nTotalWidth )
			return true ;
		CRect rect ;
		CMyDialog::GetDlgRect ( rect ) ;
		rect.top += 0x26 ;
		rect.bottom -= 0x26 ;
		if ( ::PtInRect ( &rect, pt ) )
		{
			if ( pMsg->message == WM_LBUTTONDOWN )
			{
				m_pStrip->bDrag = 1 ;
				m_pStrip->nDragX = pt.x ;
			}
			else if ( pMsg->message == WM_LBUTTONUP )
			{
				m_pStrip->bDrag = 0 ;
				if ( m_pStrip->nSelect != -1 )
					::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x124, m_pStrip->setItem[m_pStrip->nSelect]->idType ) ;
				CPoint ptMain = pt ;
				::ScreenToClient ( gpDlgShell->GetSafeHwnd (), &ptMain ) ;
				for ( UINT i = 0 ; i < m_pStrip->setItem.size () ; i++ )
				{
					if ( ::PtInRect ( &m_pStrip->setItem[i]->rcExp, ptMain ) )
					{
						if ( g_objHero.IsDead () )
							break ;
						RoleDataQuery()->PlaySound ( "Sound/Dlg_Ok.wav", 0, 0, 0, 0, 100 ) ;
						DWORD idType = m_pStrip->setItem[i]->idType ;
						int j ;
						for ( j = 0 ; j < g_objHero.GetItemAmount ( 0 ) ; j++ )
						{
							CItem* pItem = g_objHero.GetItemByIndex ( j, 0 ) ;
							if ( pItem && pItem->IsPlantEudSminar () && pItem->GetData318 () == 0 )
							{
								DWORD idItemType = pItem->GetTypeID () ;
								g_objHero.SetMap1884 ( idItemType, pItem->GetID () ) ;
								gpDlgShell->SetCmd ( 21 ) ;
								::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x124, idType ) ;
								break ;
							}
						}
						if ( j == g_objHero.GetItemAmount ( 0 ) )
						{
							::PostCmd ( ::CMD_NORMAL + 86, 0 ) ;
							g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129269 ) ) ;
						}
						break ;
					}
					if ( ::PtInRect ( &m_pStrip->setItem[i]->rcDirection, ptMain ) )
					{
						if ( m_pStrip->setItem[i]->dwLevel >= 100 )
							break ;
						if ( g_objHero.IsDead () )
							break ;
						m_dwLevel = m_pStrip->setItem[i]->dwLevel ;
						RoleDataQuery()->PlaySound ( "Sound/Dlg_Ok.wav", 0, 0, 0, 0, 100 ) ;
						DWORD idType = m_pStrip->setItem[i]->idType ;
						m_idType = idType ;
						ItemTypeInfo infoType ;
						if ( CItem::s_ItemData.GetItemTypeInfo ( idType, infoType ) )
							strcpy ( m_szTypeName, infoType.szName.GetString () ) ;
						m_dwPlantbook = 0 ;
						int j ;
						for ( j = 0 ; j < g_objHero.GetItemAmount ( 0 ) ; j++ )
						{
							CItem* pItem = g_objHero.GetItemByIndex ( j, 0 ) ;
							if ( pItem == NULL )
								continue ;
							if ( pItem->IsPlantEudSminar () && pItem->GetData318 () )
							{
								char szName[255] = "" ;
								ItemTypeInfo infoSminar ;
								if ( CItem::s_ItemData.GetItemTypeInfo ( ( pItem->GetData318 () + 106600 ) * 10, infoSminar ) )
									strcpy ( szName, infoSminar.szName.GetString () ) ;
								if ( strlen ( g_objBitIdSet.GetMonsterPlantText ( m_szSort, i ) ) != 0
									&& strcmp ( g_objBitIdSet.GetMonsterPlantText ( m_szSort, i ), szName ) == 0 )
								{
									strcpy ( m_szItemName, pItem->GetName () ) ;
									::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x18A, pItem->GetID () ) ;
									break ;
								}
							}
							int nPlantbook = pItem->GetPlantbookType () ;
							if ( nPlantbook && !( m_dwLevel >= 70 && nPlantbook == 2 ) )
							{
								if ( idType == ( pItem->GetTypeID () % 100 + 107100 ) * 10 )
								{
									m_dwPlantbook = nPlantbook ;
									strcpy ( m_szItemName, pItem->GetName () ) ;
									::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x18A, pItem->GetID () ) ;
									break ;
								}
							}
						}
						if ( j == g_objHero.GetItemAmount ( 0 ) )
							::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, 0x16B, idType ) ;
						break ;
					}
				}
			}
			else if ( pMsg->message == WM_MOUSEMOVE )
			{
				if ( m_pStrip->bDrag && m_pStrip->nViewWidth < m_pStrip->nTotalWidth )
				{
					int nMove = pt.x - m_pStrip->nDragX ;
					if ( m_pStrip->nViewWidth + m_pStrip->nScroll + nMove > m_pStrip->nTotalWidth )
						m_pStrip->nScroll = m_pStrip->nTotalWidth - m_pStrip->nViewWidth ;
					else
					{
						int nScroll = m_pStrip->nScroll + nMove ;
						m_pStrip->nScroll = ( nScroll < 0 ) ? 0 : nScroll ;
					}
					m_pStrip->nBgOffset = m_pStrip->nScroll * m_pStrip->nBgRange / m_pStrip->nTotalWidth ;
					this->UpdateSlider () ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudBook::UpdateSlider ()
{
	if ( m_pStrip == NULL )
		return ;
	int nRange = m_pStrip->nTotalWidth - m_pStrip->nViewWidth ;
	if ( nRange <= 0 )
		return ;
	int nValue = ( int ) ( ( double ) ( m_pStrip->nScroll * 100 ) / nRange ) ;
	if ( nValue > 0 )
		m_Sli1609.SetSliderValue ( nValue, true ) ;
}

void CDlgEudBook::PlayGrowth ( DWORD idType, int nType )
{
	UINT i ;
	for ( i = 0 ; i < m_pStrip->setItem.size () ; i++ )
	{
		if ( idType == m_pStrip->setItem[i]->idType )
			break ;
	}
	if ( i >= m_pStrip->setItem.size () )
		return ;
	if ( m_setRole[i] )
	{
		m_setRole[i]->objEffectTop.Add ( "eudbook_uplev" ) ;
		m_setRole[i]->objEffectBase.Add ( "eud_move" ) ;
		if ( nType == 1 )
			RoleDataQuery()->PlaySound ( "Sound/GetSound02.wav", 0, 0, 0, 0, 100 ) ;
		else
			RoleDataQuery()->PlaySound ( "Sound/GetSound01.wav", 0, 0, 0, 0, 100 ) ;
	}
	if ( m_pStrip->setItem[i] )
	{
		m_pStrip->setItem[i]->bShake = 1 ;
		m_pStrip->setItem[i]->dwShakeEnd = ::TimeGet () + 1500 ;
	}
}

void CDlgEudBook::UpdateItem ( DWORD idType )
{
	if ( m_pStrip == NULL )
		return ;
	UINT i ;
	for ( i = 0 ; i < m_pStrip->setItem.size () ; i++ )
	{
		if ( idType - 500 == m_pStrip->setItem[i]->idType / 10 % 100 )
			break ;
	}
	if ( i == m_pStrip->setItem.size () )
		return ;
	TrainSkillInfo* pInfo = g_objBitIdSet.GetTrainSkillByData ( m_pStrip->setItem[i]->idType ) ;
	if ( pInfo == NULL )
		return ;
	if ( m_pStrip->setItem[i]->dwLevel == pInfo->dwLevel && m_pStrip->setItem[i]->dwExp == pInfo->dwExp )
		return ;
	int nExp = CBitIdSet::GetEudBookExpData ( pInfo->dwLevel ) ;
	int nHeight = pInfo->dwLevel << 2 ;
	if ( ( UINT ) nExp > 0 )
		nHeight = ( int ) ( ( double ) ( __int64 ) pInfo->dwExp * 4.0f / nExp + nHeight ) ;
	if ( m_pStrip->setItem[i]->dwLevel > pInfo->dwLevel
		|| ( m_pStrip->setItem[i]->dwLevel == pInfo->dwLevel && m_pStrip->setItem[i]->dwExp > pInfo->dwExp ) )
	{
		if ( m_pStrip->setItem[i]->nMode != 1 )
			m_pStrip->setItem[i]->nMode = 2 ;
		const EudBookSayHerroInfo* pSay = RoleDataQueryEx()->GetEudBookSayHerro ( 1, pInfo->dwLevel ) ;
		if ( pSay )
		{
			this->SayRole ( i, pSay->strText.c_str () ) ;
			if ( m_setRole[i]->objEffectTop.TestEffect ( "TJ04" ) )
				m_setRole[i]->objEffectTop.DeleteByName ( "TJ04" ) ;
		}
	}
	else if ( m_pStrip->setItem[i]->dwLevel < pInfo->dwLevel
		|| ( m_pStrip->setItem[i]->dwLevel == pInfo->dwLevel && m_pStrip->setItem[i]->dwExp < pInfo->dwExp ) )
	{
		if ( m_pStrip->setItem[i]->nMode != 2 )
			m_pStrip->setItem[i]->nMode = 1 ;
		const EudBookSayHerroInfo* pSay = RoleDataQueryEx()->GetEudBookSayHerro ( 0, pInfo->dwLevel ) ;
		if ( pSay )
		{
			this->SayRole ( i, pSay->strText.c_str () ) ;
			if ( pInfo->dwLevel == 100 && !m_setRole[i]->objEffectTop.TestEffect ( "TJ04" ) )
				m_setRole[i]->objEffectTop.Add ( "TJ04" ) ;
		}
	}
	else
		m_pStrip->setItem[i]->nMode = 0 ;
	m_pStrip->setItem[i]->nHeight = nHeight ;
	m_pStrip->setItem[i]->nData40 = 1 ;
	m_pStrip->setItem[i]->dwExp = pInfo->dwExp ;
	m_pStrip->setItem[i]->dwLevel = pInfo->dwLevel ;
	m_pStrip->setItem[i]->wFlag = ( WORD ) pInfo->ucFlag ;
}

void CDlgEudBook::OpenSeal ()
{
	if ( m_pStrip && m_pStrip->setItem[m_nOpenIndex] )
		m_pStrip->setItem[m_nOpenIndex]->bClose[m_nOpenKind] = 1 ;
}
