#include "stdafx.h"
#include "myshell.h"
#include "DlgAucPackage.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	APK_ICON_DROP		= 0x13 ;
const int	APK_DLG_ALL			= 0x3A ;
const int	APK_DLG_AUCPACKAGE	= 0x48 ;

CDlgAucPackage::CDlgAucPackage(CWnd* pParent )
	: CMyDialog(CDlgAucPackage::IDD, pParent)
{
	for ( int i = 0; i < 5; i++ )
		m_bInfoAsked[i] = FALSE;
}


void CDlgAucPackage::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_MONEY, m_StaMoney);
	DDX_Control(pDX, 1962, m_StaItemName5);
	DDX_Control(pDX, 1961, m_StaItemName4);
	DDX_Control(pDX, 1960, m_StaItemName3);
	DDX_Control(pDX, 1959, m_StaItemName2);
	DDX_Control(pDX, 1958, m_StaItemName1);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_IMG_MONEYITEM, m_ImgMoneyItem);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_AUCITEM_GRID, m_GridAucitem);
}

BEGIN_MESSAGE_MAP(CDlgAucPackage, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_IMG_MONEYITEM, OnImgMoneyitem)
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()

void CDlgAucPackage::OnBtnClose()
{
	CDlgAucPackage::EnableWindow(false);
}

void CDlgAucPackage::OnImgMoneyitem()
{
	if (m_ImgMoneyItem.GetImageLoadState())
	{
		g_objHero.CheckOutItem(m_ImgMoneyItem.GetImageRealID());
	}
}

LRESULT CDlgAucPackage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		m_AuctionNpcId = 0;
		m_GridAucitem.RemoveIcon(0,0,true);
		m_ImgMoneyItem.RemoveImage();
		m_StaMoney.SetWindowText("");
		m_StaItemName1.SetWindowText("");
		m_StaItemName2.SetWindowText("");
		m_StaItemName3.SetWindowText("");
		m_StaItemName4.SetWindowText("");
		m_StaItemName5.SetWindowText("");
		if (!wParam)
		{
			for ( int i = 0; i < 5; i++ )
				m_bInfoAsked[i] = FALSE;
		}
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1)
			return true;
		else if(wParam == 2)
		{
			CDlgAucPackage::OnBtnClose();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgAucPackage::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_GridAucitem.Init(rect.left, rect.top, 5,1,APK_DLG_AUCPACKAGE);
	m_GridAucitem.ReSetGridSpace(1,5);
	m_GridAucitem.SetShowType(1);
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61102));
	m_StaMoney.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaItemName1.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaItemName2.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaItemName3.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaItemName4.Init(rect.left, rect.top, 3, NULL, "PublicSashName");
	m_StaItemName5.Init(rect.left, rect.top, 3, NULL, "PublicSashName");

	m_ImgMoneyItem.Init(rect.left, rect.top,NULL,BOOTHITEM_IMAGE,-1,"PublicSash32");
	m_ImgMoneyItem.SetItemPos(APK_DLG_AUCPACKAGE);
	m_strBg = "PublicBG04" ;
	return TRUE;
}

BOOL CDlgAucPackage::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;

		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0, m_Pnt.x, m_Pnt.y ) ;
		}
		else
			return FALSE ;

		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_GridAucitem.Show(m_Pnt.x, m_Pnt.y);
		m_ImgMoneyItem.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_StaMoney.Show(m_Pnt.x, m_Pnt.y);
		m_StaItemName1.Show(m_Pnt.x, m_Pnt.y);
		m_StaItemName2.Show(m_Pnt.x, m_Pnt.y);
		m_StaItemName3.Show(m_Pnt.x, m_Pnt.y);
		m_StaItemName4.Show(m_Pnt.x, m_Pnt.y);
		m_StaItemName5.Show(m_Pnt.x, m_Pnt.y);
	}
	return TRUE;
}

void CDlgAucPackage::SetAuctionNpcId(OBJID idNpc, BOOL bForce)
{
	m_AuctionNpcId = idNpc;
	g_objHero.OpenPackage(m_AuctionNpcId,PACKAGE_AUCTION_STORAGE,-1,bForce);
}

void CDlgAucPackage::SetAucPackage()
{
	if (!m_bCreated)
		return;
	m_GridAucitem.RemoveIcon(0,0,true);
	m_ImgMoneyItem.RemoveImage();
	m_StaMoney.SetWindowText("");
	m_StaItemName1.SetWindowText("");
	m_StaItemName2.SetWindowText("");
	m_StaItemName3.SetWindowText("");
	m_StaItemName4.SetWindowText("");
	m_StaItemName5.SetWindowText("");
	for ( int k = 0; k < 5; k++ )
		m_bInfoAsked[k] = FALSE;
	int dwItemAmount = g_objHero.GetPackageItemAmount() ;

	int nNameIndex = -1;
	for(int i=0;i<dwItemAmount;i++)
	{
		CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
		if ( pItem != NULL )
		{
			OBJID ItemTypeID = pItem->GetTypeID () ;
			if (ItemTypeID != MONEYITEM_TYPE)
			{
				int nIndex = m_GridAucitem.InsertIcon( 1, 1, ItemTypeID, i, ICON_TYPE_DEPOT ) ;
				m_GridAucitem.SetIconRealID(nIndex,pItem->GetID());
				nNameIndex++;
				switch (nNameIndex)
				{
				case 0:
					m_StaItemName1.SetWindowText(pItem->GetName());
					break;
				case 1:
					m_StaItemName2.SetWindowText(pItem->GetName());
					break;
				case 2:
					m_StaItemName3.SetWindowText(pItem->GetName());
					break;
				case 3:
					m_StaItemName4.SetWindowText(pItem->GetName());
					break;
				case 4:
					m_StaItemName5.SetWindowText(pItem->GetName());
					break;
				}
			}
			else
			{
				char strImage[32] ="";
				sprintf(strImage,"Item%d",ItemTypeID);
				m_ImgMoneyItem.InsertImage(strImage,pItem->GetID(),ItemTypeID,true,0xFF);
				m_StaMoney.SetWindowText(pItem->GetName());
			}
		}
	}
}

BOOL CDlgAucPackage::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEMOVE)
	{
		DWORD dwIndex = m_GridAucitem.GetMouseMoveIndex();
		CItem* pItem = g_objHero.GetPackageItemByIndex ( m_GridAucitem.GetMouseMoveIndex() ) ;
		if ( pItem != NULL && ( pItem->GetTypeID () % 10000000 ) / 10000 == 107 && !m_bInfoAsked[dwIndex] )
		{
			m_bInfoAsked[dwIndex] = TRUE;
			g_objHero.AuctionAction7(m_AuctionNpcId, pItem->GetID());
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgAucPackage::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgAucPackage::GetParent()->PostMessage(WM_MY_MESSAGE,APK_ICON_DROP,APK_DLG_ALL);
	CMyDialog::OnRButtonDown(nFlags, point);
}
