#include "stdafx.h"
#include "myshell.h"
#include "DlgOfferTaxis.h"
#include "Hero.h"
#include "Player.h"
#include "Shop.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgOfferTaxis::CDlgOfferTaxis(CWnd* pParent )
	: CMyDialog(CDlgOfferTaxis::IDD, pParent)
{
	m_nCategory = 0 ;
	m_nPage = 0 ;
	m_pStaGrid[0][2] = &m_StaPosition3 ;
	m_nMode = -1 ;
	m_nSel = -1 ;
	m_pStaGrid[0][3] = &m_StaPosition4 ;
	m_pStaGrid[0][0] = &m_StaPosition1 ;
	m_pStaGrid[0][1] = &m_StaPosition2 ;
	m_pStaGrid[1][0] = &m_StaMinValue1 ;
	m_pStaGrid[1][1] = &m_StaMinValue2 ;
	m_pStaGrid[1][2] = &m_StaMinValue3 ;
	m_pStaGrid[1][3] = &m_StaMinValue4 ;
	m_pStaContri[0] = &m_StaContri1 ;
	m_pStaContri[1] = &m_StaContri2 ;
	m_pStaContri[2] = &m_StaContri3 ;
	m_pStaContri[3] = &m_StaContri4 ;
	m_pStaContri[4] = &m_StaContri5 ;
	m_pStaContriValue[0] = &m_StaContriValue1 ;
	m_pStaContriValue[1] = &m_StaContriValue2 ;
	m_pStaContriValue[2] = &m_StaContriValue3 ;
	m_pStaContriValue[3] = &m_StaContriValue4 ;
	m_pStaContriValue[4] = &m_StaContriValue5 ;
}


void CDlgOfferTaxis::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2525, m_StaContri5);
	DDX_Control(pDX, 2526, m_StaContriValue5);
	DDX_Control(pDX, 2524, m_StaRoseRank);
	DDX_Control(pDX, 2523, m_BtnMyEudemon);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 2521, m_BtnPageUp);
	DDX_Control(pDX, 2522, m_BtnPageDown);
	DDX_Control(pDX, 2507, m_StaPosition4);
	DDX_Control(pDX, 2506, m_StaPosition3);
	DDX_Control(pDX, 2505, m_StaPosition2);
	DDX_Control(pDX, 2504, m_StaPosition1);
	DDX_Control(pDX, 2471, m_StaFeedback);
	DDX_Control(pDX, 2502, m_StaPersonal);
	DDX_Control(pDX, 2511, m_StaMinValue4);
	DDX_Control(pDX, 2510, m_StaMinValue3);
	DDX_Control(pDX, 2509, m_StaMinValue2);
	DDX_Control(pDX, 2508, m_StaMinValue1);
	DDX_Control(pDX, 2503, m_StaMinTitle);
	DDX_Control(pDX, 2512, m_StaGuardMin);
	DDX_Control(pDX, 2516, m_StaContri4);
	DDX_Control(pDX, 2515, m_StaContri3);
	DDX_Control(pDX, 2514, m_StaContri2);
	DDX_Control(pDX, 2513, m_StaContri1);
	DDX_Control(pDX, 2520, m_StaContriValue4);
	DDX_Control(pDX, 2519, m_StaContriValue3);
	DDX_Control(pDX, 2518, m_StaContriValue2);
	DDX_Control(pDX, 2517, m_StaContriValue1);
	DDX_Control(pDX, 2470, m_StaRankTip);
	DDX_Control(pDX, 2462, m_StaRankTitle);
	DDX_Control(pDX, 2461, m_StaContriText);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2459, m_StaIdentityText);
	DDX_Control(pDX, 2458, m_StaIdentity);
	DDX_Control(pDX, 2460, m_StaContri);
	DDX_Control(pDX, 2457, m_StaNameText);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 2465, m_StaColIdentity);
	DDX_Control(pDX, 2466, m_StaColContri);
	DDX_Control(pDX, 2497, m_StaColPos);
	DDX_Control(pDX, 1620, m_LstRank);
	DDX_Control(pDX, 2469, m_BtnTotemBookIn);
	DDX_Control(pDX, 2467, m_BtnCorpsInfo);
	DDX_Control(pDX, 2468, m_BtnEudTotem);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2464, m_StaColName);
	DDX_Control(pDX, 1394, m_StaLevelText);
	DDX_Control(pDX, 1390, m_StaLevel);
	DDX_Control(pDX, 2463, m_BtnType);
	DDX_Control(pDX, 1528, m_BtnHowGain);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgOfferTaxis, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnHelp)
	ON_BN_CLICKED(1528, OnBtnHowGain)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2463, OnBtnType)
	ON_BN_CLICKED(2468, OnBtnEudTotem)
	ON_BN_CLICKED(2467, OnBtnCorpsInfo)
	ON_BN_CLICKED(2469, OnBtnTotemBookIn)
	ON_BN_CLICKED(2523, OnBtnMyEudemon)
	ON_BN_CLICKED(2522, OnBtnPageDown)
	ON_BN_CLICKED(2521, OnBtnPageUp)
END_MESSAGE_MAP()

void CDlgOfferTaxis::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgOfferTaxis::OnBtnHelp()
{
}

void CDlgOfferTaxis::OnBtnHowGain()
{
	if ( m_nMode == 0 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 460, m_nCategory ) ;
}

void CDlgOfferTaxis::OnBtnType()
{
	if ( !m_DlgType.m_bShow )
	{
		m_DlgType.EnableWindow ( 1 ) ;
		CRect rcPopup ;
		m_DlgType.GetDlgRect ( rcPopup ) ;
		CRect rect ;
		::GetWindowRect ( m_StaRankTitle.m_hWnd, &rect ) ;
		ScreenToClient ( &rect ) ;
		m_DlgType.MoveWindow ( rect.left, rect.bottom, rcPopup.Width (), rcPopup.Height (), 0 ) ;
	}
	else
	{
		m_DlgType.EnableWindow ( 0 ) ;
	}
}

void CDlgOfferTaxis::OnBtnEudTotem()
{
	::PostCmd ( CMD_NORMAL + 835, m_nMode ) ;
	EnableWindow ( false ) ;
}

void CDlgOfferTaxis::OnBtnCorpsInfo()
{
	if ( m_nMode == 0 )
	{
		::PostCmd ( CMD_NORMAL + 834, 0 ) ;
		EnableWindow ( false ) ;
	}
}

void CDlgOfferTaxis::OnBtnTotemBookIn()
{
	if ( m_nMode == 0 )
	{
		::PostCmd ( CMD_NORMAL + 421, 0 ) ;
		EnableWindow ( false ) ;
	}
}

LRESULT CDlgOfferTaxis::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			this->ResetPage ( 0 ) ;
			m_nPage = 0 ;
			GetParent ()->PostMessage ( WM_MY_MESSAGE, 489, 0 ) ;
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
		}
	}
	else if ( message == 0x150 )
	{
		int nSel = ::SendMessage ( m_DlgType.m_LstMsg.m_hWnd, LB_GETCURSEL, 0, 0 ) ;
		m_nCategory = nSel + 1 ;
		g_objHero.ClearRecord2780 () ;
		if ( m_nMode == 0 )
			g_objHero.SendName106 ( m_nCategory, 0 ) ;
		else
			g_objHero.SendName111 ( ( USHORT )m_nCategory, g_objHero.m_idData6360, 0 ) ;
		m_DlgType.EnableWindow ( 0 ) ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 462, m_nCategory ) ;
		m_nPage = 0 ;
	}
	else if ( message == LB_SETSEL )
	{
		if ( wParam == 1 )
		{
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
			char szName[16] = "" ;
			m_nSel = lParam ;
			if ( this->GetLineInfo ( lParam, szName ) && m_nSel != -1 )
			{
				int nData = ::SendMessage ( m_LstRank.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
				if ( m_nMode == 0 )
					g_objHero.SendName109 ( nData, 0 ) ;
				g_objHero.QuerySynMember ( szName ) ;
			}
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgOfferTaxis::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaName.Init(rect.left, rect.top, 3);
	m_StaName.SetWindowText(GameDataSetQuery()->GetStr(160333));
	m_StaName.SetFontColor(0xAEAFB1);
	m_StaNameText.Init(rect.left, rect.top, 3);
	m_StaNameText.SetStaticPosType(0);
	m_StaIdentity.Init(rect.left, rect.top, 3);
	m_StaIdentity.SetFontColor(0xAEAFB1);
	m_StaIdentity.SetWindowText(GameDataSetQuery()->GetStr(160334));
	m_StaIdentityText.Init(rect.left, rect.top, 3);
	m_StaIdentityText.SetStaticPosType(0);
	m_StaLevel.Init(rect.left, rect.top, 3);
	m_StaLevelText.Init(rect.left, rect.top, 0);
	m_StaContri.Init(rect.left, rect.top, 3);
	m_StaContri.SetFontColor(0xAEAFB1);
	m_StaContri.SetStaticPosType(0);
	m_StaContriText.Init(rect.left, rect.top, 3);
	m_BtnHowGain.Init(rect.left, rect.top, "HowGain");
	m_StaRankTitle.Init(rect.left, rect.top, 3, NULL, "CorpsBG02");
	m_StaRankTitle.SetStaticPosType(1);
	m_StaRankTitle.SetBkOffset(5, 5);
	m_BtnType.Init(rect.left, rect.top, "PublicBtnPageD");
	m_StaColPos.Init(rect.left, rect.top, 3);
	m_StaColPos.SetFontColor(0xAEAFB1);
	m_StaColPos.SetWindowText(GameDataSetQuery()->GetStr(160339));
	m_StaColName.Init(rect.left, rect.top, 3);
	m_StaColName.SetFontColor(0xAEAFB1);
	m_StaColName.SetWindowText(GameDataSetQuery()->GetStr(160340));
	m_StaColIdentity.Init(rect.left, rect.top, 3);
	m_StaColIdentity.SetFontColor(0xAEAFB1);
	m_StaColIdentity.SetWindowText(GameDataSetQuery()->GetStr(160334));
	m_StaColContri.Init(rect.left, rect.top, 3);
	m_StaColContri.SetFontColor(0xAEAFB1);

	m_LstRank.Init(rect.left, rect.top, NULL, 2);
	m_LstRank.SetListLine(4);
	m_LstRank.SetFontColor(0xFFFFFF);
	m_LstRank.SetParentCob(this);
	char szCol1[256] = "";
	char szCol2[256] = "";
	char szCol3[256] = "";
	strcpy(szCol1, GameDataSetQuery()->GetStr(160336));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160337));
	strcpy(szCol3, GameDataSetQuery()->GetStr(160338));
	m_LstRank.SetColumn(0, atoi(szCol1), atoi(szCol2), atoi(szCol3));

	m_BtnCorpsInfo.Init(rect.left, rect.top, "CorpsInfo");
	m_BtnEudTotem.Init(rect.left, rect.top, "EudTotem");
	m_BtnTotemBookIn.Init(rect.left, rect.top, "TotemBookIn");
	m_BtnMyEudemon.Init(rect.left, rect.top, "BookInEud");
	m_StaRankTip.Init(rect.left, rect.top, 3);
	m_StaRankTip.SetFontColor(0xAEAFB1);
	m_StaRankTip.SetWindowText(GameDataSetQuery()->GetStr(160359));
	m_StaRankTip.SetStaticPosType(0);

	m_DlgType.Register ( 490, this, 2, 0 ) ;
	m_DlgType.ShowWindow ( 5 ) ;
	m_DlgType.EnableWindow ( 0 ) ;
	m_DlgType.m_LstMsg.SetParentCob ( this ) ;
	m_DlgType.SetMode ( 0 ) ;

	m_StaPersonal.Init(rect.left, rect.top, 3, NULL, "Character03");
	m_StaPersonal.SetWindowText("");
	m_StaFeedback.Init(rect.left, rect.top, 2);
	m_StaFeedback.SetFontColor(0xAEAFB1);
	m_StaFeedback.SetFontType(0);
	m_StaRoseRank.Init(rect.left, rect.top, 2);
	m_StaRoseRank.SetFontColor(0xC69608);
	m_StaRoseRank.SetFontType(2);
	m_StaRoseRank.SetWindowText("");
	m_StaMinTitle.Init(rect.left, rect.top, 3, NULL, "Character04");
	m_StaMinTitle.SetWindowText("");

	for ( int i = 0 ; i < 4 ; i++ )
	{
		m_pStaGrid[0][i]->Init(rect.left, rect.top, 3);
		m_pStaGrid[0][i]->SetFontColor(0xAEAFB1);
		m_pStaGrid[0][i]->SetStaticPosType(0);
		m_pStaGrid[1][i]->Init(rect.left, rect.top, 3);
		m_pStaGrid[1][i]->SetStaticPosType(0);
	}
	for ( int j = 0 ; j < 5 ; j++ )
	{
		m_pStaContri[j]->Init(rect.left, rect.top, 3);
		m_pStaContri[j]->SetFontColor(0xAEAFB1);
		m_pStaContri[j]->SetStaticPosType(0);
		m_pStaContriValue[j]->Init(rect.left, rect.top, 3);
		m_pStaContriValue[j]->SetStaticPosType(0);
	}

	m_StaGuardMin.Init(rect.left, rect.top, 3);
	m_StaGuardMin.SetFontColor(0xCA3D2);
	m_StaPage.Init(rect.left, rect.top, 3);
	m_StaPage.SetFontColor(0xAEAFB1);
	m_BtnPageDown.Init(rect.left, rect.top, "CorpsTurnRight");
	m_BtnPageUp.Init(rect.left, rect.top, "CorpsTurnLeft");

	m_DlgFacState.Register ( 257, CDlgOfferTaxis::GetParent (), 2, 0 ) ;
	CRect rcState ;
	m_DlgFacState.GetDlgRect ( rcState ) ;
	m_DlgFacState.SetDlgPos ( rect.left - rcState.Width () - 100, rect.top, rcState.Width (), rcState.Height () ) ;
	m_DlgFacState.ShowWindow ( SW_SHOW ) ;
	m_DlgFacState.EnableWindow ( false ) ;

	this->ResetPage ( 0 ) ;

	m_strBg = "OfferTaxis100BG";
	return TRUE;
}

void CDlgOfferTaxis::ResetPage ( int nMode )
{
	if ( !m_bCreated )
		return ;
	m_nCategory = 0 ;
	::SendMessage ( m_LstRank.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
	m_StaTitle.SetWindowText ( "" ) ;
	m_StaContri.SetWindowText ( "" ) ;
	m_StaRankTitle.SetWindowText ( "" ) ;
	m_StaColContri.SetWindowText ( "" ) ;
	m_StaFeedback.SetWindowText ( "" ) ;
	m_StaRoseRank.SetWindowText ( "" ) ;
	m_StaRoseRank.EnableWindow ( false ) ;
	m_StaMinTitle.SetWindowText ( "" ) ;
	m_StaPage.SetWindowText ( "" ) ;
	m_StaGuardMin.SetWindowText ( "" ) ;
	for ( int i = 0 ; i < 4 ; i++ )
	{
		m_pStaGrid[0][i]->SetWindowText ( "" ) ;
		m_pStaGrid[1][i]->SetWindowText ( "" ) ;
	}
	for ( int j = 0 ; j < 5 ; j++ )
	{
		m_pStaContri[j]->SetWindowText ( "" ) ;
		m_pStaContriValue[j]->SetWindowText ( "" ) ;
	}
	m_BtnPageDown.EnableWindow ( false ) ;
	m_BtnPageUp.EnableWindow ( false ) ;
	if ( m_DlgType.IsWindowEnabled () )
		m_DlgType.EnableWindow ( 0 ) ;
	m_StaGuardMin.EnableWindow ( false ) ;
	m_StaNameText.SetWindowText ( NULL ) ;
	m_StaIdentityText.SetWindowText ( NULL ) ;
	m_StaContriText.SetWindowText ( NULL ) ;
	if ( nMode == 0 )
	{
		m_BtnCorpsInfo.ChangeImage ( "CorpsInfo" ) ;
		m_BtnTotemBookIn.ChangeImage ( "TotemBookIn" ) ;
		m_BtnMyEudemon.ChangeImage ( "BookInEud" ) ;
		m_BtnHowGain.ChangeImage ( "HowGain" ) ;
	}
	else if ( nMode == 1 )
	{
		m_BtnCorpsInfo.ChangeImage ( "CorpsInfo03" ) ;
		m_BtnTotemBookIn.ChangeImage ( "TotemBookIn03" ) ;
		m_BtnMyEudemon.ChangeImage ( "BookInEud03" ) ;
		m_BtnHowGain.ChangeImage ( "HowGain03" ) ;
	}
}

BOOL CDlgOfferTaxis::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
		{
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			pShowAni->Show ( 1, m_Pnt.x + 512, m_Pnt.y ) ;
		}

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaName.IsWindowEnabled () )
			m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNameText.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaIdentity.IsWindowEnabled () )
			m_StaIdentity.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaIdentityText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaContri.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaContriText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHowGain.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRankTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnType.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaColPos.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaColName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaColIdentity.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaColContri.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCorpsInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRankTip.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnEudTotem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnTotemBookIn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnMyEudemon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPersonal.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRoseRank.IsWindowEnabled () )
			m_StaRoseRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		else
			m_StaFeedback.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaGuardMin.IsWindowEnabled () )
			m_StaGuardMin.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown.IsWindowEnabled () )
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUp.IsWindowEnabled () )
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < 4 ; i++ )
		{
			m_pStaGrid[0][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaGrid[1][i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		for ( int j = 0 ; j < 5 ; j++ )
		{
			m_pStaContri[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaContriValue[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		m_DlgType.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgFacState.m_bShow )
			m_DlgFacState.Show () ;
		this->ShowLineTip () ;
	}
	return true ;
}

void CDlgOfferTaxis::ShowTopList ( int nCategory, int nMode )
{
	if ( nCategory <= 0 )
		nCategory = 1 ;
	else if ( nCategory >= 9 )
		nCategory = 8 ;
	this->ResetPage ( nMode ) ;
	m_nCategory = nCategory ;
	int nStr[8][2] =
	{
		{ 160342, 160342 },
		{ 160343, 160462 },
		{ 160344, 160463 },
		{ 160345, 160464 },
		{ 160346, 160465 },
		{ 190000, 190001 },
		{ 127225, 127227 },
		{ 127226, 127228 },
	} ;
	char szText[256] = "" ;
	m_nMode = nMode ;
	IGameDataSet* pDataSet1 = GameDataSetQuery () ;
	IGameDataSet* pDataSet2 = GameDataSetQuery () ;
	int nIdName = nStr[nCategory - 1][0] ;
	const char* pszName = pDataSet1->GetStr ( nIdName ) ;
	sprintf ( szText, pDataSet2->GetStr ( 160347 ), pszName ) ;
	m_StaTitle.SetWindowText ( szText ) ;
	m_StaName.EnableWindow ( true ) ;
	m_StaIdentity.EnableWindow ( true ) ;
	memset ( szText, 0, sizeof ( szText ) ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( nIdName ) ) ;
	if ( ( nCategory == 7 || nCategory == 8 ) && g_objHero.GetSex () == 1 )
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160342 ) ) ;
	strcat ( szText, ":" ) ;
	m_StaContri.SetWindowText ( szText ) ;

	if ( nMode == 0 )
	{
		m_StaNameText.SetWindowText ( g_objHero.GetName () ) ;
		m_StaIdentityText.SetWindowText ( g_objHero.GetSynRankName () ) ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		DWORD dwValue = 0 ;
		BOOL bValue = FALSE ;
		if ( nCategory == 1 )
		{
			_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
		}
		else if ( nCategory == 2 )
		{
			dwValue = g_objHero.GetData2768 () ;	bValue = TRUE ;
		}
		else if ( nCategory == 3 )
		{
			dwValue = g_objHero.GetData2774 () ;	bValue = TRUE ;
		}
		else if ( nCategory == 4 )
		{
			dwValue = g_objHero.GetData276C () ;	bValue = TRUE ;
		}
		else if ( nCategory == 5 )
		{
			dwValue = g_objHero.GetData2770 () ;	bValue = TRUE ;
		}
		else if ( nCategory == 6 )
		{
			dwValue = g_objHero.GetProfferEmoney () ;	bValue = TRUE ;
		}
		else if ( nCategory == 7 )
		{
			if ( g_objHero.GetSex () == 1 )
				_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
			else
			{
				if ( g_objHero.GetSynAttr637C ( 7, 0 ) != ( DWORD )-1 )
				{
					m_StaRoseRank.EnableWindow ( true ) ;
					char szRose[256] = "" ;
					UCHAR ucType = g_objHero.GetDataEBC () ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					DWORD dwMin = g_objHero.GetSynAttr637C ( 7, 0 ) ;
					char* pszRank = CPlayer::GetRankName ( 850, ucType ) ;
					sprintf ( szRose, pDataSet->GetStr ( 127247 ), pszRank, dwMin ) ;
					m_StaRoseRank.SetWindowText ( szRose ) ;
				}
				dwValue = g_objHero.GetData2778 () ;	bValue = TRUE ;
			}
		}
		else if ( nCategory == 8 )
		{
			if ( g_objHero.GetSex () == 1 )
				_i64toa ( g_objHero.GetData2768Sum (), szText, 10 ) ;
			else
			{
				if ( g_objHero.GetSynAttr637C ( 8, 0 ) != ( DWORD )-1 )
				{
					char szRose[128] = "" ;
					UCHAR ucType = g_objHero.GetDataEBC () ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					DWORD dwMin = g_objHero.GetSynAttr637C ( 8, 0 ) ;
					char* pszRank = CPlayer::GetRankName ( 850, ucType ) ;
					sprintf ( szRose, pDataSet->GetStr ( 127248 ), pszRank, dwMin ) ;
					m_StaRoseRank.SetWindowText ( szRose ) ;
					m_StaRoseRank.EnableWindow ( true ) ;
				}
				dwValue = g_objHero.GetData277C () ;	bValue = TRUE ;
			}
		}
		if ( bValue )
			_itoa ( dwValue, szText, 10 ) ;
		m_StaContriText.SetWindowText ( szText ) ;

		USHORT usRank = g_objHero.GetSyndicateRank () ;
		memset ( szText, 0, sizeof ( szText ) ) ;
		if ( usRank == 1000 || usRank == 990 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160455 ) ) ;
		else if ( ( usRank / 10 ) % 10 == 1 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160456 ) ) ;
		else if ( usRank == 980 || usRank == 880 || usRank == 840 || usRank == 680 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 160461 ) ) ;
		else if ( g_objHero.IsSynRank602 ( usRank ) )
		{
			UCHAR ucType1 = g_objHero.GetDataEBC () ;
			UCHAR ucType2 = ucType1 ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			char* pszRank1 = CPlayer::GetRankName ( 603, ucType1 ) ;
			char* pszRank2 = CPlayer::GetRankName ( 603, ucType2 ) ;
			sprintf ( szText, pDataSet->GetStr ( 160576 ), pszRank2, pszRank1 ) ;
		}
		else if ( m_nCategory == 1 )
		{
			USHORT usNext = 0 ;
			if ( this->GetNextRank ( usRank, 1, &usNext ) )
			{
				char* pszRank = CPlayer::GetRankName ( usNext, g_objHero.GetDataEBC () ) ;
				if ( pszRank != NULL )
					sprintf ( szText, GameDataSetQuery()->GetStr ( 160457 ), pszRank, pszRank ) ;
			}
		}
		else if ( g_objHero.GetSyndicateSynRank () >= 4 && g_objHero.GetSyndicateRank () < 850 )
		{
			USHORT usNext = 0 ;
			if ( this->GetNextRank ( usRank, m_nCategory, &usNext ) )
			{
				char* pszRank = CPlayer::GetRankName ( usNext, g_objHero.GetDataEBC () ) ;
				if ( pszRank != NULL )
				{
					IGameDataSet* pDataSet1 = GameDataSetQuery () ;
					IGameDataSet* pDataSet2 = GameDataSetQuery () ;
					IGameDataSet* pDataSet3 = GameDataSetQuery () ;
					IGameDataSet* pDataSet4 = GameDataSetQuery () ;
					const char* pszName1 = pDataSet1->GetStr ( nIdName ) ;
					const char* pszName2 = pDataSet2->GetStr ( nStr[nCategory - 1][1] ) ;
					const char* pszName3 = pDataSet3->GetStr ( nIdName ) ;
					sprintf ( szText, pDataSet4->GetStr ( 160458 ), pszName3, pszName2, pszRank, pszName1, pszRank ) ;
				}
			}
		}
		m_StaFeedback.SetWindowText ( szText ) ;
	}
	m_StaMinTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160451 ) ) ;

	WORD wRank[4] = { 890, 690, 590, 490 } ;
	UCHAR ucType = 0 ;
	int nSynLevel = 0 ;
	if ( m_nMode == 0 )
	{
		ucType = g_objHero.GetDataEBC () ;
		nSynLevel = g_objHero.GetSyndicateSynRank () ;
	}
	else if ( m_nMode == 1 )
	{
		ucType = g_objHero.GetSynInfo6328Data37 () ;
		SyndicateInfo* pInfo = g_objHero.GetSynInfo6328 () ;
		if ( pInfo != NULL )
			nSynLevel = pInfo->usRank ;
	}

	int nLine = 0 ;
	for ( int i = 0 ; i < 4 ; i++ )
	{
		DWORD dwMin = g_objHero.GetSynAttr636C ( wRank[i], m_nMode ) ;
		if ( dwMin == ( DWORD )-1 )
			continue ;
		char* pszRankName = CPlayer::GetRankName ( wRank[i], ucType ) ;
		if ( pszRankName == NULL )
			continue ;
		char szName[64] = "" ;
		strcpy ( szName, pszRankName ) ;
		strcat ( szName, ":" ) ;
		m_pStaGrid[0][nLine]->SetWindowText ( szName ) ;
		char szNum[128] = "" ;
		_itoa ( dwMin, szNum, 10 ) ;
		InsertComma ( szNum ) ;
		m_pStaGrid[1][nLine]->SetWindowText ( szNum ) ;
		nLine++ ;
	}

	if ( nSynLevel >= 4 )
	{
		char* pszRank = CPlayer::GetRankName ( 850, ucType ) ;
		if ( pszRank != NULL )
		{
			char szGuard[256] = "" ;
			sprintf ( szGuard, GameDataSetQuery()->GetStr ( 160452 ), pszRank ) ;
			m_StaGuardMin.SetWindowText ( szGuard ) ;
			m_StaGuardMin.EnableWindow ( true ) ;
		}
		int nType[5] = { 5, 3, 4, 2, 6 } ;
		int nGuard = 0 ;
		for ( int k = 0 ; k < 5 ; k++ )
		{
			DWORD dwMin = g_objHero.GetSynAttr637C ( nType[k], m_nMode ) ;
			if ( dwMin == ( DWORD )-1 )
				continue ;
			char szName[256] = "" ;
			strcpy ( szName, GameDataSetQuery()->GetStr ( nStr[nType[k] - 1][1] ) ) ;
			strcat ( szName, ":" ) ;
			m_pStaContri[nGuard]->SetWindowText ( szName ) ;
			char szNum[128] = "" ;
			_itoa ( dwMin, szNum, 10 ) ;
			InsertComma ( szNum ) ;
			m_pStaContriValue[nGuard]->SetWindowText ( szNum ) ;
			nGuard++ ;
		}
	}

	{
		IGameDataSet* pDataSetA = GameDataSetQuery () ;
		IGameDataSet* pDataSetB = GameDataSetQuery () ;
		const char* pszCat = pDataSetA->GetStr ( nIdName ) ;
		sprintf ( szText, pDataSetB->GetStr ( 160341 ), pszCat ) ;
	}
	m_StaRankTitle.SetWindowText ( szText ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( nIdName ) ) ;
	m_StaColContri.SetWindowText ( szText ) ;

	int nPageAmount = 0 ;
	int nAmount = 0 ;
	if ( m_nMode == 0 )
	{
		nPageAmount = g_objHero.m_dwData6368 ;
		nAmount = g_objHero.GetRecord2780Amount () ;
	}
	else if ( m_nMode == 1 )
	{
		nPageAmount = g_objHero.m_dwData64C0 ;
		nAmount = g_objHero.GetRecord2780Amount () ;
	}
	char szPage[256] = "" ;
	sprintf ( szPage, GameDataSetQuery()->GetStr ( 160460 ), m_nPage + 1, nPageAmount ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	if ( m_nPage == 0 )
	{
		m_BtnPageUp.EnableWindow ( false ) ;
		m_BtnPageDown.EnableWindow ( nPageAmount > 1 ) ;
	}
	else
	{
		m_BtnPageUp.EnableWindow ( true ) ;
		m_BtnPageDown.EnableWindow ( m_nPage + 1 != nPageAmount ) ;
	}

	int nStart = m_nPage * 10 ;
	int nEnd = nAmount ;
	if ( nAmount - nStart > 10 )
		nEnd = nStart + 10 ;
	for ( int nIndex = nStart ; nIndex < nEnd ; nIndex++ )
	{
		HeroRecord2780* pRecord = g_objHero.GetRecord2780 ( nIndex ) ;
		if ( pRecord == NULL )
			continue ;
		char szLine[128] = "" ;
		char szRankName[32] = "" ;
		char* pszRankName = CPlayer::GetRankName ( pRecord->wData14, ucType ) ;
		if ( pszRankName != NULL )
			strcpy ( szRankName, pszRankName ) ;
		sprintf ( szLine, "%-8d%-16s%-12s%12d", nIndex + 1, pRecord->szName, szRankName, pRecord->dwData10 ) ;
		::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
		int nLineIndex = nIndex % 10 ;
		if ( strcmp ( pRecord->szName, g_objHero.GetName () ) == 0 )
			m_LstRank.SetListRealIndex ( nLineIndex, 1 ) ;
		else
			m_LstRank.SetListRealIndex ( nLineIndex, pRecord->dwData04 != 0 ? 4 : -1 ) ;
	}
}

void CDlgOfferTaxis::OnBtnMyEudemon()
{
	if ( m_nMode == 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, 544, 0 ) ;
		EnableWindow ( false ) ;
	}
}

BOOL CDlgOfferTaxis::GetNextRank ( USHORT usRank, int nCategory, USHORT* pRank )
{
	if ( nCategory == 1 )
	{
		WORD wRank[4] = { 890, 690, 590, 490 } ;
		__int64 i64Sum = g_objHero.GetData2768Sum () ;
		for ( UINT i = 0 ; i < 4 ; i++ )
		{
			__int64 i64Min = ( int )g_objHero.GetSynAttr636C ( wRank[i], 0 ) ;
			if ( usRank < wRank[i] && i64Sum > i64Min && i64Min != -1 )
			{
				*pRank = wRank[i] ;
				return TRUE ;
			}
		}
		return FALSE ;
	}
	__int64 nValue = 0 ;
	if ( nCategory == 3 )
		nValue = ( int )g_objHero.GetData2774 () ;
	else if ( nCategory == 5 )
		nValue = ( int )g_objHero.GetData2770 () ;
	else if ( nCategory == 4 )
		nValue = ( int )g_objHero.GetData276C () ;
	else if ( nCategory == 2 )
		nValue = ( int )g_objHero.GetData2768 () ;
	else if ( nCategory == 6 )
		nValue = ( int )g_objHero.GetProfferEmoney () ;
	int nMin = g_objHero.GetSynAttr637C ( nCategory, 0 ) ;
	if ( usRank < 850 && nValue > nMin && nMin != -1 )
	{
		*pRank = 850 ;
		return TRUE ;
	}
	return FALSE ;
}

void CDlgOfferTaxis::OnBtnPageDown()
{
	int nPageAmount = 0 ;
	if ( m_nMode == 0 )
		nPageAmount = g_objHero.m_dwData6368 ;
	else if ( m_nMode == 1 )
		nPageAmount = g_objHero.m_dwData64C0 ;
	int nPage = m_nPage + 1 ;
	if ( nPage >= nPageAmount )
		return ;
	m_nPage = nPage ;
	int nAmount = g_objHero.GetRecord2780Amount () ;
	int nLoaded = ( nAmount % 10 == 0 ) ? nAmount / 10 : nAmount / 10 + 1 ;
	if ( nLoaded >= m_nPage + 1 )
		this->ShowTopList ( m_nCategory, m_nMode ) ;
	else if ( m_nMode == 0 )
		g_objHero.SendName106 ( m_nCategory, ( USHORT )m_nPage ) ;
	else if ( m_nMode == 1 )
		g_objHero.SendName111 ( ( USHORT )m_nCategory, g_objHero.m_idData6360, ( USHORT )m_nPage ) ;
}

void CDlgOfferTaxis::OnBtnPageUp()
{
	if ( m_nPage != 0 )
	{
		m_nPage-- ;
		this->ShowTopList ( m_nCategory, m_nMode ) ;
	}
}

bool CDlgOfferTaxis::GetLineInfo ( int nIndex, char* pszName )
{
	char szText[256] = "" ;
	::SendMessage ( m_LstRank.m_hWnd, LB_GETTEXT, nIndex, ( LPARAM )szText ) ;
	if ( strlen ( szText ) == 0 )
		return false ;
	char szRank[16] = "" ;
	int nNo = 0 ;
	int nContri = 0 ;
	if ( sscanf ( szText, "%d %s %s %d", &nNo, pszName, szRank, &nContri ) == 4 )
		return true ;
	return false ;
}

void CDlgOfferTaxis::ShowLineTip()
{
	BYTE btTop = ( BYTE )::SendMessage ( m_LstRank.m_hWnd, LB_GETTOPINDEX, 0, 0 ) ;
	BYTE btLines = m_LstRank.GetShowLineNum () ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	CPoint ptInt = m_LstRank.GetIntPoint () ;
	CPoint ptList = m_LstRank.GetListPoint () ;
	( void )ptList ;
	int nEnd = btTop + btLines ;
	for ( int i = btTop ; i < nEnd ; i++ )
	{
		RECT rect ;
		::SendMessage ( m_LstRank.m_hWnd, LB_GETITEMRECT, i, ( LPARAM )&rect ) ;
		::OffsetRect ( &rect, ptInt.x, ptInt.y ) ;
		if ( !m_DlgType.m_bShow && ::PtInRect ( &rect, pt ) )
			ShowTipText ( GameDataSetQuery()->GetStr ( 160701 ), m_Pnt.x + pt.x, m_Pnt.y + pt.y, 12, 0xFFFFFF, 0 ) ;
	}
}

void CDlgOfferTaxis::ShowMemberState()
{
	char szName[16] = "" ;
	if ( this->GetLineInfo ( m_nSel, szName ) )
	{
		if ( m_nMode == 0 )
			m_DlgFacState.SetFacState ( szName, 0 ) ;
		else if ( m_nMode == 1 )
			m_DlgFacState.SetFacState ( szName, 2 ) ;
	}
}
