#include "stdafx.h"
#include "myshell.h"
#include "DlgBidAuction.h"

#include "Hero.h"
#include "gamemsg.h"
#include "GameDataSetProvisional.h"
#include "Shop.h"
#include "3DRoleDataEx.h"
#include "Counsellor.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	BID_DLG_AUCTION	= 0x49 ;
const int	BID_ON_STOLEN		= 0x19A ;
const int	BID_ON_PRICELOW		= 0x19D ;
const int	BID_ON_COUNSELLOR	= 0x284 ;

CDlgBidAuction::CDlgBidAuction(CWnd* pParent )
	: CMyDialog(CDlgBidAuction::IDD, pParent)
{
	m_bInfoAsked = FALSE;
	m_nChange = 0;
	m_bPriceAsked = FALSE;
	m_bStolenAsked = FALSE;
}


void CDlgBidAuction::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1710, m_StaMoneyText);
	DDX_Control(pDX, 1474, m_StaMoney);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1709, m_StaValueText);
	DDX_Control(pDX, 1708, m_StaNameText);
	DDX_Control(pDX, IDC_STATIC_VALUE, m_StaNowValue);
	DDX_Control(pDX, IDC_STATIC_NAME, m_StaBidName);
	DDX_Control(pDX, IDC_IMG_AUCTIONITEM, m_ImgAuctionItem);
	DDX_Control(pDX, IDC_EDIT_BIDVALUE, m_EditBidValue);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_BTN_BID, m_BtnBid);
}

BEGIN_MESSAGE_MAP(CDlgBidAuction, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_BID, OnBtnBid)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_EN_CHANGE(IDC_EDIT_BIDVALUE, OnChangeEditBidvalue)
END_MESSAGE_MAP()

void CDlgBidAuction::OnBtnBid()
{
	CItem* pItem = g_objHero.GetAuctionItem();
	if (pItem == NULL)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10677));
		return;
	}
	if (strcmp(g_objHero.m_szAuctionOwner,g_objHero.GetName()) == 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10688));
		return;
	}
	char strMoney[20]="";
	m_EditBidValue.GetWindowText(strMoney,20);
	RemoveChar(strMoney, ',');
	m_i64Money = _atoi64(strMoney);
	if (m_i64Money > g_objHero.GetSavedMoney())
	{
		m_EditBidValue.SetWindowText("0");
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143512));
		return;
	}
	if (m_i64Money <= (__int64)(int)g_objHero.m_dwAuctionMoney)
	{
		m_EditBidValue.SetWindowText("0");
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143513));
		return;
	}
	if (pItem->TestStatus(0x40) && !m_bStolenAsked)
	{
		m_bStolenAsked = TRUE;
		CDlgBidAuction::GetParent()->PostMessage(WM_MY_MESSAGE, BID_ON_STOLEN, 0);
		return;
	}
	COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive(pItem->GetID());
	if (pInfo != NULL)
	{
		if (!m_bStolenAsked)
			m_bStolenAsked = TRUE;
		CDlgBidAuction::GetParent()->PostMessage(WM_MY_MESSAGE, BID_ON_COUNSELLOR, pInfo->nType / 10);
		return;
	}
	if (!CDlgBidAuction::AskPriceLow())
		CDlgBidAuction::BidItem();
}

void CDlgBidAuction::BidItem()
{
	g_objHero.AuctionBid(m_AuctionNpcId,g_objHero.GetAuctionItem()->GetID(),(int)m_i64Money);
	m_EditBidValue.SetWindowText ("0");
}

BOOL CDlgBidAuction::AskPriceLow()
{
	CItem* pItem = g_objHero.GetAuctionItem();
	if (pItem != NULL && !m_bPriceAsked)
	{
		m_bPriceAsked = TRUE;
		int nWorth = pItem->GetPriceValue();
		int nValue = (int)RoleDataQueryEx()->GetItemPrice4((unsigned __int64)m_i64Money);
		if (nWorth >= 1000 && nWorth > nValue * 5)
		{
			CDlgBidAuction::GetParent()->PostMessage(WM_MY_MESSAGE, BID_ON_PRICELOW, 0);
			return TRUE;
		}
	}
	return FALSE;
}

void CDlgBidAuction::OnBtnClose()
{
	CDlgBidAuction::EnableWindow(false);
}

LRESULT CDlgBidAuction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		m_bInfoAsked = FALSE;
		m_EditBidValue.SetWindowText("");
		m_StaBidName.SetWindowText("");
		m_StaNowValue.SetWindowText("");
		m_StaValueText.SetWindowText(GameDataSetQuery()->GetStr(61103));
		m_StaNameText.SetWindowText(GameDataSetQuery()->GetStr(61104));
		m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61105));
		m_StaMoneyText.SetWindowText(GameDataSetQuery()->GetStr(143511));
		m_ImgAuctionItem.RemoveImage();

		if (wParam)
		{
			m_EditBidValue.SetFocus();
			m_bPriceAsked = FALSE;
			m_bStolenAsked = FALSE;
		}
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1 )
		{
			if (m_BtnBid.IsWindowEnabled())
				CDlgBidAuction::OnBtnBid();
			return true;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgBidAuction::SetDepositMoney()
{
	char szMoney[256];
	_i64toa(g_objHero.GetSavedMoney(), szMoney, 10);
	InsertComma(szMoney);
	m_StaMoney.SetWindowText(szMoney);
}

BOOL CDlgBidAuction::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_BtnClose.Init(rect.left,rect.top, "PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_BtnBid.Init(rect.left, rect.top,"PublicConfirm");
	m_BtnBid.SetEffectType(2);
	m_BtnHelp.Init(rect.left, rect.top,"PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);

	m_StaBidName.Init(rect.left, rect.top, 0, NULL, "PublicSashName");
	m_StaNowValue.Init(rect.left,rect.top, 0, NULL, "PublicSashName");
	m_StaValueText.Init(rect.left, rect.top, 3);
	m_StaValueText.SetFontType(1);
	m_StaNameText.Init(rect.left, rect.top, 3);
	m_StaNameText.SetFontType(1);
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);

	m_EditBidValue.Init(rect.left,rect.top, false, "PublicSashName");
	m_EditBidValue.SetNumber(true, true);
	m_EditBidValue.SetLimitText(20);
	m_EditBidValue.SetWindowText("0");

	m_StaMoneyText.Init(rect.left, rect.top, 3);
	m_StaMoneyText.SetFontType(1);
	m_StaMoney.Init(rect.left, rect.top, 0, NULL, "PublicSashName");

	m_ImgAuctionItem.Init(rect.left,rect.top, NULL,BOOTHITEM_IMAGE,-1,"PublicSash96");
	m_ImgAuctionItem.SetBkOffset(15, 15);
	m_ImgAuctionItem.SetItemPos(BID_DLG_AUCTION);

	m_strBg = "PublicBG04" ;
	return TRUE;
}

BOOL CDlgBidAuction::Show()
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

		m_StaNowValue.Show(m_Pnt.x, m_Pnt.y);
		m_StaBidName.Show(m_Pnt.x, m_Pnt.y);
		m_EditBidValue.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_StaValueText.Show(m_Pnt.x, m_Pnt.y);
		m_StaNameText.Show(m_Pnt.x, m_Pnt.y);

		m_ImgAuctionItem.Show(m_Pnt.x, m_Pnt.y);
		m_StaMoneyText.Show(m_Pnt.x, m_Pnt.y);
		m_StaMoney.Show(m_Pnt.x, m_Pnt.y);

		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnBid.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);

		if (m_ImgAuctionItem.IsMouseFocus() && !m_bInfoAsked)
		{
			m_bInfoAsked = TRUE;
			CItem* pItem = g_objHero.GetAuctionItem();
			if (pItem != NULL && (pItem->GetTypeID() % 10000000) / 10000 == 107 && g_objHero.m_idAuctionItem)
				g_objHero.AuctionAction6(m_AuctionNpcId, g_objHero.m_idAuctionItem);
		}
	}
	return TRUE;
}

void CDlgBidAuction::SetAuctionNpcId(OBJID idNpc)
{
	m_AuctionNpcId = idNpc;
	if (g_objHero.m_idAuctionItem)
		g_objHero.AuctionItemInfo(idNpc,g_objHero.m_idAuctionItem);
}

void CDlgBidAuction::SetAuctionData()
{
	if (!m_bCreated)
		return;
	m_ImgAuctionItem.RemoveImage();
	CItem* pItem = g_objHero.GetAuctionItem();
	if (pItem != NULL)
	{
		char strName[32] ;
		sprintf ( strName, "Item%u", pItem->GetTypeID () ) ;
		m_ImgAuctionItem.InsertImage(strName,0,0,true);
		m_StaBidName.SetWindowText(g_objHero.m_szAuctionName);
		_itoa(g_objHero.m_dwAuctionMoney,strName,10);
		InsertComma(strName);
		m_StaNowValue.SetWindowText(strName);
	}
}

void CDlgBidAuction::OnBtnHelp()
{
}

void CDlgBidAuction::AfterCreate()
{
	if ( g_pGameFont )
		m_EditBidValue.SetFont ( g_pGameFont ) ;
}

BOOL CDlgBidAuction::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditBidValue )
		return true ;
	return false ;
}

void CDlgBidAuction::OnChangeEditBidvalue()
{
	char szMoney[255] = "" ;
	m_EditBidValue.GetWindowText(szMoney, 20);
	RemoveChar(szMoney, ',');
	if (++m_nChange % 2 == 0)
		return;
	__int64 i64Money = _atoi64(szMoney);
	if ((unsigned __int64)i64Money >= (unsigned __int64)g_objHero.GetSavedMoney())
		i64Money = g_objHero.GetSavedMoney();
	_i64toa(i64Money, szMoney, 10);
	InsertComma(szMoney);
	m_EditBidValue.SetWindowText(szMoney);
	::SendMessage(m_EditBidValue.m_hWnd, EM_SETSEL, 20, 20);
	::SendMessage(m_EditBidValue.m_hWnd, EM_SCROLLCARET, 0, 0);
}
