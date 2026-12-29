#include "stdafx.h"
#include "myshell.h"
#include "DlgExePeople.h"

#include "Hero.h"
#include "Player.h"
#include "MsgPlayer.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgExePeople::CDlgExePeople(CWnd* pParent )
	: CMyDialog(CDlgExePeople::IDD, pParent)
{
	for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
	{
		m_pBtnSee[i] = NULL ;
		m_pBtnCarry[i] = NULL ;
		m_pImgFace[i] = NULL ;
		m_pStaName[i] = NULL ;
		m_pStaPotency[i] = NULL ;
		m_pImgBg[i] = NULL ;
	}
	m_nPage = 0 ;
	m_nSel = -1 ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
}


void CDlgExePeople::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3298, m_ImgBg1);
	DDX_Control(pDX, 3299, m_ImgBg2);
	DDX_Control(pDX, 3300, m_ImgBg3);
	DDX_Control(pDX, 3301, m_ImgBg4);
	DDX_Control(pDX, 3302, m_ImgBg5);
	DDX_Control(pDX, 3303, m_ImgBg6);
	DDX_Control(pDX, 3304, m_ImgBg7);
	DDX_Control(pDX, 3305, m_ImgBg8);
	DDX_Control(pDX, 3306, m_ImgBg9);
	DDX_Control(pDX, 3307, m_ImgBg10);
	DDX_Control(pDX, 3238, m_BtnSee1);
	DDX_Control(pDX, 3243, m_BtnSee2);
	DDX_Control(pDX, 3248, m_BtnSee3);
	DDX_Control(pDX, 3253, m_BtnSee4);
	DDX_Control(pDX, 3258, m_BtnSee5);
	DDX_Control(pDX, 3263, m_BtnSee6);
	DDX_Control(pDX, 3268, m_BtnSee7);
	DDX_Control(pDX, 3273, m_BtnSee8);
	DDX_Control(pDX, 3288, m_BtnSee9);
	DDX_Control(pDX, 3293, m_BtnSee10);
	DDX_Control(pDX, 3239, m_BtnCarry1);
	DDX_Control(pDX, 3244, m_BtnCarry2);
	DDX_Control(pDX, 3249, m_BtnCarry3);
	DDX_Control(pDX, 3254, m_BtnCarry4);
	DDX_Control(pDX, 3259, m_BtnCarry5);
	DDX_Control(pDX, 3264, m_BtnCarry6);
	DDX_Control(pDX, 3269, m_BtnCarry7);
	DDX_Control(pDX, 3274, m_BtnCarry8);
	DDX_Control(pDX, 3289, m_BtnCarry9);
	DDX_Control(pDX, 3294, m_BtnCarry10);
	DDX_Control(pDX, 3235, m_ImgFace1);
	DDX_Control(pDX, 3240, m_ImgFace2);
	DDX_Control(pDX, 3245, m_ImgFace3);
	DDX_Control(pDX, 3250, m_ImgFace4);
	DDX_Control(pDX, 3255, m_ImgFace5);
	DDX_Control(pDX, 3260, m_ImgFace6);
	DDX_Control(pDX, 3265, m_ImgFace7);
	DDX_Control(pDX, 3270, m_ImgFace8);
	DDX_Control(pDX, 3285, m_ImgFace9);
	DDX_Control(pDX, 3290, m_ImgFace10);
	DDX_Control(pDX, 3236, m_StaName1);
	DDX_Control(pDX, 3241, m_StaName2);
	DDX_Control(pDX, 3246, m_StaName3);
	DDX_Control(pDX, 3251, m_StaName4);
	DDX_Control(pDX, 3256, m_StaName5);
	DDX_Control(pDX, 3261, m_StaName6);
	DDX_Control(pDX, 3266, m_StaName7);
	DDX_Control(pDX, 3271, m_StaName8);
	DDX_Control(pDX, 3286, m_StaName9);
	DDX_Control(pDX, 3291, m_StaName10);
	DDX_Control(pDX, 3237, m_StaPotency1);
	DDX_Control(pDX, 3242, m_StaPotency2);
	DDX_Control(pDX, 3247, m_StaPotency3);
	DDX_Control(pDX, 3252, m_StaPotency4);
	DDX_Control(pDX, 3257, m_StaPotency5);
	DDX_Control(pDX, 3262, m_StaPotency6);
	DDX_Control(pDX, 3267, m_StaPotency7);
	DDX_Control(pDX, 3272, m_StaPotency8);
	DDX_Control(pDX, 3287, m_StaPotency9);
	DDX_Control(pDX, 3292, m_StaPotency10);
	DDX_Control(pDX, 3276, m_StaPage);
	DDX_Control(pDX, 3275, m_StaTotal);
	DDX_Control(pDX, 3232, m_StaTitle);
	DDX_Control(pDX, 3277, m_BtnPageL);
	DDX_Control(pDX, 3295, m_BtnPageR);
	DDX_Control(pDX, 3233, m_BtnHelp);
	DDX_Control(pDX, 3234, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgExePeople, CMyDialog)
	ON_BN_CLICKED(3234, OnBtnClose)
	ON_BN_CLICKED(3295, OnBtnPageR)
	ON_BN_CLICKED(3277, OnBtnPageL)
END_MESSAGE_MAP()

BOOL CDlgExePeople::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_pBtnSee[0] = &m_BtnSee1 ;			m_pBtnSee[1] = &m_BtnSee2 ;			m_pBtnSee[2] = &m_BtnSee3 ;
	m_pBtnSee[3] = &m_BtnSee4 ;			m_pBtnSee[4] = &m_BtnSee5 ;			m_pBtnSee[5] = &m_BtnSee6 ;
	m_pBtnSee[6] = &m_BtnSee7 ;			m_pBtnSee[7] = &m_BtnSee8 ;			m_pBtnSee[8] = &m_BtnSee9 ;
	m_pBtnSee[9] = &m_BtnSee10 ;
	m_pBtnCarry[0] = &m_BtnCarry1 ;		m_pBtnCarry[1] = &m_BtnCarry2 ;		m_pBtnCarry[2] = &m_BtnCarry3 ;
	m_pBtnCarry[3] = &m_BtnCarry4 ;		m_pBtnCarry[4] = &m_BtnCarry5 ;		m_pBtnCarry[5] = &m_BtnCarry6 ;
	m_pBtnCarry[6] = &m_BtnCarry7 ;		m_pBtnCarry[7] = &m_BtnCarry8 ;		m_pBtnCarry[8] = &m_BtnCarry9 ;
	m_pBtnCarry[9] = &m_BtnCarry10 ;
	m_pImgFace[0] = &m_ImgFace1 ;		m_pImgFace[1] = &m_ImgFace2 ;		m_pImgFace[2] = &m_ImgFace3 ;
	m_pImgFace[3] = &m_ImgFace4 ;		m_pImgFace[4] = &m_ImgFace5 ;		m_pImgFace[5] = &m_ImgFace6 ;
	m_pImgFace[6] = &m_ImgFace7 ;		m_pImgFace[7] = &m_ImgFace8 ;		m_pImgFace[8] = &m_ImgFace9 ;
	m_pImgFace[9] = &m_ImgFace10 ;
	m_pStaName[0] = &m_StaName1 ;		m_pStaName[1] = &m_StaName2 ;		m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;		m_pStaName[4] = &m_StaName5 ;		m_pStaName[5] = &m_StaName6 ;
	m_pStaName[6] = &m_StaName7 ;		m_pStaName[7] = &m_StaName8 ;		m_pStaName[8] = &m_StaName9 ;
	m_pStaName[9] = &m_StaName10 ;
	m_pStaPotency[0] = &m_StaPotency1 ;	m_pStaPotency[1] = &m_StaPotency2 ;	m_pStaPotency[2] = &m_StaPotency3 ;
	m_pStaPotency[3] = &m_StaPotency4 ;	m_pStaPotency[4] = &m_StaPotency5 ;	m_pStaPotency[5] = &m_StaPotency6 ;
	m_pStaPotency[6] = &m_StaPotency7 ;	m_pStaPotency[7] = &m_StaPotency8 ;	m_pStaPotency[8] = &m_StaPotency9 ;
	m_pStaPotency[9] = &m_StaPotency10 ;
	m_pImgBg[0] = &m_ImgBg1 ;			m_pImgBg[1] = &m_ImgBg2 ;			m_pImgBg[2] = &m_ImgBg3 ;
	m_pImgBg[3] = &m_ImgBg4 ;			m_pImgBg[4] = &m_ImgBg5 ;			m_pImgBg[5] = &m_ImgBg6 ;
	m_pImgBg[6] = &m_ImgBg7 ;			m_pImgBg[7] = &m_ImgBg8 ;			m_pImgBg[8] = &m_ImgBg9 ;
	m_pImgBg[9] = &m_ImgBg10 ;

	for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
	{
		m_pImgBg[i]->Init ( rect.left, rect.top, ( char * )"NULL", 2 ) ;
		m_pBtnSee[i]->Init ( rect.left, rect.top, "Exesee", 0, 0, "NULL", 2 ) ;
		m_pBtnCarry[i]->Init ( rect.left, rect.top, "Execarry", 0, 0, "NULL", 2 ) ;
		m_pImgFace[i]->Init ( rect.left, rect.top, NULL, 3 ) ;
		m_pStaName[i]->Init ( rect.left, rect.top ) ;
		m_pStaPotency[i]->Init ( rect.left, rect.top ) ;
	}
	m_StaPage.Init ( rect.left, rect.top ) ;
	m_StaTotal.Init ( rect.left, rect.top ) ;
	m_StaTitle.Init ( rect.left, rect.top ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	::GetWindowRect ( m_pImgBg[0]->m_hWnd, m_rcBg ) ;
	::GetWindowRect ( m_pBtnSee[0]->m_hWnd, m_rcSee ) ;
	::GetWindowRect ( m_pBtnCarry[0]->m_hWnd, m_rcCarry ) ;
	::GetWindowRect ( m_pImgFace[0]->m_hWnd, m_rcFace ) ;
	::GetWindowRect ( m_pStaName[0]->m_hWnd, m_rcName ) ;
	::GetWindowRect ( m_pStaPotency[0]->m_hWnd, m_rcPotency ) ;
	this->ScreenToClient ( m_rcBg ) ;
	this->ScreenToClient ( m_rcSee ) ;
	this->ScreenToClient ( m_rcCarry ) ;
	this->ScreenToClient ( m_rcFace ) ;
	this->ScreenToClient ( m_rcName ) ;
	this->ScreenToClient ( m_rcPotency ) ;

	m_strBg = "ExeBG";
	return TRUE;
}

BOOL CDlgExePeople::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
		{
			if ( m_pImgBg[i]->IsWindowEnabled () )
				m_pImgBg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnSee[i]->IsWindowEnabled () )
				m_pBtnSee[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnCarry[i]->IsWindowEnabled () )
				m_pBtnCarry[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pImgFace[i]->IsWindowEnabled () )
				m_pImgFace[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaName[i]->IsWindowEnabled () )
				m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaPotency[i]->IsWindowEnabled () )
				m_pStaPotency[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_StaPage.IsWindowEnabled () )
			m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTotal.IsWindowEnabled () )
			m_StaTotal.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTitle.IsWindowEnabled () )
			m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageL.IsWindowEnabled () )
			m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageR.IsWindowEnabled () )
			m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgExePeople::PreTranslateMessage(MSG* pMsg)
{
	POINT pt ;
	::GetCursorPos ( &pt ) ;
	switch ( pMsg->message )
	{
	case WM_LBUTTONDBLCLK:
		{
			for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
			{
				if ( m_pImgBg[i] != NULL
					&& ::IsWindowVisible ( m_pImgBg[i]->m_hWnd )
					&& m_pImgBg[i]->IsMouseFocus () )
				{
					m_nSel = i ;
					m_pStaName[i]->GetWindowText ( m_szName, 256 ) ;
					if ( strcmp ( g_objHero.GetName (), m_szName ) != 0 )
						::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2C0, 0 ) ;
				}
			}
		}
		return CMyDialog::PreTranslateMessage(pMsg);
	case WM_LBUTTONDOWN:
		{
			for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
			{
				if ( m_pImgBg[i] != NULL
					&& ::IsWindowVisible ( m_pImgBg[i]->m_hWnd )
					&& m_pImgBg[i]->IsMouseFocus () )
				{
					m_nSel = i ;
					this->ArrangeRows () ;
				}
				int nIndex = i + m_nPage * EXEPEOPLE_ROWS - 1 ;
				if ( m_pBtnSee[i]->IsMouseFocus () )
				{
					FEATUREHUB_ENTRY384* pEntry = FeatureHubQuery ()->GetEntry384ByIndex ( nIndex ) ;
					if ( pEntry != NULL )
						this->SeePlayer ( pEntry->id ) ;
				}
				if ( m_pBtnCarry[i]->IsMouseFocus () )
				{
					FEATUREHUB_ENTRY384* pEntry = FeatureHubQuery ()->GetEntry384ByIndex ( nIndex ) ;
					if ( pEntry != NULL )
						this->CarryToPlayer ( pEntry->id ) ;
				}
			}
		}
		return CMyDialog::PreTranslateMessage(pMsg);
	case WM_MOUSEMOVE:
		{
			for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
			{
				if ( m_pImgBg[i] != NULL
					&& ::IsWindowVisible ( m_pImgBg[i]->m_hWnd ) )
				{
					if ( m_pImgBg[i]->IsMouseFocus () )
					{
						if ( i != m_nSel )
							m_pImgBg[i]->InsertImage ( "Exepitchonnaname", 0, 0, true, 0xFF ) ;
					}
					else
						m_pImgBg[i]->RemoveImage () ;
				}
			}
		}
		break ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgExePeople::ClearRows()
{
	for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
	{
		m_pBtnSee[i]->EnableWindow ( false ) ;
		m_pBtnCarry[i]->EnableWindow ( false ) ;
		m_pImgFace[i]->EnableWindow ( false ) ;
		m_pStaName[i]->SetWindowText ( "" ) ;
		m_pStaPotency[i]->SetWindowText ( "" ) ;
		m_pStaName[i]->EnableWindow ( false ) ;
		m_pStaPotency[i]->EnableWindow ( false ) ;
		m_pImgBg[i]->EnableWindow ( false ) ;
	}
	m_StaTotal.SetWindowText ( "" ) ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
}

void CDlgExePeople::ArrangeRows()
{
	if ( !m_bCreated )
		return ;
	int nHeight = m_rcBg.bottom - m_rcBg.top ;
	int nOffsetY = 0 ;
	for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
	{
		int nIndex = i + m_nPage * EXEPEOPLE_ROWS - 1 ;
		if ( i != m_nSel )
		{
			m_pImgBg[i]->MoveImage ( m_rcBg.left, m_rcBg.top + nOffsetY, m_rcBg.right - m_rcBg.left, m_rcBg.bottom - m_rcBg.top, true ) ;
			m_pBtnSee[i]->MoveWindow ( m_rcSee.left, m_rcSee.top + nOffsetY, m_rcSee.right - m_rcSee.left, m_rcSee.bottom - m_rcSee.top, true ) ;
			m_pBtnCarry[i]->MoveWindow ( m_rcCarry.left, m_rcCarry.top + nOffsetY, m_rcCarry.right - m_rcCarry.left, m_rcCarry.bottom - m_rcCarry.top,
				true ) ;
			m_pImgFace[i]->MoveImage ( m_rcFace.left, m_rcFace.top + nOffsetY, m_rcFace.right - m_rcFace.left, m_rcFace.bottom - m_rcFace.top, true ) ;
			m_pStaName[i]->MoveWindow ( m_rcName.left, m_rcName.top + nOffsetY, m_rcName.right - m_rcName.left, m_rcName.bottom - m_rcName.top, true ) ;
			m_pStaPotency[i]->MoveWindow ( m_rcPotency.left, m_rcPotency.top + nOffsetY, m_rcPotency.right - m_rcPotency.left,
				m_rcPotency.bottom - m_rcPotency.top, true ) ;
			m_pBtnSee[i]->ChangeImage ( "Exesmallsee" ) ;
			m_pBtnCarry[i]->ChangeImage ( "Exesmallcarry" ) ;
			m_pImgBg[i]->SetBkID ( "NULL" ) ;
			if ( nIndex >= 0 )
			{
				m_pStaName[i]->SetFontColor ( 0xFFC69608 ) ;
				m_pStaPotency[i]->SetFontColor ( 0xFFC69608 ) ;
			}
			else
			{
				m_pStaName[0]->SetFontColor ( 0xFF00FF00 ) ;
				m_pStaPotency[0]->SetFontColor ( 0xFF00FF00 ) ;
			}
			nOffsetY += nHeight ;
		}
		else
		{
			m_pImgBg[i]->MoveImage ( m_rcBg.left, m_rcBg.top + nOffsetY, m_rcBg.right - m_rcBg.left, m_rcBg.bottom - m_rcBg.top + 10, true ) ;
			m_pBtnSee[i]->MoveWindow ( m_rcSee.left, m_rcSee.top + nOffsetY + 3, m_rcSee.right - m_rcSee.left, m_rcSee.bottom - m_rcSee.top, true ) ;
			m_pBtnCarry[i]->MoveWindow ( m_rcCarry.left, m_rcCarry.top + nOffsetY + 6, m_rcCarry.right - m_rcCarry.left,
				m_rcCarry.bottom - m_rcCarry.top, true ) ;
			m_pImgFace[i]->MoveImage ( m_rcFace.left, m_rcFace.top + nOffsetY, m_rcFace.right - m_rcFace.left + 10, m_rcFace.bottom - m_rcFace.top + 10,
				true ) ;
			m_pStaName[i]->MoveWindow ( m_rcName.left + 3, m_rcName.top + nOffsetY, m_rcName.right - m_rcName.left, m_rcName.bottom - m_rcName.top,
				true ) ;
			m_pStaPotency[i]->MoveWindow ( m_rcPotency.left + 3, m_rcPotency.top + nOffsetY, m_rcPotency.right - m_rcPotency.left,
				m_rcPotency.bottom - m_rcPotency.top, true ) ;
			m_pBtnSee[i]->ChangeImage ( "Exesee" ) ;
			m_pBtnCarry[i]->ChangeImage ( "Execarry" ) ;
			m_pImgBg[i]->SetBkID ( "Exebignaname" ) ;
			m_pImgBg[i]->SetBkOffset ( 7, 7 ) ;
			if ( nIndex >= 0 )
			{
				m_pStaName[i]->SetFontColor ( 0xFFFFFFFF ) ;
				m_pStaPotency[i]->SetFontColor ( 0xFFFFFFFF ) ;
			}
			else
			{
				m_pStaName[0]->SetFontColor ( 0xFF00FF00 ) ;
				m_pStaPotency[0]->SetFontColor ( 0xFF00FF00 ) ;
			}
			nOffsetY += nHeight + 10 ;
		}
	}
}

LRESULT CDlgExePeople::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 1 )
		{
			this->FillRows () ;
			this->ArrangeRows () ;
		}
		else
		{
			m_nSel = -1 ;
			m_nPage = 0 ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgExePeople::FillRows()
{
	this->ClearRows () ;
	for ( int i = 0; i < EXEPEOPLE_ROWS; i++ )
	{
		int nIndex = i + m_nPage * EXEPEOPLE_ROWS - 1 ;
		if ( nIndex < 0 )
		{
			m_pImgFace[0]->InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true, 0xFF ) ;
			m_pStaName[0]->SetWindowText ( g_objHero.GetName () ) ;
			char szText[256] = "" ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127712 ), g_objHero.GetLevTotal () ) ;
			m_pStaPotency[0]->SetWindowText ( szText ) ;
			m_pImgFace[0]->EnableWindow ( true ) ;
			m_pStaName[0]->EnableWindow ( true ) ;
			m_pStaPotency[0]->EnableWindow ( true ) ;
			m_pImgBg[i]->EnableWindow ( true ) ;
		}
		else
		{
			FEATUREHUB_ENTRY384* pEntry = FeatureHubQuery ()->GetEntry384ByIndex ( nIndex ) ;
			if ( pEntry != NULL )
			{
				m_pImgFace[i]->InsertImage ( NULL, pEntry->dwData1C, pEntry->dwData18, true, 0xFF ) ;
				m_pStaName[i]->SetWindowText ( pEntry->strName.c_str () ) ;
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127712 ), pEntry->nData14 ) ;
				m_pStaPotency[i]->SetWindowText ( szText ) ;
				m_pImgFace[i]->EnableWindow ( true ) ;
				m_pStaName[i]->EnableWindow ( true ) ;
				m_pStaPotency[i]->EnableWindow ( true ) ;
				m_pImgBg[i]->EnableWindow ( true ) ;
				m_pBtnSee[i]->EnableWindow ( true ) ;
				m_pBtnCarry[i]->EnableWindow ( true ) ;
			}
		}
	}
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127713 ), FeatureHubQuery ()->GetData398 () ) ;
	m_StaTotal.SetWindowText ( szText ) ;
	int nPages = ( ( int )FeatureHubQuery ()->GetData398 () - 1 ) / EXEPEOPLE_ROWS + 1 ;
	sprintf ( szText, "%d/%d", m_nPage + 1, nPages ) ;
	m_StaPage.SetWindowText ( szText ) ;
}

void CDlgExePeople::OnBtnPageR()
{
	int nPages = ( ( int )FeatureHubQuery ()->GetData398 () - 1 ) / EXEPEOPLE_ROWS + 1 ;
	if ( m_nPage < nPages - 1 )
	{
		m_nSel = -1 ;
		m_nPage++ ;
		FeatureHubQuery ()->SendNameF2 ( m_nPage + 1 ) ;
	}
}

void CDlgExePeople::OnBtnPageL()
{
	if ( m_nPage > 0 )
	{
		m_nSel = -1 ;
		m_nPage-- ;
		FeatureHubQuery ()->SendNameF2 ( m_nPage + 1 ) ;
	}
}

void CDlgExePeople::SeePlayer(OBJID idPlayer)
{
	if ( idPlayer == 0 )
		return ;
	g_idViewPlayer = idPlayer ;
	SAFE_DELETE ( g_pViewPlayer ) ;
	if ( !g_objHero.m_objPlayerDummy.LockDummy ( idPlayer, 0, 0 ) )
		g_objHero.SendAction266D ( idPlayer ) ;
}

void CDlgExePeople::CarryToPlayer(OBJID idPlayer)
{
	if ( FeatureHubQuery ()->GetData394 () > 0 )
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x2C4, idPlayer ) ;
	else
		FeatureHubQuery ()->SendNameF4 ( idPlayer ) ;
}

void CDlgExePeople::GetSelName(char* pszName)
{
	strcpy ( pszName, m_szName ) ;
}

void CDlgExePeople::OnBtnClose()
{
	this->EnableWindow(false);
}
