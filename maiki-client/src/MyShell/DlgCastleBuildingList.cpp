#include "stdafx.h"
#include "myshell.h"
#include "DlgCastleBuildingList.h"

#include "CastleManager.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const DWORD	CASTLEBUILDINGLIST_COLOR_LEVEL	= 0xFF0000 ;

CDlgCastleBuildingList::CDlgCastleBuildingList(CWnd* pParent )
	: CMyDialog(CDlgCastleBuildingList::IDD, pParent)
{
	m_nPage = 0 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaLevel[0] = &m_StaLevel1 ;
	m_pStaLevel[1] = &m_StaLevel2 ;
	m_pStaLevel[2] = &m_StaLevel3 ;
	m_pStaLevel[3] = &m_StaLevel4 ;
	m_pStaLevel[4] = &m_StaLevel5 ;
	m_pBtnExamine[0] = &m_BtnExamine1 ;
	m_pBtnExamine[1] = &m_BtnExamine2 ;
	m_pBtnExamine[2] = &m_BtnExamine3 ;
	m_pBtnExamine[3] = &m_BtnExamine4 ;
	m_pBtnExamine[4] = &m_BtnExamine5 ;
	m_setObj.clear () ;
}


void CDlgCastleBuildingList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2631, m_StaLevelTitle);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2642, m_StaLevel5);
	DDX_Control(pDX, 2641, m_StaLevel4);
	DDX_Control(pDX, 2640, m_StaLevel3);
	DDX_Control(pDX, 2639, m_StaLevel2);
	DDX_Control(pDX, 2638, m_StaLevel1);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 2630, m_StaNameTitle);
	DDX_Control(pDX, 2636, m_StaName5);
	DDX_Control(pDX, 2635, m_StaName4);
	DDX_Control(pDX, 2634, m_StaName3);
	DDX_Control(pDX, 2633, m_StaName2);
	DDX_Control(pDX, 2632, m_StaName1);
	DDX_Control(pDX, 2646, m_BtnExamine5);
	DDX_Control(pDX, 2645, m_BtnExamine4);
	DDX_Control(pDX, 2644, m_BtnExamine3);
	DDX_Control(pDX, 2643, m_BtnExamine2);
	DDX_Control(pDX, 2637, m_BtnExamine1);
	DDX_Control(pDX, 2487, m_BtnPrev);
	DDX_Control(pDX, 2488, m_BtnNext);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCastleBuildingList, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2488, OnBtnNext)
	ON_BN_CLICKED(2487, OnBtnPrev)
	ON_BN_CLICKED(2637, OnBtnExamine1)
	ON_BN_CLICKED(2643, OnBtnExamine2)
	ON_BN_CLICKED(2644, OnBtnExamine3)
	ON_BN_CLICKED(2645, OnBtnExamine4)
	ON_BN_CLICKED(2646, OnBtnExamine5)
END_MESSAGE_MAP()

BOOL CDlgCastleBuildingList::Show()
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

	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNameTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevelTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPrev.IsWindowEnabled () )
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnNext.IsWindowEnabled () )
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < CASTLEBUILDINGLIST_ROWS; i++ )
	{
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaLevel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnExamine[i]->IsWindowEnabled () )
			m_pBtnExamine[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgCastleBuildingList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "alc_buildc", 0 ) ;
	m_StaTitle.SetWindowText ( "" ) ;
	m_StaNameTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaNameTitle.SetStaticPosType ( 0 ) ;
	m_StaNameTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160843 ) ) ;
	m_StaNameTitle.SetFontName ( 1 ) ;
	m_StaLevelTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaLevelTitle.SetStaticPosType ( 0 ) ;
	m_StaLevelTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160844 ) ) ;
	m_StaLevelTitle.SetFontName ( 1 ) ;
	for ( int i = 0; i < CASTLEBUILDINGLIST_ROWS; i++ )
	{
		m_pStaName[i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaName[i]->SetFontName ( 1 ) ;
		m_pStaLevel[i]->Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
		m_pStaLevel[i]->SetFontName ( 1 ) ;
		m_pStaLevel[i]->SetFontColor ( CASTLEBUILDINGLIST_COLOR_LEVEL ) ;
		m_pBtnExamine[i]->Init ( rect.left, rect.top, "examine", 0, 0, "NULL", 0 ) ;
	}
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPage.SetStaticPosType ( 0 ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "PosTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnNext.Init ( rect.left, rect.top, "PosTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "alc_but_gbc", 0, 0, "NULL", 2 ) ;
	m_strBg = "alc_xxzl2dt" ;

	return TRUE;
}

void CDlgCastleBuildingList::ClearList()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < CASTLEBUILDINGLIST_ROWS; i++ )
	{
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaLevel[i]->SetWindowText ( NULL ) ;
		m_pBtnExamine[i]->EnableWindow ( false ) ;
	}
	m_StaPage.SetWindowText ( NULL ) ;
	m_BtnPrev.EnableWindow ( false ) ;
	m_BtnNext.EnableWindow ( false ) ;
	m_setObj.clear () ;
}

void CDlgCastleBuildingList::ShowPage()
{
	ClearList () ;
	m_setObj.clear () ;
	CastleManagerQuery ()->GetObjBelowLevel ( m_setObj ) ;
	if ( m_setObj.empty () )
		return ;
	int nAmount = m_setObj.size () ;
	int nFirst = m_nPage * CASTLEBUILDINGLIST_ROWS ;
	if ( nAmount - nFirst > CASTLEBUILDINGLIST_ROWS )
		nAmount = nFirst + CASTLEBUILDINGLIST_ROWS ;
	for ( int i = nFirst; i < nAmount; i++ )
	{
		int nRow = i % CASTLEBUILDINGLIST_ROWS ;
		CastleObj* pObj = m_setObj[i] ;
		if ( pObj == NULL )
			continue ;
		m_pStaName[nRow]->SetWindowText ( pObj->pszStr0 ) ;
		char szText[128] ;
		memset ( szText, 0L, sizeof ( szText ) ) ;
		sprintf ( szText, "%d", pObj->ucData29 ) ;
		m_pStaLevel[nRow]->SetWindowText ( szText ) ;
		m_pBtnExamine[nRow]->EnableWindow ( true ) ;
		sprintf ( szText, "%d/%d", m_nPage + 1, m_setObj.size () ) ;
		m_BtnPrev.EnableWindow ( m_nPage != 0 ) ;
		if ( m_setObj.size () > ( UINT )( ( m_nPage + 1 ) * CASTLEBUILDINGLIST_ROWS ) )
			m_BtnNext.EnableWindow ( true ) ;
	}
}

void CDlgCastleBuildingList::OnBtnNext()
{
	if ( m_setObj.size () > ( UINT )( ( m_nPage + 1 ) * CASTLEBUILDINGLIST_ROWS ) )
	{
		m_nPage = m_nPage + 1 ;
		ShowPage () ;
	}
}

void CDlgCastleBuildingList::OnBtnPrev()
{
	if ( m_nPage != 0 )
	{
		m_nPage-- ;
		ShowPage () ;
	}
}

void CDlgCastleBuildingList::OnBtnExamine1()
{
	ExamineRow ( 0 ) ;
}

void CDlgCastleBuildingList::OnBtnExamine2()
{
	ExamineRow ( 1 ) ;
}

void CDlgCastleBuildingList::OnBtnExamine3()
{
	ExamineRow ( 2 ) ;
}

void CDlgCastleBuildingList::OnBtnExamine4()
{
	ExamineRow ( 3 ) ;
}

void CDlgCastleBuildingList::OnBtnExamine5()
{
	ExamineRow ( 4 ) ;
}

void CDlgCastleBuildingList::ExamineRow(int nRow)
{
	CastleObj* pObj = m_setObj[m_nPage * CASTLEBUILDINGLIST_ROWS + nRow] ;
	if ( pObj != NULL )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 585, pObj->id ) ;
}

void CDlgCastleBuildingList::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

LRESULT CDlgCastleBuildingList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
		m_nPage = 0 ;
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}
