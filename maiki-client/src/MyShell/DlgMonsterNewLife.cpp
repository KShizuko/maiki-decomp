#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterNewLife.h"
#include "Hero.h"
#include "Pet.h"
#include "Gamemsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NLF_ON_ICON_DROP	= 0x13 ;
const int	NLF_DLG_ALL			= 0x3A ;

CDlgMonsterNewLife::CDlgMonsterNewLife(CWnd* pParent )
	: CMyDialog(CDlgMonsterNewLife::IDD, pParent)
{
	m_idNpc = 0 ;
}


void CDlgMonsterNewLife::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1916, m_ImgChoose3);
	DDX_Control(pDX, 1915, m_ImgChoose2);
	DDX_Control(pDX, 1914, m_ImgChoose1);
	DDX_Control(pDX, 1466, m_ImgMonster);
	DDX_Control(pDX, 1903, m_StaTMagicGrow3);
	DDX_Control(pDX, 1897, m_StaTMagicGrow2);
	DDX_Control(pDX, 1892, m_StaTMagicGrow1);
	DDX_Control(pDX, 1889, m_StaTMagicDef);
	DDX_Control(pDX, 1888, m_StaTMagicAtk);
	DDX_Control(pDX, 1906, m_StaTLifeGrow3);
	DDX_Control(pDX, 1900, m_StaTLifeGrow2);
	DDX_Control(pDX, 1894, m_StaTLifeGrow1);
	DDX_Control(pDX, 1880, m_StaTLife);
	DDX_Control(pDX, 1878, m_StaTLevel);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1882, m_StaTGrow);
	DDX_Control(pDX, 1886, m_StaTDefence);
	DDX_Control(pDX, 1902, m_StaTAtkGrow3);
	DDX_Control(pDX, 1896, m_StaTAtkGrow2);
	DDX_Control(pDX, 1890, m_StaTAtkGrow1);
	DDX_Control(pDX, 1884, m_StaTAttack);
	DDX_Control(pDX, 1542, m_StaName);
	DDX_Control(pDX, 1905, m_StaMagicGrow3);
	DDX_Control(pDX, 1899, m_StaMagicGrow2);
	DDX_Control(pDX, 1893, m_StaMagicGrow1);
	DDX_Control(pDX, 1548, m_StaMagicDef);
	DDX_Control(pDX, 1545, m_StaMagicAtk);
	DDX_Control(pDX, 1907, m_StaLifeGrow3);
	DDX_Control(pDX, 1901, m_StaLifeGrow2);
	DDX_Control(pDX, 1895, m_StaLifeGrow1);
	DDX_Control(pDX, 1881, m_StaLife);
	DDX_Control(pDX, 1879, m_StaLevel);
	DDX_Control(pDX, 1883, m_StaGrow);
	DDX_Control(pDX, 1887, m_StaDefence);
	DDX_Control(pDX, 1904, m_StaAtkGrow3);
	DDX_Control(pDX, 1898, m_StaAtkGrow2);
	DDX_Control(pDX, 1891, m_StaAtkGrow1);
	DDX_Control(pDX, 1885, m_StaAttack);
	DDX_Control(pDX, 1114, m_BtnNewLife);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1258, m_BtnCancel);
}

BEGIN_MESSAGE_MAP(CDlgMonsterNewLife, CMyDialog)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnNewLife)
	ON_BN_CLICKED(1466, OnImgMonster)
	ON_BN_CLICKED(1914, OnImgChoose1)
	ON_BN_CLICKED(1915, OnImgChoose2)
	ON_BN_CLICKED(1916, OnImgChoose3)
END_MESSAGE_MAP()

void CDlgMonsterNewLife::OnBtnCancel()
{
	CDlgMonsterNewLife::ResetNewLife () ;
}

void CDlgMonsterNewLife::OnBtnClose()
{
	CDlgMonsterNewLife::EnableWindow ( false ) ;
}

void CDlgMonsterNewLife::OnBtnHelp()
{
}

void CDlgMonsterNewLife::OnBtnNewLife()
{
	if ( !g_objHero.GetItem ( m_idMonster, true ) )
		CDlgMonsterNewLife::ResetNewLife () ;
	else
		::PostCmd ( CMD_NORMAL + 191 ) ;
}

LRESULT CDlgMonsterNewLife::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_idNpc = 0 ;
		CDlgMonsterNewLife::ResetNewLife () ;
		break ;
	default:
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterNewLife::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterNewLife::GetDlgRect(rect);

	m_StaName.Init ( rect.left, rect.top, 3 ) ;
	m_StaName.SetFontType ( 2 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 50150 ) ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnNewLife.Init ( rect.left, rect.top, "PetReLive" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;
	m_ImgMonster.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	m_ImgMonster.InsertImage ( "PetVrBg" ) ;
	CRect rcMonster ;
	m_ImgMonster.GetWindowRect ( rcMonster ) ;
	m_nOffsetX = rcMonster.left - rect.left ;
	m_nOffsetY = rcMonster.top - rect.top ;
	m_StaTLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLevel.SetWindowText ( GameDataSetQuery()->GetStr ( 50151 ) ) ;
	m_StaTGrow.Init ( rect.left, rect.top, 3 ) ;
	m_StaTGrow.SetWindowText ( GameDataSetQuery()->GetStr ( 50152 ) ) ;
	m_StaTLife.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLife.SetWindowText ( GameDataSetQuery()->GetStr ( 50153 ) ) ;
	m_StaTAttack.Init ( rect.left, rect.top, 3 ) ;
	m_StaTAttack.SetWindowText ( GameDataSetQuery()->GetStr ( 50154 ) ) ;
	m_StaTDefence.Init ( rect.left, rect.top, 3 ) ;
	m_StaTDefence.SetWindowText ( GameDataSetQuery()->GetStr ( 50155 ) ) ;
	m_StaTMagicAtk.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMagicAtk.SetWindowText ( GameDataSetQuery()->GetStr ( 50156 ) ) ;
	m_StaTMagicDef.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMagicDef.SetWindowText ( GameDataSetQuery()->GetStr ( 50157 ) ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaGrow.Init ( rect.left, rect.top ) ;
	m_StaLife.Init ( rect.left, rect.top ) ;
	m_StaAttack.Init ( rect.left, rect.top ) ;
	m_StaDefence.Init ( rect.left, rect.top ) ;
	m_StaMagicAtk.Init ( rect.left, rect.top ) ;
	m_StaMagicDef.Init ( rect.left, rect.top ) ;
	m_StaTAtkGrow1.Init ( rect.left, rect.top, 3 ) ;
	m_StaTAtkGrow1.SetWindowText ( GameDataSetQuery()->GetStr ( 50158 ) ) ;
	m_StaTAtkGrow2.Init ( rect.left, rect.top, 3 ) ;
	m_StaTAtkGrow2.SetWindowText ( GameDataSetQuery()->GetStr ( 50158 ) ) ;
	m_StaTAtkGrow3.Init ( rect.left, rect.top, 3 ) ;
	m_StaTAtkGrow3.SetWindowText ( GameDataSetQuery()->GetStr ( 50158 ) ) ;
	m_StaTMagicGrow1.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMagicGrow1.SetWindowText ( GameDataSetQuery()->GetStr ( 50159 ) ) ;
	m_StaTMagicGrow2.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMagicGrow2.SetWindowText ( GameDataSetQuery()->GetStr ( 50159 ) ) ;
	m_StaTMagicGrow3.Init ( rect.left, rect.top, 3 ) ;
	m_StaTMagicGrow3.SetWindowText ( GameDataSetQuery()->GetStr ( 50159 ) ) ;
	m_StaTLifeGrow1.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeGrow1.SetWindowText ( GameDataSetQuery()->GetStr ( 50160 ) ) ;
	m_StaTLifeGrow2.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeGrow2.SetWindowText ( GameDataSetQuery()->GetStr ( 50160 ) ) ;
	m_StaTLifeGrow3.Init ( rect.left, rect.top, 3 ) ;
	m_StaTLifeGrow3.SetWindowText ( GameDataSetQuery()->GetStr ( 50160 ) ) ;
	m_StaAtkGrow1.Init ( rect.left, rect.top ) ;
	m_StaAtkGrow2.Init ( rect.left, rect.top ) ;
	m_StaAtkGrow3.Init ( rect.left, rect.top ) ;
	m_StaMagicGrow1.Init ( rect.left, rect.top ) ;
	m_StaMagicGrow2.Init ( rect.left, rect.top ) ;
	m_StaMagicGrow3.Init ( rect.left, rect.top ) ;
	m_StaLifeGrow1.Init ( rect.left, rect.top ) ;
	m_StaLifeGrow2.Init ( rect.left, rect.top ) ;
	m_StaLifeGrow3.Init ( rect.left, rect.top ) ;
	m_ImgChoose1.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	m_ImgChoose1.InsertImage ( "SelectSash2" ) ;
	m_ImgChoose2.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	m_ImgChoose2.InsertImage ( "SelectSash2" ) ;
	m_ImgChoose3.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	m_ImgChoose3.InsertImage ( "SelectSash2" ) ;
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgMonsterNewLife::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	m_ImgMonster.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_nLook )
	{
		CMyPos posMonster = { m_nOffsetX + m_Pnt.x, m_nOffsetY + m_Pnt.y } ;
		m_3dMonster.ShowPet ( m_nLook, posMonster ) ;
		if ( m_BtnNewLife.IsWindowEnabled () )
			m_BtnNewLife.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnCancel.IsWindowEnabled () )
			m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( pItem && pItem->GetPackageType () == 1 && m_idMonster && m_nLook )
	{
		m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
		char szText[32] = "" ;
		_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
		m_StaLevel.SetWindowText ( szText ) ;
		m_StaGrow.SetWindowText ( GameDataSetQuery()->GetStr ( pItem->GetMonsterGrow () + 50200 ) ) ;
		_itoa ( pItem->GetWarGhostExp (), szText, 10 ) ;
		m_StaLife.SetWindowText ( szText ) ;
		_itoa ( pItem->GetMaxAttack (), szText, 10 ) ;
		m_StaAttack.SetWindowText ( szText ) ;
		_itoa ( pItem->GetDefense (), szText, 10 ) ;
		m_StaDefence.SetWindowText ( szText ) ;
		_itoa ( pItem->GetMaxMagicAttack (), szText, 10 ) ;
		m_StaMagicAtk.SetWindowText ( szText ) ;
		_itoa ( pItem->GetTypeMagicDefence (), szText, 10 ) ;
		m_StaMagicDef.SetWindowText ( szText ) ;
	}
	m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaGrow.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLife.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAttack.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaDefence.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMagicAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMagicDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTGrow.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLife.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAttack.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTDefence.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMagicAtk.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMagicDef.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAtkGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAtkGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTAtkGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMagicGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMagicGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTMagicGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLifeGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLifeGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaTLifeGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAtkGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAtkGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaAtkGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMagicGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMagicGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaMagicGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLifeGrow1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLifeGrow2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaLifeGrow3.Show ( m_Pnt.x, m_Pnt.y ) ;
	switch ( m_nChoose )
	{
	case 1:
		m_ImgChoose1.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case 2:
		m_ImgChoose2.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case 3:
		m_ImgChoose3.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	default:
		break ;
	}
	return true ;
}

void CDlgMonsterNewLife::ResetNewLife()
{
	m_idMonster = 0 ;
	m_nLook = 0 ;
	m_nChoose = 0 ;
	m_objEffect.Clear () ;
	m_StaName.SetWindowText ( "" ) ;
	m_StaLevel.SetWindowText ( "" ) ;
	m_StaGrow.SetWindowText ( "" ) ;
	m_StaLife.SetWindowText ( "" ) ;
	m_StaAttack.SetWindowText ( "" ) ;
	m_StaDefence.SetWindowText ( "" ) ;
	m_StaMagicAtk.SetWindowText ( "" ) ;
	m_StaMagicDef.SetWindowText ( "" ) ;
	m_StaAtkGrow1.SetWindowText ( "" ) ;
	m_StaAtkGrow2.SetWindowText ( "" ) ;
	m_StaAtkGrow3.SetWindowText ( "" ) ;
	m_StaMagicGrow1.SetWindowText ( "" ) ;
	m_StaMagicGrow2.SetWindowText ( "" ) ;
	m_StaMagicGrow3.SetWindowText ( "" ) ;
	m_StaLifeGrow1.SetWindowText ( "" ) ;
	m_StaLifeGrow2.SetWindowText ( "" ) ;
	m_StaLifeGrow3.SetWindowText ( "" ) ;
	m_BtnNewLife.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_ImgMonster.EnableWindow ( true ) ;
	m_ImgChoose1.EnableWindow ( true ) ;
	m_ImgChoose2.EnableWindow ( true ) ;
	m_ImgChoose3.EnableWindow ( true ) ;
}

void CDlgMonsterNewLife::InsertMonster(OBJID idItem)
{
	if ( m_idMonster == 0 )
	{
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem && pItem->GetPackageType () == 1 )
			m_idMonster = idItem ;
	}
}

void CDlgMonsterNewLife::OnImgMonster()
{
	if ( g_bPickUp && m_idMonster && !m_nLook )
	{
		CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
		if ( pItem && pItem->GetPackageType () == 1 )
		{
			CPet* pPet = g_objHero.GetPetByItemID ( m_idMonster ) ;
			if ( !pPet )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50162 ) ) ;
				return ;
			}
			if ( pPet->TestStatus ( USERSTATUS_GHOST ) )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50164 ) ) ;
				return ;
			}
			if ( pItem->GetAmountLimit () < 80 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 50161 ) ) ;
				return ;
			}
			m_ImgMonster.EnableWindow ( false ) ;
			m_nLook = pItem->GetTypeID () % 10000 ;
			m_BtnNewLife.EnableWindow ( true ) ;
			m_BtnCancel.EnableWindow ( true ) ;
			g_objHero.SendPetAction260D ( m_idNpc, pItem->GetID () ) ;
		}
		CDlgMonsterNewLife::GetParent ()->PostMessage ( WM_MY_MESSAGE, NLF_ON_ICON_DROP, NLF_DLG_ALL ) ;
		CDlgMonsterNewLife::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
	}
}

void CDlgMonsterNewLife::NewLifeSuccess()
{
	if ( !m_bCreated )
		return ;
	m_objEffect.Clear () ;
	m_objEffect.Add ( "EduNewLifeSuc" ) ;
	CItem* pItem = g_objHero.GetItem ( m_idMonster, true ) ;
	if ( pItem )
	{
		char szMsg[256] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 50163 ), pItem->GetMonsterName () ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
	}
	m_ImgMonster.EnableWindow ( false ) ;
	m_BtnNewLife.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( false ) ;
	m_ImgChoose1.EnableWindow ( false ) ;
	m_ImgChoose2.EnableWindow ( false ) ;
	m_ImgChoose3.EnableWindow ( false ) ;
}

void CDlgMonsterNewLife::SetNewLifeData()
{
	DWORD dwAtk[3], dwMagic[3], dwLife[3] ;
	for ( int i = 0; i < 3; i++ )
		g_objHero.GetData4CD8 ( i, &dwAtk[i], &dwMagic[i], &dwLife[i] ) ;
	char szText[32] = "" ;
	_itoa ( dwAtk[0], szText, 10 ) ;
	m_StaAtkGrow1.SetWindowText ( szText ) ;
	_itoa ( dwAtk[1], szText, 10 ) ;
	m_StaAtkGrow2.SetWindowText ( szText ) ;
	_itoa ( dwAtk[2], szText, 10 ) ;
	m_StaAtkGrow3.SetWindowText ( szText ) ;
	_itoa ( dwMagic[0], szText, 10 ) ;
	m_StaMagicGrow1.SetWindowText ( szText ) ;
	_itoa ( dwMagic[1], szText, 10 ) ;
	m_StaMagicGrow2.SetWindowText ( szText ) ;
	_itoa ( dwMagic[2], szText, 10 ) ;
	m_StaMagicGrow3.SetWindowText ( szText ) ;
	_itoa ( dwLife[0], szText, 10 ) ;
	m_StaLifeGrow1.SetWindowText ( szText ) ;
	_itoa ( dwLife[1], szText, 10 ) ;
	m_StaLifeGrow2.SetWindowText ( szText ) ;
	_itoa ( dwLife[2], szText, 10 ) ;
	m_StaLifeGrow3.SetWindowText ( szText ) ;
}

void CDlgMonsterNewLife::OnImgChoose1()
{
	if ( m_nChoose )
		m_nChoose = ( m_nChoose != 1 ) ? 1 : 0 ;
	else
		m_nChoose = 1 ;
}

void CDlgMonsterNewLife::OnImgChoose2()
{
	if ( m_nChoose )
		m_nChoose = ( m_nChoose != 2 ) ? 2 : 0 ;
	else
		m_nChoose = 2 ;
}

void CDlgMonsterNewLife::OnImgChoose3()
{
	if ( m_nChoose )
		m_nChoose = ( m_nChoose != 3 ) ? 3 : 0 ;
	else
		m_nChoose = 3 ;
}

void CDlgMonsterNewLife::SendNewLife()
{
	if ( m_nChoose )
		g_objHero.SendPetAction260E ( m_idNpc, m_idMonster, 1, m_nChoose - 1 ) ;
	else
		g_objHero.SendPetAction260E ( m_idNpc, m_idMonster, 0, 0 ) ;
}
