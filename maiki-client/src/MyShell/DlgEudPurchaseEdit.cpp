#include "stdafx.h"
#include "myshell.h"
#include "DlgEudPurchaseEdit.h"
#include "MyShellDlg.h"

#include "Hero.h"
#include "3DRoleDataEx.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgEudPurchaseEdit::CDlgEudPurchaseEdit(CWnd* pParent )
	: CMyDialog(CDlgEudPurchaseEdit::IDD, pParent)
{
	m_bDecimal = false ;
	m_nIndex = 0 ;
}


void CDlgEudPurchaseEdit::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 1437, m_StaPriceLabel);
	DDX_Control(pDX, 1436, m_StaValueLabel);
	DDX_Control(pDX, 1435, m_StaAttr);
	DDX_Control(pDX, 1434, m_StaAttrLabel);
	DDX_Control(pDX, 1433, m_StaKind);
	DDX_Control(pDX, 1432, m_StaKindLabel);
	DDX_Control(pDX, 1116, m_ImgMoney);
	DDX_Control(pDX, 2328, m_EdtValue);
	DDX_Control(pDX, 1495, m_EdtPrice);
	DDX_Control(pDX, 1431, m_StaFee);
	DDX_Control(pDX, 1430, m_StaNote);
	DDX_Control(pDX, 1427, m_StaTitle);
	DDX_Control(pDX, 1425, m_BtnClose);
	DDX_Control(pDX, 1426, m_BtnHelp);
	DDX_Control(pDX, 1439, m_BtnList);
	DDX_Control(pDX, 1438, m_BtnQuash);
	DDX_Control(pDX, 1429, m_BtnCancel);
	DDX_Control(pDX, 1428, m_BtnModify);
}


BEGIN_MESSAGE_MAP(CDlgEudPurchaseEdit, CMyDialog)
	ON_BN_CLICKED(1428, OnBtnModify)
	ON_BN_CLICKED(1438, OnBtnQuash)
	ON_BN_CLICKED(1439, OnBtnList)
	ON_BN_CLICKED(1429, OnBtnCancel)
	ON_BN_CLICKED(1426, OnBtnHelp)
	ON_BN_CLICKED(1425, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgEudPurchaseEdit::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 0 ;
	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;
	m_StaPriceLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaPriceLabel.SetFontColor ( 0xC69608 ) ;
	m_StaPriceLabel.SetFontType ( 1 ) ;
	m_StaPriceLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 129017 ) ) ;
	m_StaValueLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaValueLabel.SetFontColor ( 0xC69608 ) ;
	m_StaValueLabel.SetFontType ( 1 ) ;
	m_StaValueLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 129018 ) ) ;
	m_StaAttr.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaAttrLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAttrLabel.SetFontColor ( 0xC69608 ) ;
	m_StaAttrLabel.SetFontType ( 1 ) ;
	m_StaAttrLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 129019 ) ) ;
	m_StaKind.Init ( rect.left, rect.top, 0, NULL, "PublicSashName", 0 ) ;
	m_StaKindLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaKindLabel.SetFontColor ( 0xC69608 ) ;
	m_StaKindLabel.SetFontType ( 1 ) ;
	m_StaKindLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 129020 ) ) ;
	m_ImgMoney.Init ( rect.left, rect.top, "PublicBtnMoney01", 2, -1, "NULL" ) ;
	m_EdtValue.Init ( rect.left, rect.top, 0, "PublicSashMoney01", 0, 0xFFFFFF ) ;
	m_EdtPrice.Init ( rect.left, rect.top, 0, "PublicSashMoney01", 0, 0xFFFFFF ) ;
	::SendMessage ( m_EdtValue.m_hWnd, EM_LIMITTEXT, 14, 0 ) ;
	::SendMessage ( m_EdtPrice.m_hWnd, EM_LIMITTEXT, 14, 0 ) ;
	m_EdtPrice.EnableWindow ( false ) ;
	m_StaFee.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaFee.SetWindowText ( "" ) ;
	m_StaFee.SetFontSize ( 7, 14 ) ;
	m_StaFee.SetFontColor ( 0xFFC69608 ) ;
	m_StaFee.SetFontName ( 1 ) ;
	m_StaNote.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaNote.SetFontSize ( 7, 14 ) ;
	m_StaNote.SetFontColor ( 0xFFC69608 ) ;
	m_StaNote.SetFontName ( 1 ) ;
	m_StaNote.SetWindowText ( GameDataSetQuery()->GetStr ( 129085 ) ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129083 ) ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnList.Init ( rect.left, rect.top, "BetList", 0, 0, "NULL", 0 ) ;
	m_BtnQuash.Init ( rect.left, rect.top, "quash", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_BtnModify.Init ( rect.left, rect.top, "modify", 0, 0, "NULL", 0 ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

void CDlgEudPurchaseEdit::SetListPage(int nPage)
{
	m_nListPage = nPage ;
}

void CDlgEudPurchaseEdit::SetPurchase(int nIndex)
{
	if ( !m_bCreated )
		return ;
	m_dwPayType = (DWORD)-1 ;
	m_dwFee = (DWORD)-1 ;
	m_nAttr = -1 ;
	m_bEdited = false ;
	m_dwValue = 0 ;
	m_nIndex = nIndex ;
	m_fMinValue = 0 ;
	HeroEudPurchase* pInfo = g_objHero.GetEudPurchaseByIndex ( nIndex ) ;
	if ( !pInfo )
		return ;
	m_dwPayType = pInfo->dwData10 ;
	char szText[256] = "" ;
	sprintf ( szText, "%u", pInfo->dwData14 ) ;
	m_EdtPrice.SetWindowText ( szText ) ;
	if ( pInfo->dwData10 == 0 )
	{
		m_ImgMoney.InsertImage ( "PublicBtnMoney01", 0, 0, false, 0xFF ) ;
		m_dwFee = pInfo->dwData14 / 100 > 80000 ? pInfo->dwData14 / 100 : 80000 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 129086 ), m_dwFee ) ;
	}
	else
	{
		m_ImgMoney.InsertImage ( "PublicBtnMoney04", 0, 0, false, 0xFF ) ;
		m_dwFee = pInfo->dwData14 / 100 > 1 ? pInfo->dwData14 / 100 : 1 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 129087 ), m_dwFee ) ;
	}
	m_StaFee.SetWindowText ( szText ) ;
	const EudPurchaseTypeInfo* pKind = RoleDataQueryEx()->GetEudPurchaseType ( pInfo->nData4, 0 ) ;
	if ( pKind )
	{
		m_StaKind.SetWindowText ( pKind->szName + 2 ) ;
		const EudRbnTypeInfo* pRbn = RoleDataQueryEx()->GetEudRbnType ( pKind->dwData[0], 0 ) ;
		if ( pRbn )
		{
			for ( int i = 0 ; i < RoleDataQueryEx()->GetEudPurchaseTypeAmount ( 1 ) ; i++ )
			{
				if ( RoleDataQueryEx()->GetEudPurchaseTypeByIndex ( i, 1 )->idType == ( DWORD )pInfo->nData8 )
				{
					m_nAttr = i ;
					if ( i <= 7 )
						m_fMinValue = ( float )( __int64 )pRbn->dwData[i + 1] ;
					else if ( i == 8 )
						m_fMinValue = ( float )( ( double )( __int64 )pRbn->dwData[9] * ( double )0.01f ) ;
					else
						m_fMinValue = ( float )( ( double )( __int64 )pRbn->dwData[i + 1] * ( double )0.001f ) ;
				}
			}
		}
	}
	const EudPurchaseTypeInfo* pAttr = RoleDataQueryEx()->GetEudPurchaseType ( pInfo->nData8, 1 ) ;
	if ( !pAttr )
		return ;
	m_StaAttr.SetWindowText ( pAttr->szName + 2 ) ;
	m_dwValue = pInfo->dwData0C ;
	if ( pAttr->dwData[0] == 1 )
	{
		m_bDecimal = false ;
		sprintf ( szText, "%d", pInfo->dwData0C / 1000 ) ;
	}
	else
	{
		m_bDecimal = true ;
		sprintf ( szText, "%0.3f", ( double )( __int64 )pInfo->dwData0C * ( double )0.001f ) ;
	}
	m_EdtValue.SetWindowText ( szText ) ;
}

BOOL CDlgEudPurchaseEdit::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return TRUE ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( !pShowAni )
		return FALSE ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y, 0, 0 ) ;
	if ( m_bEdited )
	{
		m_bEdited = false ;
		char szText[64] = "" ;
		m_EdtValue.GetWindowText ( szText, 64 ) ;
		if ( !( m_fMinValue - atof ( szText ) >= 0.01 ) )
		{
			if ( m_nAttr <= 7 )
				sprintf ( szText, "%d", ( int )( __int64 )m_fMinValue ) ;
			else if ( m_nAttr == 8 )
				sprintf ( szText, "%0.3f", m_fMinValue ) ;
			else
				sprintf ( szText, "%0.3f", m_fMinValue ) ;
			m_EdtValue.SetWindowText ( szText ) ;
			int nEnd = m_EdtValue.GetWindowTextLength () ;
			::SendMessage ( m_EdtValue.m_hWnd, EM_SETSEL, m_EdtValue.GetWindowTextLength (), nEnd ) ;
			::SendMessage ( m_EdtValue.m_hWnd, EM_SCROLLCARET, 0, 0 ) ;
		}
	}
	m_StaPriceLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaValueLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAttr.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAttrLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaKind.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaKindLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_ImgMoney.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtValue.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_EdtPrice.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaFee.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaNote.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnList.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnQuash.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnModify.Show ( m_Pnt.x, m_Pnt.y ) ;
	return TRUE ;
}

void CDlgEudPurchaseEdit::OnBtnModify()
{
	char szText[64] = "" ;
	m_EdtValue.GetWindowText ( szText, 64 ) ;
	DWORD dwValue ;
	if ( m_bDecimal )
		dwValue = ( DWORD )( __int64 )( atof ( szText ) * 1000.0 ) ;
	else
		dwValue = atol ( szText ) * 1000 ;
	if ( m_dwValue == dwValue )
	{
		g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129102 ) ) ;
		::PostCmd ( CMD_NORMAL + 86, 0 ) ;
		return ;
	}
	if ( m_dwPayType == 0 )
	{
		if ( m_dwFee > g_objHero.GetMoney () )
		{
			g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129103 ) ) ;
			::PostCmd ( CMD_NORMAL + 86, 0 ) ;
			return ;
		}
	}
	else
	{
		if ( m_dwFee > g_objHero.GetEmoney () )
		{
			g_objHero.SetActionMessage ( GameDataSetQuery()->GetStr ( 129104 ) ) ;
			::PostCmd ( CMD_NORMAL + 86, 0 ) ;
			return ;
		}
	}
	g_objHero.ChangeEudPurchase ( m_nIndex, dwValue ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseEdit::OnBtnQuash()
{
	::PostMessage ( CDlgEudPurchaseEdit::GetParent ()->m_hWnd, WM_MY_MESSAGE, 0x137, 0 ) ;
}

void CDlgEudPurchaseEdit::ConfirmQuash()
{
	g_objHero.CancelEudPurchase ( m_nIndex ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseEdit::OnBtnList()
{
	g_objHero.QueryEudPurchase ( 1, m_nListPage % 10 == 1 ? 0 : m_nListPage / 10, 1 ) ;
	this->OnBtnClose () ;
}

void CDlgEudPurchaseEdit::OnBtnCancel()
{
	this->OnBtnClose () ;
}

BOOL CDlgEudPurchaseEdit::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_KEYDOWN && ( pMsg->wParam == VK_DELETE || pMsg->wParam == VK_DECIMAL ) )
		return TRUE ;
	if ( pMsg->message == WM_CHAR && CWnd::GetFocus ()->GetSafeHwnd () == m_EdtValue.GetSafeHwnd () )
	{
		DWORD dwSel = ::SendMessage ( m_EdtValue.m_hWnd, EM_GETSEL, 0, 0 ) ;
		int nStart = dwSel & 0xFFFF ;
		int nEnd = dwSel >> 16 ;
		char szText[64] ;
		m_EdtValue.GetWindowText ( szText, 64 ) ;
		int nLen = strlen ( szText ) ;
		if ( pMsg->wParam == VK_BACK )
		{
			if ( nStart != nEnd || nStart != nLen )
				return TRUE ;
			return CMyDialog::PreTranslateMessage ( pMsg ) ;
		}
		if ( !m_bDecimal )
		{
			if ( pMsg->wParam < '0' || pMsg->wParam > '9' )
				return TRUE ;
		}
		else
		{
			if ( ( pMsg->wParam < '0' || pMsg->wParam > '9' ) && pMsg->wParam != '.' )
				return TRUE ;
			char* pDot = strchr ( szText, '.' ) ;
			if ( pDot )
			{
				if ( pMsg->wParam == '.' )
					return TRUE ;
				if ( strlen ( pDot ) > 3 && nStart == nEnd && nStart >= nLen - 3 )
					return TRUE ;
			}
		}
		m_bEdited = true ;
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgEudPurchaseEdit::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EdtValue.SetFont ( g_pGameFont ) ;
		m_EdtPrice.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgEudPurchaseEdit::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EdtPrice || CWnd::GetFocus () == &m_EdtValue ) )
		return true ;
	return false ;
}

void CDlgEudPurchaseEdit::OnBtnHelp()
{
}

void CDlgEudPurchaseEdit::OnBtnClose()
{
	this->EnableWindow(false);
}
