#include "stdafx.h"
#include "myshell.h"
#include "DlgContributeRank.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgContributeRank::CDlgContributeRank(CWnd* pParent )
	: CMyDialog(CDlgContributeRank::IDD, pParent)
{
}


void CDlgContributeRank::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 2518, m_BtnEmoney);
	DDX_Control(pDX, 2511, m_BtnAll);
	DDX_Control(pDX, 2512, m_BtnFinance);
	DDX_Control(pDX, 2515, m_BtnExploit);
	DDX_Control(pDX, 2513, m_BtnEud);
	DDX_Control(pDX, 2514, m_BtnEducate);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 2524, m_StaDesc);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2516, m_BtnRedRose);
	DDX_Control(pDX, 2517, m_BtnWhiteRose);
}


BEGIN_MESSAGE_MAP(CDlgContributeRank, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2514, OnBtnEducate)
	ON_BN_CLICKED(2513, OnBtnEud)
	ON_BN_CLICKED(2515, OnBtnExploit)
	ON_BN_CLICKED(2512, OnBtnFinance)
	ON_BN_CLICKED(2511, OnBtnAll)
	ON_BN_CLICKED(2516, OnBtnRedRose)
	ON_BN_CLICKED(2517, OnBtnWhiteRose)
	ON_BN_CLICKED(2518, OnBtnEmoney)
END_MESSAGE_MAP()

void CDlgContributeRank::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgContributeRank::OnBtnHelp()
{
}

void CDlgContributeRank::OnBtnEducate()
{
	this->SetPage ( 3 ) ;
}

void CDlgContributeRank::OnBtnEud()
{
	this->SetPage ( 5 ) ;
}

void CDlgContributeRank::OnBtnExploit()
{
	this->SetPage ( 4 ) ;
}

void CDlgContributeRank::OnBtnFinance()
{
	this->SetPage ( 2 ) ;
}

void CDlgContributeRank::OnBtnAll()
{
	this->SetPage ( 1 ) ;
}

void CDlgContributeRank::OnBtnRedRose()
{
	this->SetPage ( 7 ) ;
}

void CDlgContributeRank::OnBtnWhiteRose()
{
	this->SetPage ( 8 ) ;
}

void CDlgContributeRank::OnBtnEmoney()
{
	this->SetPage ( 6 ) ;
}

LRESULT CDlgContributeRank::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgContributeRank::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaDesc.Init(rect.left, rect.top, 2);
	m_StaDesc.SetWindowText("");
	m_StaDesc.SetFontType(2);
	m_StaDesc.SetFontColor(0xAEAFB1);
	m_StaDesc.SetFontSize(7, 14);
	m_BtnAll.Init(rect.left, rect.top, "AllOffer");
	m_BtnFinance.Init(rect.left, rect.top, "FinanceOffer");
	m_BtnExploit.Init(rect.left, rect.top, "ExploitOffer");
	m_BtnEud.Init(rect.left, rect.top, "EudOffer");
	m_BtnEducate.Init(rect.left, rect.top, "EducateOffer");
	m_BtnEmoney.Init(rect.left, rect.top, "EmoOffer");
	m_BtnRedRose.Init(rect.left, rect.top, "rrose");
	m_BtnWhiteRose.Init(rect.left, rect.top, "wrose");

	m_strBg = "nsrim4";
	return TRUE;
}

BOOL CDlgContributeRank::Show()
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
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDesc.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnAll.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnFinance.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnExploit.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnEud.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnEducate.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnEmoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnRedRose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnWhiteRose.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgContributeRank::SetPage ( int nPage )
{
	if ( nPage < 1 || nPage > 8 )
		return ;
	m_StaDesc.SetWindowText ( "" ) ;
	int nStr[8] = { 160349, 160350, 160352, 160351, 160454, 190003, 127229, 127230 } ;
	std::string strDesc ;
	if ( GameDataSetQuery()->GetStr ( nStr[nPage - 1] ) )
		strDesc = GameDataSetQuery()->GetStr ( nStr[nPage - 1] ) ;
	CMyShellApp::StringChange ( strDesc.c_str (), 0 ) ;
	m_StaDesc.SetWindowText ( strDesc.c_str () ) ;

	char szTitle[128] = "" ;
	nStr[0] = 160342 ;
	nStr[1] = 160343 ;
	nStr[2] = 160344 ;
	nStr[3] = 160345 ;
	nStr[4] = 160346 ;
	nStr[5] = 190000 ;
	nStr[6] = 127227 ;
	nStr[7] = 127228 ;
	IGameDataSet* pDataSetTail = GameDataSetQuery () ;
	IGameDataSet* pDataSetName = GameDataSetQuery () ;
	const char* pszTail = pDataSetTail->GetStr ( 160637 ) ;
	const char* pszName = pDataSetName->GetStr ( nStr[nPage - 1] ) ;
	sprintf ( szTitle, "%s%s", pszName, pszTail ) ;
	m_StaTitle.SetWindowText ( szTitle ) ;
}
