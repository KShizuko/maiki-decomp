#include "stdafx.h"
#include "myshell.h"
#include "DlgTutor.h"

#include "Hero.h"
#include "GameMsg.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "BaseFunc.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTutor::CDlgTutor(CWnd* pParent )
	: CMyDialog(CDlgTutor::IDD, pParent)
{
	m_nMode = -1 ;
	m_nSort = -1 ;
	m_nPage = 0 ;
	m_strChatName = "" ;
	m_strMemberName = "" ;
	m_nData68 = 0 ;
	m_nData70 = 0 ;
	m_nData6C = 0 ;
	m_nData74 = 0 ;
	m_idMember = 0 ;
	m_nNextMode = -1 ;
	m_pChkTab[0] = &m_ChkContrib ;
	m_pChkTab[1] = &m_ChkOnlineRank ;
	m_pChkTab[2] = &m_ChkStudentRank ;
	m_pImgCrown[0] = &m_ImgCrown1 ;
	m_pImgCrown[1] = &m_ImgCrown2 ;
	m_pImgCrown[2] = &m_ImgCrown3 ;
	m_pBtnChat[0] = &m_BtnChat1 ;
	m_pBtnChat[1] = &m_BtnChat2 ;
	m_pBtnChat[2] = &m_BtnChat3 ;
	m_pBtnChat[3] = &m_BtnChat4 ;
	m_pBtnChat[4] = &m_BtnChat5 ;
	m_pBtnChat[5] = &m_BtnChat6 ;
	m_pBtnChat[6] = &m_BtnChat7 ;
	m_pBtnChat[7] = &m_BtnChat8 ;
	m_pBtnChat[8] = &m_BtnChat9 ;
	m_pBtnChat[9] = &m_BtnChat10 ;
	m_pImgRowBall[0] = &m_ImgRowBall1 ;
	m_pImgRowBall[1] = &m_ImgRowBall2 ;
	m_pImgRowBall[2] = &m_ImgRowBall3 ;
	m_pImgRowBall[3] = &m_ImgRowBall4 ;
	m_pImgRowBall[4] = &m_ImgRowBall5 ;
	m_pImgRowBall[5] = &m_ImgRowBall6 ;
	m_pImgRowBall[6] = &m_ImgRowBall7 ;
	m_pImgRowBall[7] = &m_ImgRowBall8 ;
	m_pImgRowBall[8] = &m_ImgRowBall9 ;
	m_pImgRowBall[9] = &m_ImgRowBall10 ;
	m_pBtnSos[0] = &m_BtnSos1 ;
	m_pBtnSos[1] = &m_BtnSos2 ;
	m_pBtnSos[2] = &m_BtnSos3 ;
	m_pBtnSos[3] = &m_BtnSos4 ;
	m_pBtnSos[4] = &m_BtnSos5 ;
	m_pBtnSos[5] = &m_BtnSos6 ;
	m_pBtnSos[6] = &m_BtnSos7 ;
	m_pBtnSos[7] = &m_BtnSos8 ;
	m_pBtnSos[8] = &m_BtnSos9 ;
	m_pBtnSos[9] = &m_BtnSos10 ;
	m_pImgLevelBall[0] = &m_ImgLevelBall1_1 ;
	m_pImgLevelBall[1] = &m_ImgLevelBall1_2 ;
	m_pImgLevelBall[2] = &m_ImgLevelBall2_1 ;
	m_pImgLevelBall[3] = &m_ImgLevelBall2_2 ;
	m_pImgLevelBall[4] = &m_ImgLevelBall3_1 ;
	m_pImgLevelBall[5] = &m_ImgLevelBall3_2 ;
	m_pImgLevelBall[6] = &m_ImgLevelBall4_1 ;
	m_pImgLevelBall[7] = &m_ImgLevelBall4_2 ;
	m_pImgLevelBall[8] = &m_ImgLevelBall5_1 ;
	m_pImgLevelBall[9] = &m_ImgLevelBall5_2 ;
	m_pStaLevel[0] = &m_StaLevel1 ;
	m_pStaLevel[1] = &m_StaLevel2 ;
	m_pStaLevel[2] = &m_StaLevel3 ;
	m_pStaLevel[3] = &m_StaLevel4 ;
	m_pStaLevel[4] = &m_StaLevel5 ;
	m_pStaLevelTx[0] = &m_StaLevelTx1 ;
	m_pStaLevelTx[1] = &m_StaLevelTx2 ;
	m_pStaLevelTx[2] = &m_StaLevelTx3 ;
	m_pStaLevelTx[3] = &m_StaLevelTx4 ;
	m_pStaLevelTx[4] = &m_StaLevelTx5 ;
}


void CDlgTutor::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1181, m_BtnClose2);
	DDX_Control(pDX, 3176, m_StaFriendExp);
	DDX_Control(pDX, 3177, m_ImgFriendExpball);
	DDX_Control(pDX, 3184, m_BtnFriendRank);
	DDX_Control(pDX, 1182, m_BtnFriendClaim);
	DDX_Control(pDX, 3173, m_StaPageNumT);
	DDX_Control(pDX, 3174, m_StaBlessFull);
	DDX_Control(pDX, 3172, m_StaExpFull);
	DDX_Control(pDX, 3175, m_StaEudFull);
	DDX_Control(pDX, 3170, m_BtnPageDownT);
	DDX_Control(pDX, 3171, m_BtnPageUpT);
	DDX_Control(pDX, 3169, m_ImgExpballL);
	DDX_Control(pDX, 3168, m_StaRankTitleBg);
	DDX_Control(pDX, 3167, m_BtnUpgrade);
	DDX_Control(pDX, 3166, m_BtnReturn);
	DDX_Control(pDX, 3145, m_StaGainTx);
	DDX_Control(pDX, 3144, m_StaGain);
	DDX_Control(pDX, 3155, m_StaLevelTx5);
	DDX_Control(pDX, 3154, m_StaLevelTx4);
	DDX_Control(pDX, 3153, m_StaLevelTx3);
	DDX_Control(pDX, 3152, m_StaLevelTx2);
	DDX_Control(pDX, 3151, m_StaLevelTx1);
	DDX_Control(pDX, 3150, m_StaLevel5);
	DDX_Control(pDX, 3149, m_StaLevel4);
	DDX_Control(pDX, 3148, m_StaLevel3);
	DDX_Control(pDX, 3147, m_StaLevel2);
	DDX_Control(pDX, 3146, m_StaLevel1);
	DDX_Control(pDX, 3165, m_ImgLevelBall5_2);
	DDX_Control(pDX, 3164, m_ImgLevelBall5_1);
	DDX_Control(pDX, 3163, m_ImgLevelBall4_2);
	DDX_Control(pDX, 3162, m_ImgLevelBall4_1);
	DDX_Control(pDX, 3161, m_ImgLevelBall3_2);
	DDX_Control(pDX, 3160, m_ImgLevelBall3_1);
	DDX_Control(pDX, 3159, m_ImgLevelBall2_2);
	DDX_Control(pDX, 3158, m_ImgLevelBall2_1);
	DDX_Control(pDX, 3157, m_ImgLevelBall1_2);
	DDX_Control(pDX, 3156, m_ImgLevelBall1_1);
	DDX_Control(pDX, 3134, m_BtnMiji);
	DDX_Control(pDX, 3133, m_ImgTip2Ball2);
	DDX_Control(pDX, 3132, m_ImgTip2Ball1);
	DDX_Control(pDX, 3130, m_ImgTutorExpball);
	DDX_Control(pDX, 3131, m_StaTip2);
	DDX_Control(pDX, 3127, m_StaTutorLevel);
	DDX_Control(pDX, 3125, m_StaTutorLevelTitle);
	DDX_Control(pDX, 3129, m_StaTutorExpTx);
	DDX_Control(pDX, 3128, m_StaTutorExp);
	DDX_Control(pDX, 3142, m_BtnSos9);
	DDX_Control(pDX, 3141, m_BtnSos8);
	DDX_Control(pDX, 3140, m_BtnSos7);
	DDX_Control(pDX, 3139, m_BtnSos6);
	DDX_Control(pDX, 3138, m_BtnSos5);
	DDX_Control(pDX, 3137, m_BtnSos4);
	DDX_Control(pDX, 3136, m_BtnSos3);
	DDX_Control(pDX, 3135, m_BtnSos2);
	DDX_Control(pDX, 3143, m_BtnSos10);
	DDX_Control(pDX, 3126, m_BtnSos1);
	DDX_Control(pDX, 3124, m_StaTipNoComment);
	DDX_Control(pDX, 3122, m_StaColIdentity);
	DDX_Control(pDX, 3120, m_StaColRank);
	DDX_Control(pDX, 3123, m_StaColContrib);
	DDX_Control(pDX, 3121, m_StaColName);
	DDX_Control(pDX, 3091, m_StaRankTitle);
	DDX_Control(pDX, 3104, m_StaPageNumL);
	DDX_Control(pDX, 3093, m_LstRank);
	DDX_Control(pDX, 3107, m_ImgCrown3);
	DDX_Control(pDX, 3105, m_ImgCrown1);
	DDX_Control(pDX, 3106, m_ImgCrown2);
	DDX_Control(pDX, 3110, m_ImgRowBall9);
	DDX_Control(pDX, 3118, m_ImgRowBall8);
	DDX_Control(pDX, 3117, m_ImgRowBall7);
	DDX_Control(pDX, 3116, m_ImgRowBall6);
	DDX_Control(pDX, 3115, m_ImgRowBall5);
	DDX_Control(pDX, 3114, m_ImgRowBall4);
	DDX_Control(pDX, 3113, m_ImgRowBall3);
	DDX_Control(pDX, 3112, m_ImgRowBall2);
	DDX_Control(pDX, 3119, m_ImgRowBall10);
	DDX_Control(pDX, 3111, m_ImgRowBall1);
	DDX_Control(pDX, 3108, m_BtnPageUpL);
	DDX_Control(pDX, 3109, m_BtnPageDownL);
	DDX_Control(pDX, 3092, m_BtnDropDown);
	DDX_Control(pDX, 3102, m_BtnChat9);
	DDX_Control(pDX, 3101, m_BtnChat8);
	DDX_Control(pDX, 3100, m_BtnChat7);
	DDX_Control(pDX, 3099, m_BtnChat6);
	DDX_Control(pDX, 3098, m_BtnChat5);
	DDX_Control(pDX, 3096, m_BtnChat3);
	DDX_Control(pDX, 3095, m_BtnChat2);
	DDX_Control(pDX, 3103, m_BtnChat10);
	DDX_Control(pDX, 3094, m_BtnChat1);
	DDX_Control(pDX, 3097, m_BtnChat4);
	DDX_Control(pDX, 3088, m_BtnRankExp);
	DDX_Control(pDX, 3090, m_BtnRankEud);
	DDX_Control(pDX, 3089, m_BtnRankBless);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 3075, m_StaTip1);
	DDX_Control(pDX, 3077, m_StaExpContribTx);
	DDX_Control(pDX, 3076, m_StaExpContrib);
	DDX_Control(pDX, 3081, m_StaEudContribTx);
	DDX_Control(pDX, 3080, m_StaEudContrib);
	DDX_Control(pDX, 3079, m_StaBlessContribTx);
	DDX_Control(pDX, 3078, m_StaBlessContrib);
	DDX_Control(pDX, 3087, m_ChkStudentRank);
	DDX_Control(pDX, 3085, m_ChkContrib);
	DDX_Control(pDX, 3086, m_ChkOnlineRank);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 3082, m_BtnClaimExp);
	DDX_Control(pDX, 3084, m_BtnClaimEud);
	DDX_Control(pDX, 3083, m_BtnClaimBless);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTutor, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(3083, OnBtnClaimBless)
	ON_BN_CLICKED(3084, OnBtnClaimEud)
	ON_BN_CLICKED(3082, OnBtnClaimExp)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(3085, OnChkContrib)
	ON_BN_CLICKED(3086, OnChkOnlineRank)
	ON_BN_CLICKED(3087, OnChkStudentRank)
	ON_BN_CLICKED(3088, OnBtnRankExp)
	ON_BN_CLICKED(3090, OnBtnRankEud)
	ON_BN_CLICKED(3089, OnBtnRankBless)
	ON_BN_CLICKED(3092, OnBtnDropDown)
	ON_BN_CLICKED(3109, OnBtnPageDownL)
	ON_BN_CLICKED(3108, OnBtnPageUp)
	ON_WM_DESTROY()
	ON_BN_CLICKED(3134, OnBtnMiji)
	ON_BN_CLICKED(3166, OnBtnReturn)
	ON_BN_CLICKED(3167, OnBtnUpgrade)
	ON_BN_CLICKED(3170, OnBtnPageDownT)
	ON_BN_CLICKED(3171, OnBtnPageUp)
	ON_BN_CLICKED(1182, OnBtnFriendClaim)
	ON_BN_CLICKED(3184, OnBtnFriendRank)
	ON_BN_CLICKED(1181, OnBtnClose)
END_MESSAGE_MAP()

BOOL CDlgTutor::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaExpContrib.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaExpContribTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBlessContrib.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBlessContribTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEudContrib.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEudContribTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTipNoComment.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPageNumL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaRankTitleBg.IsWindowEnabled () )
			m_StaRankTitleBg.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRankTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTip2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTutorLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTutorLevelTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTutorExpTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTutorExp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaBlessFull.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaExpFull.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaEudFull.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkContrib.IsWindowEnabled () )
			m_ChkContrib.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkOnlineRank.IsWindowEnabled () )
			m_ChkOnlineRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClaimExp.IsWindowEnabled () )
			m_BtnClaimExp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClaimBless.IsWindowEnabled () )
			m_BtnClaimBless.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnClaimEud.IsWindowEnabled () )
			m_BtnClaimEud.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnMiji.IsWindowEnabled () )
			m_BtnMiji.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRankExp.IsWindowEnabled () )
			m_BtnRankExp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRankBless.IsWindowEnabled () )
			m_BtnRankBless.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRankEud.IsWindowEnabled () )
			m_BtnRankEud.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaColRank.IsWindowEnabled () )
			m_StaColRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaColName.IsWindowEnabled () )
			m_StaColName.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaColIdentity.IsWindowEnabled () )
			m_StaColIdentity.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaColContrib.IsWindowEnabled () )
			m_StaColContrib.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDownL.IsWindowEnabled () )
			m_BtnPageDownL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUpL.IsWindowEnabled () )
			m_BtnPageUpL.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_LstRank.IsWindowEnabled () )
			m_LstRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDropDown.IsWindowEnabled () )
			m_BtnDropDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		int i ;
		for ( i = 0 ; i < CROWN_AMOUNT ; i ++ )
		{
			if ( m_pImgCrown[i]->IsWindowEnabled () )
				m_pImgCrown[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_BtnUpgrade.IsWindowEnabled () )
			m_BtnUpgrade.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGain.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaGainTx.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPageNumT.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( i = 0 ; i < LEVEL_ROW_AMOUNT ; i ++ )
		{
			m_pStaLevel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pStaLevelTx[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_BtnReturn.IsWindowEnabled () )
			m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkStudentRank.IsWindowEnabled () )
			m_ChkStudentRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgSortA.IsWindowEnabled () )
			m_DlgSortA.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgSortB.IsWindowEnabled () )
			m_DlgSortB.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDownT.IsWindowEnabled () )
			m_BtnPageDownT.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUpT.IsWindowEnabled () )
			m_BtnPageUpT.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgExpballL.IsWindowEnabled () )
			m_ImgExpballL.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaFriendExp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnFriendRank.IsWindowEnabled () )
			m_BtnFriendRank.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnFriendClaim.IsWindowEnabled () )
			m_BtnFriendClaim.Show ( m_Pnt.x, m_Pnt.y ) ;
		CRect rect ;
		if ( m_ImgExpballL.IsWindowEnabled () )
		{
			::GetWindowRect ( m_ImgExpballL.m_hWnd, rect ) ;
			CDlgTutor::ShowHoverTip ( rect ) ;
		}
		for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			if ( m_pBtnChat[i]->IsWindowEnabled () )
				m_pBtnChat[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pImgRowBall[i]->IsWindowEnabled () )
				m_pImgRowBall[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnSos[i]->IsWindowEnabled () )
				m_pBtnSos[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pImgRowBall[i]->IsWindowEnabled () )
				m_pImgRowBall[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pImgRowBall[i]->IsWindowEnabled () )
			{
				::GetWindowRect ( m_pImgRowBall[i]->m_hWnd, rect ) ;
				CDlgTutor::ShowHoverTip ( rect ) ;
			}
		}
		if ( m_nMode == 11 )
		{
			for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
			{
				if ( i % 2 != 0 )
				{
					if ( m_pImgLevelBall[i]->IsWindowEnabled () )
						m_pImgLevelBall[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pImgLevelBall[i]->IsWindowEnabled () )
					{
						::GetWindowRect ( m_pImgLevelBall[i]->m_hWnd, rect ) ;
						CDlgTutor::ShowHoverTip ( rect ) ;
					}
				}
			}
		}
		if ( m_nMode == 0 )
		{
			if ( m_ImgTip2Ball2.IsWindowEnabled () )
				m_ImgTip2Ball2.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_ImgTip2Ball2.IsWindowEnabled () )
			{
				::GetWindowRect ( m_ImgTip2Ball2.m_hWnd, rect ) ;
				CDlgTutor::ShowHoverTip ( rect ) ;
			}
			if ( m_ImgFriendExpball.IsWindowEnabled () )
				m_ImgFriendExpball.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_ImgFriendExpball.IsWindowEnabled () )
			{
				::GetWindowRect ( m_ImgFriendExpball.m_hWnd, rect ) ;
				CDlgTutor::ShowHoverTip ( rect ) ;
			}
		}
	}
	return true ;
}

BOOL CDlgTutor::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	m_nData68 = strtol ( GameDataSetQuery()->GetStr ( 161166 ), NULL, 10 ) ;
	if ( m_nData68 == 0 )
		m_nData68 = 285 ;
	m_nData6C = strtol ( GameDataSetQuery()->GetStr ( 161167 ), NULL, 10 ) ;
	if ( m_nData6C == 0 )
		m_nData68 = 260 ;
	m_nData70 = strtol ( GameDataSetQuery()->GetStr ( 161168 ), NULL, 10 ) ;
	if ( m_nData70 == 0 )
		m_nData70 = 325 ;
	m_nData74 = strtol ( GameDataSetQuery()->GetStr ( 161169 ), NULL, 10 ) ;
	if ( m_nData6C == 0 )
		m_nData74 = 300 ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_ChkContrib.Init ( rect.left, rect.top, "hiephoffswl", 2, "NULL" ) ;
	m_ChkOnlineRank.Init ( rect.left, rect.top, "hiephoffgx", 2, "NULL" ) ;
	m_ChkStudentRank.Init ( rect.left, rect.top, "hiephofftdg", 2, "NULL" ) ;
	m_ChkStudentRank.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161128 ), 0xFFFFFF ) ;
	m_StaTip1.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip1.SetFontName ( 1 ) ;
	m_StaTip1.SetFontSize ( 7, 14 ) ;
	m_StaTutorLevelTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTutorLevel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTutorLevel.SetFontColor ( 0xC69608 ) ;
	m_StaTutorExp.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTutorExpTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_ImgTutorExpball.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_StaTip2.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTip2.SetFontName ( 1 ) ;
	m_StaTip2.SetFontColor ( 0xFF00 ) ;
	m_ImgTip2Ball1.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_ImgTip2Ball2.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_StaExpContrib.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaExpContrib.SetFontColor ( 0xC69608 ) ;
	m_StaExpContribTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBlessContrib.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBlessContrib.SetFontColor ( 0xC69608 ) ;
	m_StaBlessContribTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEudContrib.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEudContrib.SetFontColor ( 0xC69608 ) ;
	m_StaEudContribTx.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnClaimExp.Init ( rect.left, rect.top, "Claimprize", 0, 0, "NULL", 0 ) ;
	m_BtnClaimExp.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161113 ), 0xFFFFFF ) ;
	m_BtnClaimBless.Init ( rect.left, rect.top, "Claimprize", 0, 0, "NULL", 0 ) ;
	m_BtnClaimBless.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161114 ), 0xFFFFFF ) ;
	m_BtnClaimEud.Init ( rect.left, rect.top, "Claimprize", 0, 0, "NULL", 0 ) ;
	m_BtnClaimEud.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161115 ), 0xFFFFFF ) ;
	m_BtnMiji.Init ( rect.left, rect.top, "Tutorial", 0, 0, "NULL", 0 ) ;
	m_ImgExpballL.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_StaExpFull.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaExpFull.SetFontColor ( 0xFF0000 ) ;
	m_StaEudFull.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaEudFull.SetFontColor ( 0xFF0000 ) ;
	m_StaBlessFull.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaBlessFull.SetFontColor ( 0xFF0000 ) ;
	m_StaTipNoComment.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaTipNoComment.SetFontName ( 1 ) ;
	m_StaTipNoComment.SetFontSize ( 7, 14 ) ;
	m_BtnRankExp.Init ( rect.left, rect.top, "hiephoffckp", 0, 0, "NULL", 0 ) ;
	m_BtnRankExp.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161125 ), 0xFFFFFF ) ;
	m_BtnRankBless.Init ( rect.left, rect.top, "hiephoffckp", 0, 0, "NULL", 0 ) ;
	m_BtnRankBless.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161126 ), 0xFFFFFF ) ;
	m_BtnRankEud.Init ( rect.left, rect.top, "hiephoffckp", 0, 0, "NULL", 0 ) ;
	m_BtnRankEud.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161127 ), 0xFFFFFF ) ;
	m_StaRankTitle.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaRankTitleBg.Init ( rect.left, rect.top, 0, NULL, "newliebiao", 0 ) ;
	m_StaRankTitleBg.SetWindowText ( "" ) ;
	m_StaColRank.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaColRank.SetFontColor ( 0xC69608 ) ;
	m_StaColRank.SetWindowText ( GameDataSetQuery()->GetStr ( 161131 ) ) ;
	m_StaColName.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaColName.SetFontColor ( 0xC69608 ) ;
	m_StaColName.SetWindowText ( GameDataSetQuery()->GetStr ( 161132 ) ) ;
	m_StaColIdentity.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaColIdentity.SetFontColor ( 0xC69608 ) ;
	m_StaColIdentity.SetWindowText ( GameDataSetQuery()->GetStr ( 161133 ) ) ;
	m_StaColContrib.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaColContrib.SetFontColor ( 0xC69608 ) ;
	m_StaColContrib.SetWindowText ( GameDataSetQuery()->GetStr ( 161134 ) ) ;
	int i ;
	for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pBtnChat[i]->Init ( rect.left, rect.top, "hiephoffsl", 0, 0, "NULL", 0 ) ;
		m_pImgRowBall[i]->Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
		m_pBtnSos[i]->Init ( rect.left, rect.top, "hiephofftd", 0, 0, "NULL", 0 ) ;
		m_pBtnSos[i]->SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161243 ), 0xFFFFFF ) ;
	}
	char szCrown[CROWN_AMOUNT][256] = { "hiephoffhg1", "hiephoffhg2", "hiephoffhg3" } ;
	for ( i = 0 ; i < CROWN_AMOUNT ; i ++ )
		m_pImgCrown[i]->Init ( rect.left, rect.top, szCrown[i], 2, -1, "NULL" ) ;
	m_StaPageNumL.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_BtnPageDownL.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnPageUpL.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	m_BtnDropDown.Init ( rect.left, rect.top, "PublicBtnPageD", 0, 0, "NULL", 0 ) ;
	m_LstRank.Init ( rect.left, rect.top, NULL, 2, 0, 1, NULL, 0 ) ;
	m_LstRank.SetListLine ( 4 ) ;
	m_LstRank.SetFontColor ( 0xFFFFFF ) ;
	m_LstRank.SetParentCob ( this ) ;
	char szColumn1[256] = "" ;
	char szColumn2[256] = "" ;
	char szColumn3[256] = "" ;
	strcpy ( szColumn1, GameDataSetQuery()->GetStr ( 161138 ) ) ;
	strcpy ( szColumn2, GameDataSetQuery()->GetStr ( 161139 ) ) ;
	strcpy ( szColumn3, GameDataSetQuery()->GetStr ( 161140 ) ) ;
	int nColumn3 = atoi ( szColumn3 ) ;
	int nColumn2 = atoi ( szColumn2 ) ;
	int nColumn1 = atoi ( szColumn1 ) ;
	m_LstRank.SetColumn ( 0, nColumn1, nColumn2, nColumn3 ) ;
	m_LstRank.SetListSize ( atoi ( GameDataSetQuery()->GetStr ( 161206 ) ), 0 ) ;
	m_DlgSortA.Register ( 490, this, 2, 0 ) ;
	m_DlgSortA.EnableWindow ( 0 ) ;
	m_DlgSortA.ShowWindow ( 5 ) ;
	m_DlgSortA.m_LstMsg.SetParentCob ( this ) ;
	m_DlgSortA.SetMode ( 2 ) ;
	m_DlgSortB.Register ( 490, this, 2, 0 ) ;
	m_DlgSortB.EnableWindow ( 0 ) ;
	m_DlgSortB.ShowWindow ( 5 ) ;
	m_DlgSortB.m_LstMsg.SetParentCob ( this ) ;
	m_DlgSortB.SetMode ( 3 ) ;
	m_StaGain.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaGainTx.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaGainTx.SetFontName ( 1 ) ;
	m_BtnPageDownT.Init ( rect.left, rect.top, "PublicTurnR", 0, 0, "NULL", 0 ) ;
	m_BtnPageUpT.Init ( rect.left, rect.top, "PublicTurnL", 0, 0, "NULL", 0 ) ;
	for ( i = 0 ; i < LEVEL_ROW_AMOUNT ; i ++ )
	{
		m_pStaLevel[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaLevelTx[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	}
	for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
		m_pImgLevelBall[i]->Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_BtnReturn.Init ( rect.left, rect.top, "return", 0, 0, "NULL", 0 ) ;
	m_BtnUpgrade.Init ( rect.left, rect.top, "newup", 0, 0, "NULL", 0 ) ;
	m_StaPageNumT.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaFriendExp.Init ( rect.left, rect.top, 2, NULL, "NULL", 0 ) ;
	m_StaFriendExp.SetStaticPosType ( 0 ) ;
	m_StaFriendExp.SetFontColor ( 0xC69608 ) ;
	m_StaFriendExp.SetFontSize ( 7, 14 ) ;
	m_StaFriendExp.SetFontName ( 0 ) ;
	m_ImgFriendExpball.Init ( rect.left, rect.top, "hieEXPball", 2, -1, "NULL" ) ;
	m_BtnFriendRank.Init ( rect.left, rect.top, "hiephoffckp", 0, 0, "NULL", 0 ) ;
	m_BtnFriendClaim.Init ( rect.left, rect.top, "Claimprize", 0, 0, "NULL", 0 ) ;
	m_BtnClose2.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_strBg = "newmostlydiban" ;
	return TRUE ;
}

void CDlgTutor::SetMode ( int nMode )
{
	if ( !m_bCreated )
		return ;
	m_strChatName = "" ;
	m_nMode = nMode ;
	m_strBg = "newmostlydiban" ;
	if ( nMode == 2 || nMode == 5 || nMode == 8 )
		m_nSort = 0 ;
	else if ( nMode == 3 || nMode == 6 || nMode == 9 )
		m_nSort = 1 ;
	else if ( nMode == 4 || nMode == 7 || nMode == 10 )
		m_nSort = 2 ;
	if ( CDlgTutor::IsListB4 () && FeatureHubQuery ()->CountMemberB4 ( m_nSort ) <= 0 )
	{
		if ( FeatureHubQuery ()->CountMemberB4 ( 0 ) > 0 )
		{
			m_nMode = 5 ;
			m_nSort = 0 ;
		}
		else if ( FeatureHubQuery ()->CountMemberB4 ( 1 ) > 0 )
		{
			m_nMode = 6 ;
			m_nSort = 1 ;
		}
		else if ( FeatureHubQuery ()->CountMemberB4 ( 2 ) > 0 )
		{
			m_nMode = 7 ;
			m_nSort = 2 ;
		}
	}
	else if ( CDlgTutor::IsListC4 () && FeatureHubQuery ()->CountMemberC4 ( m_nSort ) <= 0 )
	{
		if ( FeatureHubQuery ()->CountMemberC4 ( 0 ) > 0 )
		{
			m_nMode = 8 ;
			m_nSort = 0 ;
		}
		else if ( FeatureHubQuery ()->CountMemberC4 ( 1 ) > 0 )
		{
			m_nMode = 9 ;
			m_nSort = 1 ;
		}
		else if ( FeatureHubQuery ()->CountMemberC4 ( 2 ) > 0 )
		{
			m_nMode = 10 ;
			m_nSort = 2 ;
		}
	}
	m_StaTitle.SetWindowText ( NULL ) ;
	m_StaTip1.SetWindowText ( NULL ) ;
	m_StaExpContrib.SetWindowText ( NULL ) ;
	m_StaExpContribTx.SetWindowText ( NULL ) ;
	m_StaBlessContrib.SetWindowText ( NULL ) ;
	m_StaBlessContribTx.SetWindowText ( NULL ) ;
	m_StaEudContrib.SetWindowText ( NULL ) ;
	m_StaEudContribTx.SetWindowText ( NULL ) ;
	m_StaTipNoComment.SetWindowText ( NULL ) ;
	m_StaPageNumL.SetWindowText ( NULL ) ;
	m_StaRankTitle.SetWindowText ( NULL ) ;
	m_StaFriendExp.SetWindowText ( NULL ) ;
	m_StaExpFull.SetWindowText ( NULL ) ;
	m_StaEudFull.SetWindowText ( NULL ) ;
	m_StaBlessFull.SetWindowText ( NULL ) ;
	m_StaTutorExp.SetWindowText ( NULL ) ;
	m_StaTutorExpTx.SetWindowText ( NULL ) ;
	m_StaTutorLevelTitle.SetWindowText ( NULL ) ;
	m_StaTutorLevel.SetWindowText ( NULL ) ;
	m_StaTip2.SetWindowText ( NULL ) ;
	m_StaGain.SetWindowText ( NULL ) ;
	m_StaGainTx.SetWindowText ( NULL ) ;
	m_StaPageNumT.SetWindowText ( NULL ) ;
	int i ;
	for ( i = 0 ; i < LEVEL_ROW_AMOUNT ; i ++ )
	{
		m_pStaLevel[i]->SetWindowText ( NULL ) ;
		m_pStaLevelTx[i]->SetWindowText ( NULL ) ;
	}
	BOOL bChecks = FALSE ;
	BOOL bClaims = FALSE ;
	BOOL bOnline = FALSE ;
	BOOL bList = FALSE ;
	BOOL bLevels = FALSE ;
	switch ( nMode )
	{
	case 0:
		m_strBg = "newmostlydiban" ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161123 ) ) ;
		bClaims = TRUE ;
		bChecks = TRUE ;
		break ;
	case 1:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161124 ) ) ;
		bChecks = TRUE ;
		bOnline = TRUE ;
		break ;
	case 2:
	case 3:
	case 4:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161124 ) ) ;
		bChecks = TRUE ;
		bList = FeatureHubQuery ()->CountMemberA4 ( m_nSort ) > 0 ;
		break ;
	case 5:
	case 6:
	case 7:
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161144 ) ) ;
		bChecks = TRUE ;
		bList = FeatureHubQuery ()->CountMemberB4 ( m_nSort ) > 0 ;
		break ;
	case 8:
	case 9:
	case 10:
		bList = FeatureHubQuery ()->CountMemberC4 ( m_nSort ) > 0 ;
		break ;
	case 11:
		m_strBg = "hier_mijiBG" ;
		bLevels = TRUE ;
		break ;
	}
	m_ChkContrib.EnableWindow ( bChecks ) ;
	m_ChkOnlineRank.EnableWindow ( bChecks ) ;
	m_ChkStudentRank.EnableWindow ( bChecks ) ;
	m_BtnUpgrade.EnableWindow ( bClaims ) ;
	m_BtnClaimExp.EnableWindow ( bClaims ) ;
	m_BtnClaimBless.EnableWindow ( bClaims ) ;
	m_BtnClaimEud.EnableWindow ( bClaims ) ;
	m_ImgTutorExpball.EnableWindow ( bClaims ) ;
	m_ImgTip2Ball1.EnableWindow ( bClaims ) ;
	m_ImgTip2Ball2.EnableWindow ( bClaims ) ;
	m_BtnMiji.EnableWindow ( bClaims ) ;
	m_ImgExpballL.EnableWindow ( bClaims ) ;
	m_ImgFriendExpball.EnableWindow ( false ) ;
	m_BtnFriendRank.EnableWindow ( false ) ;
	m_BtnFriendClaim.EnableWindow ( false ) ;
	m_BtnMiji.SetCurFrame ( 0 ) ;
	m_BtnClaimExp.SetCurFrame ( 0 ) ;
	m_BtnClaimBless.SetCurFrame ( 0 ) ;
	m_BtnClaimEud.SetCurFrame ( 0 ) ;
	m_BtnUpgrade.SetCurFrame ( 0 ) ;
	m_BtnRankExp.EnableWindow ( false ) ;
	m_BtnRankBless.EnableWindow ( false ) ;
	m_BtnRankEud.EnableWindow ( false ) ;
	m_BtnRankExp.EnableWindow ( bOnline ) ;
	m_BtnRankBless.EnableWindow ( bOnline ) ;
	m_BtnRankEud.EnableWindow ( bOnline ) ;
	m_StaColRank.EnableWindow ( bList ) ;
	m_StaColName.EnableWindow ( bList ) ;
	m_StaColIdentity.EnableWindow ( bList ) ;
	m_StaColContrib.EnableWindow ( bList ) ;
	m_LstRank.EnableWindow ( bList ) ;
	m_BtnDropDown.EnableWindow ( bList ) ;
	m_StaRankTitleBg.EnableWindow ( bList ) ;
	m_DlgSortA.EnableWindow ( 0 ) ;
	m_DlgSortB.EnableWindow ( 0 ) ;
	m_BtnPageDownL.EnableWindow ( false ) ;
	m_BtnPageUpL.EnableWindow ( false ) ;
	for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
	{
		m_pBtnChat[i]->EnableWindow ( false ) ;
		m_pImgRowBall[i]->EnableWindow ( false ) ;
		m_pBtnSos[i]->EnableWindow ( false ) ;
	}
	for ( i = 0 ; i < CROWN_AMOUNT ; i ++ )
		m_pImgCrown[i]->EnableWindow ( false ) ;
	for ( i = 0 ; i < ROW_AMOUNT ; i ++ )
		m_pImgLevelBall[i]->EnableWindow ( bLevels ) ;
	m_BtnReturn.EnableWindow ( bLevels ) ;
	m_BtnPageDownT.EnableWindow ( false ) ;
	m_BtnPageUpT.EnableWindow ( false ) ;
}

void CDlgTutor::Refresh()
{
	CDlgTutor::SetMode ( m_nMode ) ;
	switch ( m_nMode )
	{
	case 0:
	case 1:
		{
			int nDataD4 = 0 ;
			float fData20 = 0 ;
			int nDataD8 = 0 ;
			float fDataDC = 0 ;
			if ( m_nMode == 0 )
			{
				CDlgTutor::ShowContribLabels () ;
				m_StaTutorLevelTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161189 ) ) ;
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 61122 ), g_objHero.GetTutorLevel () + 1 ) ;
				m_StaTutorLevel.SetWindowText ( szText ) ;
				m_StaTutorExp.SetWindowText ( GameDataSetQuery()->GetStr ( 161190 ) ) ;
				sprintf ( szText, "%d", g_objHero.GetTutorExp () / 6 ) ;
				m_StaTutorExpTx.SetWindowText ( szText ) ;
				IMyGameData* pGameData = MyGameDataImpQuery () ;
				TUTORTYPE_INFO* pInfo = pGameData->GetTutorType ( g_objHero.GetTutorLevel () + 1 ) ;
				if ( pInfo )
				{
					sprintf ( szText, GameDataSetQuery()->GetStr ( 161191 ), g_objHero.GetTutorLevel () + 1, pInfo->ucFetchFactor ) ;
					m_StaTip2.SetWindowText ( szText ) ;
				}
				FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fDataDC ) ;
				if ( g_objHero.GetTutorLevel () + 1 < 10 )
				{
					IMyGameData* pGameData2 = MyGameDataImpQuery () ;
					TUTORTYPE_INFO* pNext = pGameData2->GetTutorType ( g_objHero.GetTutorLevel () + 2 ) ;
					if ( pNext )
					{
						if ( g_objHero.GetTutorExp () >= pNext->usExpNeed
							&& g_objHero.GetLev () >= pNext->ucLevNeed )
							m_BtnUpgrade.ChangeImage ( "newup" ) ;
						else
							m_BtnUpgrade.ChangeImage ( "newup_gray" ) ;
						m_BtnUpgrade.EnableWindow ( true ) ;
						char szTip[256] = "" ;
						if ( pNext->ucLevNeed )
							sprintf ( szTip, GameDataSetQuery()->GetStr ( 161207 ), g_objHero.GetTutorLevel () + 2, pNext->ucLevNeed,
								pNext->usExpNeed / 6, pNext->ucFetchFactor, g_objHero.GetTutorLevel () + 2, pNext->ucStudentNum ) ;
						else
							sprintf ( szTip, GameDataSetQuery()->GetStr ( 161238 ), g_objHero.GetTutorLevel () + 2, pNext->usExpNeed / 6,
								pNext->ucFetchFactor, g_objHero.GetTutorLevel () + 2, pNext->ucStudentNum ) ;
						m_BtnUpgrade.SetTipShow ( szTip, 0xFFFFFF ) ;
					}
				}
				else
				{
					m_BtnUpgrade.EnableWindow ( false ) ;
				}
				__int64 i64Exp = FeatureHubQuery ()->GetData20 () ;
				if ( i64Exp > 0 )
				{
					char szExp[256] ;
					sprintf ( szExp, GameDataSetQuery()->GetStr ( 161285 ), ( double )i64Exp * ( double )( 1.0f / 6000 ) ) ;
					m_StaFriendExp.SetWindowText ( szExp ) ;
					m_ImgFriendExpball.EnableWindow ( true ) ;
					m_BtnFriendRank.EnableWindow ( true ) ;
					m_BtnFriendClaim.EnableWindow ( true ) ;
				}
				else
				{
					if ( g_objHero.GetFriendAmount ( 0 ) > 0 )
						m_StaFriendExp.SetWindowText ( GameDataSetQuery()->GetStr ( 145927 ) ) ;
					else
						m_StaFriendExp.SetWindowText ( GameDataSetQuery()->GetStr ( 145926 ) ) ;
				}
			}
			else if ( m_nMode == 1 )
			{
				if ( FeatureHubQuery ()->CountMemberA4 ( 0 ) > 0
					|| FeatureHubQuery ()->CountMemberA4 ( 1 ) > 0
					|| FeatureHubQuery ()->CountMemberA4 ( 2 ) > 0 )
				{
					CDlgTutor::ShowContribLabels () ;
					m_StaTip1.SetWindowText ( GameDataSetQuery()->GetStr ( 161129 ) ) ;
					FeatureHubQuery ()->SumMemberA4 ( &fData20, &nDataD8, &fDataDC ) ;
				}
				else
				{
					m_StaTipNoComment.SetWindowText ( GameDataSetQuery()->GetStr ( 161149 ) ) ;
					m_BtnRankExp.EnableWindow ( false ) ;
					m_BtnRankBless.EnableWindow ( false ) ;
					m_BtnRankEud.EnableWindow ( false ) ;
					return ;
				}
			}
			char szText2[256] = "" ;
			if ( m_nMode == 1 )
				sprintf ( szText2, GameDataSetQuery()->GetStr ( 161109 ), ( double )fData20 ) ;
			else
				sprintf ( szText2, GameDataSetQuery()->GetStr ( 161232 ), ( double )nDataD4 * ( double )( 1.0f / 600 ) ) ;
			m_StaExpContribTx.SetWindowText ( szText2 ) ;
			sprintf ( szText2, GameDataSetQuery()->GetStr ( 161111 ), nDataD8 ) ;
			m_StaBlessContribTx.SetWindowText ( szText2 ) ;
			sprintf ( szText2, GameDataSetQuery()->GetStr ( 161112 ), ( double )fDataDC ) ;
			m_StaEudContribTx.SetWindowText ( szText2 ) ;
			if ( nDataD4 >= 60000 )
				m_StaExpFull.SetWindowText ( GameDataSetQuery()->GetStr ( 161241 ) ) ;
			if ( nDataD8 >= 720 )
				m_StaBlessFull.SetWindowText ( GameDataSetQuery()->GetStr ( 161241 ) ) ;
			if ( ( int )fDataDC >= 360 )
				m_StaEudFull.SetWindowText ( GameDataSetQuery()->GetStr ( 161241 ) ) ;
		}
		break ;
	case 2:
	case 3:
	case 4:
		{
			::SendMessage ( m_LstRank.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			float fData20 = 0 ;
			int nData28 = 0 ;
			float fData24 = 0 ;
			FeatureHubQuery ()->SumMemberA4 ( &fData20, &nData28, &fData24 ) ;
			if ( FeatureHubQuery ()->CountMemberA4 ( m_nSort ) <= 0 )
			{
				m_StaTipNoComment.SetWindowText ( GameDataSetQuery()->GetStr ( 161130 ) ) ;
				return ;
			}
			if ( m_nMode == 2 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161135 ) ) ;
			else if ( m_nMode == 3 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161136 ) ) ;
			else if ( m_nMode == 4 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161137 ) ) ;
			int nAmount = FeatureHubQuery ()->CountMemberA4 ( m_nSort ) ;
			int nStart = m_nPage * 10 ;
			int nEnd = nAmount ;
			if ( nAmount - nStart > 10 )
				nEnd = nStart + 10 ;
			for ( int i = nStart ; i < nEnd ; i ++ )
			{
				int nRank = i + 1 ;
				FEATUREHUB_MEMBER* pMember = FeatureHubQuery ()->GetSortedMemberA4 ( m_nSort, i ) ;
				if ( pMember == NULL )
					continue ;
				if ( m_nMode == 3 && pMember->nData1C == 16 )
					continue ;
				char szLine[256] = "" ;
				char szIdentity[256] = "" ;
				if ( pMember->nData1C == 8 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161141 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				else if ( pMember->nData1C == 16 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161142 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				char szValue[256] = "" ;
				if ( m_nMode == 2 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161143 ), ( double )pMember->fData20 ) ;
				else if ( m_nMode == 3 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161111 ), pMember->nData28 ) ;
				else if ( m_nMode == 4 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161112 ), ( double )pMember->fData24 ) ;
				sprintf ( szLine, "%-3d%-18s%-16s%-16s", nRank, pMember->strName.c_str (), szIdentity, szValue ) ;
				int nRow = i % 10 ;
				if ( m_nMode == 2 )
					m_pImgRowBall[nRow]->EnableWindow ( true ) ;
				if ( nRank >= 1 && nRank < 4 )
					m_pImgCrown[nRow]->EnableWindow ( true ) ;
				int nIndex = ( int )::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				if ( pMember->bOnline )
				{
					m_LstRank.SetListRealIndex ( nIndex, 1 ) ;
					m_pBtnChat[nRow]->EnableWindow ( true ) ;
				}
				else
				{
					m_LstRank.SetListRealIndex ( nIndex, -1 ) ;
				}
			}
			CDlgTutor::SetListPage ( m_nSort ) ;
		}
		break ;
	case 5:
	case 6:
	case 7:
		{
			::SendMessage ( m_LstRank.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			if ( FeatureHubQuery ()->CountMemberB4 ( m_nSort ) <= 0 )
			{
				m_StaTipNoComment.SetWindowText ( GameDataSetQuery()->GetStr ( 161149 ) ) ;
				return ;
			}
			if ( m_nMode == 5 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161145 ) ) ;
			else if ( m_nMode == 6 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161146 ) ) ;
			else if ( m_nMode == 7 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161147 ) ) ;
			int nAmount = FeatureHubQuery ()->CountMemberB4 ( m_nSort ) ;
			int nStart = m_nPage * 10 ;
			int nEnd = nAmount ;
			if ( nAmount - nStart > 10 )
				nEnd = nStart + 10 ;
			for ( int i = nStart ; i < nEnd ; i ++ )
			{
				int nRank = i + 1 ;
				FEATUREHUB_MEMBER* pMember = FeatureHubQuery ()->GetSortedMemberB4 ( m_nSort, i ) ;
				if ( pMember == NULL )
					continue ;
				if ( m_nMode == 6 && pMember->nData1C == 16 )
					continue ;
				char szLine[256] = "" ;
				char szIdentity[256] = "" ;
				if ( pMember->nData1C == 8 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161141 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				else if ( pMember->nData1C == 16 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161142 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				char szValue[256] = "" ;
				if ( m_nMode == 5 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161143 ), ( double )pMember->fData20 ) ;
				else if ( m_nMode == 6 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161111 ), pMember->nData28 ) ;
				else if ( m_nMode == 7 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161112 ), ( double )pMember->fData24 ) ;
				sprintf ( szLine, "%-3d%-18s%-16s%-16s", nRank, pMember->strName.c_str (), szIdentity, szValue ) ;
				int nRow = i % 10 ;
				if ( m_nMode == 5 )
					m_pImgRowBall[nRow]->EnableWindow ( true ) ;
				if ( nRank >= 1 && nRank < 4 )
					m_pImgCrown[nRow]->EnableWindow ( true ) ;
				if ( pMember->nData1C == 8 )
					m_pBtnSos[nRow]->EnableWindow ( true ) ;
				int nIndex = ( int )::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				if ( pMember->bOnline )
				{
					m_LstRank.SetListRealIndex ( nIndex, 1 ) ;
					m_pBtnChat[nRow]->EnableWindow ( true ) ;
				}
				else
				{
					m_LstRank.SetListRealIndex ( nIndex, -1 ) ;
				}
			}
			CDlgTutor::SetListPage ( m_nSort ) ;
		}
		break ;
	case 8:
	case 9:
	case 10:
		{
			::SendMessage ( m_LstRank.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
			if ( FeatureHubQuery ()->CountMemberC4 ( m_nSort ) <= 0 )
			{
				m_StaTipNoComment.SetWindowText ( GameDataSetQuery()->GetStr ( 161218 ) ) ;
				return ;
			}
			if ( m_strMemberName.size () > 0 )
			{
				char szTitle[256] = "" ;
				sprintf ( szTitle, GameDataSetQuery()->GetStr ( 161150 ), m_strMemberName.c_str () ) ;
				m_StaTitle.SetWindowText ( szTitle ) ;
			}
			if ( m_nMode == 8 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161145 ) ) ;
			else if ( m_nMode == 9 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161146 ) ) ;
			else if ( m_nMode == 10 )
				m_StaRankTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161147 ) ) ;
			int nAmount = FeatureHubQuery ()->CountMemberC4 ( m_nSort ) ;
			int nStart = m_nPage * 10 ;
			int nEnd = nAmount ;
			if ( nAmount - nStart > 10 )
				nEnd = nStart + 10 ;
			for ( int i = nStart ; i < nEnd ; i ++ )
			{
				int nRank = i + 1 ;
				FEATUREHUB_MEMBER* pMember = FeatureHubQuery ()->GetSortedMemberC4 ( m_nSort, i ) ;
				if ( pMember == NULL )
					continue ;
				if ( m_nMode == 9 && pMember->nData1C == 16 )
					continue ;
				char szLine[256] = "" ;
				char szIdentity[256] = "" ;
				if ( pMember->nData1C == 8 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161141 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				else if ( pMember->nData1C == 16 )
				{
					strncpy ( szIdentity, GameDataSetQuery()->GetStr ( 161142 ), 255 ) ;
					szIdentity[255] = 0 ;
				}
				char szValue[256] = "" ;
				if ( m_nMode == 8 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161143 ), ( double )pMember->fData20 ) ;
				else if ( m_nMode == 9 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161111 ), pMember->nData28 ) ;
				else if ( m_nMode == 10 )
					sprintf ( szValue, GameDataSetQuery()->GetStr ( 161112 ), ( double )pMember->fData24 ) ;
				sprintf ( szLine, "%-3d%-18s%-16s%-16s", nRank, pMember->strName.c_str (), szIdentity, szValue ) ;
				int nRow = i % 10 ;
				if ( m_nMode == 8 )
					m_pImgRowBall[nRow]->EnableWindow ( true ) ;
				if ( nRank >= 1 && nRank < 4 )
					m_pImgCrown[nRow]->EnableWindow ( true ) ;
				int nIndex = ( int )::SendMessage ( m_LstRank.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
				if ( pMember->bOnline )
				{
					m_LstRank.SetListRealIndex ( nIndex, 1 ) ;
					m_pBtnChat[nRow]->EnableWindow ( true ) ;
				}
				else
				{
					m_LstRank.SetListRealIndex ( nIndex, -1 ) ;
				}
			}
			CDlgTutor::SetListPage ( -1 ) ;
		}
		break ;
	case 11:
		{
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161204 ) ) ;
			m_StaGain.SetWindowText ( GameDataSetQuery()->GetStr ( 161192 ) ) ;
			std::string strText = GameDataSetQuery()->GetStr ( 161193 ) ;
			CMyShellApp::StringChange ( strText.c_str (), 0 ) ;
			m_StaGainTx.SetWindowText ( strText.c_str () ) ;
			int nAmount = MyGameDataImpQuery ()->GetTutorTypeAmount () ;
			int nStart = m_nPage * 5 ;
			int nEnd ;
			if ( nAmount - nStart > 5 )
				nEnd = nStart + 5 ;
			else
				nEnd = nAmount ;
			for ( int i = nStart ; i < nEnd ; i ++ )
			{
				TUTORTYPE_INFO* pInfo = MyGameDataImpQuery ()->GetTutorType ( i + 1 ) ;
				if ( pInfo == NULL )
					continue ;
				int nRow = i % 5 ;
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161236 ), pInfo->usTutorLev ) ;
				m_pStaLevel[nRow]->SetWindowText ( szText ) ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161237 ), pInfo->ucFetchFactor ) ;
				m_pStaLevelTx[nRow]->SetWindowText ( szText ) ;
			}
			int nPages ;
			if ( nAmount % 5 == 0 )
				nPages = nAmount / 5 ;
			else
				nPages = nAmount / 5 + 1 ;
			m_BtnPageUpT.EnableWindow ( m_nPage + 1 > 1 ) ;
			m_BtnPageDownT.EnableWindow ( m_nPage + 1 < nPages ) ;
			char szPage[256] = "" ;
			sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
			m_StaPageNumT.SetWindowText ( szPage ) ;
		}
		break ;
	}
}

void CDlgTutor::OnBtnClaimBless()
{
	int nDataD4 = 0 ;
	int nDataD8 ;
	float fDataDC ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fDataDC ) ;
	if ( nDataD8 <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161117 ) ;
		return ;
	}
	if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
	{
		FeatureHubQuery ()->Send1032Query ( 1, 0, 0 ) ;
		FeatureHubQuery ()->Send1032_6B () ;
	}
	else
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161121 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	}
}

void CDlgTutor::OnBtnClaimEud()
{
	if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
	{
		int nDataD4 = 0 ;
		int nDataD8 = 0 ;
		float fDataDC = 0 ;
		FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fDataDC ) ;
		if ( ( int )fDataDC < 1 )
		{
			::PostCmd ( CMD_NORMAL + 197, 161118 ) ;
			return ;
		}
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161122 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 617, 0 ) ;
	}
	else
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161235 ), 2005, 0xFF0000, 0, 0, 0 ) ;
	}
}

void CDlgTutor::OnBtnClaimExp()
{
	int nDataD4 = 0 ;
	int nDataD8 = 0 ;
	float fDataDC = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nDataD8, &fDataDC ) ;
	if ( nDataD4 <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161231 ) ;
		return ;
	}
	if ( FeatureHubQuery ()->GetTutorValue () <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161116 ) ;
		return ;
	}
	if ( nDataD4 > 0 && FeatureHubQuery ()->GetTutorValue () > 0 )
	{
		if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
		{
			if ( g_objHero.GetNextLevelExp ( 0, g_objHero.GetLev () ) == 0 )
			{
				::PostCmd ( CMD_NORMAL + 197, 161120 ) ;
				return ;
			}
			FeatureHubQuery ()->Send1032Query ( 0, 0, 0 ) ;
			FeatureHubQuery ()->Send1032_6B () ;
		}
		else
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161119 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		}
	}
}

void CDlgTutor::OnBtnHelp()
{
}

void CDlgTutor::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgTutor::OnChkContrib()
{
	CDlgTutor::SetTab ( 0 ) ;
	m_nMode = 0 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::OnChkOnlineRank()
{
	CDlgTutor::SetTab ( 1 ) ;
	m_nMode = 1 ;
	m_nPage = 0 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::OnChkStudentRank()
{
	CDlgTutor::SetTab ( 2 ) ;
	m_nMode = 5 ;
	FeatureHubQuery ()->ResetMemberB4 () ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::OnBtnRankExp()
{
	if ( FeatureHubQuery ()->CountMemberA4 ( 0 ) <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
		return ;
	}
	m_nPage = 0 ;
	m_nMode = 2 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::OnBtnRankEud()
{
	if ( FeatureHubQuery ()->CountMemberA4 ( 2 ) <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
		return ;
	}
	m_nPage = 0 ;
	m_nMode = 4 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::OnBtnRankBless()
{
	if ( FeatureHubQuery ()->CountMemberA4 ( 1 ) <= 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
		return ;
	}
	m_nPage = 0 ;
	m_nMode = 3 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::SetTab ( int nTab )
{
	if ( nTab >= 0 && nTab < TAB_AMOUNT )
	{
		for ( int i = 0 ; i < TAB_AMOUNT ; i ++ )
			m_pChkTab[i]->SetCheckValue ( 0 ) ;
		m_pChkTab[nTab]->SetCheckValue ( 1 ) ;
	}
}

void CDlgTutor::ShowContribLabels()
{
	m_StaExpContrib.SetWindowText ( GameDataSetQuery()->GetStr ( 161106 ) ) ;
	m_StaBlessContrib.SetWindowText ( GameDataSetQuery()->GetStr ( 161107 ) ) ;
	m_StaEudContrib.SetWindowText ( GameDataSetQuery()->GetStr ( 161108 ) ) ;
}

LRESULT CDlgTutor::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam != 0 )
		{
			m_nMode = 0 ;
			CDlgTutor::SetTab ( 0 ) ;
			m_nPage = 0 ;
		}
	}
	else if ( message == 0x150 )
	{
		if ( CDlgTutor::IsListA4 () )
		{
			int nPick[3][2] = { { 2, 0 }, { 3, 1 }, { 4, 2 } } ;
			int nSel = ::SendMessage ( m_DlgSortA.m_LstMsg.m_hWnd, LB_GETCURSEL, 0, 0 ) ;
			if ( nSel >= 0 || nSel < 3 )
			{
				if ( FeatureHubQuery ()->CountMemberA4 ( nPick[nSel][1] ) <= 0 )
				{
					::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
				}
				else
				{
					m_nMode = nPick[nSel][0] ;
					m_nPage = 0 ;
					CDlgTutor::Refresh () ;
				}
			}
			m_DlgSortA.EnableWindow ( 0 ) ;
		}
		else if ( CDlgTutor::IsListB4 () )
		{
			int nPick[3][2] = { { 5, 0 }, { 6, 1 }, { 7, 2 } } ;
			int nSel = ::SendMessage ( m_DlgSortB.m_LstMsg.m_hWnd, LB_GETCURSEL, 0, 0 ) ;
			if ( nSel >= 0 || nSel < 3 )
			{
				if ( FeatureHubQuery ()->CountMemberB4 ( nPick[nSel][1] ) > 0 )
				{
					m_nMode = nPick[nSel][0] ;
					m_nPage = 0 ;
					CDlgTutor::Refresh () ;
				}
				else
				{
					::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
				}
			}
			m_DlgSortB.EnableWindow ( 0 ) ;
		}
		else if ( CDlgTutor::IsListC4 () )
		{
			int nPick[2][2] = { { 8, 0 }, { 10, 2 } } ;
			int nSel = ::SendMessage ( m_DlgSortB.m_LstMsg.m_hWnd, LB_GETCURSEL, 0, 0 ) ;
			if ( nSel >= 0 || nSel < 2 )
			{
				if ( FeatureHubQuery ()->CountMemberC4 ( nPick[nSel][1] ) > 0 )
				{
					m_nMode = nPick[nSel][0] ;
					m_nPage = 0 ;
					CDlgTutor::Refresh () ;
					::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, m_nMode, 0, 0 ) ;
				}
				else
				{
					::PostCmd ( CMD_NORMAL + 197, 161233 ) ;
				}
			}
			m_DlgSortB.EnableWindow ( 0 ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgTutor::OnBtnDropDown()
{
	if ( CDlgTutor::IsListA4 () )
	{
		if ( !m_DlgSortA.m_bShow )
		{
			CRect rcPopup ;
			m_DlgSortA.GetDlgRect ( rcPopup ) ;
			CRect rect ;
			::GetWindowRect ( m_StaRankTitle.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			m_DlgSortA.MoveWindow ( rect.left, rect.bottom, rcPopup.right - rcPopup.left, rcPopup.bottom - rcPopup.top, 0 ) ;
			m_DlgSortA.EnableWindow ( 1 ) ;
		}
		else
		{
			m_DlgSortA.EnableWindow ( 0 ) ;
		}
	}
	else if ( CDlgTutor::IsListB4 () )
	{
		if ( !m_DlgSortB.m_bShow )
		{
			CRect rcPopup ;
			m_DlgSortB.GetDlgRect ( rcPopup ) ;
			CRect rect ;
			::GetWindowRect ( m_StaRankTitle.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			m_DlgSortB.MoveWindow ( rect.left, rect.bottom, rcPopup.right - rcPopup.left, rcPopup.bottom - rcPopup.top, 0 ) ;
			m_DlgSortB.EnableWindow ( 1 ) ;
			m_DlgSortB.SetMode ( 3 ) ;
		}
		else
		{
			m_DlgSortB.EnableWindow ( 0 ) ;
		}
	}
	else if ( CDlgTutor::IsListC4 () )
	{
		if ( !m_DlgSortB.m_bShow )
		{
			CRect rcPopup ;
			m_DlgSortB.GetDlgRect ( rcPopup ) ;
			CRect rect ;
			::GetWindowRect ( m_StaRankTitle.m_hWnd, rect ) ;
			this->ScreenToClient ( rect ) ;
			m_DlgSortB.MoveWindow ( rect.left, rect.bottom, rcPopup.right - rcPopup.left, rcPopup.bottom - rcPopup.top, 0 ) ;
			m_DlgSortB.EnableWindow ( 1 ) ;
			m_DlgSortB.SetMode ( 4 ) ;
		}
		else
		{
			m_DlgSortB.EnableWindow ( 0 ) ;
		}
	}
}

bool CDlgTutor::IsListA4()
{
	return m_nMode == 2 || m_nMode == 3 || m_nMode == 4 ;
}

bool CDlgTutor::IsListB4()
{
	return m_nMode == 5 || m_nMode == 6 || m_nMode == 7 ;
}

bool CDlgTutor::IsListC4()
{
	return m_nMode == 8 || m_nMode == 9 || m_nMode == 10 ;
}

void CDlgTutor::OnBtnPageDownL()
{
	int nAmount = 0 ;
	if ( CDlgTutor::IsListA4 () )
		nAmount = FeatureHubQuery ()->CountMemberA4 ( m_nSort ) ;
	else if ( CDlgTutor::IsListB4 () )
		nAmount = FeatureHubQuery ()->CountMemberB4 ( m_nSort ) ;
	else if ( CDlgTutor::IsListC4 () )
		nAmount = FeatureHubQuery ()->CountMemberC4 ( m_nSort ) ;
	CDlgTutor::NextListPage ( nAmount ) ;
}

void CDlgTutor::OnBtnPageUp()
{
	if ( m_nPage > 0 )
	{
		m_nPage -- ;
		CDlgTutor::Refresh () ;
	}
}

BOOL CDlgTutor::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		CPoint pnt ;
		::GetCursorPos ( &pnt ) ;
		for ( int i = 0 ; i < ROW_AMOUNT ; i ++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pBtnChat[i]->m_hWnd, rect ) ;
			if ( m_pBtnChat[i]->IsWindowEnabled () && ::PtInRect ( rect, pnt ) )
			{
				int nIndex = m_nPage * 10 + i ;
				if ( CDlgTutor::IsListA4 () || CDlgTutor::IsListB4 () || CDlgTutor::IsListC4 () )
				{
					FEATUREHUB_MEMBER* pMember = NULL ;
					bool bFound = true ;
					if ( CDlgTutor::IsListA4 () )
						pMember = FeatureHubQuery ()->GetSortedMemberA4 ( m_nSort, nIndex ) ;
					else if ( CDlgTutor::IsListB4 () )
						pMember = FeatureHubQuery ()->GetSortedMemberB4 ( m_nSort, nIndex ) ;
					else if ( CDlgTutor::IsListC4 () )
						pMember = FeatureHubQuery ()->GetSortedMemberC4 ( m_nSort, nIndex ) ;
					else
						bFound = false ;
					if ( bFound && pMember && pMember->bOnline )
					{
						m_strChatName = pMember->strName ;
						if ( CDlgTutor::IsListC4 () )
							::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 624, pMember->id ) ;
						else
							::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 618, pMember->id ) ;
						return CMyDialog::PreTranslateMessage(pMsg);
					}
				}
			}
			::GetWindowRect ( m_pBtnSos[i]->m_hWnd, rect ) ;
			if ( m_pBtnSos[i]->IsWindowEnabled () && ::PtInRect ( rect, pnt ) )
			{
				int nIndex = m_nPage * 10 + i ;
				if ( CDlgTutor::IsListB4 () )
				{
					FEATUREHUB_MEMBER* pMember = FeatureHubQuery ()->GetSortedMemberB4 ( m_nSort, nIndex ) ;
					if ( pMember )
					{
						m_strMemberName = pMember->strName ;
						m_nNextMode = 8 ;
						m_idMember = pMember->id ;
						FeatureHubQuery ()->ClearMemberC4 () ;
						FeatureHubQuery ()->Send1032_68 ( m_idMember ) ;
						return CMyDialog::PreTranslateMessage(pMsg);
					}
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgTutor::OnDestroy()
{
	m_DlgSortA.DestroyWindow () ;
	m_DlgSortB.DestroyWindow () ;
	CMyDialog::OnDestroy();
}

void CDlgTutor::OnBtnMiji()
{
	m_nPage = 0 ;
	m_nMode = 11 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::ShowHoverTip ( CRect rect )
{
	CPoint pnt ;
	::GetCursorPos ( &pnt ) ;
	if ( ::PtInRect ( rect, pnt ) )
	{
		this->ScreenToClient ( rect ) ;
		::ShowTipText ( GameDataSetQuery()->GetStr ( 161240 ), rect.left + m_Pnt.x, m_Pnt.y + rect.top, 5, 0xFFFFFF, 0 ) ;
	}
}

void CDlgTutor::OnBtnReturn()
{
	m_nMode = 0 ;
	CDlgTutor::Refresh () ;
}

void CDlgTutor::SetListPage ( int nSort )
{
	(void)nSort ;
	int nPages = 0 ;
	int nAmount = 0 ;
	bool bList = true ;
	if ( CDlgTutor::IsListA4 () )
		nAmount = FeatureHubQuery ()->CountMemberA4 ( m_nSort ) ;
	else if ( CDlgTutor::IsListB4 () )
		nAmount = FeatureHubQuery ()->CountMemberB4 ( m_nSort ) ;
	else if ( CDlgTutor::IsListC4 () )
		nAmount = FeatureHubQuery ()->CountMemberC4 ( m_nSort ) ;
	else
		bList = false ;
	if ( bList )
	{
		if ( nAmount % 10 == 0 )
			nPages = nAmount / 10 ;
		else
			nPages = nAmount / 10 + 1 ;
	}
	m_BtnPageUpL.EnableWindow ( m_nPage + 1 > 1 ) ;
	m_BtnPageDownL.EnableWindow ( m_nPage + 1 < nPages ) ;
	char szPage[256] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, nPages ) ;
	m_StaPageNumL.SetWindowText ( szPage ) ;
}

void CDlgTutor::OnBtnUpgrade()
{
	if ( g_objHero.GetTutorLevel () + 1 < 10 )
	{
		IMyGameData* pGameData = MyGameDataImpQuery () ;
		TUTORTYPE_INFO* pNext = pGameData->GetTutorType ( g_objHero.GetTutorLevel () + 2 ) ;
		if ( pNext
			&& g_objHero.GetTutorExp () >= pNext->usExpNeed
			&& g_objHero.GetLev () >= pNext->ucLevNeed )
		{
			if ( !g_objHero.IsDead () && !g_objHero.IsGhost () )
				::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 625, 0 ) ;
			else
				g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161208 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		}
	}
}

void CDlgTutor::NextListPage ( int nAmount )
{
	int nPages ;
	if ( nAmount % 10 == 0 )
		nPages = nAmount / 10 ;
	else
		nPages = nAmount / 10 + 1 ;
	if ( m_nPage + 1 < nPages )
	{
		m_nPage = m_nPage + 1 ;
		CDlgTutor::Refresh () ;
	}
}

void CDlgTutor::OnBtnPageDownT()
{
	int nAmount = MyGameDataImpQuery ()->GetTutorTypeAmount () ;
	int nPages ;
	if ( nAmount % 5 == 0 )
		nPages = nAmount / 5 ;
	else
		nPages = nAmount / 5 + 1 ;
	if ( m_nPage < nPages )
	{
		m_nPage ++ ;
		CDlgTutor::Refresh () ;
	}
}

void CDlgTutor::OnBtnFriendClaim()
{
	if ( g_objHero.TestStatus ( USERSTATUS_DARKNESS ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145921 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145922 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	if ( g_objHero.GetNextLevelExp ( 0, g_objHero.GetLev () ) == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 145923 ), 2005, 0xFF0000, 0, 0, 0 ) ;
		return ;
	}
	if ( FeatureHubQuery ()->GetData20 () > 0 )
		FeatureHubQuery ()->SendNameC9 () ;
}

void CDlgTutor::OnBtnFriendRank()
{
	::PostMessage ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd, WM_MY_MESSAGE, 444, 0 ) ;
}

void CDlgTutor::RefreshFriendExp()
{
	if ( m_nMode != 0 )
		return ;
	__int64 i64Exp = FeatureHubQuery ()->GetData20 () ;
	if ( i64Exp > 0 )
	{
		char szExp[256] ;
		sprintf ( szExp, GameDataSetQuery()->GetStr ( 161285 ), ( double )i64Exp * ( double )( 1.0f / 6000 ) ) ;
		m_StaFriendExp.SetWindowText ( szExp ) ;
		m_ImgFriendExpball.EnableWindow ( true ) ;
		m_BtnFriendRank.EnableWindow ( true ) ;
		m_BtnFriendClaim.EnableWindow ( true ) ;
	}
	else
	{
		if ( g_objHero.GetFriendAmount ( 0 ) > 0 )
			m_StaFriendExp.SetWindowText ( GameDataSetQuery()->GetStr ( 145927 ) ) ;
		else
			m_StaFriendExp.SetWindowText ( GameDataSetQuery()->GetStr ( 145926 ) ) ;
	}
}
