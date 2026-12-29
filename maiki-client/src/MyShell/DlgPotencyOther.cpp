#include "stdafx.h"
#include "myshell.h"
#include "DlgPotencyOther.h"

#include "Hero.h"
#include "Pet.h"
#include "Item.h"
#include "ItemData.h"
#include "Player.h"
#include "SchoolMember.h"
#include "PotencyShare.h"
#include "Nobility.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"
#include <stdio.h>
#include <stdlib.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern char	g_strControlAni[32] ;

CDlgPotencyOther::CDlgPotencyOther(CWnd* pParent )
	: CMyDialog(CDlgPotencyOther::IDD, pParent)
{
	m_dwColorTitle = 0xAA9648 ;
	m_dwColorValue = 0xFFB400 ;
	m_dwColorBonus = 0xFFFFFF ;
	m_dwColorNone = 0xFF0000 ;
	m_pStaEudNameT[0] = &m_Sta2333 ;
	m_pStaEudNameT[1] = &m_Sta2334 ;
	m_pStaEudNameT[2] = &m_Sta2335 ;
	m_pStaEudName[0] = &m_Sta2346 ;
	m_pStaEudName[1] = &m_Sta2347 ;
	m_pStaEudName[2] = &m_Sta2348 ;
	m_pStaEudTypeT[0] = &m_Sta2340 ;
	m_pStaEudTypeT[1] = &m_Sta2341 ;
	m_pStaEudTypeT[2] = &m_Sta2342 ;
	m_pStaEudType[0] = &m_Sta2352 ;
	m_pStaEudType[1] = &m_Sta2353 ;
	m_pStaEudType[2] = &m_Sta2354 ;
	m_pStaStarT[0] = &m_Sta2337 ;
	m_pStaStarT[1] = &m_Sta2338 ;
	m_pStaStarT[2] = &m_Sta2339 ;
	m_pStaStar[0] = &m_Sta2349 ;
	m_pStaStar[1] = &m_Sta2350 ;
	m_pStaStar[2] = &m_Sta2351 ;
	m_pStaBonusT[0] = &m_Sta2343 ;
	m_pStaBonusT[1] = &m_Sta2344 ;
	m_pStaBonusT[2] = &m_Sta2358 ;
	m_pStaBonus[0] = &m_Sta2355 ;
	m_pStaBonus[1] = &m_Sta2356 ;
	m_pStaBonus[2] = &m_Sta2357 ;
	m_pStaGradeT[0] = &m_Sta2359 ;
	m_pStaGradeT[1] = &m_Sta2361 ;
	m_pStaGradeT[2] = &m_Sta2363 ;
	m_pStaGrade[0] = &m_Sta2360 ;
	m_pStaGrade[1] = &m_Sta2362 ;
	m_pStaGrade[2] = &m_Sta2364 ;
	m_pStaTalentName[0] = &m_Sta2370 ;
	m_pStaTalentName[1] = &m_Sta2371 ;
	m_pStaTalentName[2] = &m_Sta2372 ;
	m_pStaTalentT[0] = &m_Sta2373 ;
	m_pStaTalentT[1] = &m_Sta2374 ;
	m_pStaTalentT[2] = &m_Sta2375 ;
	m_pStaTalent[0] = &m_Sta2376 ;
	m_pStaTalent[1] = &m_Sta2377 ;
	m_pStaTalent[2] = &m_Sta2378 ;
	m_pStaCounsellor[0] = &m_Sta2391 ;
	m_pStaCounsellor[2] = &m_Sta2393 ;
	m_pStaCounsellorT[0] = &m_Sta2396 ;
	m_pStaCounsellorT[1] = &m_Sta2397 ;
	m_pStaCounsellorT[2] = &m_Sta2398 ;
	m_pStaCounsellorBonus[0] = &m_Sta2400 ;
	m_pStaCounsellor[1] = &m_Sta2392 ;
	m_pStaCounsellorBonus[2] = &m_Sta2402 ;
	m_pStaCounsellorBonus[1] = &m_Sta2401 ;
}


void CDlgPotencyOther::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2413, m_Sta2413);
	DDX_Control(pDX, 2221, m_Sta2221);
	DDX_Control(pDX, 2220, m_Sta2220);
	DDX_Control(pDX, 2219, m_Btn2219);
	DDX_Control(pDX, 2369, m_Sta2369);
	DDX_Control(pDX, 2410, m_Sta2410);
	DDX_Control(pDX, 3264, m_Img3264);
	DDX_Control(pDX, 3263, m_Img3263);
	DDX_Control(pDX, 3262, m_Img3262);
	DDX_Control(pDX, 2213, m_Btn2213);
	DDX_Control(pDX, 2214, m_Btn2214);
	DDX_Control(pDX, 2218, m_Btn2218);
	DDX_Control(pDX, 2216, m_Btn2216);
	DDX_Control(pDX, 2217, m_Btn2217);
	DDX_Control(pDX, 2215, m_Btn2215);
	DDX_Control(pDX, 2212, m_Btn2212);
	DDX_Control(pDX, 2211, m_Btn2211);
	DDX_Control(pDX, 2210, m_Btn2210);
	DDX_Control(pDX, 2416, m_Sta2416);
	DDX_Control(pDX, 2412, m_Sta2412);
	DDX_Control(pDX, 2411, m_Sta2411);
	DDX_Control(pDX, 2415, m_Sta2415);
	DDX_Control(pDX, 2414, m_Sta2414);
	DDX_Control(pDX, 2417, m_Sta2417);
	DDX_Control(pDX, 2409, m_Sta2409);
	DDX_Control(pDX, 2403, m_Sta2403);
	DDX_Control(pDX, 2379, m_Sta2379);
	DDX_Control(pDX, 2405, m_Sta2405);
	DDX_Control(pDX, 2404, m_Sta2404);
	DDX_Control(pDX, 2406, m_Sta2406);
	DDX_Control(pDX, 2382, m_Sta2382);
	DDX_Control(pDX, 2408, m_Sta2408);
	DDX_Control(pDX, 2407, m_Sta2407);
	DDX_Control(pDX, 2394, m_Sta2394);
	DDX_Control(pDX, 2392, m_Sta2392);
	DDX_Control(pDX, 2388, m_Sta2388);
	DDX_Control(pDX, 2401, m_Sta2401);
	DDX_Control(pDX, 2397, m_Sta2397);
	DDX_Control(pDX, 2391, m_Sta2391);
	DDX_Control(pDX, 2387, m_Sta2387);
	DDX_Control(pDX, 2400, m_Sta2400);
	DDX_Control(pDX, 2396, m_Sta2396);
	DDX_Control(pDX, 2393, m_Sta2393);
	DDX_Control(pDX, 2389, m_Sta2389);
	DDX_Control(pDX, 2402, m_Sta2402);
	DDX_Control(pDX, 2398, m_Sta2398);
	DDX_Control(pDX, 2390, m_Sta2390);
	DDX_Control(pDX, 2386, m_Sta2386);
	DDX_Control(pDX, 2399, m_Sta2399);
	DDX_Control(pDX, 2395, m_Sta2395);
	DDX_Control(pDX, 2385, m_Sta2385);
	DDX_Control(pDX, 2384, m_Sta2384);
	DDX_Control(pDX, 2383, m_Sta2383);
	DDX_Control(pDX, 2381, m_Sta2381);
	DDX_Control(pDX, 2380, m_Sta2380);
	DDX_Control(pDX, 2372, m_Sta2372);
	DDX_Control(pDX, 2371, m_Sta2371);
	DDX_Control(pDX, 2370, m_Sta2370);
	DDX_Control(pDX, 2378, m_Sta2378);
	DDX_Control(pDX, 2377, m_Sta2377);
	DDX_Control(pDX, 2376, m_Sta2376);
	DDX_Control(pDX, 2375, m_Sta2375);
	DDX_Control(pDX, 2374, m_Sta2374);
	DDX_Control(pDX, 2373, m_Sta2373);
	DDX_Control(pDX, 2367, m_Sta2367);
	DDX_Control(pDX, 2368, m_Sta2368);
	DDX_Control(pDX, 2366, m_Sta2366);
	DDX_Control(pDX, 2365, m_Sta2365);
	DDX_Control(pDX, 1114, m_Btn1114);
	DDX_Control(pDX, 1180, m_Btn1180);
	DDX_Control(pDX, 2363, m_Sta2363);
	DDX_Control(pDX, 2361, m_Sta2361);
	DDX_Control(pDX, 2364, m_Sta2364);
	DDX_Control(pDX, 2362, m_Sta2362);
	DDX_Control(pDX, 2360, m_Sta2360);
	DDX_Control(pDX, 2359, m_Sta2359);
	DDX_Control(pDX, 2345, m_Sta2345);
	DDX_Control(pDX, 2234, m_Btn2234);
	DDX_Control(pDX, 2235, m_Btn2235);
	DDX_Control(pDX, 1113, m_Btn1113);
	DDX_Control(pDX, 1457, m_Sta1457);
	DDX_Control(pDX, 2336, m_Sta2336);
	DDX_Control(pDX, 2339, m_Sta2339);
	DDX_Control(pDX, 2338, m_Sta2338);
	DDX_Control(pDX, 2351, m_Sta2351);
	DDX_Control(pDX, 2350, m_Sta2350);
	DDX_Control(pDX, 2349, m_Sta2349);
	DDX_Control(pDX, 2337, m_Sta2337);
	DDX_Control(pDX, 2335, m_Sta2335);
	DDX_Control(pDX, 2334, m_Sta2334);
	DDX_Control(pDX, 2348, m_Sta2348);
	DDX_Control(pDX, 2347, m_Sta2347);
	DDX_Control(pDX, 2346, m_Sta2346);
	DDX_Control(pDX, 2333, m_Sta2333);
	DDX_Control(pDX, 2342, m_Sta2342);
	DDX_Control(pDX, 2341, m_Sta2341);
	DDX_Control(pDX, 2354, m_Sta2354);
	DDX_Control(pDX, 2353, m_Sta2353);
	DDX_Control(pDX, 2352, m_Sta2352);
	DDX_Control(pDX, 2340, m_Sta2340);
	DDX_Control(pDX, 2357, m_Sta2357);
	DDX_Control(pDX, 2356, m_Sta2356);
	DDX_Control(pDX, 2355, m_Sta2355);
	DDX_Control(pDX, 2358, m_Sta2358);
	DDX_Control(pDX, 2344, m_Sta2344);
	DDX_Control(pDX, 2343, m_Sta2343);
}


BEGIN_MESSAGE_MAP(CDlgPotencyOther, CMyDialog)
	ON_BN_CLICKED(2235, OnBtnNext)
	ON_BN_CLICKED(2234, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnHelp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2210, OnBtnSecret2210)
	ON_BN_CLICKED(2211, OnBtnSecret2211)
	ON_BN_CLICKED(2212, OnBtnSecret2212)
	ON_BN_CLICKED(2215, OnBtnSecret2215)
	ON_BN_CLICKED(2216, OnBtnSecret2216)
	ON_BN_CLICKED(2217, OnBtnSecret2216)
	ON_BN_CLICKED(2218, OnBtnSecret2216)
	ON_BN_CLICKED(2214, OnBtnSecret2214)
	ON_BN_CLICKED(2213, OnBtnSecret2213)
	ON_BN_CLICKED(2219, OnBtnSecret2219)
END_MESSAGE_MAP()

BOOL CDlgPotencyOther::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_dwColorTitle = strtol ( GameDataSetQuery ()->GetStr ( 161274 ), NULL, 16 ) ;
	if ( m_dwColorTitle == 0 )
		m_dwColorTitle = 0xAA9648 ;
	m_dwColorValue = strtol ( GameDataSetQuery ()->GetStr ( 161275 ), NULL, 16 ) ;
	if ( m_dwColorValue == 0 )
		m_dwColorValue = 0xFFB400 ;

	m_Sta1457.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1457.SetFontType ( 2 ) ;
	m_Sta1457.SetWindowText ( GameDataSetQuery ()->GetStr ( 160057 ) ) ;
	m_Sta2336.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2336.SetWindowText ( GameDataSetQuery ()->GetStr ( 160058 ) ) ;
	m_Sta2336.SetFontColor ( m_dwColorTitle ) ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		m_pStaEudNameT[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaEudNameT[i]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160059 ) ) ;
		m_pStaEudNameT[i]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaEudName[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaEudName[i]->SetFontColor ( m_dwColorValue ) ;
		m_pStaEudTypeT[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaEudTypeT[i]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160060 ) ) ;
		m_pStaEudTypeT[i]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaEudType[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaEudType[i]->SetFontColor ( m_dwColorValue ) ;
		m_pStaStarT[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaStarT[i]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160061 ) ) ;
		m_pStaStarT[i]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaStar[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaStar[i]->SetFontColor ( 0xFFFFFF ) ;
		m_pStaBonusT[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaBonusT[i]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
		m_pStaBonusT[i]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaBonus[i]->Init ( rect.left, rect.top, 0 ) ;
		m_pStaBonus[i]->SetFontColor ( m_dwColorBonus ) ;
		m_pStaGradeT[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaGrade[i]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaGrade[i]->SetStaticPosType ( 0 ) ;
		m_pStaGrade[i]->SetFontColor ( m_dwColorValue ) ;
	}
	m_Sta2365.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2365.SetWindowText ( GameDataSetQuery ()->GetStr ( 160152 ) ) ;
	m_Sta2366.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2366.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2366.SetWindowText ( GameDataSetQuery ()->GetStr ( 160153 ) ) ;
	m_Sta2383.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2383.SetWindowText ( GameDataSetQuery ()->GetStr ( 121028 ) ) ;
	m_Sta2383.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2383.SetStaticPosType ( 0 ) ;
	m_Sta2367.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2367.SetWindowText ( "" ) ;
	m_Sta2367.SetFontColor ( m_dwColorValue ) ;
	m_Sta2416.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2416.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2416.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2380.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2380.SetWindowText ( GameDataSetQuery ()->GetStr ( 129352 ) ) ;
	m_Sta2380.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2381.Init ( rect.left, rect.top, 0 ) ;
	m_Sta2381.SetFontColor ( 0xFFFFFF ) ;
	m_Sta2368.Init ( rect.left, rect.top, 0 ) ;
	m_Sta2368.SetFontColor ( m_dwColorBonus ) ;
	m_Btn1113.Init ( rect.left, rect.top, "Tutorial" ) ;
	m_Btn1113.EnableWindow ( FALSE ) ;
	m_Btn2234.Init ( rect.left, rect.top, "PublicConfirm" ) ;
	m_Btn2235.Init ( rect.left, rect.top, "PublicBtnPageR" ) ;
	m_Sta2345.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2345.SetWindowText ( GameDataSetQuery ()->GetStr ( 160063 ) ) ;
	m_Sta2345.SetFontName ( 0 ) ;
	m_Btn1180.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_Btn1114.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	for ( int j = 0 ; j < 3 ; j++ )
	{
		m_pStaTalentName[j]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaTalentName[j]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160250 ) ) ;
		m_pStaTalentName[j]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaTalentT[j]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaTalentT[j]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
		m_pStaTalentT[j]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaTalent[j]->Init ( rect.left, rect.top, 0 ) ;
		m_pStaTalent[j]->SetFontColor ( m_dwColorBonus ) ;
	}
	m_Sta2385.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2385.SetWindowText ( "" ) ;
	m_Sta2385.SetWindowText ( GameDataSetQuery ()->GetStr ( 145596 ) ) ;
	m_Sta2385.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2384.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2384.SetFontColor ( m_dwColorBonus ) ;
	m_Sta2386.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2386.SetWindowText ( GameDataSetQuery ()->GetStr ( 161270 ) ) ;
	m_Sta2386.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2390.Init ( rect.left, rect.top, 0 ) ;
	m_Sta2395.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2395.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2395.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2399.Init ( rect.left, rect.top, 0 ) ;
	m_Sta2387.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2387.SetWindowText ( GameDataSetQuery ()->GetStr ( 161271 ) ) ;
	m_Sta2387.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2388.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2388.SetWindowText ( GameDataSetQuery ()->GetStr ( 161272 ) ) ;
	m_Sta2388.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2389.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2389.SetWindowText ( GameDataSetQuery ()->GetStr ( 161273 ) ) ;
	m_Sta2389.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2394.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2394.SetWindowText ( GameDataSetQuery ()->GetStr ( 160152 ) ) ;
	for ( int k = 0 ; k < 3 ; k++ )
	{
		m_pStaCounsellor[k]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaCounsellorT[k]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaCounsellorT[k]->SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
		m_pStaCounsellorT[k]->SetFontColor ( m_dwColorTitle ) ;
		m_pStaCounsellorBonus[k]->Init ( rect.left, rect.top, 3 ) ;
		m_pStaCounsellorBonus[k]->SetFontColor ( m_dwColorBonus ) ;
	}
	m_Sta2379.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2379.SetWindowText ( GameDataSetQuery ()->GetStr ( 161277 ) ) ;
	m_Sta2379.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2403.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2403.SetFontColor ( m_dwColorValue ) ;
	m_Sta2404.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2404.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2404.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2405.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2405.SetFontColor ( m_dwColorBonus ) ;
	m_Sta2382.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2382.SetWindowText ( GameDataSetQuery ()->GetStr ( 161278 ) ) ;
	m_Sta2382.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2406.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2406.SetFontColor ( m_dwColorValue ) ;
	m_Sta2407.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2407.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2407.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2408.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2408.SetFontColor ( m_dwColorBonus ) ;
	m_Sta2409.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2409.SetFontColor ( m_dwColorBonus ) ;
	m_Sta2411.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2411.SetWindowText ( GameDataSetQuery ()->GetStr ( 161279 ) ) ;
	m_Sta2411.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2412.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2412.SetFontColor ( m_dwColorValue ) ;
	m_Sta2414.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2414.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2414.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2415.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2415.SetFontColor ( m_dwColorBonus ) ;
	m_Sta2417.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2417.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2417.SetFontColor ( m_dwColorTitle ) ;
	m_Btn2213.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2214.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2218.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2216.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2217.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2215.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2212.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2211.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Btn2210.Init ( rect.left, rect.top, "bat_secretBtn" ) ;
	m_Img3262.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_Img3263.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_Img3264.Init ( rect.left, rect.top, "bat_bule", 2, -1, "NULL" ) ;
	m_Sta2369.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2369.SetStaticPosType ( 0 ) ;
	m_Sta2369.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2369.SetWindowText ( GameDataSetQuery ()->GetStr ( 161337 ) ) ;
	m_Sta2410.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2410.SetStaticPosType ( 0 ) ;
	m_Sta2410.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2410.SetWindowText ( GameDataSetQuery ()->GetStr ( 161338 ) ) ;
	m_Sta2413.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2413.SetWindowText ( GameDataSetQuery ()->GetStr ( 161368 ) ) ;
	m_Sta2413.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2220.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2220.SetWindowText ( GameDataSetQuery ()->GetStr ( 127006 ) ) ;
	m_Sta2220.SetFontColor ( m_dwColorTitle ) ;
	m_Sta2221.Init ( rect.left, rect.top, 0 ) ;
	m_Btn2219.Init ( rect.left, rect.top, "bat_secretBtn" ) ;

	this->Reset () ;

	m_strBg = "EudBattleLev";
	return TRUE;
}

LRESULT CDlgPotencyOther::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam == 0 )
		this->Reset () ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgPotencyOther::Show()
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

	m_Img3262.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Img3263.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Img3264.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta1457.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2336.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2345.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn2234.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn2235.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1180.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Btn1114.Show ( m_Pnt.x, m_Pnt.y ) ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		if ( m_pStaEudNameT[i]->IsWindowEnabled () )
			m_pStaEudNameT[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaEudName[i]->IsWindowEnabled () )
			m_pStaEudName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaEudTypeT[i]->IsWindowEnabled () )
			m_pStaEudTypeT[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaEudType[i]->IsWindowEnabled () )
			m_pStaEudType[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaStarT[i]->IsWindowEnabled () )
			m_pStaStarT[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaStar[i]->IsWindowEnabled () )
			m_pStaStar[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaBonusT[i]->IsWindowEnabled () )
			m_pStaBonusT[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaBonus[i]->IsWindowEnabled () )
			m_pStaBonus[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaGrade[i]->IsWindowEnabled () )
			m_pStaGrade[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaTalentT[i]->IsWindowEnabled () )
			m_pStaTalentT[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaTalent[i]->IsWindowEnabled () )
			m_pStaTalent[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_pStaTalentName[i]->IsWindowEnabled () )
			m_pStaTalentName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	if ( m_Sta2366.IsWindowEnabled () )
		m_Sta2366.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2367.IsWindowEnabled () )
		m_Sta2367.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2416.IsWindowEnabled () )
		m_Sta2416.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2368.IsWindowEnabled () )
		m_Sta2368.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2385.IsWindowEnabled () )
	{ m_Sta2385.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta2384.Show ( m_Pnt.x, m_Pnt.y ) ; }
	if ( m_Sta2383.IsWindowEnabled () )
		m_Sta2383.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2380.IsWindowEnabled () )
	{ m_Sta2380.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta2381.Show ( m_Pnt.x, m_Pnt.y ) ; }
	m_Sta2403.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2405.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2406.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2408.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2379.IsWindowEnabled () )
		m_Sta2379.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2404.IsWindowEnabled () )
		m_Sta2404.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2382.IsWindowEnabled () )
		m_Sta2382.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2407.IsWindowEnabled () )
		m_Sta2407.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2392.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2388.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2401.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2397.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2391.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2387.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2400.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2396.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2393.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2389.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2402.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2398.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2390.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2386.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2399.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2395.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2400.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2401.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2402.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2409.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2411.IsWindowEnabled () )
		m_Sta2411.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2414.IsWindowEnabled () )
		m_Sta2414.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2412.IsWindowEnabled () )
		m_Sta2412.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2415.IsWindowEnabled () )
		m_Sta2415.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2417.IsWindowEnabled () )
		m_Sta2417.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2213.IsWindowEnabled () )
		m_Btn2213.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2214.IsWindowEnabled () )
		m_Btn2214.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2218.IsWindowEnabled () )
		m_Btn2218.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2216.IsWindowEnabled () )
		m_Btn2216.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2217.IsWindowEnabled () )
		m_Btn2217.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2215.IsWindowEnabled () )
		m_Btn2215.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2212.IsWindowEnabled () )
		m_Btn2212.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2211.IsWindowEnabled () )
		m_Btn2211.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2210.IsWindowEnabled () )
		m_Btn2210.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Btn2219.IsWindowEnabled () )
		m_Btn2219.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2369.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_Sta2410.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2413.IsWindowEnabled () )
		m_Sta2413.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2221.IsWindowEnabled () )
		m_Sta2221.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_Sta2220.IsWindowEnabled () )
		m_Sta2220.Show ( m_Pnt.x, m_Pnt.y ) ;
	return true ;
}

void CDlgPotencyOther::Reset ()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0 ; i < 3 ; i++ )
	{
		m_pStaEudName[i]->SetWindowText ( "" ) ;
		m_pStaEudType[i]->SetWindowText ( "" ) ;
		m_pStaStar[i]->SetWindowText ( "" ) ;
		m_pStaBonus[i]->SetWindowText ( "" ) ;
		m_pStaGrade[i]->SetWindowText ( "" ) ;
		m_pStaTalent[i]->SetWindowText ( "" ) ;
		m_pStaEudNameT[i]->EnableWindow ( FALSE ) ;
		m_pStaEudTypeT[i]->EnableWindow ( FALSE ) ;
		m_pStaEudType[i]->EnableWindow ( FALSE ) ;
		m_pStaStarT[i]->EnableWindow ( FALSE ) ;
		m_pStaStar[i]->EnableWindow ( FALSE ) ;
		m_pStaBonusT[i]->EnableWindow ( FALSE ) ;
		m_pStaBonus[i]->EnableWindow ( FALSE ) ;
		m_pStaBonusT[i]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160062 ) ) ;
		m_pStaGrade[i]->SetWindowText ( "" ) ;
		m_pStaGradeT[i]->EnableWindow ( FALSE ) ;
		m_pStaGrade[i]->EnableWindow ( FALSE ) ;
		m_pStaTalent[i]->EnableWindow ( FALSE ) ;
		m_pStaTalentName[i]->EnableWindow ( FALSE ) ;
		m_pStaTalentT[i]->EnableWindow ( FALSE ) ;
	}
	for ( int j = 0 ; j < 3 ; j++ )
	{
		m_pStaCounsellor[j]->SetWindowText ( NULL ) ;
		m_pStaCounsellorBonus[j]->SetWindowText ( NULL ) ;
	}
	m_Sta2399.SetWindowText ( NULL ) ;
	m_Sta2403.SetWindowText ( NULL ) ;
	m_Sta2405.SetWindowText ( NULL ) ;
	m_Sta2406.SetWindowText ( NULL ) ;
	m_Sta2408.SetWindowText ( NULL ) ;
	m_Sta2409.SetWindowText ( NULL ) ;
	m_Sta2412.SetWindowText ( NULL ) ;
	m_Sta2415.SetWindowText ( NULL ) ;
	m_Sta2412.EnableWindow ( FALSE ) ;
	m_Sta2415.EnableWindow ( FALSE ) ;
	m_Sta2404.EnableWindow ( FALSE ) ;
	m_Sta2379.EnableWindow ( FALSE ) ;
	m_Sta2407.EnableWindow ( FALSE ) ;
	m_Sta2382.EnableWindow ( FALSE ) ;
	m_Sta2411.EnableWindow ( FALSE ) ;
	m_Sta2414.EnableWindow ( FALSE ) ;
	m_Sta2417.EnableWindow ( FALSE ) ;
	m_Sta2365.EnableWindow ( FALSE ) ;
	m_Sta2366.EnableWindow ( FALSE ) ;
	m_Sta2367.EnableWindow ( FALSE ) ;
	m_Sta2416.EnableWindow ( FALSE ) ;
	m_Sta2368.EnableWindow ( FALSE ) ;
	m_Sta2383.EnableWindow ( FALSE ) ;
	m_Sta2380.EnableWindow ( FALSE ) ;
	m_Sta2381.EnableWindow ( FALSE ) ;
	m_Sta2385.EnableWindow ( FALSE ) ;
	m_Sta2384.EnableWindow ( FALSE ) ;
	m_Btn2213.EnableWindow ( FALSE ) ;
	m_Btn2214.EnableWindow ( FALSE ) ;
	m_Btn2218.EnableWindow ( FALSE ) ;
	m_Btn2216.EnableWindow ( FALSE ) ;
	m_Btn2217.EnableWindow ( FALSE ) ;
	m_Btn2215.EnableWindow ( FALSE ) ;
	m_Btn2212.EnableWindow ( FALSE ) ;
	m_Btn2211.EnableWindow ( FALSE ) ;
	m_Btn2210.EnableWindow ( FALSE ) ;
	m_Btn2219.EnableWindow ( FALSE ) ;
	m_Sta2413.EnableWindow ( FALSE ) ;
	m_Sta2221.EnableWindow ( FALSE ) ;
	m_Sta2220.EnableWindow ( FALSE ) ;
}

void CDlgPotencyOther::SetPotency ( DWORD dwData )
{
	if ( !m_bCreated )
		return ;
	this->Reset () ;
	m_dwData = dwData ;
	if ( dwData != 0 )
	{
		m_Btn2211.EnableWindow ( TRUE ) ;
		m_Btn2210.EnableWindow ( TRUE ) ;
		char szText[256] = "" ;
		int nRow = 0 ;
		for ( int i = 0 ; i < g_objHero.GetPetRoleAmount ( 0 ) && nRow < 3 ; i++ )
		{
			CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
			if ( !pPet )
				continue ;
			if ( !g_objHero.GetPetRole ( pPet->GetID () ) && !g_objHero.HasPetItem ( pPet->GetItemID () ) )
				continue ;
			CItem* pItem = g_objHero.GetItem ( pPet->GetItemID (), true ) ;
			if ( !pItem )
				continue ;
			m_pStaEudName[nRow]->SetWindowText ( pItem->GetMonsterName () ) ;
			m_pStaEudType[nRow]->SetWindowText ( pItem->GetName () ) ;
			UINT uRank = pItem->GetWord1 () ;
			if ( uRank == 1 )
				this->SetEudemonRow ( nRow, uRank, 20, pItem, TRUE ) ;
			else if ( uRank == 2 )
				this->SetEudemonRow ( nRow, uRank, 19, pItem, TRUE ) ;
			else if ( uRank == 3 )
				this->SetEudemonRow ( nRow, uRank, 18, pItem, TRUE ) ;
			else if ( uRank >= 4 && uRank <= 10 )
				this->SetEudemonRow ( nRow, uRank, 15, pItem, TRUE ) ;
			else if ( uRank >= 11 && uRank <= 20 )
				this->SetEudemonRow ( nRow, uRank, 13, pItem, TRUE ) ;
			else if ( uRank >= 21 && uRank <= 50 )
				this->SetEudemonRow ( nRow, uRank, 12, pItem, TRUE ) ;
			else if ( uRank >= 51 && uRank <= 80 )
				this->SetEudemonRow ( nRow, uRank, 10, pItem, TRUE ) ;
			else if ( uRank >= 81 && uRank <= 90 )
				this->SetEudemonRow ( nRow, uRank, 8, pItem, TRUE ) ;
			else if ( uRank >= 91 && uRank <= 100 )
				this->SetEudemonRow ( nRow, uRank, 5, pItem, TRUE ) ;
			else
				this->SetEudemonRow ( nRow, 0, 0, pItem, FALSE ) ;
			nRow++ ;
		}
		m_Sta2365.EnableWindow ( TRUE ) ;
		CPotencyShare* pShare = g_objHero.QueryPotencyShare () ;
		if ( pShare->IsSharing () )
		{
			m_Btn2212.EnableWindow ( TRUE ) ;
			m_Sta2366.EnableWindow ( TRUE ) ;
			m_Sta2367.EnableWindow ( TRUE ) ;
			m_Sta2416.EnableWindow ( TRUE ) ;
			m_Sta2368.EnableWindow ( TRUE ) ;
			if ( pShare->GetMemberName () )
				m_Sta2367.SetWindowText ( pShare->GetMemberName () ) ;
			char szNum[64] = "" ;
			sprintf ( szNum, "+%d", pShare->GetPotency () ) ;
			m_Sta2368.SetWindowText ( szNum ) ;
		}
		if ( g_objHero.GetSydicateID () )
		{
			char* pszRank = g_objHero.GetSynRankName () ;
			m_Sta2403.SetWindowText ( pszRank ? pszRank : "(unknow)" ) ;
			sprintf ( szText, "+%d", g_objHero.GetSynTotemBonus () ) ;
			m_Sta2405.SetWindowText ( szText ) ;
			m_Sta2404.EnableWindow ( TRUE ) ;
			m_Sta2379.EnableWindow ( TRUE ) ;
			m_Btn2214.EnableWindow ( TRUE ) ;
		}
		if ( ( int ) g_objHero.GetNobilityRank () > 0 )
		{
			IRoleDataEx* pRoleDataEx = RoleDataQueryEx () ;
			const ChawDetailInfo* pChaw = pRoleDataEx->GetChawDetail ( g_objHero.GetNobilityRank () ) ;
			if ( pChaw )
			{
				m_Sta2406.SetWindowText ( pChaw->strText[0].c_str () ) ;
				sprintf ( szText, "+%d", g_objHero.QueryNobility ()->GetData08 () ) ;
				m_Sta2408.SetWindowText ( szText ) ;
			}
			m_Sta2382.EnableWindow ( TRUE ) ;
			m_Sta2407.EnableWindow ( TRUE ) ;
			m_Btn2215.EnableWindow ( TRUE ) ;
		}
		int nPenalty = g_objHero.GetNobilityPenalty () ;
		if ( nPenalty != 0 )
		{
			if ( nPenalty > 0 )
				sprintf ( szText, "+%d", abs ( nPenalty ) ) ;
			else
				sprintf ( szText, "-%d", abs ( nPenalty ) ) ;
			m_Sta2409.SetWindowText ( szText ) ;
			m_Sta2383.EnableWindow ( TRUE ) ;
			m_Btn2217.EnableWindow ( TRUE ) ;
		}
		if ( g_objHero.TestStatus ( USERSTATUS_FRENZY2 ) )
		{
			char szFrenzy[512] = "" ;
			sprintf ( szFrenzy, "+%d", g_objHero.GetData5E28 () ) ;
			m_Sta2381.SetWindowText ( szFrenzy ) ;
			m_Sta2381.EnableWindow ( TRUE ) ;
			m_Sta2380.EnableWindow ( TRUE ) ;
			m_Btn2216.EnableWindow ( TRUE ) ;
		}
		int nRealm = g_objHero.GetRealmEffectValue () ;
		if ( nRealm != 0 )
		{
			char szRealm[128] ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			sprintf ( szRealm, "%s%d", pDataSet->GetStr ( 145597 + ( nRealm <= 0 ) ), abs ( nRealm ) ) ;
			m_Sta2384.SetWindowText ( szRealm ) ;
			m_Sta2384.EnableWindow ( TRUE ) ;
			m_Sta2385.EnableWindow ( TRUE ) ;
			m_Sta2417.EnableWindow ( TRUE ) ;
			m_Btn2218.EnableWindow ( TRUE ) ;
		}
		int nActive = 0 ;
		int nOpen = 0 ;
		CounsellorQuery ()->CountState ( &nActive, &nOpen ) ;
		sprintf ( szText, "%d/%d", nActive, nOpen ) ;
		m_Sta2390.SetWindowText ( szText ) ;
		int nCount = nActive ;
		std::string strTip = "" ;
		if ( CounsellorQuery ()->GetState ( 10, strTip ) == 3 )
			nCount-- ;
		if ( CounsellorQuery ()->GetState ( 11, strTip ) == 3 )
			nCount-- ;
		sprintf ( szText, "+%d", nCount ) ;
		m_Sta2399.SetWindowText ( szText ) ;
		std::vector<std::pair<int, int> > setData ;
		CounsellorQuery ()->GetPotencyData ( setData ) ;
		for ( UINT n = 0 ; n < setData.size () && ( int ) n < 3 ; n++ )
		{
			int nKind = setData[n].first ;
			int nValue = setData[n].second ;
			if ( nKind == -1 )
			{
				m_pStaCounsellor[n]->SetWindowText ( GameDataSetQuery ()->GetStr ( 161276 ) ) ;
				m_pStaCounsellor[n]->SetFontColor ( m_dwColorNone ) ;
			}
			else
			{
				char szName[256] = { 0 } ;
				sprintf ( szName, GameDataSetQuery ()->GetStr ( 120107 ), nKind ) ;
				m_pStaCounsellor[n]->SetWindowText ( szName ) ;
				m_pStaCounsellor[n]->SetFontColor ( m_dwColorValue ) ;
			}
			sprintf ( szText, "+%d", nValue ) ;
			m_pStaCounsellorBonus[n]->SetWindowText ( szText ) ;
		}
		if ( FeatureHubQuery ()->GetDataA0 () > 0 )
		{
			CSchoolMember* pTeacher = g_objHero.GetTeacher () ;
			if ( pTeacher )
				m_Sta2412.SetWindowText ( pTeacher->GetName () ) ;
			sprintf ( szText, "+%d", FeatureHubQuery ()->GetDataA0 () ) ;
			m_Sta2415.SetWindowText ( szText ) ;
			m_Sta2412.EnableWindow ( TRUE ) ;
			m_Sta2415.EnableWindow ( TRUE ) ;
			m_Sta2414.EnableWindow ( TRUE ) ;
			m_Sta2411.EnableWindow ( TRUE ) ;
			m_Btn2213.EnableWindow ( TRUE ) ;
		}
		if ( ( int ) FeatureHubQuery ()->GetData1B8 () > 0 )
		{
			sprintf ( szText, "+%d", FeatureHubQuery ()->GetData1B8 () ) ;
			m_Sta2221.SetWindowText ( szText ) ;
			m_Sta2413.EnableWindow ( TRUE ) ;
			m_Sta2221.EnableWindow ( TRUE ) ;
			m_Sta2220.EnableWindow ( TRUE ) ;
			m_Btn2219.EnableWindow ( TRUE ) ;
		}
	}
	else
	{
		HeroInfo63F0& info = g_objHero.m_objInfo63F0 ;
		for ( UINT n = 0 ; n < info.setInfo1.size () && ( int ) n < 3 ; n++ )
		{
			HeroInfo63F0::Info1& elem = info.setInfo1[n] ;
			char szType[64] = { 0 } ;
			ItemTypeInfo infoType ;
			if ( CItem::s_ItemData.GetItemTypeInfo ( elem.dwData14, infoType ) )
				sprintf ( szType, "%s", infoType.szName.GetString () ) ;
			m_pStaEudName[n]->SetWindowText ( elem.strName.c_str () ) ;
			m_pStaEudType[n]->SetWindowText ( szType ) ;
			DWORD dwRank = elem.dwData18 ;
			if ( dwRank == 1 )
				this->SetEudemonRow ( n, dwRank, 20, NULL, TRUE ) ;
			else if ( dwRank == 2 )
				this->SetEudemonRow ( n, dwRank, 19, NULL, TRUE ) ;
			else if ( dwRank == 3 )
				this->SetEudemonRow ( n, dwRank, 18, NULL, TRUE ) ;
			else if ( dwRank >= 4 && dwRank <= 10 )
				this->SetEudemonRow ( n, dwRank, 15, NULL, TRUE ) ;
			else if ( dwRank >= 11 && dwRank <= 20 )
				this->SetEudemonRow ( n, dwRank, 13, NULL, TRUE ) ;
			else if ( dwRank >= 21 && dwRank <= 50 )
				this->SetEudemonRow ( n, dwRank, 12, NULL, TRUE ) ;
			else if ( dwRank >= 51 && dwRank <= 80 )
				this->SetEudemonRow ( n, dwRank, 10, NULL, TRUE ) ;
			else if ( dwRank >= 81 && dwRank <= 90 )
				this->SetEudemonRow ( n, dwRank, 8, NULL, TRUE ) ;
			else if ( dwRank >= 91 && dwRank <= 100 )
				this->SetEudemonRow ( n, dwRank, 5, NULL, TRUE ) ;
			else
				this->SetEudemonRow ( n, 0, 0, NULL, FALSE ) ;
		}
		m_Sta2365.EnableWindow ( TRUE ) ;
		if ( info.dwData4C > 0 )
		{
			m_Sta2366.EnableWindow ( TRUE ) ;
			m_Sta2367.EnableWindow ( TRUE ) ;
			m_Sta2416.EnableWindow ( TRUE ) ;
			m_Sta2368.EnableWindow ( TRUE ) ;
			m_Sta2367.SetWindowText ( info.str3C.c_str () ) ;
			char szNum[64] = "" ;
			sprintf ( szNum, "+%d", info.dwData4C ) ;
			m_Sta2368.SetWindowText ( szNum ) ;
		}
		if ( LOWORD ( info.dwData20[0] ) > 0 )
		{
			char* pszRank = CPlayer::GetRankName ( LOWORD ( info.dwData20[0] ), g_objHero.GetDataEBC () ) ;
			m_Sta2403.SetWindowText ( pszRank ? pszRank : "(unknow)" ) ;
			char szText[256] = { 0 } ;
			sprintf ( szText, "+%d", ( BYTE ) ( info.dwData20[0] >> 16 ) ) ;
			m_Sta2405.SetWindowText ( szText ) ;
			m_Sta2404.EnableWindow ( TRUE ) ;
			m_Sta2379.EnableWindow ( TRUE ) ;
		}
		if ( ( BYTE ) ( info.dwData20[0] >> 24 ) > 0 )
		{
			IRoleDataEx* pRoleDataEx = RoleDataQueryEx () ;
			const ChawDetailInfo* pChaw = pRoleDataEx->GetChawDetail ( ( BYTE ) ( info.dwData20[0] >> 24 ) ) ;
			if ( pChaw )
			{
				m_Sta2406.SetWindowText ( pChaw->strText[0].c_str () ) ;
				char szText[256] = { 0 } ;
				sprintf ( szText, "+%d", ( BYTE ) info.dwData20[1] ) ;
				m_Sta2408.SetWindowText ( szText ) ;
			}
			m_Sta2382.EnableWindow ( TRUE ) ;
			m_Sta2407.EnableWindow ( TRUE ) ;
		}
		if ( ( BYTE ) ( info.dwData20[1] >> 8 ) > 0 )
		{
			char szFrenzy[512] = "" ;
			sprintf ( szFrenzy, "+%d", ( BYTE ) ( info.dwData20[1] >> 8 ) ) ;
			m_Sta2381.SetWindowText ( szFrenzy ) ;
			m_Sta2381.EnableWindow ( TRUE ) ;
			m_Sta2380.EnableWindow ( TRUE ) ;
		}
		short sPenalty = ( short ) HIWORD ( info.dwData20[1] ) ;
		if ( sPenalty != 0 )
		{
			char szPenalty[128] = "" ;
			if ( sPenalty > 0 )
				sprintf ( szPenalty, "+%d", abs ( ( int ) sPenalty ) ) ;
			else
				sprintf ( szPenalty, "-%d", abs ( ( int ) sPenalty ) ) ;
			m_Sta2409.SetWindowText ( szPenalty ) ;
			m_Sta2383.EnableWindow ( TRUE ) ;
		}
		if ( LOWORD ( info.dwData20[2] ) != 0 )
		{
			char szRealm[128] ;
			IGameDataSet* pDataSet = GameDataSetQuery () ;
			short sRealm = ( short ) LOWORD ( info.dwData20[2] ) ;
			sprintf ( szRealm, "%s%d", pDataSet->GetStr ( 145597 + ( sRealm <= 0 ) ), abs ( ( int ) sRealm ) ) ;
			m_Sta2384.SetWindowText ( szRealm ) ;
			m_Sta2384.EnableWindow ( TRUE ) ;
			m_Sta2385.EnableWindow ( TRUE ) ;
			m_Sta2417.EnableWindow ( TRUE ) ;
		}
		char szText[256] = { 0 } ;
		sprintf ( szText, "%d/%d", info.ucData64[3][1], info.ucData64[3][0] ) ;
		m_Sta2390.SetWindowText ( szText ) ;
		sprintf ( szText, "+%d", ( BYTE ) info.dwData6C ) ;
		m_Sta2399.SetWindowText ( szText ) ;
		if ( info.ucData64[0][0] > 0 )
		{
			sprintf ( szText, GameDataSetQuery ()->GetStr ( 120107 ), info.ucData64[0][0] ) ;
			m_Sta2391.SetWindowText ( szText ) ;
			m_Sta2391.SetFontColor ( m_dwColorValue ) ;
		}
		else
		{
			m_Sta2391.SetWindowText ( GameDataSetQuery ()->GetStr ( 161276 ) ) ;
			m_Sta2391.SetFontColor ( m_dwColorNone ) ;
		}
		sprintf ( szText, "%+d", info.ucData64[0][1] ) ;
		m_Sta2400.SetWindowText ( szText ) ;
		if ( info.ucData64[1][0] > 0 )
		{
			sprintf ( szText, GameDataSetQuery ()->GetStr ( 120107 ), info.ucData64[1][0] ) ;
			m_Sta2392.SetWindowText ( szText ) ;
			m_Sta2392.SetFontColor ( m_dwColorValue ) ;
		}
		else
		{
			m_Sta2392.SetWindowText ( GameDataSetQuery ()->GetStr ( 161276 ) ) ;
			m_Sta2392.SetFontColor ( m_dwColorNone ) ;
		}
		sprintf ( szText, "%+d", info.ucData64[1][1] ) ;
		m_Sta2401.SetWindowText ( szText ) ;
		if ( info.ucData64[2][0] > 0 )
		{
			sprintf ( szText, GameDataSetQuery ()->GetStr ( 120107 ), info.ucData64[2][0] ) ;
			m_Sta2393.SetWindowText ( szText ) ;
			m_Sta2393.SetFontColor ( m_dwColorValue ) ;
		}
		else
		{
			m_Sta2393.SetWindowText ( GameDataSetQuery ()->GetStr ( 161276 ) ) ;
			m_Sta2393.SetFontColor ( m_dwColorNone ) ;
		}
		sprintf ( szText, "%+d", info.ucData64[2][1] ) ;
		m_Sta2402.SetWindowText ( szText ) ;
		if ( info.dwData60 > 0 )
		{
			m_Sta2412.SetWindowText ( info.str50.c_str () ) ;
			sprintf ( szText, "+%d", info.dwData60 ) ;
			m_Sta2415.SetWindowText ( szText ) ;
			m_Sta2412.EnableWindow ( TRUE ) ;
			m_Sta2415.EnableWindow ( TRUE ) ;
			m_Sta2414.EnableWindow ( TRUE ) ;
			m_Sta2411.EnableWindow ( TRUE ) ;
		}
		if ( ( BYTE ) ( info.dwData20[2] >> 16 ) > 0 )
		{
			sprintf ( szText, "+%d", ( BYTE ) ( info.dwData20[2] >> 16 ) ) ;
			m_Sta2221.SetWindowText ( szText ) ;
			m_Sta2413.EnableWindow ( TRUE ) ;
			m_Sta2221.EnableWindow ( TRUE ) ;
			m_Sta2220.EnableWindow ( TRUE ) ;
		}
	}
	this->EnableWindow ( TRUE ) ;
}

void CDlgPotencyOther::ShowEudemonRow ( int nIndex, BOOL bRanked )
{
	m_pStaEudNameT[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaEudName[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaEudTypeT[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaEudType[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaStarT[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaStar[nIndex]->EnableWindow ( TRUE ) ;
	m_pStaBonusT[nIndex]->EnableWindow ( TRUE ) ;
	if ( bRanked )
		m_pStaBonus[nIndex]->EnableWindow ( TRUE ) ;
	else
		m_pStaBonus[nIndex]->EnableWindow ( FALSE ) ;
}

void CDlgPotencyOther::OnBtnNext()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x120, MAKELONG ( ( WORD ) m_dwData, 1 ) ) ;
	EnableWindow ( FALSE ) ;
}

void CDlgPotencyOther::SetEudemonRow ( int nIndex, UINT uRank, int nBonus, CItem* pItem, BOOL bRanked )
{
	int nTalent = 0 ;
	if ( m_dwData != 0 )
	{
		if ( !pItem )
			return ;
		if ( pItem->GetMagic1 () != 0 && pItem->GetMagic1 () != 0xFF )
		{
			if ( this->GetTalentValue ( pItem, 1 ) >= 0 )
				nTalent = this->GetTalentValue ( pItem, 1 ) ;
		}
		if ( pItem->GetLucky () != 0 && pItem->GetLucky () != 0xFF )
		{
			if ( nTalent <= this->GetTalentValue ( pItem, 2 ) )
				nTalent = this->GetTalentValue ( pItem, 2 ) ;
		}
		if ( pItem->GetAddition () != 0 && pItem->GetAddition () != 0xFF )
		{
			if ( nTalent <= this->GetTalentValue ( pItem, 3 ) )
				nTalent = this->GetTalentValue ( pItem, 3 ) ;
		}
		if ( pItem->GetData2B4 () != 0 && pItem->GetData2B4 () != 0xFF )
		{
			if ( nTalent <= this->GetTalentValue ( pItem, 4 ) )
				nTalent = this->GetTalentValue ( pItem, 4 ) ;
		}
		if ( pItem->GetData2B5 () != 0 && pItem->GetData2B5 () != 0xFF )
		{
			if ( nTalent <= this->GetTalentValue ( pItem, 5 ) )
				nTalent = this->GetTalentValue ( pItem, 5 ) ;
		}
	}
	else
		nTalent = ( int ) g_objHero.m_objInfo63F0.setInfo1[nIndex].dwData20 ;

	if ( bRanked )
	{
		char szText[256] = "" ;
		this->ShowEudemonRow ( nIndex, TRUE ) ;
		sprintf ( szText, GameDataSetQuery ()->GetStr ( 160064 ), uRank ) ;
		m_pStaStar[nIndex]->SetWindowText ( szText ) ;
		sprintf ( szText, "+%d", nBonus ) ;
		m_pStaBonus[nIndex]->SetWindowText ( szText ) ;
		m_pStaGrade[nIndex]->EnableWindow ( TRUE ) ;
	}
	else
	{
		this->ShowEudemonRow ( nIndex, FALSE ) ;
		m_pStaStar[nIndex]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160065 ) ) ;
		m_pStaBonusT[nIndex]->SetWindowText ( GameDataSetQuery ()->GetStr ( 160066 ) ) ;
		m_pStaBonusT[nIndex]->SetFontColor ( 0xFF0000 ) ;
		m_pStaGrade[nIndex]->EnableWindow ( TRUE ) ;
	}
	this->SetEudemonGrade ( nIndex, uRank ) ;
	if ( nTalent > 0 )
	{
		char szTalent[32] = { 0 } ;
		sprintf ( szTalent, "+%d", nTalent ) ;
		m_pStaTalent[nIndex]->SetWindowText ( szTalent ) ;
		m_pStaTalent[nIndex]->EnableWindow ( TRUE ) ;
		m_pStaTalentT[nIndex]->EnableWindow ( TRUE ) ;
		m_pStaTalentName[nIndex]->EnableWindow ( TRUE ) ;
	}
}

void CDlgPotencyOther::SetEudemonGrade ( int nIndex, UINT uRank )
{
	char szText[256] = { 0 } ;
	if ( uRank == 1 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161400 ) ) ;
	else if ( uRank == 2 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161401 ) ) ;
	else if ( uRank == 3 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161402 ) ) ;
	else if ( uRank >= 4 && uRank <= 10 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161403 ) ) ;
	else if ( uRank >= 11 && uRank <= 20 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161404 ) ) ;
	else if ( uRank >= 21 && uRank <= 50 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161405 ) ) ;
	else if ( uRank >= 51 && uRank <= 80 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161406 ) ) ;
	else if ( uRank >= 81 && uRank <= 90 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161407 ) ) ;
	else if ( uRank >= 91 && uRank <= 100 )
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 161408 ) ) ;
	else
		strcpy ( szText, GameDataSetQuery ()->GetStr ( 160113 ) ) ;
	m_pStaGrade[nIndex]->SetWindowText ( szText ) ;
}

int CDlgPotencyOther::GetTalentValue ( CItem* pItem, int nTalent )
{
	if ( !pItem )
		return 0 ;
	UCHAR ucTalent = 0 ;
	switch ( nTalent )
	{
	case 1:	ucTalent = pItem->GetMagic1 () ;	break ;
	case 2:	ucTalent = pItem->GetLucky () ;		break ;
	case 3:	ucTalent = pItem->GetAddition () ;	break ;
	case 4:	ucTalent = pItem->GetData2B4 () ;	break ;
	case 5:	ucTalent = pItem->GetData2B5 () ;	break ;
	default:
		return 0 ;
	}
	TalentInfo* pInfo = RoleDataQuery ()->GetTalentInfo ( ucTalent ) ;
	if ( !pInfo )
		return 0 ;
	if ( pInfo->idType == 0xBE || pInfo->idType == 0xBF || pInfo->idType == 0xC0 )
		return pInfo->nData1[5] ;
	return 0 ;
}

void CDlgPotencyOther::OnBtnClose()
{
	EnableWindow ( FALSE ) ;
}

void CDlgPotencyOther::OnBtnHelp()
{
}

void CDlgPotencyOther::OnBtnSecret2210()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x10001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2211()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x20001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2212()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x50001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2215()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x40001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2216()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x90001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2214()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x60001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2213()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x30001 ) ;
}

void CDlgPotencyOther::OnBtnSecret2219()
{
	GetParent ()->PostMessage ( WM_MY_MESSAGE, 652, 0x70001 ) ;
}
