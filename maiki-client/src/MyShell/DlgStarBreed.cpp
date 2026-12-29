#include "stdafx.h"
#include "myshell.h"
#include "DlgStarBreed.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "3DGameMap.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	STARBREED_STAR_TYPE		= 1071980 ;

CDlgStarBreed::CDlgStarBreed(CWnd* pParent )
	: CMyDialog(CDlgStarBreed::IDD, pParent)
{
	for ( int i = 0 ; i < 5 ; i++ )
		m_dwColor[i] = strtol ( GameDataSetQuery()->GetStr ( 127545 + i ), NULL, 16 ) ;
	m_nData0F8 = strtol ( GameDataSetQuery()->GetStr ( 127550 ), NULL, 10 ) ;
	m_nAnimX = 0 ;
	m_nAnimCurX = 0 ;
	m_nAnimY = 0 ;
	m_dwAnimBegin = 0 ;
	m_bAnim = false ;
	m_nProgress21 = 0 ;
	m_nProgress20 = 0 ;
	m_nAverage = 0 ;
	m_nShow21 = 0 ;
	m_nShow20 = 0 ;
	m_nAdd21 = 0 ;
	m_nAdd20 = 0 ;
	m_bAdd21 = false ;
	m_bAdd20 = false ;
	m_fStep21 = 0 ;
	m_fStep20 = 0 ;
	m_fStep138 = 0 ;
	m_dwData1D8 = 0 ;
	m_idPetItem = 0 ;
	m_nMode = 0 ;
	m_dwTextBegin = 0 ;
	m_dwData1E4 = 0 ;
	m_bOffer = false ;
	m_bShowPet = false ;
	m_nStarDelay = atoi ( GameDataSetQuery()->GetStr ( 127648 ) ) ;
	m_nTakeEffect = atoi ( GameDataSetQuery()->GetStr ( 127649 ) ) ;
	m_nTakeDelay = atoi ( GameDataSetQuery()->GetStr ( 127689 ) ) ;
	for ( int j = 0 ; j < STARBREED_STARS ; j++ )
		m_dwStarBegin[j] = 0 ;
	m_dwHeadBegin = 0 ;
	m_dwShowBegin = 0 ;
	m_dwTakeBegin = 0 ;
	m_dwTakeEnd = 0 ;
	m_nStar = 0 ;
}


void CDlgStarBreed::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3232, m_StaAdd);
	DDX_Control(pDX, 3233, m_ImgRole);
	DDX_Control(pDX, 3253, m_ImgStar5);
	DDX_Control(pDX, 3252, m_ImgStar4);
	DDX_Control(pDX, 3249, m_ImgStar3);
	DDX_Control(pDX, 3248, m_ImgStar2);
	DDX_Control(pDX, 3247, m_ImgStar1);
	DDX_Control(pDX, 3244, m_ImgHead);
	DDX_Control(pDX, 3242, m_Sta21);
	DDX_Control(pDX, 3243, m_Sta20);
	DDX_Control(pDX, 1523, m_Prg21);
	DDX_Control(pDX, 1524, m_Prg20);
	DDX_Control(pDX, 3251, m_StaPay);
	DDX_Control(pDX, 3250, m_BtnPay);
	DDX_Control(pDX, 3238, m_BtnHelp);
	DDX_Control(pDX, 3239, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgStarBreed, CMyDialog)
	ON_BN_CLICKED(3250, OnBtnPay)
	ON_BN_CLICKED(3239, OnBtnClose)
	ON_BN_CLICKED(3244, OnImgHead)
END_MESSAGE_MAP()

BOOL CDlgStarBreed::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_ImgStar5.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgStar4.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgStar3.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgStar2.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgStar1.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_ImgHead.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_pImgStar[0] = &m_ImgStar1 ;
	m_pImgStar[1] = &m_ImgStar2 ;
	m_pImgStar[2] = &m_ImgStar3 ;
	m_pImgStar[3] = &m_ImgStar4 ;
	m_pImgStar[4] = &m_ImgStar5 ;
	m_ImgRole.Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
	m_Sta21.Init ( rect.left, rect.top ) ;
	m_Sta20.Init ( rect.left, rect.top ) ;
	m_Prg21.Init ( rect.left, rect.top, "con-jindu", 0, 100, 10 ) ;
	m_Prg20.Init ( rect.left, rect.top, "con-jindu", 0, 100, 10 ) ;
	m_StaPay.Init ( rect.left, rect.top ) ;
	m_StaAdd.Init ( rect.left, rect.top, 2 ) ;
	m_StaAdd.SetFontColor ( 0xFFFF00 ) ;
	m_StaAdd.SetFontSize ( 14, 28 ) ;
	m_StaAdd.SetStaticPosType ( 1 ) ;
	m_BtnPay.Init ( rect.left, rect.top, "con-but-pay", 0, 0, "NULL", 2 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "con-help" ) ;
	m_BtnClose.Init ( rect.left, rect.top, "con-close" ) ;

	CRect rc ;
	::GetWindowRect ( m_Prg21.m_hWnd, rc ) ;
	m_fStep21 = ( float )( ( rc.right - rc.left ) * 0.01 ) ;
	::GetWindowRect ( m_Prg20.m_hWnd, rc ) ;
	m_nShow20 = m_nProgress20 ;
	m_nShow21 = m_nProgress21 ;
	m_fStep138 = m_fStep20 = ( float )( ( rc.right - rc.left ) * 0.01 ) ;

	m_strBg = "con-controldialog";
	return TRUE;
}

BOOL CDlgStarBreed::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;

	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni != NULL )
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	if ( m_StaPay.CWnd::IsWindowEnabled () )
		m_StaPay.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Prg21.CWnd::IsWindowEnabled () )
		m_Prg21.Show ( m_Pnt.x, m_Pnt.y, m_nShow21, m_nShow21, 255, false ) ;
	if ( m_Prg20.CWnd::IsWindowEnabled () )
		m_Prg20.Show ( m_Pnt.x, m_Pnt.y, m_nShow20, m_nShow20, 255, false ) ;
	m_nAverage = ( m_nShow20 + m_nShow21 ) / 2 ;
	if ( m_Sta21.CWnd::IsWindowEnabled () )
		m_Sta21.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta20.CWnd::IsWindowEnabled () )
		m_Sta20.Show ( m_Pnt.x, m_Pnt.y ) ;

	CRect rect ;
	if ( m_Sta21.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_Sta21.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127523 ), m_nShow21 ) ;
		::ShowColorText ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, szText, NULL, 0, 0 ) ;
	}
	if ( m_Sta20.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_Sta20.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127524 ), m_nShow20 ) ;
		::ShowColorText ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, szText, NULL, 0, 0 ) ;
	}

	for ( int i = 0 ; i < STARBREED_STARS ; i++ )
	{
		if ( m_dwStarBegin[i] > 0 && ::TimeGet () - m_dwStarBegin[i] > ( DWORD )m_nStarDelay )
		{
			if ( m_pImgStar[i] )
				m_pImgStar[i]->InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
			m_dwStarBegin[i] = 0 ;
		}
	}
	if ( m_dwHeadBegin > 0 && ::TimeGet () - m_dwHeadBegin > ( DWORD )m_nStarDelay )
	{
		m_ImgHead.InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
		m_dwHeadBegin = 0 ;
	}
	if ( m_dwTakeBegin > 0 && ::TimeGet () - m_dwTakeBegin > ( DWORD )m_nTakeEffect )
	{
		FeatureHubQuery ()->SetData1A4 ( 0 ) ;
		FeatureHubQuery ()->SetData1A0 ( 0 ) ;
		this->Refresh () ;
		m_dwTakeBegin = 0 ;
		m_dwTakeEnd = ::TimeGet () ;
	}
	if ( m_dwTakeEnd > 0 && ::TimeGet () - m_dwTakeEnd > ( DWORD )m_nTakeDelay )
	{
		m_bShowPet = false ;
		::PostCmd ( CMD_NORMAL + 197, 127688 ) ;
		m_dwTakeEnd = 0 ;
	}

	if ( m_ImgHead.CWnd::IsWindowEnabled () )
		m_ImgHead.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgStar1.CWnd::IsWindowEnabled () )
		m_ImgStar1.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgStar2.CWnd::IsWindowEnabled () )
		m_ImgStar2.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgStar3.CWnd::IsWindowEnabled () )
		m_ImgStar3.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgStar4.CWnd::IsWindowEnabled () )
		m_ImgStar4.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ImgStar5.CWnd::IsWindowEnabled () )
		m_ImgStar5.Show ( m_Pnt.x, m_Pnt.y ) ;

	if ( m_bShowPet )
	{
		::GetWindowRect ( m_ImgRole.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		CMyPos posRole = { m_Pnt.x + rect.left, m_Pnt.y + rect.top } ;
		m_SimpleRole.ShowPet ( 1980, posRole, 0, 0, 0, 1.0f ) ;
	}
	else if ( m_dwShowBegin > 0 && ::TimeGet () - m_dwShowBegin > 1000 )
	{
		m_bShowPet = true ;
		m_dwShowBegin = 0 ;
	}
	if ( m_ImgRole.CWnd::IsWindowEnabled () )
		m_ImgRole.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnPay.CWnd::IsWindowEnabled () )
		m_BtnPay.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnHelp.CWnd::IsWindowEnabled () )
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnClose.CWnd::IsWindowEnabled () )
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_objEffect.Process () ;
	if ( m_bAnim )
		this->ShowAnim ( m_nAnimX, m_nAnimY, m_nMode, 50 ) ;
	if ( m_dwTextBegin > 0 )
	{
		if ( ::TimeGet () - m_dwTextBegin < 1600 )
		{
			if ( m_StaAdd.CWnd::IsWindowEnabled () )
				m_StaAdd.Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else
			m_dwTextBegin = 0 ;
	}

	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( m_Prg21.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_Prg21.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( GameDataSetQuery()->GetStr ( 127529 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, m_dwColor[3], 0 ) ;
		}
	}
	if ( m_Prg20.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_Prg20.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( GameDataSetQuery()->GetStr ( 127530 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, m_dwColor[3], 0 ) ;
		}
	}
	for ( int k = 0 ; k < STARBREED_STARS ; k++ )
	{
		if ( m_pImgStar[k] && m_pImgStar[k]->CWnd::IsWindowEnabled () )
		{
			::GetWindowRect ( m_pImgStar[k]->m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				this->ScreenToClient ( rect ) ;
				::ShowTipText ( GameDataSetQuery()->GetStr ( 127530 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, m_dwColor[3], 0 ) ;
			}
		}
	}
	if ( m_ImgHead.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_ImgHead.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) )
		{
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( GameDataSetQuery()->GetStr ( 127529 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, m_dwColor[3], 0 ) ;
		}
	}
	if ( m_BtnPay.CWnd::IsWindowEnabled () )
	{
		::GetWindowRect ( m_BtnPay.m_hWnd, rect ) ;
		if ( ::PtInRect ( rect, pt ) && strcmp ( m_BtnPay.m_pszImage, "con-draw-25st" ) == 0 )
		{
			this->ScreenToClient ( rect ) ;
			::ShowTipText ( GameDataSetQuery()->GetStr ( 127543 ), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, m_dwColor[3], 0 ) ;
		}
	}
	return true ;
}

void CDlgStarBreed::ClearAll()
{
	m_dwTextBegin = 0 ;
	m_dwData1E4 = 0 ;
	if ( !m_bCreated )
		return ;
	m_ImgStar1.RemoveImage () ;
	m_ImgStar2.RemoveImage () ;
	m_ImgStar3.RemoveImage () ;
	m_ImgStar4.RemoveImage () ;
	m_ImgStar5.RemoveImage () ;
	m_ImgHead.RemoveImage () ;
	m_Sta21.SetWindowText ( "" ) ;
	m_Sta20.SetWindowText ( "" ) ;
	m_StaPay.SetWindowText ( "" ) ;
	m_BtnPay.EnableWindow ( false ) ;
	m_StaAdd.EnableWindow ( false ) ;
}

void CDlgStarBreed::Reset()
{
	this->Refresh () ;
}

void CDlgStarBreed::Refresh()
{
	if ( !m_bCreated )
		return ;
	if ( g_objHero.GetLev () < 100 )
		this->EnableWindow ( false ) ;
	this->ClearAll () ;
	m_dwShowBegin = 0 ;
	m_dwHeadBegin = 0 ;
	for ( int i = 0 ; i < STARBREED_STARS ; i++ )
		m_dwStarBegin[i] = 0 ;
	m_nProgress21 = FeatureHubQuery ()->GetData1A4 () ;
	m_nProgress20 = FeatureHubQuery ()->GetData1A0 () ;
	m_nShow21 = m_nProgress21 ;
	m_nShow20 = m_nProgress20 ;
	this->UpdateBars () ;
	this->SetStars ( m_nShow20 ) ;
	if ( m_nProgress21 == 100 )
		m_ImgHead.InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
	m_nAverage = ( m_nProgress21 + m_nProgress20 ) / 2 ;
	if ( m_nAverage == 100 )
	{
		m_bShowPet = true ;
		m_ImgHead.AddImageEffect ( "showhead", true, false ) ;
		for ( int j = 0 ; j < STARBREED_STARS ; j++ )
		{
			if ( m_pImgStar[j] )
				m_pImgStar[j]->AddImageEffect ( "showhead", true, false ) ;
		}
	}
	m_ImgRole.AddImageEffect ( "interspaceshine", true, false ) ;
}

void CDlgStarBreed::UpdatePay()
{
	if ( m_nProgress20 >= 85 && m_nProgress20 < 100 )
	{
		DWORD dwCost = ( 100 - m_nProgress20 ) * 15 ;
		if ( g_objHero.GetEmoney () > dwCost )
			m_StaPay.SetFontColor ( m_dwColor[0] ) ;
		else
			m_StaPay.SetFontColor ( m_dwColor[4] ) ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127541 ), ( 100 - m_nProgress20 ) * 15 ) ;
		m_StaPay.SetWindowText ( szText ) ;
		m_BtnPay.ChangeImage ( "con-but-pay" ) ;
		m_BtnPay.EnableWindow ( true ) ;
		m_StaPay.EnableWindow ( true ) ;
	}
	else if ( m_nProgress20 == 100 && m_nProgress21 == 100 )
	{
		m_StaPay.SetFontColor ( m_dwColor[0] ) ;
		m_StaPay.SetWindowText ( GameDataSetQuery()->GetStr ( 127542 ) ) ;
		m_BtnPay.ChangeImage ( "con-draw-25st" ) ;
		m_BtnPay.EnableWindow ( true ) ;
		m_StaPay.EnableWindow ( true ) ;
	}
	else
	{
		m_StaPay.SetWindowText ( GameDataSetQuery()->GetStr ( 127647 ) ) ;
		m_StaPay.EnableWindow ( true ) ;
		m_BtnPay.EnableWindow ( false ) ;
		m_StaPay.EnableWindow ( true ) ;
	}
}

LRESULT CDlgStarBreed::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			this->UpdateBars () ;
			m_dwData1E4 = 0 ;
			m_dwTextBegin = 0 ;
			m_objEffect.Clear () ;
			m_nMode = 0 ;
			m_dwAnimBegin = 0 ;
			m_bAnim = false ;
			m_dwShowBegin = 0 ;
			m_dwHeadBegin = 0 ;
			m_SimpleRole.Reset () ;
			m_bShowPet = false ;
		}
		else
			this->Reset () ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgStarBreed::OnImgHead()
{
	if ( !g_bPickUp )
		return ;
	m_nMode = STARBREED_MODE_21 ;
	if ( m_bAdd20 )
	{
		int nProgress = m_nAdd20 + m_nProgress20 ;
		m_bAdd20 = false ;
		m_nShow20 = nProgress ;
		m_nProgress20 = nProgress ;
		this->SetStars ( nProgress ) ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x13, 217 ) ;
}

void CDlgStarBreed::SetPet( OBJID idItem )
{
	m_idPetItem = idItem ;
	CPet* pPet = g_objHero.GetPetByItem ( idItem, 0 ) ;
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	if ( !pPet || !pItem || !pPet->IsMyPet () )
		return ;
	if ( pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127611 ) ;
		return ;
	}
	if ( pItem->QueryEudemonInfo () )
	{
		if ( pItem->QueryEudemonInfo ()->m_usData2E4[7] & 8 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127612 ) ;
			return ;
		}
		if ( pItem->QueryEudemonInfo () && ( pItem->QueryEudemonInfo ()->m_usData2E4[7] & 2 ) )
		{
			::PostCmd ( CMD_NORMAL + 197, 127615 ) ;
			return ;
		}
	}
	if ( pItem->GetData28 () )
	{
		::PostCmd ( CMD_NORMAL + 197, 127613 ) ;
		return ;
	}
	if ( CounsellorQuery ()->GetActive ( pItem->GetID () ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127614 ) ;
		return ;
	}
	int nStar = ( int )( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData2B0 : 0 ) / 100 ;
	this->SetStar ( nStar ) ;
	bool bBase = ( pItem->GetTypeID () / 10 == 107198 || pItem->GetTypeID () / 10 == 107998 ) ;
	int nLevel = pItem->GetAmountLimit () ;
	if ( m_nMode == STARBREED_MODE_20 )
	{
		if ( m_nProgress20 >= 100 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127532 ) ;
			return ;
		}
		if ( nStar >= 25 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127534 ) ;
			return ;
		}
		if ( nStar >= 20 && nLevel >= 80 && bBase )
		{
			if ( m_nProgress21 < 100 && nStar > 20 )
			{
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 656, 2021 ) ;
				return ;
			}
			if ( m_nProgress20 >= 85 )
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 658, m_nProgress20 + 1000 ) ;
			else
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 656, 20 ) ;
			return ;
		}
		::PostCmd ( CMD_NORMAL + 197, 127533 ) ;
		return ;
	}
	if ( m_nMode == STARBREED_MODE_21 )
	{
		if ( m_nProgress20 < 100 && nStar == 20 && nLevel >= 80 && bBase )
		{
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 656, 2120 ) ;
			return ;
		}
		if ( m_nProgress21 >= 100 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127536 ) ;
			return ;
		}
		if ( nStar >= 25 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127534 ) ;
			return ;
		}
		if ( nStar >= 21 && nLevel >= 80 && bBase )
		{
			::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 656, 21 ) ;
			return ;
		}
		::PostCmd ( CMD_NORMAL + 197, 127537 ) ;
	}
}

void CDlgStarBreed::AddProgress( int nMode, int nAmount )
{
	if ( nMode == STARBREED_MODE_21 )
	{
		int nAdd = nAmount ;
		if ( m_nProgress21 + nAdd > 100 )
			nAdd = 100 - m_nProgress21 ;
		m_dwAnimBegin = ::TimeGet () ;
		m_bAnim = true ;
		m_nAdd21 = nAdd ;
		m_nMode = STARBREED_MODE_21 ;
		CRect rect ;
		::GetWindowRect ( m_Prg21.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		m_nAnimX = ( int )( m_nProgress21 * m_fStep21 + ( m_ptWnd.x + rect.left ) ) ;
		m_nAnimY = m_ptWnd.y + rect.top ;
		m_ImgHead.AddImageEffect ( "interspaceshine1", true, false ) ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127620 ), nAdd ) ;
		m_StaAdd.SetWindowText ( szText ) ;
	}
	else if ( nMode == STARBREED_MODE_20 )
	{
		int nAdd = nAmount ;
		if ( m_nProgress20 + nAdd > 100 )
			nAdd = 100 - m_nProgress20 ;
		m_dwAnimBegin = ::TimeGet () ;
		m_bAnim = true ;
		m_nAdd20 = nAdd ;
		m_nMode = STARBREED_MODE_20 ;
		CRect rect ;
		::GetWindowRect ( m_Prg20.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		m_nAnimX = ( int )( ( m_ptWnd.x + rect.left ) + m_nProgress20 * m_fStep20 ) ;
		m_nAnimY = m_ptWnd.y + rect.top ;
		char szText[256] = "" ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127620 ), nAdd ) ;
		m_StaAdd.SetWindowText ( szText ) ;
	}
}

void CDlgStarBreed::OnBtnPay()
{
	this->UpdateBars () ;
	if ( m_nAverage == 100 )
	{
		int nLimit = g_objHero.GetPackageLimit ( 0 ) ;
		if ( g_objHero.GetItemAmount ( 0 ) >= nLimit )
		{
			::PostCmd ( CMD_NORMAL + 197, 127570 ) ;
			return ;
		}
		FeatureHubQuery ()->SendMsg1035Act8 () ;
		return ;
	}
	if ( g_objHero.GetEmoney () < ( DWORD )( 1500 - m_nProgress20 * 15 ) )
	{
		::PostCmd ( CMD_NORMAL + 197, 127621 ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 657, m_nProgress20 ) ;
}

void CDlgStarBreed::OnBtnClose()
{
	this->EnableWindow(false);
}

BOOL CDlgStarBreed::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0 ; i < STARBREED_STARS ; i++ )
		{
			if ( m_pImgStar[i] && m_pImgStar[i]->CWnd::IsWindowEnabled () && m_pImgStar[i]->IsMouseFocus () )
				this->OnSelect20 () ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgStarBreed::UpdateBars()
{
	int nProgress = m_nProgress21 ;
	if ( m_nProgress21 != m_nShow21 || m_nAdd21 > 0 )
	{
		nProgress = m_nProgress21 + m_nAdd21 ;
		if ( nProgress >= 100 )
			nProgress = 100 ;
		m_nShow21 = nProgress ;
		m_nProgress21 = nProgress ;
		if ( nProgress == 100 )
			m_ImgHead.InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
	}
	nProgress = m_nProgress20 ;
	if ( m_nProgress20 != m_nShow20 || m_nAdd20 > 0 )
	{
		nProgress = m_nProgress20 + m_nAdd20 ;
		if ( nProgress >= 100 )
			nProgress = 100 ;
		m_nShow20 = nProgress ;
		m_nProgress20 = nProgress ;
	}
	m_nAverage = ( m_nProgress21 + m_nProgress20 ) / 2 ;
	m_ImgHead.DelImageEffect ( "", 0 ) ;
	m_bAdd21 = false ;
	m_nAdd21 = 0 ;
	m_bAdd20 = false ;
	m_nAdd20 = 0 ;
	for ( int i = 0 ; i < STARBREED_STARS ; i++ )
	{
		m_pImgStar[i]->DelImageEffect ( "interspaceshine1", 0 ) ;
		if ( i < m_nProgress20 / 20 )
			m_pImgStar[i]->InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
	}
	this->UpdatePay () ;
}

int CDlgStarBreed::GetProgress20( bool bAdd )
{
	if ( bAdd && m_nAdd20 )
		return m_nProgress20 + m_nAdd20 ;
	return m_nProgress20 ;
}

void CDlgStarBreed::SetOffer( bool bOffer )
{
	m_bOffer = bOffer ;
}

void CDlgStarBreed::OnSelect20()
{
	if ( !g_bPickUp )
		return ;
	m_nMode = STARBREED_MODE_20 ;
	if ( m_bAdd21 )
	{
		int nProgress = m_nAdd21 + m_nProgress21 ;
		m_bAdd21 = false ;
		m_nShow21 = nProgress ;
		m_nProgress21 = nProgress ;
		m_ImgHead.DelImageEffect ( "", 0 ) ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x13, 217 ) ;
}

void CDlgStarBreed::SetStars( int nProgress )
{
	int nStars = nProgress / 20 ;
	if ( nStars > 5 || nStars < 0 )
		return ;
	for ( int i = 0 ; i < STARBREED_STARS ; i++ )
	{
		if ( m_pImgStar[i] )
		{
			m_pImgStar[i]->DelImageEffect ( "", 0 ) ;
			m_pImgStar[i]->RemoveImage () ;
		}
	}
	for ( int j = 0 ; j < nStars ; j++ )
	{
		if ( m_pImgStar[j] )
			m_pImgStar[j]->InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
	}
}

void CDlgStarBreed::ShowStarEffect( int nProgress )
{
	int nStar = ( nProgress - 1 ) / 20 ;
	if ( nStar > 5 || nStar < 0 )
		return ;
	for ( int i = 0 ; i <= nStar && i < STARBREED_STARS ; i++ )
	{
		if ( i != nStar )
			continue ;
		if ( nProgress > 0 && nProgress % 20 == 0 )
		{
			if ( m_dwStarBegin[i] == 0 && m_pImgStar[i]->GetImageTypeID () == 0 )
			{
				m_dwStarBegin[i] = ::TimeGet () ;
				for ( int j = 0 ; j < STARBREED_STARS ; j++ )
				{
					m_pImgStar[j]->DelImageEffect ( "", 0 ) ;
					if ( j < i )
						m_pImgStar[i]->InsertImage ( NULL, 0, STARBREED_STAR_TYPE, true, 0xFF ) ;
				}
				m_pImgStar[i]->AddImageEffect ( "achievenohead", false, true ) ;
			}
		}
		else if ( !m_pImgStar[i]->TestImageEffect ( "interspaceshine1" ) )
			m_pImgStar[i]->AddImageEffect ( "interspaceshine1", true, false ) ;
	}
}

void CDlgStarBreed::ShowAnim( int nX, int nY, int nMode, DWORD dwStep )
{
	if ( !m_bAnim )
		return ;
	int nAdd ;
	if ( nMode == STARBREED_MODE_21 )
	{
		nAdd = m_nAdd21 ;
		if ( nAdd + m_nProgress21 > 100 )
			nAdd = 100 - m_nProgress21 ;
		m_bAdd21 = true ;
	}
	else if ( nMode == STARBREED_MODE_20 )
	{
		nAdd = m_nAdd20 ;
		if ( nAdd + m_nProgress20 > 100 )
			nAdd = 100 - m_nProgress20 ;
		m_bAdd20 = true ;
	}
	else
		return ;
	int nFrame = ( ::TimeGet () - m_dwAnimBegin ) / dwStep ;
	if ( nFrame < 0 )
		return ;
	int x = nX ;
	int nWorldX, nWorldY, nBgX, nBgY ;
	if ( nFrame == nAdd )
	{
		if ( nMode == STARBREED_MODE_21 )
		{
			x = ( int )( nAdd * m_fStep21 + nX ) ;
			m_nAnimCurX = x ;
			m_nShow21 = m_nProgress21 + nAdd ;
		}
		else if ( nMode == STARBREED_MODE_20 )
		{
			x = ( int )( nAdd * m_fStep20 + nX ) ;
			m_nAnimCurX = x ;
			m_nShow20 = m_nProgress20 + nAdd ;
		}
		g_objGameMap.Screen2World ( x, nY, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		m_objEffect.DeleteByName ( "harvest" ) ;
	}
	else if ( nFrame > nAdd )
	{
		m_bAnim = false ;
		m_dwAnimBegin = 0 ;
		m_objEffect.DeleteByName ( "harvest" ) ;
		this->UpdateBars () ;
		x = 0 ;
		if ( nMode == STARBREED_MODE_21 )
		{
			m_bAdd21 = false ;
			x = ( int )( nAdd * m_fStep21 + nX ) ;
			if ( m_nProgress21 == 100 )
			{
				m_dwHeadBegin = ::TimeGet () ;
				m_ImgHead.DelImageEffect ( "", 0 ) ;
				m_ImgHead.AddImageEffect ( "achievenohead", false, true ) ;
			}
		}
		else if ( nMode == STARBREED_MODE_20 )
		{
			m_bAdd20 = false ;
			x = ( int )( nAdd * m_fStep21 + nX ) ;
			if ( m_bOffer )
			{
				m_ImgStar1.AddImageEffect ( "offer", false, true ) ;
				m_bOffer = false ;
			}
			if ( m_nProgress20 >= 85 )
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 658, m_nProgress20 + 2000 ) ;
		}
		m_StaAdd.EnableWindow ( true ) ;
		CRect rect ;
		::GetWindowRect ( m_StaAdd.m_hWnd, rect ) ;
		this->ScreenToClient ( rect ) ;
		m_StaAdd.MoveWindow ( x - m_Pnt.x, rect.top - m_Pnt.y - rect.bottom + nY, rect.right - rect.left, rect.bottom - rect.top, true ) ;
		m_dwTextBegin = ::TimeGet () ;
	}
	else
	{
		if ( nMode == STARBREED_MODE_21 )
		{
			x = ( int )( nFrame * m_fStep21 + nX ) ;
			m_nShow21 = m_nProgress21 + nFrame ;
		}
		else if ( nMode == STARBREED_MODE_20 )
		{
			x = ( int )( nFrame * m_fStep20 + nX ) ;
			m_nShow20 = m_nProgress20 + nFrame ;
		}
		g_objGameMap.Screen2World ( x, nY, nWorldX, nWorldY ) ;
		g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
		if ( !m_objEffect.TestEffect ( "planspark" ) )
			m_objEffect.Add ( "planspark", 0, 0, 0, false ) ;
		m_objEffect.Show ( nBgX, nBgY, "planspark" ) ;
	}
	if ( nMode == STARBREED_MODE_20 && nFrame <= nAdd )
		this->ShowStarEffect ( m_nShow20 ) ;
	if ( ( m_nProgress20 + m_nProgress21 ) / 2 == 100 )
	{
		for ( int i = 0 ; i < STARBREED_STARS ; i++ )
		{
			if ( m_pImgStar[i] )
				m_pImgStar[i]->AddImageEffect ( "showhead", true, false ) ;
		}
		m_ImgHead.AddImageEffect ( "showhead", true, false ) ;
		m_dwShowBegin = ::TimeGet () ;
	}
}

void CDlgStarBreed::TakePet()
{
	m_ImgRole.AddImageEffect ( "takepet", false, true ) ;
	m_dwTakeBegin = ::TimeGet () ;
}

void CDlgStarBreed::SetStar( int nStar )
{
	m_nStar = nStar ;
}
