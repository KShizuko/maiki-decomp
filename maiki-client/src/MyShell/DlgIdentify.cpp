#include "stdafx.h"
#include "myshell.h"
#include "DlgIdentify.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IDF_ON_MSGDLG_HIDE	= 0x0C ;
const int	IDF_ON_MSGDLG_POINT	= 0x0D ;
const int	IDF_ON_MSGDLG_IMAGE	= 0x0F ;
const int	IDF_ON_MSGDLG_GOODS	= 0x0B ;
const int	IDF_DLG_IDENTIFY	= 0x35 ;
const int	IDF_ON_ICON_DROP	= 0x13 ;
const int	IDF_DLG_ALL			= 0x3A ;
const int	IDF_ON_MSG_WARNING	= 0x85 ;
const DWORD	IDF_IDENT_COST		= 100 ;

CDlgIdentify::CDlgIdentify(CWnd* pParent )
	: CMyDialog(CDlgIdentify::IDD, pParent)
{
	m_nPickUpItemID = -1 ;
	m_nType = 0 ;
}


void CDlgIdentify::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1929, m_ImgSword);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_STA_IDENTMONEY, m_StaIdentMoney);
	DDX_Control(pDX, IDC_IMG_GOOD, m_ImgGood);
	DDX_Control(pDX, 1114, m_BtnOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgIdentify, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1114, OnBtnOk)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_IMG_GOOD, OnImgGood)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgIdentify::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
		{
			m_ImgSword.AddImageEffect ( "interface018", true, false ) ;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61059 ) ) ;
			if ( m_nType == 0 )
				m_StaIdentMoney.SetWindowText ( GameDataSetQuery()->GetStr ( 61060 ) ) ;
		}
		else
			m_ImgSword.DelImageEffect ( "", 0 ) ;
	}
	else if ( message == WM_MY_MESSAGE )
	{
		switch(wParam)
		{
		case IDF_ON_MSGDLG_HIDE:
			CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_MSGDLG_HIDE);
			break;
		case IDF_ON_MSGDLG_POINT:
			CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_MSGDLG_POINT, lParam ) ;
			break;
		case IDF_ON_MSGDLG_IMAGE:
			CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_MSGDLG_GOODS, IDF_DLG_IDENTIFY ) ;
			break ;
		default:
			break;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgIdentify::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgIdentify::GetDlgRect ( rect ) ;

	m_BtnOk.Init( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnCancel.Init( rect.left, rect.top, "PublicCancel" ) ;

	m_StaIdentMoney.Init(rect.left,rect.top, 2);
	m_StaIdentMoney.SetFontSize ( 7, 14 ) ;
	m_ImgGood.Init( rect.left, rect.top, NULL, ITEM20_IMAGE, -1, "SmeltSash" );
	m_ImgGood.SetBkOffset ( 16, 16 ) ;
	m_ImgGood.SetItemPos(IDF_DLG_IDENTIFY);
	m_ImgGood.InsertImage( NULL, 0, 0, true ) ;
	m_ImgGood.RemoveImage() ;

	m_ImgSword.Init ( rect.left, rect.top, "SmeltSword", BG_IMAGE ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_strBg = "SmeltBG" ;

	return TRUE;
}

BOOL CDlgIdentify::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
						   m_Pnt.x,
						   m_Pnt.y  );
		}
		else
			return false ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_BtnOk.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSword.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaIdentMoney.Show(m_Pnt.x, m_Pnt.y);
		m_ImgGood.Show( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgIdentify::SetPickUpItemID(int nID)
{
	m_nPickUpItemID = nID ;
}

void CDlgIdentify::SetType(int nType)
{
	m_nType = nType ;
	EnableWindow ( true ) ;
}

void CDlgIdentify::OnBtnCancel()
{
	CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_ICON_DROP, IDF_DLG_ALL ) ;
	m_nPickUpItemID = -1 ;
	m_ImgGood.RemoveImage() ;
	CMyDialog::EnableWindow( false ) ;
}

void CDlgIdentify::OnBtnOk()
{
	if ( m_ImgGood.GetImageLoadState() && m_nPickUpItemID != -1 )
	{
		if (g_objHero.GetMoney()<IDF_IDENT_COST && m_nType == 0)
		{
			CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_MSG_WARNING, 10024 ) ;
			return;
		}

		g_objHero.IdentItem( m_nPickUpItemID, m_nType ) ;

		CDlgIdentify::OnBtnCancel() ;
	}
}

DWORD CDlgIdentify::GetIdentifyItemId()
{
	return m_nPickUpItemID;
}

void CDlgIdentify::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgIdentify::OnImgGood()
{
		if ( m_nPickUpItemID != -1 && !m_ImgGood.GetImageLoadState() )
		{
			CItem *pItem = g_objHero.GetItem( m_nPickUpItemID ) ;
			if ( pItem !=NULL && pItem->TestStatus( _ITEM_STATUS_NOT_IDENT ) )
			{
				m_ImgGood.InsertImage( NULL, m_nPickUpItemID, 0, true ) ;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_ICON_DROP, IDF_DLG_ALL ) ;
			}
			else
			{
				m_nPickUpItemID = -1;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_MSG_WARNING, 10025 ) ;
				CDlgIdentify::GetParent()->PostMessage( WM_MY_MESSAGE, IDF_ON_ICON_DROP, IDF_DLG_ALL ) ;
			}
		}
}

void CDlgIdentify::OnBtnHelp()
{
}

void CDlgIdentify::OnBtnClose()
{
	CDlgIdentify::OnBtnCancel () ;
}
