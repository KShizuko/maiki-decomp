#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterNewTalent.h"
#include "Hero.h"
#include "Pet.h"
#include "Magic.h"
#include "Gamemsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NTL_ON_ICON_DROP	= 0x13 ;
const int	NTL_DLG_ALL			= 0x3A ;
const int	NTL_OWNER_TALENT	= 0x50 ;
const int	NTL_OWNER_SKILL		= 0x51 ;

CDlgMonsterNewTalent::CDlgMonsterNewTalent(CWnd* pParent )
	: CMyDialog(CDlgMonsterNewTalent::IDD, pParent)
{
}


void CDlgMonsterNewTalent::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1466, m_ImgMonster);
	DDX_Control(pDX, 1880, m_StaTTalent);
	DDX_Control(pDX, 1881, m_StaTSkill);
	DDX_Control(pDX, 1878, m_StaTLevel);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1882, m_StaTGrow);
	DDX_Control(pDX, 1542, m_StaName);
	DDX_Control(pDX, 1879, m_StaLevel);
	DDX_Control(pDX, 1883, m_StaGrow);
	DDX_Control(pDX, 1899, m_GridSkill);
	DDX_Control(pDX, 1860, m_GridTalent);
	DDX_Control(pDX, 1900, m_BtnNewTalent);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMonsterNewTalent, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1900, OnBtnNewTalent)
	ON_BN_CLICKED(1466, OnImgMonster)
END_MESSAGE_MAP()

void CDlgMonsterNewTalent::OnBtnCancel()
{
	CDlgMonsterNewTalent::ResetNewTalent () ;
}

void CDlgMonsterNewTalent::OnBtnClose()
{
	CDlgMonsterNewTalent::EnableWindow ( false ) ;
}

void CDlgMonsterNewTalent::OnBtnHelp()
{
}

void CDlgMonsterNewTalent::OnBtnNewTalent()
{
	if ( !g_objHero.GetItem ( m_idMonster, true ) )
		CDlgMonsterNewTalent::ResetNewTalent () ;
	else
		::PostCmd ( CMD_NORMAL + 185 ) ;
}

LRESULT CDlgMonsterNewTalent::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_idNpc = 0 ;
		CDlgMonsterNewTalent::ResetNewTalent () ;
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterNewTalent::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterNewTalent::GetDlgRect(rect);

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnNewTalent.Init ( rect.left, rect.top, "PetEdu" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 50151 ) ) ;
	m_StaTGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 50152 ) ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaGrow.Init ( rect.left, rect.top ) ;
	m_StaName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.SetFontType ( 2 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 50140 ) ) ;
	m_StaTTalent.Init ( rect.left, rect.top, 3 ) ;
	m_StaTTalent.SetWindowText ( GameDataSetQuery()->GetStr ( 50141 ) ) ;
	m_StaTSkill.Init ( rect.left, rect.top, 3 ) ;
	m_StaTSkill.SetWindowText ( GameDataSetQuery()->GetStr ( 50142 ) ) ;
	m_GridTalent.Init ( rect.left, rect.top, 1, 3, NTL_OWNER_TALENT ) ;
	m_GridTalent.SetShowType ( 1 ) ;
	m_GridTalent.ReSetGridSpace ( 14, 0 ) ;
	m_GridSkill.Init ( rect.left, rect.top, 2, 4, NTL_OWNER_SKILL ) ;
	m_GridSkill.SetShowType ( 1 ) ;
	m_GridSkill.ReSetGridSpace ( 14, 0 ) ;
	m_ImgMonster.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	m_ImgMonster.InsertImage ( "PetVrBg" ) ;
	CRect rcMonster ;
	m_ImgMonster.GetWindowRect ( rcMonster ) ;
	m_nOffsetX = rcMonster.left - rect.left ;
	m_nOffsetY = rcMonster.top - rect.top ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgMonsterNewTalent::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( pItem )
	{
		m_BtnNewTalent.EnableWindow ( true ) ;
		int nTalent = ( pItem->GetMagic3 () != 0 ) + ( pItem->GetMagic2 () != 0 ) + ( pItem->GetMagic1 () != 0 ) ;
		CPet* pPet = g_objHero.GetPetByItem ( m_idMonster ) ;
		int nMagic = 0 ;
		if ( pPet )
			nMagic = pPet->GetMagicAmount ( 0 ) ;
		if ( pItem->GetMonsterGrow () > 1 )
		{
			if ( nTalent > 0 && !m_idTalent1 && !m_idTalent2 )
				m_BtnNewTalent.EnableWindow ( false ) ;
			if ( nMagic > 0 && !m_idSkill1 && !m_idSkill2 )
				m_BtnNewTalent.EnableWindow ( false ) ;
		}
		else
		{
			if ( nTalent > 0 && !m_idTalent1 )
				m_BtnNewTalent.EnableWindow ( false ) ;
			if ( nMagic > 0 && !m_idSkill1 )
				m_BtnNewTalent.EnableWindow ( false ) ;
		}
	}
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_ImgMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( pItem && m_idMonster && m_nLook )
	{
		m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
		char szText[32] = "" ;
		_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
		m_StaLevel.SetWindowText ( szText ) ;
		m_StaGrow.SetWindowText ( GameDataSetQuery()->GetStr ( pItem->GetMonsterGrow () + 50200 ) ) ;
	}
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTGrow.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGrow.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTTalent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_GridTalent.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_GridSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nLook )
	{
		CMyPos posMonster = { m_nOffsetX + m_Pnt.x, m_nOffsetY + m_Pnt.y } ;
		m_3dMonster.ShowPet ( m_nLook, posMonster ) ;
		if ( m_BtnNewTalent.IsWindowEnabled () )
			m_BtnNewTalent.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnCancel.IsWindowEnabled () )
			m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgMonsterNewTalent::ResetNewTalent()
{
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaGrow.SetWindowText ( "" ) ;
	m_objEffect.Clear () ;
	m_idMonster = 0 ;
	m_nLook = 0 ;
	m_idTalent1 = 0 ;
	m_idTalent2 = 0 ;
	m_idSkill1 = 0 ;
	m_idSkill2 = 0 ;
	m_StaName.SetWindowText ( "" ) ;
	m_BtnNewTalent.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_GridSkill.RemoveIcon ( 0, 0, true ) ;
	m_GridSkill.ClearIconSelect () ;
	m_GridSkill.SetAble50 ( 8 ) ;
	m_GridTalent.RemoveIcon ( 0, 0, true ) ;
	m_GridTalent.ClearIconSelect () ;
	m_ImgMonster.EnableWindow ( true ) ;
}

void CDlgMonsterNewTalent::InsertMonster(OBJID idItem)
{
	if ( m_idMonster == 0 )
	{
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem && pItem->GetPackageType () == 1 )
			m_idMonster = idItem ;
	}
}

void CDlgMonsterNewTalent::OnImgMonster()
{
	if ( !g_bPickUp || !m_idMonster || m_nLook )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	CPet* pPet = g_objHero.GetPetByItem ( m_idMonster ) ;
	if ( !pItem || !pPet )
		return ;
	if ( pItem->GetPackageType () == 1 )
	{
		CPet* pCalled = g_objHero.GetPetByItemID ( m_idMonster ) ;
		if ( !pCalled )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50145 ) ) ;
			return ;
		}
		if ( pCalled->TestStatus ( USERSTATUS_GHOST ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50147 ) ) ;
			return ;
		}
		if ( pItem->GetAmountLimit () < 80 )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50144 ) ) ;
			return ;
		}
		m_ImgMonster.EnableWindow ( false ) ;
		m_nLook = pItem->GetTypeID () % 10000 ;
		m_BtnNewTalent.EnableWindow ( true ) ;
		m_BtnCancel.EnableWindow ( true ) ;
		m_GridTalent.RemoveIcon ( 0, 0, true ) ;
		int nIndex = 0 ;
		if ( pItem->GetMagic1 () )
			m_GridTalent.InsertIcon ( 1, 1, pItem->GetMagic1 (), nIndex++, ICON_TYPE_PETTANTLE ) ;
		if ( pItem->GetMagic2 () )
			m_GridTalent.InsertIcon ( 1, 1, pItem->GetMagic2 (), nIndex++, ICON_TYPE_PETTANTLE ) ;
		if ( pItem->GetMagic3 () )
			m_GridTalent.InsertIcon ( 1, 1, pItem->GetMagic3 (), nIndex++, ICON_TYPE_PETTANTLE ) ;
		int nAmount = pPet->GetMagicAmount ( 0 ) ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CMagic* pMagic = pPet->GetMagicByIndex ( i, 0 ) ;
			if ( pMagic )
				m_GridSkill.InsertIcon ( 1, 1, pMagic->GetIDType (), i, ICON_TYPE_SKILL ) ;
		}
		if ( pItem->GetMonsterGrow () > 1 )
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110002 ) ) ;
		else
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110001 ) ) ;
		int nAble = (int)pItem->GetData2A8 () ;
		if ( nAble >= 5 && nAble <= 8 )
			m_GridSkill.SetAble50 ( nAble ) ;
	}
	CDlgMonsterNewTalent::GetParent ()->PostMessage ( WM_MY_MESSAGE, NTL_ON_ICON_DROP, NTL_DLG_ALL ) ;
	CDlgMonsterNewTalent::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
}

void CDlgMonsterNewTalent::SelectTalent(OBJID idType)
{
	if ( idType <= 0 )
		return ;
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( !pItem )
		return ;
	if ( pItem->GetMonsterGrow () > 1 )
	{
		if ( idType == m_idTalent1 )
		{
			m_GridTalent.SetIconSelect ( idType, false ) ;
			m_idTalent1 = m_idTalent2 ;
			m_idTalent2 = 0 ;
			return ;
		}
		if ( idType == m_idTalent2 )
		{
			m_GridTalent.SetIconSelect ( idType, false ) ;
			m_idTalent2 = 0 ;
			return ;
		}
		if ( m_idTalent1 && m_idTalent2 )
		{
			m_GridTalent.SetIconSelect ( m_idTalent1, false ) ;
			m_idTalent1 = m_idTalent2 ;
			m_idTalent2 = idType ;
			m_GridTalent.SetIconSelect ( idType, true ) ;
		}
		else if ( m_idTalent1 && !m_idTalent2 )
		{
			m_idTalent2 = idType ;
			m_GridTalent.SetIconSelect ( idType, true ) ;
		}
		else if ( !m_idTalent1 )
		{
			m_idTalent1 = idType ;
			m_GridTalent.SetIconSelect ( idType, true ) ;
		}
	}
	else
	{
		if ( m_idTalent1 == idType )
		{
			m_GridTalent.SetIconSelect ( idType, false ) ;
			m_idTalent1 = 0 ;
			return ;
		}
		if ( !m_idTalent1 )
		{
			m_idTalent1 = idType ;
			m_GridTalent.SetIconSelect ( idType, true ) ;
			return ;
		}
		m_GridTalent.SetIconSelect ( m_idTalent1, false ) ;
		m_idTalent1 = idType ;
		m_GridTalent.SetIconSelect ( idType, true ) ;
	}
}

void CDlgMonsterNewTalent::SelectSkill(OBJID idType)
{
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( !pItem )
		return ;
	if ( pItem->GetMonsterGrow () > 1 )
	{
		if ( idType == m_idSkill1 )
		{
			m_GridSkill.SetIconSelect ( idType, false ) ;
			m_idSkill1 = m_idSkill2 ;
			m_idSkill2 = 0 ;
			return ;
		}
		if ( idType == m_idSkill2 )
		{
			m_GridSkill.SetIconSelect ( idType, false ) ;
			m_idSkill2 = 0 ;
			return ;
		}
		if ( m_idSkill1 && m_idSkill2 )
		{
			m_GridSkill.SetIconSelect ( m_idSkill1, false ) ;
			m_idSkill1 = m_idSkill2 ;
			m_idSkill2 = idType ;
			m_GridSkill.SetIconSelect ( idType, true ) ;
		}
		else if ( m_idSkill1 && !m_idSkill2 )
		{
			m_idSkill2 = idType ;
			m_GridSkill.SetIconSelect ( idType, true ) ;
		}
		else if ( !m_idSkill1 )
		{
			m_idSkill1 = idType ;
			m_GridSkill.SetIconSelect ( idType, true ) ;
		}
	}
	else
	{
		if ( m_idSkill1 == idType )
		{
			m_GridSkill.SetIconSelect ( idType, false ) ;
			m_idSkill1 = 0 ;
			return ;
		}
		if ( !m_idSkill1 )
		{
			m_idSkill1 = idType ;
			m_GridSkill.SetIconSelect ( idType, true ) ;
			return ;
		}
		m_GridSkill.SetIconSelect ( m_idSkill1, false ) ;
		m_idSkill1 = idType ;
		m_GridSkill.SetIconSelect ( idType, true ) ;
	}
}

void CDlgMonsterNewTalent::SendNewTalent()
{
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( !pItem )
		return ;
	if ( pItem->GetMonsterGrow () > 1 )
	{
		if ( m_idTalent1 )
			g_objHero.SendPetAction260A ( m_idNpc, m_idMonster, m_idTalent1 ) ;
		if ( m_idTalent2 )
			g_objHero.SendPetAction260A ( m_idNpc, m_idMonster, m_idTalent2 ) ;
		if ( m_idSkill1 )
			g_objHero.SendPetAction260B ( m_idNpc, m_idMonster, m_idSkill1 ) ;
		if ( m_idSkill2 )
			g_objHero.SendPetAction260B ( m_idNpc, m_idMonster, m_idSkill2 ) ;
	}
	else
	{
		if ( m_idTalent1 )
			g_objHero.SendPetAction260A ( m_idNpc, m_idMonster, m_idTalent1 ) ;
		if ( m_idSkill1 )
			g_objHero.SendPetAction260B ( m_idNpc, m_idMonster, m_idSkill1 ) ;
	}
	g_objHero.SendPetAction260C ( m_idNpc, m_idMonster ) ;
}

void CDlgMonsterNewTalent::NewTalentSuccess()
{
	if ( !m_bCreated )
		return ;
	m_BtnNewTalent.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_objEffect.Clear () ;
	m_objEffect.Add ( "EduNewTantleSuc" ) ;
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( pItem )
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 50146 ), pItem->GetMonsterName () ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
	}
}
