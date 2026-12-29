#include "stdafx.h"
#include "myshell.h"
#include "DlgQueryCount.h"
#include "Hero.h"
#include "MonsterFace.h"
#include "3DRoleDataEx.h"
#include "Shop.h"
#include "ND_Bitmap.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgQueryCount::CDlgQueryCount(CWnd* pParent )
	: CMyDialog(CDlgQueryCount::IDD, pParent)
{
	m_btCountType = 0 ;
	m_btPage = 1 ;
}


void CDlgQueryCount::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2244, m_StaSpecial5);
	DDX_Control(pDX, 2243, m_StaKill4);
	DDX_Control(pDX, 2242, m_StaStarEvolveTitle);
	DDX_Control(pDX, 2241, m_StaFace4);
	DDX_Control(pDX, 2240, m_StaSpecial4);
	DDX_Control(pDX, 2239, m_StaKill3);
	DDX_Control(pDX, 2238, m_StaAberranceTitle);
	DDX_Control(pDX, 2237, m_StaFace3);
	DDX_Control(pDX, 2236, m_StaSpecial3);
	DDX_Control(pDX, 2235, m_StaKill2);
	DDX_Control(pDX, 2234, m_StaComposeTitle);
	DDX_Control(pDX, 2233, m_StaFace2);
	DDX_Control(pDX, 2232, m_StaSpecial2);
	DDX_Control(pDX, 2231, m_StaKill1);
	DDX_Control(pDX, 2230, m_StaEvolveTitle);
	DDX_Control(pDX, 2229, m_StaFace1);
	DDX_Control(pDX, 2228, m_StaSpecial1);
	DDX_Control(pDX, 2227, m_StaHatchTitle);
	DDX_Control(pDX, 2226, m_StaCatalogTitle);
	DDX_Control(pDX, 2225, m_StaKillTotal);
	DDX_Control(pDX, 2224, m_StaKillTitle);
	DDX_Control(pDX, 1067, m_ImgFace4);
	DDX_Control(pDX, 1066, m_ImgFace3);
	DDX_Control(pDX, 1065, m_ImgFace2);
	DDX_Control(pDX, 1064, m_ImgFace1);
	DDX_Control(pDX, 1063, m_ImgHint);
	DDX_Control(pDX, 1062, m_ChkCountType02);
	DDX_Control(pDX, 1061, m_ChkCountType01);
	DDX_Control(pDX, 1060, m_SliPage);
	DDX_Control(pDX, 1059, m_BtnPageDown);
	DDX_Control(pDX, 1058, m_BtnPageUp);
}


BEGIN_MESSAGE_MAP(CDlgQueryCount, CMyDialog)
	ON_BN_CLICKED(1059, OnBtnPageDown)
	ON_BN_CLICKED(1058, OnBtnPageUp)
	ON_BN_CLICKED(1061, OnChkCountType01)
	ON_BN_CLICKED(1062, OnChkCountType02)
END_MESSAGE_MAP()

LRESULT CDlgQueryCount::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam && m_btPage == 1 )
	{
		m_btCountType = 0 ;
		m_btPage = 1 ;
		m_ChkCountType02.SetCheckValue ( 0 ) ;
		m_ChkCountType01.SetCheckValue ( 1 ) ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgQueryCount::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 0 ;
	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_ChkCountType01.Init(rect.left, rect.top, "CountType01", 2);
	m_ChkCountType02.Init(rect.left, rect.top, "CountType02", 2);
	m_ImgHint.Init(rect.left, rect.top);
	m_BtnPageUp.Init(rect.left, rect.top, "PublicBtnPageU");
	m_BtnPageDown.Init(rect.left, rect.top, "PublicBtnPageD");

	m_SliPage.Init(rect.left, rect.top, "PublicBtnDrag", 1, "PublicPageSash02");
	m_SliPage.SetOffset(3, 12);
	CRect rcSlider;
	::GetWindowRect(m_SliPage.m_hWnd, rcSlider);
	m_SliPage.SetSliderWidth(rcSlider.bottom - rcSlider.top - 24);
	m_SliPage.SetMaxValue(100);

	m_StaCatalogTitle.Init(rect.left, rect.top, 3);
	m_StaCatalogTitle.SetFontType(2);
	m_StaCatalogTitle.SetStaticPosType(0);
	m_StaKill4.Init(rect.left, rect.top, 3);
	m_StaKill4.SetFontType(2);
	m_StaKill4.SetStaticPosType(0);
	m_StaFace4.Init(rect.left, rect.top, 3);
	m_StaFace4.SetFontType(2);
	m_StaFace4.SetStaticPosType(0);
	m_StaKill3.Init(rect.left, rect.top, 3);
	m_StaKill3.SetFontType(2);
	m_StaKill3.SetStaticPosType(0);
	m_StaFace3.Init(rect.left, rect.top, 3);
	m_StaFace3.SetFontType(2);
	m_StaFace3.SetStaticPosType(0);
	m_StaKill2.Init(rect.left, rect.top, 3);
	m_StaKill2.SetFontType(2);
	m_StaKill2.SetStaticPosType(0);
	m_StaFace2.Init(rect.left, rect.top, 3);
	m_StaFace2.SetFontType(2);
	m_StaFace2.SetStaticPosType(0);
	m_StaKill1.Init(rect.left, rect.top, 3);
	m_StaKill1.SetFontType(2);
	m_StaKill1.SetStaticPosType(0);
	m_StaFace1.Init(rect.left, rect.top, 3);
	m_StaFace1.SetFontType(2);
	m_StaFace1.SetStaticPosType(0);
	m_StaKillTitle.Init(rect.left, rect.top, 3);
	m_StaKillTitle.SetFontType(2);
	m_StaKillTitle.SetStaticPosType(0);
	m_StaKillTotal.Init(rect.left, rect.top, 3);
	m_StaKillTotal.SetFontType(2);
	m_StaKillTotal.SetStaticPosType(0);
	m_StaHatchTitle.Init(rect.left, rect.top, 3);
	m_StaHatchTitle.SetFontType(2);
	m_StaHatchTitle.SetStaticPosType(0);
	m_StaSpecial1.Init(rect.left, rect.top, 3);
	m_StaSpecial1.SetFontType(2);
	m_StaSpecial1.SetStaticPosType(0);
	m_StaEvolveTitle.Init(rect.left, rect.top, 3);
	m_StaEvolveTitle.SetFontType(2);
	m_StaEvolveTitle.SetStaticPosType(0);
	m_StaSpecial2.Init(rect.left, rect.top, 3);
	m_StaSpecial2.SetFontType(2);
	m_StaSpecial2.SetStaticPosType(0);
	m_StaComposeTitle.Init(rect.left, rect.top, 3);
	m_StaComposeTitle.SetFontType(2);
	m_StaComposeTitle.SetStaticPosType(0);
	m_StaSpecial3.Init(rect.left, rect.top, 3);
	m_StaSpecial3.SetFontType(2);
	m_StaSpecial3.SetStaticPosType(0);
	m_StaAberranceTitle.Init(rect.left, rect.top, 3);
	m_StaAberranceTitle.SetFontType(2);
	m_StaAberranceTitle.SetStaticPosType(0);
	m_StaSpecial4.Init(rect.left, rect.top, 3);
	m_StaSpecial4.SetFontType(2);
	m_StaSpecial4.SetStaticPosType(0);
	m_StaStarEvolveTitle.Init(rect.left, rect.top, 3);
	m_StaStarEvolveTitle.SetFontType(2);
	m_StaStarEvolveTitle.SetStaticPosType(0);
	m_StaSpecial5.Init(rect.left, rect.top, 3);
	m_StaSpecial5.SetFontType(2);
	m_StaSpecial5.SetStaticPosType(0);

	m_StaComposeTitle.SetWindowText(GameDataSetQuery()->GetStr(129215));
	m_StaHatchTitle.SetWindowText(GameDataSetQuery()->GetStr(129216));
	m_StaStarEvolveTitle.SetWindowText(GameDataSetQuery()->GetStr(129217));
	m_StaEvolveTitle.SetWindowText(GameDataSetQuery()->GetStr(129218));
	m_StaAberranceTitle.SetWindowText(GameDataSetQuery()->GetStr(129219));

	m_ImgFace1.Init(rect.left, rect.top, ( char * )"", COMMON_IMAGE);
	m_ImgFace2.Init(rect.left, rect.top, ( char * )"", COMMON_IMAGE);
	m_ImgFace3.Init(rect.left, rect.top, ( char * )"", COMMON_IMAGE);
	m_ImgFace4.Init(rect.left, rect.top, ( char * )"", COMMON_IMAGE);
	return TRUE;
}

void CDlgQueryCount::Show ( int x, int y )
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	m_ChkCountType01.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ChkCountType02.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_SliPage.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnPageUp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnPageDown.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	int nOffsetX = rect.left ;
	int nOffsetY = rect.top ;
	::GetWindowRect ( m_ImgHint.m_hWnd, rect ) ;
	nOffsetX = rect.left - nOffsetX ;
	nOffsetY = rect.top - nOffsetY ;

	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicHintSash01", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, nOffsetX + x + m_Pnt.x, nOffsetY + y + m_Pnt.y, 0, 0 ) ;
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicHintSash02", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp )
		{
			int nHeight = pBmp->GetHeight () ;
			int nWidth = pBmp->GetWidth () ;
			RECT rcSrc = { 0, 0, nWidth, nHeight } ;
			pAni->ShowEx ( 0, nOffsetX + x + m_Pnt.x, nOffsetY + y + m_Pnt.y + 12, &rcSrc, pBmp->GetWidth (), 270, 0, 0 ) ;
		}
	}
	pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicHintSash03", EXIGENCE_IMMEDIATE ) ;
	if ( pAni )
		pAni->Show ( 0, nOffsetX + x + m_Pnt.x, nOffsetY + y + m_Pnt.y + 282, 0, 0 ) ;

	this->UpdateCount () ;

	if ( m_btCountType == 0 )
	{
		m_ImgFace1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgFace2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgFace3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgFace4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaCatalogTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKill4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaFace4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKill3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaFace3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKill2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaFace2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKill1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaFace1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKillTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaKillTotal.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
	{
		m_StaComposeTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaSpecial3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaHatchTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaSpecial1.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaEvolveTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaStarEvolveTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaSpecial5.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaSpecial2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaAberranceTitle.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_StaSpecial4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
}

void CDlgQueryCount::ClearCount ()
{
	if ( m_btCountType == 0 )
	{
		m_StaCatalogTitle.SetWindowText ( "" ) ;
		m_StaKill4.SetWindowText ( "" ) ;
		m_StaFace4.SetWindowText ( "" ) ;
		m_StaKill3.SetWindowText ( "" ) ;
		m_StaFace3.SetWindowText ( "" ) ;
		m_StaKill2.SetWindowText ( "" ) ;
		m_StaFace2.SetWindowText ( "" ) ;
		m_StaKill1.SetWindowText ( "" ) ;
		m_StaFace1.SetWindowText ( "" ) ;
		m_StaKillTitle.SetWindowText ( "" ) ;
		m_StaKillTotal.SetWindowText ( "" ) ;
		m_ImgFace1.RemoveImage () ;
		m_ImgFace2.RemoveImage () ;
		m_ImgFace3.RemoveImage () ;
		m_ImgFace4.RemoveImage () ;
	}
	else
	{
		m_StaSpecial3.SetWindowText ( "" ) ;
		m_StaSpecial1.SetWindowText ( "" ) ;
		m_StaSpecial5.SetWindowText ( "" ) ;
		m_StaSpecial2.SetWindowText ( "" ) ;
		m_StaSpecial4.SetWindowText ( "" ) ;
	}
}

void CDlgQueryCount::UpdateCount ()
{
	char szText[256] = "" ;
	if ( m_btCountType == 0 )
	{
		char szNum[64] = "" ;
		int nFirst = m_btPage * 4 - 4 ;
		m_StaKillTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129220 ) ) ;
		int nKill = ( g_objHero.QueryMonsterFace ()->GetCount ( 999999, FALSE ) == -1 ) ? 0 : g_objHero.QueryMonsterFace ()->GetCount ( 999999, FALSE ) ;
		sprintf ( szNum, "%d", nKill ) ;
		InsertComma ( szNum ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 129221 ), szNum ) ;
		m_StaKillTotal.SetWindowText ( szText ) ;
		m_StaCatalogTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129222 ) ) ;
		for ( int i = 0 ; i < 4 ; i++ )
		{
			OBJID idType = 0 ;
			int nCount = g_objHero.QueryMonsterFace ()->GetCountByIndex ( i + nFirst, &idType ) ;
			if ( nCount == -1 )
				continue ;
			const MonsterFaceInfo* pFace = RoleDataQueryEx()->GetMonsterFaceInfo ( idType ) ;
			if ( pFace == NULL )
				continue ;
			sprintf ( szNum, "%d", nCount ) ;
			InsertComma ( szNum ) ;
			sprintf ( szText, GameDataSetQuery()->GetStr ( 129221 ), szNum ) ;
			switch ( i )
			{
			case 0:
				m_StaKill1.SetWindowText ( szText ) ;
				m_StaFace1.SetWindowText ( pFace->strFace.c_str () ) ;
				m_ImgFace1.InsertImage ( ( char * )pFace->strAni.c_str (), 0, 0, 0, 0xFF ) ;
				break ;
			case 1:
				m_StaKill2.SetWindowText ( szText ) ;
				m_StaFace2.SetWindowText ( pFace->strFace.c_str () ) ;
				m_ImgFace2.InsertImage ( ( char * )pFace->strAni.c_str (), 0, 0, 0, 0xFF ) ;
				break ;
			case 2:
				m_StaKill3.SetWindowText ( szText ) ;
				m_StaFace3.SetWindowText ( pFace->strFace.c_str () ) ;
				m_ImgFace3.InsertImage ( ( char * )pFace->strAni.c_str (), 0, 0, 0, 0xFF ) ;
				break ;
			case 3:
				m_StaKill4.SetWindowText ( szText ) ;
				m_StaFace4.SetWindowText ( pFace->strFace.c_str () ) ;
				m_ImgFace4.InsertImage ( ( char * )pFace->strAni.c_str (), 0, 0, 0, 0xFF ) ;
				break ;
			}
		}
	}
	else
	{
		IMonsterFace* pMonsterFace = g_objHero.QueryMonsterFace () ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		USHORT usCount = pMonsterFace->GetSpecialCount () [0] ;
		sprintf ( szText, pDataSet->GetStr ( 129223 ), usCount ) ;
		InsertComma ( szText ) ;
		m_StaSpecial1.SetWindowText ( szText ) ;

		pMonsterFace = g_objHero.QueryMonsterFace () ;
		pDataSet = GameDataSetQuery () ;
		usCount = pMonsterFace->GetSpecialCount () [1] ;
		sprintf ( szText, pDataSet->GetStr ( 129223 ), usCount ) ;
		InsertComma ( szText ) ;
		m_StaSpecial2.SetWindowText ( szText ) ;

		pMonsterFace = g_objHero.QueryMonsterFace () ;
		pDataSet = GameDataSetQuery () ;
		usCount = pMonsterFace->GetSpecialCount () [2] ;
		sprintf ( szText, pDataSet->GetStr ( 129223 ), usCount ) ;
		InsertComma ( szText ) ;
		m_StaSpecial3.SetWindowText ( szText ) ;

		pMonsterFace = g_objHero.QueryMonsterFace () ;
		pDataSet = GameDataSetQuery () ;
		usCount = pMonsterFace->GetSpecialCount () [3] ;
		sprintf ( szText, pDataSet->GetStr ( 129223 ), usCount ) ;
		InsertComma ( szText ) ;
		m_StaSpecial4.SetWindowText ( szText ) ;

		pMonsterFace = g_objHero.QueryMonsterFace () ;
		pDataSet = GameDataSetQuery () ;
		usCount = pMonsterFace->GetSpecialCount () [4] ;
		sprintf ( szText, pDataSet->GetStr ( 129223 ), usCount ) ;
		InsertComma ( szText ) ;
		m_StaSpecial5.SetWindowText ( szText ) ;
	}
}

void CDlgQueryCount::Refresh ()
{
	this->ClearCount () ;
}

void CDlgQueryCount::SetPage ( BYTE btPage )
{
	m_btPage = btPage ;
}

void CDlgQueryCount::OnBtnPageDown()
{
	if ( m_btCountType != 0 || !m_ImgFace4.GetImageLoadState () )
		return ;
	if ( m_btPage * 4 + 4 < g_objHero.QueryMonsterFace ()->GetCountAmount () - 1 )
	{
		m_btPage++ ;
		this->Refresh () ;
		return ;
	}
	g_objHero.QueryMonsterFace ()->QuerySpecial ( false, ( USHORT )( m_btPage + 1 ) ) ;
}

void CDlgQueryCount::OnBtnPageUp()
{
	if ( m_btCountType == 0 && m_btPage > 1 )
	{
		m_btPage-- ;
		this->Refresh () ;
	}
}

void CDlgQueryCount::OnChkCountType01()
{
	if ( m_ChkCountType01.GetCheckValue () == 1 )
	{
		m_btCountType = 0 ;
		m_btPage = 1 ;
		m_ChkCountType02.SetCheckValue ( 0 ) ;
		this->Refresh () ;
	}
	else
		m_ChkCountType01.SetCheckValue ( 1 ) ;
}

void CDlgQueryCount::OnChkCountType02()
{
	if ( m_ChkCountType02.GetCheckValue () == 1 )
	{
		m_btCountType = 1 ;
		m_btPage = 1 ;
		m_ChkCountType01.SetCheckValue ( 0 ) ;
		g_objHero.QueryMonsterFace ()->QuerySpecial ( true, 1 ) ;
	}
	else
		m_ChkCountType02.SetCheckValue ( 1 ) ;
}
