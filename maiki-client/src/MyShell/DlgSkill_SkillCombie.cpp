#include "stdafx.h"
#include "myshell.h"
#include "DlgSkill_SkillCombie.h"

#include "Hero.h"
#include "Msg1118.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SKC_PAGE_FIRST	= 11 ;
const int	SKC_PAGE_SECOND	= 12 ;

CDlgSkill_SkillCombie::CDlgSkill_SkillCombie(CWnd* pParent )
	: CMyDialog(CDlgSkill_SkillCombie::IDD, pParent)
{
	m_Pnt = CPoint ( 0, 0 ) ;
	m_nPage = 1 ;
	memset ( m_btCombieFlag, 0, sizeof ( m_btCombieFlag ) ) ;
	m_pCombieSkill = NULL ;
}


void CDlgSkill_SkillCombie::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1530, m_GridCombie);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1858, m_BtnOk);
	DDX_Control(pDX, 1837, m_BtnNext);
	DDX_Control(pDX, 1836, m_BtnPrev);
	DDX_Control(pDX, 1615, m_BtnClose);
	DDX_Control(pDX, 1180, m_BtnCancel);
	DDX_Control(pDX, 1838, m_ImgSash1);
	DDX_Control(pDX, 1839, m_ImgSash2);
	DDX_Control(pDX, 1840, m_ImgSash3);
	DDX_Control(pDX, 1841, m_ImgSash4);
	DDX_Control(pDX, 1842, m_ImgSash5);
}

BEGIN_MESSAGE_MAP(CDlgSkill_SkillCombie, CMyDialog)
	ON_BN_CLICKED(1858, OnBtnOk)
	ON_BN_CLICKED(1180, OnBtnCancel)
	ON_BN_CLICKED(1615, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1836, OnBtnPrev)
	ON_BN_CLICKED(1837, OnBtnNext)
END_MESSAGE_MAP()

BOOL CDlgSkill_SkillCombie::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetBG", EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return false ;
		ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSash1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSash2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSash3.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSash4.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgSash5.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GridCombie.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

BOOL CDlgSkill_SkillCombie::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSkill_SkillCombie::GetDlgRect ( rect ) ;

	m_GridCombie.Init ( rect.left, rect.top, 5, 5, 77 ) ;
	m_GridCombie.SetShowType ( 1 ) ;
	m_GridCombie.ReSetGridSpace ( 12, 38 ) ;

	m_ImgSash1.Init ( rect.left, rect.top, "SelectSash", 2 ) ;
	m_ImgSash2.Init ( rect.left, rect.top, "SelectSash", 2 ) ;
	m_ImgSash3.Init ( rect.left, rect.top, "SelectSash", 2 ) ;
	m_ImgSash4.Init ( rect.left, rect.top, "SelectSash", 2 ) ;
	m_ImgSash5.Init ( rect.left, rect.top, "SelectSash", 2 ) ;

	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnOk.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_BtnNext.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_BtnPrev.Init ( rect.left, rect.top, "PublicBtnPageL" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicCancel" ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61035 ) ) ;

	return TRUE;
}

LRESULT CDlgSkill_SkillCombie::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 1 )
		{
			m_pCombieSkill = new CombieSkillInfo[10] ;
			memset ( m_btCombieFlag, 0, sizeof ( m_btCombieFlag ) ) ;
			CDlgSkill_SkillCombie::SetCombieGrid ( SKC_PAGE_FIRST ) ;
		}
		else
		{
			delete [] m_pCombieSkill ;
			m_pCombieSkill = NULL ;
			m_GridCombie.RemoveIcon ( 0, 0, true ) ;
			m_nPage = 1 ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSkill_SkillCombie::SetCombieGrid(int nType)
{
	int nAmount = g_objHero.m_setCombieSkill.size () ;
	if ( nType == SKC_PAGE_FIRST )
	{
		m_GridCombie.RemoveIcon ( 0, 0, true ) ;
		for ( int i = 1; i - 1 < nAmount; i++ )
		{
			if ( i - 1 >= 5 )
				break ;
			CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex ( i - 1 ) ;
			if ( pInfo != NULL )
			{
				if ( pInfo->dwIndex )
					m_GridCombie.InsertIcon ( i, 1, pInfo->dwIndex, pInfo->dwIndex, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[0] )
					m_GridCombie.InsertIcon ( i, 2, pInfo->idMagic[0], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[1] )
					m_GridCombie.InsertIcon ( i, 3, pInfo->idMagic[1], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[2] )
					m_GridCombie.InsertIcon ( i, 4, pInfo->idMagic[2], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[3] )
					m_GridCombie.InsertIcon ( i, 5, pInfo->idMagic[3], 0, ICON_TYPE_SKILL, false ) ;
			}
		}
		return ;
	}
	if ( nType == SKC_PAGE_SECOND )
	{
		m_GridCombie.RemoveIcon ( 0, 0, true ) ;
		if ( nAmount <= 5 )
			return ;
		for ( int i = 1; i - 1 < nAmount; i++ )
		{
			if ( i - 1 >= 5 )
				break ;
			CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex ( i + 4 ) ;
			if ( pInfo != NULL )
			{
				if ( pInfo->idMagic[0] )
					m_GridCombie.InsertIcon ( i, 1, pInfo->dwIndex, pInfo->dwIndex, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[0] )
					m_GridCombie.InsertIcon ( i, 2, pInfo->idMagic[0], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[1] )
					m_GridCombie.InsertIcon ( i, 3, pInfo->idMagic[1], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[2] )
					m_GridCombie.InsertIcon ( i, 4, pInfo->idMagic[2], 0, ICON_TYPE_SKILL, false ) ;
				if ( pInfo->idMagic[3] )
					m_GridCombie.InsertIcon ( i, 5, pInfo->idMagic[3], 0, ICON_TYPE_SKILL, false ) ;
			}
		}
		return ;
	}
	if ( m_nPage * 5 < nType )
		return ;
	CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex ( nType - 1 ) ;
	if ( pInfo == NULL )
		return ;
	int nLine = 0 ;
	int nCell = 1 ;
	for ( ; nCell < 26; nCell += 5, nLine++ )
	{
		if ( !m_GridCombie.GetGridAbleByIndex ( nCell ) )
			break ;
	}
	if ( nCell >= 26 )
		return ;
	if ( pInfo->idMagic[0] )
		m_GridCombie.InsertIcon ( nLine + 1, 1, pInfo->dwIndex, pInfo->dwIndex, ICON_TYPE_SKILL, false ) ;
	if ( pInfo->idMagic[0] )
		m_GridCombie.InsertIcon ( nLine + 1, 2, pInfo->idMagic[0], 0, ICON_TYPE_SKILL, false ) ;
	if ( pInfo->idMagic[1] )
		m_GridCombie.InsertIcon ( nLine + 1, 3, pInfo->idMagic[1], 0, ICON_TYPE_SKILL, false ) ;
	if ( pInfo->idMagic[2] )
		m_GridCombie.InsertIcon ( nLine + 1, 4, pInfo->idMagic[2], 0, ICON_TYPE_SKILL, false ) ;
	if ( pInfo->idMagic[3] )
		m_GridCombie.InsertIcon ( nLine + 1, 5, pInfo->idMagic[3], 0, ICON_TYPE_SKILL, false ) ;
}

void CDlgSkill_SkillCombie::OnBtnOk()
{
	CMsg1118 msg ;
	CDlgSkill_SkillCombie::SaveCombieGrid ( ) ;
	for ( int i = 0; i < 10; i++ )
	{
		BYTE btFlag = m_btCombieFlag[i] ;
		if ( btFlag == 0 )
			continue ;
		if ( btFlag == 1 )
		{
			CombieSkillInfo* pEdit = &m_pCombieSkill[i] ;
			msg.CreateSkill ( 1, pEdit->idMagic[0], pEdit->idMagic[1], pEdit->idMagic[2], pEdit->idMagic[3], 0 ) ;
			msg.Send ( ) ;
		}
		else if ( btFlag == 2 )
		{
			CombieSkillInfo* pInfo = g_objHero.GetCombieSkillByIndex ( m_pCombieSkill[i].idSkill - 1 ) ;
			if ( pInfo == NULL )
			{
				::OutputDebugString ( "CombieSkill NULL" ) ;
				return ;
			}
			pInfo->idMagic[0] = m_pCombieSkill[i].idMagic[0] ;
			pInfo->idMagic[1] = m_pCombieSkill[i].idMagic[1] ;
			pInfo->idMagic[2] = m_pCombieSkill[i].idMagic[2] ;
			pInfo->idMagic[3] = m_pCombieSkill[i].idMagic[3] ;
			CombieSkillInfo* pEdit = &m_pCombieSkill[i] ;
			msg.CreateSkill ( 2, pEdit->idMagic[0], pEdit->idMagic[1], pEdit->idMagic[2], pEdit->idMagic[3], pInfo->idSkill ) ;
			msg.Send ( ) ;
		}
	}
	this->EnableWindow ( false ) ;
}

void CDlgSkill_SkillCombie::OnBtnCancel()
{
	this->EnableWindow ( false ) ;
}

void CDlgSkill_SkillCombie::OnBtnClose()
{
	this->EnableWindow ( false ) ;
}

void CDlgSkill_SkillCombie::OnBtnHelp()
{
}

void CDlgSkill_SkillCombie::OnBtnPrev()
{
	if ( m_nPage > 1 )
	{
		CDlgSkill_SkillCombie::SaveCombieGrid ( ) ;
		m_nPage-- ;
		CDlgSkill_SkillCombie::SetCombieGrid ( SKC_PAGE_FIRST ) ;
	}
}

void CDlgSkill_SkillCombie::SaveCombieGrid()
{
	for ( int i = 0; i < 5; i++ )
	{
		int nCell = i * 5 + 1 ;
		if ( m_GridCombie.GetGridAbleByIndex ( nCell ) && m_btCombieFlag[( m_nPage - 1 ) * 5 + i] )
		{
			m_pCombieSkill[( m_nPage - 1 ) * 5 + i].idSkill = m_GridCombie.GetIconTypeID ( nCell - 1 ) ;
			m_pCombieSkill[( m_nPage - 1 ) * 5 + i].idMagic[0] = m_GridCombie.GetIconTypeID ( nCell ) ;
			m_pCombieSkill[( m_nPage - 1 ) * 5 + i].idMagic[1] = m_GridCombie.GetIconTypeID ( nCell + 1 ) ;
			m_pCombieSkill[( m_nPage - 1 ) * 5 + i].idMagic[2] = m_GridCombie.GetIconTypeID ( nCell + 2 ) ;
			m_pCombieSkill[( m_nPage - 1 ) * 5 + i].idMagic[3] = m_GridCombie.GetIconTypeID ( nCell + 3 ) ;
		}
	}
}

void CDlgSkill_SkillCombie::OnBtnNext()
{
	if ( m_nPage < 2 )
	{
		CDlgSkill_SkillCombie::SaveCombieGrid ( ) ;
		m_nPage++ ;
		CDlgSkill_SkillCombie::SetCombieGrid ( SKC_PAGE_SECOND ) ;
	}
}
