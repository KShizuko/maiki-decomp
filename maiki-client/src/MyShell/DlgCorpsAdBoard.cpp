#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsAdBoard.h"
#include "MyShellDlg.h"

#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCorpsAdBoard::CDlgCorpsAdBoard(CWnd* pParent )
	: CMyDialog(CDlgCorpsAdBoard::IDD, pParent)
{
	m_idAd = 0 ;
	m_nState = -1 ;
}


void CDlgCorpsAdBoard::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3243, m_StaText);
	DDX_Control(pDX, 1528, m_BtnDetail);
}


BEGIN_MESSAGE_MAP(CDlgCorpsAdBoard, CMyDialog)
	ON_BN_CLICKED(1528, OnBtnDetail)
END_MESSAGE_MAP()

BOOL CDlgCorpsAdBoard::Show( int nX, int nY )
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x + nX, m_Pnt.y + nY ) ;
		m_StaText.Show ( m_Pnt.x + nX, m_Pnt.y + nY ) ;
		m_BtnDetail.Show ( m_Pnt.x + nX, m_Pnt.y + nY ) ;
	}
	return true ;
}

BOOL CDlgCorpsAdBoard::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaText.Init(rect.left, rect.top, 2);
	m_StaText.SetFontSize(6, 12);
	m_StaText.SetFontName(1);
	m_StaText.SetFontColor(0xC69608);
	m_BtnDetail.Init(rect.left, rect.top, "Particular_SM");

	m_strBg = "Corps_ad_npcBG" ;
	return TRUE;
}

void CDlgCorpsAdBoard::SetAd( OBJID idAd, int nState, const std::string& strText )
{
	if ( !m_bCreated )
		return ;
	m_StaText.SetWindowText ( NULL ) ;
	m_idAd = idAd ;
	m_nState = nState ;
	if ( strText.size () > 0 )
		m_StaText.SetWindowText ( strText.c_str () ) ;
}

void CDlgCorpsAdBoard::OnBtnDetail()
{
	FeatureHubQuery ()->SendMsg1043ById ( m_idAd, 0 ) ;
	CDlgCorpsAdBoard::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2C9, 0 ) ;
}
