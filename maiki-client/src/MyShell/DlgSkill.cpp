#include "stdafx.h"
#include "MyShell.h"
#include "DlgSkill.h"

#include "Hero.h"
#include "GameMsg.h"
#include "Magic.h"
#include "LifeSkill.h"
#include "3DRoleData.h"
#include "FeatureHub.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	AMOUNT_PET_PAGE = 6 ;
const int	SKL_PAGE_AMOUNT	= 4 ;
const int	SKL_MSG_BF		= 0xBF ;
const int	SKL_MSG_C2		= 0xC2 ;
const int	SKL_PICK_SKILL	= 0x4C7 ;
const int	SKL_PROFESSION_NOCOMBIE	= 20 ;
const int	SKL_MSG_ADDEXP	= 0x2BE ;
const int	SKL_ROW_READY	= 1 ;
const int	SKL_ROW_LOCKED	= 2 ;
const int	SKL_ROW_CURRENT	= 3 ;
const int	SKL_SORT_47		= 0x47 ;
const int	SKL_SORT_1C		= 0x1C ;
const int	SKL_SORT_46		= 0x46 ;

static void SklPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgSkill::CDlgSkill(CWnd* pParent )
	: CMyDialog(CDlgSkill::IDD, pParent)
{
	m_nCurIndex = 0 ;
	m_nTMagicIndex = 0;
	m_nSkillListMode = 0;
	m_nData54AC = 0 ;
	m_idPickSkill = -1 ;
	m_nSelIndex = -1 ;
	m_bQueryCombie = 0 ;
	m_nCurTab = 0 ;
	m_pImgKey[0] = &m_SkillKey6Img ;
	m_pImgKey[1] = &m_SkillKey4Img ;
	m_pImgKey[2] = &m_SkillKey5Img ;
	m_pImgKey[3] = &m_SkillKey3Img ;
	m_pImgKey[4] = &m_SkillKey1Img ;
	m_pImgKey[5] = &m_SkillKey2Img ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaName[5] = &m_StaName6 ;
	m_pStaExp[0] = &m_StaExp1 ;
	m_pStaExp[1] = &m_StaExp2 ;
	m_pStaExp[2] = &m_StaExp3 ;
	m_pStaExp[3] = &m_StaExp4 ;
	m_pStaExp[4] = &m_StaExp5 ;
	m_pStaExp[5] = &m_StaExp6 ;
	m_pStaDesc[0] = &m_StaDesc1 ;
	m_pStaDesc[1] = &m_StaDesc2 ;
	m_pStaDesc[2] = &m_StaDesc3 ;
	m_pStaDesc[3] = &m_StaDesc4 ;
	m_pStaDesc[4] = &m_StaDesc5 ;
	m_pStaDesc[5] = &m_StaDesc6 ;
	m_pImg[0] = &m_Img1 ;
	m_pImg[1] = &m_Img2 ;
	m_pImg[2] = &m_Img3 ;
	m_pImg[3] = &m_Img4 ;
	m_pImg[4] = &m_Img5 ;
	m_pImg[5] = &m_Img6 ;
	m_pBtnAddExp[0] = &m_BtnAddExp1 ;
	m_pBtnAddExp[1] = &m_BtnAddExp2 ;
	m_pBtnAddExp[2] = &m_BtnAddExp3 ;
	m_pBtnAddExp[3] = &m_BtnAddExp4 ;
	m_pBtnAddExp[4] = &m_BtnAddExp5 ;
	m_pBtnAddExp[5] = &m_BtnAddExp6 ;
	m_pImgState[0] = &m_ImgState1 ;
	m_pImgState[1] = &m_ImgState2 ;
	m_pImgState[2] = &m_ImgState3 ;
	m_pImgState[3] = &m_ImgState4 ;
	m_pImgState[4] = &m_ImgState5 ;
	m_pImgState[5] = &m_ImgState6 ;
	m_pImgMark[0] = &m_ImgMark1 ;
	m_pImgMark[1] = &m_ImgMark2 ;
	m_pImgMark[2] = &m_ImgMark3 ;
	m_pImgMark[3] = &m_ImgMark4 ;
	m_pImgMark[4] = &m_ImgMark5 ;
	m_pImgMark[5] = &m_ImgMark6 ;
	m_nData6980 = 0 ;
	memset ( m_nData6984, 0, sizeof ( m_nData6984 ) ) ;
}


void CDlgSkill::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1633, m_ImgMark6);
	DDX_Control(pDX, 1632, m_ImgMark5);
	DDX_Control(pDX, 1631, m_ImgMark4);
	DDX_Control(pDX, 1630, m_ImgMark3);
	DDX_Control(pDX, 1629, m_ImgMark2);
	DDX_Control(pDX, 1628, m_ImgMark1);
	DDX_Control(pDX, 1062, m_BtnAddExp6);
	DDX_Control(pDX, 1061, m_BtnAddExp5);
	DDX_Control(pDX, 1057, m_BtnAddExp4);
	DDX_Control(pDX, 1056, m_BtnAddExp3);
	DDX_Control(pDX, 1055, m_BtnAddExp2);
	DDX_Control(pDX, 1054, m_BtnAddExp1);
	DDX_Control(pDX, 1627, m_ImgState6);
	DDX_Control(pDX, 1626, m_ImgState5);
	DDX_Control(pDX, 1625, m_ImgState4);
	DDX_Control(pDX, 1624, m_ImgState3);
	DDX_Control(pDX, 1623, m_ImgState2);
	DDX_Control(pDX, 1622, m_ImgState1);
	DDX_Control(pDX, 1621, m_StaPage);
	DDX_Control(pDX, 1060, m_SliPage);
	DDX_Control(pDX, 1618, m_ChkEspecial);
	DDX_Control(pDX, 1616, m_ChkGeneral);
	DDX_Control(pDX, 1617, m_ChkCombination);
	DDX_Control(pDX, 1619, m_ChkLife);
	DDX_Control(pDX, 1613, m_SkillKey1Img);
	DDX_Control(pDX, 1614, m_SkillKey2Img);
	DDX_Control(pDX, 1612, m_SkillKey3Img);
	DDX_Control(pDX, 1610, m_SkillKey4Img);
	DDX_Control(pDX, 1611, m_SkillKey5Img);
	DDX_Control(pDX, 1609, m_SkillKey6Img);
	DDX_Control(pDX, 1615, m_BtnCombie);
	DDX_Control(pDX, IDC_STA_NAME6, m_StaName6);
	DDX_Control(pDX, IDC_STA_NAME5, m_StaName5);
	DDX_Control(pDX, IDC_STA_NAME4, m_StaName4);
	DDX_Control(pDX, IDC_STA_NAME3, m_StaName3);
	DDX_Control(pDX, IDC_STA_NAME2, m_StaName2);
	DDX_Control(pDX, IDC_STA_NAME1, m_StaName1);
	DDX_Control(pDX, IDC_STA_EXP6, m_StaExp6);
	DDX_Control(pDX, IDC_STA_EXP5, m_StaExp5);
	DDX_Control(pDX, IDC_STA_EXP4, m_StaExp4);
	DDX_Control(pDX, IDC_STA_EXP3, m_StaExp3);
	DDX_Control(pDX, IDC_STA_EXP2, m_StaExp2);
	DDX_Control(pDX, IDC_STA_EXP1, m_StaExp1);
	DDX_Control(pDX, IDC_STA_DESC6, m_StaDesc6);
	DDX_Control(pDX, IDC_STA_DESC5, m_StaDesc5);
	DDX_Control(pDX, IDC_STA_DESC4, m_StaDesc4);
	DDX_Control(pDX, IDC_STA_DESC3, m_StaDesc3);
	DDX_Control(pDX, IDC_STA_DESC2, m_StaDesc2);
	DDX_Control(pDX, IDC_STA_DESC1, m_StaDesc1);
	DDX_Control(pDX, IDC_SKILL_IMG_6, m_Img6);
	DDX_Control(pDX, IDC_SKILL_IMG_1, m_Img1);
	DDX_Control(pDX, IDC_SKILL_IMG_2, m_Img2);
	DDX_Control(pDX, IDC_SKILL_IMG_3, m_Img3);
	DDX_Control(pDX, IDC_SKILL_IMG_4, m_Img4);
	DDX_Control(pDX, IDC_SKILL_IMG_5, m_Img5);
	DDX_Control(pDX, IDC_SKILL_BTN_UP, m_BtnUp);
	DDX_Control(pDX, IDC_SKILL_BTN_DOWN, m_BtnDown);
}

BEGIN_MESSAGE_MAP(CDlgSkill, CMyDialog)
	ON_BN_CLICKED(IDC_SKILL_BTN_DOWN, OnSkillBtnDown)
	ON_BN_CLICKED(IDC_SKILL_IMG_1, OnSkillImg1)
	ON_BN_CLICKED(IDC_SKILL_IMG_2, OnSkillImg2)
	ON_BN_CLICKED(IDC_SKILL_IMG_3, OnSkillImg3)
	ON_BN_CLICKED(IDC_SKILL_IMG_4, OnSkillImg4)
	ON_BN_CLICKED(IDC_SKILL_IMG_5, OnSkillImg5)
	ON_BN_CLICKED(IDC_SKILL_IMG_6, OnSkillImg6)
	ON_BN_CLICKED(IDC_SKILL_BTN_UP, OnSkillBtnUp)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BUTTON1, OnButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnButton2)
	ON_BN_CLICKED(IDC_BUTTON3, OnButton3)
	ON_BN_CLICKED(IDC_BUTTON4, OnButton4)
	ON_BN_CLICKED(IDC_BUTTON5, OnButton5)
	ON_BN_CLICKED(IDC_BUTTON6, OnButton6)
	ON_BN_CLICKED(1615, OnBtnCombie)
	ON_BN_CLICKED(1054, OnBtnAddExp1)
	ON_BN_CLICKED(1055, OnBtnAddExp2)
	ON_BN_CLICKED(1056, OnBtnAddExp3)
	ON_BN_CLICKED(1057, OnBtnAddExp4)
	ON_BN_CLICKED(1061, OnBtnAddExp5)
	ON_BN_CLICKED(1062, OnBtnAddExp6)
	ON_BN_CLICKED(1622, OnImgState1)
	ON_BN_CLICKED(1623, OnImgState2)
	ON_BN_CLICKED(1624, OnImgState3)
	ON_BN_CLICKED(1625, OnImgState4)
	ON_BN_CLICKED(1626, OnImgState5)
	ON_BN_CLICKED(1627, OnImgState6)
	ON_BN_CLICKED(1616, OnChkGeneral)
	ON_BN_CLICKED(1617, OnChkCombination)
	ON_BN_CLICKED(1618, OnChkEspecial)
	ON_BN_CLICKED(1619, OnChkLife)
END_MESSAGE_MAP()

BOOL CDlgSkill::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgSkill::GetDlgRect( rect ) ;

	for ( int i = 0; i < AMOUNT_PET_PAGE; i++ )
	{
		m_pImg[i]->Init( rect.left, rect.top, NULL, 5, 29 ) ;
		m_pImgKey[i]->Init( rect.left, rect.top, "RISkillNameSash", 2 ) ;
		m_pStaName[i]->Init( rect.left, rect.top ) ;
		m_pStaExp[i]->Init( rect.left, rect.top ) ;
		m_pStaDesc[i]->Init( rect.left, rect.top ) ;
		m_pBtnAddExp[i]->Init( rect.left, rect.top, "addexp" ) ;
		m_pImgState[i]->Init( rect.left, rect.top, "", 2 ) ;
		m_pImgMark[i]->Init( rect.left, rect.top, "", 2 ) ;
	}

	m_SliPage.Init ( rect.left, rect.top, "PublicBtnDrag", 1, "ListPageSash" ) ;
	m_SliPage.SetOffset ( 3, 12 ) ;
	m_SliPage.SetSliderWidth ( 143 ) ;
	m_SliPage.SetMaxValue ( 100 ) ;
	m_ChkGeneral.Init ( rect.left, rect.top, "RIGeneral", 2 ) ;
	m_ChkGeneral.SetCheckValue ( 1 ) ;
	m_ChkGeneral.SetEffectType ( 2 ) ;
	m_ChkCombination.Init ( rect.left, rect.top, "RISkillCombination", 2 ) ;
	m_ChkCombination.SetEffectType ( 2 ) ;
	m_ChkEspecial.Init ( rect.left, rect.top, "RISkillEspecial", 2 ) ;
	m_ChkEspecial.SetEffectType ( 2 ) ;
	m_ChkLife.Init ( rect.left, rect.top, "lifeskill", 2 ) ;
	m_ChkLife.SetEffectType ( 2 ) ;
	m_StaPage.Init ( rect.left, rect.top ) ;
	m_StaPage.SetStaticPosType ( 1 ) ;

	m_BtnUp.Init( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnDown.Init( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_BtnCombie.Init( rect.left, rect.top, "RISkillCBA" ) ;
	m_DlgSkillCombie.Register ( CDlgSkill_SkillCombie::IDD, this->GetParent()->GetParent(), 2, 0 );
	CRect MRect;
	m_DlgSkillCombie.GetDlgRect(MRect);
	m_DlgSkillCombie.SetDlgPos ( 10, 98, MRect.Width(), MRect.Height());
	m_DlgSkillCombie.ShowWindow( SW_SHOW ) ;
	m_DlgSkillCombie.EnableWindow( false ) ;

	return TRUE;
}

void CDlgSkill::Show(int x,int y)
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		int nPosX = m_Pnt.x + x ;
		int nPosY = m_Pnt.y + y ;
		m_SliPage.Show ( nPosX, nPosY ) ;
		m_ChkGeneral.Show ( nPosX, nPosY ) ;
		m_ChkCombination.Show ( nPosX, nPosY ) ;
		m_ChkEspecial.Show ( nPosX, nPosY ) ;
		m_ChkLife.Show ( nPosX, nPosY ) ;
		for ( int i = 0; i < AMOUNT_PET_PAGE; i++ )
		{
			m_pImg[i]->Show ( nPosX, nPosY ) ;
			m_pImgKey[i]->Show ( nPosX, nPosY ) ;
			m_pStaName[i]->Show ( nPosX, nPosY ) ;
			m_pStaExp[i]->Show ( nPosX, nPosY ) ;
			m_pStaDesc[i]->Show ( nPosX, nPosY ) ;
			m_pStaName[i]->Show ( nPosX, nPosY ) ;
			if ( m_nData6980 && m_nCurTab == 0 && m_nData6984[i] )
			{
				if ( m_nData6984[i] == SKL_ROW_LOCKED )
					m_pImgState[i]->SetCurFrame ( 1 ) ;
				else if ( m_nData6984[i] == SKL_ROW_READY )
					m_pImgState[i]->SetCurFrame ( 2 ) ;
				else if ( m_nData6984[i] == SKL_ROW_CURRENT )
					m_pImgState[i]->SetCurFrame ( 0 ) ;
				m_pImgState[i]->Show ( nPosX, nPosY ) ;
				if ( m_pImgMark[i]->IsWindowEnabled () )
					m_pImgMark[i]->Show ( nPosX, nPosY ) ;
			}
		}
		m_StaPage.Show ( nPosX, nPosY ) ;

		if (m_BtnUp.IsWindowEnabled())
			m_BtnUp.Show( nPosX, nPosY ) ;
		if (m_BtnDown.IsWindowEnabled())
			m_BtnDown.Show( nPosX, nPosY ) ;
		if (m_BtnCombie.IsWindowEnabled())
			m_BtnCombie.Show( nPosX, nPosY ) ;
		for ( int j = 0; j < AMOUNT_PET_PAGE; j++ )
		{
			if ( m_pBtnAddExp[j]->IsWindowEnabled () )
				m_pBtnAddExp[j]->Show ( nPosX, nPosY ) ;
		}

		char szPage[16] ;
		sprintf ( szPage, "%d/%d", m_nCurIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
		m_StaPage.SetWindowText ( szPage ) ;
	}
}

LRESULT CDlgSkill::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			CDlgSkill::GetParent()->PostMessage( WM_MY_MESSAGE, SKL_MSG_BF, SKL_MSG_C2 ) ;
		}
		else
		{
			SklPlayLayoutSound ( this, CDlgSkill::IDD, "SoundOpen" ) ;
			m_nSkillListMode = 0 ;
			CDlgSkill::SetMagicSkill();
			if ( g_objHero.GetProfession () == SKL_PROFESSION_NOCOMBIE )
				m_BtnCombie.EnableWindow ( false ) ;
			else
				m_BtnCombie.EnableWindow ( true ) ;
			m_nCurTab = 0 ;
			m_ChkEspecial.SetCheckValue ( 0 ) ;
			m_ChkCombination.SetCheckValue ( 0 ) ;
			m_ChkLife.SetCheckValue ( 0 ) ;
			m_ChkGeneral.SetCheckValue ( 1 ) ;
			char szPage[16] ;
			sprintf ( szPage, "%d/%d", m_nCurIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
			m_StaPage.SetWindowText ( szPage ) ;
		}
	}
	else if ( message == WM_MY_MESSAGE && wParam == SKL_PICK_SKILL )
	{
		m_idPickSkill = lParam ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSkill::SetLifeSkill()
{
	if ( !m_bCreated )
		return ;
	DWORD dwFalseColor = 0xc0c0c0;
	DWORD dwBaseColor = 0xffffff;
	CDlgSkill::ClearMagicSkill() ;
	m_nSkillListMode = 2;
	int nAmount = ( g_objHero.GetLifeSkillAmount() > m_nCurIndex + AMOUNT_PET_PAGE ) ? m_nCurIndex + AMOUNT_PET_PAGE : g_objHero.GetMagicAmount();

	for ( int i = m_nCurIndex; i < nAmount; i++ )
	{
		CLifeSkill* pSkill = g_objHero.GetLifeSkillByIndex(i) ;
		if ( pSkill != NULL )
		{
			char SkillType[64] ;
			sprintf ( SkillType, "%d", pSkill->GetIDType() ) ;

			char strExp[256] ;
			sprintf( strExp, GameDataSetQuery()->GetStr(10137), pSkill->GetLevel()+1, pSkill->GetExp(), pSkill->m_infoLifeSkill.dwData44 ) ;
			int nRow = i - m_nCurIndex ;
			DWORD dwImageID = 0 ;
			m_pStaName[nRow]->SetFontColor(dwBaseColor) ;
			m_pStaDesc[nRow]->SetFontColor(dwBaseColor) ;
			m_pStaName[nRow]->SetWindowText( pSkill->GetName() ) ;
			m_pStaDesc[nRow]->SetWindowText( strExp ) ;
			if (pSkill->TestTarget(MAGIC_PASSIVE))
			{
				m_pStaName[nRow]->SetFontColor(dwFalseColor) ;
				m_pStaDesc[nRow]->SetFontColor(dwFalseColor) ;
				dwImageID = 100 ;
			}
			m_pImg[nRow]->ChangeImageType ( 22 ) ;
			m_pImg[nRow]->InsertImage( SkillType, dwImageID, pSkill->GetIDType(), false ) ;
		}
	}
}

void CDlgSkill::SetMagicSkill()
{
	if ( !m_bCreated )
		return ;
	DWORD dwFalseColor = 0xc0c0c0;
	DWORD dwBaseColor = 0xffffff;
	CDlgSkill::ClearMagicSkill() ;
	m_nSkillListMode = 0;
	int nAmount = ( g_objHero.GetMagicAmount() > m_nCurIndex + AMOUNT_PET_PAGE ) ? m_nCurIndex + AMOUNT_PET_PAGE : g_objHero.GetMagicAmount();

	for ( int i = m_nCurIndex; i < nAmount; i++ )
	{
		CMagic* pMagic = g_objHero.GetMagicByIndex(i) ;
		if ( pMagic != NULL && pMagic->m_infoMagicType.dwActionSort != MAGICSORT_TEAM_MAGIC)
		{
			char SkillType[64] ;
			sprintf ( SkillType, "MagicSkillType%d", pMagic->GetIDType() ) ;

			char strExp[256] ;
			sprintf( strExp, GameDataSetQuery()->GetStr(10137), pMagic->GetLevel()+1, pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;
			int nRow = i - m_nCurIndex ;
			DWORD dwImageID = 0 ;
			m_pStaName[nRow]->SetFontColor(dwBaseColor) ;
			m_pStaDesc[nRow]->SetFontColor(dwBaseColor) ;
			m_pStaName[nRow]->SetWindowText( pMagic->GetName() ) ;
			m_pStaDesc[nRow]->SetWindowText( strExp ) ;
			if (pMagic->TestTarget(MAGIC_PASSIVE))
			{
				m_pStaName[nRow]->SetFontColor(dwFalseColor) ;
				m_pStaDesc[nRow]->SetFontColor(dwFalseColor) ;
				dwImageID = 100 ;
			}
			else if(pMagic->m_infoMagicType.dwXp == TYPE_XPSKILL)
				dwImageID = 200 ;
			if ( m_nData6980 )
			{
				if ( pMagic->GetNextLevelExp() == 0 )
					m_nData6984[nRow] = SKL_ROW_LOCKED ;
				else if ( pMagic->m_infoMagicType.dwNeedLevel > g_objHero.GetLev() )
					m_nData6984[nRow] = SKL_ROW_LOCKED ;
				else
				{
					IFeatureHub* pHub = FeatureHubQuery () ;
					OBJID idType = pMagic->GetIDType () ;
					if ( idType == pHub->GetData394 () )
						m_nData6984[nRow] = SKL_ROW_CURRENT ;
					else
						m_nData6984[nRow] = SKL_ROW_READY ;
				}
			}
			m_pImg[nRow]->DelImageEffect ( "", 1 ) ;
			m_pImg[nRow]->ChangeImageType ( 5 ) ;
			m_pImg[nRow]->InsertImage( SkillType, dwImageID, pMagic->GetIDType(), false ) ;
			if ( pMagic->m_infoMagicType.dwNeedLevel != 0 && pMagic->m_infoMagicType.dwNeedLevel <= g_objHero.GetLev() )
				m_pBtnAddExp[nRow]->EnableWindow ( TRUE ) ;
			DWORD dwSort = pMagic->m_infoMagicType.dwActionSort ;
			if ( ( dwSort == SKL_SORT_47 || dwSort == SKL_SORT_1C || dwSort == SKL_SORT_46 ) && pMagic->IsCountDown () )
			{
				m_pImg[nRow]->AddCoolEffect ( "cooldown", false, true ) ;
				DWORD dwTime = pMagic->GetCountDown () ;
				DWORD dwStart = pMagic->GetCountDownBegin () ;
				m_pImg[nRow]->SetCoolDown ( true, dwStart, dwTime ) ;
			}
		}
	}
	for ( int k = 0; k < AMOUNT_PET_PAGE; k++ )
	{
		switch ( m_nData6984[k] )
		{
		case SKL_ROW_READY:
			m_pImgState[k]->EnableWindow ( TRUE ) ;
			break ;
		case SKL_ROW_CURRENT:
			m_pImgState[k]->EnableWindow ( TRUE ) ;
			m_pImgMark[k]->EnableWindow ( TRUE ) ;
			break ;
		default:
			m_pImgState[k]->EnableWindow ( FALSE ) ;
			break ;
		}
	}
}

void CDlgSkill::OnSkillBtnDown()
{
	if (m_nSkillListMode == 0 && g_objHero.GetMagicAmount() > m_nCurIndex + AMOUNT_PET_PAGE )
	{
		m_nCurIndex += AMOUNT_PET_PAGE ;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", m_nCurIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		CDlgSkill::SetMagicSkill() ;
		int nValue = m_SliPage.GetSliderValue () + 20 ;
		if ( nValue > 100 )
			nValue = 100 ;
		m_SliPage.SetSliderValue ( nValue, TRUE ) ;
	}
	else if(m_nSkillListMode == 1 && g_objHero.GetTeamMagicAmount() > m_nTMagicIndex + AMOUNT_PET_PAGE)
	{
		m_nTMagicIndex +=AMOUNT_PET_PAGE;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", m_nTMagicIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		CDlgSkill::SetTeamMagicSkill();
	}
}

void CDlgSkill::ClearMagicSkill()
{
	if ( !m_bCreated )
		return ;
	m_Img1.RemoveImage() ;
	m_Img2.RemoveImage() ;
	m_Img3.RemoveImage() ;
	m_Img4.RemoveImage() ;
	m_Img5.RemoveImage() ;
	m_Img6.RemoveImage() ;

	m_StaName6.SetWindowText( NULL ) ;
	m_StaName5.SetWindowText( NULL ) ;
	m_StaName4.SetWindowText( NULL ) ;
	m_StaName3.SetWindowText( NULL ) ;
	m_StaName2.SetWindowText( NULL ) ;
	m_StaName1.SetWindowText( NULL ) ;
	m_StaExp6.SetWindowText( NULL ) ;
	m_StaExp5.SetWindowText( NULL ) ;
	m_StaExp4.SetWindowText( NULL ) ;
	m_StaExp3.SetWindowText( NULL ) ;
	m_StaExp2.SetWindowText( NULL ) ;
	m_StaExp1.SetWindowText( NULL ) ;
	m_StaDesc6.SetWindowText( NULL ) ;
	m_StaDesc5.SetWindowText( NULL ) ;
	m_StaDesc4.SetWindowText( NULL ) ;
	m_StaDesc3.SetWindowText( NULL ) ;
	m_StaDesc2.SetWindowText( NULL ) ;
	m_StaDesc1.SetWindowText( NULL ) ;
	for ( int k = 0; k < AMOUNT_PET_PAGE; k++ )
	{
		m_pBtnAddExp[k]->EnableWindow ( FALSE ) ;
		m_pImgState[k]->EnableWindow ( FALSE ) ;
		m_pImgMark[k]->EnableWindow ( FALSE ) ;
		if ( m_nData6984[k] != SKL_ROW_CURRENT )
			m_nData6984[k] = 0 ;
	}
}

void CDlgSkill::SetMagicHotKeys(int nIndex)
{
}

void CDlgSkill::SetTeamMagicHotKeys(int nIndex)
{
}

void CDlgSkill::OnSkillImg1()
{
	if ( m_Img1.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode && m_Img1.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex);
	else if(1 == m_nSkillListMode && m_Img1.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex);
}

void CDlgSkill::OnSkillImg2()
{
	if ( m_Img2.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex + 1 ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode && m_Img2.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex+1);
	else if(1 == m_nSkillListMode && m_Img2.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex+1);
}

void CDlgSkill::OnSkillImg3()
{
	if ( m_Img3.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex + 2 ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode && m_Img3.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex+2);
	else if(1 == m_nSkillListMode && m_Img3.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex+2);
}

void CDlgSkill::OnSkillImg4()
{
	if ( m_Img4.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex + 3 ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode && m_Img4.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex+3);
	else if(1 == m_nSkillListMode &&  m_Img4.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex+3);
}

void CDlgSkill::OnSkillImg5()
{
	if ( m_Img5.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex + 4 ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode &&  m_Img5.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex + 4);
	else if(1 == m_nSkillListMode &&  m_Img5.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex+4);
}

void CDlgSkill::OnSkillImg6()
{
	if ( m_Img6.GetImageLoadState() )
		m_nSelIndex = m_nCurIndex + 5 ;
	else
		m_nSelIndex = -1 ;
	if (0 == m_nSkillListMode && m_Img6.GetImageLoadState())
		CDlgSkill::SetMagicHotKeys(m_nCurIndex + 5);
	else if(1 == m_nSkillListMode && m_Img6.GetImageLoadState())
		CDlgSkill::SetTeamMagicHotKeys(m_nTMagicIndex+5);
}

void CDlgSkill::OnSkillBtnUp()
{
	if (m_nSkillListMode == 0 && m_nCurIndex - AMOUNT_PET_PAGE >= 0 )
	{
		m_nCurIndex -= AMOUNT_PET_PAGE ;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", m_nCurIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		CDlgSkill::SetMagicSkill() ;
	}
	else if (m_nSkillListMode == 1 && m_nTMagicIndex - AMOUNT_PET_PAGE >= 0)
	{
		m_nTMagicIndex -=AMOUNT_PET_PAGE;
		char szPage[16] ;
		sprintf ( szPage, "%d/%d", m_nTMagicIndex / AMOUNT_PET_PAGE + 1, SKL_PAGE_AMOUNT ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		CDlgSkill::SetTeamMagicSkill();
	}
}

void CDlgSkill::SetTeamMagicSkill()
{
	CDlgSkill::ClearMagicSkill();

	DWORD dwBaseColor = 0xffffff;
	m_StaName1.SetFontColor(dwBaseColor) ;
	m_StaName2.SetFontColor(dwBaseColor) ;
	m_StaName3.SetFontColor(dwBaseColor) ;
	m_StaName4.SetFontColor(dwBaseColor) ;
	m_StaName5.SetFontColor(dwBaseColor) ;
	m_StaName6.SetFontColor(dwBaseColor) ;
	m_StaDesc1.SetFontColor(dwBaseColor) ;
	m_StaDesc2.SetFontColor(dwBaseColor) ;
	m_StaDesc3.SetFontColor(dwBaseColor) ;
	m_StaDesc4.SetFontColor(dwBaseColor) ;
	m_StaDesc5.SetFontColor(dwBaseColor) ;
	m_StaDesc6.SetFontColor(dwBaseColor) ;

	m_nSkillListMode = 1;
	int nAmount = ( g_objHero.GetTeamMagicAmount() > m_nTMagicIndex + AMOUNT_PET_PAGE ) ? m_nTMagicIndex + AMOUNT_PET_PAGE : g_objHero.GetTeamMagicAmount();

	for(int i = m_nTMagicIndex;i<nAmount;i++)
	{
		CMagic* pMagic = g_objHero.GetTeamMagicByIndex(i);
		if(pMagic!= NULL && pMagic->m_infoMagicType.dwActionSort == MAGICSORT_TEAM_MAGIC)
		{
			char SkillType[64] ;
			sprintf ( SkillType, "MagicSkillType%d", pMagic->GetIDType () ) ;

			char strExp[256] ;
			sprintf( strExp, GameDataSetQuery()->GetStr(10137), pMagic->GetLevel()+1, pMagic->GetExp(), pMagic->GetNextLevelExp() ) ;
			switch ( i - m_nTMagicIndex )
			{
			case 0:
				m_Img1.ChangeImageType( 5 ) ;
				m_Img1.InsertImage( SkillType, 0, pMagic->GetIDType()) ;
				m_StaName1.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc1.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			case 1:
				m_Img2.ChangeImageType( 5 ) ;
				m_Img2.InsertImage( SkillType, 0, pMagic->GetIDType() ) ;
				m_StaName2.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc2.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			case 2:
				m_Img3.ChangeImageType( 5 ) ;
				m_Img3.InsertImage( SkillType, 0, pMagic->GetIDType()) ;
				m_StaName3.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc3.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			case 3:
				m_Img4.ChangeImageType( 5 ) ;
				m_Img4.InsertImage( SkillType, 0, pMagic->GetIDType()) ;
				m_StaName4.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc4.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			case 4:
				m_Img5.ChangeImageType( 5 ) ;
				m_Img5.InsertImage( SkillType, 0, pMagic->GetIDType()) ;
				m_StaName5.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc5.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			case 5:
				m_Img6.ChangeImageType( 5 ) ;
				m_Img6.InsertImage( SkillType, 0, pMagic->GetIDType()) ;
				m_StaName6.SetWindowText( pMagic->GetName() ) ;
				m_StaDesc6.SetWindowText( strExp ) ;
				g_objHero.IsTeamLeader() ;
				break ;
			}
		}
	}
}

void CDlgSkill::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgSkill::GetParent()->PostMessage(WM_MOUSEMOVE,nFlags,lParam);

	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgSkill::OnButton1()
{
	CDlgSkill::OnSkillImg1();
}

void CDlgSkill::OnButton2()
{
	CDlgSkill::OnSkillImg2();
}

void CDlgSkill::OnButton3()
{
	CDlgSkill::OnSkillImg3();
}

void CDlgSkill::OnButton4()
{
	CDlgSkill::OnSkillImg4();
}

void CDlgSkill::OnButton5()
{
	CDlgSkill::OnSkillImg5();
}

void CDlgSkill::OnButton6()
{
	CDlgSkill::OnSkillImg6();
}

int CDlgSkill::GetMouseInMagicIndex()
{
	if (!CDlgSkill::IsWindowEnabled())
		return 0;
	POINT mousePnt ;
	GetCursorPos ( &mousePnt ) ;
	CRect BRect;

	m_Img1.GetWindowRect(BRect);
	m_PrgRect[0] = BRect;

	m_Img2.GetWindowRect(BRect);
	m_PrgRect[1] = BRect;

	m_Img3.GetWindowRect(BRect);
	m_PrgRect[2] = BRect;

	m_Img4.GetWindowRect(BRect);
	m_PrgRect[3] = BRect;

	m_Img5.GetWindowRect(BRect);
	m_PrgRect[4] = BRect;

	m_Img6.GetWindowRect(BRect);
	m_PrgRect[5] = BRect;

	int nIndex = 0;
	for(int i=0;i<6;i++)
	{
		if (m_PrgRect[i].PtInRect(mousePnt))
		{
			nIndex = i+1;
			break;
		}
	}
	if (nIndex == 0)
		return 0;
	else
		return nIndex;
}

void CDlgSkill::ShowSkillInfo(int x, int y)
{
	DWORD STRCOLOR_GREEN = 0x00ff00;
	DWORD STRCOLOR_BLUE  = 0x0080ff;
	DWORD STRCOLOR_RED = 0xff0000;
	DWORD STRCOLOR_WHITE = 0xffffff;

	int nIndex = CDlgSkill::GetMouseInMagicIndex();
	if (nIndex != 0)
	{
		CMagic* pMagic = NULL;
		if (m_nSkillListMode == 0)
			pMagic = g_objHero.GetMagicByIndex(m_nCurIndex + nIndex-1);
		else if (m_nSkillListMode == 1)
			pMagic = g_objHero.GetTeamMagicByIndex(m_nTMagicIndex + nIndex-1);
		if (pMagic)
		{
			char strText[3][256];
			DWORD strColor;
			CMySize FontSize;
			CMyBitmap::GetFontSize(FontSize);
			DWORD dwSortTip = pMagic->m_infoMagicType.dwActionSort ;
			if ( ( dwSortTip == SKL_SORT_47 || dwSortTip == SKL_SORT_1C || dwSortTip == SKL_SORT_46 ) && pMagic->IsCountDown () )
			{
				DWORD dwMinute = 0, dwSecond = 0 ;
				pMagic->GetCountDownLeft ( dwMinute, dwSecond ) ;
				if ( dwSecond != 0 )
					sprintf ( strText[0], GameDataSetQuery()->GetStr ( 161483 ), pMagic->GetName (), dwMinute, dwSecond ) ;
			}
			else
				sprintf( strText[0], "%s", pMagic->GetName()) ;
			if (pMagic->m_infoMagicType.dwNeedLevel == 0)
			{
				strColor = STRCOLOR_RED;
				strcpy( strText[1], (char*)GameDataSetQuery()->GetStr(10710));
			}
			else if (pMagic->m_infoMagicType.dwNeedLevel >0 )
			{
				if (pMagic->m_infoMagicType.dwNeedLevel<=g_objHero.GetLev())
					strColor = STRCOLOR_BLUE;
				else
					strColor = STRCOLOR_RED;
				sprintf( strText[1], "%d%s",pMagic->m_infoMagicType.dwNeedLevel,(char*)GameDataSetQuery()->GetStr(10711));
			}

			strcpy(strText[2],pMagic->GetDescribe());

			int nPosX = x + 50 - FontSize.iWidth*14;
			int nPosY = y + 80 + 49*(nIndex-1);

			int nLine = 2+ CDlgSkill::GetSkillDescLine(0,
				0,
				FontSize.iWidth*14,
				strText[2]);
			if (pMagic->m_infoMagicType.dwExtra[0])
			{
				nLine += 2 ;
				if (pMagic->m_infoMagicType.dwExtra[1])
					nLine++ ;
				if (pMagic->m_infoMagicType.dwExtra[2])
					nLine++ ;
				if (pMagic->m_infoMagicType.dwExtra[3])
					nLine++ ;
				if (pMagic->m_infoMagicType.dwMpCost)
					nLine++ ;
				if (pMagic->m_infoMagicType.dwPotential)
					nLine++ ;
			}

			int nChars ;
			if ( strlen ( strlen ( strText[0] ) > strlen ( strText[1] ) ? strText[0] : strText[1] ) < 14 )
				nChars = 14 ;
			else
				nChars = strlen ( strlen ( strText[0] ) > strlen ( strText[1] ) ? strText[0] : strText[1] ) ;

			IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
			if ( pBack != NULL )
			{
				CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
				if ( pFrame != NULL )
				{
					CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
					pBack->ShowEx ( 0, nPosX - 5, nPosY - 5, &rect, FontSize.iWidth*nChars +10, (FontSize.iHeight +2)*nLine + 10, 0, 0 ) ;
				}
			}
			else
				RoleDataQuery()->ShowInfoBack(	nPosX - 5,	nPosY - 5,
					FontSize.iWidth*nChars +10,(FontSize.iHeight +2)*nLine + 10) ;

			CMyBitmap::ShowString ( nPosX,
				nPosY ,
				STRCOLOR_GREEN,
				strText[0] ) ;
			CMyBitmap::ShowString ( nPosX,
				nPosY  + FontSize.iHeight +2,
				strColor,
				strText[1] ) ;
			int nLineShow = 2 ;
			if (pMagic->m_infoMagicType.dwExtra[0])
			{
				char szLine[256] = "" ;
				MagicTypeInfo infoMagic ;
				DWORD dwDelay = pMagic->m_infoMagicType.dwDelay ;
				CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->m_infoMagicType.dwExtra[0], 0, infoMagic ) ;
				sprintf ( szLine, "%s", infoMagic.szName ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
				nLineShow++ ;
				if (pMagic->m_infoMagicType.dwExtra[1])
				{
					CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->m_infoMagicType.dwExtra[1], 0, infoMagic ) ;
					sprintf ( szLine, "%s", infoMagic.szName ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
					nLineShow++ ;
				}
				if (pMagic->m_infoMagicType.dwExtra[2])
				{
					CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->m_infoMagicType.dwExtra[2], 0, infoMagic ) ;
					sprintf ( szLine, "%s", infoMagic.szName ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
					nLineShow++ ;
				}
				if (pMagic->m_infoMagicType.dwExtra[3])
				{
					CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->m_infoMagicType.dwExtra[3], 0, infoMagic ) ;
					sprintf ( szLine, "%s", infoMagic.szName ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
					nLineShow++ ;
				}
				if (pMagic->m_infoMagicType.dwMpCost)
				{
					sprintf ( szLine, GameDataSetQuery()->GetStr ( 60000 ), pMagic->m_infoMagicType.dwMpCost ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
					nLineShow++ ;
				}
				if (pMagic->m_infoMagicType.dwPotential)
				{
					sprintf ( szLine, GameDataSetQuery()->GetStr ( 60001 ), pMagic->m_infoMagicType.dwPotential ) ;
					CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
					nLineShow++ ;
				}
				sprintf ( szLine, GameDataSetQuery()->GetStr ( 60002 ), dwDelay ) ;
				CMyBitmap::ShowString ( nPosX, nPosY + ( FontSize.iHeight + 2 ) * nLineShow, STRCOLOR_WHITE, szLine ) ;
				nLineShow++ ;
			}
			CDlgSkill::ShowSkillDesc( nPosX,
				nPosY  + (FontSize.iHeight +2)*nLineShow,
				FontSize.iWidth*nChars,
				strText[2] ,STRCOLOR_WHITE) ;
		}
	}
}

void CDlgSkill::ShowSkillDesc(int nStartX, int nStartY, int nWidth,const char* szString , DWORD dwColor)
{
	SKILL_DESC_FRAME frame ;
	char* Static = frame.Text () ;

	frame.Copy ( szString ) ;

	if(!Static || strlen(Static)==0)
		return;

	CMySize& psizeFont = frame.sizeFont ;
	CMyBitmap::GetFontSize(psizeFont);
	int nMaxLen = nWidth / psizeFont.iWidth;

	int nDescLine = 1 ;
	int nCharIndex[64] = { 0 };
	nCharIndex[0] = 0;

	int nSingle = 0;
	int nLineNum = 0;

	int i;
	for ( i = 0; i < strlen ( Static ); i++ )
	{
		if ( nDescLine >= 63 )
			break ;
		if ( CMyBitmap::IsDBCSLeadByte( Static, i ) )
		{
			nLineNum += 2;
			i++;
		}
		else
		{
			nSingle++;
			nLineNum++;
		}
		if ( nLineNum >= nMaxLen )
		{
			if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
			{
				for ( int j = i; j > i - nMaxLen; j-- )
				{
					if (Static[j] == '~' )
					{
						i -= i - j;
						break;
					}
				}
			}
			if ( nSingle % 2 == 0 )
			{
				nSingle = 0;
				nLineNum = 0;
				nCharIndex[nDescLine] = i + 1;
				nDescLine++;
			}
			else
			{
				i -= nLineNum - nMaxLen;
				nCharIndex[nDescLine] = i +1 - ( nLineNum - nMaxLen );
				nSingle = 0;
				nLineNum = 0;
				nDescLine++;
			}
		}
	}
	if ( nSingle % 2 == 0 )
	{
		nCharIndex[nDescLine] = i + 1 ;
	}
	else
	{
		nCharIndex[nDescLine] = i ;
	}

	int nPosX  = nStartX;
	int nPosY  = nStartY;
	CMyBitmap::GetFontSize(psizeFont);
	char strTemp[256]="" ;
	int nOffset = 0;
	for (i = 0; i < nDescLine; i++ )
	{
		strncpy ( strTemp, Static + nCharIndex[i], nCharIndex[i + 1] - nCharIndex[i] );
		strTemp[nCharIndex[i + 1] - nCharIndex[i]] = '\0';

		CMyBitmap::ShowString (nPosX,
			nPosY + nOffset,
			dwColor,
			CMyShellApp::StringChange ( strTemp, 1 ) ) ;
		nOffset += psizeFont.iHeight + 2 ;
	}
}



int CDlgSkill::GetSkillDescLine(int nStartX, int nStartY, int nWidth,const char* szString)
{
	SKILL_LINE_FRAME frame ;

	frame.desc.Copy ( szString ) ;

	if(strlen(frame.desc.Text ())==0)
		return 0;

	memmove ( frame.szTemp, frame.desc.Text (), strlen ( frame.desc.Text () ) + 1 ) ;
	CMyBitmap::GetFontSize ( frame.desc.sizeFont ) ;
	return frame.CountLine ( nStartX, nStartY, nWidth ) ;
}

void CDlgSkill::OnBtnCombie()
{
	if ( g_objHero.GetProfession () == SKL_PROFESSION_NOCOMBIE )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 61024 ), _TXTATR_SYSTEM, 0xff0000, 0, false ) ;
		return ;
	}
	if ( !m_DlgSkillCombie.m_bShow && m_bQueryCombie )
	{
		g_objHero.ClearCombieSkill () ;
		g_objHero.QueryCombieSkill () ;
		m_bQueryCombie = 0 ;
	}
	m_DlgSkillCombie.EnableWindow ( m_DlgSkillCombie.m_bShow == 0 ) ;
}

void CDlgSkill::OnChkGeneral()
{
	if ( m_nCurTab != 0 )
	{
		m_nCurIndex = 0 ;
		m_nCurTab = 0 ;
		CDlgSkill::SetMagicSkill () ;
		m_ChkEspecial.SetCheckValue ( 0 ) ;
		m_ChkCombination.SetCheckValue ( 0 ) ;
		m_ChkLife.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkGeneral.SetCheckValue ( 1 ) ;
}

void CDlgSkill::OnChkCombination()
{
	if ( m_nCurTab != 1 )
	{
		m_nCurIndex = 0 ;
		m_nCurTab = 1 ;
		CDlgSkill::SetMagicSkill () ;
		m_ChkEspecial.SetCheckValue ( 0 ) ;
		m_ChkGeneral.SetCheckValue ( 0 ) ;
		m_ChkLife.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkCombination.SetCheckValue ( 1 ) ;
}

void CDlgSkill::OnChkEspecial()
{
	if ( m_nCurTab != 2 )
	{
		m_nCurIndex = 0 ;
		m_nCurTab = 2 ;
		CDlgSkill::SetTeamMagicSkill () ;
		m_ChkCombination.SetCheckValue ( 0 ) ;
		m_ChkGeneral.SetCheckValue ( 0 ) ;
		m_ChkLife.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkEspecial.SetCheckValue ( 1 ) ;
}

void CDlgSkill::OnChkLife()
{
	if ( m_nCurTab != 3 )
	{
		m_nCurIndex = 0 ;
		m_nCurTab = 3 ;
		CDlgSkill::SetLifeSkill () ;
		m_ChkCombination.SetCheckValue ( 0 ) ;
		m_ChkGeneral.SetCheckValue ( 0 ) ;
		m_ChkEspecial.SetCheckValue ( 0 ) ;
	}
	else
		m_ChkLife.SetCheckValue ( 1 ) ;
}

void CDlgSkill::OnImgState(int nIndex)
{
	if ( nIndex < 0 || nIndex >= AMOUNT_PET_PAGE )
	{
		memset ( m_nData6984, 0, sizeof ( m_nData6984 ) ) ;
		CDlgSkill::SetMagicSkill () ;
		return ;
	}
	if ( m_nData6984[nIndex] == SKL_ROW_CURRENT )
		return ;
	int nType = m_pImg[nIndex]->GetImageTypeID () ;
	IFeatureHub* pHub = FeatureHubQuery () ;
	pHub->SendNameF5 ( nType, g_objHero.GetData1C68 () ) ;
	CDlgSkill::SetMagicSkill () ;
}

void CDlgSkill::SetData6980(int nData)
{
	m_nData6980 = nData ;
}

void CDlgSkill::OnImgState1()	{ CDlgSkill::OnImgState ( 0 ) ; }
void CDlgSkill::OnImgState2()	{ CDlgSkill::OnImgState ( 1 ) ; }
void CDlgSkill::OnImgState3()	{ CDlgSkill::OnImgState ( 2 ) ; }
void CDlgSkill::OnImgState4()	{ CDlgSkill::OnImgState ( 3 ) ; }
void CDlgSkill::OnImgState5()	{ CDlgSkill::OnImgState ( 4 ) ; }
void CDlgSkill::OnImgState6()	{ CDlgSkill::OnImgState ( 5 ) ; }

void CDlgSkill::OnBtnAddExp1()	{ CDlgSkill::OnBtnAddExp ( 0 ) ; }
void CDlgSkill::OnBtnAddExp2()	{ CDlgSkill::OnBtnAddExp ( 1 ) ; }
void CDlgSkill::OnBtnAddExp3()	{ CDlgSkill::OnBtnAddExp ( 2 ) ; }
void CDlgSkill::OnBtnAddExp4()	{ CDlgSkill::OnBtnAddExp ( 3 ) ; }
void CDlgSkill::OnBtnAddExp5()	{ CDlgSkill::OnBtnAddExp ( 4 ) ; }
void CDlgSkill::OnBtnAddExp6()	{ CDlgSkill::OnBtnAddExp ( 5 ) ; }

void CDlgSkill::OnBtnAddExp(int nIndex)
{
	if ( nIndex < 0 || nIndex >= AMOUNT_PET_PAGE )
		return ;
	int nType = m_pImg[nIndex]->GetImageTypeID () ;
	CDlgSkill::GetParent()->PostMessage ( WM_MY_MESSAGE, SKL_MSG_ADDEXP, nType ) ;
}
