#include "stdafx.h"
#include "myshell.h"
#include "DlgEudemonOrb.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "Counsellor.h"
#include "Shop.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <string>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	ORB_MSG_PICK		= 0x13 ;
const int	ORB_MSG_PET			= 0x2BB ;
const int	ORB_MSG_NEED		= 0x2BC ;
const int	ORB_MSG_CONFIRM		= 0x2BA ;
const int	ORB_MSG_RANK		= 0x2BD ;

CDlgEudemonOrb::CDlgEudemonOrb(CWnd* pParent )
	: CMyDialog(CDlgEudemonOrb::IDD, pParent)
{
	for ( int i = 0; i < 6; i++ )
	{
		m_pImgMaterial[i] = NULL ;
		m_nMaterialState[i] = 0 ;
		m_infoNeed[i].bType = 0 ;
		m_infoNeed[i].nLevel = 0 ;
		m_idMaterial[i] = 0 ;
	}
	m_idPet = 0 ;
	m_pAlchemy = NULL ;
	m_bReady = 0 ;
	m_dwNeedTime = 0 ;
	m_dwPutTime = 0 ;
	m_dwComposeTime = 0 ;
	m_bResult = 0 ;
	m_bPreview = 0 ;
	m_nLevel = 0 ;
	m_dwData = 0 ;
	m_nLevelAdd = 0 ;
	m_nRank = 0 ;
	m_nData274 = 0 ;
	m_dwCallTime = 0 ;
	m_nFocus = -1 ;
	m_bCanCompose = 1 ;
}


void CDlgEudemonOrb::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 3269, m_StaArrow);
	DDX_Control(pDX, 3262, m_ImgAfter);
	DDX_Control(pDX, 3261, m_ImgBefore);
	DDX_Control(pDX, 3263, m_StaAfter);
	DDX_Control(pDX, 3260, m_StaBefore);
	DDX_Control(pDX, 3264, m_ImgResult);
	DDX_Control(pDX, 3267, m_StaResultTitle);
	DDX_Control(pDX, 3266, m_StaResultUp);
	DDX_Control(pDX, 3265, m_StaResultOrb);
	DDX_Control(pDX, 3259, m_StaNeed6);
	DDX_Control(pDX, 3258, m_StaNeed5);
	DDX_Control(pDX, 3257, m_StaNeed4);
	DDX_Control(pDX, 3256, m_StaNeed3);
	DDX_Control(pDX, 3255, m_StaNeed2);
	DDX_Control(pDX, 3254, m_StaNeed1);
	DDX_Control(pDX, 3235, m_BtnHelp);
	DDX_Control(pDX, 3234, m_BtnClose);
	DDX_Control(pDX, 3386, m_BtnCancel);
	DDX_Control(pDX, 3385, m_BtnImme);
	DDX_Control(pDX, 3387, m_BtnReturn);
	DDX_Control(pDX, 3247, m_StaRank);
	DDX_Control(pDX, 3253, m_ImgMaterial6);
	DDX_Control(pDX, 3252, m_ImgMaterial5);
	DDX_Control(pDX, 3251, m_ImgMaterial4);
	DDX_Control(pDX, 3250, m_ImgMaterial3);
	DDX_Control(pDX, 3249, m_ImgMaterial2);
	DDX_Control(pDX, 3248, m_ImgMaterial1);
	DDX_Control(pDX, 3242, m_ImgRole);
}


BEGIN_MESSAGE_MAP(CDlgEudemonOrb, CMyDialog)
	ON_BN_CLICKED(3386, OnBtnCancel)
	ON_BN_CLICKED(3387, OnBtnReturn)
	ON_BN_CLICKED(3385, OnBtnImme)
	ON_BN_CLICKED(3234, OnBtnClose)
	ON_WM_TIMER()
END_MESSAGE_MAP()

BOOL CDlgEudemonOrb::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_pImgMaterial[0] = &m_ImgMaterial1 ;
	m_pImgMaterial[1] = &m_ImgMaterial2 ;
	m_pImgMaterial[2] = &m_ImgMaterial3 ;
	m_pImgMaterial[3] = &m_ImgMaterial4 ;
	m_pImgMaterial[4] = &m_ImgMaterial5 ;
	m_pImgMaterial[5] = &m_ImgMaterial6 ;
	m_pStaMaterial[0] = &m_StaNeed1 ;
	m_pStaMaterial[1] = &m_StaNeed2 ;
	m_pStaMaterial[2] = &m_StaNeed3 ;
	m_pStaMaterial[3] = &m_StaNeed4 ;
	m_pStaMaterial[4] = &m_StaNeed5 ;
	m_pStaMaterial[5] = &m_StaNeed6 ;
	for ( int i = 0; i < 6; i++ )
	{
		m_pImgMaterial[i]->Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
		m_pStaMaterial[i]->Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
		m_pStaMaterial[i]->SetFontName ( 1 ) ;
	}
	m_ImgRole.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_StaRank.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PetCancle", 0, 0, "NULL", 2 ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "PetReturn", 0, 0, "NULL", 2 ) ;
	m_BtnImme.Init ( rect.left, rect.top, "PetImme", 0, 0, "NULL", 2 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "con-help", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "con-close", 0, 0, "NULL", 0 ) ;
	m_ImgResult.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgAfter.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgBefore.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_StaResultTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaResultUp.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaResultOrb.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaAfter.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBefore.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaArrow.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaArrow.SetWindowText ( "" ) ;

	m_dwComposeDelay = atoi ( GameDataSetQuery()->GetStr ( 127784 ) ) ;
	if ( m_dwComposeDelay == 0 )
		m_dwComposeDelay = 1500 ;
	m_dwPutDelay = atoi ( GameDataSetQuery()->GetStr ( 127795 ) ) ;
	if ( m_dwPutDelay == 0 )
		m_dwPutDelay = 800 ;
	m_strBg = "PetMagic" ;

	return TRUE;
}

BOOL CDlgEudemonOrb::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;

	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni )
	{
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		pShowAni->Show ( 1, m_Pnt.x, m_Pnt.y + 512 ) ;
	}
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	CRect rect ;
	if ( m_BtnImme.IsWindowEnabled () )
		m_BtnImme.Show ( m_Pnt.x, m_Pnt.y ) ;
	else if ( !m_bResult && m_bCanCompose )
	{
		::GetWindowRect ( m_BtnImme.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		this->ShowAni ( "PetImme04", m_Pnt.x + rect.left, m_Pnt.y + rect.top, 1, 0, 0 ) ;
	}
	if ( m_BtnCancel.IsWindowEnabled () )
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnReturn.IsWindowEnabled () )
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( !m_pImgMaterial[i]->IsWindowEnabled () )
			continue ;
		::GetWindowRect ( m_pImgMaterial[i]->m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		m_pImgMaterial[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_nMaterialState[i] == 0 || m_dwNeedTime > 0 )
			this->ShowAni ( "PetSeal", m_Pnt.x + rect.left, m_Pnt.y + rect.top, 0, 0, 0 ) ;
		if ( m_pImgMaterial[i]->IsMouseFocus () && m_nMaterialState[i] == 1 )
			this->ShowAni ( "PetSelect", m_Pnt.x + rect.left - 8, m_Pnt.y + rect.top - 8, 0, 0, 0 ) ;
	}
	if ( m_ImgRole.IsWindowEnabled () )
		m_ImgRole.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_idPet )
	{
		::GetWindowRect ( m_ImgRole.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
		if ( pItem )
		{
			CMyPos posPet ;
			posPet.x = m_Pnt.x + rect.left ;
			posPet.y = m_Pnt.y + rect.top ;
			m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, 0, 0, 0, 1.0f ) ;
		}
	}
	for ( int j = 0; j < 6; j++ )
	{
		if ( m_pStaMaterial[j]->IsWindowEnabled () )
			m_pStaMaterial[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_StaRank.IsWindowEnabled () )
		m_StaRank.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_dwNeedTime > 0 && TimeGet () - m_dwNeedTime > 500 )
	{
		m_dwNeedTime = 0 ;
		this->ShowNeed () ;
	}
	if ( m_dwPutTime > 0 && TimeGet () - m_dwPutTime > m_dwPutDelay )
	{
		CItem* pItem = g_objHero.GetItemBySource ( m_idMaterial[m_nFocus], 0 ) ;
		if ( pItem )
		{
			m_pImgMaterial[m_nFocus]->InsertImage ( NULL, 0, pItem->GetTypeID (), 1, 0xFF ) ;
			m_pImgMaterial[m_nFocus]->AddImageEffect ( "tgbg08", true, false ) ;
		}
		m_dwPutTime = 0 ;
		if ( m_pAlchemy )
		{
			if ( this->GetMaterialAmount () == m_pAlchemy->nTotalAmount && m_bReady == 0 )
			{
				this->SetPreview ( true ) ;
				m_BtnImme.EnableWindow ( true ) ;
				m_bReady = 1 ;
			}
		}
	}
	if ( m_dwComposeTime > 0 && TimeGet () - m_dwComposeTime > m_dwComposeDelay )
	{
		m_dwComposeTime = 0 ;
		if ( m_bPreview == 1 )
			this->SetPreview ( false ) ;
		if ( m_bResult == 0 )
		{
			this->SetResult ( true ) ;
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_PET, m_idPet ) ;
		}
		m_ImgRole.AddImageEffect ( "tgbg15", false, false ) ;
	}
	if ( m_bPreview )
		this->ShowPreview ( m_Pnt.x, m_Pnt.y, true ) ;
	if ( m_bResult )
		this->ShowResult ( m_Pnt.x, m_Pnt.y ) ;
	if ( !m_bPreview && !m_bResult && m_idPet )
		this->ShowPreview ( m_Pnt.x, m_Pnt.y, false ) ;

	char szText[256] = "" ;
	if ( !m_bResult )
	{
		if ( m_BtnImme.IsMouseFocus () )
		{
			::GetWindowRect ( m_BtnImme.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 127754 ) ) ;
			this->ShowTip ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, szText ) ;
		}
	}
	if ( m_bResult )
	{
		if ( m_BtnReturn.IsWindowEnabled () && m_BtnReturn.IsMouseFocus () )
		{
			::GetWindowRect ( m_BtnReturn.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			strcpy ( szText, GameDataSetQuery()->GetStr ( 127755 ) ) ;
			ShowTipText ( szText, m_Pnt.x + rect.left, m_Pnt.y + rect.top, ( strlen ( szText ) + 1 ) / 2, 0xffffff, 0 ) ;
		}
	}
	if ( m_ImgBefore.IsWindowEnabled () && m_ImgBefore.IsMouseFocus () )
	{
		CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
		if ( pItem )
		{
			int nLevel = pItem->GetLevel0B4 () ;
			if ( nLevel > 0 )
			{
				CRect rcImg ;
				::GetWindowRect ( m_ImgBefore.m_hWnd, rcImg ) ;
				this->ScreenToClient ( rcImg ) ;
				std::string strTip = "" ;
				DWORD dwData = pItem->GetData0B4 () ;
				int nLevelNow = pItem->GetLevel0B4 () ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127782 ), pItem->GetName (),
					GameDataSetQuery()->GetStr ( 127750 + nLevelNow ), dwData ) ;
				strTip += szText ;
				if ( nLevel < 3 )
				{
					int nNext = 0 ;
					if ( nLevel == 1 )
						nNext = 300 ;
					else if ( nLevel == 2 )
						nNext = 600 ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 127783 ), nNext - dwData + 1,
						GameDataSetQuery()->GetStr ( 127751 + nLevelNow ) ) ;
					strTip += "\\b" ;
					strTip += szText ;
				}
				this->ShowTip ( m_Pnt.x + rcImg.left, m_Pnt.y + rcImg.top, strTip.c_str () ) ;
			}
		}
	}
	return true ;
}

void CDlgEudemonOrb::Reset()
{
	for ( int i = 0; i < 6; i++ )
	{
		m_pImgMaterial[i]->DelImageEffect ( "", 0 ) ;
		m_pImgMaterial[i]->RemoveImage () ;
		m_pStaMaterial[i]->SetWindowText ( "" ) ;
		m_pStaMaterial[i]->EnableWindow ( false ) ;
		m_nMaterialState[i] = 0 ;
		m_infoNeed[i].bType = 0 ;
		m_infoNeed[i].nLevel = 0 ;
		m_idMaterial[i] = 0 ;
	}
	m_idPet = 0 ;
	m_SimpleRole.Reset () ;
	this->ShowRoleEffect () ;
	m_BtnImme.EnableWindow ( false ) ;
	m_BtnCancel.EnableWindow ( true ) ;
	m_BtnReturn.EnableWindow ( false ) ;
	m_ImgResult.EnableWindow ( false ) ;
	m_ImgAfter.EnableWindow ( false ) ;
	m_ImgBefore.EnableWindow ( false ) ;
	m_StaResultTitle.EnableWindow ( false ) ;
	m_StaResultUp.EnableWindow ( false ) ;
	m_StaResultOrb.EnableWindow ( false ) ;
	m_StaAfter.EnableWindow ( false ) ;
	m_StaBefore.EnableWindow ( false ) ;
	m_StaArrow.EnableWindow ( false ) ;
	m_StaRank.SetWindowText ( "" ) ;
	m_dwNeedTime = 0 ;
	m_dwPutTime = 0 ;
	m_dwComposeTime = 0 ;
	m_pAlchemy = NULL ;
	m_nLevel = 0 ;
	m_dwData = 0 ;
	m_nLevelAdd = 0 ;
	m_nRank = 0 ;
	m_nData274 = 0 ;
	m_bResult = 0 ;
	m_bPreview = 0 ;
	m_bReady = 0 ;
	m_bCanCompose = 1 ;
	m_dwCallTime = 0 ;
	FeatureHubQuery ()->ClearMark374 () ;
}

BOOL CDlgEudemonOrb::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP && g_bPickUp )
	{
		m_nFocus = -1 ;
		for ( int i = 0; i < 6; i++ )
		{
			if ( m_pImgMaterial[i] && m_pImgMaterial[i]->IsWindowEnabled () && m_pImgMaterial[i]->IsMouseFocus () )
				m_nFocus = i ;
		}
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_PICK, 0xDE ) ;
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

LRESULT CDlgEudemonOrb::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_PET, wParam ) ;
			FeatureHubQuery ()->ClearMark374 () ;
			return CMyDialog::WindowProc(message, wParam, lParam);
		}
		this->Reset () ;
		::KillTimer ( m_hWnd, 1 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEudemonOrb::SetItem( OBJID idItem, int nPos )
{
	m_idCall = idItem ;
	if ( m_idPet != 0 && nPos != -1 )
	{
		if ( nPos >= 0 && nPos < 6 )
			this->CheckMaterial ( idItem, nPos ) ;
		return false ;
	}
	CItem* pItem = g_objHero.GetItemBySource ( idItem, 0 ) ;
	if ( !pItem )
		return false ;
	if ( !g_objHero.GetPetByItemID ( idItem ) )
	{
		for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
		{
			OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
			if ( idItem == idPetItem )
			{
				g_objHero.UnAttachEudemon ( idPetItem ) ;
				break ;
			}
		}
		int nCalled = g_objHero.GetCallPetAmount () ;
		if ( g_objHero.GetPetItemAmount () + nCalled >= (int)g_objHero.m_dwMaxPetCall )
		{
			CPet* pCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
			if ( pCalled )
				g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
			else
				g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
		}
		g_objHero.CallEudenmon ( idItem, 0 ) ;
		::SetTimer ( m_hWnd, 1, 200, NULL ) ;
		m_dwCallTime = TimeGet () ;
		return false ;
	}
	if ( (int)pItem->GetData0B4 () >= 1000 )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F325 ) ;
		return false ;
	}
	if ( !pItem->TestRankLevel () )
	{
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_RANK, idItem ) ;
		return false ;
	}
	this->Reset () ;
	m_idPet = idItem ;
	this->SetPet () ;
	return true ;
}

void CDlgEudemonOrb::CheckMaterial( OBJID idItem, int nPos )
{
	int i ;
	for ( i = 0; i < 6; i++ )
	{
		if ( m_idMaterial[i] == idItem )
			break ;
	}
	if ( i < 6 || m_idPet == idItem )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F322 ) ;
		return ;
	}
	if ( m_nMaterialState[nPos] == 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F319 ) ;
		return ;
	}
	CItem* pItem = g_objHero.GetItemBySource ( idItem, 0 ) ;
	if ( !pItem )
		return ;
	if ( pItem->IsMonsterDie () )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x29E9 ) ;
		return ;
	}
	if ( pItem->m_infoType.usAmountLimit < 40 )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F31C ) ;
		return ;
	}
	if ( pItem->TestStatus ( 0x40 )
		|| ( pItem->m_pEudemonInfo && ( (BYTE)pItem->m_pEudemonInfo->m_usData2E4[7] & 8 ) )
		|| ( pItem->m_pEudemonInfo && ( (BYTE)pItem->m_pEudemonInfo->m_usData2E4[7] & 2 ) )
		|| pItem->GetData28 ()
		|| CounsellorQuery ()->GetActive ( pItem->GetID () ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 0x1F31D ) ;
		return ;
	}
	int nKind = ( pItem->GetTypeID () / 10 ) % 100 ;
	if ( (int)pItem->GetData2B0 () / 100 >= m_infoNeed[nPos].nLevel
		&& ( ( m_infoNeed[nPos].bType && nKind == 98 ) || ( !m_infoNeed[nPos].bType && nKind == 99 ) ) )
	{
		if ( (int)pItem->GetData2B0 () / 100 >= 20 )
		{
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_CONFIRM, idItem ) ;
			return ;
		}
		this->PutMaterial ( idItem, nPos ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_NEED, nPos ) ;
}

void CDlgEudemonOrb::PutMaterial( OBJID idItem, int nPos )
{
	if ( m_idMaterial[nPos] )
		FeatureHubQuery ()->DelMark374 ( m_idMaterial[nPos] ) ;
	m_idMaterial[nPos] = idItem ;
	FeatureHubQuery ()->SetMark374 ( idItem ) ;
	m_pImgMaterial[nPos]->AddImageEffect ( "tgbg07", false, true ) ;
	m_dwPutTime = TimeGet () ;
	m_pStaMaterial[nPos]->EnableWindow ( false ) ;
	m_nMaterialState[nPos] = 2 ;
}

void CDlgEudemonOrb::ShowAni( const char* pszAni, int x, int y, UINT uFrame, int nAlpha, DWORD dwShowWay )
{
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, pszAni, EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( uFrame, x, y, nAlpha, dwShowWay ) ;
}

void CDlgEudemonOrb::OnBtnImme()
{
	OBJID idMaterial[6] = { 0, 0, 0, 0, 0, 0 } ;
	int n = 0 ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( m_idMaterial[i] )
			idMaterial[n++] = m_idMaterial[i] ;
	}
	m_BtnImme.EnableWindow ( false ) ;
	m_bCanCompose = 0 ;
	m_BtnCancel.EnableWindow ( false ) ;
	FeatureHubQuery ()->SendDataArrayE7 ( m_idPet, idMaterial, 6 ) ;
}

void CDlgEudemonOrb::StartCompose( int nUnused )
{
	if ( m_bReady )
	{
		if ( m_pAlchemy )
		{
			char szEffect[256] = "" ;
			sprintf ( szEffect, "tgbg%02d", m_pAlchemy->nTotalAmount + 8 ) ;
			m_ImgRole.AddImageEffect ( szEffect, false, false ) ;
		}
		m_dwComposeTime = TimeGet () ;
	}
}

void CDlgEudemonOrb::SetResult( BOOL bResult )
{
	m_bResult = bResult ;
	if ( bResult )
	{
		for ( int i = 0; i < 6; i++ )
		{
			m_nMaterialState[i] = 0 ;
			m_pImgMaterial[i]->RemoveImage () ;
			m_pImgMaterial[i]->DelImageEffect ( "", 0 ) ;
		}
		FeatureHubQuery ()->ClearMark374 () ;
		m_BtnImme.EnableWindow ( false ) ;
		m_BtnCancel.EnableWindow ( false ) ;
		m_BtnReturn.EnableWindow ( true ) ;
		m_ImgResult.EnableWindow ( true ) ;
		m_StaResultOrb.EnableWindow ( true ) ;
		m_StaResultUp.EnableWindow ( true ) ;
		m_StaResultTitle.EnableWindow ( true ) ;
		m_StaResultTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127779 ) ) ;
		m_StaResultTitle.SetFontSize ( 14, 7 ) ;
		CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
		if ( !pItem )
			return ;
		m_StaRank.SetWindowText ( pItem->GetRankName () ) ;
		if ( pItem->GetLevel0B4 () > m_nLevel )
		{
			char szEffect[256] = "" ;
			sprintf ( szEffect, "tgbg%02d", pItem->GetLevel0B4 () + 15 ) ;
			if ( !m_ImgRole.TestImageEffect ( szEffect ) )
				m_ImgRole.AddImageEffect ( szEffect, false, false ) ;
		}
		char szOrb[256] = "" ;
		this->GetOrbEffect ( pItem->Level0B4 ( pItem->GetData0B4 () ), 0x20, szOrb ) ;
		m_ImgResult.DelImageEffect ( "", 0 ) ;
		m_ImgResult.AddImageEffect ( szOrb, true, false ) ;
		return ;
	}
	m_BtnImme.EnableWindow ( true ) ;
	m_BtnCancel.EnableWindow ( true ) ;
	m_BtnReturn.EnableWindow ( false ) ;
	m_ImgResult.EnableWindow ( false ) ;
	m_StaResultOrb.EnableWindow ( false ) ;
	m_StaResultUp.EnableWindow ( false ) ;
	m_StaResultTitle.EnableWindow ( false ) ;
}

void CDlgEudemonOrb::ShowResult( int x, int y )
{
	CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
	if ( !pItem )
		return ;
	m_ImgResult.Show ( x, y ) ;
	m_StaResultTitle.Show ( x, y ) ;
	DWORD dwData = pItem->GetData0B4 () ;
	int nLevel = pItem->Level0B4 ( dwData ) ;
	char szText[256] = "" ;
	CRect rect ;
	::GetWindowRect ( m_StaResultOrb.m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, x, y ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127764 ), GameDataSetQuery()->GetStr ( 127750 + nLevel ), dwData ) ;
	CMyBitmap::ShowString ( rect.left, rect.top, 0xC69608, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	int nWidth = strlen ( szText ) * 9 ;
	_itoa ( dwData, szText, 10 ) ;
	CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFFFFFF, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	nWidth += strlen ( szText ) * 9 ;
	sprintf ( szText, "(+%d)", m_nLevelAdd ) ;
	CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFF00, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	::GetWindowRect ( m_StaResultUp.m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, x, y ) ;
	int nData274 = pItem->GetData274 () ;
	if ( nData274 - m_nData274 > 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127785 ), m_nData274, nData274 ) ;
		CMyBitmap::ShowString ( rect.left, rect.top, 0xFFFF00, szText, GameDataSetQuery()->GetStr ( 10049 ), 14 ) ;
		nWidth = strlen ( szText ) * 7 ;
		sprintf ( szText, " +%d", nData274 - m_nData274 ) ;
		CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFF00, szText, GameDataSetQuery()->GetStr ( 10049 ), 14 ) ;
		::OffsetRect ( rect, 0, 17 ) ;
	}
	if ( m_nRank < (int)pItem->GetData2B0 () / 100 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127780 ) ) ;
		CMyBitmap::ShowString ( rect.left, rect.top, 0xFFFFFF, szText, GameDataSetQuery()->GetStr ( 10049 ), 14 ) ;
		nWidth = strlen ( szText ) * 7 ;
		sprintf ( szText, pItem->GetRankName () ) ;
		CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xC69608, szText, GameDataSetQuery()->GetStr ( 10049 ), 14 ) ;
	}
}

void CDlgEudemonOrb::SetPreview( BOOL bPreview )
{
	m_bPreview = bPreview ;
	if ( bPreview )
	{
		m_ImgBefore.EnableWindow ( true ) ;
		m_StaBefore.EnableWindow ( true ) ;
		m_ImgAfter.EnableWindow ( true ) ;
		m_StaAfter.EnableWindow ( true ) ;
		m_StaArrow.EnableWindow ( true ) ;
		CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
		if ( !pItem )
			return ;
		int nLevelAdd = m_nLevelAdd ;
		DWORD dwData = pItem->GetData0B4 () ;
		char szEffect[256] = "" ;
		this->GetOrbEffect ( pItem->Level0B4 ( dwData ), 0x20, szEffect ) ;
		m_ImgBefore.DelImageEffect ( "", 0 ) ;
		m_ImgBefore.AddImageEffect ( szEffect, true, false ) ;
		this->GetOrbEffect ( pItem->Level0B4 ( dwData + nLevelAdd ), 0x20, szEffect ) ;
		m_ImgAfter.DelImageEffect ( "", 0 ) ;
		m_ImgAfter.AddImageEffect ( szEffect, true, false ) ;
		return ;
	}
	m_ImgBefore.EnableWindow ( false ) ;
	m_ImgAfter.EnableWindow ( false ) ;
	m_ImgBefore.DelImageEffect ( "", 0 ) ;
	m_ImgAfter.DelImageEffect ( "", 0 ) ;
	m_StaBefore.EnableWindow ( false ) ;
	m_StaAfter.EnableWindow ( false ) ;
	m_StaArrow.EnableWindow ( false ) ;
	m_bReady = 0 ;
}

void CDlgEudemonOrb::ShowPreview( int x, int y, bool bAfter )
{
	CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
	if ( !pItem )
		return ;
	m_ImgBefore.Show ( x, y ) ;
	if ( bAfter )
	{
		m_ImgAfter.Show ( x, y ) ;
		m_StaArrow.Show ( x, y ) ;
	}
	int nLevelAdd = m_nLevelAdd ;
	DWORD dwData = m_dwData ;
	int nLevel = pItem->Level0B4 ( dwData ) ;
	DWORD dwAfter = dwData + nLevelAdd ;
	int nLevelAfter = pItem->Level0B4 ( dwAfter ) ;
	char szText[256] = "" ;
	CRect rect ;
	::GetWindowRect ( m_StaBefore.m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, x, y ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127763 ), GameDataSetQuery()->GetStr ( 127750 + nLevel ), dwData ) ;
	CMyBitmap::ShowString ( rect.left, rect.top, 0xC69608, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	int nWidth = strlen ( szText ) * 9 ;
	_itoa ( dwData, szText, 10 ) ;
	CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFFFFFF, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	if ( !bAfter )
		return ;
	::GetWindowRect ( m_StaAfter.m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, x, y ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127764 ), GameDataSetQuery()->GetStr ( 127750 + nLevelAfter ), dwAfter ) ;
	CMyBitmap::ShowString ( rect.left, rect.top, 0xC69608, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	nWidth = strlen ( szText ) * 9 ;
	_itoa ( dwAfter, szText, 10 ) ;
	CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFFFFFF, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	nWidth += strlen ( szText ) * 9 ;
	sprintf ( szText, "(+%d)", nLevelAdd ) ;
	CMyBitmap::ShowString ( rect.left + nWidth, rect.top, 0xFF00, szText, GameDataSetQuery()->GetStr ( 50000 ), 18 ) ;
	::GetWindowRect ( m_StaArrow.m_hWnd, rect ) ;
	this->ScreenToClient ( rect ) ;
	::OffsetRect ( rect, x, y ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetMagicArrowhead", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, rect.left, rect.top ) ;
}

void CDlgEudemonOrb::OnBtnReturn()
{
	this->SetResult ( false ) ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_PET, 0 ) ;
	this->Reset () ;
}

void CDlgEudemonOrb::SetPet()
{
	CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
	if ( !pItem )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, ORB_MSG_PET, m_idPet ) ;
	this->ShowRoleEffect () ;
	m_StaRank.EnableWindow ( true ) ;
	m_StaRank.SetWindowText ( pItem->GetRankName () ) ;
	m_nRank = (int)pItem->GetData2B0 () / 100 ;
	m_nData274 = pItem->GetData274 () ;
	DWORD dwData = pItem->GetData0B4 () ;
	m_nLevel = pItem->GetLevel0B4 () ;
	m_pAlchemy = MyGameDataImpQuery ()->GetAlchemy ( dwData ) ;
	m_dwData = dwData ;
	if ( m_pAlchemy )
	{
		m_nLevelAdd = m_pAlchemy->nLevelAdd ;
		if ( m_nLevelAdd + (int)dwData > 1000 )
			m_nLevelAdd = 1000 - dwData ;
		m_dwNeedTime = TimeGet () ;
		this->SetMaterialState ( m_pAlchemy->nTotalAmount ) ;
	}
	m_ImgBefore.EnableWindow ( true ) ;
	m_StaBefore.EnableWindow ( true ) ;
	char szEffect[256] = "" ;
	this->GetOrbEffect ( pItem->Level0B4 ( dwData ), 0x20, szEffect ) ;
	m_ImgBefore.DelImageEffect ( "", 0 ) ;
	m_ImgBefore.AddImageEffect ( szEffect, true, false ) ;
}

void CDlgEudemonOrb::GetOrbEffect( int nLevel, int nType, char* pszEffect )
{
	if ( nType == 0x20 || nType == 0x40 )
	{
		char szName[256] = "" ;
		switch ( nLevel )
		{
		case 0:
			strcpy ( szName, "PetNo" ) ;
			break ;
		case 1:
			strcpy ( szName, "PetInside" ) ;
			break ;
		case 2:
			strcpy ( szName, "PetFormer" ) ;
			break ;
		case 3:
			strcpy ( szName, "PetGold" ) ;
			break ;
		}
		sprintf ( pszEffect, "%s%d", szName, nType ) ;
	}
}

void CDlgEudemonOrb::ShowRoleEffect()
{
	m_ImgRole.DelImageEffect ( "", 0 ) ;
	CItem* pItem = g_objHero.GetItemBySource ( m_idPet, 0 ) ;
	if ( !pItem )
	{
		if ( !m_ImgRole.TestImageEffect ( "tgbg01" ) )
			m_ImgRole.AddImageEffect ( "tgbg01", true, false ) ;
		return ;
	}
	int nLevel = pItem->Level0B4 ( pItem->GetData0B4 () ) ;
	if ( nLevel == 0 )
		nLevel = -1 ;
	char szEffect[256] = "" ;
	sprintf ( szEffect, "tgbg%02d", nLevel + 2 ) ;
	if ( !m_ImgRole.TestImageEffect ( szEffect ) )
		m_ImgRole.AddImageEffect ( szEffect, true, false ) ;
}

void CDlgEudemonOrb::SetMaterialState( int nAmount )
{
	switch ( nAmount )
	{
	case 1:
		m_nMaterialState[0] = 1 ;
		m_nMaterialState[1] = 0 ;
		m_nMaterialState[2] = 0 ;
		m_nMaterialState[3] = 0 ;
		m_nMaterialState[4] = 0 ;
		m_nMaterialState[5] = 0 ;
		break ;
	case 2:
		m_nMaterialState[0] = 1 ;
		m_nMaterialState[1] = 1 ;
		m_nMaterialState[2] = 0 ;
		m_nMaterialState[3] = 0 ;
		m_nMaterialState[4] = 0 ;
		m_nMaterialState[5] = 0 ;
		break ;
	case 3:
		m_nMaterialState[0] = 0 ;
		m_nMaterialState[1] = 1 ;
		m_nMaterialState[2] = 0 ;
		m_nMaterialState[3] = 1 ;
		m_nMaterialState[4] = 0 ;
		m_nMaterialState[5] = 1 ;
		break ;
	case 4:
		m_nMaterialState[0] = 1 ;
		m_nMaterialState[1] = 1 ;
		m_nMaterialState[2] = 0 ;
		m_nMaterialState[3] = 1 ;
		m_nMaterialState[4] = 1 ;
		m_nMaterialState[5] = 0 ;
		break ;
	case 5:
		m_nMaterialState[0] = 1 ;
		m_nMaterialState[1] = 1 ;
		m_nMaterialState[2] = 1 ;
		m_nMaterialState[3] = 1 ;
		m_nMaterialState[4] = 1 ;
		m_nMaterialState[5] = 0 ;
		break ;
	case 6:
		m_nMaterialState[0] = 1 ;
		m_nMaterialState[1] = 1 ;
		m_nMaterialState[2] = 1 ;
		m_nMaterialState[3] = 1 ;
		m_nMaterialState[4] = 1 ;
		m_nMaterialState[5] = 1 ;
		break ;
	}
	for ( int i = 0; i < 6; i++ )
	{
		if ( m_nMaterialState[i] == 1 )
			m_pImgMaterial[i]->AddImageEffect ( "tgbg06", false, true ) ;
	}
}

void CDlgEudemonOrb::ShowNeed()
{
	if ( m_pAlchemy == NULL )
		return ;
	int nDone = 0 ;
	int nEntry = 0 ;
	int nSum = 0 ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( m_nMaterialState[i] != 1 || nDone >= m_pAlchemy->nTotalAmount )
			continue ;
		ALCHEMY_ENTRY infoEntry = m_pAlchemy->setType[nEntry] ;
		if ( nDone >= infoEntry.nAmount + nSum )
		{
			nSum = infoEntry.nAmount + nSum ;
			nEntry++ ;
			infoEntry = m_pAlchemy->setType[nEntry] ;
		}
		m_infoNeed[i].bType = ( infoEntry.nKind == 2 ) ;
		m_infoNeed[i].nLevel = infoEntry.nType ;
		char szText[256] = "" ;
		if ( m_infoNeed[i].bType )
		{
			if ( infoEntry.nType == 0 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127765 ) ) ;
			else
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127767 ), m_infoNeed[i].nLevel ) ;
		}
		else
		{
			if ( infoEntry.nType == 0 )
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127766 ) ) ;
			else
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127768 ), m_infoNeed[i].nLevel ) ;
		}
		CMyShellApp::StringChange ( szText, 0 ) ;
		m_pStaMaterial[i]->EnableWindow ( true ) ;
		m_pStaMaterial[i]->SetWindowText ( szText ) ;
		nDone++ ;
	}
}

int CDlgEudemonOrb::GetMaterialAmount()
{
	int nAmount = 0 ;
	for ( int i = 0; i < 6; i++ )
	{
		if ( m_idMaterial[i] != 0 )
			nAmount++ ;
	}
	return nAmount ;
}

void CDlgEudemonOrb::ShowTip( int x, int y, const char* pszText )
{
	if ( pszText == NULL )
		return ;
	std::vector<std::string> setLine ;
	{
		std::string strText ( pszText ) ;
		::SplitText ( strText, setLine ) ;
	}
	int nHeight = setLine.size () * 15 + 20 ;
	int nPosY = y - nHeight ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
		if ( pFrame != NULL )
		{
			CRect rcSrc ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
			pAni->ShowEx ( 0, x, nPosY, rcSrc, 250, nHeight ) ;
		}
	}
	x += 3 ;
	nPosY += 10 ;
	for ( UINT i = 0; i < setLine.size (); i++ )
	{
		CMyBitmap::ShowString ( x, nPosY, 0xffffffff, setLine[i].c_str () ) ;
		nPosY += 15 ;
	}
}

int CDlgEudemonOrb::GetNeedLevel( int nIndex )
{
	if ( nIndex < 0 || nIndex >= 6 )
		return 0 ;
	return m_infoNeed[nIndex].nLevel ;
}

BOOL CDlgEudemonOrb::GetNeedType( int nIndex )
{
	if ( nIndex < 0 || nIndex >= 6 )
		return 0 ;
	return m_infoNeed[nIndex].bType ;
}

void CDlgEudemonOrb::OnTimer(UINT nIDEvent)
{
	if ( m_dwCallTime > 0 )
	{
		if ( g_objHero.GetPetByItemID ( m_idCall ) )
		{
			this->SetItem ( m_idCall, -1 ) ;
			::KillTimer ( m_hWnd, 1 ) ;
		}
		if ( TimeGet () - m_dwCallTime > 2000 )
		{
			m_dwCallTime = 0 ;
			::KillTimer ( m_hWnd, 1 ) ;
		}
	}
	CMyDialog::OnTimer(nIDEvent);
}

void CDlgEudemonOrb::OnBtnCancel()
{
	this->EnableWindow(false);
}

void CDlgEudemonOrb::OnBtnClose()
{
	this->EnableWindow(false);
}
