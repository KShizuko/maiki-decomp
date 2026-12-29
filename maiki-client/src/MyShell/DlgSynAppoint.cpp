#include "stdafx.h"
#include "myshell.h"
#include "DlgSynAppoint.h"

#include "Hero.h"
#include "Player.h"
#include "GameMsg.h"
#include "GamePlayerSet.h"
#include "FeatureHub.h"
#include "SynTotem.h"
#include "MyGameDataImp.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSynAppoint::CDlgSynAppoint(CWnd* pParent )
	: CMyDialog(CDlgSynAppoint::IDD, pParent)
{
	m_idMember = 0 ;
	m_wRank = 0 ;
	m_nRank[5] = 603 ;
	m_pChkRank[0] = &m_ChkRank0 ;
	m_pChkRank[1] = &m_ChkRank1 ;
	m_pChkRank[2] = &m_ChkRank2 ;
	m_pChkRank[3] = &m_ChkRank3 ;
	m_pChkRank[4] = &m_ChkRank4 ;
	m_pChkRank[5] = &m_ChkRank5 ;
	m_pImgFull[0] = &m_ImgFull1 ;
	m_pImgFull[1] = &m_ImgFull2 ;
	m_pImgFull[2] = &m_ImgFull3 ;
	m_pImgFull[3] = &m_ImgFull4 ;
	m_pImgFull[4] = &m_ImgFull5 ;
	m_pStaPower[0] = &m_StaPower0 ;
	m_pStaPower[1] = &m_StaPower1 ;
	m_pStaPower[2] = &m_StaPower2 ;
	m_pStaPower[3] = &m_StaPower3 ;
	m_nRank[0] = 990 ;
	m_nRank[1] = 980 ;
	m_pStaPower[4] = &m_StaPower4 ;
	m_nRank[2] = 880 ;
	m_nRank[3] = 840 ;
	m_nRank[4] = 680 ;
	m_pStaPower[5] = &m_StaPower5 ;
	m_pStaDesc[0] = &m_StaDesc0 ;
	m_pStaDesc[1] = &m_StaDesc1 ;
	m_pStaDesc[2] = &m_StaDesc2 ;
	m_pStaDesc[3] = &m_StaDesc3 ;
	m_pStaDesc[4] = &m_StaDesc4 ;
	m_pStaDesc[5] = &m_StaDesc5 ;
	m_pStaAmount[0] = &m_StaAmount0 ;
	m_pStaAmount[1] = &m_StaAmount1 ;
	m_pStaAmount[2] = &m_StaAmount2 ;
	m_pStaAmount[3] = &m_StaAmount3 ;
	m_pBtnDetail[0] = &m_BtnDetail0 ;
	m_pBtnDetail[1] = &m_BtnDetail1 ;
	m_pBtnDetail[2] = &m_BtnDetail2 ;
	m_pBtnDetail[3] = &m_BtnDetail3 ;
	m_pBtnDetail[4] = &m_BtnDetail4 ;
	m_pBtnDetail[5] = &m_BtnDetail5 ;
	m_pStaRank[0] = &m_StaRank0 ;
	m_pStaRank[1] = &m_StaRank1 ;
	m_pStaRank[2] = &m_StaRank2 ;
	m_pStaRank[3] = &m_StaRank3 ;
	m_pStaRank[4] = &m_StaRank4 ;
	m_pStaAmount[5] = &m_StaAmount5 ;
	m_pStaRank[5] = &m_StaRank5 ;
	m_pStaAmount[4] = &m_StaAmount4 ;
}


void CDlgSynAppoint::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2483, m_StaAmount5);
	DDX_Control(pDX, 2482, m_StaAmount4);
	DDX_Control(pDX, 2481, m_StaAmount3);
	DDX_Control(pDX, 2480, m_StaAmount2);
	DDX_Control(pDX, 1489, m_StaPower5);
	DDX_Control(pDX, 1488, m_StaPower4);
	DDX_Control(pDX, 1487, m_StaPower3);
	DDX_Control(pDX, 1486, m_StaPower2);
	DDX_Control(pDX, 1485, m_StaPower1);
	DDX_Control(pDX, 1483, m_StaPower0);
	DDX_Control(pDX, 2479, m_StaAmount1);
	DDX_Control(pDX, 2475, m_StaAmount0);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 3276, m_BtnDetail5);
	DDX_Control(pDX, 3275, m_BtnDetail4);
	DDX_Control(pDX, 3274, m_BtnDetail3);
	DDX_Control(pDX, 3273, m_BtnDetail2);
	DDX_Control(pDX, 3272, m_BtnDetail1);
	DDX_Control(pDX, 3271, m_BtnDetail0);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2245, m_ImgFull5);
	DDX_Control(pDX, 2244, m_ChkRank5);
	DDX_Control(pDX, 2478, m_StaRank5);
	DDX_Control(pDX, 1491, m_StaDesc5);
	DDX_Control(pDX, 2243, m_ImgFull4);
	DDX_Control(pDX, 2242, m_ImgFull3);
	DDX_Control(pDX, 2241, m_ImgFull2);
	DDX_Control(pDX, 2240, m_ImgFull1);
	DDX_Control(pDX, 1480, m_StaDesc0);
	DDX_Control(pDX, 2473, m_StaRank1);
	DDX_Control(pDX, 2472, m_StaRank0);
	DDX_Control(pDX, 2466, m_StaMember);
	DDX_Control(pDX, 2476, m_StaRank3);
	DDX_Control(pDX, 2477, m_StaRank4);
	DDX_Control(pDX, 2474, m_StaRank2);
	DDX_Control(pDX, 1490, m_StaDesc4);
	DDX_Control(pDX, 1482, m_StaDesc3);
	DDX_Control(pDX, 1481, m_StaDesc2);
	DDX_Control(pDX, 1479, m_StaDesc1);
	DDX_Control(pDX, 2236, m_ChkRank1);
	DDX_Control(pDX, 2235, m_ChkRank0);
	DDX_Control(pDX, 2238, m_ChkRank3);
	DDX_Control(pDX, 2239, m_ChkRank4);
	DDX_Control(pDX, 2237, m_ChkRank2);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgSynAppoint, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2237, OnChkRank2)
	ON_BN_CLICKED(2239, OnChkRank4)
	ON_BN_CLICKED(2238, OnChkRank3)
	ON_BN_CLICKED(2235, OnChkRank0)
	ON_BN_CLICKED(2236, OnChkRank1)
	ON_BN_CLICKED(2244, OnChkRank5)
	ON_BN_CLICKED(1180, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgSynAppoint::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
	{
		m_wRank = 0 ;
		CDlgSynAppoint::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2A3, 0 ) ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgSynAppoint::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaMember.Init(rect.left, rect.top, 3);
	m_StaMember.SetFontType(0);
	m_StaMember.SetFontName(1);
	m_StaMember.SetFontColor(0xFF0000);
	m_StaRank0.Init(rect.left, rect.top, 2);
	m_StaRank0.SetFontName(1);
	m_StaRank0.SetFontColor(0xFFFFFF);
	m_StaRank1.Init(rect.left, rect.top, 2);
	m_StaRank1.SetFontName(1);
	m_StaRank2.Init(rect.left, rect.top, 2);
	m_StaRank2.SetFontName(1);
	m_StaRank3.Init(rect.left, rect.top, 2);
	m_StaRank3.SetFontName(1);
	m_StaRank4.Init(rect.left, rect.top, 2);
	m_StaRank4.SetFontName(1);
	m_StaRank5.Init(rect.left, rect.top, 2);
	m_StaRank5.SetFontName(1);
	m_ChkRank0.Init(rect.left, rect.top, "Syndfucolonel", 3);
	m_ChkRank1.Init(rect.left, rect.top, "Syndglorfucol", 3);
	m_ChkRank2.Init(rect.left, rect.top, "Syndgloryvizir", 3);
	m_ChkRank3.Init(rect.left, rect.top, "Syndgloryhufa", 3);
	m_ChkRank4.Init(rect.left, rect.top, "Syndglorycomman", 3);
	m_ChkRank5.Init(rect.left, rect.top, "Syndfavorite", 3);
	for ( int i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
		m_pStaRank[i]->SetFontColor(0xC69608);
	m_ImgFull1.Init(rect.left, rect.top, "Full", 2);
	m_ImgFull2.Init(rect.left, rect.top, "Full", 2);
	m_ImgFull3.Init(rect.left, rect.top, "Full", 2);
	m_ImgFull4.Init(rect.left, rect.top, "Full", 2);
	m_ImgFull5.Init(rect.left, rect.top, "Full", 2);
	m_StaDesc0.Init(rect.left, rect.top, 2);
	m_StaDesc0.SetFontName(1);
	m_StaDesc1.Init(rect.left, rect.top, 2);
	m_StaDesc1.SetFontName(1);
	m_StaDesc2.Init(rect.left, rect.top, 2);
	m_StaDesc2.SetFontName(1);
	m_StaDesc3.Init(rect.left, rect.top, 2);
	m_StaDesc3.SetFontName(1);
	m_StaDesc4.Init(rect.left, rect.top, 2);
	m_StaDesc4.SetFontName(1);
	m_StaDesc5.Init(rect.left, rect.top, 2);
	m_StaDesc5.SetFontName(1);
	m_BtnOk.Init(rect.left, rect.top, "Syndmakesure", 0, 0, "NULL", 2);
	m_BtnCancel.Init(rect.left, rect.top, "Syndannul", 0, 0, "NULL", 2);
	for ( int j = 0; j < SYNAPPOINT_ROW_AMOUNT; j++ )
	{
		m_pStaPower[j]->Init(rect.left, rect.top, 3);
		m_pStaPower[j]->SetWindowText("");
		m_pStaAmount[j]->Init(rect.left, rect.top, 3);
		m_pStaAmount[j]->SetWindowText("");
		m_pBtnDetail[j]->Init(rect.left, rect.top, "Syndpartic", 0, 0, "NULL", 2);
	}
	m_BtnHelp.Init(rect.left, rect.top, "kni_but_bz", 0, 0, "NULL", 2);
	m_BtnClose.Init(rect.left, rect.top, "kni_but_x", 0, 0, "NULL", 2);

	m_strBg = "Syndcolo02";
	return TRUE;
}

BOOL CDlgSynAppoint::Show()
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

		m_StaMember.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank0.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkRank5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank0.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRank5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;

		for ( int i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
		{
			m_pStaAmount[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pBtnDetail[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaDesc[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaPower[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			CRect rc ;
			if ( strlen ( m_szDesc[i] ) != 0 )
			{
				::GetWindowRect ( m_pStaDesc[i]->m_hWnd, rc ) ;
				this->ScreenToClient ( rc ) ;
				ShowColorText ( m_Pnt.x + rc.left, m_Pnt.y + rc.top, m_szDesc[i], GameDataSetQuery()->GetStr ( 10049 ), 12, 0 ) ;
			}
			if ( strlen ( m_szPower[i] ) != 0 )
			{
				::GetWindowRect ( m_pStaPower[i]->m_hWnd, rc ) ;
				this->ScreenToClient ( rc ) ;
				ShowColorText ( m_Pnt.x + rc.left, m_Pnt.y + rc.top, m_szPower[i], GameDataSetQuery()->GetStr ( 10049 ), 12, 0 ) ;
			}
			::GetWindowRect ( m_pStaAmount[i]->m_hWnd, rc ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			if ( ::PtInRect ( rc, pt ) && strlen ( m_szTip[i] ) != 0 )
			{
				this->ScreenToClient ( rc ) ;
				ShowTipText ( m_szTip[i], m_Pnt.x + rc.right + 10, m_Pnt.y + rc.top, 20, 0xFFFFFF, 0 ) ;
			}
		}

		for ( int nRow = 1; nRow < SYNAPPOINT_ROW_AMOUNT; nRow++ )
		{
			USHORT usRank = ( USHORT )m_nRank[nRow] ;
			if ( g_objHero.IsSynRankFull ( usRank ) )
			{
				m_pImgFull[nRow - 1]->CWnd::EnableWindow ( true ) ;
				if ( m_pImgFull[nRow - 1]->CWnd::IsWindowEnabled () )
					m_pImgFull[nRow - 1]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( nRow >= 1 && nRow <= 5 && m_pChkRank[nRow]->IsMouseFocus () )
				{
					CRect rcChk ;
					::GetWindowRect ( m_pChkRank[nRow]->m_hWnd, rcChk ) ;
					this->ScreenToClient ( rcChk ) ;
					char szTip[256] = { 0 } ;
					if ( g_objHero.IsSynRank602 ( usRank ) )
					{
						char* pszRank = CPlayer::GetRankName ( usRank, g_objHero.GetDataEBC () ) ;
						if ( pszRank )
							sprintf ( szTip, GameDataSetQuery()->GetStr ( 160540 ), pszRank ) ;
					}
					else
					{
						char* pszRank = CPlayer::GetRankName ( usRank, g_objHero.GetDataEBC () ) ;
						if ( pszRank )
							sprintf ( szTip, GameDataSetQuery()->GetStr ( 160408 ), pszRank ) ;
					}
					ShowTipText ( szTip, m_Pnt.x + rcChk.left, m_Pnt.y + rcChk.top, 15, 0xFFFFFF, 0 ) ;
				}
			}
			else
				m_pImgFull[nRow - 1]->CWnd::EnableWindow ( false ) ;
		}
	}
	return true ;
}

void CDlgSynAppoint::UpdateMember()
{
	ResetMember () ;
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( !pMember )
		return ;
	char szText[256] = { 0 } ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 161370 ), pMember->szName ) ;
	m_StaMember.SetWindowText ( szText ) ;
	UCHAR ucType = g_objHero.GetDataEBC () ;
	DWORD dwAmount = 0 ;
	DWORD dwLimit = 0 ;
	for ( int i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
	{
		USHORT usRank = ( USHORT )m_nRank[i] ;
		char* pszRank = CPlayer::GetRankName ( usRank, ucType ) ;
		if ( pszRank )
		{
			char szName[128] = { 0 } ;
			strcpy ( szName, pszRank ) ;
			CMyShellApp::StringChange ( szName, 0 ) ;
			m_pStaRank[i]->SetWindowText ( szName ) ;
		}
		if ( i == 0 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160424 ) ) ;
		else if ( i == 5 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 161371 ) ) ;
		else
			sprintf ( szText, GameDataSetQuery()->GetStr ( 160417 ), g_objHero.GetSpecialRankValue ( usRank ) ) ;
		strncpy ( m_szDesc[i], szText, strlen ( szText ) ) ;
		( &m_szDesc[0][0] )[i * 256 + sizeof ( m_szDesc ) - 1] = 0 ;
		ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161372 ), pTotem->GetTotemPower ( usRank ) ) ;
		strncpy ( m_szPower[i], szText, strlen ( szText ) ) ;
		( &m_szPower[0][0] )[i * 256 + sizeof ( m_szPower ) - 1] = 0 ;
		g_objHero.GetSynRankData ( usRank, &dwLimit, &dwAmount ) ;
		sprintf ( szText, "%d/%d", dwAmount, dwLimit ) ;
		m_pStaAmount[i]->SetWindowText ( szText ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 161373 ), pszRank, dwAmount, dwLimit, pszRank ) ;
		strncpy ( m_szTip[i], szText, strlen ( szText ) ) ;
		if ( i == 0 ) m_szTip[SYNAPPOINT_ROW_AMOUNT - 1][255] = 0 ;
	}
}

void CDlgSynAppoint::ResetMember()
{
	if ( !m_bCreated )
		return ;
	m_StaMember.SetWindowText ( "" ) ;
	m_StaRank0.SetWindowText ( "" ) ;
	m_StaRank1.SetWindowText ( "" ) ;
	m_StaRank2.SetWindowText ( "" ) ;
	m_StaRank3.SetWindowText ( "" ) ;
	m_StaRank4.SetWindowText ( "" ) ;
	m_StaRank5.SetWindowText ( "" ) ;
	m_StaDesc1.SetWindowText ( "" ) ;
	m_StaDesc2.SetWindowText ( "" ) ;
	m_StaDesc3.SetWindowText ( "" ) ;
	m_StaDesc4.SetWindowText ( "" ) ;
	m_StaDesc5.SetWindowText ( "" ) ;
	m_wRank = 0 ;
	for ( int i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
	{
		m_pChkRank[i]->SetCheckValue ( 0 ) ;
		m_pBtnDetail[i]->SetCurFrame ( 0 ) ;
		m_pStaDesc[i]->SetWindowText ( NULL ) ;
		m_pStaPower[i]->SetWindowText ( NULL ) ;
	}
	for ( int j = 0; j < SYNAPPOINT_FULL_AMOUNT; j++ )
		m_pImgFull[j]->CWnd::EnableWindow ( false ) ;
	memset ( m_szDesc, 0, sizeof ( m_szDesc ) ) ;
	memset ( m_szPower, 0, sizeof ( m_szPower ) ) ;
	memset ( m_szTip, 0, sizeof ( m_szTip ) ) ;
}

void CDlgSynAppoint::OnBtnOk()
{
	if ( m_wRank == 0 || g_objHero.IsSynRankFull ( m_wRank ) )
		return ;
	if ( g_objHero.IsSynRank602 ( m_wRank ) && !this->CheckMember () )
		return ;
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( pMember && m_wRank < pMember->usRank )
	{
		CDlgSynAppoint::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1B9, m_idMember ) ;
		return ;
	}
	this->Appoint () ;
}

void CDlgSynAppoint::OnChkRank2()
{
	this->SelectRank ( 2 ) ;
	m_wRank = 880 ;
	this->QueryRankMember () ;
}

void CDlgSynAppoint::OnChkRank4()
{
	this->SelectRank ( 4 ) ;
	m_wRank = 680 ;
	this->QueryRankMember () ;
}

void CDlgSynAppoint::OnChkRank3()
{
	this->SelectRank ( 3 ) ;
	m_wRank = 840 ;
	this->QueryRankMember () ;
}

void CDlgSynAppoint::OnChkRank0()
{
	this->SelectRank ( 0 ) ;
	m_wRank = 990 ;
	this->QueryRankMember () ;
}

void CDlgSynAppoint::OnChkRank1()
{
	this->SelectRank ( 1 ) ;
	m_wRank = 980 ;
	this->QueryRankMember () ;
}

void CDlgSynAppoint::OnChkRank5()
{
	this->SelectRank ( 5 ) ;
	m_wRank = g_objHero.GetHeroRank602 () ;
}

void CDlgSynAppoint::SelectRank( int nRow )
{
	if ( nRow < 0 || nRow > 5 )
		return ;
	for ( int i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
	{
		m_pChkRank[i]->SetCheckValue ( 0 ) ;
		m_pStaRank[i]->SetFontColor ( 0xC69608 ) ;
	}
	m_pChkRank[nRow]->SetCheckValue ( 1 ) ;
	m_pStaRank[nRow]->SetFontColor ( 0xFFFFFF ) ;
}

void CDlgSynAppoint::QueryRankMember()
{
	if ( m_wRank == 980 || m_wRank == 880 || m_wRank == 840 || m_wRank == 680 )
		g_objHero.SendName109 ( m_idMember, 1 ) ;
}

void CDlgSynAppoint::Appoint()
{
	if ( m_wRank == 990 )
	{
		g_objHero.SetSynMemberRank ( m_idMember, 0 ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	if ( g_objHero.IsSynRank602 ( m_wRank ) )
	{
		g_objHero.SetSynMemberRank ( m_idMember, m_wRank ) ;
		this->EnableWindow ( false ) ;
		return ;
	}
	int nCost = g_objHero.GetSpecialRankValue ( m_wRank ) ;
	if ( g_objHero.GetEmoney () < ( DWORD )nCost )
	{
		if ( m_wRank == g_objHero.GetSyndicateRank () )
			::PostCmd ( CMD_NORMAL + 197, 160411 ) ;
		else
			CDlgSynAppoint::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1B8, 0 ) ;
		return ;
	}
	g_objHero.SetSynMemberRank ( m_idMember, m_wRank ) ;
	IRoleData* pRoleData = RoleDataQuery () ;
	IRoleData* pRoleData2 = RoleDataQuery () ;
	pRoleData2->PlaySound ( pRoleData->GetSoundEvent ( 10039 ), 0, 0, 0, 0, 100 ) ;
	this->EnableWindow ( false ) ;
}

bool CDlgSynAppoint::CheckMember()
{
	SynMemberInfo* pMember = g_objHero.FindSynMember ( m_idMember ) ;
	if ( !pMember )
		return false ;
	bool bResult = true ;
	if ( !pMember->bOnLine )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160541 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		bResult = false ;
	}
	else if ( !g_objPlayerSet.GetPlayer ( m_idMember, false ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160542 ), 0x7D5, 0xFF0000, 0, false, false ) ;
		bResult = false ;
	}
	else if ( ( ( int )pMember->usRank / 10 ) % 10 == 1 )
	{
		char szMsg[256] = { 0 } ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160545 ), pMember->szName ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		bResult = false ;
	}
	else if ( pMember->usRank == 602 && g_objHero.FindRecord63AC ( m_idMember ) )
	{
		char szMsg[256] = { 0 } ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160543 ), pMember->szName ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		bResult = false ;
	}
	else if ( pMember->usRank >= 602 )
	{
		char szMsg[256] = { 0 } ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160602 ), pMember->szName ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		bResult = false ;
	}
	return bResult ;
}

BOOL CDlgSynAppoint::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		int i ;
		for ( i = 0; i < SYNAPPOINT_ROW_AMOUNT; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pBtnDetail[i]->m_hWnd, rc ) ;
			if ( ::PtInRect ( rc, pt ) )
				break ;
		}
		if ( i < SYNAPPOINT_ROW_AMOUNT )
		{
			if ( i == 5 )
			{
				FeatureHubQuery ()->SetData1EC ( 603 ) ;
				g_objHero.SendName115 () ;
				CDlgSynAppoint::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1EF, 603 ) ;
			}
			else
			{
				FeatureHubQuery ()->SetData1EC ( m_nRank[i] ) ;
				FeatureHubQuery ()->QueryEntry1BC ( ( USHORT )m_nRank[i] ) ;
				CDlgSynAppoint::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1EF, m_nRank[i] ) ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgSynAppoint::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgSynAppoint::OnBtnClose()
{
	this->EnableWindow(false);
}
