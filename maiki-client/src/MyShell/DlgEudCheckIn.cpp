#include "stdafx.h"
#include "myshell.h"
#include "DlgEudCheckIn.h"
#include "Hero.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudCheckIn::CDlgEudCheckIn(CWnd* pParent )
	: CMyDialog(CDlgEudCheckIn::IDD, pParent)
{
	m_nSel = 0 ;
	m_pStaContri[0] = &m_StaContri1 ;
	m_pStaContri[1] = &m_StaContri2 ;
	m_pStaContri[2] = &m_StaContri3 ;
	m_pStaContri[3] = &m_StaContri4 ;
	m_pStaContri[4] = &m_StaContri5 ;
	m_pStaContri[5] = &m_StaContri6 ;
	m_pStaContri[6] = &m_StaContri7 ;
	m_pStaContri[7] = &m_StaContri8 ;
	m_pStaContri[8] = &m_StaContri9 ;
	m_pStaContri[9] = &m_StaContri10 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaName[5] = &m_StaName6 ;
	m_pStaName[6] = &m_StaName7 ;
	m_pStaName[7] = &m_StaName8 ;
	m_pStaName[8] = &m_StaName9 ;
	m_pStaName[9] = &m_StaName10 ;
	m_pStaStar[0] = &m_StaStar1 ;
	m_pStaStar[1] = &m_StaStar2 ;
	m_pStaStar[2] = &m_StaStar3 ;
	m_pStaStar[3] = &m_StaStar4 ;
	m_pStaStar[4] = &m_StaStar5 ;
	m_pStaStar[5] = &m_StaStar6 ;
	m_pStaStar[6] = &m_StaStar7 ;
	m_pStaStar[7] = &m_StaStar8 ;
	m_pStaStar[8] = &m_StaStar9 ;
	m_pStaStar[9] = &m_StaStar10 ;
	m_pBtnLogOn[0] = &m_BtnLogOn1 ;
	m_pBtnLogOn[1] = &m_BtnLogOn2 ;
	m_pBtnLogOn[2] = &m_BtnLogOn3 ;
	m_pBtnLogOn[3] = &m_BtnLogOn4 ;
	m_pBtnLogOn[4] = &m_BtnLogOn5 ;
	m_pBtnLogOn[5] = &m_BtnLogOn6 ;
	m_pBtnLogOn[6] = &m_BtnLogOn7 ;
	m_pBtnLogOn[7] = &m_BtnLogOn8 ;
	m_pBtnLogOn[8] = &m_BtnLogOn9 ;
	m_pBtnLogOn[9] = &m_BtnLogOn10 ;
}


void CDlgEudCheckIn::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1115, m_BtnRight);
	DDX_Control(pDX, 1463, m_BtnLeft);
	DDX_Control(pDX, 1865, m_StaDetail);
	DDX_Control(pDX, 1867, m_StaContri1);
	DDX_Control(pDX, 1870, m_StaContri2);
	DDX_Control(pDX, 1873, m_StaContri3);
	DDX_Control(pDX, 1876, m_StaContri4);
	DDX_Control(pDX, 1879, m_StaContri5);
	DDX_Control(pDX, 1882, m_StaContri6);
	DDX_Control(pDX, 1885, m_StaContri7);
	DDX_Control(pDX, 1888, m_StaContri8);
	DDX_Control(pDX, 1891, m_StaContri9);
	DDX_Control(pDX, 1894, m_StaContri10);
	DDX_Control(pDX, 1862, m_StaNameTitle);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1863, m_StaStarTitle);
	DDX_Control(pDX, 1864, m_StaContriTitle);
	DDX_Control(pDX, 1866, m_StaStar1);
	DDX_Control(pDX, 1869, m_StaStar2);
	DDX_Control(pDX, 1872, m_StaStar3);
	DDX_Control(pDX, 1875, m_StaStar4);
	DDX_Control(pDX, 1878, m_StaStar5);
	DDX_Control(pDX, 1881, m_StaStar6);
	DDX_Control(pDX, 1884, m_StaStar7);
	DDX_Control(pDX, 1887, m_StaStar8);
	DDX_Control(pDX, 1890, m_StaStar9);
	DDX_Control(pDX, 1893, m_StaStar10);
	DDX_Control(pDX, 1476, m_StaName1);
	DDX_Control(pDX, 1477, m_StaName2);
	DDX_Control(pDX, 1478, m_StaName3);
	DDX_Control(pDX, 1392, m_StaName4);
	DDX_Control(pDX, 1393, m_StaName5);
	DDX_Control(pDX, 1394, m_StaName6);
	DDX_Control(pDX, 1395, m_StaName7);
	DDX_Control(pDX, 1479, m_StaName8);
	DDX_Control(pDX, 1480, m_StaName9);
	DDX_Control(pDX, 1481, m_StaName10);
	DDX_Control(pDX, 1619, m_BtnLogOn1);
	DDX_Control(pDX, 1620, m_BtnLogOn2);
	DDX_Control(pDX, 1621, m_BtnLogOn3);
	DDX_Control(pDX, 1622, m_BtnLogOn4);
	DDX_Control(pDX, 1623, m_BtnLogOn5);
	DDX_Control(pDX, 1624, m_BtnLogOn6);
	DDX_Control(pDX, 1625, m_BtnLogOn7);
	DDX_Control(pDX, 1626, m_BtnLogOn8);
	DDX_Control(pDX, 1627, m_BtnLogOn9);
	DDX_Control(pDX, 1628, m_BtnLogOn10);
	DDX_Control(pDX, 2456, m_BtnEudTotem);
	DDX_Control(pDX, 2464, m_BtnTotemBookIn);
	DDX_Control(pDX, 2465, m_BtnRankInfo);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 2234, m_BtnOk);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgEudCheckIn, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2234, OnBtnOk)
	ON_BN_CLICKED(2465, OnBtnOk)
	ON_BN_CLICKED(2464, OnBtnOk)
	ON_BN_CLICKED(2456, OnBtnOk)
	ON_BN_CLICKED(1619, OnBtnLogOn1)
	ON_BN_CLICKED(1628, OnBtnLogOn10)
	ON_BN_CLICKED(1620, OnBtnLogOn2)
	ON_BN_CLICKED(1621, OnBtnLogOn3)
	ON_BN_CLICKED(1622, OnBtnLogOn4)
	ON_BN_CLICKED(1623, OnBtnLogOn5)
	ON_BN_CLICKED(1624, OnBtnLogOn6)
	ON_BN_CLICKED(1625, OnBtnLogOn7)
	ON_BN_CLICKED(1626, OnBtnLogOn8)
	ON_BN_CLICKED(1627, OnBtnLogOn9)
	ON_BN_CLICKED(1463, OnBtnLeft)
	ON_BN_CLICKED(1115, OnBtnRight)
END_MESSAGE_MAP()

void CDlgEudCheckIn::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgEudCheckIn::OnBtnOk()
{
}

LRESULT CDlgEudCheckIn::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nPage = 0 ;
			g_objHero.SendName107 ( 0 ) ;
		}
		else
		{
			this->ClearRows () ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudCheckIn::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(160636));
	m_StaNameTitle.Init(rect.left, rect.top, 3);
	m_StaContriTitle.Init(rect.left, rect.top, 3);
	m_StaStarTitle.Init(rect.left, rect.top, 3);
	m_StaNameTitle.SetWindowText(GameDataSetQuery()->GetStr(160354));
	m_StaContriTitle.SetWindowText(GameDataSetQuery()->GetStr(160346));
	m_StaStarTitle.SetWindowText(GameDataSetQuery()->GetStr(160355));
	m_StaDetail.Init(rect.left, rect.top, 2);

	for ( int i = 0 ; i < 10 ; i++ )
	{
		m_pStaContri[i]->Init(rect.left, rect.top, 0);
		m_pStaName[i]->Init(rect.left, rect.top, 0);
		m_pStaStar[i]->Init(rect.left, rect.top, 0);
		m_pBtnLogOn[i]->Init(rect.left, rect.top, "LogOn", 0, 0, "NULL", 2);
	}

	m_BtnRankInfo.Init(rect.left, rect.top, "SynQueue");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnClose.Init(rect.left, rect.top, "CorpsClose", 0, 0, "NULL", 2);
	m_BtnLeft.Init(rect.left, rect.top, "CorpsTurnLeft");
	m_BtnRight.Init(rect.left, rect.top, "CorpsTurnRight");

	this->ClearRows () ;

	m_strBg = "EudCheckInBG";
	return TRUE;
}

BOOL CDlgEudCheckIn::Show()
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

	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnRight.IsWindowEnabled () )
		m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnLeft.IsWindowEnabled () )
		m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNameTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaContriTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaStarTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0 ; i < 10 ; i++ )
	{
		m_pStaContri[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaStar[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnLogOn[i]->IsWindowEnabled () )
			m_pBtnLogOn[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgEudCheckIn::SetMode ( int nMode )
{
	if ( nMode < 1 || nMode > 5 )
		return ;
	m_nMode = nMode ;
	EnableWindow ( true ) ;
	for ( int i = 0 ; i < 10 ; i++ )
	{
		m_pStaContri[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaStar[i]->SetWindowText ( NULL ) ;
		m_pBtnLogOn[i]->EnableWindow ( false ) ;
	}
}

void CDlgEudCheckIn::ShowRows ()
{
	this->ClearRows () ;
	int nAmount = g_objHero.GetRecord27B0Amount () ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		if ( i >= 10 )
			break ;
		HeroRecord27B0* pRecord = g_objHero.GetRecord27B0 ( i ) ;
		m_pStaName[i]->SetWindowText ( pRecord->szName ) ;
		char szNum[255] = "" ;
		_itoa ( ( USHORT )pRecord->nData10, szNum, 10 ) ;
		m_pStaStar[i]->SetWindowText ( szNum ) ;
		_itoa ( pRecord->nData14, szNum, 10 ) ;
		m_pStaContri[i]->SetWindowText ( szNum ) ;
		m_pBtnLogOn[i]->EnableWindow ( true ) ;
	}
	int nTotal = g_objHero.GetData27E0 () ;
	m_BtnRight.EnableWindow ( m_nPage * 10 + nAmount < nTotal ) ;
	m_BtnLeft.EnableWindow ( m_nPage > 0 ) ;
}

void CDlgEudCheckIn::OnBtnLogOn1()	{ this->SelectRow ( 0 ) ; }
void CDlgEudCheckIn::OnBtnLogOn2()	{ this->SelectRow ( 1 ) ; }
void CDlgEudCheckIn::OnBtnLogOn3()	{ this->SelectRow ( 2 ) ; }
void CDlgEudCheckIn::OnBtnLogOn4()	{ this->SelectRow ( 3 ) ; }
void CDlgEudCheckIn::OnBtnLogOn5()	{ this->SelectRow ( 4 ) ; }
void CDlgEudCheckIn::OnBtnLogOn6()	{ this->SelectRow ( 5 ) ; }
void CDlgEudCheckIn::OnBtnLogOn7()	{ this->SelectRow ( 6 ) ; }
void CDlgEudCheckIn::OnBtnLogOn8()	{ this->SelectRow ( 7 ) ; }
void CDlgEudCheckIn::OnBtnLogOn9()	{ this->SelectRow ( 8 ) ; }
void CDlgEudCheckIn::OnBtnLogOn10()	{ this->SelectRow ( 9 ) ; }

void CDlgEudCheckIn::OnBtnLeft()
{
	if ( m_nPage != 0 )
	{
		m_nPage-- ;
		g_objHero.SendName107 ( m_nPage ) ;
	}
}

void CDlgEudCheckIn::OnBtnRight()
{
	int nNext = m_nPage + 1 ;
	if ( nNext * 10 <= g_objHero.GetData27E0 () )
	{
		m_nPage++ ;
		g_objHero.SendName107 ( m_nPage ) ;
	}
}

void CDlgEudCheckIn::ClearRows ()
{
	for ( int i = 0 ; i < 10 ; i++ )
	{
		m_pStaContri[i]->SetWindowText ( NULL ) ;
		m_pStaName[i]->SetWindowText ( NULL ) ;
		m_pStaStar[i]->SetWindowText ( NULL ) ;
		m_pBtnLogOn[i]->EnableWindow ( false ) ;
	}
	m_BtnRight.EnableWindow ( false ) ;
	m_BtnLeft.EnableWindow ( false ) ;
	m_nSel = 0 ;
}

void CDlgEudCheckIn::SelectRow ( int nRow )
{
	m_nSel = nRow ;
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 420, 0 ) ;
}

void CDlgEudCheckIn::CancelRegister ()
{
	g_objHero.SendRecord27B0 ( m_nSel ) ;
	g_objHero.SendName107 ( m_nPage ) ;
}
