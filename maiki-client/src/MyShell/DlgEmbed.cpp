#include "stdafx.h"
#include "myshell.h"
#include "DlgEmbed.h"

#include "Hero.h"
#include "Item.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	EMB_ON_ICON_DROP	= 0x13 ;
const int	EMB_DLG_ALL			= 0x3A ;
const int	EMB_CMD_FLASHITEM	= 0x3EB ;
const int	EMB_ON_EMBED_CLOSE	= 0x54 ;

CDlgEmbed::CDlgEmbed(CWnd* pParent )
	: CMyDialog(CDlgEmbed::IDD, pParent)
{
	m_nRealIcon = 0 ;
}


void CDlgEmbed::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1208, m_EmbedImaMonster);
	DDX_Control(pDX, 1210, m_EmbedBtnCancel);
	DDX_Control(pDX, 1255, m_EmbedBtnClose);
	DDX_Control(pDX, 1253, m_EmbedImaGood);
	DDX_Control(pDX, 1254, m_EmbedImaGem1);
	DDX_Control(pDX, 1209, m_EmbedBtnEmbed);
}

BEGIN_MESSAGE_MAP(CDlgEmbed, CMyDialog)
	ON_BN_CLICKED(1253, OnEmbedImaGood)
	ON_BN_CLICKED(1255, OnEmbedClose)
	ON_BN_CLICKED(1254, OnEmbedImaGem1)
	ON_BN_DOUBLECLICKED(1253, OnDoubleclickedEmbedImaGood)
	ON_BN_DOUBLECLICKED(1254, OnDoubleclickedEmbedImaGem1)
	ON_BN_CLICKED(1209, OnEmbedBtnEmbed)
	ON_BN_DOUBLECLICKED(1208, OnDoubleclickedEmbedImaMonster)
	ON_BN_CLICKED(1210, OnEmbedBtnCancel)
END_MESSAGE_MAP()

LRESULT CDlgEmbed::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEmbed::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	if ( ! m_EmbedImaGood.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1, "SmeltSash" ) )
		return false ;
	if ( ! m_EmbedImaGem1.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1, "PublicSash40" ) )
		return false ;
	if ( ! m_EmbedImaMonster.Init ( rect.left, rect.top, NULL, ITEM_IMAGE, -1, "PublicSash40" ) )
		return false ;
	m_EmbedImaGood.SetBkOffset ( 16, 16 ) ;
	if ( ! m_EmbedBtnEmbed.Init ( rect.left, rect.top, "PublicConfirm" ) )
		return false ;
	if ( ! m_EmbedBtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) )
		return false ;
	if ( ! m_EmbedBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) )
		return false ;
	m_strBg = "SmeltBG" ;
	return TRUE;
}

BOOL CDlgEmbed::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
														  m_strBg.c_str (),
														  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 1,
							m_Pnt.x,
							m_Pnt.y ) ;
		else
			return FALSE ;
		m_EmbedImaGood.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EmbedImaGem1.Show(m_Pnt.x,m_Pnt.y);
		m_EmbedImaMonster.Show(m_Pnt.x,m_Pnt.y);
		m_EmbedBtnEmbed.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EmbedBtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EmbedBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgEmbed::SetPickUpState( int nRealIcon)
{
	m_nRealIcon = nRealIcon ;
}

void CDlgEmbed::OnEmbedImaGood()
{
	if ( g_bPickUp && !m_EmbedImaGood.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.GetItem ( m_nRealIcon, true ) ;
		if ( pItem->IsEquipment () )
		{
			if ( pItem->GetAmount() != pItem->GetAmountLimit () )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10373 ) ) ;
				m_GoodID = 0 ;
				return ;
			}
			m_GoodID = pItem->GetID () ;
			m_EmbedImaGood.InsertImage (NULL,m_GoodID,0,true) ;
			CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_ON_ICON_DROP,  EMB_DLG_ALL) ;
			CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_CMD_FLASHITEM ) ;
		}
		else
			m_GoodID = 0 ;
	}
}

void CDlgEmbed::OnEmbedImaGem1()
{
	if ( g_bPickUp && !m_EmbedImaGem1.GetImageLoadState () )
	{
		CItem* pItem = g_objHero.GetItem ( m_nRealIcon, true ) ;
		if ( pItem != NULL && pItem->IsSoulStoneClass())
		{
			m_Gem1ID = pItem->GetID () ;
			m_EmbedImaGem1.InsertImage (NULL , m_Gem1ID ) ;
			CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_ON_ICON_DROP,  EMB_DLG_ALL) ;
			CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_CMD_FLASHITEM ) ;
		}
		else
			m_Gem1ID = 0;
	}
}

void CDlgEmbed::OnEmbedClose()
{
	m_EmbedImaGem1.RemoveImage () ;
	m_EmbedImaMonster.RemoveImage () ;
	m_EmbedImaGood.RemoveImage () ;
	m_GoodID = 0 ;
	m_Gem1ID = 0 ;
	m_MonsterID = 0 ;
	m_nRealIcon = 0 ;
	CMyDialog::EnableWindow(false) ;
	CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_ON_EMBED_CLOSE ) ;
}

void CDlgEmbed::OnDoubleclickedEmbedImaGood()
{
	if ( m_EmbedImaGood.GetImageLoadState () )
	{
		m_EmbedImaGood.RemoveImage () ;
		m_GoodID = 0;
		CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_CMD_FLASHITEM ) ;
	}
}

void CDlgEmbed::OnDoubleclickedEmbedImaGem1()
{
	if ( m_EmbedImaGem1.GetImageLoadState() )
	{
		m_EmbedImaGem1.RemoveImage () ;
		m_GoodID = 0;
		CDlgEmbed::GetParent ()->PostMessage ( WM_MY_MESSAGE, EMB_CMD_FLASHITEM ) ;
	}
}

void CDlgEmbed::OnEmbedBtnEmbed()
{
	if (m_EmbedImaGood.GetImageLoadState()
		&& m_EmbedImaGem1.GetImageLoadState())
	{
		g_objHero.ImproveSoulDegree(m_GoodID,m_Gem1ID);
		CDlgEmbed::OnEmbedClose();
	}
}

void CDlgEmbed::OnDoubleclickedEmbedImaMonster()
{
	if (m_EmbedImaMonster.GetImageLoadState())
	{
		m_EmbedImaMonster.RemoveImage();
		m_MonsterID = 0;
	}
}

void CDlgEmbed::OnEmbedBtnCancel()
{
	CDlgEmbed::OnEmbedClose();
}

void CDlgEmbed::OnCloseB()
{
	CDlgEmbed::OnEmbedClose();
}
