#include "stdafx.h"
#include "myshell.h"
#include "DlgCounsellor.h"

#include "Hero.h"
#include "Item.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "Counsellor.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <string>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgCounsellor::CDlgCounsellor(CWnd* pParent )
	: CMyDialog(CDlgCounsellor::IDD, pParent)
{
	for ( int i = 0; i < COUNSELLOR_SLOT_AMOUNT; i++ )
	{
		m_pBtnSet[i]		= NULL ;
		m_pBtnChange[i]		= NULL ;
		m_pBtnRemove[i]		= NULL ;
		m_pImgHead[i]		= NULL ;
		m_pImgJsBG[i]		= NULL ;
		m_pStaJsTitle[i]	= NULL ;
		m_pImgCrown[i]		= NULL ;
		m_pBtnSecret[i]		= NULL ;
		m_pStaLev_Star[i]	= NULL ;
		m_pImgEffect[i]		= NULL ;
		m_bStar[i]			= false ;
		m_nState[i]			= 0 ;
		m_bChosen[i]		= false ;
		m_pStaName[i]		= NULL ;
	}
	m_idDesc[0]	= 127471 ; m_idDesc[1]	= 127472 ;
	m_idDesc[2]	= 127473 ; m_idDesc[3]	= 127474 ;
	m_idDesc[4]	= 127475 ; m_idDesc[5]	= 127476 ;
	m_idDesc[6]	= 127477 ; m_idDesc[7]	= 127478 ;
	m_idDesc[8]	= 127479 ; m_idDesc[9]	= 127664 ;
	m_idDesc[10]	= 127674 ;
	m_idHelp[0]	= 127401 ; m_idHelp[1]	= 127402 ;
	m_idHelp[2]	= 127403 ; m_idHelp[3]	= 127404 ;
	m_idHelp[4]	= 127405 ; m_idHelp[5]	= 127406 ;
	m_idHelp[6]	= 127407 ; m_idHelp[7]	= 127408 ;
	m_idHelp[8]	= 127409 ; m_idHelp[9]	= 127662 ;
	m_idHelp[10]	= 127672 ;
	m_idName[0]	= 127391 ; m_idName[1]	= 127392 ;
	m_idName[2]	= 127393 ; m_idName[3]	= 127394 ;
	m_idName[4]	= 127395 ; m_idName[5]	= 127396 ;
	m_idName[6]	= 127397 ; m_idName[7]	= 127398 ;
	m_idName[8]	= 127399 ; m_idName[9]	= 127669 ;
	m_idName[10]	= 127679 ;
	m_nFocus	= 0 ;
	m_nChosen	= 0 ;
	if ( g_objHero.GetProfession () == 30 )
		m_nAmount = 11 ;
	else
		m_nAmount = 9 ;
}

CDlgCounsellor::~CDlgCounsellor()
{
	m_objEffect.Clear () ;
}

void CDlgCounsellor::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 3234, m_StaTip);
	DDX_Control(pDX, 3114, m_StaJsTitle9);
	DDX_Control(pDX, 3132, m_StaName9);
	DDX_Control(pDX, 3211, m_StaLev_Star9);
	DDX_Control(pDX, 3210, m_ImgEffect9);
	DDX_Control(pDX, 3115, m_ImgJsBG9);
	DDX_Control(pDX, 3111, m_BtnSet9);
	DDX_Control(pDX, 3209, m_BtnSecret9);
	DDX_Control(pDX, 3112, m_BtnRemove9);
	DDX_Control(pDX, 3113, m_ImgHead9);
	DDX_Control(pDX, 1201, m_ImgCrown9);
	DDX_Control(pDX, 3110, m_BtnChange9);
	DDX_Control(pDX, 3120, m_StaJsTitle10);
	DDX_Control(pDX, 3133, m_StaName10);
	DDX_Control(pDX, 3214, m_StaLev_Star10);
	DDX_Control(pDX, 3213, m_ImgEffect10);
	DDX_Control(pDX, 3121, m_ImgJsBG10);
	DDX_Control(pDX, 3117, m_BtnSet10);
	DDX_Control(pDX, 3212, m_BtnSecret10);
	DDX_Control(pDX, 3118, m_BtnRemove10);
	DDX_Control(pDX, 3119, m_ImgHead10);
	DDX_Control(pDX, 1202, m_ImgCrown10);
	DDX_Control(pDX, 3116, m_BtnChange10);
	DDX_Control(pDX, 3137, m_StaJsTitle11);
	DDX_Control(pDX, 3134, m_StaName11);
	DDX_Control(pDX, 3217, m_StaLev_Star11);
	DDX_Control(pDX, 3216, m_ImgEffect11);
	DDX_Control(pDX, 3138, m_ImgJsBG11);
	DDX_Control(pDX, 3123, m_BtnSet11);
	DDX_Control(pDX, 3215, m_BtnSecret11);
	DDX_Control(pDX, 3135, m_BtnRemove11);
	DDX_Control(pDX, 3136, m_ImgHead11);
	DDX_Control(pDX, 1203, m_ImgCrown11);
	DDX_Control(pDX, 3122, m_BtnChange11);
	DDX_Control(pDX, 3131, m_StaName8);
	DDX_Control(pDX, 3130, m_StaName7);
	DDX_Control(pDX, 3129, m_StaName6);
	DDX_Control(pDX, 3128, m_StaName5);
	DDX_Control(pDX, 3127, m_StaName4);
	DDX_Control(pDX, 3126, m_StaName3);
	DDX_Control(pDX, 3125, m_StaName2);
	DDX_Control(pDX, 3124, m_StaName1);
	DDX_Control(pDX, 3109, m_BtnHelp);
	DDX_Control(pDX, 3100, m_ImgJsBG8);
	DDX_Control(pDX, 3099, m_ImgJsBG7);
	DDX_Control(pDX, 3098, m_ImgJsBG6);
	DDX_Control(pDX, 3097, m_ImgJsBG5);
	DDX_Control(pDX, 3096, m_ImgJsBG4);
	DDX_Control(pDX, 3095, m_ImgJsBG3);
	DDX_Control(pDX, 3094, m_ImgJsBG2);
	DDX_Control(pDX, 3093, m_ImgJsBG1);
	DDX_Control(pDX, 3108, m_StaJsTitle8);
	DDX_Control(pDX, 3107, m_StaJsTitle7);
	DDX_Control(pDX, 3106, m_StaJsTitle6);
	DDX_Control(pDX, 3105, m_StaJsTitle5);
	DDX_Control(pDX, 3104, m_StaJsTitle4);
	DDX_Control(pDX, 3103, m_StaJsTitle3);
	DDX_Control(pDX, 3102, m_StaJsTitle2);
	DDX_Control(pDX, 3101, m_StaJsTitle1);
	DDX_Control(pDX, 3075, m_BtnSet8);
	DDX_Control(pDX, 3074, m_BtnSet7);
	DDX_Control(pDX, 3073, m_BtnSet6);
	DDX_Control(pDX, 3072, m_BtnSet5);
	DDX_Control(pDX, 3071, m_BtnSet4);
	DDX_Control(pDX, 3070, m_BtnSet3);
	DDX_Control(pDX, 3069, m_BtnSet2);
	DDX_Control(pDX, 3068, m_BtnSet1);
	DDX_Control(pDX, 3091, m_BtnRemove8);
	DDX_Control(pDX, 3090, m_BtnRemove7);
	DDX_Control(pDX, 3089, m_BtnRemove6);
	DDX_Control(pDX, 3088, m_BtnRemove5);
	DDX_Control(pDX, 3087, m_BtnRemove4);
	DDX_Control(pDX, 3086, m_BtnRemove3);
	DDX_Control(pDX, 3085, m_BtnRemove2);
	DDX_Control(pDX, 3084, m_BtnRemove1);
	DDX_Control(pDX, 3067, m_ImgHead8);
	DDX_Control(pDX, 3066, m_ImgHead7);
	DDX_Control(pDX, 3065, m_ImgHead6);
	DDX_Control(pDX, 3064, m_ImgHead5);
	DDX_Control(pDX, 3063, m_ImgHead4);
	DDX_Control(pDX, 3062, m_ImgHead3);
	DDX_Control(pDX, 3061, m_ImgHead2);
	DDX_Control(pDX, 3060, m_ImgHead1);
	DDX_Control(pDX, 3083, m_BtnChange8);
	DDX_Control(pDX, 3082, m_BtnChange7);
	DDX_Control(pDX, 3081, m_BtnChange6);
	DDX_Control(pDX, 3080, m_BtnChange5);
	DDX_Control(pDX, 3079, m_BtnChange4);
	DDX_Control(pDX, 3078, m_BtnChange3);
	DDX_Control(pDX, 3077, m_BtnChange2);
	DDX_Control(pDX, 3076, m_BtnChange1);
	DDX_Control(pDX, 1200, m_ImgCrown8);
	DDX_Control(pDX, 1199, m_ImgCrown7);
	DDX_Control(pDX, 1198, m_ImgCrown6);
	DDX_Control(pDX, 1197, m_ImgCrown5);
	DDX_Control(pDX, 1196, m_ImgCrown4);
	DDX_Control(pDX, 1195, m_ImgCrown3);
	DDX_Control(pDX, 1194, m_ImgCrown2);
	DDX_Control(pDX, 1193, m_ImgCrown1);
	DDX_Control(pDX, 3193, m_BtnSecret8);
	DDX_Control(pDX, 3192, m_BtnSecret7);
	DDX_Control(pDX, 3191, m_BtnSecret6);
	DDX_Control(pDX, 3190, m_BtnSecret5);
	DDX_Control(pDX, 3189, m_BtnSecret4);
	DDX_Control(pDX, 3188, m_BtnSecret3);
	DDX_Control(pDX, 3187, m_BtnSecret2);
	DDX_Control(pDX, 3186, m_BtnSecret1);
	DDX_Control(pDX, 3200, m_StaLev_Star8);
	DDX_Control(pDX, 3199, m_StaLev_Star7);
	DDX_Control(pDX, 3198, m_StaLev_Star6);
	DDX_Control(pDX, 3197, m_StaLev_Star5);
	DDX_Control(pDX, 3196, m_StaLev_Star4);
	DDX_Control(pDX, 3195, m_StaLev_Star3);
	DDX_Control(pDX, 3194, m_StaLev_Star2);
	DDX_Control(pDX, 3185, m_StaLev_Star1);
	DDX_Control(pDX, 3208, m_ImgEffect8);
	DDX_Control(pDX, 3207, m_ImgEffect7);
	DDX_Control(pDX, 3206, m_ImgEffect6);
	DDX_Control(pDX, 3205, m_ImgEffect5);
	DDX_Control(pDX, 3204, m_ImgEffect4);
	DDX_Control(pDX, 3203, m_ImgEffect3);
	DDX_Control(pDX, 3202, m_ImgEffect2);
	DDX_Control(pDX, 3201, m_ImgEffect1);
	DDX_Control(pDX, 3092, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgCounsellor, CMyDialog)
	ON_BN_CLICKED(3092, OnBtnClose)
END_MESSAGE_MAP()

void CDlgCounsellor::OnBtnClose()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27F, -1 ) ;
}

BOOL CDlgCounsellor::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_pBtnSet[0] = &m_BtnSet1 ;
	m_pBtnSet[1] = &m_BtnSet2 ;
	m_pBtnSet[2] = &m_BtnSet3 ;
	m_pBtnSet[3] = &m_BtnSet4 ;
	m_pBtnSet[4] = &m_BtnSet5 ;
	m_pBtnSet[5] = &m_BtnSet6 ;
	m_pBtnSet[6] = &m_BtnSet7 ;
	m_pBtnSet[7] = &m_BtnSet8 ;
	m_pBtnSet[8] = &m_BtnSet9 ;
	m_pBtnSet[9] = &m_BtnSet10 ;
	m_pBtnSet[10] = &m_BtnSet11 ;
	m_pBtnRemove[0] = &m_BtnRemove1 ;
	m_pBtnRemove[1] = &m_BtnRemove2 ;
	m_pBtnRemove[2] = &m_BtnRemove3 ;
	m_pBtnRemove[3] = &m_BtnRemove4 ;
	m_pBtnRemove[4] = &m_BtnRemove5 ;
	m_pBtnRemove[5] = &m_BtnRemove6 ;
	m_pBtnRemove[6] = &m_BtnRemove7 ;
	m_pBtnRemove[7] = &m_BtnRemove8 ;
	m_pBtnRemove[8] = &m_BtnRemove9 ;
	m_pBtnRemove[9] = &m_BtnRemove10 ;
	m_pBtnRemove[10] = &m_BtnRemove11 ;
	m_pBtnChange[0] = &m_BtnChange1 ;
	m_pBtnChange[1] = &m_BtnChange2 ;
	m_pBtnChange[2] = &m_BtnChange3 ;
	m_pBtnChange[3] = &m_BtnChange4 ;
	m_pBtnChange[4] = &m_BtnChange5 ;
	m_pBtnChange[5] = &m_BtnChange6 ;
	m_pBtnChange[6] = &m_BtnChange7 ;
	m_pBtnChange[7] = &m_BtnChange8 ;
	m_pBtnChange[8] = &m_BtnChange9 ;
	m_pBtnChange[9] = &m_BtnChange10 ;
	m_pBtnChange[10] = &m_BtnChange11 ;
	m_pImgHead[0] = &m_ImgHead1 ;
	m_pImgHead[1] = &m_ImgHead2 ;
	m_pImgHead[2] = &m_ImgHead3 ;
	m_pImgHead[3] = &m_ImgHead4 ;
	m_pImgHead[4] = &m_ImgHead5 ;
	m_pImgHead[5] = &m_ImgHead6 ;
	m_pImgHead[6] = &m_ImgHead7 ;
	m_pImgHead[7] = &m_ImgHead8 ;
	m_pImgHead[8] = &m_ImgHead9 ;
	m_pImgHead[9] = &m_ImgHead10 ;
	m_pImgHead[10] = &m_ImgHead11 ;
	m_pImgJsBG[0] = &m_ImgJsBG1 ;
	m_pImgJsBG[1] = &m_ImgJsBG2 ;
	m_pImgJsBG[2] = &m_ImgJsBG3 ;
	m_pImgJsBG[3] = &m_ImgJsBG4 ;
	m_pImgJsBG[4] = &m_ImgJsBG5 ;
	m_pImgJsBG[5] = &m_ImgJsBG6 ;
	m_pImgJsBG[6] = &m_ImgJsBG7 ;
	m_pImgJsBG[7] = &m_ImgJsBG8 ;
	m_pImgJsBG[8] = &m_ImgJsBG9 ;
	m_pImgJsBG[9] = &m_ImgJsBG10 ;
	m_pImgJsBG[10] = &m_ImgJsBG11 ;
	m_pStaJsTitle[0] = &m_StaJsTitle1 ;
	m_pStaJsTitle[1] = &m_StaJsTitle2 ;
	m_pStaJsTitle[2] = &m_StaJsTitle3 ;
	m_pStaJsTitle[3] = &m_StaJsTitle4 ;
	m_pStaJsTitle[4] = &m_StaJsTitle5 ;
	m_pStaJsTitle[5] = &m_StaJsTitle6 ;
	m_pStaJsTitle[6] = &m_StaJsTitle7 ;
	m_pStaJsTitle[7] = &m_StaJsTitle8 ;
	m_pStaJsTitle[8] = &m_StaJsTitle9 ;
	m_pStaJsTitle[9] = &m_StaJsTitle10 ;
	m_pStaJsTitle[10] = &m_StaJsTitle11 ;
	m_pImgCrown[0] = &m_ImgCrown1 ;
	m_pImgCrown[1] = &m_ImgCrown2 ;
	m_pImgCrown[2] = &m_ImgCrown3 ;
	m_pImgCrown[3] = &m_ImgCrown4 ;
	m_pImgCrown[4] = &m_ImgCrown5 ;
	m_pImgCrown[5] = &m_ImgCrown6 ;
	m_pImgCrown[6] = &m_ImgCrown7 ;
	m_pImgCrown[7] = &m_ImgCrown8 ;
	m_pImgCrown[8] = &m_ImgCrown9 ;
	m_pImgCrown[9] = &m_ImgCrown10 ;
	m_pImgCrown[10] = &m_ImgCrown11 ;
	m_pBtnSecret[0] = &m_BtnSecret1 ;
	m_pBtnSecret[1] = &m_BtnSecret2 ;
	m_pBtnSecret[2] = &m_BtnSecret3 ;
	m_pBtnSecret[3] = &m_BtnSecret4 ;
	m_pBtnSecret[4] = &m_BtnSecret5 ;
	m_pBtnSecret[5] = &m_BtnSecret6 ;
	m_pBtnSecret[6] = &m_BtnSecret7 ;
	m_pBtnSecret[7] = &m_BtnSecret8 ;
	m_pBtnSecret[8] = &m_BtnSecret9 ;
	m_pBtnSecret[9] = &m_BtnSecret10 ;
	m_pBtnSecret[10] = &m_BtnSecret11 ;
	m_pStaLev_Star[0] = &m_StaLev_Star1 ;
	m_pStaLev_Star[1] = &m_StaLev_Star2 ;
	m_pStaLev_Star[2] = &m_StaLev_Star3 ;
	m_pStaLev_Star[3] = &m_StaLev_Star4 ;
	m_pStaLev_Star[4] = &m_StaLev_Star5 ;
	m_pStaLev_Star[5] = &m_StaLev_Star6 ;
	m_pStaLev_Star[6] = &m_StaLev_Star7 ;
	m_pStaLev_Star[7] = &m_StaLev_Star8 ;
	m_pStaLev_Star[8] = &m_StaLev_Star9 ;
	m_pStaLev_Star[9] = &m_StaLev_Star10 ;
	m_pStaLev_Star[10] = &m_StaLev_Star11 ;
	m_pStaName[0] = &m_StaName1 ;
	m_pStaName[1] = &m_StaName2 ;
	m_pStaName[2] = &m_StaName3 ;
	m_pStaName[3] = &m_StaName4 ;
	m_pStaName[4] = &m_StaName5 ;
	m_pStaName[5] = &m_StaName6 ;
	m_pStaName[6] = &m_StaName7 ;
	m_pStaName[7] = &m_StaName8 ;
	m_pStaName[8] = &m_StaName9 ;
	m_pStaName[9] = &m_StaName10 ;
	m_pStaName[10] = &m_StaName11 ;
	m_pImgEffect[0] = &m_ImgEffect1 ;
	m_pImgEffect[1] = &m_ImgEffect2 ;
	m_pImgEffect[2] = &m_ImgEffect3 ;
	m_pImgEffect[3] = &m_ImgEffect4 ;
	m_pImgEffect[4] = &m_ImgEffect5 ;
	m_pImgEffect[5] = &m_ImgEffect6 ;
	m_pImgEffect[6] = &m_ImgEffect7 ;
	m_pImgEffect[7] = &m_ImgEffect8 ;
	m_pImgEffect[8] = &m_ImgEffect9 ;
	m_pImgEffect[9] = &m_ImgEffect10 ;
	m_pImgEffect[10] = &m_ImgEffect11 ;
	for ( int i = 0; i < COUNSELLOR_SLOT_AMOUNT; i++ )
	{
		MYASSERT ( m_pImgJsBG[i] ) ;
		MYASSERT ( m_pImgHead[i] ) ;
		MYASSERT ( m_pBtnSet[i] ) ;
		MYASSERT ( m_pBtnChange[i] ) ;
		MYASSERT ( m_pBtnRemove[i] ) ;
		MYASSERT ( m_pStaJsTitle[i] ) ;
		MYASSERT ( m_pImgCrown[i] ) ;
		MYASSERT ( m_pBtnSecret[i] ) ;
		MYASSERT ( m_pStaLev_Star[i] ) ;
		MYASSERT ( m_pStaName[i] ) ;
		MYASSERT ( m_pImgEffect[i] ) ;
		m_pImgJsBG[i]->Init ( rect.left, rect.top, "counsellor-unappoint", 2, -1, "NULL" ) ;
		m_pImgHead[i]->Init ( rect.left, rect.top, NULL, 9, -1, "NULL" ) ;
		m_pBtnSet[i]->Init ( rect.left, rect.top, "counsellor-appoint", 0, 0, "NULL", 0 ) ;
		m_pBtnChange[i]->Init ( rect.left, rect.top, "counsellor-change", 0, 0, "NULL", 0 ) ;
		m_pBtnRemove[i]->Init ( rect.left, rect.top, "counsellor-relieve", 0, 0, "NULL", 0 ) ;
		m_pStaJsTitle[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pImgCrown[i]->Init ( rect.left, rect.top, "counsellor-dialogqueen", 2, -1, "NULL" ) ;
		m_pBtnSecret[i]->Init ( rect.left, rect.top, "counsellor-secret", 0, 0, "NULL", 0 ) ;
		m_pStaLev_Star[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaName[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pImgEffect[i]->Init ( rect.left, rect.top, NULL, 0, -1, "NULL" ) ;
	}
	m_StaTip.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip.SetFontName ( 1 ) ;
	m_StaTip.SetFontSize ( 6, 12 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	::GetWindowRect ( m_BtnClose.m_hWnd, m_rcClose ) ;
	this->ScreenToClient ( m_rcClose ) ;
	::GetWindowRect ( m_BtnHelp.m_hWnd, m_rcHelp ) ;
	this->ScreenToClient ( m_rcHelp ) ;
	return TRUE;
}

BOOL CDlgCounsellor::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	if ( g_objHero.GetProfession () == 30 )
	{
		m_strBg = "counsellor-Dialog2" ;
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		pShowAni->Show ( 1, m_Pnt.x + 512, m_Pnt.y ) ;
	}
	else
	{
		m_strBg = "counsellor-Dialog" ;
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	}

	CRect rect ;
	this->GetDlgRect ( rect ) ;
	for ( int i = 0; i < m_nAmount; i++ )
	{
		if ( m_pImgHead[i]->IsWindowEnabled () )
			m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgJsBG[i]->IsWindowEnabled () )
			m_pImgJsBG[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaJsTitle[i]->IsWindowEnabled () )
			m_pStaJsTitle[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnSet[i]->IsWindowEnabled () )
			m_pBtnSet[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnChange[i]->IsWindowEnabled () )
			m_pBtnChange[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnRemove[i]->IsWindowEnabled () )
			m_pBtnRemove[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pImgCrown[i]->IsWindowEnabled () )
			m_pImgCrown[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pBtnSecret[i]->IsWindowEnabled () )
			m_pBtnSecret[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaLev_Star[i]->IsWindowEnabled () )
			m_pStaLev_Star[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaName[i]->IsWindowEnabled () )
			m_pStaName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_StaTip.IsWindowEnabled () )
		m_StaTip.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

	for ( int j = 0; j < m_nAmount; j++ )
	{
		if ( !m_bStar[j] )
			continue ;
		char szText[256] = "" ;
		m_pStaLev_Star[j]->GetWindowText ( szText, 256 ) ;
		CRect rcStar ;
		::GetWindowRect ( m_pStaLev_Star[j]->m_hWnd, rcStar ) ;
		CMySize sizeFont ;
		CMyBitmap::GetFontSize ( sizeFont ) ;
		if ( !m_objEffect.TestEffect ( "PetStar" ) )
			m_objEffect.Add ( "PetStar", 0, 0, 0, 0 ) ;
		int x = strlen ( szText ) * sizeFont.iWidth - rect.left + m_Pnt.x + rcStar.left + 1 ;
		int y = rcStar.top - rect.top + m_Pnt.y ;
		m_objEffect.Process () ;
		CPoint pt = this->ScreenToBg ( x, y ) ;
		m_objEffect.Show ( pt.x, pt.y, NULL ) ;
	}
	for ( int k = 0; k < m_nAmount; k++ )
	{
		if ( m_nState[k] == 3 && m_pImgEffect[k] != NULL && m_pImgEffect[k]->IsWindowEnabled () )
		{
			CRect rcEffect ;
			::GetWindowRect ( m_pImgEffect[k]->m_hWnd, rcEffect ) ;
			int x = m_Pnt.x - rect.left + rcEffect.left ;
			int y = rcEffect.top - rect.top + m_Pnt.y ;
			CounsellorQuery ()->ShowKind ( k + 1, x, y, 0 ) ;
		}
	}
	for ( int n = 0; n < m_nAmount; n++ )
	{
		if ( m_pImgCrown[n] != NULL && m_pImgCrown[n]->IsWindowEnabled () && m_pImgCrown[n]->IsMouseFocus () )
		{
			COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( n + 1 ) ;
			if ( pInfo != NULL )
			{
				CRect rcCrown ;
				::GetWindowRect ( m_pImgCrown[n]->m_hWnd, rcCrown ) ;
				this->ScreenToClient ( rcCrown ) ;
				char szTip[256] = "" ;
				CCounsellor* pCounsellor = CounsellorQuery () ;
				IGameDataSet* pDataSet = GameDataSetQuery () ;
				const char* pszKind = pCounsellor->GetKindName ( pInfo->nType / 10 ) ;
				sprintf ( szTip, pDataSet->GetStr ( 127426 ), pszKind, pInfo->dwTime - 360000 ) ;
				::ShowTipText ( szTip, m_Pnt.x + rcCrown.left, m_Pnt.y + rcCrown.top, 16, 0xFFFFFF, 0 ) ;
				return true ;
			}
		}
		if ( m_pBtnSecret[n] != NULL && m_pBtnSecret[n]->IsWindowEnabled () && m_pBtnSecret[n]->IsMouseFocus () )
		{
			CRect rcSecret ;
			::GetWindowRect ( m_pBtnSecret[n]->m_hWnd, rcSecret ) ;
			this->ScreenToClient ( rcSecret ) ;
			char szTip[256] = "" ;
			CCounsellor* pCounsellor = CounsellorQuery () ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			const char* pszKind = pCounsellor->GetKindName ( n + 1 ) ;
			sprintf ( szTip, pDataSet->GetStr ( 127509 ), pszKind ) ;
			::ShowTipText ( szTip, m_Pnt.x + rcSecret.left, rcSecret.top + m_Pnt.y + 10, 16, 0xFFFFFF, 0 ) ;
			return true ;
		}
		if ( m_pImgHead[n] != NULL && m_pImgHead[n]->IsMouseFocus ()
			&& m_nState[n] != 0 && m_nState[n] != 4 )
		{
			m_nFocus = n + 1 ;
			CRect rcHead ;
			::GetWindowRect ( m_pImgHead[n]->m_hWnd, rcHead ) ;
			int y = ( rcHead.bottom - rcHead.top ) / 2 - rect.top + rcHead.top + m_Pnt.y ;
			int x = ( rcHead.right - rcHead.left ) / 2 - rect.left + m_Pnt.x + rcHead.left ;
			this->ShowSlotTip ( x, y ) ;
			return true ;
		}
		m_nFocus = 0 ;
	}
	return true ;
}

LRESULT CDlgCounsellor::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == 0 )
		{
			m_nChosen = 0 ;
			memset ( m_bChosen, 0, sizeof ( m_bChosen ) ) ;
			::PostCmd ( 1468, -3 ) ;
		}
		else
		{
		if ( g_objHero.GetProfession () == 30 )
		{
			m_nAmount = 11 ;
			int x = 0, y = 0, w = 0, h = 0 ;
			if ( sscanf ( GameDataSetQuery()->GetStr ( 127685 ), "%d %d %d %d", &x, &y, &w, &h ) == 4 )
			{
				CRect rcDlg ;
				this->GetDlgRect ( rcDlg ) ;
				this->ScreenToClient ( rcDlg ) ;
				this->MoveWindow ( x, y, w, h, false ) ;
			}
			if ( sscanf ( GameDataSetQuery()->GetStr ( 127686 ), "%d %d", &x, &y ) == 2 )
				m_BtnClose.MoveWindow ( x, y, m_rcClose.Width (), m_rcClose.Height (), false ) ;
			if ( sscanf ( GameDataSetQuery()->GetStr ( 127687 ), "%d %d", &x, &y ) == 2 )
				m_BtnHelp.MoveWindow ( x, y, m_rcHelp.Width (), m_rcHelp.Height (), false ) ;
			m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 127700 ) ) ;
			this->ArrangeSlots ( 4 ) ;
		}
		else
		{
			m_BtnHelp.MoveWindow ( m_rcHelp.left, m_rcHelp.top, m_rcHelp.Width (), m_rcHelp.Height (), false ) ;
			m_BtnClose.MoveWindow ( m_rcClose.left, m_rcClose.top, m_rcClose.Width (), m_rcClose.Height (), false ) ;
			m_nAmount = 9 ;
			m_StaTip.SetWindowText ( GameDataSetQuery()->GetStr ( 127660 ) ) ;
			this->ArrangeSlots ( 3 ) ;
		}
		this->UpdateInfo () ;
		m_StaTip.EnableWindow ( g_objHero.GetLev () < 20 ) ;
		}
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgCounsellor::PreTranslateMessage(MSG* pMsg)
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( int i = 0; i < m_nAmount; i++ )
		{
			if ( m_pBtnSet[i] != NULL && m_pBtnSet[i]->IsWindowEnabled () && m_pBtnSet[i]->IsMouseFocus () )
				this->ChooseAppoint ( i + 1 ) ;
			if ( m_pBtnChange[i] != NULL && m_pBtnChange[i]->IsWindowEnabled () && m_pBtnChange[i]->IsMouseFocus () )
				this->ChooseChange ( i + 1 ) ;
			if ( m_pBtnRemove[i] != NULL && m_pBtnRemove[i]->IsWindowEnabled () && m_pBtnRemove[i]->IsMouseFocus () )
				this->RelieveSlot ( i + 1 ) ;
			if ( m_pBtnSecret[i] != NULL && m_pBtnSecret[i]->IsWindowEnabled () && m_pBtnSecret[i]->IsMouseFocus () )
				this->AskSecret ( i + 1 ) ;
			if ( m_pImgCrown[i] != NULL && m_pImgCrown[i]->IsWindowEnabled () && m_pImgCrown[i]->IsMouseFocus () )
				this->AskCrown ( i + 1 ) ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgCounsellor::ResetSlots()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < COUNSELLOR_SLOT_AMOUNT; i++ )
	{
		m_pImgHead[i]->RemoveImage () ;
		m_pImgJsBG[i]->RemoveImage () ;
		m_pImgJsBG[i]->DelImageEffect ( "", 0 ) ;
		m_pStaJsTitle[i]->SetWindowText ( "" ) ;
		m_pStaLev_Star[i]->SetWindowText ( "" ) ;
		m_pStaName[i]->SetWindowText ( "" ) ;
		m_pBtnSet[i]->ChangeImage ( "counsellor-appoint" ) ;
		m_pBtnChange[i]->ChangeImage ( "counsellor-change" ) ;
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pImgJsBG[i]->EnableWindow ( false ) ;
		m_pStaJsTitle[i]->EnableWindow ( false ) ;
		m_pStaLev_Star[i]->EnableWindow ( false ) ;
		m_pStaName[i]->EnableWindow ( false ) ;
		m_pBtnSet[i]->EnableWindow ( false ) ;
		m_pBtnChange[i]->EnableWindow ( false ) ;
		m_pBtnRemove[i]->EnableWindow ( false ) ;
		m_pImgCrown[i]->DelImageEffect ( "", 0 ) ;
		m_pImgCrown[i]->EnableWindow ( false ) ;
		m_pImgEffect[i]->EnableWindow ( false ) ;
		m_pBtnSecret[i]->EnableWindow ( false ) ;
		m_bStar[i] = false ;
		m_nState[i] = 0 ;
	}
	m_objEffect.Clear () ;
}

void CDlgCounsellor::UpdateSlots()
{
	if ( !m_bCreated )
		return ;
	this->ResetSlots () ;
	for ( int i = 0; i < m_nAmount; i++ )
	{
		m_pImgHead[i]->EnableWindow ( true ) ;
		m_pImgJsBG[i]->EnableWindow ( true ) ;
		m_pStaJsTitle[i]->EnableWindow ( true ) ;
		m_pStaLev_Star[i]->EnableWindow ( true ) ;
		m_pStaName[i]->EnableWindow ( true ) ;
		std::string strTip = "" ;
		m_nState[i] = CounsellorQuery ()->GetState ( i + 1, strTip ) ;
		switch ( m_nState[i] )
		{
		case CCounsellor::STATE_LOCKED:
			m_pImgJsBG[i]->InsertImage ( "counsellor-lock", 0, 0, 0, 0xFF ) ;
			break ;
		case CCounsellor::STATE_NONE:
			m_pImgJsBG[i]->InsertImage ( "counsellor-unopen", 0, 0, 0, 0xFF ) ;
			break ;
		case CCounsellor::STATE_TIP:
			this->SetSlotTitle ( i + 1 ) ;
			m_pBtnSecret[i]->EnableWindow ( true ) ;
			m_pImgJsBG[i]->InsertImage ( "counsellor-wenhao", 0, 0, 0, 0xFF ) ;
			break ;
		case CCounsellor::STATE_FREE:
			this->SetSlotTitle ( i + 1 ) ;
			m_pBtnSecret[i]->EnableWindow ( true ) ;
			m_pImgJsBG[i]->InsertImage ( "counsellor-unappoint", 0, 0, 0, 0xFF ) ;
			if ( !m_pImgJsBG[i]->TestImageEffect ( "unappoint" ) )
				m_pImgJsBG[i]->AddImageEffect ( "unappoint", 1, 0 ) ;
			m_pBtnSet[i]->EnableWindow ( true ) ;
			break ;
		case CCounsellor::STATE_ACTIVE:
			{
				this->SetSlotTitle ( i + 1 ) ;
				COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( i + 1 ) ;
				if ( pInfo == NULL )
					break ;
				m_pBtnSecret[i]->EnableWindow ( true ) ;
				m_pImgJsBG[i]->InsertImage ( "counsellor-kuang", 0, 0, 0, 0xFF ) ;
				CItem* pItem = g_objHero.GetListItem ( i, 0 ) ;
				if ( pItem != NULL && m_pImgHead[i] != NULL )
					m_pImgHead[i]->InsertImage ( NULL, pItem->GetID (), pItem->GetTypeID (), true, 0xFF ) ;
				m_pBtnChange[i]->EnableWindow ( true ) ;
				m_pBtnRemove[i]->EnableWindow ( true ) ;
				char szStar[64] = "" ;
				if ( pInfo->dwData8 % 10 == 0 && pInfo->ucData10 == 0 )
					strncpy ( szStar, GameDataSetQuery()->GetStr ( 140001 ), 63 ) ;
				else if ( pInfo->nStar >= 100 )
				{
					sprintf ( szStar, GameDataSetQuery()->GetStr ( 127388 ), pInfo->nStar / 100 ) ;
					m_bStar[i] = true ;
				}
				else
					strncpy ( szStar, ( const char* )RoleDataQuery()->GetGradeInfo ( pInfo->nStar ), 63 ) ;
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127389 ), pInfo->ucLevel, szStar ) ;
				m_pStaLev_Star[i]->SetWindowText ( szText ) ;
				m_pStaName[i]->SetWindowText ( pInfo->strName.c_str () ) ;
				m_pImgEffect[i]->EnableWindow ( true ) ;
				m_pImgHead[i]->InsertImage ( NULL, pInfo->idEudemon, pInfo->dwData8, false, 0xFF ) ;
				if ( ( int )pInfo->dwTime > 0 )
				{
					m_pImgCrown[i]->EnableWindow ( true ) ;
					DynaRankInfo* pRank = RoleDataQuery()->GetDynaRankInfo ( pInfo->dwTime + 1000, 0 ) ;
					if ( pRank != NULL )
						m_pImgCrown[i]->AddImageEffect ( pRank->setStr[0].c_str (), 1, 1 ) ;
				}
			}
			break ;
		}
	}
	if ( m_nChosen > 0 )
	{
		m_pImgJsBG[m_nChosen - 1]->AddImageEffect ( "petpanel", 1, 0 ) ;
		if ( m_bChosen[m_nChosen - 1] )
		{
			if ( m_pBtnSet[m_nChosen - 1]->IsWindowEnabled () )
				m_pBtnSet[m_nChosen - 1]->ChangeImage ( "counsellor-cancel" ) ;
			if ( m_bChosen[m_nChosen - 1] && m_pBtnChange[m_nChosen - 1]->IsWindowEnabled () )
				m_pBtnChange[m_nChosen - 1]->ChangeImage ( "counsellor-cancel" ) ;
		}
	}
}

CPoint CDlgCounsellor::ScreenToBg( int x, int y )
{
	int nWorldX, nWorldY ;
	g_objGameMap.Screen2World ( x, y, nWorldX, nWorldY ) ;
	int nBgX, nBgY ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	return CPoint ( nBgX, nBgY ) ;
}

void CDlgCounsellor::SetSlotTitle( int nKind )
{
	if ( m_pStaJsTitle[nKind - 1] != NULL )
		m_pStaJsTitle[nKind - 1]->SetWindowText ( GameDataSetQuery()->GetStr ( m_idName[nKind - 1] ) ) ;
}

void CDlgCounsellor::RelieveSlot( int nKind )
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27D, nKind ) ;
}

void CDlgCounsellor::ChooseChange( int nKind )
{
	if ( nKind < 1 || nKind > m_nAmount )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27E, -1 ) ;
	if ( m_bChosen[nKind - 1] )
	{
		m_pBtnSet[nKind - 1]->ChangeImage ( "counsellor-appoint" ) ;
		m_pBtnChange[nKind - 1]->ChangeImage ( "counsellor-change" ) ;
		this->ClearChoice ( nKind ) ;
		::PostCmd ( 1468, -3 ) ;
		return ;
	}
	if ( m_nChosen > 0 && m_nChosen != nKind )
	{
		m_pImgJsBG[m_nChosen - 1]->DelImageEffect ( "petpanel", 0 ) ;
		m_pBtnSet[m_nChosen - 1]->ChangeImage ( "counsellor-appoint" ) ;
		m_pBtnChange[m_nChosen - 1]->ChangeImage ( "counsellor-change" ) ;
		m_bChosen[m_nChosen - 1] = false ;
	}
	m_nChosen = nKind ;
	m_pImgJsBG[nKind - 1]->AddImageEffect ( "petpanel", 1, 0 ) ;
	m_pBtnChange[nKind - 1]->ChangeImage ( "counsellor-cancel" ) ;
	m_bChosen[nKind - 1] = true ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27E, nKind ) ;
	FeatureHubQuery ()->SendMsg1040Act1 ( nKind, 1 ) ;
}

void CDlgCounsellor::AskSecret( int nKind )
{
	::PostCmd ( 1898, nKind ) ;
}

void CDlgCounsellor::ChooseAppoint( int nKind )
{
	if ( nKind < 1 || nKind > m_nAmount )
		return ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27E, -1 ) ;
	if ( m_bChosen[nKind - 1] )
	{
		m_pBtnSet[nKind - 1]->ChangeImage ( "counsellor-appoint" ) ;
		m_pBtnChange[nKind - 1]->ChangeImage ( "counsellor-change" ) ;
		this->ClearChoice ( nKind ) ;
		::PostCmd ( 1468, -3 ) ;
		return ;
	}
	if ( m_nChosen > 0 && m_nChosen != nKind )
	{
		m_pImgJsBG[m_nChosen - 1]->DelImageEffect ( "petpanel", 0 ) ;
		m_pBtnSet[m_nChosen - 1]->ChangeImage ( "counsellor-appoint" ) ;
		m_pBtnChange[m_nChosen - 1]->ChangeImage ( "counsellor-change" ) ;
		m_bChosen[m_nChosen - 1] = false ;
	}
	m_nChosen = nKind ;
	m_pImgJsBG[nKind - 1]->AddImageEffect ( "petpanel", 1, 0 ) ;
	m_pBtnSet[nKind - 1]->ChangeImage ( "counsellor-cancel" ) ;
	m_bChosen[nKind - 1] = true ;
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x27E, nKind ) ;
	FeatureHubQuery ()->SendMsg1040Act1 ( nKind, 1 ) ;
}

const char* CDlgCounsellor::GetSlotHelp( int nKind )
{
	return GameDataSetQuery()->GetStr ( m_idHelp[nKind - 1] ) ;
}

void CDlgCounsellor::ShowAppointEffect( int nKind )
{
	m_pImgJsBG[nKind - 1]->AddImageEffect ( "cou-appoint", 0, 0 ) ;
}

void CDlgCounsellor::ShowRelieveEffect( int nKind )
{
	m_pImgJsBG[nKind - 1]->AddImageEffect ( "unappoint", 0, 0 ) ;
}

void CDlgCounsellor::ShowSlotTip( int x, int y )
{
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int nPosX = x ;
	int nPosY = y ;
	std::string strText ;
	strText = "" ;
	std::vector<std::string> setState ;
	CounsellorQuery ()->GetState ( m_nFocus, strText ) ;
	if ( strText.size () > 0 )
		::SplitText ( strText, setState ) ;
	strText = "" ;
	std::vector<std::string> setHelp ;
	strText = this->GetSlotHelp ( m_nFocus ) ;
	if ( strText.size () > 0 )
		::SplitText ( strText, setHelp ) ;
	strText = "" ;
	std::vector<std::string> setDesc ;
	strText = GameDataSetQuery()->GetStr ( m_idDesc[m_nFocus - 1] ) ;
	if ( strText.size () > 0 )
		::SplitText ( strText, setDesc ) ;
	int nStateAmount = setState.size () ;
	int nHelpAmount = setHelp.size () ;
	int nDescAmount = setDesc.size () ;
	int nWidth = atoi ( GameDataSetQuery()->GetStr ( 127464 ) ) ;
	DWORD dwColorState = strtol ( GameDataSetQuery()->GetStr ( 127465 ), NULL, 16 ) ;
	DWORD dwColorPet = strtol ( GameDataSetQuery()->GetStr ( 127466 ), NULL, 16 ) ;
	DWORD dwColorHelp = strtol ( GameDataSetQuery()->GetStr ( 127467 ), NULL, 16 ) ;
	DWORD dwColorDesc = strtol ( GameDataSetQuery()->GetStr ( 127468 ), NULL, 16 ) ;
	if ( nWidth == 0 )
		nWidth = 48 ;
	if ( dwColorState == 0 )
		dwColorState = 0xFFFFFF ;
	if ( dwColorPet == 0 )
		dwColorPet = 0xFFFFFF ;
	if ( dwColorHelp == 0 )
		dwColorHelp = 0xFFFFFF ;
	if ( dwColorDesc == 0 )
		dwColorDesc = 0xFFFFFF ;
	nWidth = nWidth * 6 + 20 ;
	int nHeight = ( nStateAmount + ( nDescAmount + nHelpAmount ) ) * 17 + 20 ;
	COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( m_nFocus ) ;
	if ( pInfo != NULL )
		nHeight += 150 ;
	if ( x + nWidth > CMyBitmap::GetScreenWidth () )
		nPosX = CMyBitmap::GetScreenWidth () - nWidth ;
	if ( y + nHeight > CMyBitmap::GetScreenHeight () )
		nPosY = CMyBitmap::GetScreenHeight () - nHeight ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
	pAni->ShowEx ( 0, nPosX, nPosY, rcSrc, nWidth, nHeight, 0xFF, 0 ) ;
	nPosX += 10 ;
	nPosY += 10 ;
	for ( int i = 0; i < nStateAmount; i++ )
	{
		CMyBitmap::ShowString ( nPosX, nPosY, dwColorState, setState[i].c_str (), NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
	if ( pInfo != NULL )
	{
		int nPetX = nPosX + 2 ;
		int nPetY = nPosY + 2 ;
		CMyPos posPet ;
		posPet.x = nPetX ;
		posPet.y = nPetY ;
		m_SimpleRole.ShowPet ( pInfo->dwData8 % 10000, posPet, 0, 0, 0, 1.0f ) ;
		int nTextX = nPetX + 130 ;
		char szText[64] = "" ;
		int nTextY = nPetY + 32 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127451 ), pInfo->strName.c_str () ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, dwColorPet, szText, NULL, 0, 0 ) ;
		nTextY += 17 ;
		ItemTypeInfo infoType ;
		if ( CItem::s_ItemData.GetItemTypeInfo ( pInfo->dwData8, infoType ) )
		{
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			const char* pszName = infoType.szName.GetString () ;
			sprintf ( szText, pDataSet->GetStr ( 127452 ), pszName ) ;
			CMyBitmap::ShowString ( nTextX, nTextY, dwColorPet, szText, NULL, 0, 0 ) ;
			nTextY += 17 ;
		}
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127453 ), pInfo->ucLevel ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, dwColorPet, szText, NULL, 0, 0 ) ;
		nTextY += 17 ;
		IMyGameData* pGameData = MyGameDataImpQuery () ;
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		const char* pszQuality = pGameData->GetOfficialTypeName ( pInfo->nStar, pInfo->dwData8, pInfo->ucData10 ) ;
		sprintf ( szText, pDataSet->GetStr ( 127454 ), pszQuality ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, dwColorPet, szText, NULL, 0, 0 ) ;
		nTextY += 17 ;
		if ( pInfo->dwData0C == g_objHero.GetID () )
		{
			IGameDataSet* pDataSet1 = GameDataSetQuery () ;
			IGameDataSet* pDataSet2 = GameDataSetQuery () ;
			const char* pszBag = pDataSet1->GetStr ( 127418 ) ;
			sprintf ( szText, pDataSet2->GetStr ( 127455 ), pszBag ) ;
		}
		else
		{
			IMyGameData* pGameData2 = MyGameDataImpQuery () ;
			IGameDataSet* pDataSet2 = GameDataSetQuery () ;
			const char* pszNpc = pGameData2->GetDepotNpcName ( pInfo->dwData0C ) ;
			sprintf ( szText, pDataSet2->GetStr ( 127455 ), pszNpc ) ;
		}
		CMyBitmap::ShowString ( nTextX, nTextY, dwColorPet, szText, NULL, 0, 0 ) ;
		nPosY += 150 ;
	}
	for ( int j = 0; j < nHelpAmount; j++ )
	{
		CMyBitmap::ShowString ( nPosX, nPosY, dwColorHelp, setHelp[j].c_str (), NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
	for ( int k = 0; k < nDescAmount; k++ )
	{
		CMyBitmap::ShowString ( nPosX, nPosY, dwColorDesc, setDesc[k].c_str (), NULL, 0, 0 ) ;
		nPosY += 17 ;
	}
}

void CDlgCounsellor::AskCrown( int nKind )
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 0x282, nKind ) ;
}

void CDlgCounsellor::UpdateInfo()
{
	for ( int i = 1; i <= m_nAmount; i++ )
	{
		COUNSELLOR_INFO* pInfo = CounsellorQuery ()->GetActiveByKind ( i ) ;
		if ( pInfo == NULL )
			continue ;
		CItem* pItem = g_objHero.GetItem ( pInfo->idEudemon, true ) ;
		if ( pItem == NULL )
			continue ;
		pInfo->dwData8 = pItem->GetTypeID () ;
		if ( pItem->GetTypeID () % 10 == 0
			&& ( pItem->QueryEudemonInfo () == NULL || pItem->QueryEudemonInfo ()->m_dwData274 == 0 ) )
		{
			pInfo->ucData10 = 0 ;
			pInfo->nStar = 0 ;
		}
		else
		{
			pInfo->ucData10 = 1 ;
			pInfo->nStar = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData2B0 : 0 ;
		}
		pInfo->ucLevel = ( unsigned char )pItem->GetAmountLimit () ;
		pInfo->strName = pItem->GetMonsterName () ;
		int nWord = pItem->GetWord17 () ;
		if ( nWord > 0 )
			pInfo->dwTime = nWord + 360000 ;
	}
}

void CDlgCounsellor::ClearChoice( int nKind )
{
	if ( !m_bCreated )
		return ;
	m_bChosen[nKind - 1] = false ;
	m_nChosen = 0 ;
	m_pImgJsBG[nKind - 1]->DelImageEffect ( "petpanel", 0 ) ;
}

void CDlgCounsellor::ArrangeSlots( int nColumns )
{
	for ( int n = 0; n < COUNSELLOR_SLOT_AMOUNT; n++ )
	{
		if ( m_pImgJsBG[n] == NULL )
			return ;
	}
	CRect rcBg, rcSet, rcChange, rcRemove, rcHead, rcTitle, rcCrown, rcSecret, rcStar, rcEffect, rcName ;
	::GetWindowRect ( m_pImgJsBG[0]->m_hWnd, rcBg ) ;
	::GetWindowRect ( m_pBtnSet[0]->m_hWnd, rcSet ) ;
	::GetWindowRect ( m_pBtnChange[0]->m_hWnd, rcChange ) ;
	::GetWindowRect ( m_pBtnRemove[0]->m_hWnd, rcRemove ) ;
	::GetWindowRect ( m_pImgHead[0]->m_hWnd, rcHead ) ;
	::GetWindowRect ( m_pStaJsTitle[0]->m_hWnd, rcTitle ) ;
	::GetWindowRect ( m_pImgCrown[0]->m_hWnd, rcCrown ) ;
	::GetWindowRect ( m_pBtnSecret[0]->m_hWnd, rcSecret ) ;
	::GetWindowRect ( m_pStaLev_Star[0]->m_hWnd, rcStar ) ;
	::GetWindowRect ( m_pImgEffect[0]->m_hWnd, rcEffect ) ;
	::GetWindowRect ( m_pStaName[0]->m_hWnd, rcName ) ;
	this->ScreenToClient ( rcBg ) ;
	this->ScreenToClient ( rcSet ) ;
	this->ScreenToClient ( rcChange ) ;
	this->ScreenToClient ( rcRemove ) ;
	this->ScreenToClient ( rcHead ) ;
	this->ScreenToClient ( rcTitle ) ;
	this->ScreenToClient ( rcCrown ) ;
	this->ScreenToClient ( rcSecret ) ;
	this->ScreenToClient ( rcStar ) ;
	this->ScreenToClient ( rcEffect ) ;
	this->ScreenToClient ( rcName ) ;
	int nStepX = rcBg.right - rcBg.left ;
	int nStepY = rcBg.bottom - rcBg.top ;
	int nRows = COUNSELLOR_SLOT_AMOUNT / nColumns + 1 ;
	int nOffsetY = 0 ;
	for ( int nRow = 0; nRow < nRows; nRow++ )
	{
		int nOffsetX = 0 ;
		for ( int nCol = 0; nCol < nColumns; nCol++ )
		{
			int k = nRow * nColumns + nCol ;
			if ( k != 0 )
			{
				if ( k >= COUNSELLOR_SLOT_AMOUNT )
					return ;
				m_pImgJsBG[k]->MoveImage ( rcBg.left + nOffsetX, rcBg.top + nOffsetY, rcBg.Width (), rcBg.Height (), true ) ;
				m_pBtnSet[k]->MoveWindow ( rcSet.left + nOffsetX, rcSet.top + nOffsetY, rcSet.Width (), rcSet.Height (), true ) ;
				m_pBtnChange[k]->MoveWindow ( rcChange.left + nOffsetX, rcChange.top + nOffsetY, rcChange.Width (), rcChange.Height (), true ) ;
				m_pBtnRemove[k]->MoveWindow ( rcRemove.left + nOffsetX, rcRemove.top + nOffsetY, rcRemove.Width (), rcRemove.Height (), true ) ;
				m_pImgHead[k]->MoveImage ( rcHead.left + nOffsetX, rcHead.top + nOffsetY, rcHead.Width (), rcHead.Height (), true ) ;
				m_pStaJsTitle[k]->MoveWindow ( rcTitle.left + nOffsetX, rcTitle.top + nOffsetY, rcTitle.Width (), rcTitle.Height (), true ) ;
				m_pImgCrown[k]->MoveImage ( rcCrown.left + nOffsetX, rcCrown.top + nOffsetY, rcCrown.Width (), rcCrown.Height (), true ) ;
				m_pBtnSecret[k]->MoveWindow ( rcSecret.left + nOffsetX, rcSecret.top + nOffsetY, rcSecret.Width (), rcSecret.Height (), true ) ;
				m_pStaLev_Star[k]->MoveWindow ( rcStar.left + nOffsetX, rcStar.top + nOffsetY, rcStar.Width (), rcStar.Height (), true ) ;
				m_pImgEffect[k]->MoveImage ( rcEffect.left + nOffsetX, rcEffect.top + nOffsetY, rcEffect.Width (), rcEffect.Height (), true ) ;
				m_pStaName[k]->MoveWindow ( rcName.left + nOffsetX, rcName.top + nOffsetY, rcName.Width (), rcName.Height (), true ) ;
			}
			nOffsetX += nStepX ;
		}
		nOffsetY += nStepY ;
	}
}
