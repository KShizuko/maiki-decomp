#include "stdafx.h"
#include "myshell.h"
#include "DlgAddAuction.h"

#include "Hero.h"
#include "gamemsg.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include "Counsellor.h"
#include "FeatureHub.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	AAU_MSGDLG_GOODS	= 0x0B ;
const int	AAU_MSGDLG_HIDE		= 0x0C ;
const int	AAU_MSGDLG_POINT	= 0x0D ;
const int	AAU_MSGDLG_IMAGE	= 0x0F ;
const int	AAU_ICON_DROP		= 0x13 ;
const int	AAU_DLG_ALL			= 0x3A ;
const int	AAU_DLG_ADDAUCITEM	= 0x4A ;
const int	AAU_ON_COUNSELLOR	= 0x284 ;
const int	AAU_ON_PRICELOW		= 0x19C ;
const int	AAU_ON_BOUND		= 0x172 ;

CDlgAddAuction::CDlgAddAuction(CWnd* pParent )
	: CMyDialog(CDlgAddAuction::IDD, pParent)
{
	m_nMoney = 0;
	m_bPriceAsked = FALSE;
}


void CDlgAddAuction::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1956, m_StaAucMoney);
	DDX_Control(pDX, IDC_IMG_AUCITEM, m_ImgAucItem);
	DDX_Control(pDX, IDC_BTN_ADDCANCEL, m_BtnAddCancel);
	DDX_Control(pDX, IDC_BTN_ADDOK, m_BtnAddOk);
	DDX_Control(pDX, IDC_EDIT_AUCMONEY, m_EditAucMoney);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgAddAuction, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_ADDCANCEL, OnBtnAddcancel)
	ON_BN_CLICKED(IDC_BTN_ADDOK, OnBtnAddok)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_IMG_AUCITEM, OnImgAucitem)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_EN_CHANGE(IDC_EDIT_AUCMONEY, OnChangeEditAucmoney)
END_MESSAGE_MAP()

LRESULT CDlgAddAuction::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
		{
			m_bPriceAsked = FALSE;
			m_AucNpcID = 0;
			m_AucItemID = 0;
			m_nAucMoney = 0;
			m_EditAucMoney.SetWindowText("0");
			m_StaAucMoney.SetWindowText(GameDataSetQuery()->GetStr(61100));
			m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61101));
			m_EditAucMoney.SetFocus();
			m_ImgAucItem.RemoveImage();
		}
	}
	else if (message == WM_COMMAND)
	{
		if (wParam == 1)
		{
			CDlgAddAuction::OnBtnAddok();
			return true;
		}
		else if (wParam == 2)
		{
			CDlgAddAuction::OnBtnClose();
			return true;
		}
	}
	else if (message == WM_MY_MESSAGE)
	{
		switch(wParam)
		{
			case AAU_MSGDLG_POINT:
				CDlgAddAuction::GetParent()->PostMessage( WM_MY_MESSAGE, AAU_MSGDLG_POINT, lParam ) ;
				break;
			case AAU_MSGDLG_IMAGE:
				CDlgAddAuction::GetParent()->PostMessage( WM_MY_MESSAGE, AAU_MSGDLG_GOODS, AAU_DLG_ADDAUCITEM ) ;
				break ;
			case AAU_MSGDLG_HIDE:
				CDlgAddAuction::GetParent()->PostMessage( WM_MY_MESSAGE, AAU_MSGDLG_HIDE);
				break;
			case WM_LBUTTONDBLCLK:
				if (lParam == AAU_DLG_ADDAUCITEM)
				{
					m_EditAucMoney.SetWindowText ("0");
					m_AucItemID = ID_NONE;
				}
				break;
			default:
				break;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgAddAuction::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgAddAuction::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_EditAucMoney.Init(rect.left, rect.top, false, "PublicSashMoney01");
	m_EditAucMoney.SetLimitText(12);
	m_EditAucMoney.SetNumber(true);
	m_EditAucMoney.SetZeroFirst(false);
	m_ImgAucItem.Init(rect.left, rect.top,NULL,ITEM_IMAGE,-1,"PublicSash96");
	m_ImgAucItem.SetBkOffset(15, 15);
	m_ImgAucItem.SetItemPos(AAU_DLG_ADDAUCITEM);
	m_BtnAddOk.Init(rect.left, rect.top, "PublicConfirm");
	m_BtnAddOk.SetEffectType(2);
	m_BtnAddCancel.Init(rect.left, rect.top, "PublicCancel");
	m_BtnAddCancel.SetEffectType(2);
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_StaAucMoney.Init(rect.left, rect.top, 3);
	m_StaAucMoney.SetFontType(1);
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_strBg = "PublicBG04" ;
	return TRUE;
}

BOOL CDlgAddAuction::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;

		if ( ShowAni != NULL )
			ShowAni->Show(0,m_Pnt.x, m_Pnt.y);

		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnAddOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnAddCancel.Show(m_Pnt.x, m_Pnt.y);
		m_EditAucMoney.Show(m_Pnt.x, m_Pnt.y);
		m_StaAucMoney.Show(m_Pnt.x, m_Pnt.y);

		m_ImgAucItem.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}

void CDlgAddAuction::SetAuctionNpcId(OBJID idNpc)
{
	m_AucNpcID = idNpc;
}

void CDlgAddAuction::SetPickUpIcon(OBJID idItem)
{
	m_AucItemID = idItem;
}

void CDlgAddAuction::OnBtnAddcancel()
{
	CDlgAddAuction::EnableWindow(false);
}

void CDlgAddAuction::OnBtnAddok()
{
	if (m_AucNpcID && m_ImgAucItem.GetImageLoadState())
	{
		if (m_nMoney>=100)
		{
			CItem* pItem = g_objHero.GetItem(m_AucItemID, true);
			if (pItem != NULL)
			{
				int nWorth = pItem->GetPriceValue();
				if (!m_bPriceAsked)
				{
					int nValue = (int)RoleDataQueryEx()->GetItemPrice4((unsigned __int64)(__int64)m_nMoney);
					if (nWorth >= 1000 && nWorth > nValue * 5)
					{
						m_bPriceAsked = TRUE;
						CDlgAddAuction::GetParent()->PostMessage(WM_MY_MESSAGE, AAU_ON_PRICELOW, 0);
						return;
					}
				}
				if ((BYTE)pItem->GetData2E4(7) & 8)
				{
					CDlgAddAuction::GetParent()->PostMessage(WM_MY_MESSAGE, AAU_ON_BOUND, 0);
					CDlgAddAuction::EnableWindow(false);
					return;
				}
				g_objHero.AuctionAddItem(m_AucNpcID,m_AucItemID,m_nMoney);
			}
			CDlgAddAuction::EnableWindow(false);
		}
		else
		{
			g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr (10689));
		}
	}
}

void CDlgAddAuction::OnBtnClose()
{
	CDlgAddAuction::EnableWindow(false);
}

void CDlgAddAuction::OnImgAucitem()
{
	if (m_AucItemID && g_bPickUp && !m_ImgAucItem.GetImageLoadState())
	{
		CItem* pItem = g_objHero.GetItem(m_AucItemID);
		if (pItem !=NULL )
		{
			COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive(pItem->GetID());
			if (pInfo)
			{
				CDlgAddAuction::GetParent ()->PostMessage ( WM_MY_MESSAGE, AAU_ON_COUNSELLOR, pInfo->nType / 10 ) ;
			}
			else if (pItem->m_dwData390)
			{
				::PostCmd(CMD_NORMAL + 2002, pItem->GetID());
			}
			else if (g_objHero.HasIdData1A30(pItem))
			{
				::PostCmd(CMD_NORMAL + 197, 0x1F153);
			}
			else if ((pItem->GetData2E4(7) & 1) && pItem->GetAmountLimit() < 10)
			{
				::PostCmd(CMD_NORMAL + 197, 0x2292C);
			}
			else if (pItem->TestMonopolyItem (_NOT_MONOPOLY_DISAPPEAR))
			{
				if (pItem->m_dwData390)
					::PostCmd(CMD_NORMAL + 2002, pItem->GetID());
				else
					g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr (10672));
			}
			else if ((BYTE)pItem->GetData2E4(7) & 8)
			{
				CDlgAddAuction::GetParent ()->PostMessage ( WM_MY_MESSAGE, AAU_ON_BOUND, 0 ) ;
			}
			else if (pItem->GetData28() > 0)
			{
				::PostCmd(CMD_NORMAL + 197, 0x22F62);
			}
			else if (pItem->TestStatus(0x40))
			{
				::PostCmd(CMD_NORMAL + 197, 0x1F10E);
			}
			else if (pItem->IsEquipment() && (pItem->TestData340(2) || pItem->TestData340(4)))
			{
				::PostCmd(CMD_NORMAL + 197, 0x27698);
			}
			else if (!FeatureHubQuery()->TestData2F4(0xFF) && pItem->IsBestEquipment())
			{
				::PostCmd(CMD_NORMAL + 197, 0x1F295);
			}
			else
			{
				m_ImgAucItem.InsertImage(NULL,pItem->GetID(),0,TRUE);
				m_EditAucMoney.SetFocus();
			}
			CDlgAddAuction::GetParent ()->PostMessage ( WM_MY_MESSAGE, AAU_ICON_DROP,  AAU_DLG_ALL) ;
			CDlgAddAuction::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
		}
		else
			m_AucItemID = ID_NONE;
	}
}

void CDlgAddAuction::OnChangeEditAucmoney()
{
	static int s_nChange = 0;

	char szMoney[12];
	m_EditAucMoney.GetWindowText(szMoney, 12);
	if (strcmp(szMoney, "0") == 0)
	{
		m_EditAucMoney.SetWindowText(NULL);
		return;
	}
	if (++s_nChange % 2 == 0)
		return;
	if (m_EditAucMoney.GetWindowTextLength() < 3)
	{
		s_nChange = 0;
		m_nMoney = atoi(szMoney);
		return;
	}

	char* pComma = strchr(szMoney, ',');
	if (pComma != NULL)
	{
		char szTemp[12];
		char szNumber[12];
		strncpy(szTemp, szMoney, pComma - szMoney);
		szTemp[pComma - szMoney] = 0;
		strcat(szTemp, pComma + 1);
		char* pComma2 = strchr(szTemp, ',');
		if (pComma2 != NULL)
		{
			strncpy(szMoney, szTemp, pComma2 - szTemp);
			szMoney[pComma2 - szTemp] = 0;
			strcat(szMoney, pComma2 + 1);
			strcpy(szNumber, szMoney);
		}
		else
			strcpy(szNumber, szTemp);
		m_nMoney = atoi(szNumber);
		CString strMoney(szNumber);
		int nLen = strlen(szNumber);
		if (nLen > 3 && nLen < 7)
			strMoney.Insert(nLen - 3, ',');
		else if (nLen >= 7)
		{
			if (nLen >= 10)
				strMoney.Delete(9, nLen - 9);
			m_nMoney = atoi(strMoney);
			int nNewLen = strMoney.GetLength();
			strMoney.Insert(nNewLen - 6, ',');
			strMoney.Insert(nNewLen - 2, ',');
		}
		m_EditAucMoney.SetWindowText(strMoney);
		::SendMessage(m_EditAucMoney.m_hWnd, EM_SETSEL, 12, 12);
		::SendMessage(m_EditAucMoney.m_hWnd, EM_SCROLLCARET, 0, 0);
	}
	else
	{
		m_nMoney = atoi(szMoney);
		CString strMoney(szMoney);
		int nLen = strlen(szMoney);
		if (nLen > 3 && nLen < 7)
			strMoney.Insert(nLen - 3, ',');
		else if (nLen >= 7)
		{
			if (nLen >= 10)
				strMoney.Delete(9, nLen - 9);
			m_nMoney = atoi(strMoney);
			int nNewLen = strMoney.GetLength();
			strMoney.Insert(nNewLen - 6, ',');
			strMoney.Insert(nNewLen - 2, ',');
		}
		m_EditAucMoney.SetWindowText(strMoney);
		::SendMessage(m_EditAucMoney.m_hWnd, EM_SETSEL, 12, 12);
		::SendMessage(m_EditAucMoney.m_hWnd, EM_SCROLLCARET, 0, 0);
	}
}

void CDlgAddAuction::OnBtnHelp()
{
}

void CDlgAddAuction::AfterCreate()
{
	if ( g_pGameFont )
		m_EditAucMoney.SetFont ( g_pGameFont ) ;
}

BOOL CDlgAddAuction::IsCaptureKey()
{
	if ( m_bShow && CWnd::GetFocus () == &m_EditAucMoney )
		return true ;
	return false ;
}
