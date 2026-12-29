#include "stdafx.h"
#include "myshell.h"
#include "DlgCandidate.h"

#include "Hero.h"
#include "Item.h"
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

CDlgCandidate::CDlgCandidate(CWnd* pParent )
	: CMyDialog(CDlgCandidate::IDD, pParent)
{
	for ( int i = 0; i < CANDIDATE_PAGE_AMOUNT; i++ )
	{
		m_pBtnAppoint[i]		= NULL ;
		m_pStaMonsterName[i]	= NULL ;
		m_pStaEffect[i]			= NULL ;
		m_pStaLev[i]			= NULL ;
		m_pStaExp[i]			= NULL ;
		m_pImgMonsterHead[i]	= NULL ;
		m_pImgListBg[i]			= NULL ;
		m_pStaQuality[i]		= NULL ;
		m_pStaOfficial[i]		= NULL ;
		m_pStaPos[i]			= NULL ;
		m_nOffice[i]			= 0 ;
	}
	m_nKind		= 0 ;
	m_idChosen	= 0 ;
	m_nPage		= 1 ;
	m_bAppoint	= true ;
	m_idOfficeDesc[0]	= 127551 ; m_idOfficeDesc[1]	= 127552 ;
	m_idOfficeDesc[2]	= 127553 ; m_idOfficeDesc[3]	= 127554 ;
	m_idOfficeDesc[4]	= 127555 ; m_idOfficeDesc[5]	= 127556 ;
	m_idOfficeDesc[6]	= 127557 ; m_idOfficeDesc[7]	= 127558 ;
	m_idOfficeDesc[8]	= 127559 ; m_idOfficeDesc[9]	= 127665 ;
	m_idOfficeDesc[10]	= 127675 ; m_idOfficeName[0]	= 127401 ;
	m_idOfficeName[1]	= 127402 ; m_idOfficeName[2]	= 127403 ;
	m_idOfficeName[3]	= 127404 ; m_idOfficeName[4]	= 127405 ;
	m_idOfficeName[5]	= 127406 ; m_idOfficeName[6]	= 127407 ;
	m_idOfficeName[7]	= 127408 ; m_idOfficeName[8]	= 127409 ;
	m_idOfficeName[9]	= 127662 ; m_idOfficeName[10]	= 127672 ;
}


void CDlgCandidate::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3203, m_BtnHelp);
	DDX_Control(pDX, 3231, m_StaPage);
	DDX_Control(pDX, 3230, m_BtnPageR);
	DDX_Control(pDX, 3229, m_BtnPageL);
	DDX_Control(pDX, 3123, m_BtnAppoint5);
	DDX_Control(pDX, 3122, m_BtnAppoint4);
	DDX_Control(pDX, 3121, m_BtnAppoint3);
	DDX_Control(pDX, 3120, m_BtnAppoint2);
	DDX_Control(pDX, 3119, m_BtnAppoint1);
	DDX_Control(pDX, 3113, m_ImgListBg5);
	DDX_Control(pDX, 3112, m_ImgListBg4);
	DDX_Control(pDX, 3111, m_ImgListBg3);
	DDX_Control(pDX, 3110, m_ImgListBg2);
	DDX_Control(pDX, 3109, m_ImgListBg1);
	DDX_Control(pDX, 3118, m_ImgMonsterHead5);
	DDX_Control(pDX, 3117, m_ImgMonsterHead4);
	DDX_Control(pDX, 3116, m_ImgMonsterHead3);
	DDX_Control(pDX, 3115, m_ImgMonsterHead2);
	DDX_Control(pDX, 3114, m_ImgMonsterHead1);
	DDX_Control(pDX, 3128, m_StaMonsterName5);
	DDX_Control(pDX, 3127, m_StaMonsterName4);
	DDX_Control(pDX, 3126, m_StaMonsterName3);
	DDX_Control(pDX, 3125, m_StaMonsterName2);
	DDX_Control(pDX, 3124, m_StaMonsterName1);
	DDX_Control(pDX, 3174, m_StaExp5);
	DDX_Control(pDX, 3173, m_StaExp4);
	DDX_Control(pDX, 3172, m_StaExp3);
	DDX_Control(pDX, 3171, m_StaExp2);
	DDX_Control(pDX, 3170, m_StaExp1);
	DDX_Control(pDX, 3169, m_StaLev5);
	DDX_Control(pDX, 3168, m_StaLev4);
	DDX_Control(pDX, 3167, m_StaLev3);
	DDX_Control(pDX, 3166, m_StaLev2);
	DDX_Control(pDX, 3165, m_StaLev1);
	DDX_Control(pDX, 3184, m_StaEffect5);
	DDX_Control(pDX, 3183, m_StaEffect4);
	DDX_Control(pDX, 3182, m_StaEffect3);
	DDX_Control(pDX, 3181, m_StaEffect2);
	DDX_Control(pDX, 3180, m_StaEffect1);
	DDX_Control(pDX, 3218, m_StaQuality5);
	DDX_Control(pDX, 3217, m_StaQuality4);
	DDX_Control(pDX, 3216, m_StaQuality3);
	DDX_Control(pDX, 3215, m_StaQuality2);
	DDX_Control(pDX, 3214, m_StaQuality1);
	DDX_Control(pDX, 3223, m_StaOfficial5);
	DDX_Control(pDX, 3222, m_StaOfficial4);
	DDX_Control(pDX, 3221, m_StaOfficial3);
	DDX_Control(pDX, 3220, m_StaOfficial2);
	DDX_Control(pDX, 3219, m_StaOfficial1);
	DDX_Control(pDX, 3228, m_StaPos5);
	DDX_Control(pDX, 3227, m_StaPos4);
	DDX_Control(pDX, 3226, m_StaPos3);
	DDX_Control(pDX, 3225, m_StaPos2);
	DDX_Control(pDX, 3224, m_StaPos1);
	DDX_Control(pDX, 3202, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCandidate, CMyDialog)
	ON_BN_CLICKED(3202, OnBtnClose)
	ON_BN_CLICKED(3230, OnBtnPageR)
	ON_BN_CLICKED(3229, OnBtnPageL)
END_MESSAGE_MAP()

BOOL CDlgCandidate::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_pBtnAppoint[0] = &m_BtnAppoint1 ;
	m_pBtnAppoint[1] = &m_BtnAppoint2 ;
	m_pBtnAppoint[2] = &m_BtnAppoint3 ;
	m_pBtnAppoint[3] = &m_BtnAppoint4 ;
	m_pBtnAppoint[4] = &m_BtnAppoint5 ;
	m_pStaMonsterName[0] = &m_StaMonsterName1 ;
	m_pStaMonsterName[1] = &m_StaMonsterName2 ;
	m_pStaMonsterName[2] = &m_StaMonsterName3 ;
	m_pStaMonsterName[3] = &m_StaMonsterName4 ;
	m_pStaMonsterName[4] = &m_StaMonsterName5 ;
	m_pStaEffect[0] = &m_StaEffect1 ;
	m_pStaEffect[1] = &m_StaEffect2 ;
	m_pStaEffect[2] = &m_StaEffect3 ;
	m_pStaEffect[3] = &m_StaEffect4 ;
	m_pStaEffect[4] = &m_StaEffect5 ;
	m_pStaLev[0] = &m_StaLev1 ;
	m_pStaLev[1] = &m_StaLev2 ;
	m_pStaLev[2] = &m_StaLev3 ;
	m_pStaLev[3] = &m_StaLev4 ;
	m_pStaLev[4] = &m_StaLev5 ;
	m_pStaExp[0] = &m_StaExp1 ;
	m_pStaExp[1] = &m_StaExp2 ;
	m_pStaExp[2] = &m_StaExp3 ;
	m_pStaExp[3] = &m_StaExp4 ;
	m_pStaExp[4] = &m_StaExp5 ;
	m_pImgMonsterHead[0] = &m_ImgMonsterHead1 ;
	m_pImgMonsterHead[1] = &m_ImgMonsterHead2 ;
	m_pImgMonsterHead[2] = &m_ImgMonsterHead3 ;
	m_pImgMonsterHead[3] = &m_ImgMonsterHead4 ;
	m_pImgMonsterHead[4] = &m_ImgMonsterHead5 ;
	m_pImgListBg[0] = &m_ImgListBg1 ;
	m_pImgListBg[1] = &m_ImgListBg2 ;
	m_pImgListBg[2] = &m_ImgListBg3 ;
	m_pImgListBg[3] = &m_ImgListBg4 ;
	m_pImgListBg[4] = &m_ImgListBg5 ;
	m_pStaQuality[0] = &m_StaQuality1 ;
	m_pStaQuality[1] = &m_StaQuality2 ;
	m_pStaQuality[2] = &m_StaQuality3 ;
	m_pStaQuality[3] = &m_StaQuality4 ;
	m_pStaQuality[4] = &m_StaQuality5 ;
	m_pStaOfficial[0] = &m_StaOfficial1 ;
	m_pStaOfficial[1] = &m_StaOfficial2 ;
	m_pStaOfficial[2] = &m_StaOfficial3 ;
	m_pStaOfficial[3] = &m_StaOfficial4 ;
	m_pStaOfficial[4] = &m_StaOfficial5 ;
	m_pStaPos[0] = &m_StaPos1 ;
	m_pStaPos[1] = &m_StaPos2 ;
	m_pStaPos[2] = &m_StaPos3 ;
	m_pStaPos[3] = &m_StaPos4 ;
	m_pStaPos[4] = &m_StaPos5 ;
	for ( int j = 0; j < CANDIDATE_PAGE_AMOUNT; j++ )
	{
		MYASSERT ( m_pBtnAppoint[j] ) ;
		MYASSERT ( m_pStaMonsterName[j] ) ;
		MYASSERT ( m_pStaEffect[j] ) ;
		MYASSERT ( m_pStaLev[j] ) ;
		MYASSERT ( m_pStaExp[j] ) ;
		MYASSERT ( m_pImgMonsterHead[j] ) ;
		MYASSERT ( m_pImgListBg[j] ) ;
		MYASSERT ( m_pStaQuality[j] ) ;
		MYASSERT ( m_pStaOfficial[j] ) ;
		MYASSERT ( m_pStaPos[j] ) ;
		m_pBtnAppoint[j]->Init ( rect.left, rect.top, "counsellor-houxuanappoint", 0, 0, "NULL", 0 ) ;
		m_pStaMonsterName[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaEffect[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaLev[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaExp[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pImgMonsterHead[j]->Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
		m_pImgListBg[j]->Init ( rect.left, rect.top, "counsellor-huangjindialog", 2, -1, "NULL" ) ;
		m_pStaQuality[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaOfficial[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaPos[j]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	}
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnPageL.Init ( rect.left, rect.top, "PublicBtnPageL", 0, 0, "NULL", 0 ) ;
	m_BtnPageR.Init ( rect.left, rect.top, "PublicBtnPageR", 0, 0, "NULL", 0 ) ;
	m_StaPage.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_strBg = "counsellor-Dialog1" ;
	return TRUE;
}

BOOL CDlgCandidate::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
		m_strBg.c_str (),
		EXIGENCE_IMMEDIATE );
	if ( pShowAni == NULL )
		return false ;
	pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	for ( int i = 0; i < CANDIDATE_PAGE_AMOUNT; i++ )
	{
		if ( m_pImgListBg[i]->IsWindowEnabled () )
			m_pImgListBg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgMonsterHead[i]->IsWindowEnabled () )
			m_pImgMonsterHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaMonsterName[i]->IsWindowEnabled () )
			m_pStaMonsterName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaEffect[i]->IsWindowEnabled () )
			m_pStaEffect[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaLev[i]->IsWindowEnabled () )
			m_pStaLev[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaExp[i]->IsWindowEnabled () )
			m_pStaExp[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_bAppoint && m_pBtnAppoint[i]->IsWindowEnabled () )
			m_pBtnAppoint[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaQuality[i]->IsWindowEnabled () )
			m_pStaQuality[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaOfficial[i]->IsWindowEnabled () )
			m_pStaOfficial[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaPos[i]->IsWindowEnabled () )
			m_pStaPos[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	m_BtnPageL.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnPageR.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

	for ( int k = 0; k < CANDIDATE_PAGE_AMOUNT; k++ )
	{
		CRect rcExp ;
		::GetWindowRect ( m_pStaExp[k]->m_hWnd, rcExp ) ;
		int x = m_Pnt.x - rect.left + rcExp.left ;
		int y = m_Pnt.y - rect.top + rcExp.top ;
		this->ShowValue ( CounsellorQuery ()->GetInfoByIndex ( k ), x, y ) ;
	}
	for ( int n = 0; n < CANDIDATE_PAGE_AMOUNT; n++ )
	{
		if ( m_nOffice[n] > 0 && m_pStaOfficial[n] != NULL && m_pStaOfficial[n]->IsMouseFocus () )
		{
			CRect rcOffice ;
			::GetWindowRect ( m_pStaOfficial[n]->m_hWnd, rcOffice ) ;
			this->ShowOfficeTip ( m_nOffice[n], m_Pnt.x - rect.left + rcOffice.left, m_Pnt.y - rect.top + rcOffice.top ) ;
		}
		if ( m_pImgMonsterHead[n]->IsMouseFocus ()
			&& m_pImgMonsterHead[n]->GetImageRealID () > 0
			&& m_pImgMonsterHead[n]->IsWindowEnabled () )
		{
			CRect rcHead ;
			::GetWindowRect ( m_pImgMonsterHead[n]->m_hWnd, rcHead ) ;
			int x = ( rcHead.right - rcHead.left ) / 2 - rect.left + m_Pnt.x + rcHead.left ;
			int y = ( rcHead.bottom - rcHead.top ) / 2 - rect.top + m_Pnt.y + rcHead.top ;
			this->ShowEudemonTip ( n, x, y ) ;
		}
	}
	return true ;
}

BOOL CDlgCandidate::PreTranslateMessage(MSG* pMsg)
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( pMsg->message == WM_LBUTTONUP )
	{
		for ( int i = 0; i < CANDIDATE_PAGE_AMOUNT; i++ )
		{
			if ( m_pBtnAppoint[i] && m_pBtnAppoint[i]->IsWindowEnabled () && m_pBtnAppoint[i]->IsMouseFocus () )
				this->AppointEudemon ( i + 1 ) ;
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgCandidate::AppointEudemon( int nRow )
{
	m_idChosen = m_pImgMonsterHead[nRow - 1]->GetImageRealID () ;
	CItem* pItem = g_objHero.GetItem ( m_idChosen, true ) ;
	if ( pItem && pItem->TestStatus ( 0x40 ) )
	{
		::PostCmd ( 1197, 127461 ) ;
		return ;
	}
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27C, nRow - 1 ) ;
}

void CDlgCandidate::ClearList()
{
	for ( int i = 0; i < CANDIDATE_PAGE_AMOUNT; i++ )
	{
		m_pBtnAppoint[i]->EnableWindow ( false ) ;
		m_pStaMonsterName[i]->SetWindowText ( "" ) ;
		m_pStaEffect[i]->SetWindowText ( "" ) ;
		m_pStaLev[i]->SetWindowText ( "" ) ;
		m_pStaExp[i]->SetWindowText ( "" ) ;
		m_pImgMonsterHead[i]->RemoveImage () ;
		m_pImgListBg[i]->RemoveImage () ;
		m_pImgListBg[i]->InsertImage ( "Petcommon", 0, 0, 0, 0xFF ) ;
		m_pStaQuality[i]->SetWindowText ( "" ) ;
		m_pStaOfficial[i]->SetWindowText ( "" ) ;
		m_pStaPos[i]->SetWindowText ( "" ) ;
		m_nOffice[i] = 0 ;
		m_pStaQuality[i]->SetFontColor ( 0xFFFFFFFF ) ;
		m_pStaOfficial[i]->SetFontColor ( 0xC80000 ) ;
		m_pStaLev[i]->SetFontColor ( 0xFFFFFFFF ) ;
		m_pStaPos[i]->SetFontColor ( 0xFFFFFFFF ) ;
	}
	m_StaPage.SetWindowText ( "" ) ;
}

void CDlgCandidate::SetList( int nKind )
{
	if ( !m_bCreated )
		return ;
	ClearList () ;
	m_nKind = nKind ;
	char szPage[64] = "" ;
	sprintf ( szPage, GameDataSetQuery()->GetStr ( 127386 ), m_nPage ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	for ( int i = 0; i < CANDIDATE_PAGE_AMOUNT; i++ )
	{
		COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetInfoByIndex ( i ) ;
		if ( pInfo == NULL )
			return ;
		if ( nKind != 0 && pInfo->nType / 10 != nKind )
			m_pBtnAppoint[i]->EnableWindow ( true ) ;
		if ( pInfo->nStar / 100 >= 1 )
		{
			m_pImgListBg[i]->RemoveImage () ;
			m_pImgListBg[i]->InsertImage ( "counsellor-huangjindialog", 0, 0, 0, 0xFF ) ;
			m_pStaQuality[i]->SetFontColor ( 0xFF0030FF ) ;
			m_pStaLev[i]->SetFontColor ( 0xFF0030FF ) ;
			m_pStaPos[i]->SetFontColor ( 0xFF0030FF ) ;
		}
		m_pImgMonsterHead[i]->InsertImage ( NULL, pInfo->idEudemon, pInfo->dwData8, true, 0xFF ) ;
		m_pStaMonsterName[i]->SetWindowText ( pInfo->strName.c_str () ) ;
		std::string strQuality = "" ;
		strQuality = MyGameDataImpQuery ()->GetOfficialTypeName ( pInfo->nStar, pInfo->dwData8, pInfo->ucData10 ) ;
		m_pStaQuality[i]->SetWindowText ( strQuality.c_str () ) ;
		char szText[256] = "" ;
		if ( pInfo->nType > 0 )
		{
			const char* pszTip = CounsellorQuery ()->GetTip ( pInfo ) ;
			sprintf ( szText, "%s(%s)", CounsellorQuery ()->GetKindName ( pInfo->nType / 10 ), pszTip ) ;
		}
		else
			sprintf ( szText, "%s", CounsellorQuery ()->GetKindName ( 0 ) ) ;
		m_pStaOfficial[i]->SetWindowText ( szText ) ;
		char szLev[256] = "" ;
		_itoa ( pInfo->ucLevel, szLev, 10 ) ;
		if ( strlen ( szLev ) != 0 )
			m_pStaLev[i]->SetWindowText ( szLev ) ;
		const char* pszPos = NULL ;
		if ( g_objHero.GetID () == pInfo->dwData0C )
			pszPos = GameDataSetQuery()->GetStr ( 127418 ) ;
		else
		{
			strQuality = MyGameDataImpQuery ()->GetDepotNpcName ( pInfo->dwData0C ) ;
			pszPos = strQuality.c_str () ;
		}
		m_pStaPos[i]->SetWindowText ( pszPos ) ;
		m_nOffice[i] = pInfo->nType / 10 ;
		memset ( szLev, 0, sizeof ( szLev ) ) ;
		const char* pszKind = CounsellorQuery ()->GetKindName ( m_nKind ) ;
		sprintf ( szLev, GameDataSetQuery()->GetStr ( 127419 ), pszKind ) ;
		m_pStaEffect[i]->SetWindowText ( szLev ) ;
	}
}

void CDlgCandidate::OnBtnClose()
{
	::PostCmd ( 1468, -3 ) ;
}

void CDlgCandidate::SetAppoint( bool bAppoint )
{
	m_bAppoint = bAppoint ;
}

void CDlgCandidate::OnBtnPageR()
{
	m_nPage++ ;
	FeatureHubQuery ()->SendMsg1040Act1 ( m_nKind, m_nPage ) ;
}

void CDlgCandidate::OnBtnPageL()
{
	if ( m_nPage > 1 )
	{
		m_nPage-- ;
		FeatureHubQuery ()->SendMsg1040Act1 ( m_nKind, m_nPage ) ;
	}
}

void CDlgCandidate::ShowOfficeTip( int nOffice, int x, int y )
{
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nPosX = x ;
	int nPosY = y + 24 ;
	std::string strText = "" ;
	std::vector<std::string> setName ;
	strText = GameDataSetQuery()->GetStr ( m_idOfficeName[nOffice - 1] ) ;
	if ( strText.size () > 0 )
		::SplitText ( strText, setName ) ;
	strText = "" ;
	std::vector<std::string> setDesc ;
	strText = GameDataSetQuery()->GetStr ( m_idOfficeDesc[nOffice - 1] ) ;
	if ( strText.size () > 0 )
		::SplitText ( strText, setDesc ) ;
	int nNameAmount = setName.size () ;
	int nDescAmount = setDesc.size () ;
	int nWidth = atoi ( GameDataSetQuery()->GetStr ( 127464 ) ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 127467 ), NULL, 16 ) ;
	if ( nWidth == 0 )
		nWidth = 48 ;
	if ( dwColor == 0 )
		dwColor = 0xFFFFFF ;
	nWidth = nWidth * 6 + 20 ;
	int nHeight = ( nDescAmount + nNameAmount ) * 17 + 20 ;
	if ( nPosX + nWidth > CMyBitmap::GetScreenWidth () )
		nPosX = CMyBitmap::GetScreenWidth () - nWidth ;
	if ( nPosY + nHeight > CMyBitmap::GetScreenHeight () )
		nPosY = CMyBitmap::GetScreenHeight () - nHeight ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
	pAni->ShowEx ( 0, nPosX, nPosY, rcSrc, nWidth, nHeight, 0, 0 ) ;
	nPosX += 10 ;
	nPosY += 10 ;
	for ( int i = 0; i < nNameAmount; i++ )
	{
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, setName[i].c_str (), NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
	for ( int k = 0; k < nDescAmount; k++ )
	{
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, setDesc[k].c_str (), NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
}

void CDlgCandidate::SetPage( int nPage )
{
	m_nPage = nPage ;
}

LRESULT CDlgCandidate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			this->SetPage ( 1 ) ;
			return CMyDialog::WindowProc ( message, wParam, lParam ) ;
		}
		CounsellorQuery ()->ClearInfo () ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x280, m_nKind ) ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

void CDlgCandidate::ShowValue( COUNSELLOR_INFO* pInfo, int x, int y )
{
	if ( pInfo == NULL )
		return ;
	COUNSELLOR_INFO info ;
	info.idEudemon	= pInfo->idEudemon ;
	info.dwData8	= pInfo->dwData8 ;
	info.dwData0C	= pInfo->dwData0C ;
	info.nType		= CItem::s_ItemData.GetItemTypeData ( pInfo->dwData8, m_nKind ) ;
	info.nStar		= pInfo->nStar ;
	info.ucLevel	= pInfo->ucLevel ;
	info.strName	= pInfo->strName ;
	if ( m_nKind == 11 || m_nKind == 10 )
	{
		this->ShowStar ( &info, x, y ) ;
		return ;
	}
	COUNSELLOR_SHOW show ;
	show.nPosX		= 0 ;
	show.nPosY		= 0 ;
	show.nOffsetX	= 0 ;
	show.fValue		= 0 ;
	show.bFloat		= false ;
	show.bPercent	= false ;
	CounsellorQuery ()->GetShow ( &info, &show, 0 ) ;
	show.nPosX = x ;
	show.nPosY = y ;
	CounsellorQuery ()->ShowValue ( m_nKind, &show, 1 ) ;
}

void CDlgCandidate::ShowEudemonTip( int nIndex, int x, int y )
{
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 127466 ), NULL, 16 ) ;
	if ( dwColor == 0 )
		dwColor = 0xFFFFFF ;
	COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetInfoByIndex ( nIndex ) ;
	if ( pInfo == NULL )
		return ;
	if ( x + 260 > CMyBitmap::GetScreenWidth () )
		x = CMyBitmap::GetScreenWidth () - 260 ;
	if ( y + 150 > CMyBitmap::GetScreenHeight () )
		y = CMyBitmap::GetScreenHeight () - 150 ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	CRect rcSrc ( 0, 0, 260, 150 ) ;
	pAni->ShowEx ( 0, x, y, rcSrc, 260, 150, 0xFF, 0 ) ;
	x += 2 ;
	y += 2 ;
	CMyPos posPet ;
	posPet.x = x ;
	posPet.y = y ;
	m_SimpleRole.ShowPet ( pInfo->dwData8 % 10000, posPet, 0, 0, 0, 1.0f ) ;
	int nPosX = x + 120 ;
	int nPosY = y + 32 ;
	char szText[64] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127451 ), pInfo->strName.c_str () ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, NULL, 0, 0 ) ;
	nPosY += 17 ;
	ItemTypeInfo infoType ;
	if ( CItem::s_ItemData.GetItemTypeInfo ( pInfo->dwData8, infoType ) )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127452 ), infoType.szName.GetString () ) ;
		CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127453 ), pInfo->ucLevel ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, NULL, 0, 0 ) ;
	nPosY += 17 ;
	const char* pszQuality = MyGameDataImpQuery ()->GetOfficialTypeName ( pInfo->nStar, pInfo->dwData8, pInfo->ucData10 ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127454 ), pszQuality ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, NULL, 0, 0 ) ;
	nPosY += 17 ;
	if ( pInfo->dwData0C == g_objHero.GetID () )
	{
		const char* pszBag = GameDataSetQuery()->GetStr ( 127418 ) ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127455 ), pszBag ) ;
	}
	else
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127455 ), MyGameDataImpQuery ()->GetDepotNpcName ( pInfo->dwData0C ) ) ;
	CMyBitmap::ShowString ( nPosX, nPosY, dwColor, szText, NULL, 0, 0 ) ;
}

void CDlgCandidate::ShowStar( COUNSELLOR_INFO* pInfo, int x, int y )
{
	if ( pInfo == NULL )
		return ;
	char szNum[16] = "" ;
	_itoa ( pInfo->nStar / 100, szNum, 10 ) ;
	int nLen = strlen ( szNum ) ;
	if ( nLen <= 0 )
		return ;
	for ( int i = 0; i < nLen; i++ )
	{
		char szAni[64] = "" ;
		sprintf ( szAni, "counsellor-bignum%d", szNum[i] - '0' ) ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szAni, EXIGENCE_IMMEDIATE ) ;
		if ( pAni == NULL )
			return ;
		pAni->Show ( 0, x, y ) ;
		x += 12 ;
	}
	char szTitle[256] = "" ;
	x += 2 ;
	int nKind = pInfo->nType / 10 ;
	if ( nKind == 10 )
		strcpy ( szTitle, "counsellor-bigrosiness" ) ;
	else if ( nKind == 11 )
		strcpy ( szTitle, "counsellor-bigblackly" ) ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, szTitle, EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	pAni->Show ( 0, x, y ) ;
}
