#include "stdafx.h"
#include "myshell.h"
#include "DlgPigeonQueue.h"

#include "Hero.h"
#include "GameMsg.h"
#include "BaseFunc.h"
#include "FontScale.h"
#include "GameDataSetProvisional.h"
#include "FeatureHub.h"
#include "MyShellDlg.h"
#include "MenuTalk.h"

#include <string>
#include <vector>
#include "SayHello.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	PGQ_URGENT_BROADCAST	= 0xE8 ;
const int	PGQ_URGENT_AD			= 0x103 ;
const int	PGQ_CLOSE_AD			= 0x108 ;
const int	PGQ_TALK_TO				= 0x257 ;
const int	PGQ_REFRESH_THIRD		= 0x141 ;

CDlgPigeonQueue::CDlgPigeonQueue(CWnd* pParent )
	: CMyDialog(CDlgPigeonQueue::IDD, pParent)
{
	m_btAdNo = 0 ;
	m_dw118 = 0 ;
	m_dwData1BC = 0 ;
	m_btMode = 0 ;
	m_btState = 0 ;
	for ( int i = 0; i < 20; i++ )
	{
		m_pBtnUrgent[i] = NULL ;
		m_pStaRow[i] = NULL ;
	}
	for ( int n = 0; n < 10; n++ )
		m_pBtnContact[n] = NULL ;
	m_usPage = 0 ;
	m_usUrgentRow = 0 ;
	m_dwResetOnPage = 0 ;
	m_bHaveList = 0 ;
}


void CDlgPigeonQueue::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2299, m_StaVipFree);
	DDX_Control(pDX, 1484, m_BtnDown2);
	DDX_Control(pDX, 1483, m_BtnUp2);
	DDX_Control(pDX, 2298, m_StaAnnounced);
	DDX_Control(pDX, 1143, m_BtnContact9);
	DDX_Control(pDX, 1142, m_BtnContact8);
	DDX_Control(pDX, 1141, m_BtnContact7);
	DDX_Control(pDX, 1140, m_BtnContact6);
	DDX_Control(pDX, 1139, m_BtnContact5);
	DDX_Control(pDX, 1138, m_BtnContact4);
	DDX_Control(pDX, 1137, m_BtnContact3);
	DDX_Control(pDX, 1136, m_BtnContact2);
	DDX_Control(pDX, 1135, m_BtnContact1);
	DDX_Control(pDX, 1134, m_BtnContact0);
	DDX_Control(pDX, 1479, m_ChkAdQueue);
	DDX_Control(pDX, 1480, m_ChkMyAd);
	DDX_Control(pDX, 1481, m_ChkAdPublish);
	DDX_Control(pDX, 1482, m_ChkMyPublish);
	DDX_Control(pDX, 2297, m_StaNoMsg);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 2285, m_Sta2285);
	DDX_Control(pDX, 2284, m_Sta2284);
	DDX_Control(pDX, 2283, m_Sta2283);
	DDX_Control(pDX, 2282, m_Sta2282);
	DDX_Control(pDX, 2281, m_Sta2281);
	DDX_Control(pDX, 2280, m_Sta2280);
	DDX_Control(pDX, 2279, m_Sta2279);
	DDX_Control(pDX, 2296, m_Sta2296);
	DDX_Control(pDX, 2278, m_Sta2278);
	DDX_Control(pDX, 2295, m_Sta2295);
	DDX_Control(pDX, 2294, m_Sta2294);
	DDX_Control(pDX, 2293, m_Sta2293);
	DDX_Control(pDX, 2292, m_Sta2292);
	DDX_Control(pDX, 2291, m_Sta2291);
	DDX_Control(pDX, 2290, m_Sta2290);
	DDX_Control(pDX, 2289, m_Sta2289);
	DDX_Control(pDX, 2288, m_Sta2288);
	DDX_Control(pDX, 2287, m_Sta2287);
	DDX_Control(pDX, 2286, m_Sta2286);
	DDX_Control(pDX, 2277, m_Sta2277);
	DDX_Control(pDX, IDC_BTN_UP, m_BtnUp);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_BTN_DOWN, m_BtnDown);
	DDX_Control(pDX, 1133, m_BtnUrgent9_20);
	DDX_Control(pDX, 1123, m_BtnUrgent9_5);
	DDX_Control(pDX, 1132, m_BtnUrgent8_20);
	DDX_Control(pDX, 1122, m_BtnUrgent8_5);
	DDX_Control(pDX, 1131, m_BtnUrgent7_20);
	DDX_Control(pDX, 1121, m_BtnUrgent7_5);
	DDX_Control(pDX, 1130, m_BtnUrgent6_20);
	DDX_Control(pDX, 1129, m_BtnUrgent5_20);
	DDX_Control(pDX, 1120, m_BtnUrgent6_5);
	DDX_Control(pDX, 1119, m_BtnUrgent5_5);
	DDX_Control(pDX, 1128, m_BtnUrgent4_20);
	DDX_Control(pDX, 1118, m_BtnUrgent4_5);
	DDX_Control(pDX, 1127, m_BtnUrgent3_20);
	DDX_Control(pDX, 1117, m_BtnUrgent3_5);
	DDX_Control(pDX, 1126, m_BtnUrgent2_20);
	DDX_Control(pDX, 1116, m_BtnUrgent2_5);
	DDX_Control(pDX, 1125, m_BtnUrgent1_20);
	DDX_Control(pDX, 1115, m_BtnUrgent1_5);
	DDX_Control(pDX, 1124, m_BtnUrgent0_20);
	DDX_Control(pDX, 1114, m_BtnUrgent0_5);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgPigeonQueue, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(1114, OnBtnUrgent0_5)
	ON_BN_CLICKED(1124, OnBtnUrgent0_20)
	ON_BN_CLICKED(1115, OnBtnUrgent1_5)
	ON_BN_CLICKED(1125, OnBtnUrgent1_20)
	ON_BN_CLICKED(1116, OnBtnUrgent2_5)
	ON_BN_CLICKED(1126, OnBtnUrgent2_20)
	ON_BN_CLICKED(1117, OnBtnUrgent3_5)
	ON_BN_CLICKED(1127, OnBtnUrgent3_20)
	ON_BN_CLICKED(1118, OnBtnUrgent4_5)
	ON_BN_CLICKED(1128, OnBtnUrgent4_20)
	ON_BN_CLICKED(1119, OnBtnUrgent5_5)
	ON_BN_CLICKED(1129, OnBtnUrgent5_20)
	ON_BN_CLICKED(1120, OnBtnUrgent6_5)
	ON_BN_CLICKED(1130, OnBtnUrgent6_20)
	ON_BN_CLICKED(1121, OnBtnUrgent7_5)
	ON_BN_CLICKED(1131, OnBtnUrgent7_20)
	ON_BN_CLICKED(1122, OnBtnUrgent8_5)
	ON_BN_CLICKED(1132, OnBtnUrgent8_20)
	ON_BN_CLICKED(1123, OnBtnUrgent9_5)
	ON_BN_CLICKED(1133, OnBtnUrgent9_20)
	ON_BN_CLICKED(IDC_BTN_DOWN, OnBtnDown)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(IDC_BTN_UP, OnBtnUp)
	ON_BN_CLICKED(1479, OnChkAdQueue)
	ON_BN_CLICKED(1480, OnChkMyAd)
	ON_BN_CLICKED(1481, OnChkAdPublish)
	ON_BN_CLICKED(1482, OnChkMyPublish)
END_MESSAGE_MAP()

LRESULT CDlgPigeonQueue::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			CDlgPigeonQueue::ApplyMode () ;
			m_usPage = 1 ;
			if ( m_btMode == 0 )
				m_btState = 7 ;
			else if ( m_btMode == 1 )
				m_btState = 5 ;
			m_dwResetOnPage = 0 ;
			CDlgPigeonQueue::HideRows () ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			EnableWindow ( false ) ;
			return true ;
		}
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgPigeonQueue::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgPigeonQueue::GetDlgRect ( rect ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_ChkMyAd.Init ( rect.left, rect.top, "my_adqueue", 2 ) ;
	m_ChkAdQueue.Init ( rect.left, rect.top, "ad_queue", 2 ) ;
	m_ChkAdPublish.Init ( rect.left, rect.top, "ad_publish", 2 ) ;
	m_ChkMyPublish.Init ( rect.left, rect.top, "my_ad", 2 ) ;
	m_BtnUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnUp2.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnDown2.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127047 ) ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaAnnounced.Init ( rect.left, rect.top, 3 ) ;
	m_StaAnnounced.SetStaticPosType ( 0 ) ;
	m_StaAnnounced.SetWindowText ( GameDataSetQuery()->GetStr ( 129337 ) ) ;
	m_StaAnnounced.SetFontType ( 2 ) ;

	m_pStaRow[0] = &m_Sta2277 ;	m_pStaRow[1] = &m_Sta2278 ;	m_pStaRow[2] = &m_Sta2279 ;	m_pStaRow[3] = &m_Sta2280 ;
	m_pStaRow[4] = &m_Sta2281 ;	m_pStaRow[5] = &m_Sta2282 ;	m_pStaRow[6] = &m_Sta2283 ;	m_pStaRow[7] = &m_Sta2284 ;
	m_pStaRow[8] = &m_Sta2285 ;	m_pStaRow[9] = &m_Sta2286 ;	m_pStaRow[10] = &m_Sta2287 ;	m_pStaRow[11] = &m_Sta2288 ;
	m_pStaRow[12] = &m_Sta2289 ;	m_pStaRow[13] = &m_Sta2290 ;	m_pStaRow[14] = &m_Sta2291 ;	m_pStaRow[15] = &m_Sta2292 ;
	m_pStaRow[16] = &m_Sta2293 ;	m_pStaRow[17] = &m_Sta2294 ;	m_pStaRow[18] = &m_Sta2295 ;	m_pStaRow[19] = &m_Sta2296 ;
	m_pBtnUrgent[0] = &m_BtnUrgent0_5 ;	m_pBtnUrgent[1] = &m_BtnUrgent0_20 ;
	m_pBtnUrgent[2] = &m_BtnUrgent1_5 ;	m_pBtnUrgent[3] = &m_BtnUrgent1_20 ;
	m_pBtnUrgent[4] = &m_BtnUrgent2_5 ;	m_pBtnUrgent[5] = &m_BtnUrgent2_20 ;
	m_pBtnUrgent[6] = &m_BtnUrgent3_5 ;	m_pBtnUrgent[7] = &m_BtnUrgent3_20 ;
	m_pBtnUrgent[8] = &m_BtnUrgent4_5 ;	m_pBtnUrgent[9] = &m_BtnUrgent4_20 ;
	m_pBtnUrgent[10] = &m_BtnUrgent5_5 ;	m_pBtnUrgent[11] = &m_BtnUrgent5_20 ;
	m_pBtnUrgent[12] = &m_BtnUrgent6_5 ;	m_pBtnUrgent[13] = &m_BtnUrgent6_20 ;
	m_pBtnUrgent[14] = &m_BtnUrgent7_5 ;	m_pBtnUrgent[15] = &m_BtnUrgent7_20 ;
	m_pBtnUrgent[16] = &m_BtnUrgent8_5 ;	m_pBtnUrgent[17] = &m_BtnUrgent8_20 ;
	m_pBtnUrgent[18] = &m_BtnUrgent9_5 ;	m_pBtnUrgent[19] = &m_BtnUrgent9_20 ;
	m_pBtnContact[0] = &m_BtnContact0 ;	m_pBtnContact[1] = &m_BtnContact1 ;	m_pBtnContact[2] = &m_BtnContact2 ;
	m_pBtnContact[3] = &m_BtnContact3 ;	m_pBtnContact[4] = &m_BtnContact4 ;	m_pBtnContact[5] = &m_BtnContact5 ;
	m_pBtnContact[6] = &m_BtnContact6 ;	m_pBtnContact[7] = &m_BtnContact7 ;	m_pBtnContact[8] = &m_BtnContact8 ;
	m_pBtnContact[9] = &m_BtnContact9 ;
	for ( int n = 0; n < 10; n++ )
		m_pBtnContact[n]->Init ( rect.left, rect.top, "ad_Contact" ) ;
	for ( int i = 0; i < 20; i++ )
	{
		if ( m_pStaRow[i] )
		{
			m_pStaRow[i]->Init ( rect.left, rect.top, 2 ) ;
			m_pStaRow[i]->SetWindowText ( "" ) ;
		}
		if ( m_pBtnUrgent[i] )
		{
			if ( i % 2 == 0 )
				m_pBtnUrgent[i]->Init ( rect.left, rect.top, "urgent_5" ) ;
			else
				m_pBtnUrgent[i]->Init ( rect.left, rect.top, "ad_frist" ) ;
		}
	}
	m_StaNoMsg.Init ( rect.left, rect.top, 2 ) ;
	m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 127054 ) ) ;
	m_StaNoMsg.SetFontColor ( 0xC69608 ) ;
	m_StaVipFree.Init ( rect.left, rect.top ) ;
	m_StaVipFree.SetFontColor ( 0xFF00 ) ;
	m_StaVipFree.SetWindowText ( "" ) ;
	m_strBg = "PetBG02" ;

	return TRUE;
}

void CDlgPigeonQueue::Urgent(WORD usCost)
{
	if ( g_objHero.GetEmoney () < usCost )
	{
		if ( m_btMode == 0 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127051 ), 0x7D5, 0xFF0000, 0, 0 ) ;
		else if ( m_btMode == 1 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142103 ), 0x7D5, 0xFF0000, 0, 0 ) ;
		return ;
	}
	if ( m_btMode == 0 )
	{
		CHero::ListRecord* pRecord = g_objHero.GetListRecordByIndex ( m_usUrgentRow, 0 ) ;
		if ( pRecord == NULL )
			return ;
		int nRest = pRecord->wData4 - usCost ;
		if ( nRest <= 0 )
			nRest = 1 ;
		CDlgPigeonQueue::GetParent ()->PostMessage ( WM_MY_MESSAGE, PGQ_URGENT_BROADCAST, usCost + nRest * 1000 ) ;
	}
	else if ( m_btMode == 1 )
	{
		if ( g_objHero.IsDead () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142104 ), 0x7D5, 0xFF0000, 0, 0 ) ;
			return ;
		}
		CHero::ListRecord* pRecord = g_objHero.GetRecord543CByIndex ( m_usUrgentRow ) ;
		if ( pRecord == NULL )
			return ;
		int nRest = pRecord->wData4 - usCost ;
		if ( nRest <= 0 )
			nRest = 1 ;
		CDlgPigeonQueue::GetParent ()->PostMessage ( WM_MY_MESSAGE, PGQ_URGENT_AD, usCost + nRest * 1000 ) ;
	}
}

BOOL CDlgPigeonQueue::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkMyAd.IsWindowEnabled () )
		m_ChkMyAd.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkAdQueue.IsWindowEnabled () )
		m_ChkAdQueue.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkAdPublish.IsWindowEnabled () )
		m_ChkAdPublish.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkMyPublish.IsWindowEnabled () )
		m_ChkMyPublish.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaVipFree.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_btMode != 2 )
	{
		m_BtnDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnUp.Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	CRect rcDlg ;
	CDlgPigeonQueue::GetDlgRect ( rcDlg ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	CPoint ptCursor ;
	::GetCursorPos ( &ptCursor ) ;
	char szTip[128] = "" ;
	bool bTip = false ;
	int nAmount = 0 ;
	int nAmountPublished = 0 ;
	if ( m_btMode == 0 )
	{
		switch ( m_btState )
		{
		case 1:
		case 2:
			nAmount = g_objHero.GetListRecordAmount ( 0 ) ;
			break ;
		case 3:
		case 4:
			nAmount = g_objHero.GetListRecordAmount ( 1 ) ;
			break ;
		case 7:
			nAmount = g_objHero.GetListRecordAmount ( 0 ) ;
			nAmountPublished = g_objHero.GetListRecordAmount ( 1 ) ;
			break ;
		}
	}
	else if ( m_btMode == 1 )
		nAmount = g_objHero.GetRecord543CAmount () ;
	else if ( m_btMode == 2 )
		nAmount = g_objHero.GetRecord546CAmount () ;
	if ( m_usPage == 1 && nAmount <= 0 )
		m_StaNoMsg.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( !m_bHaveList )
		return false ;

	for ( int j = 0, i = 0; j < 20; j += 2, i++ )
	{
		if ( m_btMode == 0 && m_btState == 7 )
		{
			if ( i >= nAmount && i < 6 )
			{
				i = 6 ;
				j = 12 ;
			}
			if ( i >= nAmountPublished + 7 )
				break ;
			if ( i >= 13 )
				break ;
		}
		else if ( i >= nAmount )
			break ;
		if ( m_pStaRow[j] )
		{
			CRect rcStatic ;
			::GetWindowRect ( m_pStaRow[j]->m_hWnd, rcStatic ) ;
			int nX = m_Pnt.x - rcDlg.left + rcStatic.left ;
			int nY = m_Pnt.y - rcDlg.top + rcStatic.top ;
			CHero::ListRecord* pRecord = NULL ;
			if ( m_btMode == 0 )
			{
				if ( m_btState == 1 || m_btState == 2 )
					pRecord = g_objHero.GetListRecordByIndex ( i, 0 ) ;
				else if ( m_btState == 7 )
				{
					if ( i < 6 )
						pRecord = g_objHero.GetListRecordByIndex ( i, 0 ) ;
					else if ( i > 6 )
						pRecord = g_objHero.GetListRecordByIndex ( i % 7, 1 ) ;
					else
					{
						m_BtnUp2.Show ( m_Pnt.x, m_Pnt.y ) ;
						m_BtnDown2.Show ( m_Pnt.x, m_Pnt.y ) ;
						m_StaAnnounced.Show ( m_Pnt.x, m_Pnt.y ) ;
						continue ;
					}
				}
				else
					pRecord = g_objHero.GetListRecordByIndex ( i, 1 ) ;
			}
			else if ( m_btMode == 1 )
				pRecord = g_objHero.GetRecord543CByIndex ( i ) ;
			else if ( m_btMode == 2 )
				pRecord = g_objHero.GetRecord546CByIndex ( i ) ;
			if ( pRecord )
			{
				char szText[256] = "" ;
				sprintf ( szText, "%d", pRecord->wData4 ) ;
				CMyBitmap::ShowString ( nX, nY, 0xFF02F257, szText ) ;
				BOOL bOwn = false ;
				DWORD dwColor ;
				if ( pRecord->dwData8 == g_objHero.GetID () || strcmp ( pRecord->strData0C.c_str (), g_objHero.GetName () ) == 0 )
				{
					bOwn = true ;
					dwColor = 0xFF6BACFD ;
				}
				else
					dwColor = 0xFFF2A202 ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127049 ), pRecord->strData0C.c_str () ) ;
				CMyBitmap::ShowString ( nX + sizeFont.iWidth * 3, nY, dwColor, szText ) ;
				if ( !bOwn )
					CMyBitmap::ShowLine ( nX + sizeFont.iWidth * 3, nY + 12,
						(int)( strlen ( szText ) * 12 / 2 ) + sizeFont.iWidth * 3 + nX - 2, nY + 12, 0xFF6BACFD ) ;
				if ( !( m_btState == 3 || m_btState == 4 || ( m_btState == 7 && i >= 6 ) ) )
				{
					sprintf ( szText, "%d", pRecord->wData6 ) ;
					CMyBitmap::ShowString ( nX + sizeFont.iWidth * 37 - 3, nY, 0xFFF11616, szText ) ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 127050 ) ) ;
					CMyBitmap::ShowString ( nX + sizeFont.iWidth * 40 - 3, nY, 0xFFF2A202, szText ) ;
				}
				if ( m_btMode != 2 && pRecord->dwData8 == g_objHero.GetID ()
					&& m_pBtnUrgent[j] && !m_pBtnUrgent[j]->IsWindowEnabled () )
				{
					if ( !( m_btState == 7 && i >= 6 ) )
					{
						m_pBtnUrgent[j]->EnableWindow ( true ) ;
						m_pBtnUrgent[j + 1]->EnableWindow ( true ) ;
					}
				}
				else if ( m_btMode != 2 && m_pBtnContact[i] && !m_pBtnContact[i]->IsWindowEnabled () && !bOwn )
					m_pBtnContact[i]->EnableWindow ( true ) ;
				::GetWindowRect ( m_pStaRow[j + 1]->m_hWnd, rcStatic ) ;
				nX = m_Pnt.x - rcDlg.left + rcStatic.left ;
				nY = m_Pnt.y - rcDlg.top + rcStatic.top ;
				strncpy ( szText, pRecord->strData1C.c_str (), 32 ) ;
				if ( IsDBCSLeadByte ( szText, strlen ( szText ) - 1 ) )
					szText[strlen ( szText ) - 1] = 0 ;
				for ( UINT k = 0; k < strlen ( szText ); k++ )
				{
					if ( szText[k] == '\n' )
						szText[k] = 0 ;
				}
				CMyBitmap::ShowString ( nX, nY, 0xFFFFFFFF, szText ) ;
				if ( !bTip && ::PtInRect ( rcStatic, ptCursor ) )
				{
					bTip = true ;
					sprintf ( szTip, pRecord->strData1C.c_str () ) ;
				}
			}
		}
		if ( m_pBtnUrgent[j] && m_pBtnUrgent[j]->IsWindowEnabled () )
		{
			m_pBtnUrgent[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pBtnUrgent[j + 1]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_pBtnContact[i] && m_pBtnContact[i]->IsWindowEnabled () )
			m_pBtnContact[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	if ( bTip )
	{
		int nTipX = m_Pnt.x - rcDlg.left + ptCursor.x + 30 ;
		int nTipY = m_Pnt.y - rcDlg.top + ptCursor.y + 30 ;
		std::vector<std::string> setLine ;
		CutText ( std::string ( szTip ), 10, &setLine ) ;
		int nLines = setLine.size () ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
		if ( pAni )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp )
			{
				int nBmpHeight = pBmp->GetHeight () ;
				int nBmpWidth = pBmp->GetWidth () ;
				CRect rcSrc ( 0, 0, nBmpWidth, nBmpHeight ) ;
				pAni->ShowEx ( 0, nTipX - 2, nTipY - 2, &rcSrc, sizeFont.iWidth * 20 + 5, ( sizeFont.iHeight + 2 ) * nLines + 5 ) ;
			}
		}
		for ( int k = 0; k < nLines; k++ )
			CMyBitmap::ShowString ( nTipX, nTipY + ( sizeFont.iHeight + 2 ) * k, 0xFFFFFFFF, setLine[k].c_str () ) ;
	}

	for ( int n = 0; n < 20; n++ )
	{
		if ( m_pBtnUrgent[n]->IsWindowEnabled () && m_pBtnUrgent[n]->IsMouseFocus () )
		{
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			::ScreenToClient ( m_hWnd, &pt ) ;
			CMyBitmap::ShowString ( m_Pnt.x + pt.x, m_Pnt.y + pt.y - 10, 0xFFFFFF,
				GameDataSetQuery()->GetStr ( 160025 ) ) ;
		}
	}
	for ( int m = 0; m < 20; m++ )
	{
		if ( m_pStaRow[m]->IsWindowEnabled () )
			m_pStaRow[m]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgPigeonQueue::OnBtnClose()
{
	if ( m_btMode == 1 )
		CDlgPigeonQueue::GetParent ()->PostMessage ( WM_MY_MESSAGE, PGQ_CLOSE_AD ) ;
	EnableWindow ( false ) ;
}

void CDlgPigeonQueue::OnBtnUrgent0_5()	{ m_usUrgentRow = 0 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent0_20()	{ m_usUrgentRow = 0 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent1_5()	{ m_usUrgentRow = 1 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent1_20()	{ m_usUrgentRow = 1 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent2_5()	{ m_usUrgentRow = 2 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent2_20()	{ m_usUrgentRow = 2 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent3_5()	{ m_usUrgentRow = 3 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent3_20()	{ m_usUrgentRow = 3 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent4_5()	{ m_usUrgentRow = 4 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent4_20()	{ m_usUrgentRow = 4 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent5_5()	{ m_usUrgentRow = 5 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent5_20()	{ m_usUrgentRow = 5 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent6_5()	{ m_usUrgentRow = 6 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent6_20()	{ m_usUrgentRow = 6 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent7_5()	{ m_usUrgentRow = 7 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent7_20()	{ m_usUrgentRow = 7 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent8_5()	{ m_usUrgentRow = 8 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent8_20()	{ m_usUrgentRow = 8 ; CDlgPigeonQueue::Urgent ( 15 ) ; }
void CDlgPigeonQueue::OnBtnUrgent9_5()	{ m_usUrgentRow = 9 ; CDlgPigeonQueue::Urgent ( 5 ) ; }
void CDlgPigeonQueue::OnBtnUrgent9_20()	{ m_usUrgentRow = 9 ; CDlgPigeonQueue::Urgent ( 15 ) ; }

void CDlgPigeonQueue::OnBtnDown()
{
	if ( m_btMode == 0 && m_btState == 7 )
	{
		m_ChkAdPublish.SetCheckValue ( 1 ) ;
		CDlgPigeonQueue::OnChkAdPublish () ;
		return ;
	}
	CDlgPigeonQueue::HideRows () ;
	if ( m_btMode == 1 )
	{
		if ( m_btState == 6 )
			g_objHero.SendAction2633 ( (WORD)( m_usPage + 1 ), m_btAdNo ) ;
		else if ( m_btState == 5 )
			g_objHero.SendAction2632 ( (WORD)( m_usPage + 1 ), m_btAdNo ) ;
	}
	else if ( m_btMode == 0 )
	{
		if ( m_btState == 2 )
			g_objHero.SendAction25E3 ( (WORD)( m_usPage + 1 ) ) ;
		else if ( m_btState == 1 )
			g_objHero.SendAction25E2 ( (WORD)( m_usPage + 1 ) ) ;
		else if ( m_btState == 4 )
			g_objHero.ShowHornPage ( m_usPage + 1, TRUE ) ;
		else if ( m_btState == 3 )
			g_objHero.ShowHornPage ( m_usPage + 1, FALSE ) ;
	}
}

void CDlgPigeonQueue::OnBtnUp()
{
	if ( m_btMode == 0 && m_btState == 7 )
		return ;
	CDlgPigeonQueue::HideRows () ;
	if ( m_usPage <= 1 )
		return ;
	if ( m_btMode == 1 )
	{
		if ( m_btState == 6 )
			g_objHero.SendAction2633 ( (WORD)( m_usPage - 1 ), m_btAdNo ) ;
		else if ( m_btState == 5 )
			g_objHero.SendAction2632 ( (WORD)( m_usPage - 1 ), m_btAdNo ) ;
	}
	else if ( m_btMode == 0 )
	{
		if ( m_btState == 4 )
			g_objHero.ShowHornPage ( m_usPage - 1, TRUE ) ;
		else if ( m_btState == 3 )
			g_objHero.ShowHornPage ( m_usPage - 1, FALSE ) ;
		else if ( m_btState == 2 )
			g_objHero.SendAction25E3 ( (WORD)( m_usPage - 1 ) ) ;
		else if ( m_btState == 1 )
			g_objHero.SendAction25E2 ( (WORD)( m_usPage - 1 ) ) ;
	}
}

void CDlgPigeonQueue::ShowQueue()
{
	if ( !m_bCreated )
		return ;
	if ( m_btMode == 0 )
	{
		m_btState = 7 ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127047 ) ) ;
	}
	else if ( m_btMode == 1 )
	{
		m_btState = 5 ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 142100 ), m_btAdNo ) ;
		m_StaTitle.SetWindowText ( szText ) ;
	}
	m_ChkMyAd.SetCheckValue ( 0 ) ;
	m_ChkMyPublish.SetCheckValue ( 0 ) ;
	m_ChkAdPublish.SetCheckValue ( 0 ) ;
	m_ChkAdQueue.SetCheckValue ( 1 ) ;
	m_dwResetOnPage = 0 ;
}

void CDlgPigeonQueue::OnChkAdPublish()
{
	m_StaVipFree.SetWindowText ( NULL ) ;
	if ( m_ChkAdPublish.GetCheckValue () == 1 )
	{
		m_usPage = 1 ;
		m_ChkMyAd.SetCheckValue ( 0 ) ;
		m_ChkAdQueue.SetCheckValue ( 0 ) ;
		m_ChkMyPublish.SetCheckValue ( 0 ) ;
		m_btState = 3 ;
		CDlgPigeonQueue::SetHaveList ( false ) ;
		g_objHero.ShowHornPage ( m_usPage, FALSE ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142538 ) ) ;
		m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 142536 ) ) ;
	}
	else
		m_ChkAdPublish.SetCheckValue ( 1 ) ;
}

void CDlgPigeonQueue::OnChkMyPublish()
{
	m_StaVipFree.SetWindowText ( NULL ) ;
	if ( m_ChkMyPublish.GetCheckValue () == 1 )
	{
		m_usPage = 1 ;
		m_ChkMyAd.SetCheckValue ( 0 ) ;
		m_ChkAdQueue.SetCheckValue ( 0 ) ;
		m_ChkAdPublish.SetCheckValue ( 0 ) ;
		CDlgPigeonQueue::HideRows () ;
		m_btState = 4 ;
		g_objHero.ShowHornPage ( m_usPage, TRUE ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142535 ) ) ;
		m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 142537 ) ) ;
	}
	else
		m_ChkMyPublish.SetCheckValue ( 1 ) ;
}

void CDlgPigeonQueue::OnChkAdQueue()
{
	if ( m_ChkAdQueue.GetCheckValue () == 1 )
	{
		m_usPage = 1 ;
		m_ChkMyAd.SetCheckValue ( 0 ) ;
		m_ChkMyPublish.SetCheckValue ( 0 ) ;
		m_ChkAdPublish.SetCheckValue ( 0 ) ;
		CDlgPigeonQueue::HideRows () ;
		if ( m_btMode == 0 )
		{
			m_btState = 7 ;
			CDlgPigeonQueue::SetHaveList ( false ) ;
			g_objHero.SendAction25E2 ( m_usPage ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127047 ) ) ;
			m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 127054 ) ) ;
			m_StaNoMsg.SetFontColor ( 0xC69608 ) ;
			if ( FeatureHubQuery ()->GetRest368 () > 0 )
			{
				char szText[256] = "" ;
				int nRest = FeatureHubQuery ()->GetRest368 () ;
				DWORD dwData = g_objHero.GetData6298 ()->GetData () ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161561 ), dwData, nRest ) ;
				m_StaVipFree.SetWindowText ( szText ) ;
			}
		}
		else if ( m_btMode == 1 )
		{
			m_btState = 5 ;
			CDlgPigeonQueue::SetHaveList ( false ) ;
			g_objHero.SendAction2632 ( m_usPage, m_btAdNo ) ;
			char szText[256] = "" ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 142100 ), m_btAdNo ) ;
			m_StaTitle.SetWindowText ( szText ) ;
			m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 160024 ) ) ;
			m_StaNoMsg.SetFontColor ( 0xFF0000 ) ;
		}
	}
	else
		m_ChkAdQueue.SetCheckValue ( 1 ) ;
}

void CDlgPigeonQueue::ApplyMode()
{
	if ( !m_bCreated )
		return ;
	m_ChkMyAd.EnableWindow ( true ) ;
	m_ChkAdQueue.EnableWindow ( true ) ;
	m_StaVipFree.SetWindowText ( NULL ) ;
	switch ( m_btMode )
	{
	case 0:
	case 7:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127047 ) ) ;
		m_ChkMyAd.ChangeImage ( "my_adqueue" ) ;
		m_ChkAdQueue.SetCheckValue ( 1 ) ;
		m_ChkMyAd.SetCheckValue ( 0 ) ;
		m_ChkMyPublish.SetCheckValue ( 0 ) ;
		m_ChkAdPublish.SetCheckValue ( 0 ) ;
		if ( m_btMode == 0 && FeatureHubQuery ()->GetRest368 () > 0 )
		{
			char szText[256] = "" ;
			int nRest = FeatureHubQuery ()->GetRest368 () ;
			DWORD dwData = g_objHero.GetData6298 ()->GetData () ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161561 ), dwData, nRest ) ;
			m_StaVipFree.SetWindowText ( szText ) ;
		}
		break ;
	case 1:
		{
			char szText[256] ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 142100 ), m_btAdNo ) ;
			m_StaTitle.SetWindowText ( szText ) ;
			m_ChkMyAd.ChangeImage ( "myad2" ) ;
		}
		break ;
	case 2:
		m_ChkMyAd.EnableWindow ( false ) ;
		m_ChkAdQueue.EnableWindow ( false ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142102 ) ) ;
		break ;
	}
}

void CDlgPigeonQueue::ShowVipFree()
{
	if ( m_btMode != 0 )
		return ;
	if ( FeatureHubQuery ()->GetRest368 () > 0 )
	{
		char szText[256] = "" ;
		int nRest = FeatureHubQuery ()->GetRest368 () ;
		DWORD dwData = g_objHero.GetData6298 ()->GetData () ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161561 ), dwData, nRest ) ;
		m_StaVipFree.SetWindowText ( szText ) ;
	}
	else
		m_StaVipFree.SetWindowText ( NULL ) ;
}

void CDlgPigeonQueue::SetPage(WORD usPage)
{
	if ( !m_bCreated )
		return ;
	m_usPage = usPage ;
	CDlgPigeonQueue::HideRows () ;
	if ( m_dwResetOnPage == 1 )
		CDlgPigeonQueue::ShowQueue () ;
}

void CDlgPigeonQueue::OnChkMyAd()
{
	m_StaVipFree.SetWindowText ( NULL ) ;
	if ( m_ChkMyAd.GetCheckValue () == 1 )
	{
		m_usPage = 1 ;
		m_ChkAdQueue.SetCheckValue ( 0 ) ;
		m_ChkMyPublish.SetCheckValue ( 0 ) ;
		m_ChkAdPublish.SetCheckValue ( 0 ) ;
		CDlgPigeonQueue::HideRows () ;
		CDlgPigeonQueue::SetHaveList ( false ) ;
		if ( m_btMode == 0 )
		{
			m_btState = 2 ;
			g_objHero.SendAction25E3 ( m_usPage ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 142533 ) ) ;
			m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 127054 ) ) ;
			m_StaNoMsg.SetFontColor ( 0xC69608 ) ;
		}
		else if ( m_btMode == 1 )
		{
			m_btState = 6 ;
			g_objHero.SendAction2633 ( m_usPage, m_btAdNo ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127048 ) ) ;
			m_StaNoMsg.SetWindowText ( GameDataSetQuery()->GetStr ( 160024 ) ) ;
			m_StaNoMsg.SetFontColor ( 0xFF0000 ) ;
		}
	}
	else
		m_ChkMyAd.SetCheckValue ( 1 ) ;
}

void CDlgPigeonQueue::HideRows()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < 20; i++ )
	{
		if ( m_pBtnUrgent[i] )
			m_pBtnUrgent[i]->EnableWindow ( false ) ;
	}
	for ( int n = 0; n < 10; n++ )
		m_pBtnContact[n]->EnableWindow ( false ) ;
}

BOOL CDlgPigeonQueue::PreTranslateMessage(MSG* pMsg)
{
	if ( ( m_btMode == 0 || m_btMode == 1 ) && ( m_btState == 2 || m_btState == 6 ) && pMsg->message == WM_LBUTTONDBLCLK )
	{
		CPoint ptCursor ;
		::GetCursorPos ( &ptCursor ) ;
		for ( int i = 0; i < 10; i++ )
		{
			CRect rcStatic ;
			::GetWindowRect ( m_pStaRow[i * 2 + 1]->m_hWnd, rcStatic ) ;
			if ( ::PtInRect ( rcStatic, ptCursor ) )
			{
				if ( m_btMode == 0 )
				{
					m_btState = 7 ;
					g_objHero.SendListRecordRemove ( (WORD)i ) ;
					m_ChkAdQueue.SetCheckValue ( 0 ) ;
					m_ChkMyAd.SetCheckValue ( 0 ) ;
				}
				else if ( m_btMode == 1 )
				{
					g_objHero.SendRecordAction2634 ( (WORD)i, m_btAdNo, 0 ) ;
					CHero::ListRecord* pRecord = g_objHero.GetRecord543CByIndex ( i ) ;
					if ( pRecord )
						m_dwData1BC = pRecord->dwID ;
				}
				break ;
			}
		}
	}
	if ( ( m_btMode == 0 || m_btMode == 1 )
		&& ( m_btState == 1 || m_btState == 5 || m_btState == 3 || m_btState == 7 ) && pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint ptCursor ;
		::GetCursorPos ( &ptCursor ) ;
		for ( int j = 0, i = 0; j < 20; j += 2, i++ )
		{
			CRect rcStatic, rcContact ;
			::GetWindowRect ( m_pStaRow[j]->m_hWnd, rcStatic ) ;
			if ( m_pBtnContact[i] && m_pBtnContact[i]->IsWindowEnabled () )
				::GetWindowRect ( m_pBtnContact[i]->m_hWnd, rcContact ) ;
			if ( ::PtInRect ( rcStatic, ptCursor )
				|| ( m_pBtnContact[i] && m_pBtnContact[i]->IsWindowEnabled () && ::PtInRect ( rcContact, ptCursor ) ) )
			{
				CHero::ListRecord* pRecord = NULL ;
				BOOL bSeparator = false ;
				if ( m_btMode == 0 )
				{
					if ( m_btState == 1 )
						pRecord = g_objHero.GetListRecordByIndex ( i, 0 ) ;
					else if ( m_btState == 3 )
						pRecord = g_objHero.GetListRecordByIndex ( i, 1 ) ;
					else if ( m_btState == 7 )
					{
						if ( i < 6 )
							pRecord = g_objHero.GetListRecordByIndex ( i, 0 ) ;
						else if ( i > 6 )
							pRecord = g_objHero.GetListRecordByIndex ( i % 7, 1 ) ;
						else
							bSeparator = true ;
					}
				}
				else if ( m_btMode == 1 )
					pRecord = g_objHero.GetRecord543CByIndex ( i ) ;
				else if ( m_btMode == 2 )
					pRecord = g_objHero.GetRecord546CByIndex ( i ) ;
				if ( !bSeparator && gpDlgShell && pRecord )
				{
					const char* pszName = pRecord->strData0C.c_str () ;
					gpDlgShell->m_DlgMain.m_DlgTalk.SetTalkName ( pszName, S_CLICK ) ;
					if ( strcmp ( g_objHero.GetName (), pszName ) != 0 )
					{
						FeatureHubQuery ()->SetStr58 ( pszName ) ;
						CDlgPigeonQueue::GetParent ()->PostMessage ( WM_MY_MESSAGE, PGQ_TALK_TO, 1 ) ;
					}
				}
				break ;
			}
		}
	}
	if ( m_btMode == 0 && m_btState == 7 && pMsg->message == WM_LBUTTONUP )
	{
		CPoint ptCursor ;
		::GetCursorPos ( &ptCursor ) ;
		CRect rcBtn ;
		::GetWindowRect ( m_BtnDown2.m_hWnd, rcBtn ) ;
		if ( ::PtInRect ( rcBtn, ptCursor ) && m_btMode == 0 && m_btState == 7 )
		{
			m_usPage = 1 ;
			CDlgPigeonQueue::HideRows () ;
			m_btState = 1 ;
			CDlgPigeonQueue::SetHaveList ( false ) ;
			g_objHero.SendAction25E2 ( m_usPage ) ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgPigeonQueue::Refresh()
{
	if ( !m_bCreated )
		return ;
	if ( IsWindowEnabled () && m_btMode == 1 )
	{
		if ( m_btState == 6 )
		{
			m_ChkMyAd.SetCheckValue ( 1 ) ;
			CDlgPigeonQueue::OnChkMyAd () ;
		}
		else if ( m_btState == 5 )
		{
			m_ChkAdQueue.SetCheckValue ( 1 ) ;
			CDlgPigeonQueue::OnChkAdQueue () ;
		}
		return ;
	}
	if ( IsWindowEnabled () && m_btMode == 2 )
		CDlgPigeonQueue::GetParent ()->PostMessage ( WM_MY_MESSAGE, PGQ_REFRESH_THIRD, 0 ) ;
}

void CDlgPigeonQueue::OnBtnHelp()
{
}
