#include "stdafx.h"
#include "myshell.h"
#include "DlgRetrieveNotice.h"

#include "Item.h"
#include "FeatureHub.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgRetrieveNotice::CDlgRetrieveNotice(CWnd* pParent )
	: CMyDialog(CDlgRetrieveNotice::IDD, pParent)
{
}


void CDlgRetrieveNotice::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2302, m_StaText);
	DDX_Control(pDX, 1193, m_BtnGoto);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgRetrieveNotice, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1193, OnBtnGoto)
END_MESSAGE_MAP()

BOOL CDlgRetrieveNotice::Show()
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
		m_StaText.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnGoto.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgRetrieveNotice::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgRetrieveNotice::OnBtnClose()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x285, 0 ) ;
}

void CDlgRetrieveNotice::OnBtnGoto()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x286, 0 ) ;
}

BOOL CDlgRetrieveNotice::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_StaText.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaText.SetFontName ( 1 ) ;
	m_StaText.SetFontSize ( 7, 14 ) ;
	m_BtnGoto.Init ( rect.left, rect.top, "equip_goto", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_strBg = "equip_tishi" ;
	return TRUE;
}

void CDlgRetrieveNotice::SetNotice()
{
	m_StaText.SetWindowText ( NULL ) ;
	ItemTypeInfo infoType ;
	int nSource = 0 ;
	DWORD dwType = 0 ;
	DWORD dwData = 0 ;
	DWORD dwOrder = 0 ;
	FeatureHubQuery ()->GetData15C ( &nSource, &dwType, &dwData, &dwOrder ) ;
	if ( dwType != 3 && dwType != 4 )
	{
		if ( !CItem::s_ItemData.GetItemTypeInfo ( dwData, infoType ) )
			return ;
	}
	char szText[256] = "" ;
	if ( nSource == 0 )
	{
		switch ( dwType )
		{
		case 1:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161344 ), dwOrder ) ;
			break ;
		case 2:
			if ( ( infoType.uID % 10000000 ) / 10000 == 108 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161359 ), dwOrder ) ;
			else
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161343 ), dwOrder ) ;
			break ;
		case 3:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161346 ), dwData, dwOrder ) ;
			break ;
		case 4:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161345 ), dwData, dwOrder ) ;
			break ;
		}
	}
	else if ( nSource == 1 )
	{
		switch ( dwType )
		{
		case 1:
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = infoType.szName.GetString () ;
				const char* pszFmt = pDataSet->GetStr ( 161309 ) ;
				sprintf ( szText, pszFmt, pszName, dwOrder ) ;
			}
			break ;
		case 2:
			if ( ( infoType.uID % 10000000 ) / 10000 == 108 )
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = infoType.szName.GetString () ;
				const char* pszFmt = pDataSet->GetStr ( 161363 ) ;
				sprintf ( szText, pszFmt, pszName, dwOrder ) ;
			}
			else
			{
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszName = infoType.szName.GetString () ;
				const char* pszFmt = pDataSet->GetStr ( 161306 ) ;
				sprintf ( szText, pszFmt, pszName, dwOrder ) ;
			}
			break ;
		case 3:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161307 ), dwData, dwOrder ) ;
			break ;
		case 4:
			sprintf ( szText, GameDataSetQuery()->GetStr ( 161308 ), dwData, dwOrder ) ;
			break ;
		}
	}
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaText.SetWindowText ( szText ) ;
}

CDlgOccupyNotice::CDlgOccupyNotice(CWnd* pParent )
	: CMyDialog(CDlgOccupyNotice::IDD, pParent)
{
}


void CDlgOccupyNotice::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2227, m_StaInfo);
	DDX_Control(pDX, 2412, m_BtnConfirm);
}


BEGIN_MESSAGE_MAP(CDlgOccupyNotice, CMyDialog)
	ON_BN_CLICKED(2412, OnBtnConfirm)
END_MESSAGE_MAP()

BOOL CDlgOccupyNotice::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgOccupyNotice::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "Fam-SeiConfirm", 0, 0, "NULL", 0 ) ;
	m_StaInfo.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaInfo.SetFontName ( 0 ) ;
	m_StaInfo.SetFontType ( 3 ) ;
	m_StaInfo.SetFontSize ( 8, 16 ) ;
	m_StaInfo.SetFontColor ( 0xC69608 ) ;
	m_strBg = "Fam-SeizesInfoBG" ;
	return TRUE;
}

void CDlgOccupyNotice::OnBtnConfirm()
{
	EnableWindow ( false ) ;
}

void CDlgOccupyNotice::SetInfo( int nDays, const char* pszName, int nBonus )
{
	char szText[512] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127237 ), nDays, pszName, nBonus ) ;
	CMyShellApp::StringChange ( szText, 0 ) ;
	m_StaInfo.SetWindowText ( szText ) ;
}
