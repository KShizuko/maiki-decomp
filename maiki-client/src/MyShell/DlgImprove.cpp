#include "stdafx.h"
#include "myshell.h"
#include "DlgImprove.h"

#include "Hero.h"
#include "Item.h"
#include "ItemData.h"
#include "GameMsg.h"
#include "Player.h"
#include "GamePlayerSet.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IMP_ON_MSGDLG_HIDE	= 0x0C ;
const int	IMP_ON_MSGDLG_POINT	= 0x0D ;
const int	IMP_ON_MSGDLG_IMAGE	= 0x0F ;
const int	IMP_ON_MSGDLG_GOODS	= 0x0B ;
const int	IMP_DLG_IMPROVE		= 0x1E ;
const int	IMP_ON_ICON_DROP	= 0x13 ;
const int	IMP_DLG_ALL			= 0x3A ;
const int	IMP_CMD_FLASHITEM	= CMD_NORMAL + 3 ;
const int	IMP_ON_IMPROVE_CLOSE = 0x28 ;
const int	IMP_ON_GEM_TIP		= 0xD0 ;
const int	IMP_CMD_MSG			= CMD_NORMAL + 197 ;
const int	IMP_GHOSTGEM_TYPE	= 38000 ;

CDlgImprove::CDlgImprove(CWnd* pParent )
	: CMyDialog(CDlgImprove::IDD, pParent)
{
	m_nImproveType = -1;
	m_nIconRealID = 0 ;
	m_GoodID = 0;
	m_GemID = 0;
	m_bFlash = 0 ;
	m_dwFlashTime = 99999999 ;
	m_pItemCopy = NULL ;
	m_pGemItem = NULL ;
	m_bForging = false ;
	m_idGemType = 0 ;
	m_bShowGem = false ;
}


void CDlgImprove::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1211, m_ImgForge);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1210, m_ImgSword);
	DDX_Control(pDX, 1393, m_BtnHelp);
	DDX_Control(pDX, IDC_IMPROVE_BTN_CLOSEB, m_ImproveBtnCloseB);
	DDX_Control(pDX, 1209, m_ImproveBtnClose);
	DDX_Control(pDX, 1206, m_ImproveImaGood);
	DDX_Control(pDX, 1207, m_ImproveImaGem);
	DDX_Control(pDX, 1208, m_ImproveBtnImp);
}

BEGIN_MESSAGE_MAP(CDlgImprove, CMyDialog)
	ON_BN_CLICKED(1207, OnImproveImaGem)
	ON_BN_CLICKED(1206, OnImproveImaGood)
	ON_BN_CLICKED(1208, OnImproveBtnImp)
	ON_BN_CLICKED(1209, OnImproveBtnClose)
	ON_BN_DOUBLECLICKED(1207, OnDoubleclickedImproveImaGem)
	ON_BN_DOUBLECLICKED(1206, OnDoubleclickedImproveImaGood)
	ON_BN_CLICKED(IDC_IMPROVE_BTN_CLOSEB, OnImproveBtnCloseb)
	ON_BN_CLICKED(1393, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgImprove::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		CDlgImprove::ResetImproveDlg();
		if (wParam)
		{
			m_ImgSword.AddImageEffect ( "interface018", true, false ) ;
			switch ( m_nImproveType )
			{
			case 0:
				m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10903 ) ) ;
				break ;
			case 1:
				m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10904 ) ) ;
				break ;
			case 2:
				m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10905 ) ) ;
				break ;
			case 3:
				m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10906 ) ) ;
				break ;
			case 4:
				m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10907 ) ) ;
				break ;
			}
			m_pGemItem = NULL ;
			break ;
		}
		else
		{
			if ( m_pItemCopy != NULL )
				delete m_pItemCopy ;
			m_pItemCopy = NULL ;
			m_ImgSword.DelImageEffect ( "" ) ;
			m_ImgForge.DelImageEffect ( "" ) ;
			break ;
		}
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgImprove::OnCloseB();
			return true ;
		}
		break ;
	case WM_MY_MESSAGE:
		switch(wParam)
		{
		case IMP_ON_MSGDLG_HIDE:
			CDlgImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_HIDE);
			break;
		case IMP_ON_MSGDLG_POINT:
			CDlgImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_POINT, lParam ) ;
			break;
		case IMP_ON_MSGDLG_IMAGE:
			CDlgImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_GOODS, IMP_DLG_IMPROVE ) ;
			break ;
		default:
			break;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgImprove::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgImprove::GetDlgRect ( rect ) ;

	if ( ! m_ImproveImaGood.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, 1, "SmeltSash" ) )
		return false ;
	m_ImproveImaGood.SetItemPos(IMP_DLG_IMPROVE);
	m_ImproveImaGood.SetBkOffset ( 16, 16 ) ;
	if ( ! m_ImproveImaGem.Init ( rect.left, rect.top, NULL, ITEM20_IMAGE, 2, "SmeltSash" ) )
		return false ;
	m_ImproveImaGem.SetBkOffset ( 16, 16 ) ;
	m_ImgSword.Init ( rect.left, rect.top, "SmeltSword", BG_IMAGE ) ;
	m_ImgForge.Init ( rect.left, rect.top, "", BG_IMAGE ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	if ( ! m_ImproveBtnImp.Init ( rect.left, rect.top, "PublicConfirm" ) )
		return false ;
	if ( ! m_ImproveBtnClose.Init ( rect.left, rect.top, "PublicCancel" ) )
		return false ;
	m_ImproveBtnCloseB.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_strBg = "SmeltBG" ;

	return TRUE;
}

BOOL CDlgImprove::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0, m_Pnt.x,m_Pnt.y ) ;
		else
			return false ;

		m_ImproveImaGem.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveImaGood.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSword.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ImproveBtnImp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImproveBtnCloseB.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_nImproveType == 4 )
		{
			CRect rc ;
			if ( m_GoodID == 0 )
			{
				::GetWindowRect ( m_ImproveImaGood.m_hWnd, rc ) ;
				CDlgImprove::ScreenToClient ( rc ) ;
				CMyBitmap::ShowString ( rc.left + m_Pnt.x - 4, rc.top + m_Pnt.y + 5, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141419 ) ) ;
				CMyBitmap::ShowString ( rc.left + m_Pnt.x - 4, rc.top + m_Pnt.y + 23, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141420 ) ) ;
				CMyBitmap::ShowString ( rc.left + m_Pnt.x - 4, rc.top + m_Pnt.y + 41, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141424 ) ) ;
			}
			if ( m_GemID == 0 )
			{
				::GetWindowRect ( m_ImproveImaGem.m_hWnd, rc ) ;
				CDlgImprove::ScreenToClient ( rc ) ;
				int nOffset = ( rc.bottom - rc.top ) / 2 - 6 ;
				CMyBitmap::ShowString ( rc.left + m_Pnt.x - 4, m_Pnt.y + nOffset + rc.top, 0xFFFFFFFF, GameDataSetQuery()->GetStr ( 141421 ) ) ;
			}
		}

		if ( m_bForging )
		{
			char szEffect[64] = "" ;
			switch ( m_nImproveType )
			{
			case 0:
				strcpy ( szEffect, "Forging01" ) ;
				break ;
			case 1:
			case 4:
				strcpy ( szEffect, "Forging03" ) ;
				break ;
			case 2:
				strcpy ( szEffect, "Forging02" ) ;
				break ;
			}
			CDlgImprove::TestForgeEffect ( szEffect ) ;
		}
		if ( m_bShowGem )
			CDlgImprove::ShowGemIcon ( m_idGemType ) ;
		m_ImgForge.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgImprove::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONDOWN )
	{
		if ( m_ImproveImaGood.IsMouseFocus () )
		{
			m_ImproveImaGood.RemoveImage () ;
			m_GoodID = 0 ;
			return CMyDialog::PreTranslateMessage(pMsg);
		}
		if ( m_ImproveImaGem.IsMouseFocus () )
		{
			m_GemID = 0 ;
			m_bShowGem = false ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgImprove::OnImproveImaGem()
{
	if ( m_GemID != 0 )
	{
		if ( !g_bPickUp )
			return ;
		CItem* pItem = g_objHero.GetItem ( m_GemID, true ) ;
		if ( pItem == NULL )
			return ;
		if ( pItem->IsSoulStoneClass () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160045 ) ) ;
		else if ( pItem->IsMagicSoulHeart () )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160044 ) ) ;
		return ;
	}
	if ( g_bPickUp )
	{
		CItem* pItem = g_objHero.GetItem ( m_nIconRealID, true ) ;
		if ( pItem != NULL )
		{
			int ItemType = pItem->GetSubType()/1000*1000;
			m_pGemItem = pItem ;
			bool bPickInOk = false;
			switch(m_nImproveType)
			{
			case 0:
				if ( pItem->IsDragonBall () )
					bPickInOk = true;
				else if ( pItem->IsSoulking () )
				{
					if ( pItem->TestStatus ( 0x40 ) )
					{
						::PostCmd ( IMP_CMD_MSG, 127303 ) ;
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP, IMP_DLG_ALL ) ;
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
					}
					else
					{
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP, IMP_DLG_ALL ) ;
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_GEM_TIP, 1 ) ;
					}
				}
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140807 ) ) ;
				break;
			case 1:
				if ( pItem->IsSoulStoneClass () )
					bPickInOk = true;
				else if ( pItem->IsMagicSoulHeart () )
				{
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_GEM_TIP, 3 ) ;
					if ( g_objHero.GetItem ( m_GoodID, true ) == NULL )
						bPickInOk = true;
					else
					{
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP, IMP_DLG_ALL ) ;
						CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
					}
				}
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141406 ) ) ;
				break;
			case 2:
				if ( pItem->IsShootingStar () )
					bPickInOk = true;
				else if ( pItem->IsDragonHeart () )
				{
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP, IMP_DLG_ALL ) ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
					CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_GEM_TIP, 2 ) ;
				}
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140806 ) ) ;
				break;
			case 3:
				if (ItemType == IMP_GHOSTGEM_TYPE)
					bPickInOk = true;
				break;
			case 4:
				if ( m_GemID != 0 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141425 ) ) ;
					m_GoodID = 0 ;
					return ;
				}
				if ( pItem->IsSoulStoneClass () )
					bPickInOk = true;
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120101 ) ) ;
				break;
			default:
				break;
			}
			CDlgImprove::InsertGem ( bPickInOk ) ;
		}
	}
}

void CDlgImprove::InsertGem(bool bPickInOk)
{
	if (bPickInOk)
	{
		if ( m_pGemItem == NULL )
			return ;
		m_GemID = m_pGemItem->GetID () ;
		m_idGemType = m_pGemItem->GetTypeID () ;
		m_bShowGem = true ;
		CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP,  IMP_DLG_ALL) ;
		CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
		if ( m_GoodID != 0 )
			return ;
		switch ( m_nImproveType )
		{
		case 0:
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140803 ) ) ;
			break ;
		case 1:
			if ( m_pGemItem->IsSoulStoneClass () )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160038 ) ) ;
			else if ( m_pGemItem->IsMagicSoulHeart () )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160040 ) ) ;
			break ;
		case 2:
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140802 ) ) ;
			break ;
		}
	}
	else
		m_GemID = 0;
}

void CDlgImprove::OnImproveImaGood()
{
	if ( g_bPickUp && !m_ImproveImaGood.GetImageLoadState () && m_nIconRealID != 0 )
	{
		CItem* pItem = g_objHero.GetItem ( m_nIconRealID, true ) ;
		if ( pItem != NULL &&
			 ( pItem->GetSort() == ITEMSORT_HELMET ||
			   pItem->GetSort() == ITEMSORT_NECKLACE ||
			   pItem->GetSort() == ITEMSORT_ARMOR ||
			   pItem->GetSort() == ITEMSORT_WEAPON_SINGLE_HAND ||
			   pItem->GetSort() == ITEMSORT_WEAPON_DOUBLE_HAND ||
			   pItem->GetSort() == ITEMSORT_SHIELD ||
			   pItem->GetSort() == ITEMSORT_RING ||
			   pItem->GetSort() == ITEMSORT_TREASURE ||
			   pItem->GetSort() == ITEMSORT_SHOES ||
			   pItem->GetSort() == 14 ) )
		{
			if ( pItem->GetAmount() != pItem->GetAmountLimit () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10373 ) ) ;
				m_GoodID = 0 ;
				return ;
			}
			if ( pItem->TestStatus ( _ITEM_STATUS_NOT_IDENT ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140808 ) ) ;
				m_GoodID = 0 ;
				return ;
			}
			if ( CItem::ItemGetSort ( pItem->GetTypeID () ) == 14 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141400 ) ) ;
				m_GoodID = 0 ;
				return ;
			}
			{
				switch(m_nImproveType)
				{
				case 0:
					{
						OBJID idType = pItem->GetTypeID() % 10;
						if (idType >=4)
						{
							g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10680));
							m_GoodID = 0;
							return;
						}
						ItemTypeInfo pInfo;
						if (!CItem::s_ItemData.GetItemTypeInfo(pItem->GetTypeID()+1,pInfo))
						{
							g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10900));
							m_GoodID = 0;
							return;
						}
						if ( m_GemID == 0 )
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140801 ) ) ;
					}
					break;
				case 1:
					if (pItem->GetAddition()>=9)
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10681));
						m_GoodID = 0;
						return;
					}
					ItemAdditionInfo pInfo;
					if (!CItem::s_ItemData.GetItemAdditionInfo(pItem->GetTypeID(),pItem->GetAddition()+1,pInfo))
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10902));
						m_GoodID = 0;
						return;
					}
					if ( m_GemID == 0 )
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160037 ) ) ;
					break;
				case 2:
					{
						ItemTypeInfo pInfo;
						if (!CItem::s_ItemData.GetItemTypeInfo(pItem->GetTypeID()+10,pInfo))
						{
							g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10682));
							m_GoodID = 0;
							return;
						}
						if ( m_GemID == 0 )
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140800 ) ) ;
#pragma push_macro("new")
#undef new
						CItem* pCopy = new (std::nothrow) CItem ;
#pragma pop_macro("new")
						m_pItemCopy = pCopy ;
						memcpy ( pCopy, pItem, sizeof ( CItem ) ) ;
						m_pItemCopy->Create ( pItem->GetID (), pItem->GetTypeID () + 10 ) ;
						m_pItemCopy->SetMagic3 ( pItem->GetMagic3 () ) ;
						m_pItemCopy->SetGem1 ( pItem->GetGem1 () ) ;
						m_pItemCopy->SetGem2 ( pItem->GetGem2 () ) ;
					}
					break;
				case 3:
					break;
				case 4:
					if ( m_GoodID != 0 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141423 ) ) ;
						m_GoodID = 0 ;
						return ;
					}
					if ( pItem->GetLevelRequired () < 85 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141422 ) ) ;
						m_GoodID = 0 ;
						return ;
					}
					if ( pItem->GetAddition () < 9 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141417 ) ) ;
						m_GoodID = 0 ;
						return ;
					}
					if ( pItem->GetAddition () > 11 )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141418 ) ) ;
						m_GoodID = 0 ;
						return ;
					}
					break;
				default:
					break;
				}
			}
			m_GoodID = pItem->GetID () ;
			m_ImproveImaGood.InsertImage (NULL,m_GoodID,0,true) ;
			CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP,  IMP_DLG_ALL) ;
			CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
		}
		else
		{
			m_GoodID = 0 ;
			if ( m_nImproveType == 1 )
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142263 ) ) ;
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141416 ) ) ;
		}
	}
}

void CDlgImprove::ShowNpcEffect(int nData)
{
	CPlayer* pNpc = g_objPlayerSet.GetPlayer ( g_objHero.GetData1C60 (), false ) ;
	switch ( m_nImproveType )
	{
	case 0:
		if ( pNpc == NULL )
			return ;
		pNpc->m_objEffect.Clear () ;
		pNpc->m_objEffect.Add ( "QualityL+v_l_arm" ) ;
		pNpc->SetActionCmd ( 0xBF ) ;
		return ;
	case 1:
	case 4:
		{
			if ( pNpc == NULL )
				return ;
			pNpc->m_objEffect.Add ( "SoulR+v_r_arm" ) ;
			pNpc->m_objEffect.Add ( "SoulL+v_l_arm" ) ;
			pNpc->SetActionCmd ( 0xBF ) ;
			CMyPos pos ;
			pNpc->GetPos ( pos ) ;
			CCommand cmd ;
			cmd.bAddUp = true ;
			cmd.nDir = pNpc->GetDirection () ;
			cmd.iType = 7 ;
			cmd.iStatus = 0 ;
			cmd.bData = false ;
			cmd.dwData = 2 ;
			cmd.posTarget.x = pos.x ;
			cmd.posTarget.y = pos.y ;
			cmd.nData = 0xC0 ;
			pNpc->SetTimerCommand ( cmd, ::TimeGet () + 2000 ) ;
		}
		return ;
	case 2:
		if ( pNpc == NULL )
			return ;
		pNpc->m_objEffect.Add ( "LevelR+v_r_arm" ) ;
		pNpc->m_objEffect.Add ( "LevelL+v_l_arm" ) ;
		pNpc->SetActionCmd ( 0xBF ) ;
		return ;
	case 3:
		{
			if ( pNpc == NULL )
				return ;
			pNpc->m_objEffect.Add ( "GemR+v_r_arm" ) ;
			pNpc->m_objEffect.Add ( "GemL+v_l_arm" ) ;
			pNpc->SetActionCmd ( 0xBF ) ;
			CMyPos pos ;
			pNpc->GetPos ( pos ) ;
			CCommand cmd ;
			cmd.bAddUp = true ;
			cmd.nDir = pNpc->GetDirection () ;
			cmd.iType = 7 ;
			cmd.iStatus = 0 ;
			cmd.bData = false ;
			cmd.dwData = 2 ;
			cmd.posTarget.x = pos.x ;
			cmd.posTarget.y = pos.y ;
			cmd.nData = 0xC0 ;
			m_dwFlashTime = ::TimeGet () + 2000 ;
			pNpc->SetTimerCommand ( cmd, m_dwFlashTime + 2000 ) ;
			m_bFlash = 1 ;
			g_objHero.m_objEffect.Add ( "HeroGem" ) ;
		}
		return ;
	}
}

void CDlgImprove::OnImproveBtnImp()
{
	if ( m_ImproveImaGood.GetImageLoadState() && m_GemID != 0 )
	{
		CItem* pItem = g_objHero.GetItem(m_GemID, true);
		if (pItem)
		{
			m_bForging = false ;
			char szEffect[64] = "" ;
			switch ( m_nImproveType )
			{
			case 0:
				g_objHero.ImproveQuality( m_GoodID, m_GemID ) ;
				strcpy ( szEffect, "Forging01" ) ;
				break ;
			case 1:
				g_objHero.ImproveSoulDegree(m_GoodID,m_GemID );
				strcpy ( szEffect, "Forging03" ) ;
				break ;
			case 2:
				g_objHero.UpLevelItem(m_GoodID,m_GemID);
				strcpy ( szEffect, "Forging02" ) ;
				break ;
			case 3:
				g_objHero.ImproveMagic(m_GoodID,m_GemID);
				break ;
			case 4:
				g_objHero.UpgradeEquip6(m_GoodID,m_GemID);
				strcpy ( szEffect, "Forging03" ) ;
				break ;
			}
			m_pGemItem = NULL ;
			CDlgImprove::PlayForgeEffect ( szEffect ) ;
			CDlgImprove::ShowNpcEffect ( 0 ) ;
		}
	}
	else if ( !m_ImproveImaGood.GetImageLoadState () )
	{
		if ( m_GemID != 0 )
		{
			CItem* pItem = g_objHero.GetItem ( m_GemID, true ) ;
			if ( pItem != NULL )
			{
				if ( pItem->IsMagicSoulHeart () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160041 ) ) ;
					return ;
				}
				if ( pItem->IsSoulStoneClass () )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 141404 ) ) ;
					return ;
				}
			}
		}
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120103 ) ) ;
	}
	else if ( m_GemID == 0 )
	{
		if ( m_nImproveType == 1 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160046 ) ) ;
		else if ( m_nImproveType == 4 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120101 ) ) ;
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 120104 ) ) ;
	}
}

void CDlgImprove::OnImproveBtnClose()
{
	m_bShowGem = false ;
	m_ImproveImaGood.RemoveImage () ;
	CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_IMPROVE_CLOSE ) ;
	CDlgImprove::EnableWindow(false) ;
}

void CDlgImprove::SetPickUpState(int nIconRealID)
{
	m_nIconRealID = nIconRealID ;
}

DWORD CDlgImprove::GetMouseMoveId()
{
	if ( m_ImproveImaGem.m_bMouseMove )
		return m_GemID ;
	else
		return m_GoodID ;
}

void CDlgImprove::OnDoubleclickedImproveImaGem()
{
	if ( m_GemID != 0 )
	{
		m_GemID = 0;
		CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
	}
}

void CDlgImprove::OnDoubleclickedImproveImaGood()
{
	if ( m_ImproveImaGood.GetImageLoadState () )
	{
		m_ImproveImaGood.RemoveImage () ;
		m_GoodID = 0;
		CDlgImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_CMD_FLASHITEM ) ;
	}
}

void CDlgImprove::OnImproveBtnCloseb()
{
	CDlgImprove::OnImproveBtnClose () ;
}

void CDlgImprove::ResetImproveDlg()
{
	m_ImproveImaGood.RemoveImage();
	m_bShowGem = false ;

	m_GoodID = 0;
	m_GemID = 0;
	m_pGemItem = NULL ;
}

void CDlgImprove::OnCloseB()
{
	CDlgImprove::OnImproveBtnClose();
}

void CDlgImprove::OnBtnHelp()
{
}

void CDlgImprove::TestForgeEffect(const char* pszEffect)
{
	if ( pszEffect == NULL || strlen ( pszEffect ) == 0 )
		return ;
	if ( !m_ImgForge.TestImageEffect ( pszEffect ) )
	{
		CDlgImprove::ResetImproveDlg () ;
		if ( m_pItemCopy != NULL )
			delete m_pItemCopy ;
		m_pItemCopy = NULL ;
		m_ImgSword.DelImageEffect ( "" ) ;
		m_bForging = false ;
	}
	else
		CDlgImprove::ShowGemIcon ( m_idGemType ) ;
}

void CDlgImprove::ShowGemIcon(OBJID idType)
{
	IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( idType, 0 ) ;
	if ( pIcon == NULL )
		return ;
	CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
	if ( pBmp == NULL )
		return ;
	CRect rc ;
	::GetWindowRect ( m_ImproveImaGem.m_hWnd, rc ) ;
	CDlgImprove::ScreenToClient ( rc ) ;
	int nWidth, nHeight ;
	pBmp->GetSize ( nWidth, nHeight ) ;
	int nScale = 100 ;
	if ( nWidth != 0 )
		nScale = ( rc.right - rc.left ) * 100 / nWidth ;
	pBmp->ShowEx ( m_Pnt.x + rc.left, m_Pnt.y + rc.top, NULL, nWidth * nScale / 100, nHeight * nScale / 100 ) ;
}

void CDlgImprove::PlayForgeEffect(const char* pszEffect)
{
	if ( pszEffect == NULL || strlen ( pszEffect ) == 0 )
		return ;
	m_ImgForge.AddImageEffect ( pszEffect, false, false ) ;
	m_bForging = true ;
	m_bShowGem = false ;
}
