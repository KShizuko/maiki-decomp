#include "stdafx.h"
#include "myshell.h"
#include "DlgVipLottery.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "Instruct.h"
#include "Item.h"
#include "3DGameMap.h"
#include "MyGameDataImp.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

extern CMyShellDlg*	gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgVipLottery::CDlgVipLottery(CWnd* pParent )
	: CMyDialog(CDlgVipLottery::IDD, pParent)
{
	m_nCol = -1 ;
	m_nLine = -1 ;
	m_dwPrizeDelay = 0 ;
	m_nData4B78 = 0 ;
	m_nData4B7C = 0 ;
	m_nChance = 0 ;
	m_dwPrizeTime = 0 ;
	m_nRollRound = 0 ;
	m_dwRollTime = 2000 ;
	m_bTaken = false ;
	m_dwData4BA4 = 0 ;
	m_setMove.clear () ;
	m_pBtnBox[0][0] = &m_BtnBox1 ;
	m_pBtnBox[0][1] = &m_BtnBox2 ;
	m_pBtnBox[0][2] = &m_BtnBox3 ;
	m_pBtnBox[1][0] = &m_BtnBox4 ;
	m_pBtnBox[1][1] = &m_BtnBox5 ;
	m_pBtnBox[1][2] = &m_BtnBox6 ;
	m_pBtnBox[2][0] = &m_BtnBox7 ;
	m_pBtnBox[2][1] = &m_BtnBox8 ;
	m_pBtnBox[2][2] = &m_BtnBox9 ;
	m_pBtnBox[3][0] = &m_BtnBox10 ;
	m_pBtnBox[3][1] = &m_BtnBox11 ;
	m_pBtnBox[3][2] = &m_BtnBox12 ;
	m_pBtnBox[4][0] = &m_BtnBox13 ;
	m_pBtnBox[4][1] = &m_BtnBox14 ;
	m_pBtnBox[4][2] = &m_BtnBox15 ;
	m_nState = -1 ;
	memset ( m_szBoxAni, 0, sizeof ( m_szBoxAni ) ) ;
	memset ( m_szNewBoxEffect, 0, sizeof ( m_szNewBoxEffect ) ) ;
	memset ( m_szRollEffect, 0, sizeof ( m_szRollEffect ) ) ;
}


void CDlgVipLottery::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3245, m_BtnX);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 3415, m_StaPrizeName);
	DDX_Control(pDX, 1446, m_StaEmoney);
	DDX_Control(pDX, 2236, m_ImgChance);
	DDX_Control(pDX, 3414, m_StaTip);
	DDX_Control(pDX, 3413, m_StaChance);
	DDX_Control(pDX, 2237, m_ImgPrize);
	DDX_Control(pDX, 3412, m_BtnBox15);
	DDX_Control(pDX, 3411, m_BtnBox14);
	DDX_Control(pDX, 3410, m_BtnBox13);
	DDX_Control(pDX, 3409, m_BtnBox12);
	DDX_Control(pDX, 3408, m_BtnBox11);
	DDX_Control(pDX, 3407, m_BtnBox10);
	DDX_Control(pDX, 3406, m_BtnBox9);
	DDX_Control(pDX, 3405, m_BtnBox8);
	DDX_Control(pDX, 3404, m_BtnBox7);
	DDX_Control(pDX, 3403, m_BtnBox6);
	DDX_Control(pDX, 3402, m_BtnBox5);
	DDX_Control(pDX, 3401, m_BtnBox4);
	DDX_Control(pDX, 3400, m_BtnBox3);
	DDX_Control(pDX, 3399, m_BtnBox2);
	DDX_Control(pDX, 3398, m_BtnBox1);
	DDX_Control(pDX, 2235, m_BtnReturn);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgVipLottery, CMyDialog)
	ON_BN_CLICKED(2235, OnBtnReturn)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_MOVE()
	ON_WM_TIMER()
	ON_BN_CLICKED(3245, OnBtnX)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

BOOL CDlgVipLottery::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnX.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgPrize.IsWindowEnabled () )
			m_ImgPrize.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < LOTTERY_COL_AMOUNT; i++ )
			for ( int j = 0; j < LOTTERY_LINE_AMOUNT; j++ )
			{
				if ( i == m_nCol && j == m_nLine )
					continue ;
				m_pBtnBox[i][j]->Show ( m_Pnt.x, m_Pnt.y ) ;
			}
		m_StaPrizeName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgChance.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaChance.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaTip.IsWindowEnabled () )
			m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		this->ShowChance () ;
		this->ShowLamp () ;
		this->ShowNewBox () ;
		this->ShowFocus () ;
		this->ProcessMove () ;
	}
	return true ;
}

LRESULT CDlgVipLottery::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nState = LOTTERY_STATE_WAIT ;
			m_objLamp.Clear () ;
			m_objLamp.Add ( "lottery_tip1", false, 0, 0, false ) ;
			m_objFocus.Clear () ;
			m_setMove.clear () ;
			m_StaTip.SetWindowText ( NULL ) ;
			m_ImgPrize.RemoveImage () ;
			m_nCol = -1 ;
			m_nLine = -1 ;
			m_ImgPrize.EnableWindow ( false ) ;
		}
		else
			::KillTimer ( m_hWnd, 2008 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgVipLottery::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	CRect rcShell = rect ;
	gpDlgShell->ScreenToClient ( rcShell ) ;
	strcpy ( m_szBoxAni[0], "VIPRedBtn" ) ;
	strcpy ( m_szBoxAni[1], "VIPBrownBtn" ) ;
	strcpy ( m_szBoxAni[2], "VIPGreenBtn" ) ;
	strcpy ( m_szBoxAni[3], "VIPYellowBtn" ) ;
	strcpy ( m_szBoxAni[4], "VIPPurpleBtn" ) ;
	strcpy ( m_szNewBoxEffect[0], "lottery_newbutton2" ) ;
	strcpy ( m_szNewBoxEffect[1], "lottery_newbutton5" ) ;
	strcpy ( m_szNewBoxEffect[2], "lottery_newbutton4" ) ;
	strcpy ( m_szNewBoxEffect[3], "lottery_newbutton1" ) ;
	strcpy ( m_szNewBoxEffect[4], "lottery_newbutton3" ) ;
	strcpy ( m_szRollEffect[0], "roll1_2" ) ;
	strcpy ( m_szRollEffect[1], "roll1_5" ) ;
	strcpy ( m_szRollEffect[2], "roll1_4" ) ;
	strcpy ( m_szRollEffect[3], "roll1_1" ) ;
	strcpy ( m_szRollEffect[4], "roll1_3" ) ;
	for ( int i = 0; i < LOTTERY_COL_AMOUNT; i++ )
	{
		char szAni[256] = "" ;
		strcpy ( szAni, m_szBoxAni[i] ) ;
		for ( int j = 0; j < LOTTERY_LINE_AMOUNT; j++ )
			m_pBtnBox[i][j]->Init ( rect.left, rect.top, szAni, 0, 0, "NULL", 2 ) ;
	}
	m_StaChance.Init ( rect.left, rect.top, 3 ) ;
	m_StaTip.Init ( rect.left, rect.top, 3 ) ;
	m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 161636 ) ) ;
	m_StaPrizeName.Init ( rect.left, rect.top, 3 ) ;
	m_StaPrizeName.SetFontName ( 1 ) ;
	char szText[256] = "" ;
	sprintf ( szText, "%d", LOTTERY_PRICE ) ;
	m_StaEmoney.Init ( rect.left, rect.top, 3 ) ;
	m_StaEmoney.SetWindowText ( szText ) ;
	m_StaEmoney.SetFontColor ( 0xFF0000 ) ;
	m_ImgPrize.Init ( rect.left, rect.top, NULL, BOOTHITEM_IMAGE ) ;
	m_ImgPrize.SetBkOffset ( 0, 1 ) ;
	m_ImgPrize.SetItemPos ( 236 ) ;
	m_ImgChance.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "VIPReturnBtn", 0, 0, "NULL", 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "VIPCloseBtn", 0, 0, "NULL", 2 ) ;
	m_BtnX.Init ( rect.left, rect.top, "kni_but_x", 0, 0, "NULL", 2 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "kni_but_bz", 0, 0, "NULL", 2 ) ;
	m_ptMiddle.x = strtol ( GameDataSetQuery()->GetStr ( 161640 ), NULL, 10 ) ;
	m_ptMiddle.y = strtol ( GameDataSetQuery()->GetStr ( 161641 ), NULL, 10 ) ;
	m_ptBag.x = strtol ( GameDataSetQuery()->GetStr ( 161642 ), NULL, 10 ) ;
	m_ptBag.y = strtol ( GameDataSetQuery()->GetStr ( 161643 ), NULL, 10 ) ;
	m_ptLamp.x = strtol ( GameDataSetQuery()->GetStr ( 161645 ), NULL, 10 ) ;
	m_ptLamp.y = strtol ( GameDataSetQuery()->GetStr ( 161646 ), NULL, 10 ) ;
	CRect rcChance ;
	::GetWindowRect ( m_StaChance.m_hWnd, rcChance ) ;
	gpDlgShell->ScreenToClient ( rcChance ) ;
	m_ptChance.x = rcChance.left ;
	m_ptChance.y = rcChance.top ;
	m_nData4B78 = strtol ( GameDataSetQuery()->GetStr ( 161648 ), NULL, 10 ) ;
	m_nData4B7C = strtol ( GameDataSetQuery()->GetStr ( 161647 ), NULL, 10 ) ;
	m_dwRollDelay = strtol ( GameDataSetQuery()->GetStr ( 161651 ), NULL, 10 ) ;
	m_dwPrizeDelay = strtol ( GameDataSetQuery()->GetStr ( 161660 ), NULL, 10 ) ;
	m_ptRollEnd.x = strtol ( GameDataSetQuery()->GetStr ( 161649 ), NULL, 10 ) ;
	m_ptRollEnd.y = strtol ( GameDataSetQuery()->GetStr ( 161650 ), NULL, 10 ) ;
	m_dwBoxTime = strtol ( GameDataSetQuery()->GetStr ( 161644 ), NULL, 10 ) ;
	m_dwRollTime = strtol ( GameDataSetQuery()->GetStr ( 161654 ), NULL, 10 ) ;
	m_dwPrizeTime = strtol ( GameDataSetQuery()->GetStr ( 161661 ), NULL, 10 ) ;
	m_nRollRound = strtol ( GameDataSetQuery()->GetStr ( 161663 ), NULL, 10 ) ;
	m_strBg = "VIPAwardBG" ;
	return TRUE;
}

void CDlgVipLottery::ClearInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaTip.EnableWindow ( false ) ;
	m_StaChance.SetWindowText ( NULL ) ;
	m_StaPrizeName.SetWindowText ( NULL ) ;
	m_ImgPrize.RemoveImage () ;
	m_ImgPrize.EnableWindow ( false ) ;
}

void CDlgVipLottery::SetInfo()
{
	this->ClearInfo () ;
	m_nChance = g_objHero.QueryInstruct ()->GetLotteryLeft () ;
	if ( m_nChance <= 0 )
	{
		m_ImgChance.InsertImage ( "VIPAwardUseUp" ) ;
		m_objLamp.Clear () ;
	}
	else
		m_ImgChance.InsertImage ( "VIPAwardMore" ) ;
}

void CDlgVipLottery::RefreshChance()
{
	m_nChance = g_objHero.QueryInstruct ()->GetLotteryLeft () ;
	if ( m_nChance <= 0 )
	{
		m_ImgChance.InsertImage ( "VIPAwardUseUp" ) ;
		m_objLamp.Clear () ;
	}
	else
		m_ImgChance.InsertImage ( "VIPAwardMore" ) ;
}

void CDlgVipLottery::SetPrize(OBJID idPrize)
{
	if ( m_nState == LOTTERY_STATE_ASKED )
	{
		m_idPrize = idPrize ;
		this->StartBox () ;
	}
}

void CDlgVipLottery::StopRoll()
{
	this->SetInfo () ;
	if ( m_idPrize == 0 )
		return ;
	m_nState = LOTTERY_STATE_PRIZE ;
	m_bTaken = false ;
	m_StaTip.EnableWindow ( true ) ;
	char szItem[64] = "" ;
	sprintf ( szItem, "Item%u", m_idPrize ) ;
	m_ImgPrize.InsertImage ( szItem, 0, 0, true, 0xFF ) ;
	m_ImgPrize.EnableWindow ( true ) ;
	ItemTypeInfo infoType ;
	if ( CItem::s_ItemData.GetItemTypeInfo ( m_idPrize, infoType ) )
		m_StaPrizeName.SetWindowText ( infoType.szName.GetString () ) ;
	this->RemoveMove ( LOTTERY_MOVE_ROLL ) ;
	this->AddMove ( LOTTERY_MOVE_PRIZE, m_idPrize, m_ptMiddle.x, m_ptMiddle.y, m_ptBag.x, m_ptBag.y, m_dwPrizeDelay, m_dwPrizeTime ) ;
	m_objLamp.Add ( "lottery_end1", false, 0, 0, false ) ;
	std::string strEffect = *FeatureHubQuery ()->GetStr4B8 () ;
	if ( strEffect.size () > 0 )
	{
		m_objLamp.Add ( strEffect.c_str (), false, 0, 0, false ) ;
		FeatureHubQuery ()->SetStr4B8 ( "" ) ;
	}
}

BOOL CDlgVipLottery::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_MOUSEMOVE && !m_ImgPrize.IsMouseFocus () )
	{
		if ( m_nState != LOTTERY_STATE_WAIT )
			return TRUE ;
		for ( int i = 0; i < LOTTERY_COL_AMOUNT; i++ )
			for ( int j = 0; j < LOTTERY_LINE_AMOUNT; j++ )
				if ( m_pBtnBox[i][j]->IsMouseFocus () )
				{
					CRect rcBtn ;
					::GetWindowRect ( m_pBtnBox[i][j]->m_hWnd, rcBtn ) ;
					gpDlgShell->ScreenToClient ( rcBtn ) ;
					m_ptFocus.x = rcBtn.left ;
					m_ptFocus.y = rcBtn.top ;
					if ( !m_objFocus.TestEffect ( "lottery_button" ) )
						m_objFocus.Add ( "lottery_button", false, 0, 0, false ) ;
					return CMyDialog::PreTranslateMessage(pMsg);
				}
		if ( m_objFocus.TestEffect ( "lottery_button" ) )
			m_objFocus.Clear () ;
		return CMyDialog::PreTranslateMessage(pMsg);
	}
	if ( pMsg->message == WM_LBUTTONUP && m_nState == LOTTERY_STATE_WAIT )
	{
		for ( int i = 0; i < LOTTERY_COL_AMOUNT; i++ )
			for ( int j = 0; j < LOTTERY_LINE_AMOUNT; j++ )
			{
				if ( !m_pBtnBox[i][j]->IsMouseFocus () )
					continue ;
				if ( g_objHero.QueryInstruct ()->GetLotteryLeft () <= 0 )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 161638 ) ;
					m_pBtnBox[i][j]->SetCurFrame ( 0 ) ;
					return CMyDialog::PreTranslateMessage(pMsg);
				}
				if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < 1 )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 161627 ) ;
					m_pBtnBox[i][j]->SetCurFrame ( 0 ) ;
					return CMyDialog::PreTranslateMessage(pMsg);
				}
				if ( g_objHero.GetEmoney () < ( DWORD )LOTTERY_PRICE )
				{
					::PostCmd ( ::CMD_NORMAL + 197, 161628 ) ;
					m_pBtnBox[i][j]->SetCurFrame ( 0 ) ;
					return CMyDialog::PreTranslateMessage(pMsg);
				}
				CRect rcBtn ;
				::GetWindowRect ( m_pBtnBox[i][j]->m_hWnd, rcBtn ) ;
				gpDlgShell->ScreenToClient ( rcBtn ) ;
				m_ptBox.x = rcBtn.left ;
				m_ptBox.y = rcBtn.top ;
				m_nCol = i ;
				m_nLine = j ;
				BYTE btData0 = 0 ;
				BYTE btData1 = 0 ;
				MyGameDataImpQuery ()->GetMoonBox ( m_nCol + 1, m_nLine + 1, &btData0, &btData1 ) ;
				FeatureHubQuery ()->SendLotteryPick ( btData0, btData1 ) ;
				m_nState = LOTTERY_STATE_ASKED ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgVipLottery::ShowLamp()
{
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( m_ptLamp.x, m_ptLamp.y, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objLamp.Process () ;
	m_objLamp.Show ( nBgX, nBgY, NULL ) ;
}

void CDlgVipLottery::ShowNewBox()
{
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( m_ptNewBox.x, m_ptNewBox.y, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objNewBox.Process () ;
	m_objNewBox.Show ( nBgX, nBgY, NULL ) ;
}

void CDlgVipLottery::ShowFocus()
{
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( m_ptFocus.x, m_ptFocus.y, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objFocus.Process () ;
	m_objFocus.Show ( nBgX, nBgY, NULL ) ;
}

void CDlgVipLottery::OnBtnReturn()
{
	CDlgVipLottery::GetParent ()->PostMessage ( WM_MY_MESSAGE, 732, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgVipLottery::AddMove(int nType, OBJID idItem, int nX0, int nY0, int nX1, int nY1, DWORD dwDelay, DWORD dwTime)
{
	switch ( nType )
	{
	case LOTTERY_MOVE_BOX:
	case LOTTERY_MOVE_PRIZE:
		{
			LOTTERY_MOVE stMove ;
			LotterySetMove ( stMove, nType, idItem, nX0, nY0, nX1, nY1, dwDelay, dwTime ) ;
			m_setMove.push_back ( stMove ) ;
		}
		break ;
	case LOTTERY_MOVE_ROLL:
		{
			std::deque<DWORD> setItem ;
			if ( !this->IsBoxPicked () )
				return ;
			if ( !MyGameDataImpQuery ()->GetMoonBoxItem ( m_nCol + 1, m_nLine + 1, setItem ) )
				return ;
			std::deque<DWORD> setRoll ;
			this->MakeRoll ( setItem, setRoll, m_nRollRound * 4 ) ;
			float fSpeed = 0 ;
			float fAdd = 0 ;
			for ( DWORD i = 0; i < setRoll.size (); i++ )
			{
				LOTTERY_MOVE stMove ;
				stMove.nType = LOTTERY_MOVE_ROLL ;
				stMove.idItem = setRoll[i] ;
				stMove.nX0 = nX0 ;
				stMove.nY0 = nY0 ;
				stMove.nX1 = nX1 ;
				stMove.nY1 = nY1 ;
				stMove.dwDelay = dwDelay ;
				stMove.dwTime = dwTime ;
				if ( i == 0 )
					LotteryRollSpeed ( m_nRollRound, m_dwRollTime, fSpeed, fAdd ) ;
				stMove.fSpeedX = fSpeed ;
				stMove.fSpeedY = 0 ;
				stMove.fAddX = fAdd ;
				stMove.fShrink = 1.0f ;
				m_setMove.push_back ( stMove ) ;
			}
		}
		break ;
	}
}

void CDlgVipLottery::ProcessMove()
{
	if ( m_setMove.size () == 0 )
		return ;
	DWORD dwRoll = ( DWORD )-1 ;
	DWORD dwPass = 0 ;
	int nRollX = 0 ;
	DWORD dwMove = 0 ;
	BOOL bRoll = false ;
	for ( DWORD i = 0; i < m_setMove.size (); i++ )
	{
		CPoint pnt ( 0, 0 ) ;
		LOTTERY_MOVE& stMove = m_setMove[i] ;
		if ( stMove.nType != LOTTERY_MOVE_ROLL && stMove.dwStart == 0 )
			stMove.dwStart = ::TimeGet () ;
		else if ( stMove.nType == LOTTERY_MOVE_ROLL && stMove.dwStart == 0 )
			this->StartRoll () ;
		if ( stMove.nType != LOTTERY_MOVE_ROLL )
			dwPass = ::TimeGet () - stMove.dwStart ;
		else
			dwRoll = ::TimeGet () - stMove.dwStart ;
		switch ( stMove.nType )
		{
		case LOTTERY_MOVE_BOX:
		case LOTTERY_MOVE_PRIZE:
			if ( dwPass > stMove.dwDelay && dwPass <= stMove.dwDelay + stMove.dwTime )
			{
				dwMove = dwPass - stMove.dwDelay ;
				if ( stMove.nType == LOTTERY_MOVE_PRIZE && !m_bTaken && !this->TakePrize () )
					continue ;
				pnt = LotteryMovePoint ( stMove, dwMove ) ;
				this->LimitPoint ( &stMove, &pnt ) ;
				if ( !this->ShowMove ( &stMove, &pnt, dwMove ) )
					continue ;
			}
			else if ( dwPass > stMove.dwDelay + stMove.dwTime )
			{
				if ( stMove.nType == LOTTERY_MOVE_BOX )
				{
					m_nState = LOTTERY_STATE_ROLL ;
					this->RemoveMove ( LOTTERY_MOVE_BOX ) ;
					m_objLamp.Clear () ;
					m_objLamp.Add ( m_szRollEffect[m_nCol], false, 0, 0, false ) ;
					m_objLamp.Add ( "lottery_roll2", false, 0, 0, false ) ;
					this->AddMove ( LOTTERY_MOVE_ROLL, 0, m_ptMiddle.x, m_ptMiddle.y, m_ptRollEnd.x, m_ptRollEnd.y, m_dwRollDelay, m_dwRollTime ) ;
					return ;
				}
				else if ( stMove.nType == LOTTERY_MOVE_PRIZE )
					this->RemoveMove ( LOTTERY_MOVE_PRIZE ) ;
			}
			break ;
		case LOTTERY_MOVE_ROLL:
			dwMove = dwRoll - stMove.dwDelay ;
			if ( dwRoll > stMove.dwDelay )
			{
				if ( i == 0 )
				{
					pnt.x = LotteryRollX ( stMove, dwMove ) ;
					nRollX = pnt.x ;
				}
				else
					pnt.x = i * LOTTERY_ITEM_WIDTH + nRollX ;
				pnt.y = stMove.nY0 ;
				if ( !this->IsInRoll ( pnt.x, pnt.y, &stMove ) )
					continue ;
				if ( !this->ShowMove ( &stMove, &pnt, dwMove ) )
					continue ;
				if ( !bRoll )
					bRoll = true ;
			}
			break ;
		}
		if ( bRoll && this->IsRollOver ( dwMove ) )
		{
			dwRoll = ( DWORD )-1 ;
			this->StopRoll () ;
		}
	}
}

BOOL CDlgVipLottery::IsRollOver(DWORD dwTime)
{
	for ( std::deque<LOTTERY_MOVE>::iterator it = m_setMove.begin (); it != m_setMove.end (); ++it )
	{
		if ( ( *it ).nType == LOTTERY_MOVE_ROLL )
			return LotteryIsRollOver ( *it, dwTime ) ;
	}
	return false ;
}

char* CDlgVipLottery::GetItemAni(OBJID idItem)
{
	static char s_szItem[256] ;
	memset ( s_szItem, 0, sizeof ( s_szItem ) ) ;
	sprintf ( s_szItem, "Item%u", idItem ) ;
	return s_szItem ;
}

void CDlgVipLottery::ShowChance()
{
	if ( m_nChance <= 0 )
		return ;
	int nX = m_ptChance.x ;
	int nY = m_ptChance.y ;
	char szNum[128] = "" ;
	sprintf ( szNum, "%d", m_nChance ) ;
	char szAni[10][128] = { "Fam-SeisNum0", "Fam-SeisNum1", "Fam-SeisNum2", "Fam-SeisNum3", "Fam-SeisNum4",
		"Fam-SeisNum5", "Fam-SeisNum6", "Fam-SeisNum7", "Fam-SeisNum8", "Fam-SeisNum9" } ;
	for ( DWORD i = 0; i < strlen ( szNum ); i++ )
	{
		int nNum = szNum[i] - '0' ;
		if ( nNum < 0 || nNum >= 10 )
			continue ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szAni[nNum], EXIGENCE_IMMEDIATE ) ;
		if ( pAni != NULL )
		{
			pAni->Show ( 0, nX, nY ) ;
			nX += 8 ;
		}
	}
}

void CDlgVipLottery::OnMove(int x, int y)
{
	CMyDialog::OnMove(x, y);

	m_ptLamp.x += x ;
	m_ptLamp.y += y ;
	m_ptRollEnd.x += x ;
	m_ptRollEnd.y += y ;
	m_ptMiddle.x += x ;
	m_ptMiddle.y += y ;
	m_ptChance.x += x ;
	m_ptChance.y += y ;
}

void CDlgVipLottery::EnableBox(BOOL bEnable)
{
	for ( int i = 0; i < LOTTERY_COL_AMOUNT; i++ )
		for ( int j = 0; j < LOTTERY_LINE_AMOUNT; j++ )
			m_pBtnBox[i][j]->EnableWindow ( bEnable ) ;
}

void CDlgVipLottery::RemoveMove(int nType)
{
	std::deque<LOTTERY_MOVE>::iterator it = m_setMove.begin () ;
	while ( it != m_setMove.end () )
	{
		if ( ( *it ).nType == nType )
			it = m_setMove.erase ( it ) ;
		else
			++it ;
	}
}

BOOL CDlgVipLottery::IsBoxPicked()
{
	return m_nCol > -1 && m_nCol < 5 && m_nLine > -1 && m_nLine < 5 ;
}

BOOL CDlgVipLottery::TakePrize()
{
	FeatureHubQuery ()->ReleaseItem () ;
	m_bTaken = true ;
	m_objLamp.Clear () ;
	if ( m_nChance > 0 )
		m_objLamp.Add ( "lottery_tip1", false, 0, 0, false ) ;
	gpDlgShell->m_DlgMain.AddLotteryEffect () ;
	if ( !this->IsBoxPicked () )
		return false ;
	CRect rcBtn ;
	::GetWindowRect ( m_pBtnBox[m_nCol][m_nLine]->m_hWnd, rcBtn ) ;
	gpDlgShell->ScreenToClient ( rcBtn ) ;
	m_ptNewBox.x = rcBtn.left ;
	m_ptNewBox.y = rcBtn.top ;
	m_objNewBox.Add ( m_szNewBoxEffect[m_nCol], false, 0, 0, false ) ;
	m_StaChance.SetWindowText ( NULL ) ;
	m_StaTip.EnableWindow ( false ) ;
	m_ImgPrize.RemoveImage () ;
	m_StaPrizeName.SetWindowText ( NULL ) ;
	this->EnableBox ( true ) ;
	m_nState = LOTTERY_STATE_WAIT ;
	m_nCol = -1 ;
	m_nLine = -1 ;
	return true ;
}

BOOL CDlgVipLottery::ShowMove(LOTTERY_MOVE* pMove, CPoint* pPnt, DWORD dwTime)
{
	IAni* pAni = NULL ;
	switch ( pMove->nType )
	{
	case LOTTERY_MOVE_BOX:
		if ( m_nCol > -1 && m_nCol < LOTTERY_COL_AMOUNT )
		{
			char szAni[256] = "" ;
			strncpy ( szAni, m_szBoxAni[pMove->idItem], 255 ) ;
			pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szAni, EXIGENCE_IMMEDIATE ) ;
		}
		break ;
	case LOTTERY_MOVE_ROLL:
	case LOTTERY_MOVE_PRIZE:
		pAni = GameDataSetQuery()->GetDataAni ( "ani/ItemMinIcon.Ani", this->GetItemAni ( pMove->idItem ), EXIGENCE_IMMEDIATE ) ;
		break ;
	}
	if ( pAni == NULL )
		return false ;
	CRect rcSrc ( 0, 0, LOTTERY_ITEM_WIDTH, LOTTERY_ITEM_WIDTH ) ;
	if ( pMove->nType == LOTTERY_MOVE_BOX || pMove->nType == LOTTERY_MOVE_ROLL )
		pAni->Show ( 0, pPnt->x, pPnt->y ) ;
	else
	{
		int nSize = LotterySize ( *pMove, dwTime ) ;
		pAni->ShowEx ( 0, pPnt->x, pPnt->y, rcSrc, nSize, nSize ) ;
	}
	return true ;
}

BOOL CDlgVipLottery::IsInRoll(int nX, int nY, LOTTERY_MOVE* pMove)
{
	return nX >= pMove->nX1 && nX <= pMove->nX0 ;
}

void CDlgVipLottery::LimitPoint(LOTTERY_MOVE* pMove, CPoint* pPnt)
{
	LotteryLimitPoint ( *pMove, *pPnt ) ;
}

void CDlgVipLottery::StartBox()
{
	this->AddMove ( LOTTERY_MOVE_BOX, m_nCol, m_ptBox.x, m_ptBox.y, m_ptMiddle.x, m_ptMiddle.y, 0, m_dwBoxTime ) ;
	m_pBtnBox[m_nCol][m_nLine]->EnableWindow ( false ) ;
	m_nState = LOTTERY_STATE_BOX ;
	this->EnableBox ( false ) ;
}

BOOL CDlgVipLottery::MakeRoll(std::deque<DWORD>& setItem, std::deque<DWORD>& setRoll, int nNum)
{
	LotteryMakeRoll ( setItem, setRoll, nNum, m_idPrize ) ;
	return true ;
}

void CDlgVipLottery::StartRoll()
{
	for ( DWORD i = 0; i < m_setMove.size (); i++ )
	{
		if ( m_setMove[i].nType == LOTTERY_MOVE_ROLL )
			m_setMove[i].dwStart = ::TimeGet () ;
	}
}

void CDlgVipLottery::OnTimer(UINT_PTR nIDEvent)
{
	CMyDialog::OnTimer(nIDEvent);
}

void CDlgVipLottery::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgVipLottery::OnBtnX()
{
	EnableWindow ( false ) ;
}

void CDlgVipLottery::OnBtnHelp()
{
}
