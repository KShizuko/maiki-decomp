#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchaseType.h"

#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudPurchaseType::CDlgEudPurchaseType(CWnd* pParent )
	: CMyDialog(CDlgEudPurchaseType::IDD, pParent)
{
	m_nPage = 0 ;
}


void CDlgEudPurchaseType::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1465, m_Img1465);
	DDX_Control(pDX, 1464, m_Img1464);
	DDX_Control(pDX, 1463, m_Img1463);
	DDX_Control(pDX, 1462, m_Img1462);
	DDX_Control(pDX, 1461, m_Img1461);
	DDX_Control(pDX, 1460, m_Img1460);
	DDX_Control(pDX, 1459, m_Img1459);
	DDX_Control(pDX, 1458, m_Img1458);
	DDX_Control(pDX, 1456, m_Img1456);
	DDX_Control(pDX, 1389, m_Sta1389);
	DDX_Control(pDX, 1455, m_Img1455);
	DDX_Control(pDX, 1454, m_Img1454);
	DDX_Control(pDX, 1453, m_Img1453);
	DDX_Control(pDX, 1452, m_Img1452);
	DDX_Control(pDX, 1451, m_Img1451);
	DDX_Control(pDX, 1450, m_Img1450);
	DDX_Control(pDX, 1449, m_Img1449);
	DDX_Control(pDX, 1457, m_Sta1457);
	DDX_Control(pDX, 1396, m_Sta1396);
	DDX_Control(pDX, 1395, m_Sta1395);
	DDX_Control(pDX, 1394, m_Sta1394);
	DDX_Control(pDX, 1393, m_Sta1393);
	DDX_Control(pDX, 1392, m_Sta1392);
	DDX_Control(pDX, 1391, m_Sta1391);
	DDX_Control(pDX, 1390, m_Sta1390);
	DDX_Control(pDX, 1448, m_Img1448);
	DDX_Control(pDX, 1543, m_Btn1543);
	DDX_Control(pDX, 1541, m_Btn1541);
	DDX_Control(pDX, 1542, m_Btn1542);
	DDX_Control(pDX, 1540, m_Btn1540);
	DDX_Control(pDX, 1539, m_Btn1539);
	DDX_Control(pDX, 1538, m_Btn1538);
	DDX_Control(pDX, 1537, m_Btn1537);
	DDX_Control(pDX, 1536, m_Btn1536);
	DDX_Control(pDX, 1535, m_Btn1535);
	DDX_Control(pDX, 1114, m_Btn1114);
	DDX_Control(pDX, 1534, m_Btn1534);
	DDX_Control(pDX, 1113, m_Btn1113);
	DDX_Control(pDX, 1180, m_Btn1180);
	DDX_Control(pDX, 1258, m_Btn1258);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchaseType, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1534, OnBtnLeft)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_BN_CLICKED(1535, OnBtnRight)
	ON_BN_CLICKED(1536, OnBtnSelect0)
	ON_BN_CLICKED(1537, OnBtnSelect1)
	ON_BN_CLICKED(1538, OnBtnSelect2)
	ON_BN_CLICKED(1539, OnBtnSelect3)
	ON_BN_CLICKED(1540, OnBtnSelect4)
	ON_BN_CLICKED(1541, OnBtnSelect5)
	ON_BN_CLICKED(1542, OnBtnSelect6)
	ON_BN_CLICKED(1543, OnBtnSelect7)
END_MESSAGE_MAP()

BOOL CDlgEudPurchaseType::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 0 ;
	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_Sta1457.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1457.SetFontType ( 2 ) ;
	m_Sta1457.SetWindowText ( GameDataSetQuery()->GetStr ( 129115 ) ) ;
	m_Btn1535.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_Btn1114.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_Btn1534.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_Btn1113.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_Btn1180.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_Btn1258.Init ( rect.left, rect.top, "PublicCancel", 0, 0, "NULL", 0 ) ;
	m_Btn1543.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1541.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1542.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1540.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1539.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1538.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1537.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_Btn1536.Init ( rect.left, rect.top, "select", 0, 0, "NULL", 0 ) ;
	m_pBtnSelect[0] = &m_Btn1536 ;	m_pBtnSelect[1] = &m_Btn1537 ;	m_pBtnSelect[2] = &m_Btn1538 ;	m_pBtnSelect[3] = &m_Btn1539 ;
	m_pBtnSelect[4] = &m_Btn1540 ;	m_pBtnSelect[5] = &m_Btn1541 ;	m_pBtnSelect[6] = &m_Btn1542 ;	m_pBtnSelect[7] = &m_Btn1543 ;
	m_Sta1396.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1396.SetFontType ( 1 ) ;
	m_Sta1395.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1394.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1393.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1392.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1391.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1390.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_Sta1389.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_pStaName[0] = &m_Sta1389 ;	m_pStaName[1] = &m_Sta1390 ;	m_pStaName[2] = &m_Sta1391 ;	m_pStaName[3] = &m_Sta1392 ;
	m_pStaName[4] = &m_Sta1393 ;	m_pStaName[5] = &m_Sta1394 ;	m_pStaName[6] = &m_Sta1395 ;	m_pStaName[7] = &m_Sta1396 ;
	m_Img1465.Init ( rect.left, rect.top, "iconselectsash", 2, -1, "NULL" ) ;
	m_Img1464.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1463.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1462.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1461.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1460.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1459.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1458.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1456.Init ( rect.left, rect.top, "eud_portraitBG", 2, -1, "NULL" ) ;
	m_Img1448.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1449.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1450.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1451.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1452.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1453.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1454.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Img1455.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_pImg[0] = &m_Img1456 ;	m_pImg[1] = &m_Img1458 ;	m_pImg[2] = &m_Img1459 ;	m_pImg[3] = &m_Img1460 ;
	m_pImg[4] = &m_Img1461 ;	m_pImg[5] = &m_Img1462 ;	m_pImg[6] = &m_Img1463 ;	m_pImg[7] = &m_Img1464 ;
	m_pImg[8] = &m_Img1448 ;	m_pImg[9] = &m_Img1449 ;	m_pImg[10] = &m_Img1450 ;	m_pImg[11] = &m_Img1451 ;
	m_pImg[12] = &m_Img1452 ;	m_pImg[13] = &m_Img1453 ;	m_pImg[14] = &m_Img1454 ;	m_pImg[15] = &m_Img1455 ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgEudPurchaseType::Refresh()
{
	if ( !m_bCreated )
		return ;
	m_Img1465.EnableWindow ( false ) ;
	m_nSelect = -1 ;
	m_bEnd = false ;
	for ( int i = 0; i < KIND_PAGE; i++ )
	{
		m_pImg[KIND_PAGE + i]->RemoveImage () ;
		m_pStaName[i]->SetWindowText ( "" ) ;
	}
	int nAmount = RoleDataQueryEx()->GetEudPurchaseTypeAmount ( 0 ) / 2 ;
	int n = 0 ;
	for ( int nIndex = m_nPage; nIndex < nAmount; nIndex++, n++ )
	{
		if ( n >= KIND_PAGE )
			break ;
		const EudPurchaseTypeInfo* pInfo = RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( nIndex, 0 ) ;
		if ( pInfo )
		{
			if ( pInfo->dwData[0] % 10000 / 1000 == 9 )
			{
				m_bEnd = true ;
				return ;
			}
			m_pImg[KIND_PAGE + n]->InsertImage ( NULL, 0, pInfo->dwData[0], true, 0xFF ) ;
			m_pStaName[n]->SetWindowText ( pInfo->szName + 2 ) ;
		}
	}
}

BOOL CDlgEudPurchaseType::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	m_Btn1534.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1457.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1535.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1114.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1113.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1258.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1180.Show ( m_Pnt.x, m_Pnt.y ) ;
	int i ;
	for ( i = 0; i < KIND_PAGE; i++ )
	{
		m_pImg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pBtnSelect[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	for ( i = 0; i < KIND_PAGE; i++ )
		m_pImg[KIND_PAGE + i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Img1465.IsWindowEnabled () )
		m_Img1465.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgEudPurchaseType::OnBtnLeft()
{
	if ( m_nPage > 0 )
	{
		m_nPage -= KIND_PAGE ;
		this->Refresh () ;
	}
}

void CDlgEudPurchaseType::OnBtnOk()
{
	if ( m_nSelect != -1 )
	{
		::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nSelect ) ;
		this->OnBtnClose () ;
	}
}

void CDlgEudPurchaseType::OnBtnRight()
{
	int nAmount = RoleDataQueryEx()->GetEudPurchaseTypeAmount ( 0 ) / 2 ;
	if ( m_nPage + KIND_PAGE < nAmount )
	{
		m_nPage += KIND_PAGE ;
		this->Refresh () ;
	}
}

void CDlgEudPurchaseType::OnBtnSelect0()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect1()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 1 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect2()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 2 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect3()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 3 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect4()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 4 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect5()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 5 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect6()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 6 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnSelect7()
{
	::PostMessage ( CDlgEudPurchaseType::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x132, m_nPage + 7 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnCancel()
{
	this->OnBtnClose () ;
}

void CDlgEudPurchaseType::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgEudPurchaseType::OnBtnHelp()
{
}

LRESULT CDlgEudPurchaseType::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudPurchaseType::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = KIND_PAGE; i < 2 * KIND_PAGE; i++ )
		{
			CRect rc ;
			::GetWindowRect ( m_pImg[i]->m_hWnd, rc ) ;
			if ( ::PtInRect ( rc, pt ) && m_pImg[i]->GetImageLoadState () )
			{
				pt.x = rc.left ;
				pt.y = rc.top ;
				::ScreenToClient ( this->GetSafeHwnd (), &pt ) ;
				m_nSelect = m_nPage + i - KIND_PAGE ;
				if ( !m_Img1465.IsWindowEnabled () )
					m_Img1465.EnableWindow ( true ) ;
				m_Img1465.SetIntPoint ( pt.x - 2, pt.y - 3 ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}
