#include "stdafx.h"
#include "myshell.h"
#include "DlgExeSkillBook.h"

#include "Hero.h"
#include "Pet.h"
#include "Item.h"
#include "Magic.h"
#include "FeatureHub.h"
#include "ND_Bitmap.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgExeSkillBook::CDlgExeSkillBook(CWnd* pParent )
	: CMyDialog(CDlgExeSkillBook::IDD, pParent)
{
	for ( int i = 0; i < EXESKILLBOOK_COLUMNS; i++ )
	{
		m_pBtnProgress[i] = NULL ;
		m_pStaHour[i] = NULL ;
		m_pStaLevel[i] = NULL ;
		m_pBtnBook[i] = NULL ;
		m_nData100[i][0] = 0 ;
		m_nData100[i][1] = 0 ;
		m_nData120[i] = 0 ;
		m_nData130[i] = 0 ;
		m_dwExeTime[i] = 0 ;
	}
	m_idPet = 0 ;
	m_bConceal = 0 ;
	m_idMagicType = 2026 ;
	m_nBaseWidth = 80 ;
	m_nColWidth = 160 ;
	m_nColGap = 14 ;
}


void CDlgExeSkillBook::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3300, m_BtnProgress4);
	DDX_Control(pDX, 3299, m_BtnProgress3);
	DDX_Control(pDX, 3298, m_BtnProgress2);
	DDX_Control(pDX, 3297, m_BtnProgress1);
	DDX_Control(pDX, 3294, m_StaHour4);
	DDX_Control(pDX, 3292, m_StaHour3);
	DDX_Control(pDX, 3290, m_StaHour2);
	DDX_Control(pDX, 3288, m_StaHour1);
	DDX_Control(pDX, 3286, m_StaRole);
	DDX_Control(pDX, 3295, m_StaEudemon);
	DDX_Control(pDX, 3293, m_StaLevel4);
	DDX_Control(pDX, 3291, m_StaLevel3);
	DDX_Control(pDX, 3289, m_StaLevel2);
	DDX_Control(pDX, 3287, m_StaLevel1);
	DDX_Control(pDX, 3278, m_ImgSkill);
	DDX_Control(pDX, 3279, m_BtnConceal);
	DDX_Control(pDX, 3281, m_BtnEnd);
	DDX_Control(pDX, 3280, m_BtnChange);
	DDX_Control(pDX, 3285, m_BtnBook4);
	DDX_Control(pDX, 3284, m_BtnBook3);
	DDX_Control(pDX, 3283, m_BtnBook2);
	DDX_Control(pDX, 3282, m_BtnBook1);
}


BEGIN_MESSAGE_MAP(CDlgExeSkillBook, CMyDialog)
	ON_BN_CLICKED(3281, OnBtnEnd)
	ON_BN_CLICKED(3279, OnBtnConceal)
	ON_BN_CLICKED(3280, OnBtnChange)
	ON_BN_CLICKED(3282, OnBtnBook)
END_MESSAGE_MAP()

BOOL CDlgExeSkillBook::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_pBtnProgress[0] = &m_BtnProgress1 ;
	m_pBtnProgress[1] = &m_BtnProgress2 ;
	m_pBtnProgress[2] = &m_BtnProgress3 ;
	m_pBtnProgress[3] = &m_BtnProgress4 ;
	m_pStaHour[0] = &m_StaHour1 ;
	m_pStaHour[1] = &m_StaHour2 ;
	m_pStaHour[2] = &m_StaHour3 ;
	m_pStaHour[3] = &m_StaHour4 ;
	m_pStaLevel[0] = &m_StaLevel1 ;
	m_pStaLevel[1] = &m_StaLevel2 ;
	m_pStaLevel[2] = &m_StaLevel3 ;
	m_pStaLevel[3] = &m_StaLevel4 ;
	m_pBtnBook[0] = &m_BtnBook1 ;
	m_pBtnBook[1] = &m_BtnBook2 ;
	m_pBtnBook[2] = &m_BtnBook3 ;
	m_pBtnBook[3] = &m_BtnBook4 ;
	for ( int i = 0; i < EXESKILLBOOK_COLUMNS; i++ )
	{
		m_pBtnProgress[i]->Init ( rect.left, rect.top, "Exeyellowbar", 0, 0, "NULL", 2 ) ;
		m_pStaHour[i]->Init ( rect.left, rect.top ) ;
		m_pStaLevel[i]->Init ( rect.left, rect.top ) ;
		m_pStaHour[i]->SetWindowText ( "" ) ;
		m_pStaLevel[i]->SetWindowText ( "" ) ;
		m_pStaLevel[i]->SetFontColor ( 0xFF00 ) ;
		m_pBtnBook[i]->Init ( rect.left, rect.top, "Exeskillbook", 0, 0, "ExeskillbookBG", 2 ) ;
	}
	m_StaRole.Init ( rect.left, rect.top, 2 ) ;
	m_StaRole.SetFontName ( 1 ) ;
	m_StaRole.SetWindowText ( GameDataSetQuery()->GetStr ( 127732 ) ) ;
	m_StaEudemon.Init ( rect.left, rect.top, 2 ) ;
	m_StaEudemon.SetFontName ( 1 ) ;
	m_StaEudemon.SetWindowText ( GameDataSetQuery()->GetStr ( 127733 ) ) ;
	m_ImgSkill.Init ( rect.left, rect.top, NULL, 5, 0xDF ) ;
	m_ImgSkill.SetBkID ( "ExeskillbookBG" ) ;
	m_BtnConceal.Init ( rect.left, rect.top, "Execonceal", 0, 0, "NULL", 2 ) ;
	m_BtnEnd.Init ( rect.left, rect.top, "Exerciseend", 0, 0, "NULL", 2 ) ;
	m_BtnChange.Init ( rect.left, rect.top, "Exerejigger", 0, 0, "NULL", 2 ) ;
	m_nHeight = rect.bottom - rect.top ;

	m_strBg = "ExebottomBG";
	return TRUE;
}

BOOL CDlgExeSkillBook::Show()
{
	CMyDialog::Show () ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
		{
			CRect rcSrc ( 0, 0, 32, 32 ) ;
			pShowAni->ShowEx ( 0, m_Pnt.x, m_Pnt.y, &rcSrc, rect.right - rect.left, rect.bottom - rect.top ) ;
		}
		if ( m_StaRole.IsWindowEnabled () )
			m_StaRole.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaEudemon.IsWindowEnabled () )
			m_StaEudemon.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgSkill.IsWindowEnabled () )
			m_ImgSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnConceal.IsWindowEnabled () )
			m_BtnConceal.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnEnd.IsWindowEnabled () )
			m_BtnEnd.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnChange.IsWindowEnabled () )
			m_BtnChange.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < m_nColumns; i++ )
		{
			if ( m_dwExeTime[i] == 0 )
				this->ShowColumn ( i ) ;
			else if ( ::TimeGet () - m_dwExeTime[i] >= 2500 )
			{
				m_dwExeTime[i] = 0 ;
				m_pBtnProgress[i]->m_objEffect.Clear () ;
			}
			else
				m_pBtnProgress[i]->ShowEffect () ;
		}
	}
	return true ;
}

void CDlgExeSkillBook::OnBtnEnd()
{
	::PostCmd ( CMD_NORMAL + 486, -1 ) ;
}

void CDlgExeSkillBook::ShowTip(int x, int y, int nType)
{
	int nHeight = 0 ;
	if ( nType == 0 || nType == 1 )
		nHeight = 182 ;
	else if ( nType == 2 )
		nHeight = 92 ;
	IAni* pTipAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pTipAni == NULL )
		return ;
	CRect rcSrc ( 0, 0, 150, nHeight ) ;
	pTipAni->ShowEx ( 0, x, y, &rcSrc, 150, nHeight ) ;
	char szText[256] = "" ;
	x += 10 ;
	y += 10 ;
	switch ( nType )
	{
	case 0:
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127714 ), g_objHero.GetName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), g_objHero.GetLev () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127712 ), g_objHero.GetLevTotal () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 30 ;
			CMagic* pMagic = g_objHero.GetMagic ( m_idMagicType ) ;
			if ( pMagic == NULL )
				return ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127717 ), pMagic->GetName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFF00FFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), pMagic->GetLevel () + 1 ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127718 ), pMagic->GetExp (), pMagic->GetNextLevelExp () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 30 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127730 ), g_objHero.GetName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFF00, szText ) ;
			int nLevel = 0, nExp = 0, nNextExp = 0 ;
			y += 15 ;
			CDlgExeSkillBook::GetHourResult ( pMagic, &nLevel, &nExp, &nNextExp ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), nLevel + 1 ) ;
			CMyBitmap::ShowString ( x, y, 0xFF00FF00, szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127718 ), nExp, nNextExp ) ;
			y += 15 ;
			CMyBitmap::ShowString ( x, y, 0xFF00FF00, szText ) ;
		}
		break ;
	case 1:
		{
			CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
			if ( pItem == NULL )
				return ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127719 ), pItem->GetMonsterName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), pItem->GetAmountLimit () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127716 ), pItem->GetRankName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 30 ;
			CPet* pPet = g_objHero.GetPetByItem ( m_idPet, 0 ) ;
			if ( pPet == NULL )
				return ;
			CMagic* pMagic = pPet->GetMagic ( m_idMagicType ) ;
			if ( pMagic == NULL )
				return ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127717 ), pMagic->GetName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFF00FFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), pMagic->GetLevel () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127718 ), pMagic->GetExp (), pMagic->GetNextLevelExp () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 30 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127730 ), g_objHero.GetName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFF00, szText ) ;
			int nLevel = 0, nExp = 0, nNextExp = 0 ;
			y += 15 ;
			CDlgExeSkillBook::GetHourResult ( pMagic, &nLevel, &nExp, &nNextExp ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), nLevel + 1 ) ;
			CMyBitmap::ShowString ( x, y, 0xFF00FF00, szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127718 ), nExp, nNextExp ) ;
			y += 15 ;
			CMyBitmap::ShowString ( x, y, 0xFF00FF00, szText ) ;
		}
		break ;
	case 2:
		{
			CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
			if ( pItem == NULL )
				return ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127719 ), pItem->GetMonsterName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127715 ), pItem->GetAmountLimit () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			y += 15 ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127716 ), pItem->GetRankName () ) ;
			CMyBitmap::ShowString ( x, y, 0xFFFFFFFF, szText ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127731 ) ) ;
			y += 30 ;
			CMyBitmap::ShowString ( x, y, 0xFFFF0000, szText ) ;
		}
		break ;
	}
}

void CDlgExeSkillBook::OnBtnConceal()
{
	if ( m_bConceal )
	{
		m_BtnConceal.ChangeImage ( ( char * )"Execonceal" ) ;
		m_bConceal = 0 ;
		this->Refresh () ;
	}
	else
	{
		m_BtnConceal.ChangeImage ( ( char * )"Exeparticular" ) ;
		m_bConceal = 1 ;
		this->Refresh () ;
	}
}

void CDlgExeSkillBook::Refresh()
{
	if ( !m_bCreated )
		return ;
	m_idMagicType = FeatureHubQuery ()->GetData394 () ;
	if ( m_idMagicType == 0 )
		return ;
	char szAni[64] ;
	sprintf ( szAni, "MagicSkillType%d", m_idMagicType ) ;
	m_ImgSkill.InsertImage ( szAni, 100, m_idMagicType, false, 0xFF ) ;
	int nWidth = m_nBaseWidth ;
	for ( int i = 0; i < EXESKILLBOOK_COLUMNS; i++ )
	{
		m_pBtnProgress[i]->EnableWindow ( false ) ;
		m_pStaHour[i]->EnableWindow ( false ) ;
		m_pStaLevel[i]->EnableWindow ( false ) ;
		m_pBtnBook[i]->EnableWindow ( false ) ;
	}
	m_StaRole.EnableWindow ( false ) ;
	m_StaEudemon.EnableWindow ( false ) ;
	m_nColumns = 0 ;
	if ( m_bConceal )
	{
		this->MoveWindow ( m_Pnt.x, m_Pnt.y, m_nBaseWidth, m_nHeight, true ) ;
		return ;
	}
	if ( !g_objHero.GetMagic ( m_idMagicType ) )
	{
		m_nColumns = 0 ;
		this->MoveWindow ( m_Pnt.x, m_Pnt.y, nWidth, m_nHeight, true ) ;
		return ;
	}
	m_pBtnProgress[0]->EnableWindow ( true ) ;
	m_pStaHour[0]->EnableWindow ( true ) ;
	m_pStaLevel[0]->EnableWindow ( true ) ;
	m_pBtnBook[0]->EnableWindow ( true ) ;
	m_StaRole.EnableWindow ( true ) ;
	m_nColumns++ ;
	nWidth = m_nColWidth + m_nBaseWidth + m_nColGap ;
	int nAmount = g_objHero.GetCallPetAmount () ;
	m_nColumns += nAmount ;
	if ( nAmount > 3 )
		return ;
	for ( int j = 0; j < nAmount; j++ )
	{
		CPet* pPet = g_objHero.GetPetByIndex ( j ) ;
		if ( pPet )
		{
			if ( pPet->GetMagic ( m_idMagicType ) )
			{
				m_pBtnProgress[j + 1]->EnableWindow ( true ) ;
				m_pStaHour[j + 1]->EnableWindow ( true ) ;
				m_pStaLevel[j + 1]->EnableWindow ( true ) ;
				m_pBtnBook[j + 1]->EnableWindow ( true ) ;
			}
			else
				m_pBtnBook[j + 1]->EnableWindow ( false ) ;
		}
	}
	if ( nAmount > 0 )
	{
		m_StaEudemon.EnableWindow ( true ) ;
		nWidth += m_nColWidth * nAmount + m_nColGap ;
	}
	this->MoveWindow ( m_Pnt.x, m_Pnt.y, nWidth, m_nHeight, true ) ;
}

LRESULT CDlgExeSkillBook::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 1 )
	{
		CMyDialog::Show () ;
		this->Refresh () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgExeSkillBook::ShowBar(RECT* pRect, int nNow, int nHour)
{
	CRect rcSrc ( 0, 0, 100, 12 ) ;
	float fScale = ( float )( ( pRect->right - pRect->left ) * 0.01 ) ;
	int nHeight = pRect->bottom - pRect->top ;
	CMyBitmap::ShowBlock ( pRect->left, pRect->top, pRect->right, pRect->bottom, 0xFFFFFFFF ) ;
	IAni* pYellowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Exeyellowbar", EXIGENCE_IMMEDIATE ) ;
	if ( pYellowAni != NULL )
	{
		double fWidth = nHour * ( double )fScale ;
		if ( !( fWidth > 1.0f ) )
			fWidth = 1.0f ;
		pYellowAni->ShowEx ( 0, pRect->left, pRect->top, &rcSrc, ( int )fWidth, nHeight ) ;
	}
	IAni* pGreenAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Exegreenbar", EXIGENCE_IMMEDIATE ) ;
	if ( pGreenAni != NULL )
	{
		double fWidth = nNow * ( double )fScale ;
		if ( !( fWidth > 1.0f ) )
			fWidth = 1.0f ;
		pGreenAni->ShowEx ( 0, pRect->left, pRect->top, &rcSrc, ( int )fWidth, nHeight ) ;
	}
}

void CDlgExeSkillBook::OnBtnChange()
{
	::PostCmd ( CMD_NORMAL + 490, 0 ) ;
}

void CDlgExeSkillBook::PlayExercise(OBJID idRole)
{
	if ( idRole == g_objHero.GetID () && m_dwExeTime[0] == 0 )
	{
		m_dwExeTime[0] = ::TimeGet () ;
		m_pBtnProgress[0]->AddEffect ( "exercise", false ) ;
	}
	int nAmount = g_objHero.GetCallPetAmount () ;
	for ( int i = 1; i <= nAmount; i++ )
	{
		if ( m_dwExeTime[i] == 0 )
		{
			CPet* pPet = g_objHero.GetPetByIndex ( i - 1 ) ;
			if ( pPet && idRole == pPet->GetID () )
			{
				m_dwExeTime[i] = ::TimeGet () ;
				m_pBtnProgress[i]->AddEffect ( "exercise", false ) ;
			}
		}
	}
}

void CDlgExeSkillBook::ShowColumn(int nIndex)
{
	if ( nIndex < 0 || nIndex > 3 )
		return ;
	int nExp = 0 ;
	int nLevel = 0 ;
	int nNextExp = 0 ;
	int nHourExp = 0 ;
	int nHourLevel = 0 ;
	int nHourNext = 0 ;
	int nType = 0 ;
	CMagic* pMagic = NULL ;
	if ( nIndex == 0 )
	{
		pMagic = g_objHero.GetMagic ( m_idMagicType ) ;
		nType = 0 ;
	}
	else
	{
		CPet* pPet = g_objHero.GetPetByIndex ( nIndex - 1 ) ;
		if ( pPet )
		{
			pMagic = pPet->GetMagic ( m_idMagicType ) ;
			nType = ( pMagic != NULL ) ? 1 : 2 ;
			m_idPet = pPet->GetID () ;
		}
	}
	if ( pMagic )
	{
		nLevel = pMagic->GetLevel () ;
		nExp = pMagic->GetExp () ;
		nNextExp = pMagic->GetNextLevelExp () ;
		char szText[256] = "" ;
		if ( nNextExp == 0 )
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127739 ) ) ;
		else
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127734 ), nLevel + 1, nExp * 100.0 / nNextExp ) ;
		m_pStaLevel[nIndex]->SetWindowText ( szText ) ;
		if ( nNextExp > 0 )
		{
			if ( pMagic->m_infoMagicType.dwNeedLevel > g_objHero.GetLev () )
			{
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127740 ) ) ;
				m_pStaHour[nIndex]->SetFontColor ( 0xFF0000 ) ;
			}
			else
			{
				CDlgExeSkillBook::GetHourResult ( pMagic, &nHourLevel, &nHourExp, &nHourNext ) ;
				double dPercent ;
				if ( nHourNext )
					dPercent = nHourExp * 100.0 / nHourNext ;
				else
					dPercent = 0 ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127735 ), nHourLevel + 1, dPercent ) ;
				m_pStaHour[nIndex]->SetFontColor ( 0xFFFF00 ) ;
			}
			m_pStaHour[nIndex]->SetWindowText ( szText ) ;
		}
		else
			m_pStaHour[nIndex]->SetWindowText ( "" ) ;
	}
	if ( m_pStaHour[nIndex]->IsWindowEnabled () )
		m_pStaHour[nIndex]->Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_pStaLevel[nIndex]->IsWindowEnabled () )
		m_pStaLevel[nIndex]->Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( !m_pBtnBook[nIndex]->IsWindowEnabled () )
		m_pBtnBook[nIndex]->SetCurFrame ( 3 ) ;
	m_pBtnBook[nIndex]->Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rect ;
	::GetWindowRect ( m_pBtnProgress[nIndex]->m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, m_Pnt.x, m_Pnt.y ) ;
	if ( m_pBtnProgress[nIndex]->IsWindowEnabled () )
	{
		if ( nNextExp > 0 )
		{
			int nNow = nExp * 100 / nNextExp ;
			int nHour ;
			if ( nHourLevel > nLevel )
				nHour = 100 ;
			else
				nHour = nHourExp * 100 / nNextExp ;
			this->ShowBar ( rect, nNow, nHour ) ;
		}
	}
	else
		CMyBitmap::ShowString ( rect.left, rect.top, 0xFFFF0000, GameDataSetQuery()->GetStr ( 127731 ) ) ;
	if ( m_pBtnProgress[nIndex]->IsMouseFocus () )
		this->ShowTip ( rect.left, rect.bottom, nType ) ;
}

void CDlgExeSkillBook::OnBtnBook()
{
	CDlgExeSkillBook::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2BE, m_idMagicType ) ;
}

void CDlgExeSkillBook::GetHourResult(CMagic* pMagic, int* pLevel, int* pExp, int* pNextExp)
{
	if ( pMagic == NULL )
		return ;
	int nExp = pMagic->GetExp () ;
	int nNext = pMagic->GetNextLevelExp () ;
	*pLevel = pMagic->GetLevel () ;
	*pNextExp = nNext ;
	if ( pMagic->m_infoMagicType.dwNeedLevel > g_objHero.GetLev () )
	{
		*pExp = nExp ;
		return ;
	}
	*pExp = nExp + 1200 ;
	while ( nNext > 0 && *pExp > nNext )
	{
		*pExp -= nNext ;
		( *pLevel )++ ;
		MagicTypeInfo infoMagic ;
		CMagic::s_objMagicData.GetMagicTypeInfo ( pMagic->GetIDType (), *pLevel, infoMagic ) ;
		if ( infoMagic.dwExpRequired == 0 || infoMagic.dwNeedLevel > g_objHero.GetLev () )
		{
			*pExp = 0 ;
			*pNextExp = 0 ;
			return ;
		}
		nNext = infoMagic.dwExpRequired ;
		*pNextExp = nNext ;
	}
}
