#include "stdafx.h"
#include "MyShell.h"
#include "DlgMain.h"
#include "GameMsg.h"

#include "Hero.h"
#include "3DGamemap.h"
#include "GameMsg.h"
#include "NetMsg.h"
#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include <stdlib.h>
#include <new>
#include "MyShellDlg.h"
#include "PkGame.h"
#include "MyGameDataImp.h"
#include "MsgItemInfo.h"
#include "Instruct.h"
#include "GamePlayerSet.h"
#include "SynPrompt.h"
#include "FeatureHub.h"
#include "Nobility.h"
#include "Pet.h"
#include "Magic.h"
#include "../Chat/IChatInfoManager.h"

extern CMyShellDlg* gpDlgShell ;

extern UINT g_uStatus ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const UINT	MAI_DLG_QUERY			= 0x04 ;
const UINT	MAI_DLG_FRIEND			= 0x05 ;
const UINT	MAI_DLG_TASKLIST		= 0x07 ;
const UINT	MAI_DLG_TASKGET			= 0x08 ;
const UINT	MAI_DLG_TASKVIEW		= 0x09 ;
const UINT	MAI_DLG_CONTACT			= 0x0B ;
const UINT	MAI_DLG_POTENCY			= 0x13 ;
const UINT	MAI_DLG_NPCBUY			= 0x14 ;
const UINT	MAI_DLG_TRADE			= 0x16 ;
const UINT	MAI_DLG_DEPOT			= 0x19 ;
const UINT	MAI_DLG_SETUP			= 0x1B ;
const UINT	MAI_DLG_IMPROVE			= 0x1E ;
const UINT	MAI_DLG_NPCFACE			= 0x1F ;
const UINT	MAI_DLG_EMBED			= 0x20 ;
const UINT	MAI_DLG_INSHELP			= 0x22 ;
const UINT	MAI_DLG_MSGSEND			= 0x23 ;
const UINT	MAI_DLG_MSGRECEIVE		= 0x24 ;
const UINT	MAI_DLG_MPCBOOTH		= 0x25 ;
const UINT	MAI_DLG_NPCBOOTH		= 0x26 ;
const UINT	MAI_DLG_NPCEQUIP		= 0x2E ;
const UINT	MAI_DLG_REALSKILL		= 0x1033 ;
const UINT	MAI_DLG_IDENTIFY		= 0x35 ;
const UINT	MAI_DLG_TBOARDLIST		= 0x37 ;
const UINT	MAI_DLG_TBOARDINFO		= 0x38 ;
const UINT	MAI_DLG_TBOARDUP		= 0x39 ;
const UINT	MAI_DLG_TASKUPITEM		= 0x3C ;
const UINT	MAI_DLG_MONSTER			= 0x3D ;
const UINT	MAI_DLG_MONSTERHATCH	= 0x43 ;
const UINT	MAI_DLG_MONSTERDEPOT	= 0x44 ;
const UINT	MAI_DLG_MONSTERIMPROVE	= 0x45 ;
const UINT	MAI_DLG_MONSTEREVOLVE	= 0x47 ;
const UINT	MAI_DLG_AUCPACKAGE		= 0x48 ;
const UINT	MAI_DLG_AUCTION			= 0x49 ;
const UINT	MAI_DLG_ADDAUCITEM		= 0x4A ;
const UINT	MAI_DLG_NEWLIFE			= 0x4E ;
const UINT	MAI_DLG_NEWTALENT		= 0x4F ;
const UINT	MAI_DLG_TASKLOG			= 0x53 ;
const UINT	MAI_DLG_TASKINFO		= 0x54 ;
const UINT	MAI_DLG_NPCHAIR			= 0x55 ;
const UINT	MAI_DLG_MSG				= 0x56 ;
const UINT	MAI_DLG_GROUPINFO		= 0x57 ;
const UINT	MAI_DLG_TEAMINVITE		= 0x58 ;
const UINT	MAI_DLG_MERCENARYMISSION	= 0x1059 ;
const UINT	MAI_DLG_SPECIALREPAIR	= 0x5A ;
const UINT	MAI_DLG_MARKETREPAIR	= 0x5B ;
const UINT	MAI_DLG_MORPH			= 0x5C ;
const UINT	MAI_DLG_MORPHRESULT		= 0x5D ;
const UINT	MAI_DLG_SCORE			= 0x5E ;
const UINT	MAI_DLG_SCOREQUALITY	= 0x5F ;
const UINT	MAI_DLG_EXPBALL			= 0x61 ;
const UINT	MAI_DLG_EXPCRYSTAL		= 0x62 ;
const UINT	MAI_DLG_LUCK			= 0x64 ;
const UINT	MAI_DLG_GEMINLAY		= 0x67 ;
const UINT	MAI_DLG_EIDOLONRANK		= 0x68 ;
const UINT	MAI_DLG_AFFINITY		= 0x69 ;
const UINT	MAI_DLG_PIGEONQUEUE		= 0x6B ;
const UINT	MAI_DLG_SELLTOKEN		= 0x6C ;
const UINT	MAI_DLG_INVEST			= 0x6E ;
const UINT	MAI_DLG_INVESTMONEY		= 0x6F ;
const UINT	MAI_DLG_BOOTHINFO		= 0x70 ;
const UINT	MAI_DLG_BOOTHPURCHASE	= 0x71 ;
const UINT	MAI_DLG_BOOTHMONEY		= 0x72 ;
const UINT	MAI_DLG_BOOK			= 0x73 ;
const UINT	MAI_DLG_GETAWARD		= 0x74 ;
const UINT	MAI_DLG_BILLBOARDADD	= 0x76 ;
const UINT	MAI_DLG_PIGEONQUEUE2	= 0x77 ;
const UINT	MAI_DLG_EIDOLONREQUEST	= 0x78 ;
const UINT	MAI_DLG_504				= 0x9C ;
const UINT	MAI_DLG_601				= 0x60 ;
const UINT	MAI_DLG_465				= 0x7A ;
const UINT	MAI_DLG_468				= 0x7D ;
const UINT	MAI_DLG_467				= 0x7C ;
const UINT	MAI_DLG_469				= 0x81 ;
const UINT	MAI_DLG_472				= 0x82 ;
const UINT	MAI_DLG_473				= 0x83 ;
const UINT	MAI_DLG_462				= 0x84 ;
const UINT	MAI_DLG_474				= 0x85 ;
const UINT	MAI_DLG_475				= 0x86 ;
const UINT	MAI_DLG_476				= 0x87 ;
const UINT	MAI_DLG_480				= 0x89 ;
const UINT	MAI_DLG_481				= 0x8E ;
const UINT	MAI_DLG_486				= 0x93 ;
const UINT	MAI_DLG_600				= 0xAC ;
const UINT	MAI_DLG_464				= 0x79 ;
const UINT	MAI_DLG_466				= 0x7B ;
const UINT	MAI_DLG_470				= 0x7F ;
const UINT	MAI_DLG_483				= 0x8F ;
const UINT	MAI_DLG_485				= 0x92 ;
const UINT	MAI_DLG_501				= 0x94 ;
const UINT	MAI_DLG_599				= 0x9D ;
const UINT	MAI_DLG_598				= 0x9E ;
const UINT	MAI_DLG_597				= 0x9F ;
const UINT	MAI_DLG_510				= 0xA7 ;
const UINT	MAI_DLG_512				= 0xA8 ;
const UINT	MAI_DLG_513				= 0xA9 ;
const UINT	MAI_DLG_644				= 0x2A ;
const UINT	MAI_DLG_646				= 0xAF ;

const int	MAI_MSGDLG_HIDE		= 0x0C ;
const int	MAI_MSGDLG_STATIC	= 0x0E ;
const int	MAI_MAIN_TRADE		= 0x1F ;
const int	MAI_TALK_LOGCLOSE	= 0x26 ;
const int	MAI_SETUP_SHIFT		= 0x72 ;
const int	MAI_MAIN_EXPDOWN	= 0x73 ;
const int	MAI_DLGTASK_CLOSE	= 0xA8 ;
const int	MAI_QUSE_LOST		= 0xEB ;
const int	MAI_TYRO_FIRST		= 0x100 ;
const int	MAI_TASK_FORCECLOSE	= 0x17B ;
const int	MAI_TEACHER_WIN		= 0x26D ;
const UINT	MAI_WM_BUTTON_MOUSEIN	= WM_USER + 107 ;
const __int64	MAI_STATUS_0200	= 0x0200000000000000 ;

static void AddBottom ( CWnd* pWnd ) ;

CDlgMain::CDlgMain(CWnd* pParent )
	: CMyDialog(CDlgMain::IDD, pParent)
{
	m_uCurLDlgID = -1 ;
	m_uCurRDlgID = -1 ;
	m_uCurMDlgID = -1 ;
	m_bItemAct = false ;
	m_bNoMana = true ;
	m_bLevRead = false ;
	m_bFactionRead = false ;
	m_bCreate = false ;
	m_bLeftHide = false ;
	m_bUpHide = false ;
	m_bReacord = false ;
	m_btLeftPage = 0 ;
	m_btRightPage = 0 ;
	m_bExpTip = 0 ;
	m_nXpShow = 0 ;
	m_btPetFlash = 0 ;
	m_dwData14777C = 0 ;
	m_dwData80 = 0 ;
	memset ( m_strOwnerIni, 0, sizeof ( m_strOwnerIni ) ) ;
	m_btTyroHelp = 0 ;
	m_dwLevReadTime = 0 ;
	m_dwData100 = 0 ;
	m_dwData36DF58 = 0 ;
	m_dwData36DF5C = 0 ;
	m_dwData36DF60 = 0 ;
	m_dwData36DF64 = 0 ;
	m_dwData37A448 = 0 ;
	m_dwData37A44C = 0 ;
	m_dwData37A450 = 0 ;
	m_bBagFlash = FALSE ;
}

void CDlgMain::DoDataExchange(CDataExchange* pDX)
{
	DDX_Control(pDX, 3240, m_BtnData36DF68);
	DDX_Control(pDX, 3239, m_BtnData36E20C);
	DDX_Control(pDX, 3237, m_BtnData36E4B0);
	DDX_Control(pDX, 3238, m_BtnData36E754);
	DDX_Control(pDX, 1012, m_BookBtn);
	DDX_Control(pDX, 1888, m_ExpGreenPrg);
	DDX_Control(pDX, IDC_MAIN_XP, m_XpPrg);
	DDX_Control(pDX, 1027, m_TaskBtn);
	DDX_Control(pDX, 1875, m_ExpPrg);
	DDX_Control(pDX, 1874, m_RightBox0);
	DDX_Control(pDX, 1873, m_LeftBox0);
	DDX_Control(pDX, IDC_MAIN_MAGIC, m_MagicBtn);
	DDX_Control(pDX, IDC_MAIN_FACTION, m_FactionBtn);
	DDX_Control(pDX, IDC_MAIN_MONSTER, m_MonsterBtn);
	DDX_Control(pDX, 1005, m_QueryBtn);
	DDX_Control(pDX, IDC_MAIN_GOOD, m_GoodBtn);
	DDX_Control(pDX, IDC_MAIN_SETUP, m_SetupBtn);
	DDX_Control(pDX, IDC_MAIN_CHAT, m_ChatBtn);
	DDX_Control(pDX, IDC_MAIN_GROUP, m_GroupBtn);
	DDX_Control(pDX, IDC_MAIN_FRIEND, m_FriendBtn);
}

BEGIN_MESSAGE_MAP(CDlgMain, CMyDialog)
	ON_BN_CLICKED(1012, OnMainBook)
	ON_BN_CLICKED(1005, OnMainQuery)
	ON_BN_CLICKED(IDC_MAIN_GOOD, OnMainGood)
	ON_BN_CLICKED(IDC_MAIN_SETUP, OnMainSetup)
	ON_BN_CLICKED(IDC_MAIN_CHAT, OnMainChat)
	ON_BN_CLICKED(IDC_MAIN_GROUP, OnMainGroup)
	ON_BN_CLICKED(IDC_MAIN_MAGIC, OnMainMagic)
	ON_BN_CLICKED(IDC_MAIN_FRIEND, OnMainFriend)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_UP_HIDE, OnBtnUpHide)
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(IDC_MAIN_MONSTER, OnMainMonster)
	ON_BN_CLICKED(IDC_MAIN_FACTION, OnMainFaction)
	ON_BN_CLICKED(1027, OnMainTask)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(3238, OnBtnSale)
	ON_BN_CLICKED(3239, OnBtnBooth)
	ON_BN_CLICKED(3240, OnBtnTeacherWin)
	ON_BN_CLICKED(3237, OnBtnBattle)
END_MESSAGE_MAP()

#pragma push_macro("new")
#undef new
BOOL CDlgMain::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMain::GetDlgRect ( rect ) ;

	m_QueryBtn.Init ( rect.left, rect.top, NULL ) ;
	m_QueryBtn.SetImages ( "MainRole_Normal", "MainRole_MoveIn", "MainRole_MoveOut", "MainRole_Checked", "MainRole_UnChecked" ) ;
	m_MagicBtn.Init ( rect.left, rect.top, NULL ) ;
	m_MagicBtn.SetImages ( "MainSkills_Normal", "MainSkills_MoveIn", "MainSkills_MoveOut", "MainSkills_Checked", "MainSkills_UnChecked" ) ;
	m_GoodBtn.Init ( rect.left, rect.top, NULL ) ;
	m_GoodBtn.SetImages ( "MainKitbag_Normal", "MainKitbag_MoveIn", "MainKitbag_MoveOut", "MainKitbag_Checked", "MainKitbag_UnChecked" ) ;
	m_MonsterBtn.Init ( rect.left, rect.top, NULL ) ;
	m_MonsterBtn.SetImages ( "MainPet_Normal", "MainPet_MoveIn", "MainPet_MoveOut", "MainPet_Checked", "MainPet_UnChecked" ) ;
	m_FriendBtn.Init ( rect.left, rect.top, NULL ) ;
	m_FriendBtn.SetImages ( "MainFriend_Normal", "MainFriend_MoveIn", "MainFriend_MoveOut", "MainFriend_Checked", "MainFriend_UnChecked" ) ;
	m_SetupBtn.Init ( rect.left, rect.top, NULL ) ;
	m_SetupBtn.SetImages ( "MainSetup_Normal", "MainSetup_MoveIn", "MainSetup_MoveOut", "MainSetup_Checked", "MainSetup_UnChecked" ) ;
	m_ChatBtn.Init ( rect.left, rect.top, NULL ) ;
	m_ChatBtn.SetImages ( "MainTrade_Normal", "MainTrade_MoveIn", "MainTrade_MoveOut", "MainTrade_Checked", "MainTrade_UnChecked" ) ;
	m_TaskBtn.Init ( rect.left, rect.top, NULL ) ;
	m_TaskBtn.SetImages ( "MainTaskLog_Normal", "MainTaskLog_MoveIn", "MainTaskLog_MoveOut", "MainTaskLog_Checked", "MainTaskLog_UnChecked" ) ;
	m_GroupBtn.Init ( rect.left, rect.top, NULL ) ;
	m_GroupBtn.SetImages ( "MainTeam_Normal", "MainTeam_MoveIn", "MainTeam_MoveOut", "MainTeam_Checked", "MainTeam_UnChecked" ) ;
	m_FactionBtn.Init ( rect.left, rect.top, NULL ) ;
	m_FactionBtn.SetImages ( "MainSyn_Normal", "MainSyn_MoveIn", "MainSyn_MoveOut", "MainSyn_Checked", "MainSyn_UnChecked" ) ;
	m_BookBtn.Init ( rect.left, rect.top, NULL ) ;
	m_BookBtn.SetImages ( "MainBook_Normal", "MainBook_MoveIn", "MainBook_MoveOut", "MainBook_Checked", "MainBook_UnChecked" ) ;

	m_LeftBox0.Init ( rect.left, rect.top, 1, 4, 3 ) ;
	m_LeftBox0.ReSetGridSpace ( 4, 1 ) ;
	m_RightBox0.Init ( rect.left, rect.top, 1, g_nQUseAmount, 0x52 ) ;
	m_RightBox0.ReSetGridSpace ( 5, 1 ) ;

	m_BtnData36E754.Init ( rect.left, rect.top, "MainSale", 0, 0, "NULL", 2 ) ;
	m_BtnData36E754.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 127908 ), 0xFFFFFF ) ;
	m_BtnData36E20C.Init ( rect.left, rect.top, "MainBooth", 0, 0, "NULL", 2 ) ;
	m_BtnData36E20C.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 127262 ), 0xFFFFFF ) ;
	m_BtnData36DF68.Init ( rect.left, rect.top, "MainTeacherWin", 0, 0, "NULL", 2 ) ;
	m_BtnData36DF68.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 161234 ), 0xFFFFFF ) ;
	m_BtnData36E4B0.Init ( rect.left, rect.top, "Battle-Green", 0, 0, "NULL", 2 ) ;

	m_ExpPrg.Init ( rect.left, rect.top, "ProgressSExp", 0, 100, MY_PROGRESS_HRIGHT ) ;
	m_ExpGreenPrg.Init ( rect.left, rect.top, "DialogXPGreen", 0, 100, MY_PROGRESS_HRIGHT ) ;
	CRect rcXp ;
	m_XpPrg.GetWindowRect ( rcXp ) ;
	m_nXpWidth = rcXp.Width () ;
	m_XpPrg.Init ( rect.left, rect.top, "ProgressXp", 0, m_nXpWidth, MY_PROGRESS_HLEFT ) ;

	m_DlgEmotion.Register ( 365, CDlgMain::GetParent (), 2, 0 ) ;
	int nPickHeight = CDlgEmotion::GetRowAmount ( RoleDataQuery()->GetEmotionAmount (), 10 ) * 32 ;
	m_DlgEmotion.SetDlgPos ( 280, 680 - nPickHeight, 320, nPickHeight ) ;
	m_DlgEmotion.ShowWindow ( SW_SHOW ) ;
	m_DlgEmotion.EnableWindow ( false ) ;
	m_DlgEmotion.GetDlgRect ( rect ) ;
	m_DlgEmotion.m_rcDlg = rect ;

	int nEmotionWidth = rect.Width () ;
	nPickHeight = CDlgAct::GetRowAmount ( RoleDataQuery()->GetSocialityActionAmount (), 6 ) * 25 ;
	m_DlgAct.Register ( 428, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAct.GetDlgRect ( rect ) ;
	m_DlgAct.SetDlgPos ( nEmotionWidth + 280, 680 - nPickHeight, rect.Width (), nPickHeight ) ;
	m_DlgAct.ShowWindow ( SW_SHOW ) ;
	m_DlgAct.EnableWindow ( false ) ;

	m_DlgBidAuction.Register ( 346, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBidAuction.GetDlgRect ( rect ) ;
	m_DlgBidAuction.SetDlgPos ( 0, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 70, rect.Width (), rect.Height () ) ;
	m_DlgBidAuction.ShowWindow ( SW_SHOW ) ;
	m_DlgBidAuction.EnableWindow ( false ) ;

	m_DlgAucPackage.Register ( 349, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAucPackage.GetDlgRect ( rect ) ;
	m_DlgAucPackage.SetDlgPos ( 0, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgAucPackage.ShowWindow ( SW_SHOW ) ;
	m_DlgAucPackage.EnableWindow ( false ) ;

	m_DlgAddAucItem.Register ( 350, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAddAucItem.GetDlgRect ( rect ) ;
	m_DlgAddAucItem.SetDlgPos ( 0, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 60, rect.Width (), rect.Height () ) ;
	m_DlgAddAucItem.ShowWindow ( SW_SHOW ) ;
	m_DlgAddAucItem.EnableWindow ( false ) ;

	m_DlgIdentify.Register ( 284, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgIdentify.GetDlgRect ( rect ) ;
	m_DlgIdentify.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 45,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 30, rect.Width (), rect.Height () ) ;
	m_DlgIdentify.ShowWindow ( SW_SHOW ) ;
	m_DlgIdentify.EnableWindow ( false ) ;

	m_DlgSpecialRepair.Register ( 408, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgSpecialRepair.GetDlgRect ( rect ) ;
	m_DlgSpecialRepair.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 45,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 30, rect.Width (), rect.Height () ) ;
	m_DlgSpecialRepair.ShowWindow ( SW_SHOW ) ;
	m_DlgSpecialRepair.EnableWindow ( false ) ;

	m_DlgMarketRepair.Register ( 407, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMarketRepair.GetDlgRect ( rect ) ;
	m_DlgMarketRepair.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 45,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 30, rect.Width (), rect.Height () ) ;
	m_DlgMarketRepair.ShowWindow ( SW_SHOW ) ;
	m_DlgMarketRepair.EnableWindow ( false ) ;

	m_DlgNpcEquip.Register ( 258, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNpcEquip.GetDlgRect ( rect ) ;
	m_DlgNpcEquip.SetDlgPos ( 0, 500 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgNpcEquip.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcEquip.EnableWindow ( false ) ;

	m_DlgMonsterStorage.Register ( 434, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterStorage.GetDlgRect ( rect ) ;
	m_DlgMonsterStorage.SetDlgPos ( 0, 550 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterStorage.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterStorage.EnableWindow ( false ) ;

	m_DlgMonsterEvolve.Register ( 366, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterEvolve.GetDlgRect ( rect ) ;
	m_DlgMonsterEvolve.SetDlgPos ( 0, 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterEvolve.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterEvolve.EnableWindow ( false ) ;

	m_DlgMonsterImprove.Register ( 341, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterImprove.GetDlgRect ( rect ) ;
	m_DlgMonsterImprove.SetDlgPos ( 0, 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterImprove.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterImprove.EnableWindow ( false ) ;

	m_DlgMonsterHatch.Register ( 340, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterHatch.GetDlgRect ( rect ) ;
	m_DlgMonsterHatch.SetDlgPos ( 0, 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterHatch.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterHatch.EnableWindow ( false ) ;

	m_DlgAnnounceList.Register ( 337, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAnnounceList.GetDlgRect ( rect ) ;
	m_DlgAnnounceList.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 100, 500 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgAnnounceList.ShowWindow ( SW_SHOW ) ;
	m_DlgAnnounceList.EnableWindow ( false ) ;

	m_DlgAnnounceUp.Register ( 335, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAnnounceUp.GetDlgRect ( rect ) ;
	m_DlgAnnounceUp.SetDlgPos ( 0, 500 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgAnnounceUp.ShowWindow ( SW_SHOW ) ;
	m_DlgAnnounceUp.EnableWindow ( false ) ;

	m_DlgAnnounceInfo.Register ( 338, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAnnounceInfo.GetDlgRect ( rect ) ;
	m_DlgAnnounceInfo.SetDlgPos ( 0, 500 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgAnnounceInfo.ShowWindow ( SW_SHOW ) ;
	m_DlgAnnounceInfo.EnableWindow ( false ) ;

	m_DlgTaskUpItem.Register ( 334, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTaskUpItem.GetDlgRect ( rect ) ;
	m_DlgTaskUpItem.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, 200, rect.Width (), rect.Height () ) ;
	m_DlgTaskUpItem.ShowWindow ( SW_SHOW ) ;
	m_DlgTaskUpItem.EnableWindow ( false ) ;

	m_DlgFamilyNotice.Register ( 466, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFamilyNotice.GetDlgRect ( rect ) ; m_DlgFamilyNotice.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 130, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ; m_DlgFamilyNotice.ShowWindow ( SW_SHOW ) ; m_DlgFamilyNotice.EnableWindow ( false ) ;

	m_DlgPlayerTaskView.Register ( 327, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPlayerTaskView.GetDlgRect ( rect ) ;
	m_DlgPlayerTaskView.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgPlayerTaskView.ShowWindow ( SW_SHOW ) ;
	m_DlgPlayerTaskView.EnableWindow ( false ) ;

	m_DlgPlayerTaskUp.Register ( 329, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPlayerTaskUp.GetDlgRect ( rect ) ;
	m_DlgPlayerTaskUp.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgPlayerTaskUp.ShowWindow ( SW_SHOW ) ;
	m_DlgPlayerTaskUp.EnableWindow ( false ) ;

	m_DlgPlayerTaskList.Register ( 328, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPlayerTaskList.GetDlgRect ( rect ) ;
	m_DlgPlayerTaskList.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgPlayerTaskList.ShowWindow ( SW_SHOW ) ;
	m_DlgPlayerTaskList.EnableWindow ( false ) ;

	m_DlgInsHelp.Register ( 272, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgInsHelp.GetDlgRect ( rect ) ;
	m_DlgInsHelp.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 100, rect.Width (), rect.Height () ) ;
	m_DlgInsHelp.ShowWindow ( SW_SHOW ) ;
	m_DlgInsHelp.EnableWindow ( false ) ;

	m_DlgBigmap.Register ( 325, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBigmap.GetDlgRect ( rect ) ;
	m_DlgBigmap.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgBigmap.ShowWindow ( SW_SHOW ) ;
	m_DlgBigmap.EnableWindow ( false ) ;

	m_DlgKnightage.Register ( 307, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgKnightage.GetDlgRect ( rect ) ;
	m_DlgKnightage.SetDlgPos ( CMyBitmap::GetScreenWidth () - 70 - rect.Width (), 435 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgKnightage.ShowWindow ( SW_SHOW ) ;
	m_DlgKnightage.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgKnightage.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainFaction, &m_DlgKnightage ) ) ;

	m_DlgMonster.Register ( 299, CDlgMain::GetParent (), 0, 0 ) ;
	m_DlgMonster.GetDlgRect ( rect ) ;
	m_DlgMonster.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 100, 0, rect.Width (), rect.Height () ) ;
	m_DlgMonster.ShowWindow ( SW_SHOW ) ;
	m_DlgMonster.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgMonster.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainMonster, &m_DlgMonster ) ) ;

	m_DlgQuery.Register ( 131, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgQuery.GetDlgRect ( rect ) ;
	m_DlgQuery.SetDlgPos ( CMyBitmap::GetScreenWidth () - 100 - rect.Width (), 20, rect.Width (), rect.Height () ) ;
	m_DlgQuery.ShowWindow ( SW_SHOW ) ;
	m_DlgQuery.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgQuery.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainQuery, &m_DlgQuery ) ) ;

	m_DlgMpcGoods.Register ( 153, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMpcGoods.GetDlgRect ( rect ) ;
	m_DlgMpcGoods.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 25, 445, rect.Width (), rect.Height () ) ;
	m_DlgMpcGoods.ShowWindow ( SW_SHOW ) ;
	m_DlgMpcGoods.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgMpcGoods.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainGood, &m_DlgMpcGoods ) ) ;
	m_DlgSeizeEntry.Register ( 699, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSeizeEntry.GetDlgRect ( rect ) ; m_DlgSeizeEntry.SetDlgPos ( -500 - rect.Width () + CMyBitmap::GetScreenWidth (), 460, rect.Width (), rect.Height () ) ; m_DlgSeizeEntry.ShowWindow ( SW_SHOW ) ; m_DlgSeizeEntry.EnableWindow ( false ) ;
	m_DlgMonsterDrop.Register ( 430, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterDrop.GetDlgRect ( rect ) ;
	m_DlgMonsterDrop.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 16,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgMonsterDrop.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterDrop.EnableWindow ( false ) ;
	m_DlgMonsterDropStar.Register ( 449, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterDropStar.GetDlgRect ( rect ) ;
	m_DlgMonsterDropStar.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 34,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgMonsterDropStar.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterDropStar.EnableWindow ( false ) ;
	m_DlgMonsterNewLife.Register ( 383, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterNewLife.GetDlgRect ( rect ) ;
	m_DlgMonsterNewLife.SetDlgPos ( 0, 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterNewLife.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterNewLife.EnableWindow ( false ) ;
	m_DlgMonsterNewTalent.Register ( 384, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterNewTalent.GetDlgRect ( rect ) ;
	m_DlgMonsterNewTalent.SetDlgPos ( 0, 470 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMonsterNewTalent.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterNewTalent.EnableWindow ( false ) ;

	m_DlgEidolonRank.Register ( 433, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEidolonRank.GetDlgRect ( rect ) ;
	CRect rcMonster ;
	m_DlgMonster.GetDlgRect ( rcMonster ) ;
	CDlgMain::ScreenToClient ( rcMonster ) ;
	m_DlgEidolonRank.SetDlgPos ( rcMonster.left - rect.Width (), rcMonster.top, rect.Width (), rect.Height () ) ;
	m_DlgEidolonRank.ShowWindow ( SW_SHOW ) ;
	m_DlgEidolonRank.EnableWindow ( false ) ;
	m_DlgQueryRolePotency.Register ( 429, CDlgMain::GetParent (), 2, 0 ) ;
	CRect rcPotency ;
	m_DlgQueryRolePotency.GetDlgRect ( rcPotency ) ;
	m_DlgQueryRolePotency.SetDlgPos ( CMyBitmap::GetScreenWidth () - 100 - rect.Width () - rcPotency.Width (), 500 - rect.Height (),
		rcPotency.Width (), rcPotency.Height () ) ;
	m_DlgQueryRolePotency.ShowWindow ( SW_SHOW ) ;
	m_DlgQueryRolePotency.EnableWindow ( false ) ;

	m_DlgPotencyOther.Register ( 465, CDlgMain::GetParent (), 2, 0 ) ; m_DlgPotencyOther.GetDlgRect ( rcPotency ) ; m_DlgPotencyOther.SetDlgPos ( CMyBitmap::GetScreenWidth () - 100 - rect.Width () - rcPotency.Width (), 500 - rect.Height (), rcPotency.Width (), rcPotency.Height () ) ; m_DlgPotencyOther.ShowWindow ( SW_SHOW ) ; m_DlgPotencyOther.EnableWindow ( false ) ;
	{ CRect rcRank ; m_DlgPotencyRank.Register ( 470, CDlgMain::GetParent (), 2, 0 ) ; m_DlgPotencyRank.GetDlgRect ( rcRank ) ; m_DlgPotencyRank.SetDlgPos ( CMyBitmap::GetScreenWidth () - 100 - rect.Width () - rcRank.Width (), 500 - rect.Height (), rcRank.Width (), rcRank.Height () ) ; m_DlgPotencyRank.ShowWindow ( SW_SHOW ) ; m_DlgPotencyRank.EnableWindow ( false ) ; }

	CDlgMain::GetDlgRect ( rect ) ;
	int nMainHeight = rect.Height () ;
	m_DlgTalk.Register ( 145, CDlgMain::GetParent (), 0, 0 ) ;
	m_DlgTalk.GetDlgRect ( rect ) ;
	m_DlgTalk.SetDlgPos ( 33, CMyBitmap::GetScreenHeight () - rect.Height () - nMainHeight, rect.Width (), rect.Height () ) ;
	m_DlgTalk.ShowWindow ( SW_SHOW ) ;
	m_DlgTalk.EnableWindow ( false ) ;
	AddBottom ( &m_DlgTalk ) ;

	m_DlgTaskLog.Register ( 386, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTaskLog.GetDlgRect ( rect ) ;
	m_DlgTaskLog.SetDlgPos ( 0, CMyBitmap::GetScreenHeight () - 230 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgTaskLog.ShowWindow ( SW_SHOW ) ;
	m_DlgTaskLog.EnableWindow ( false ) ;

	g_objGameMsg.GetShowLines () ;
	CMyBitmap::GetFontSize () ;

	m_DlgTalk.m_MenuTalk.GetDlgRect ( rect ) ;
	m_DlgTalk.m_MenuTalk.MoveWindow ( 82, CMyBitmap::GetScreenHeight () - 80 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgTalk.m_MenuTalk.ShowWindow ( SW_SHOW ) ;
	m_DlgTalk.m_MenuTalk.EnableWindow ( false ) ;
	m_DlgEnemyFriend.Register ( 269, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEnemyFriend.GetDlgRect ( rect ) ;
	m_DlgEnemyFriend.SetDlgPos ( CMyBitmap::GetScreenWidth () - 100 - rect.Width (), 450 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgEnemyFriend.ShowWindow ( SW_SHOW ) ;
	m_DlgEnemyFriend.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgEnemyFriend.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainFriend, &m_DlgEnemyFriend ) ) ;

	m_DlgFriendShare.Register ( 644, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFriendShare.GetDlgRect ( rect ) ; m_DlgFriendShare.SetDlgPos ( CMyBitmap::GetScreenWidth () - ( rect.Width () * 2 + 100 ), 450 - rect.Height (), rect.Width (), rect.Height () ) ; m_DlgFriendShare.ShowWindow ( SW_SHOW ) ; m_DlgFriendShare.EnableWindow ( false ) ; CMyDialog::AddProxy ( m_DlgFriendShare.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgFriendShare> ( &m_DlgFriendShare, 0, &m_DlgFriendShare ) ) ;

	m_DlgMsg.Register ( 280, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMsg.GetDlgRect ( rect ) ;
	m_DlgMsg.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 100, 450 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMsg.ShowWindow ( SW_SHOW ) ;
	m_DlgMsg.EnableWindow ( false ) ;

	m_DlgTrade.Register ( 137, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTrade.GetDlgRect ( rect ) ;
	m_DlgTrade.SetDlgPos ( 10, 550 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgTrade.ShowWindow ( SW_SHOW ) ;
	m_DlgTrade.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgTrade.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgTrade> ( &m_DlgTrade, 0, &m_DlgTrade ) ) ;

	m_DlgTaskInfo.Register ( 387, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTaskInfo.GetDlgRect ( rect ) ;
	m_DlgTaskInfo.SetDlgPos ( 290, CMyBitmap::GetScreenHeight () - 230 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgTaskInfo.ShowWindow ( SW_SHOW ) ;
	m_DlgTaskInfo.EnableWindow ( false ) ;

	m_DlgSetup.Register ( 138, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgSetup.GetDlgRect ( rect ) ;
	m_DlgSetup.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 100, rect.Width (), rect.Height () ) ;
	m_DlgSetup.ShowWindow ( SW_SHOW ) ;
	m_DlgSetup.EnableWindow ( false ) ;

	m_DlgNpcBuy.Register ( 152, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNpcBuy.GetDlgRect ( rect ) ;
	m_DlgNpcBuy.SetDlgPos ( 10, 150, rect.Width (), rect.Height () ) ;
	m_DlgNpcBuy.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcBuy.EnableWindow ( false ) ;
	m_DlgSeizeEquip.Register ( 701, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSeizeEquip.GetDlgRect ( rect ) ; m_DlgSeizeEquip.SetDlgPos ( 10, 150, rect.Width (), rect.Height () ) ; m_DlgSeizeEquip.ShowWindow ( SW_SHOW ) ; m_DlgSeizeEquip.EnableWindow ( false ) ;
	m_DlgSeizeAward.Register ( 702, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSeizeAward.GetDlgRect ( rect ) ; m_DlgSeizeAward.SetDlgPos ( 410, 150, rect.Width (), rect.Height () ) ; m_DlgSeizeAward.ShowWindow ( SW_SHOW ) ; m_DlgSeizeAward.EnableWindow ( false ) ;

	m_DlgGodBless.Register ( 443, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgGodBless.GetDlgRect ( rect ) ;
	m_DlgGodBless.SetDlgPos ( CMyBitmap::GetScreenWidth () - 127 - rect.Width (), 400 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgGodBless.ShowWindow ( SW_SHOW ) ;
	m_DlgGodBless.EnableWindow ( false ) ;

	m_DlgPigeonQueue.Register ( 447, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPigeonQueue.GetDlgRect ( rect ) ;
	m_DlgPigeonQueue.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 15,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgPigeonQueue.ShowWindow ( SW_SHOW ) ;
	m_DlgPigeonQueue.EnableWindow ( false ) ;
	m_DlgPigeonQueue.SetMode ( 0 ) ;

	m_DlgEudSell.Register ( 467, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudSell.GetDlgRect ( rect ) ; { int nY = ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 ; m_DlgEudSell.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 35, nY, rect.Width (), rect.Height () ) ; } m_DlgEudSell.ShowWindow ( SW_SHOW ) ; m_DlgEudSell.EnableWindow ( false ) ;
	m_DlgVipInfo.Register ( 600, CDlgMain::GetParent (), 2, 0 ) ; m_DlgVipInfo.GetDlgRect ( rect ) ; m_DlgVipInfo.SetDlgPos ( 230, 230, 200, 300 ) ; m_DlgVipInfo.ShowWindow ( SW_SHOW ) ; m_DlgVipInfo.EnableWindow ( false ) ;
	m_DlgVip.Register ( 476, CDlgMain::GetParent (), 2, 0 ) ; m_DlgVip.GetDlgRect ( rect ) ; { int nY = ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 ; m_DlgVip.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 35, nY, rect.Width (), rect.Height () ) ; } m_DlgVip.ShowWindow ( SW_SHOW ) ; m_DlgVip.EnableWindow ( false ) ;
	m_DlgHatchBatch.Register ( 481, CDlgMain::GetParent (), 2, 0 ) ; m_DlgHatchBatch.GetDlgRect ( rect ) ; m_DlgHatchBatch.SetDlgPos ( 20, 100, 440, 490 ) ; m_DlgHatchBatch.ShowWindow ( SW_SHOW ) ; m_DlgHatchBatch.EnableWindow ( false ) ;
	m_DlgEudPurchaseList.Register ( 469, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchaseList.GetDlgRect ( rect ) ; m_DlgEudPurchaseList.SetDlgPos ( 400, 100, rect.Width (), rect.Height () ) ; m_DlgEudPurchaseList.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchaseList.EnableWindow ( false ) ;
	m_DlgEudPurchaseEdit.Register ( 472, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchaseEdit.GetDlgRect ( rect ) ; m_DlgEudPurchaseEdit.SetDlgPos ( 400, 100, rect.Width (), rect.Height () ) ; m_DlgEudPurchaseEdit.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchaseEdit.EnableWindow ( false ) ;
	m_DlgEudPurchaseType.Register ( 474, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchaseType.GetDlgRect ( rect ) ; m_DlgEudPurchaseType.SetDlgPos ( 400, 100, rect.Width (), rect.Height () ) ; m_DlgEudPurchaseType.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchaseType.EnableWindow ( false ) ;
	m_DlgEudPurchase.Register ( 468, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchase.GetDlgRect ( rect ) ; m_DlgEudPurchase.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ; m_DlgEudPurchase.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchase.EnableWindow ( false ) ;
	m_DlgEudPurchasePost.Register ( 473, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchasePost.GetDlgRect ( rect ) ; m_DlgEudPurchasePost.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ; m_DlgEudPurchasePost.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchasePost.EnableWindow ( false ) ;

	m_DlgAffinity.Register ( 444, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAffinity.GetDlgRect ( rect ) ;
	{
		int nHeight = ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 ;
		m_DlgAffinity.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
			nHeight, rect.Width (), rect.Height () ) ;
	}
	m_DlgAffinity.ShowWindow ( SW_SHOW ) ;
	m_DlgAffinity.EnableWindow ( false ) ;

	m_DlgImprove.Register ( 211, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgImprove.GetDlgRect ( rect ) ;
	m_DlgImprove.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 70,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 80, rect.Width (), rect.Height () ) ;
	m_DlgImprove.ShowWindow ( SW_SHOW ) ;
	m_DlgImprove.EnableWindow ( false ) ;

	m_DlgNpcFace.Register ( 212, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNpcFace.GetDlgRect ( rect ) ;
	m_DlgNpcFace.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ;
	m_DlgNpcFace.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcFace.EnableWindow ( false ) ;

	m_DlgNpcHair.Register ( 389, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNpcHair.GetDlgRect ( rect ) ;
	m_DlgNpcHair.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ;
	m_DlgNpcHair.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcHair.EnableWindow ( false ) ;

	m_DlgEmbed.Register ( 229, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEmbed.GetDlgRect ( rect ) ;
	m_DlgEmbed.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 50,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgEmbed.ShowWindow ( SW_SHOW ) ;
	m_DlgEmbed.EnableWindow ( false ) ;

	m_DlgGemInlay.Register ( 375, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgGemInlay.GetDlgRect ( rect ) ;
	m_DlgGemInlay.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 70,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 80, rect.Width (), rect.Height () ) ;
	m_DlgGemInlay.ShowWindow ( SW_SHOW ) ;
	m_DlgGemInlay.EnableWindow ( false ) ;

	m_DlgMsgSend.Register ( 232, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMsgSend.GetDlgRect ( rect ) ;
	m_DlgMsgSend.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 295, 450 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMsgSend.ShowWindow ( SW_SHOW ) ;
	m_DlgMsgSend.EnableWindow ( false ) ;

	m_DlgMsgReceive.Register ( 238, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMsgReceive.GetDlgRect ( rect ) ;
	m_DlgMsgReceive.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 295, 450 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgMsgReceive.ShowWindow ( SW_SHOW ) ;
	m_DlgMsgReceive.EnableWindow ( false ) ;

	m_DlgMpcBooth.Register ( 233, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMpcBooth.GetDlgRect ( rect ) ;
	m_DlgMpcBooth.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ;
	m_DlgMpcBooth.ShowWindow ( SW_SHOW ) ;
	m_DlgMpcBooth.EnableWindow ( false ) ;

	m_DlgNpcBooth.Register ( 234, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNpcBooth.GetDlgRect ( rect ) ;
	m_DlgNpcBooth.SetDlgPos ( 0, 100, rect.Width (), rect.Height () ) ;
	m_DlgNpcBooth.ShowWindow ( SW_SHOW ) ;
	m_DlgNpcBooth.EnableWindow ( false ) ;

	m_DlgBoothAdBar.Register ( 603, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBoothAdBar.GetDlgRect ( rect ) ;
	m_DlgBoothAdBar.SetDlgPos ( 0, 0, 1024, 100 ) ;
	m_DlgBoothAdBar.ShowWindow ( SW_SHOW ) ;
	m_DlgBoothAdBar.EnableWindow ( false ) ;

	m_DlgHawk.Register ( 235, CDlgMain::GetParent (), 2, 0 ) ;
	CRect rcBooth ;
	m_DlgMpcBooth.GetDlgRect ( rcBooth ) ;
	m_DlgHawk.GetDlgRect ( rect ) ;
	m_DlgHawk.SetDlgPos ( rcBooth.Width () + 10, 100, rect.Width (), rect.Height () ) ;
	m_DlgHawk.ShowWindow ( SW_SHOW ) ;
	m_DlgHawk.EnableWindow ( false ) ;

	m_DlgDice.Register ( 262, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgDice.GetDlgRect ( rect ) ;
	m_DlgDice.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 120, rect.Width (), rect.Height () ) ;
	m_DlgDice.ShowWindow ( SW_SHOW ) ;
	m_DlgDice.EnableWindow ( false ) ;

	m_DlgDiceList.Register ( 267, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgDiceList.GetDlgRect ( rect ) ;
	m_DlgDiceList.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 342, 120, rect.Width (), rect.Height () ) ;
	m_DlgDiceList.ShowWindow ( SW_SHOW ) ;
	m_DlgDiceList.EnableWindow ( false ) ;

	m_DlgOfflineExercise.Register ( 439, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgOfflineExercise.GetDlgRect ( rect ) ;
	m_DlgOfflineExercise.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ;
	m_DlgOfflineExercise.ShowWindow ( SW_SHOW ) ;
	m_DlgOfflineExercise.EnableWindow ( false ) ;

	{
		CRect rcInduct ;
		m_DlgInduct.Register ( 511, CDlgMain::GetParent (), 2, 0 ) ;
		m_DlgInduct.GetDlgRect ( rcInduct ) ;
		m_DlgInduct.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 + 250, 100, rcInduct.Width (), rcInduct.Height () ) ;
		m_DlgInduct.ShowWindow ( SW_SHOW ) ;
		m_DlgInduct.EnableWindow ( false ) ;
	}
	CMyDialog::AddProxy ( m_DlgGroup.GetSerial (), new ( std::nothrow ) CDlgMainProxy ( this, &CDlgMain::OnMainGroup, &m_DlgGroup ) ) ;

	m_DlgGroupInfo.Register ( 390, CDlgMain::GetParent (), 2, 0 ) ;
	CRect rcInfo ;
	m_DlgGroupInfo.GetDlgRect ( rcInfo ) ;
	m_DlgGroupInfo.SetDlgPos ( CMyBitmap::GetScreenWidth () - 20 - rect.Width () - rcInfo.Width (), CMyBitmap::GetScreenHeight () - 160 - rcInfo.Height (),
		rcInfo.Width (), rcInfo.Height () ) ;
	m_DlgGroupInfo.ShowWindow ( SW_SHOW ) ;
	m_DlgGroupInfo.EnableWindow ( false ) ;

	m_DlgXp.Register ( 189, CDlgMain::GetParent (), 0, 0 ) ;
	m_DlgXp.SetDlgPos ( CMyBitmap::GetScreenWidth () - 105, CMyBitmap::GetScreenHeight () - 165, 50, 100 ) ;
	m_DlgXp.ShowWindow ( SW_HIDE ) ;

	m_DlgTeamInvite.Register ( 392, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTeamInvite.GetDlgRect ( rect ) ;
	m_DlgTeamInvite.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgTeamInvite.ShowWindow ( SW_SHOW ) ;
	m_DlgTeamInvite.EnableWindow ( false ) ;

	m_DlgEidolonRequest.Register ( 462, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEidolonRequest.GetDlgRect ( rect ) ;
	m_DlgEidolonRequest.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ;
	m_DlgEidolonRequest.ShowWindow ( SW_SHOW ) ;
	m_DlgEidolonRequest.EnableWindow ( false ) ;

	m_DlgEudPurchaseAsk.Register ( 475, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudPurchaseAsk.GetDlgRect ( rect ) ; m_DlgEudPurchaseAsk.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 50, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ; m_DlgEudPurchaseAsk.ShowWindow ( SW_SHOW ) ; m_DlgEudPurchaseAsk.EnableWindow ( false ) ;
	m_DlgTotemRegister.Register ( 486, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTotemRegister.GetDlgRect ( rect ) ; m_DlgTotemRegister.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 50, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, 400, 300 ) ; m_DlgTotemRegister.ShowWindow ( SW_SHOW ) ; m_DlgTotemRegister.EnableWindow ( false ) ;
	m_DlgEidolonRequest2.Register ( 462, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEidolonRequest2.GetDlgRect ( rect ) ;
	m_DlgEidolonRequest2.SetDlgPos ( 400, 100, rect.Width (), rect.Height () ) ;
	m_DlgEidolonRequest2.ShowWindow ( SW_SHOW ) ;
	m_DlgEidolonRequest2.EnableWindow ( false ) ;

	m_DlgMercenary.Register ( 403, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMercenary.GetDlgRect ( rect ) ;
	m_DlgMercenary.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 100, rect.Width (), rect.Height () ) ;
	m_DlgMercenary.ShowWindow ( SW_SHOW ) ;
	m_DlgMercenary.EnableWindow ( false ) ;

	m_DlgMercenaryMission.Register ( 404, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMercenaryMission.GetDlgRect ( rect ) ;
	m_DlgMercenaryMission.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2,
		( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2 - 100, rect.Width (), rect.Height () ) ;
	m_DlgMercenaryMission.ShowWindow ( SW_SHOW ) ;
	m_DlgMercenaryMission.EnableWindow ( false ) ;

	m_DlgTalk.GetDlgRect ( rect ) ;
	rect.Height () ;
	m_DlgChannel.Register ( 405, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgChannel.GetDlgRect ( rect ) ;
	m_DlgChannel.SetDlgPos ( 33, 631, rect.Width (), rect.Height () ) ;
	m_DlgChannel.ShowWindow ( SW_SHOW ) ;
	m_DlgChannel.EnableWindow ( false ) ;

	m_DlgMonsterMorph.Register ( 417, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterMorph.GetDlgRect ( rect ) ;
	m_DlgMonsterMorph.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterMorph.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterMorph.EnableWindow ( false ) ;

	m_DlgMonsterMorphResult.Register ( 418, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterMorphResult.GetDlgRect ( rect ) ;
	m_DlgMonsterMorphResult.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterMorphResult.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterMorphResult.EnableWindow ( false ) ;

	m_DlgPetHuanSheng.Register ( 601, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPetHuanSheng.GetDlgRect ( rect ) ;
	m_DlgPetHuanSheng.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgPetHuanSheng.ShowWindow ( SW_SHOW ) ;
	m_DlgPetHuanSheng.EnableWindow ( false ) ;

	m_DlgMonsterScore.Register ( 422, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterScore.GetDlgRect ( rect ) ;
	m_DlgMonsterScore.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterScore.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterScore.EnableWindow ( false ) ;

	m_DlgGetAward.Register ( 458, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgGetAward.GetDlgRect ( rect ) ;
	m_DlgGetAward.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgGetAward.ShowWindow ( SW_SHOW ) ;
	m_DlgGetAward.EnableWindow ( false ) ;

	m_DlgMonsterScoreQuality.Register ( 423, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterScoreQuality.GetDlgRect ( rect ) ;
	m_DlgMonsterScoreQuality.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterScoreQuality.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterScoreQuality.EnableWindow ( false ) ;

	m_DlgExpBall.Register ( 427, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgExpBall.GetDlgRect ( rect ) ;
	m_DlgExpBall.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgExpBall.ShowWindow ( SW_SHOW ) ;
	m_DlgExpBall.EnableWindow ( false ) ;

	m_DlgMonsterExpCrystal.Register ( 432, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterExpCrystal.GetDlgRect ( rect ) ;
	m_DlgMonsterExpCrystal.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterExpCrystal.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterExpCrystal.EnableWindow ( false ) ;

	m_DlgMonsterLuck.Register ( 438, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterLuck.GetDlgRect ( rect ) ;
	m_DlgMonsterLuck.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgMonsterLuck.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterLuck.EnableWindow ( false ) ;

	m_DlgMonsterTalent.Register ( 445, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterTalent.GetDlgRect ( rect ) ;
	m_DlgMonsterTalent.SetDlgPos ( 215, 100, rect.Width (), rect.Height () ) ;
	m_DlgMonsterTalent.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterTalent.EnableWindow ( false ) ;

	m_DlgSellToken.Register ( 446, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgSellToken.GetDlgRect ( rect ) ;
	m_DlgSellToken.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ;
	m_DlgSellToken.ShowWindow ( SW_SHOW ) ;
	m_DlgSellToken.EnableWindow ( false ) ;

	m_DlgNobilityDonate.Register ( 510, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNobilityDonate.GetDlgRect ( rect ) ;
	m_DlgNobilityDonate.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - 50,
		rect.Width (), rect.Height () ) ;
	m_DlgNobilityDonate.ShowWindow ( SW_SHOW ) ;
	m_DlgNobilityDonate.EnableWindow ( false ) ;
	m_DlgNobilityTop.Register ( 637, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNobilityTop.GetDlgRect ( rect ) ;
	m_DlgNobilityTop.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgNobilityTop.ShowWindow ( SW_SHOW ) ;
	m_DlgNobilityTop.EnableWindow ( false ) ;
	m_DlgShopChoose.Register ( 513, CDlgMain::GetParent (), 2, 0 ) ; m_DlgShopChoose.GetDlgRect ( rect ) ; m_DlgShopChoose.SetDlgPos ( 200, 200, 400, 300 ) ; m_DlgShopChoose.ShowWindow ( SW_SHOW ) ; m_DlgShopChoose.EnableWindow ( false ) ;
	m_DlgNobilityList.Register ( 512, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgNobilityList.GetDlgRect ( rect ) ;
	m_DlgNobilityList.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - 20,
		rect.Width (), rect.Height () ) ;
	m_DlgNobilityList.ShowWindow ( SW_SHOW ) ;
	m_DlgNobilityList.EnableWindow ( false ) ;

	CRect rcMain ;
	CDlgMain::GetDlgRect ( rcMain ) ;
	m_DlgInvest.Register ( 453, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgInvest.GetDlgRect ( rect ) ;
	m_DlgInvest.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgInvest.ShowWindow ( SW_SHOW ) ;
	m_DlgInvest.EnableWindow ( false ) ;

	m_DlgInvestMoney.Register ( 454, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgInvestMoney.GetDlgRect ( rect ) ;
	m_DlgInvestMoney.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgInvestMoney.ShowWindow ( SW_SHOW ) ;
	m_DlgInvestMoney.EnableWindow ( false ) ;

	m_DlgBoothInfo.Register ( 455, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBoothInfo.GetDlgRect ( rect ) ;
	m_DlgBoothInfo.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgBoothInfo.ShowWindow ( SW_SHOW ) ;
	m_DlgBoothInfo.EnableWindow ( false ) ;

	m_DlgBoothMoney.Register ( 452, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBoothMoney.GetDlgRect ( rect ) ;
	m_DlgBoothMoney.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgBoothMoney.ShowWindow ( SW_SHOW ) ;
	m_DlgBoothMoney.EnableWindow ( false ) ;

	m_DlgBoothPurchase.Register ( 451, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBoothPurchase.GetDlgRect ( rect ) ;
	m_DlgBoothPurchase.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgBoothPurchase.ShowWindow ( SW_SHOW ) ;
	m_DlgBoothPurchase.EnableWindow ( false ) ;

	m_DlgMonsterDropStar2.Register ( 449, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterDropStar2.GetDlgRect ( rect ) ;
	m_DlgMonsterDropStar2.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 34, CMyBitmap::GetScreenHeight () / 2 - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgMonsterDropStar2.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterDropStar2.EnableWindow ( false ) ;

	m_DlgMonsterBook.Register ( 2328, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgMonsterBook.GetDlgRect ( rect ) ;
	m_DlgMonsterBook.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ;
	m_DlgMonsterBook.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterBook.EnableWindow ( false ) ;

	m_DlgTyroHelpGuide.Create ( 457, CDlgMain::GetParent () ) ;
	m_DlgTyroHelpGuide.GetWindowRect ( rect ) ;
	m_DlgTyroHelpGuide.MoveWindow ( 855, 176, 94, 72, FALSE ) ;
	m_DlgTyroHelpGuide.ShowWindow ( SW_SHOW ) ;
	m_DlgTyroHelpGuide.EnableWindow ( false ) ;

	m_DlgDepot.Register ( 161, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgDepot.GetDlgRect ( rect ) ;
	m_DlgDepot.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width () - 127, 400 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgDepot.ShowWindow ( SW_SHOW ) ;
	m_DlgDepot.EnableWindow ( false ) ;

	m_DlgBillboardList.Register ( 461, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBillboardList.GetDlgRect ( rect ) ;
	m_DlgBillboardList.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 145, rect.Width (), rect.Height () ) ;
	m_DlgBillboardList.ShowWindow ( SW_SHOW ) ;
	m_DlgBillboardList.EnableWindow ( false ) ;

	m_DlgBillboardAdd.Register ( 460, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBillboardAdd.GetDlgRect ( rect ) ;
	m_DlgBillboardAdd.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2,
		CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - rcMain.Height (), rect.Width (), rect.Height () ) ;
	m_DlgBillboardAdd.ShowWindow ( SW_SHOW ) ;
	m_DlgBillboardAdd.EnableWindow ( false ) ;

	m_DlgPigeonQueue2.Register ( 447, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPigeonQueue2.GetDlgRect ( rect ) ;
	m_DlgPigeonQueue2.SetDlgPos ( 0, 160, rect.Width (), rect.Height () ) ;
	m_DlgPigeonQueue2.ShowWindow ( SW_SHOW ) ;
	m_DlgPigeonQueue2.EnableWindow ( false ) ;
	m_DlgPigeonQueue2.SetMode ( 1 ) ;

	m_DlgPigeonQueue3.Register ( 447, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPigeonQueue3.GetDlgRect ( rect ) ;
	m_DlgPigeonQueue3.SetDlgPos ( rect.Width (), 160, rect.Width (), rect.Height () ) ;
	m_DlgPigeonQueue3.ShowWindow ( SW_SHOW ) ;
	m_DlgPigeonQueue3.EnableWindow ( false ) ;
	m_DlgPigeonQueue3.SetMode ( 2 ) ;

	m_DlgEudBook.Register ( 464, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudBook.GetDlgRect ( rect ) ; m_DlgEudBook.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 25, 100, rect.Width (), rect.Height () ) ; m_DlgEudBook.ShowWindow ( SW_SHOW ) ; m_DlgEudBook.EnableWindow ( false ) ;
	m_DlgPathFind.Register ( 477, CDlgMain::GetParent (), 2, 0 ) ; AddBottom ( &m_DlgPathFind ) ; m_DlgPathFind.GetDlgRect ( rect ) ; m_DlgPathFind.SetDlgPos ( -25 - rect.Width () + CMyBitmap::GetScreenWidth (), 140, rect.Width (), rect.Height () ) ; m_DlgPathFind.ShowWindow ( SW_SHOW ) ; m_DlgPathFind.EnableWindow ( false ) ;
	m_DlgBoothTarget.Register ( 606, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBoothTarget.GetDlgRect ( rect ) ;
	m_DlgBoothTarget.SetDlgPos ( -25 - rect.Width () + CMyBitmap::GetScreenWidth (), 140, rect.Width (), rect.Height () ) ;
	m_DlgBoothTarget.ShowWindow ( SW_SHOW ) ;
	m_DlgBoothTarget.EnableWindow ( false ) ;
	m_DlgStoneShop.Register ( 480, CDlgMain::GetParent (), 2, 0 ) ; m_DlgStoneShop.GetDlgRect ( rect ) ; m_DlgStoneShop.SetDlgPos ( 10, 80, rect.Width (), rect.Height () ) ; m_DlgStoneShop.ShowWindow ( SW_SHOW ) ; m_DlgStoneShop.EnableWindow ( false ) ;
	m_DlgCoatTrade.Register ( 504, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCoatTrade.GetDlgRect ( rect ) ; m_DlgCoatTrade.SetDlgPos ( 25, 120, 450, 450 ) ; m_DlgCoatTrade.ShowWindow ( SW_SHOW ) ; m_DlgCoatTrade.EnableWindow ( false ) ;
	m_DlgEudWanted.Register ( 479, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudWanted.GetDlgRect ( rect ) ; m_DlgEudWanted.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgEudWanted.ShowWindow ( SW_SHOW ) ; m_DlgEudWanted.EnableWindow ( false ) ;
	m_DlgTrusteeship.Register ( 483, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTrusteeship.GetDlgRect ( rect ) ; m_DlgTrusteeship.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 120, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgTrusteeship.ShowWindow ( SW_SHOW ) ; m_DlgTrusteeship.EnableWindow ( false ) ;
	m_DlgTrusteeMorph.Register ( 482, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTrusteeMorph.GetDlgRect ( rect ) ; m_DlgTrusteeMorph.SetDlgPos ( 100, 160, rect.Width (), rect.Height () ) ; m_DlgTrusteeMorph.ShowWindow ( SW_SHOW ) ; m_DlgTrusteeMorph.EnableWindow ( false ) ;
	m_DlgEudemonRank.Register ( 484, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudemonRank.GetDlgRect ( rect ) ; m_DlgEudemonRank.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 80, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgEudemonRank.ShowWindow ( SW_SHOW ) ; m_DlgEudemonRank.EnableWindow ( false ) ;
	m_DlgPetAnima.Register ( 485, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPetAnima.GetDlgRect ( rect ) ;
	m_DlgPetAnima.SetDlgPos ( 0, -230 - rect.Height () + CMyBitmap::GetScreenHeight (), rect.Width (), rect.Height () ) ;
	m_DlgPetAnima.ShowWindow ( SW_SHOW ) ;
	m_DlgPetAnima.EnableWindow ( false ) ;
	m_DlgFamilyWar.Register ( 501, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFamilyWar.GetDlgRect ( rect ) ; m_DlgFamilyWar.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, -230 - rect.Height () + CMyBitmap::GetScreenHeight (), rect.Width (), rect.Height () ) ; m_DlgFamilyWar.ShowWindow ( SW_SHOW ) ; m_DlgFamilyWar.EnableWindow ( false ) ;
	m_DlgSynAppoint.Register ( 499, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgSynAppoint.GetDlgRect ( rect ) ;
	m_DlgSynAppoint.SetDlgPos ( 10, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ;
	m_DlgSynAppoint.ShowWindow ( SW_SHOW ) ;
	m_DlgSynAppoint.EnableWindow ( false ) ;
	m_DlgSynColonel.Register ( 521, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSynColonel.GetDlgRect ( rect ) ; m_DlgSynColonel.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 180, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgSynColonel.ShowWindow ( SW_SHOW ) ; m_DlgSynColonel.EnableWindow ( false ) ;
	m_DlgSynName.Register ( 522, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSynName.GetDlgRect ( rect ) ; m_DlgSynName.SetDlgPos ( 500, 150, rect.Width (), rect.Height () ) ; m_DlgSynName.ShowWindow ( SW_SHOW ) ; m_DlgSynName.EnableWindow ( false ) ;
	m_DlgSynOfficer.Register ( 520, CDlgMain::GetParent (), 2, 0 ) ; m_DlgSynOfficer.GetDlgRect ( rect ) ; m_DlgSynOfficer.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 200, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgSynOfficer.ShowWindow ( SW_SHOW ) ; m_DlgSynOfficer.EnableWindow ( false ) ;
	m_DlgFamilyMaps.Register ( 498, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFamilyMaps.GetDlgRect ( rect ) ; m_DlgFamilyMaps.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgFamilyMaps.ShowWindow ( SW_SHOW ) ; m_DlgFamilyMaps.EnableWindow ( false ) ;
	m_DlgFamilyMaps2.Register ( 502, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFamilyMaps2.GetDlgRect ( rect ) ; m_DlgFamilyMaps2.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgFamilyMaps2.ShowWindow ( SW_SHOW ) ; m_DlgFamilyMaps2.EnableWindow ( false ) ;
	m_DlgFamilyWarPrize.Register ( 503, CDlgMain::GetParent (), 2, 0 ) ; m_DlgFamilyWarPrize.GetDlgRect ( rect ) ; m_DlgFamilyWarPrize.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgFamilyWarPrize.ShowWindow ( SW_SHOW ) ; m_DlgFamilyWarPrize.EnableWindow ( false ) ;
	m_DlgOfferTaxis.Register ( 489, CDlgMain::GetParent (), 2, 0 ) ; m_DlgOfferTaxis.GetDlgRect ( rect ) ; m_DlgOfferTaxis.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 + 150, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgOfferTaxis.ShowWindow ( SW_SHOW ) ; m_DlgOfferTaxis.EnableWindow ( false ) ;
	{ CRect rc506 ; m_DlgContributeRank.Register ( 506, CDlgMain::GetParent (), 2, 0 ) ; m_DlgContributeRank.GetDlgRect ( rc506 ) ; m_DlgContributeRank.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - rc506.Width () + 150, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rc506.Width (), rc506.Height () ) ; m_DlgContributeRank.ShowWindow ( SW_SHOW ) ; m_DlgContributeRank.EnableWindow ( false ) ; }
	m_DlgStarBreed.Register ( 665, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgStarBreed.GetDlgRect ( rect ) ;
	m_DlgStarBreed.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ;
	m_DlgStarBreed.ShowWindow ( SW_SHOW ) ;
	m_DlgStarBreed.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgStarBreed.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgStarBreed> ( &m_DlgStarBreed, 0, &m_DlgStarBreed ) ) ;
	m_DlgEudemonOrb.Register ( 683, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEudemonOrb.GetDlgRect ( rect ) ;
	m_DlgEudemonOrb.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ;
	m_DlgEudemonOrb.ShowWindow ( SW_SHOW ) ;
	m_DlgEudemonOrb.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgEudemonOrb.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgEudemonOrb> ( &m_DlgEudemonOrb, 0, &m_DlgEudemonOrb ) ) ;
	m_DlgVipShop.Register ( 695, CDlgMain::GetParent (), 2, 0 ) ; m_DlgVipShop.GetDlgRect ( rect ) ; m_DlgVipShop.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ; m_DlgVipShop.ShowWindow ( SW_SHOW ) ; m_DlgVipShop.EnableWindow ( false ) ;
	m_DlgStarOffer.Register ( 667, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgStarOffer.GetDlgRect ( rect ) ;
	m_DlgStarOffer.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ;
	m_DlgStarOffer.ShowWindow ( SW_SHOW ) ;
	m_DlgStarOffer.EnableWindow ( false ) ;
	m_DlgCodeProAward.Register ( 509, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCodeProAward.GetDlgRect ( rect ) ; m_DlgCodeProAward.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ; m_DlgCodeProAward.ShowWindow ( SW_SHOW ) ; m_DlgCodeProAward.EnableWindow ( false ) ;
	m_DlgNewsChannel.Register ( 599, CDlgMain::GetParent (), 2, 0 ) ; m_DlgNewsChannel.GetDlgRect ( rect ) ; m_DlgNewsChannel.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, 100, rect.Width (), rect.Height () ) ; m_DlgNewsChannel.ShowWindow ( SW_SHOW ) ; m_DlgNewsChannel.EnableWindow ( false ) ;
	m_DlgNewsList.Register ( 598, CDlgMain::GetParent (), 2, 0 ) ; m_DlgNewsList.GetDlgRect ( rect ) ; m_DlgNewsList.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 15, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ; m_DlgNewsList.ShowWindow ( SW_SHOW ) ; m_DlgNewsList.EnableWindow ( false ) ;
	m_DlgBoothReckon.Register ( 597, CDlgMain::GetParent (), 2, 0 ) ; m_DlgBoothReckon.GetDlgRect ( rect ) ; m_DlgBoothReckon.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2 - 15, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2, rect.Width (), rect.Height () ) ; m_DlgBoothReckon.ShowWindow ( SW_SHOW ) ; m_DlgBoothReckon.EnableWindow ( false ) ;
	m_DlgCorpsDonate.Register ( 615, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsDonate.GetDlgRect ( rect ) ;
	m_DlgCorpsDonate.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsDonate.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsDonate.EnableWindow ( false ) ;
	m_DlgContribute.Register ( 604, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgContribute.GetDlgRect ( rect ) ;
	m_DlgContribute.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgContribute.ShowWindow ( SW_SHOW ) ;
	m_DlgContribute.EnableWindow ( false ) ;
	m_DlgTotemTips.Register ( 605, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTotemTips.GetDlgRect ( rect ) ; m_DlgTotemTips.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - 100, rect.Width (), rect.Height () ) ; m_DlgTotemTips.ShowWindow ( SW_SHOW ) ; m_DlgTotemTips.EnableWindow ( false ) ;
	m_DlgCorpsDiplomacy.Register ( 608, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsDiplomacy.GetDlgRect ( rect ) ;
	m_DlgCorpsDiplomacy.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsDiplomacy.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsDiplomacy.EnableWindow ( false ) ;
	m_DlgCorpsTotemDetail.Register ( 611, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsTotemDetail.GetDlgRect ( rect ) ;
	m_DlgCorpsTotemDetail.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 + 100,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsTotemDetail.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsTotemDetail.EnableWindow ( false ) ;
	m_DlgEudCheckIn.Register ( 493, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudCheckIn.GetDlgRect ( rect ) ; m_DlgEudCheckIn.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - 100, rect.Width (), rect.Height () ) ; m_DlgEudCheckIn.ShowWindow ( SW_SHOW ) ; m_DlgEudCheckIn.EnableWindow ( false ) ;
	m_DlgCorpsMemberList.Register ( 612, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsMemberList.GetDlgRect ( rect ) ;
	m_DlgCorpsMemberList.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 - 100,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsMemberList.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsMemberList.EnableWindow ( false ) ;
	m_DlgCorpsRankChart.Register ( 609, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsRankChart.GetDlgRect ( rect ) ;
	m_DlgCorpsRankChart.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2 + 100,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsRankChart.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsRankChart.EnableWindow ( false ) ;
	m_DlgRoseRank.Register ( 614, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgRoseRank.GetDlgRect ( rect ) ;
	m_DlgRoseRank.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgRoseRank.ShowWindow ( SW_SHOW ) ;
	m_DlgRoseRank.EnableWindow ( false ) ;
	m_DlgCorpsAffiche.Register ( 618, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsAffiche.GetDlgRect ( rect ) ;
	m_DlgCorpsAffiche.SetDlgPos ( CMyBitmap::GetScreenWidth () - 370, CMyBitmap::GetScreenHeight () - 385, rect.Width (), rect.Height () ) ;
	m_DlgCorpsAffiche.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsAffiche.EnableWindow ( false ) ;
	m_DlgReviveChoice.Register ( 620, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgReviveChoice.GetDlgRect ( rect ) ;
	m_DlgReviveChoice.SetDlgPos ( -70 - rect.Width () + CMyBitmap::GetScreenWidth (), 435 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgReviveChoice.ShowWindow ( SW_SHOW ) ;
	m_DlgReviveChoice.EnableWindow ( false ) ;
	m_DlgCastleBuild.Register ( 624, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCastleBuild.GetDlgRect ( rect ) ;
	m_DlgCastleBuild.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCastleBuild.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleBuild.EnableWindow ( false ) ;
	m_DlgCastleManage.Register ( 627, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCastleManage.GetDlgRect ( rect ) ;
	m_DlgCastleManage.SetDlgPos ( 10, 80, rect.Width (), rect.Height () ) ;
	m_DlgCastleManage.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleManage.EnableWindow ( false ) ;
	m_DlgLay.Register ( 242, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgLay.GetDlgRect ( rect ) ;
	m_DlgLay.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgLay.ShowWindow ( SW_SHOW ) ;
	m_DlgLay.EnableWindow ( false ) ;
	m_DlgCastleEnter.Register ( 631, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCastleEnter.GetDlgRect ( rect ) ; m_DlgCastleEnter.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCastleEnter.ShowWindow ( SW_SHOW ) ; m_DlgCastleEnter.EnableWindow ( false ) ;
	m_DlgCastleBuildingList.Register ( 635, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCastleBuildingList.GetDlgRect ( rect ) ;
	m_DlgCastleBuildingList.SetDlgPos ( CMyBitmap::GetScreenWidth () - 150 - rect.Width (), CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCastleBuildingList.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleBuildingList.EnableWindow ( false ) ;
	m_DlgCastleUpgrade.Register ( 634, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCastleUpgrade.GetDlgRect ( rect ) ;
	m_DlgCastleUpgrade.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCastleUpgrade.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleUpgrade.EnableWindow ( false ) ;
	m_DlgToDoSummary.Register ( 622, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgToDoSummary.GetDlgRect ( rect ) ;
	m_DlgToDoSummary.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgToDoSummary.ShowWindow ( SW_SHOW ) ;
	m_DlgToDoSummary.EnableWindow ( false ) ;
	m_DlgBattleHint.Register ( 636, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgBattleHint.GetDlgRect ( rect ) ;
	m_DlgBattleHint.SetDlgPos ( 200, 300, rect.Width (), rect.Height () ) ;
	m_DlgBattleHint.ShowWindow ( SW_SHOW ) ;
	m_DlgBattleHint.EnableWindow ( false ) ;
	m_DlgCorpsWar.Register ( 626, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCorpsWar.GetDlgRect ( rect ) ;
	m_DlgCorpsWar.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsWar.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsWar.EnableWindow ( false ) ;
	m_DlgTutor.Register ( 652, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTutor.GetDlgRect ( rect ) ; m_DlgTutor.SetDlgPos ( 20, 150, rect.Width (), rect.Height () ) ; m_DlgTutor.ShowWindow ( SW_SHOW ) ; m_DlgTutor.EnableWindow ( false ) ;
	m_DlgTutor2.Register ( 652, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTutor2.GetDlgRect ( rect ) ; m_DlgTutor2.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgTutor2.ShowWindow ( SW_SHOW ) ; m_DlgTutor2.EnableWindow ( false ) ;
	m_DlgEudemonRebirth.Register ( 651, CDlgMain::GetParent (), 2, 0 ) ; m_DlgEudemonRebirth.GetDlgRect ( rect ) ; m_DlgEudemonRebirth.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgEudemonRebirth.ShowWindow ( SW_SHOW ) ; m_DlgEudemonRebirth.EnableWindow ( false ) ;
	m_DlgTeleport.Register ( 645, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTeleport.GetDlgRect ( rect ) ; m_DlgTeleport.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgTeleport.ShowWindow ( SW_SHOW ) ; m_DlgTeleport.EnableWindow ( false ) ;
	m_DlgTeleportList.Register ( 646, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTeleportList.GetDlgRect ( rect ) ; m_DlgTeleportList.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 + 200, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgTeleportList.ShowWindow ( SW_SHOW ) ; m_DlgTeleportList.EnableWindow ( false ) ;
	m_DlgTeleportTimer.Register ( 647, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTeleportTimer.GetDlgRect ( rect ) ; m_DlgTeleportTimer.SetDlgPos ( 0, 300, rect.Width (), rect.Height () ) ; m_DlgTeleportTimer.ShowWindow ( SW_SHOW ) ; m_DlgTeleportTimer.EnableWindow ( false ) ;
	m_DlgCoachConfirm.Register ( 654, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCoachConfirm.GetDlgRect ( rect ) ; m_DlgCoachConfirm.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCoachConfirm.ShowWindow ( SW_SHOW ) ; m_DlgCoachConfirm.EnableWindow ( false ) ;
	m_DlgCoachTip.Register ( 655, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCoachTip.GetDlgRect ( rect ) ; m_DlgCoachTip.SetDlgPos ( -100 - rect.Width () + CMyBitmap::GetScreenWidth (), 435 - rect.Height (), rect.Width (), rect.Height () ) ; m_DlgCoachTip.ShowWindow ( SW_SHOW ) ; m_DlgCoachTip.EnableWindow ( false ) ;
	m_DlgEPClaim.Register ( 657, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEPClaim.GetDlgRect ( rect ) ;
	m_DlgEPClaim.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ;
	m_DlgEPClaim.ShowWindow ( SW_SHOW ) ;
	m_DlgEPClaim.EnableWindow ( false ) ;
	m_DlgCounsellorTutor.Register ( 658, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCounsellorTutor.GetDlgRect ( rect ) ;
	m_DlgCounsellorTutor.SetDlgPos ( 20, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ;
	m_DlgCounsellorTutor.ShowWindow ( SW_SHOW ) ;
	m_DlgCounsellorTutor.EnableWindow ( false ) ;
	m_DlgCounsellor.Register ( 656, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCounsellor.GetDlgRect ( rect ) ;
	m_DlgCounsellor.SetDlgPos ( 200, 150, rect.Width (), rect.Height () ) ;
	m_DlgCounsellor.ShowWindow ( SW_SHOW ) ;
	m_DlgCounsellor.EnableWindow ( false ) ;
	m_DlgCandidate.Register ( 659, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCandidate.GetDlgRect ( rect ) ;
	m_DlgCandidate.SetDlgPos ( 500, 150, rect.Width (), rect.Height () ) ;
	m_DlgCandidate.ShowWindow ( SW_SHOW ) ;
	m_DlgCandidate.EnableWindow ( false ) ;
	m_DlgCodeSubmit.Register ( 660, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCodeSubmit.GetDlgRect ( rect ) ; m_DlgCodeSubmit.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCodeSubmit.ShowWindow ( SW_SHOW ) ; m_DlgCodeSubmit.EnableWindow ( false ) ;
	m_DlgLostStore.Register ( 662, CDlgMain::GetParent (), 2, 0 ) ; m_DlgLostStore.GetDlgRect ( rect ) ; m_DlgLostStore.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgLostStore.ShowWindow ( SW_SHOW ) ; m_DlgLostStore.EnableWindow ( false ) ;
	m_DlgReturnClaim.Register ( 661, CDlgMain::GetParent (), 2, 0 ) ; m_DlgReturnClaim.GetDlgRect ( rect ) ; m_DlgReturnClaim.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgReturnClaim.ShowWindow ( SW_SHOW ) ; m_DlgReturnClaim.EnableWindow ( false ) ;
	m_DlgRetrieveNotice.Register ( 663, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgRetrieveNotice.GetDlgRect ( rect ) ;
	m_DlgRetrieveNotice.SetDlgPos ( 200, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgRetrieveNotice.ShowWindow ( SW_SHOW ) ;
	m_DlgRetrieveNotice.EnableWindow ( false ) ;
	m_DlgPotencyTips.Register ( 668, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgPotencyTips.GetDlgRect ( rect ) ;
	m_DlgPotencyTips.SetDlgPos ( 10, 100, rect.Width (), rect.Height () ) ;
	m_DlgPotencyTips.ShowWindow ( SW_SHOW ) ;
	m_DlgPotencyTips.EnableWindow ( false ) ;
	m_DlgHuanSheng.Register ( 671, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgHuanSheng.GetDlgRect ( rect ) ;
	m_DlgHuanSheng.SetDlgPos ( 20, 150, rect.Width (), rect.Height () ) ;
	m_DlgHuanSheng.ShowWindow ( SW_SHOW ) ;
	m_DlgHuanSheng.EnableWindow ( false ) ;
	m_DlgJanissary.Register ( 674, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgJanissary.GetDlgRect ( rect ) ;
	m_DlgJanissary.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgJanissary.ShowWindow ( SW_SHOW ) ;
	m_DlgJanissary.EnableWindow ( false ) ;
	m_DlgEggExchange.Register ( 675, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgEggExchange.GetDlgRect ( rect ) ;
	m_DlgEggExchange.SetDlgPos ( 500, 150, rect.Width (), rect.Height () ) ;
	m_DlgEggExchange.ShowWindow ( SW_SHOW ) ;
	m_DlgEggExchange.EnableWindow ( false ) ;
	m_DlgFamilyPrize.Register ( 684, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgFamilyPrize.GetDlgRect ( rect ) ;
	m_DlgFamilyPrize.SetDlgPos ( 400, 150, rect.Width (), rect.Height () ) ;
	m_DlgFamilyPrize.ShowWindow ( SW_SHOW ) ;
	m_DlgFamilyPrize.EnableWindow ( false ) ;
	m_DlgCardList.Register ( 682, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgCardList.GetDlgRect ( rect ) ;
	m_DlgCardList.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCardList.ShowWindow ( SW_SHOW ) ;
	m_DlgCardList.EnableWindow ( false ) ;
	m_DlgCorpsAdBid.Register ( 689, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCorpsAdBid.GetDlgRect ( rect ) ; m_DlgCorpsAdBid.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCorpsAdBid.ShowWindow ( SW_SHOW ) ; m_DlgCorpsAdBid.EnableWindow ( false ) ;
	m_DlgCorpsAdAmend.Register ( 690, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCorpsAdAmend.GetDlgRect ( rect ) ; m_DlgCorpsAdAmend.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCorpsAdAmend.ShowWindow ( SW_SHOW ) ; m_DlgCorpsAdAmend.EnableWindow ( false ) ;
	m_DlgCorpsAdIncome.Register ( 691, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCorpsAdIncome.GetDlgRect ( rect ) ; m_DlgCorpsAdIncome.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCorpsAdIncome.ShowWindow ( SW_SHOW ) ; m_DlgCorpsAdIncome.EnableWindow ( false ) ;
	m_DlgCorpsAd.Register ( 688, CDlgMain::GetParent (), 2, 0 ) ; m_DlgCorpsAd.GetDlgRect ( rect ) ; m_DlgCorpsAd.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, rect.Width (), rect.Height () ) ; m_DlgCorpsAd.ShowWindow ( SW_SHOW ) ; m_DlgCorpsAd.EnableWindow ( false ) ;
	m_DlgVipLottery.Register ( 700, CDlgMain::GetParent (), 2, 0 ) ; m_DlgVipLottery.GetDlgRect ( rect ) ; m_DlgVipLottery.SetDlgPos ( 10, 150, rect.Width (), rect.Height () ) ; m_DlgVipLottery.ShowWindow ( SW_SHOW ) ; m_DlgVipLottery.EnableWindow ( false ) ;
	m_DlgCardShow.Register ( 681, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgCardShow ) ;
	m_DlgCardShow.GetDlgRect ( rect ) ;
	m_DlgCardShow.SetDlgPos ( 100, 100, rect.Width (), rect.Height () ) ;
	m_DlgCardShow.ShowWindow ( SW_SHOW ) ;
	m_DlgCardShow.EnableWindow ( false ) ;
	m_DlgItemLockList.Register ( 679, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgItemLockList ) ;
	m_DlgItemLockList.GetDlgRect ( rect ) ;
	m_DlgItemLockList.SetDlgPos ( 100, 100, rect.Width (), rect.Height () ) ;
	m_DlgItemLockList.ShowWindow ( SW_SHOW ) ;
	m_DlgItemLockList.EnableWindow ( false ) ;
	m_DlgTraderApply.Register ( 677, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgTraderApply ) ;
	m_DlgTraderApply.GetDlgRect ( rect ) ;
	m_DlgTraderApply.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgTraderApply.ShowWindow ( SW_SHOW ) ;
	m_DlgTraderApply.EnableWindow ( false ) ;
	m_DlgItemLockTip.Register ( 676, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgItemLockTip ) ;
	m_DlgItemLockTip.GetDlgRect ( rect ) ;
	m_DlgItemLockTip.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgItemLockTip.ShowWindow ( SW_SHOW ) ;
	m_DlgItemLockTip.EnableWindow ( false ) ;
	m_DlgCorpsNotice.Register ( 639, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgCorpsNotice ) ;
	m_DlgCorpsNotice.GetDlgRect ( rect ) ;
	m_DlgCorpsNotice.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgCorpsNotice.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsNotice.EnableWindow ( false ) ;
	m_DlgOfficerDatum.Register ( 523, CDlgMain::GetParent (), 2, 0 ) ; AddBottom ( &m_DlgOfficerDatum ) ; m_DlgOfficerDatum.GetDlgRect ( rect ) ; m_DlgOfficerDatum.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 + 200, 100, rect.Width (), rect.Height () ) ; m_DlgOfficerDatum.ShowWindow ( SW_SHOW ) ; m_DlgOfficerDatum.EnableWindow ( false ) ;
	m_DlgCorpsTotem.Register ( 610, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgCorpsTotem ) ;
	m_DlgCorpsTotem.GetDlgRect ( rect ) ;
	m_DlgCorpsTotem.SetDlgPos ( 0, 100, CMyBitmap::GetScreenWidth (), 550 ) ;
	m_DlgCorpsTotem.ShowWindow ( SW_SHOW ) ;
	m_DlgCorpsTotem.EnableWindow ( false ) ;
	m_DlgCastleScene.Register ( 613, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgCastleScene ) ;
	m_DlgCastleScene.GetDlgRect ( rect ) ;
	m_DlgCastleScene.SetDlgPos ( 0, 100, CMyBitmap::GetScreenWidth (), 610 ) ;
	m_DlgCastleScene.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleScene.EnableWindow ( false ) ;

	m_DlgNorMsg.Register ( 326, CDlgMain::GetParent (), 0, 0 ) ;
	AddBottom ( &m_DlgNorMsg ) ;
	m_DlgNorMsg.SetDlgPos ( 0, g_objGameMsg.GetNorAeroTop () - 25, 36, 667 - g_objGameMsg.GetNorAeroTop () ) ;
	m_DlgNorMsg.LayoutButtons ( 1 ) ;
	m_DlgNorMsg.ShowWindow ( SW_SHOW ) ;

	m_DlgSynPrompt.Register ( 515, CDlgMain::GetParent (), 2, 0 ) ; AddBottom ( &m_DlgSynPrompt ) ; m_DlgSynPrompt.GetDlgRect ( rect ) ; m_DlgSynPrompt.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 + 200, 100, rect.Width (), rect.Height () ) ; m_DlgSynPrompt.ShowWindow ( SW_SHOW ) ; m_DlgSynPrompt.EnableWindow ( false ) ;
	m_DlgToDoList.Register ( 623, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgToDoList ) ;
	m_DlgToDoList.GetDlgRect ( rect ) ;
	m_DlgToDoList.SetDlgPos ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgToDoList.ShowWindow ( SW_SHOW ) ;
	m_DlgToDoList.EnableWindow ( false ) ;

	m_DlgMonsterHeads.Register ( 363, CDlgMain::GetParent (), 0, 0 ) ;
	AddBottom ( &m_DlgMonsterHeads ) ;
	m_DlgMonsterHeads.GetDlgRect ( rect ) ;
	m_DlgMonsterHeads.SetDlgPos ( 215, 0, rect.Width (), rect.Height () ) ;
	m_DlgMonsterHeads.ShowWindow ( SW_SHOW ) ;
	m_DlgMonsterHeads.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgMonsterHeads.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgMonsterHeads> ( &m_DlgMonsterHeads, 0, &m_DlgMonsterHeads ) ) ;

	m_DlgMipmap.Register ( 278, CDlgMain::GetParent (), 0, 0 ) ;
	AddBottom ( &m_DlgMipmap ) ;
	m_DlgMipmap.GetDlgRect ( rect ) ;
	m_DlgMipmap.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), 0, rect.Width (), rect.Height () ) ;
	m_DlgMipmap.ShowWindow ( SW_SHOW ) ;
	m_DlgMipmap.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgMipmap.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgMipmap> ( &m_DlgMipmap, 0, &m_DlgMipmap ) ) ;
	m_DlgCastleTaskBar.Register ( 607, CDlgMain::GetParent (), 2, 0 ) ;
	AddBottom ( &m_DlgCastleTaskBar ) ;
	m_DlgCastleTaskBar.GetDlgRect ( rect ) ;
	m_DlgCastleTaskBar.SetDlgPos ( 215, 0, rect.Width (), rect.Height () ) ;
	m_DlgCastleTaskBar.ShowWindow ( SW_SHOW ) ;
	m_DlgCastleTaskBar.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgCastleTaskBar.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgCastleTaskBar> ( &m_DlgCastleTaskBar, 0, &m_DlgCastleTaskBar ) ) ;

	m_DlgHead.Register ( 277, CDlgMain::GetParent (), 0, 0 ) ;
	AddBottom ( &m_DlgHead ) ;
	m_DlgHead.GetDlgRect ( rect ) ;
	m_DlgHead.SetDlgPos ( 0, 0, rect.Width (), rect.Height () ) ;
	m_DlgHead.ShowWindow ( SW_SHOW ) ;
	m_DlgHead.EnableWindow ( false ) ;
	CMyDialog::AddProxy ( m_DlgHead.GetSerial (), new ( std::nothrow ) CDlgProxy<CDlgHead> ( &m_DlgHead, 0, &m_DlgHead ) ) ;
	m_DlgGroup.Register ( 141, CDlgMain::GetParent (), 0, 0 ) ;
	AddBottom ( &m_DlgGroup ) ;
	m_DlgGroup.GetDlgRect ( rect ) ;
	m_DlgGroup.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - 160 - rect.Height (), rect.Width (), rect.Height () ) ;
	m_DlgGroup.ShowWindow ( SW_SHOW ) ;
	m_DlgGroup.EnableWindow ( false ) ;
	m_DlgGetMagicStone.Register ( 640, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgGetMagicStone.GetDlgRect ( rect ) ;
	m_DlgGetMagicStone.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgGetMagicStone.ShowWindow ( SW_SHOW ) ;
	m_DlgGetMagicStone.EnableWindow ( false ) ;
	m_DlgTaskNotice.Register ( 641, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTaskNotice.GetDlgRect ( rect ) ;
	m_DlgTaskNotice.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgTaskNotice.ShowWindow ( SW_SHOW ) ;
	m_DlgTaskNotice.EnableWindow ( false ) ;
	m_DlgPortalRequire.Register ( 664, CDlgMain::GetParent (), 2, 0 ) ; m_DlgPortalRequire.GetDlgRect ( rect ) ; m_DlgPortalRequire.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (), rect.Width (), rect.Height () ) ; m_DlgPortalRequire.ShowWindow ( SW_SHOW ) ; m_DlgPortalRequire.EnableWindow ( false ) ;
	m_DlgTeamPrompt.Register ( 648, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTeamPrompt.GetDlgRect ( rect ) ; m_DlgTeamPrompt.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (), rect.Width (), rect.Height () ) ; m_DlgTeamPrompt.ShowWindow ( SW_SHOW ) ; m_DlgTeamPrompt.EnableWindow ( false ) ;
	m_DlgTeamList.Register ( 650, CDlgMain::GetParent (), 2, 0 ) ; m_DlgTeamList.GetDlgRect ( rect ) ; m_DlgTeamList.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (), rect.Width (), rect.Height () ) ; m_DlgTeamList.ShowWindow ( SW_SHOW ) ; m_DlgTeamList.EnableWindow ( false ) ;
	m_DlgTeamSearch.Register ( 649, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgTeamSearch.GetDlgRect ( rect ) ;
	m_DlgTeamSearch.SetDlgPos ( CMyBitmap::GetScreenWidth () - rect.Width (), CMyBitmap::GetScreenHeight () - rcMain.Height (),
		rect.Width (), rect.Height () ) ;
	m_DlgTeamSearch.ShowWindow ( SW_SHOW ) ;
	m_DlgTeamSearch.EnableWindow ( false ) ;
	m_DlgIPlandin.Register ( 670, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgIPlandin.GetDlgRect ( rect ) ;
	m_DlgIPlandin.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgIPlandin.ShowWindow ( SW_SHOW ) ;
	m_DlgIPlandin.EnableWindow ( false ) ;
	m_DlgAdEdit.Register ( 672, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAdEdit.GetDlgRect ( rect ) ;
	m_DlgAdEdit.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgAdEdit.ShowWindow ( SW_SHOW ) ;
	m_DlgAdEdit.EnableWindow ( false ) ;
	m_DlgAdItem.Register ( 673, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgAdItem.GetDlgRect ( rect ) ;
	m_DlgAdItem.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgAdItem.ShowWindow ( SW_SHOW ) ;
	m_DlgAdItem.EnableWindow ( false ) ;
	m_DlgExePeople.Register ( 685, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgExePeople.GetDlgRect ( rect ) ;
	m_DlgExePeople.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgExePeople.ShowWindow ( SW_SHOW ) ;
	m_DlgExePeople.EnableWindow ( false ) ;
	m_DlgExeSkillBook.Register ( 686, CDlgMain::GetParent (), 2, 0 ) ;
	m_DlgExeSkillBook.GetDlgRect ( rect ) ;
	m_DlgExeSkillBook.SetDlgPos ( ( CMyBitmap::GetScreenWidth () - rect.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rect.Height () ) / 2,
		rect.Width (), rect.Height () ) ;
	m_DlgExeSkillBook.ShowWindow ( SW_SHOW ) ;
	m_DlgExeSkillBook.EnableWindow ( false ) ;

	CDlgMain::GetDlgRect ( rect ) ;
	CRect rcExp ;
	m_ExpPrg.GetWindowRect ( rcExp ) ;
	m_rcExpTip = CRect ( rcExp.left - rect.left, rcExp.top - rect.top, rcExp.right - rect.left, rcExp.bottom - rect.top + 10 ) ;

	m_QueryBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10741 ) ) ;
	m_GoodBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10742 ) ) ;
	m_MonsterBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10744 ) ) ;
	m_MagicBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10745 ) ) ;
	m_FactionBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10746 ) ) ;
	m_SetupBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10747 ) ) ;
	m_FriendBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10748 ) ) ;
	m_ChatBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10749 ) ) ;
	m_GroupBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 10750 ) ) ;
	m_TaskBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 61002 ) ) ;
	m_BookBtn.SetTipShow ( ( char* )GameDataSetQuery ()->GetStr ( 142015 ) ) ;

	m_dwData108 = 0 ;
	m_btData104 = 0 ;
	m_bCreate = true ;
	m_infoXpQUse.nPos = 0 ;
	m_infoXpQUse.dwType = 0 ;
	m_infoXpQUse.dwData = 0 ;
	m_infoXpQUse.nCell = 0 ;
	m_infoXpQUse.nPageCell = 0 ;
	m_dwData36DF64 = 0 ;
	m_strBg = "MainBar" ;
	return TRUE;
}
#pragma pop_macro("new")

static void AddBottom ( CWnd* pWnd )
{
	if ( pWnd != NULL )
		CMyDialog::s_setBottom.push_back ( pWnd ) ;
}

void CDlgMain::ShowGameMsg ()
{
	g_objGameMsg.SetExtraInfo ( NULL ) ;
	if ( ( ::GetKeyState ( VK_MENU ) >> 7 ) || m_DlgTeleport.IsPicking () )
	{
		if ( m_DlgTalk.GetIsGameMsgEx () )
			g_objGameMsg.ShowEx ( true, false ) ;
		else
			g_objGameMsg.Show ( true, false ) ;
	}
	else
	{
		if ( m_DlgTalk.GetIsGameMsgEx () )
			g_objGameMsg.ShowEx ( false, false ) ;
		else
			g_objGameMsg.Show ( false, false ) ;
	}
	IPkGame* pPkGame = g_objHero.QueryPkGame () ;
	if ( pPkGame->IsActive () )
		pPkGame->Show ( 700, 130 ) ;
}

BOOL CDlgMain::Show()
{
	CMyDialog::Show () ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												  m_strBg.c_str (),
												  EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return FALSE ;
	if ( !m_bUpHide )
	{
		ShowAni->Show ( 0, 0, 640 ) ;
		ShowAni->Show ( 1, 128, 640 ) ;
		ShowAni->Show ( 2, 256, 640 ) ;
		ShowAni->Show ( 3, 384, 640 ) ;
		ShowAni->Show ( 4, 512, 640 ) ;
		ShowAni->Show ( 5, 640, 640 ) ;
		ShowAni->Show ( 6, 768, 640 ) ;
		ShowAni->Show ( 7, 896, 640 ) ;
		CDlgMain::ShowQuickBar () ;
		if ( !g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
		{
			int nWidth = m_nXpWidth * ( int )g_objHero.GetXP () / 100 ;
			if ( m_nXpShow < nWidth )
				m_nXpShow++ ;
			else if ( m_nXpShow > nWidth )
				m_nXpShow-- ;
			m_XpPrg.Show ( m_Pnt.x, m_Pnt.y, m_nXpShow, g_objHero.GetXP (), 255, false ) ;
		}
		g_objHero.ShowXp () ;
		m_GroupBtn.Show ( m_Pnt.x, m_Pnt.y) ;
		m_FriendBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChatBtn.Show ( m_Pnt.x, m_Pnt.y) ;
		if ( m_DlgTaskLog.m_btNewTask )
		{
			if ( TimeGet () >= m_DlgTaskLog.m_dwFlashTime )
			{
				m_DlgTaskLog.m_dwFlashTime = TimeGet () + 600 ;
				m_TaskBtn.SetCurFrame ( m_DlgTaskLog.SwitchFlash () ) ;
			}
		}
		m_TaskBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	}

	m_SetupBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	m_QueryBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	m_FactionBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	m_GoodBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	CDlgMain::ShowGoodEffect () ;
	m_BookBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
	DWORD dwNow = TimeGet () ;
	if ( bDlg481Show || m_DlgMonster.m_bShow )
	{
		if ( dwNow > m_dwData108 + 30000 )
		{
			m_dwData108 = TimeGet () ;
			m_btData104 = 1 ;
		}
		else if ( dwNow > m_dwData108 + 2000 && m_dwData108 != 0 )
			m_btData104 = 0 ;
	}
	else
		m_btData104 = 0 ;
	static DWORD s_dwPetFlashTime = ::GetTickCount () ;
	static BYTE s_btPetFlash = 0 ;
	if ( m_btPetFlash || ( g_objHero.GetData1428 () && !bDlg481Show ) || m_btData104 )
	{
		if ( ::GetTickCount () - s_dwPetFlashTime > 200 )
		{
			s_dwPetFlashTime = ::GetTickCount () ;
			s_btPetFlash = ( s_btPetFlash == 0 ) ;
		}
		m_MonsterBtn.SetCurFrame ( s_btPetFlash ) ;
		m_MonsterBtn.AddEffect ( "interface040", false ) ;
	}
	if ( m_dwData36DF64 == 0 && g_objHero.GetLev () >= 20 )
	{
		if ( ::GetTickCount () - s_dwPetFlashTime > 200 )
		{
			s_dwPetFlashTime = ::GetTickCount () ;
			s_btPetFlash = ( s_btPetFlash == 0 ) ;
		}
		IAni* pPetAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "MainPet_Flash", EXIGENCE_IMMEDIATE ) ;
		if ( pPetAni != NULL )
		{
			CRect rcPet ;
			::GetWindowRect ( m_MonsterBtn.m_hWnd, rcPet ) ;
			CDlgMain::ScreenToClient ( rcPet ) ;
			pPetAni->Show ( s_btPetFlash, rcPet.left + m_Pnt.x, rcPet.top + m_Pnt.y, 0, 0 ) ;
		}
	}
	else
		m_MonsterBtn.Show ( m_Pnt.x, m_Pnt.y) ;
	m_MagicBtn.Show ( m_Pnt.x, m_Pnt.y);
	if ( m_btLeftPage == 0 )
		m_LeftBox0.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnData36E754.IsWindowEnabled () )
		m_BtnData36E754.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnData36E20C.IsWindowEnabled () )
		m_BtnData36E20C.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_BtnData36DF68.IsWindowEnabled () )
		m_BtnData36DF68.Show ( m_Pnt.x, m_Pnt.y ) ;
	CDlgMain::ShowEffect37A454 () ;
	if ( m_BtnData36E4B0.IsWindowEnabled () )
		m_BtnData36E4B0.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_dwData37A44C == 0 || ( DWORD )g_objHero.GetLevTotal () != m_dwData37A44C )
	{
		if ( m_dwData37A44C != 0 )
		{
			CDlgMain::SetPowerChange ( m_dwData37A44C < ( DWORD )g_objHero.GetLevTotal (), abs ( ( int )( g_objHero.GetLevTotal () - m_dwData37A44C ) ) ) ;
		}
		m_dwData37A44C = g_objHero.GetLevTotal () ;
	}
	if ( m_dwData37A448 != 0 )
	{
		DWORD dwTipTime = ( DWORD )atoi ( GameDataSetQuery()->GetStr ( 127906 ) ) ;
		if ( dwTipTime == 0 )
			dwTipTime = 1500 ;
		if ( TimeGet () - m_dwData37A448 < dwTipTime )
		{
			CRect rcTip ;
			::GetWindowRect ( m_BtnData36E4B0.m_hWnd, rcTip ) ;
			CDlgMain::ScreenToClient ( rcTip ) ;
			CDlgMain::ShowPowerChange () ;
		}
		else
		{
			m_dwData37A448 = 0 ;
			m_dwData37A450 = 0 ;
		}
	}
	else
	{
		char szImage[256] = "" ;
		strcpy ( szImage, MyGameDataImpQuery ()->GetBattleEffect ( g_objHero.GetLevTotal () ) ) ;
		m_BtnData36E4B0.ChangeImage ( szImage ) ;
		CDlgMain::ShowBattlePower ( g_objHero.GetLevTotal () ) ;
	}

	int nShift = 0 ;
	__int64 i64Rest = g_objHero.GetNextLevelExp ( 0, ( int )g_objHero.GetLev () ) >> 31 ;
	while ( i64Rest != 0 )
	{
		i64Rest = i64Rest >> 10 ;
		nShift += 10 ;
	}
	__int64 i64Max = g_objHero.GetNextLevelExp ( 0, ( int )g_objHero.GetLev () ) >> nShift ;
	__int64 i64ExpShow = g_objHero.GetExp () >> nShift ;
	if ( g_objHero.GetExpCapped () != 0 && g_objHero.GetExpCapped () != g_objHero.GetExp () )
	{
		m_ExpGreenPrg.ResetValue ( 0, ( int )i64Max ) ;
		m_ExpGreenPrg.Show ( m_Pnt.x, m_Pnt.y, ( int )i64ExpShow, ( int )i64ExpShow, 0xAA, false ) ;
	}
	m_ExpPrg.ResetValue ( 0, ( int )i64Max ) ;
	if ( g_objHero.GetExpCapped () != 0 && g_objHero.GetExpCapped () < g_objHero.GetExp () )
	{
		int nPercent = g_objHero.m_nExpPercent ;
		__int64 i64Cap = g_objHero.GetExpCapped () + nPercent ;
		if ( i64Cap < g_objHero.GetExp () )
			g_objHero.m_i64ExpCap = i64Cap ;
		else
			g_objHero.m_i64ExpCap = g_objHero.GetExp () ;
	}
	else
	{
		m_ExpPrg.DelEffect ( "" ) ;
		if ( g_objHero.GetExp () > 0 )
			g_objHero.m_i64ExpCap = 0 ;
		else
			g_objHero.m_i64ExpCap = g_objHero.GetExp () ;
	}
	if ( g_objHero.GetExpCapped () != 0 )
	{
		m_ExpPrg.AddEffect ( "XPJ01", true ) ;
		int nCapShow = ( int )( g_objHero.GetExpCapped () >> nShift ) ;
		m_ExpPrg.Show ( m_Pnt.x, m_Pnt.y, nCapShow, nCapShow, 255, true ) ;
	}
	else
		m_ExpPrg.Show ( m_Pnt.x, m_Pnt.y, ( int )i64ExpShow, ( int )i64ExpShow, 255, false ) ;

	if ( m_bLevRead )
	{
		if ( TimeGet () - 15000 > m_dwLevReadTime )
		{
			IRoleData* pRoleData = RoleDataQuery () ;
			IRoleData* pRoleData2 = RoleDataQuery () ;
			pRoleData2->PlaySound ( pRoleData->GetSoundEvent ( 10027 ), 0, 0, 0, 0, 100 ) ;
			m_dwLevReadTime = TimeGet () ;
		}
	}
	if ( g_objGameMsg.GetLeaveWordAmount ( 0 ) == 0 )
		m_bLevRead = false ;
	return TRUE ;
}

void CDlgMain::ShowGainIcon()
{
	char szAmount2[8], szAmount1[8], szAmount0[8] ;
	memcpy ( szAmount2, "1090020", 8 ) ;
	memcpy ( szAmount1, "1090010", 8 ) ;
	memcpy ( szAmount0, "1090000", 8 ) ;
	if ( !g_objHero.m_bData11C0 )
		return ;
	DWORD dwPassed ;
	if ( g_objHero.m_idGainItemType != 0 || g_objHero.m_dwGainAmount != 0 )
	{
		IAni* pAni ;
		if ( g_objHero.m_idGainItemType != 0 )
			pAni = RoleDataQuery ()->GetItemMinIcon ( g_objHero.m_idGainItemType, 0 ) ;
		else if ( g_objHero.m_dwGainAmount < 100 )
			pAni = GameDataSetQuery()->GetDataAni ( "ani/MapItemIcon.Ani", szAmount0, EXIGENCE_NORMAL ) ;
		else if ( g_objHero.m_dwGainAmount < 1000 )
			pAni = GameDataSetQuery()->GetDataAni ( "ani/MapItemIcon.Ani", szAmount1, EXIGENCE_NORMAL ) ;
		else
			pAni = GameDataSetQuery()->GetDataAni ( "ani/MapItemIcon.Ani", szAmount2, EXIGENCE_NORMAL ) ;
		DWORD dwBegin = g_objHero.m_dwGainItemTime ;
		dwPassed = TimeGet () - dwBegin ;
		if ( pAni != NULL )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp != NULL )
			{
				CRect rcBtn ;
				::GetWindowRect ( m_GoodBtn.m_hWnd, rcBtn ) ;
				CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->ScreenToClient ( rcBtn ) ;
				if ( dwPassed <= 250 )
				{
					pBmp->ShowEx ( rcBtn.left, rcBtn.top - 50, NULL, 32, 32,
							( int )( ( 1.0 - ( double )( __int64 )( 250 - dwPassed ) * 0.002f ) * 255.0f ), 0, 0 ) ;
					pBmp->SetColor ( 0xFF, 0xFF, 0xFF, 0xFF ) ;
				}
				else if ( dwPassed <= 350 )
					pBmp->ShowEx ( rcBtn.left, rcBtn.top - 50, NULL, 32, 32, 0, 0, 0 ) ;
				else if ( dwPassed <= 750 )
				{
					DWORD dwStep = ( dwPassed - 350 ) / 30 ;
					pBmp->ShowEx ( rcBtn.left, ( dwStep * dwStep >> 2 ) + rcBtn.top - 50, NULL, 32, 32,
							( int )( ( 1.0 - ( double )( __int64 )( dwStep * 30 ) * 0.001f ) * 255.0f ), 0, 0 ) ;
					pBmp->SetColor ( 0xFF, 0xFF, 0xFF, 0xFF ) ;
				}
				else
					m_GoodBtn.SetCheck ( true ) ;
			}
		}
		if ( dwPassed > 1750 )
		{
			if ( !m_DlgMpcGoods.IsWindowEnabled () )
				m_GoodBtn.SetCheck ( false ) ;
			g_objHero.m_dwGainAmount = 0 ;
			g_objHero.m_idGainItemType = 0 ;
			g_objHero.m_dwGainItemTime = TimeGet () ;
		}
	}
	if ( !g_objHero.m_bData11C0 )
		return ;
	if ( g_objHero.m_idGainEudemonType == 0 )
		return ;
	IAni* pAni = RoleDataQuery ()->GetItemMinIcon ( g_objHero.m_idGainEudemonType, 0 ) ;
	DWORD dwBegin = g_objHero.m_dwGainEudemonTime ;
	dwPassed = TimeGet () - dwBegin ;
	if ( pAni != NULL )
	{
		CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
		if ( pBmp != NULL )
		{
			CRect rcBtn ;
			::GetWindowRect ( m_MonsterBtn.m_hWnd, rcBtn ) ;
			CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->ScreenToClient ( rcBtn ) ;
			if ( dwPassed <= 250 )
			{
				pBmp->ShowEx ( rcBtn.left, rcBtn.top - 50, NULL, 32, 32,
						( int )( ( 1.0 - ( double )( __int64 )( 250 - dwPassed ) * 0.002f ) * 255.0f ), 0, 0 ) ;
				pBmp->SetColor ( 0xFF, 0xFF, 0xFF, 0xFF ) ;
			}
			else if ( dwPassed <= 350 )
				pBmp->ShowEx ( rcBtn.left, rcBtn.top - 50, NULL, 32, 32, 0, 0, 0 ) ;
			else if ( dwPassed <= 750 )
			{
				DWORD dwStep = ( dwPassed - 350 ) / 30 ;
				pBmp->ShowEx ( rcBtn.left, ( dwStep * dwStep >> 2 ) + rcBtn.top - 50, NULL, 32, 32,
						( int )( ( 1.0 - ( double )( __int64 )( dwStep * 30 ) * 0.001f ) * 255.0f ), 0, 0 ) ;
				pBmp->SetColor ( 0xFF, 0xFF, 0xFF, 0xFF ) ;
			}
			else
				m_MonsterBtn.SetCheck ( true ) ;
		}
	}
	if ( dwPassed > 1750 )
	{
		if ( !m_DlgMonster.IsWindowEnabled () )
			m_MonsterBtn.SetCheck ( false ) ;
		g_objHero.m_idGainEudemonType = 0 ;
		g_objHero.m_dwGainEudemonTime = TimeGet () ;
	}
}

void CDlgMain::ShowQuickBar()
{
	if ( m_btRightPage != 0 )
		return ;
	CMyGrid* pGrid = &m_RightBox0 ;
	if ( pGrid == NULL )
		return ;
	if ( g_objHero.GetXP () >= g_objHero.GetMaxXP () && g_objHero.TestStatus ( USERSTATUS_XPFULL ) )
		pGrid->AddIconEffect ( 1, g_nQUseXpCell, "interface052" ) ;
	for ( DWORD i = 0; i < m_deqQUse.size (); i++ )
	{
		QUseInfo* pInfo = m_deqQUse[i] ;
		if ( pInfo == NULL )
			continue ;
		int nLow = m_btRightPage * g_nQUseAmount + 1 ;
		int nHigh = ( m_btRightPage + 1 ) * g_nQUseAmount + 1 ;
		if ( pInfo->nPos >= nLow && pInfo->nPos < nHigh )
		{
			int nCell = pInfo->nPos - m_btRightPage * g_nQUseAmount - 1 ;
			DWORD dwKind = pInfo->dwType ;
			if ( dwKind == 2 )
			{
				CMagic* pMagic = g_objHero.GetMagic ( pGrid->GetIconTypeID ( nCell ) ) ;
				if ( pMagic == NULL )
					continue ;
				if ( pMagic->m_infoMagicType.dwMpCost > g_objHero.GetCurMana ()
					|| pMagic->m_infoMagicType.dwPotential > ( DWORD )g_objHero.GetPotential () )
					pGrid->SetEnable ( false, nCell ) ;
				else
					pGrid->SetEnable ( true, nCell ) ;
			}
			else if ( dwKind == 1 )
			{
				CombieSkillInfo* pCombie = g_objHero.GetCombieSkillByIndex ( pGrid->GetIconTypeID ( nCell ) ) ;
				if ( pCombie == NULL )
					continue ;
				if ( pCombie->dwMpCost > g_objHero.GetCurMana ()
					|| ( int )pCombie->dwPotential > g_objHero.GetPotential () )
					pGrid->SetEnable ( false, nCell ) ;
				else
					pGrid->SetEnable ( true, nCell ) ;
			}
			else if ( dwKind == 5 )
			{
				OBJID idItem = pInfo->dwData ;
				CPet* pPetInfo = g_objHero.GetPetByItemID ( pInfo->dwData ) ;
				CItem* pItem = g_objHero.GetItem ( pInfo->dwData, true ) ;
				CItem* pCurItem = g_objHero.GetListItem ( m_DlgMonster.GetCurMonster (), 0 ) ;
				if ( pItem == NULL )
				{
					CDlgMain::GetParent ()->PostMessage ( WM_MY_MESSAGE, MAI_QUSE_LOST, pInfo->nPos ) ;
					continue ;
				}
				if ( pCurItem == NULL )
					continue ;
				pGrid->SetEnable ( true, nCell ) ;
				if ( !( pPetInfo != NULL && !pItem->IsMonsterDie () && pItem->GetWarGhostExp () > 0 )
					&& !g_objHero.HasPetItem ( idItem ) )
				{
					pGrid->SetEnable ( false, nCell ) ;
					pGrid->SetIconColor ( nCell, 0xAC000000 ) ;
					continue ;
				}
				if ( pPetInfo == NULL && g_objHero.HasPetItem ( idItem ) && g_objHero.GetPetByItem ( idItem ) == NULL )
					continue ;
				TalentInfo* pTalent = RoleDataQuery ()->GetTalentInfo ( pInfo->nCell ) ;
				if ( pTalent == NULL )
					continue ;
				CPet* pPet = g_objHero.GetPetByItem ( idItem ) ;
				if ( pPet == NULL )
					continue ;
				if ( pPet->GetCoolDownTime ( ( USHORT )pInfo->nCell ) == 0 )
					continue ;
				if ( pPet->GetCoolDownTime ( ( USHORT )pInfo->nCell ) + ( WORD )pTalent->nData2[8] > TimeGet () )
				{
					DWORD dwPassed = TimeGet () - pPet->GetCoolDownTime ( ( USHORT )pInfo->nCell ) ;
					double dRate = 1.0 ;
					if ( ( WORD )pTalent->nData2[8] > 0 )
					{
						int nCool = ( WORD )pTalent->nData2[8] ;
						dRate = ( double )( int )( nCool - dwPassed ) / nCool ;
					}
					pGrid->SetEnable ( false, nCell ) ;
					pGrid->SetIconColor ( nCell, ( DWORD )( ( int )( dRate * 172.0 ) << 24 ) ) ;
				}
			}
		}
		else if ( pInfo->nPos >= nLow )
			break ;
	}
	pGrid->Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgMain::OpenMonsterTalent(MonsterTalentRec* pRec)
{
	if ( pRec == NULL )
		return ;
	OBJID idItem = pRec->idMonster ;
	if ( idItem != 0 && m_DlgMonsterTalent.GetMonster () != idItem )
	{
		m_DlgMonsterTalent.EnableWindow ( true ) ;
		m_DlgMonsterTalent.SetMonster ( idItem ) ;
		CRect rcHeads, rcTalent ;
		m_DlgMonsterHeads.GetDlgRect ( rcHeads ) ;
		m_DlgMonsterTalent.GetDlgRect ( rcTalent ) ;
		int nTop = g_objHero.QueryInstruct ()->GetData08 () ;
		m_DlgMonsterTalent.MoveWindow ( pRec->nHead * 148 + 77, rcHeads.Height () + nTop, rcTalent.Width (), rcTalent.Height (), false ) ;
	}
	else
	{
		if ( !m_DlgMonsterTalent.m_bShow || idItem == 0 )
		{
			if ( idItem != 0 )
				m_DlgMonsterTalent.SetMonster ( idItem ) ;
			CRect rcHeads, rcTalent ;
			m_DlgMonsterHeads.GetDlgRect ( rcHeads ) ;
			m_DlgMonsterTalent.GetDlgRect ( rcTalent ) ;
			int nTop = g_objHero.QueryInstruct ()->GetData08 () ;
			m_DlgMonsterTalent.MoveWindow ( pRec->nHead * 148 + 77, rcHeads.Height () + nTop, rcTalent.Width (), rcTalent.Height (), false ) ;
		}
		if ( pRec->idMonster != 0 )
			m_DlgMonsterTalent.EnableWindow ( m_DlgMonsterTalent.m_bShow == 0 ) ;
		else if ( pRec->nHead == 0 )
			m_DlgMonsterTalent.EnableWindow ( false ) ;
	}
	delete pRec ;
}

void CDlgMain::OpenMsgDlg()
{
	if ( !m_DlgMsg.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
		m_uCurRDlgID = MAI_DLG_MSG ;
		m_DlgMsg.EnableWindow ( true ) ;
	}
	else
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
}

void CDlgMain::OnMainQuery()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if (!m_DlgQuery.m_bShow)
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::CloseCurDlg(1, 0);
		const int EXCEPTION_NPC_BUY = 10;
		CDlgMain::CloseCurDlg(EXCEPTION_NPC_BUY, 0);
		m_uCurRDlgID = MAI_DLG_QUERY;
		m_DlgQuery.PopupCurChk();
		m_DlgQuery.m_btCurChildDlgID = 1;
		m_DlgQuery.m_ChkRole.SetCheckValue(1);
		m_DlgQuery.EnableWindow();
		m_QueryBtn.SetCheck ( true ) ;
		for ( int i = 0; i < g_objHero.GetCallPetAmount (); i++ )
		{
			CPet* pPet = g_objHero.GetPetByIndex ( i ) ;
			if ( pPet != NULL )
				g_objHero.SendPetAction263C ( pPet->GetItemID () ) ;
		}
	}
	else
	{
		if(m_DlgQuery.m_btCurChildDlgID == 1)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = -1;
		}
		else
		{
			m_DlgQuery.PopupCurChk();
			m_DlgQuery.HideCurDlg(m_DlgQuery.m_btCurChildDlgID);
			m_DlgQuery.m_btCurChildDlgID = 1;
			m_DlgQuery.m_ChkRole.SetCheckValue(1);
			m_DlgQuery.ShowCurDlg(1);
			m_QueryBtn.SetCheck ( true ) ;
		}
	}
}

void CDlgMain::OnMainFriend()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if( !m_DlgEnemyFriend.m_bShow)
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::CloseCurDlg(2, 0);
		m_uCurRDlgID = MAI_DLG_FRIEND;
		m_DlgEnemyFriend.EnableWindow();
		m_DlgEnemyFriend.SetFriendList();
		m_FriendBtn.SetCheck ( true ) ;
		return;
	}
	else
	{
		m_uCurRDlgID = -1;
		m_DlgEnemyFriend.EnableWindow(false);
		m_DlgFriendShare.EnableWindow ( false ) ;
		return;
	}
}

void CDlgMain::OnMainGood()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( !m_DlgMpcGoods.m_bShow )
	{
		if (m_DlgGroupInfo.m_MenuGroup.m_bShow)
		{
			m_DlgGroupInfo.m_MenuGroup.EnableWindow(false);
		}
		if(m_DlgEmotion.m_bShow)
		{
			m_DlgEmotion.EnableWindow (false);
			m_DlgAct.EnableWindow ( false ) ;
		}
		g_objHero.ShowPwdProtectTip ( 2 ) ;
		m_DlgMpcGoods.EnableWindow() ;
		BOOL bDlg464Show = m_DlgEudBook.m_bShow ;
		if ( bDlg464Show )
			m_DlgMpcGoods.ArrangeTop () ;
		m_GoodBtn.SetCheck ( true ) ;
		FeatureHubQuery ()->QuerySeizedInfo ( 1, 1 ) ;
		FeatureHubQuery ()->QuerySeized ( 4, 3, 1 ) ;
		CDlgMain::FlashGoodBtn ( FALSE ) ;
		return ;
	}
	else
	{
		m_DlgMpcGoods.EnableWindow(false);
		CDlgMain::FlashGoodBtn ( FALSE ) ;
		return ;
	}
}

void CDlgMain::OnMainSetup()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( !m_DlgSetup.m_bShow )
	{
		CDlgMain::CloseCurDlg(0, 0) ;
		CDlgMain::CloseCurDlg(1, 0);
		CDlgMain::CloseCurDlg(2, 0);
		CDlgMain::CloseCurDlg(3, 0);
		CDlgMain::CloseNpcDlg();
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		m_uCurMDlgID = MAI_DLG_SETUP ;
		m_DlgSetup.EnableWindow() ;
		m_SetupBtn.SetCheck ( true ) ;
		return ;
	}
	else
	{
		m_uCurMDlgID = -1 ;
		m_DlgSetup.Exit ();
		return ;
	}
}

void CDlgMain::OnMainChat()
{
	if ( m_DlgTrade.m_bShow )
		return ;
	if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142258 ) ) ;
		return ;
	}
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10712 ) ) ;
		return;
	}
	CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_MAIN_TRADE ) ;
	m_ChatBtn.SetCheck ( !m_ChatBtn.GetCheck () ) ;
	m_DlgNpcBuy.EnableWindow ( false ) ;
	m_DlgNpcBuy.CloseShop () ;
	m_DlgStoneShop.EnableWindow ( false ) ;
	m_DlgTeleport.EnableWindow ( false ) ;
	m_DlgEudBook.EnableWindow ( false ) ; 	m_DlgMonsterBook.EnableWindow ( false ) ;
	if ( m_DlgRoseRank.m_bShow )
		m_DlgRoseRank.EnableWindow ( false ) ;
	if ( m_DlgEidolonRank.m_bShow )
		m_DlgEidolonRank.EnableWindow ( false ) ;
	int nChatSlot15 = ChaterInfoMgrQuery ()->IsHide () ;
	m_dwData100 = ( nChatSlot15 == 0 ) ;
	if ( m_dwData100 )
	{
		ChaterInfoMgrQuery ()->ToggleShow () ;
	}
	if ( g_objGameMap.IsMapTypeFlag400000 () )
	{
		if ( gpDlgShell->IsCastleButtonsEnabled () )
			gpDlgShell->ToggleCastleButtons () ;
	}
	CMyDialog::HideAll () ;
}

void CDlgMain::OpenDlg504()
{
	if ( m_DlgCoatTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow ( true ) ;
	m_uCurLDlgID = MAI_DLG_504 ;
	m_DlgCoatTrade.EnableWindow ( true ) ;
	m_DlgCoatTrade.BuildList () ;
}

void CDlgMain::ApplyTrade(OBJID idPlayer)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer ( idPlayer, false ) ;
	if ( pPlayer == NULL || m_DlgTrade.m_bShow )
		return ;
	if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142258 ) ) ;
		return ;
	}
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( g_objHero.IsDead () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10712 ) ) ;
		return ;
	}
	if ( pPlayer->IsPlayer () )
	{
		if ( pPlayer->IsDead () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10713 ) ) ;
			return ;
		}
		if ( pPlayer->TestStatus ( USERSTATUS_SORB_REFLECT ) )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 142249 ) ) ;
			return ;
		}
		g_objHero.ApplyTrade ( pPlayer ) ;
	}
	m_ChatBtn.SetCheck ( !m_ChatBtn.GetCheck () ) ;
	m_DlgNpcBuy.EnableWindow ( false ) ;
	m_DlgNpcBuy.CloseShop () ;
	m_DlgStoneShop.EnableWindow ( false ) ; m_DlgEudBook.EnableWindow ( false ) ;
	m_DlgMonsterBook.EnableWindow ( false ) ;
}

void CDlgMain::OnMainGroup()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( !m_DlgGroup.m_bShow )
	{
		m_DlgGroup.EnableWindow() ;
		m_GroupBtn.SetCheck ( true ) ;
		return ;
	}
	else
	{
		m_DlgGroup.EnableWindow( false ) ;
		return ;
	}
}

void CDlgMain::CloseCurDlg( int nPos, int nExcept )
{
	if ( !m_bCreate )
		return ;
	if ( m_DlgEudBook.m_bShow ) m_DlgEudBook.EnableWindow ( false ) ;

	if ( nPos == 0 )
	{
		BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
		if ( bDlg481Show )
		{
			m_DlgHatchBatch.EnableWindow ( false ) ;
			m_DlgMonster.SetContrast ( false ) ;
		}
		switch ( m_uCurLDlgID )
		{
		case MAI_DLG_NPCBUY:
			m_DlgNpcBuy.EnableWindow( false ) ;
			m_DlgNpcBuy.CloseShop() ;
			break ;
		case MAI_DLG_NPCEQUIP:
			m_DlgNpcEquip.EnableWindow(false);
			break;
		case MAI_DLG_NPCHAIR:
			m_DlgNpcHair.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_NPCFACE:
			m_DlgNpcFace.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_NPCBOOTH:
			m_DlgNpcBooth.EnableWindow(false);
			break;
		case MAI_DLG_MPCBOOTH:
			m_DlgMpcBooth.EnableWindow(false);
			break;
		case MAI_DLG_TRADE:
			g_objHero.QuitTrade () ;
			break ;
		case MAI_DLG_TBOARDINFO:
			m_DlgAnnounceInfo.EnableWindow(false);
			break;
		case MAI_DLG_MONSTERHATCH:
			m_DlgMonsterHatch.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MONSTERDEPOT:
			m_DlgMonsterStorage.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_TASKLOG:
			m_DlgTaskLog.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MONSTERIMPROVE:
			m_DlgMonsterImprove.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MONSTEREVOLVE:
			m_DlgMonsterEvolve.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MORPH:
			m_DlgMonsterMorph.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MORPHRESULT:
			m_DlgMonsterMorphResult.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_EXPBALL:
			m_DlgExpBall.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_EXPCRYSTAL:
			m_DlgMonsterExpCrystal.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_SELLTOKEN:
			m_DlgSellToken.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_LUCK:
			m_DlgMonsterLuck.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_GETAWARD:
			m_DlgGetAward.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_PIGEONQUEUE2:
			m_DlgPigeonQueue2.EnableWindow ( false ) ;
			m_DlgPigeonQueue3.EnableWindow ( false ) ;
			break ;
		case 0xA3:
			if ( nExcept == 0xA3 )
				break ;
			m_DlgCodeProAward.EnableWindow ( false ) ;
			break ;
		case 0xC6:
			m_DlgToDoList.EnableWindow ( false ) ;
			break ;
		case 0xC8:
			m_DlgCorpsWar.EnableWindow ( false ) ;
			break ;
		case 0xD9: m_DlgStarBreed.EnableWindow ( false ) ; break ;
		case MAI_DLG_481: m_DlgHatchBatch.EnableWindow ( false ) ; m_DlgMonster.SetContrast ( false ) ; break ;
		case MAI_DLG_468: m_DlgEudPurchase.EnableWindow ( false ) ; break ;	case MAI_DLG_473: m_DlgEudPurchasePost.EnableWindow ( false ) ; break ;
		case MAI_DLG_483: m_DlgTrusteeship.EnableWindow ( false ) ; break ;	case MAI_DLG_480: m_DlgStoneShop.EnableWindow ( false ) ; break ;
		case 0x90: m_DlgTrusteeMorph.EnableWindow ( false ) ; break ;
		case 0x91: m_DlgEudemonRank.EnableWindow ( false ) ; break ;
		case 0xA0: m_DlgContributeRank.EnableWindow ( false ) ; break ;
		case MAI_DLG_504:
			m_DlgCoatTrade.EnableWindow ( false ) ;
			break ;
		case 0x95:
			m_DlgOfferTaxis.EnableWindow ( false ) ;
			break ;
		case 0xCB:
			m_DlgTutor.EnableWindow ( false ) ;
			break ;
		case 0xCD:
			m_DlgCoachTip.EnableWindow ( false ) ;
			break ;
		case 0xD0:
			m_DlgCandidate.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_485:
			m_DlgPetAnima.EnableWindow ( false ) ;
			break ;
		case 0xCF:
			m_DlgCounsellorTutor.EnableWindow ( false ) ;
			break ;
		case 0xE3:
			m_DlgCardList.EnableWindow ( false ) ;
			break ;
		case 0xDE:
			m_DlgEudemonOrb.EnableWindow ( false ) ;
			break ;
		case 0x28B:
			m_DlgPotencyTips.EnableWindow ( false ) ;
			break ;
		case 0xE4:
			m_DlgVipShop.EnableWindow ( false ) ;
			break ;
		case 0xEC:
			m_DlgVipLottery.EnableWindow ( false ) ;
			break ;
		case 0xD6:
			m_DlgHuanSheng.EnableWindow ( false ) ;
			break ;
		default:
			break ;
		}
		m_uCurLDlgID = -1 ;
	}
	else if ( nPos == 1 )
	{
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_TALK_LOGCLOSE);
		switch ( m_uCurMDlgID )
		{
		case MAI_DLG_TASKINFO:
			m_DlgTaskInfo.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_IDENTIFY:
			m_DlgIdentify.EnableWindow(false);
			break;
		case MAI_DLG_SPECIALREPAIR:
			m_DlgSpecialRepair.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MORPH:
			m_DlgMonsterMorph.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_MARKETREPAIR:
			m_DlgMarketRepair.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_SCORE:
			m_DlgMonsterScore.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_SCOREQUALITY:
			m_DlgMonsterScoreQuality.EnableWindow ( false ) ;
			m_DlgMonsterScoreQuality.HidePages () ;
			break ;
		case MAI_DLG_AUCTION:
			m_DlgBidAuction.EnableWindow(false);
			break;
		case MAI_DLG_ADDAUCITEM:
			m_DlgAddAucItem.EnableWindow(false);
			break;
		case MAI_DLG_AUCPACKAGE:
			m_DlgAucPackage.EnableWindow(false);
			break;
		case MAI_DLG_NEWLIFE:
			m_DlgMonsterNewLife.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_NEWTALENT:
			m_DlgMonsterNewTalent.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_EIDOLONRANK:
			m_DlgEidolonRank.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_AFFINITY:
			m_DlgAffinity.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_TASKUPITEM:
			m_DlgTaskUpItem.EnableWindow(false);
			break;
		case MAI_DLG_INSHELP:
			m_DlgInsHelp.EnableWindow(false);
			break;
		case MAI_DLG_EMBED:
			m_DlgEmbed.EnableWindow(false);
			break;
		case MAI_DLG_GEMINLAY:
			m_DlgGemInlay.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_IMPROVE:
			m_DlgImprove.EnableWindow(false);
			break;
		case MAI_DLG_SETUP:
			m_DlgSetup.EnableWindow( false ) ;
			break ;
		case MAI_DLG_MSGSEND:
			m_DlgMsgSend.EnableWindow( false ) ;
			break ;
		case MAI_DLG_MSGRECEIVE:
			m_DlgMsgReceive.EnableWindow( false ) ;
			break ;
		case MAI_DLG_TEAMINVITE:
			m_DlgTeamInvite.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_EIDOLONREQUEST:
			m_DlgEidolonRequest.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_462:
			m_DlgEidolonRequest2.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_POTENCY:
			m_DlgQueryRolePotency.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_INVEST:
			m_DlgInvest.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_INVESTMONEY:
			m_DlgInvestMoney.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_BOOTHINFO:
			m_DlgBoothInfo.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_BOOTHMONEY:
			m_DlgBoothMoney.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_BOOTHPURCHASE:
			m_DlgBoothPurchase.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_BOOK:
			m_DlgMonsterBook.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_PIGEONQUEUE:
			m_DlgPigeonQueue.EnableWindow ( false ) ;
			break ;
		case 0xBE:
			m_DlgCastleBuild.EnableWindow ( false ) ;
			break ;
		case 0xC3:
			m_DlgCastleUpgrade.EnableWindow ( false ) ;
			break ;
		case 0xC6:
			m_DlgToDoList.EnableWindow ( false ) ;
			break ;
		case 0xC7:
			m_DlgToDoSummary.EnableWindow ( false ) ;
			break ;
		case 0xC8:
			m_DlgCorpsWar.EnableWindow ( false ) ;
			break ;
		case 0xA7:
			m_DlgNobilityDonate.EnableWindow ( false ) ;
			break ;
		case 0xA8:
			m_DlgNobilityList.EnableWindow ( false ) ;
			break ;
		case 0xC2:
			m_DlgCastleBuildingList.EnableWindow ( false ) ;
			break ;
		case 0xC0:
			m_DlgCastleManage.EnableWindow ( false ) ;
			break ;
		case 0xC1: m_DlgCastleEnter.EnableWindow ( false ) ; break ;
		case 0x95: m_DlgOfferTaxis.EnableWindow ( false ) ; break ;
		case 0xB6: m_DlgEudCheckIn.EnableWindow ( false ) ; break ;
		case MAI_DLG_486: m_DlgTotemRegister.EnableWindow ( false ) ; break ;
		case MAI_DLG_465: m_DlgPotencyOther.EnableWindow ( false ) ; break ;
		case MAI_DLG_470: m_DlgPotencyRank.EnableWindow ( false ) ; break ;
		case MAI_DLG_464: m_DlgEudBook.EnableWindow ( false ) ; break ;
		case 0x8D: m_DlgEudWanted.EnableWindow ( false ) ; break ;
		case MAI_DLG_475: m_DlgEudPurchaseAsk.EnableWindow ( false ) ; break ;
		case 0xB3: m_DlgTotemTips.EnableWindow ( false ) ; break ;
		case MAI_DLG_476: m_DlgVip.EnableWindow ( false ) ; break ;	case MAI_DLG_480: m_DlgStoneShop.EnableWindow ( false ) ; break ;
		case MAI_DLG_600: m_DlgVipInfo.EnableWindow ( false ) ; break ;
		case 0x91: m_DlgEudemonRank.EnableWindow ( false ) ; break ;
		case MAI_DLG_469: m_DlgEudPurchaseList.EnableWindow ( false ) ; break ;	case MAI_DLG_501: m_DlgFamilyWar.EnableWindow ( false ) ; break ;
		case MAI_DLG_466: m_DlgFamilyNotice.EnableWindow ( false ) ; break ;
		case MAI_DLG_467: m_DlgEudSell.EnableWindow ( false ) ; break ;
		case MAI_DLG_472: m_DlgEudPurchaseEdit.EnableWindow ( false ) ; break ;	case MAI_DLG_474: m_DlgEudPurchaseType.EnableWindow ( false ) ; break ;
		case 0x97: m_DlgFamilyMaps.EnableWindow ( false ) ; break ;
		case 0x98: m_DlgFamilyMaps2.EnableWindow ( false ) ; break ;
		case 0x99: m_DlgFamilyWarPrize.EnableWindow ( false ) ; break ;
		case 0xA9:
			m_DlgShopChoose.EnableWindow ( false ) ;
			break ;
		case 0xA4:
			m_DlgSynColonel.EnableWindow ( false ) ;
			break ;
		case 0x9D:
			m_DlgNewsChannel.EnableWindow ( false ) ;
			break ;
		case 0x9E:
			m_DlgNewsList.EnableWindow ( false ) ;
			break ;
		case 0x9F:
			m_DlgBoothReckon.EnableWindow ( false ) ;
			break ;
		case 0xA6:
			m_DlgSynOfficer.EnableWindow ( false ) ;
			break ;
		case 0xCA:
			m_DlgTutor2.EnableWindow ( false ) ;
			break ;
		case 0xC9:
			m_DlgEudemonRebirth.EnableWindow ( false ) ;
			break ;
		case 0xE2:
			m_DlgFamilyPrize.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_485:
			m_DlgPetAnima.EnableWindow ( false ) ;
			break ;
		case 0xCE:
			m_DlgEPClaim.EnableWindow ( false ) ;
			break ;
		case 0x60:
			m_DlgPetHuanSheng.EnableWindow ( false ) ;
			break ;
		case 0xB8:
			m_DlgCorpsMemberList.EnableWindow ( false ) ;
			break ;
		case 0xB0:
			m_DlgCorpsDonate.EnableWindow ( false ) ;
			break ;
		case 0xB4:
			m_DlgCorpsDiplomacy.EnableWindow ( false ) ;
			break ;
		case 0xB7:
			m_DlgCorpsTotemDetail.EnableWindow ( false ) ;
			break ;
		case 0xB9:
			m_DlgCorpsRankChart.EnableWindow ( false ) ;
			break ;
		case 0xB1:
			m_DlgContribute.EnableWindow ( false ) ;
			break ;
		case 0xBA:
			m_DlgRoseRank.EnableWindow ( false ) ;
			break ;
		case 0xD2:
			m_DlgCodeSubmit.EnableWindow ( false ) ;
			break ;
		case 0xD3:
			m_DlgLostStore.EnableWindow ( false ) ;
			break ;
		case 0x96:
			m_DlgSynAppoint.EnableWindow ( false ) ;
			break ;
		case 0xD7:
			m_DlgJanissary.EnableWindow ( false ) ;
			break ;
		case 0xD1:
			m_DlgCounsellor.EnableWindow ( false ) ;
			break ;
		case 0xDA:
			m_DlgAdEdit.EnableWindow ( false ) ;
			break ;
		case 0xE5:
			m_DlgCorpsAdBid.EnableWindow ( false ) ;
			break ;
		case 0xE6:
			m_DlgCorpsAdAmend.EnableWindow ( false ) ;
			break ;
		case 0xE7:
			m_DlgCorpsAdIncome.EnableWindow ( false ) ;
			break ;
		case 0xE8:
			m_DlgCorpsAd.EnableWindow ( false ) ;
			break ;
		default:
			break ;
		}
		m_uCurMDlgID = -1 ;
	}
	else if ( nPos == 2 || nPos == 10)
	{
		switch ( m_uCurRDlgID )
		{
		case MAI_DLG_TBOARDUP:
			m_DlgAnnounceUp.EnableWindow(false);
			break;
		case MAI_DLG_TBOARDLIST:
			m_DlgAnnounceList.EnableWindow(false);
			break;
		case MAI_DLG_TASKVIEW:
			m_DlgPlayerTaskView.EnableWindow(false);
			break;
		case MAI_DLG_TASKGET:
			m_DlgPlayerTaskUp.EnableWindow(false);
			break;
		case MAI_DLG_TASKLIST:
			m_DlgPlayerTaskList.EnableWindow(false);
			break;
		case MAI_DLG_DEPOT:
			m_DlgDepot.EnableWindow( false ) ;
			break ;
		case MAI_DLG_MONSTER:
			m_DlgMonster.EnableWindow( false ) ;
			m_DlgMonsterDrop.EnableWindow ( false ) ;
			m_DlgMonsterDropStar.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_FRIEND:
			m_DlgEnemyFriend.EnableWindow( false ) ;
			break ;
		case MAI_DLG_QUERY:
			m_DlgQuery.EnableWindow( false ) ;
			break ;
		case MAI_DLG_CONTACT:
			m_DlgKnightage.EnableWindow(false);
			break;
		case MAI_DLG_MSG:
			m_DlgMsg.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_GROUPINFO:
			m_DlgGroupInfo.EnableWindow ( false ) ;
			break ;
		case 0xC6:
			m_DlgToDoList.EnableWindow ( false ) ;
			break ;
		case 0xC8:
			m_DlgCorpsWar.EnableWindow ( false ) ;
			break ;
		case 0xBC:
			m_DlgReviveChoice.EnableWindow ( false ) ;
			break ;
		case 0xBB:
			m_DlgCorpsAffiche.EnableWindow ( false ) ;
			break ;
		case 0x25D:
			m_DlgNobilityTop.EnableWindow ( false ) ;
			break ;
		case 0x95:
			m_DlgOfferTaxis.EnableWindow ( false ) ;
			break ;
		case 0xA5:
			m_DlgSynName.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_646:
			m_DlgTeleportList.EnableWindow ( false ) ;
			break ;
		case MAI_DLG_644:
			m_DlgFriendShare.EnableWindow ( false ) ;
			break ;
		case 0xD0:
			m_DlgCandidate.EnableWindow ( false ) ;
			break ;
		case 0xD8:
			m_DlgEggExchange.EnableWindow ( false ) ;
			break ;
		default:
			break ;
		}
		if ( m_DlgEidolonRank.m_bShow )
			m_DlgEidolonRank.EnableWindow ( false ) ;
		m_uCurRDlgID = -1 ;
	}
	else if ( nPos == 3 )
	{
		if ( m_DlgGroup.IsWindowEnabled() )
		{
			m_DlgGroup.EnableWindow( false ) ;
		}
		if ( m_DlgMpcGoods.m_bShow )
			m_DlgMpcGoods.EnableWindow ( false ) ;
		if ( m_DlgHawk.m_bShow )
			m_DlgHawk.EnableWindow ( false ) ;
	}
	if (m_DlgBigmap.m_bShow)
		m_DlgBigmap.EnableWindow(false);
}

void CDlgMain::OnMainFaction()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( !m_DlgKnightage.m_bShow )
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		if (m_DlgSetup.m_bShow)
			m_DlgSetup.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
		m_uCurRDlgID = MAI_DLG_CONTACT ;
		m_DlgKnightage.EnableWindow() ;
		m_FactionBtn.SetCheck ( true ) ;
		g_objHero.Send2051Action28 () ;
		g_objHero.Send2051Action10 () ;
		g_objHero.SendName114 () ;
		g_objHero.SendName115 () ;
		return ;
	}
	else
	{
		m_uCurRDlgID = -1 ;
		m_DlgKnightage.EnableWindow(false) ;
		return ;
	}
}

LRESULT CDlgMain::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == MAI_WM_BUTTON_MOUSEIN )
		m_BookBtn.IsMouseFocus () ;
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgMain::ClearQuickBar()
{
	int nAmount = m_deqQUse.size () ;
	for ( int i = 0; i < nAmount; i++ )
		delete m_deqQUse[i] ;
	m_deqQUse.clear () ;
	m_RightBox0.RemoveIcon ( 0, 0, true ) ;
}

void CDlgMain::OpenNpcShop(int nNpcType, OBJID idNpc)
{
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	if ( m_DlgTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	if ( nNpcType == 1 )
	{
		if ( idNpc == 1207 )
		{
			CDlgMain::CloseCurDlg ( 1, 0 ) ;
			m_uCurLDlgID = MAI_DLG_480 ;
			m_uCurMDlgID = MAI_DLG_480 ;
			m_DlgEggExchange.EnableWindow ( false ) ;
			m_DlgStoneShop.EnableWindow ( true ) ;
			m_DlgStoneShop.OpenShop ( idNpc ) ;
		}
		else
		{
			m_uCurLDlgID = MAI_DLG_NPCBUY ;
			m_DlgNpcBuy.EnableWindow ( true ) ;
			m_DlgNpcBuy.OpenShop ( idNpc ) ;
		}
		if ( !m_DlgMpcGoods.m_bShow )
			m_DlgMpcGoods.EnableWindow ( true ) ;
	}
}

void CDlgMain::OpenMonsterMorph(int nMode, int nParam)
{
	if ( m_DlgMonsterMorph.m_bShow )
		return ;
	if ( !m_DlgMonster.m_bShow )
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::OnMainMonster () ;
		m_MonsterBtn.m_objEffect.Clear () ;
		m_MonsterBtn.SetCheck ( true ) ;
		m_DlgMonster.SetListType ( 0 ) ;
	}
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow ( true ) ;
	m_uCurLDlgID = MAI_DLG_MORPH ;
	m_DlgMonsterMorph.EnableWindow ( true ) ;
	m_DlgMonsterMorph.SetMode ( nMode, nParam ) ;
	if ( m_DlgEudemonOrb.m_bShow )
	{
		m_DlgEudemonOrb.EnableWindow ( false ) ;
	}
	if ( m_DlgCounsellor.IsWindowEnabled () )
		CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x27F, -1 ) ;
}

void CDlgMain::OpenDlg601(int nData)
{
	if ( !m_DlgMonster.m_bShow )
		CDlgMain::OnMainMonster () ;
	if ( !m_DlgPetHuanSheng.m_bShow )
		CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_601 ;
	m_DlgPetHuanSheng.Open ( nData ) ;
}

void CDlgMain::OpenRolePotency(int nOpen, DWORD dwData)
{
	if ( nOpen )
	{
		m_DlgQueryRolePotency.OpenPotency ( dwData ) ;
		m_uCurMDlgID = MAI_DLG_POTENCY ;
	}
	else
		m_DlgQueryRolePotency.EnableWindow ( false ) ;
}

void CDlgMain::OpenDlg465(BOOL bOpen, DWORD dwData)
{
	m_DlgQueryRolePotency.EnableWindow ( false ) ;
	m_DlgPotencyOther.EnableWindow ( bOpen ) ;
	if ( bOpen )
	{
		m_DlgPotencyOther.SetPotency ( dwData ) ;
		m_uCurMDlgID = MAI_DLG_465 ;
	}
}

void CDlgMain::OpenEidolonRequest()
{
	if ( m_DlgEidolonRequest.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_uCurMDlgID = MAI_DLG_EIDOLONREQUEST ;
	m_DlgEidolonRequest.EnableWindow ( true ) ;
	m_DlgEidolonRequest.ResetInfo ( 0, "" ) ;
}

void CDlgMain::OpenDlg462(int nIndex)
{
	if ( m_DlgEidolonRequest2.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgEidolonRequest2.EnableWindow ( true ) ;
	if ( m_DlgEudPurchasePost.GetItemID () ) m_DlgEidolonRequest2.SetImageType ( m_DlgEudPurchasePost.GetItemID () ) ;
	m_DlgEidolonRequest2.SetType ( m_DlgEudPurchasePost.GetTypeIndex () ) ;
	m_uCurMDlgID = MAI_DLG_462 ;
	m_DlgEidolonRequest2.ResetInfo ( nIndex, m_DlgEudPurchasePost.GetValueText ( nIndex ) ) ;
	m_DlgEidolonRequest2.m_EdtValue.SetWindowText ( m_DlgEudPurchasePost.GetValueText ( nIndex ) ) ;
}

void CDlgMain::OpenDlg467()
{
	BOOL bDlg467Show = m_DlgEudSell.m_bShow ;
	if ( bDlg467Show )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_467 ;
	m_DlgEudSell.EnableWindow ( true ) ;
	if ( !m_DlgMonster.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
		m_uCurRDlgID = MAI_DLG_MONSTER ;
		m_DlgMonster.EnableWindow ( true ) ;
	}
	m_DlgEudSell.Reset () ;
}

void CDlgMain::OpenDlg476()
{
	if ( !g_objHero.GetData6298 ()->GetData () )
		return ;
	if ( m_DlgVip.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_476 ;
	m_DlgVip.EnableWindow ( true ) ;
}

void CDlgMain::OpenDlg600(DWORD dwData)
{
	if ( m_DlgVipInfo.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_600 ;
	m_DlgVipInfo.EnableWindow ( true ) ;
	m_DlgVipInfo.SetVipLevel ( dwData ) ;
}

void CDlgMain::OpenDlg475(DWORD dwData)
{
	if ( dwData == 0 )
		return ;
	BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
	if ( !m_DlgMonsterHatch.m_bShow && !bDlg481Show )
		CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_475 ;
	m_DlgEudPurchaseAsk.EnableWindow ( true ) ; m_DlgEudPurchaseAsk.SetEudemon ( dwData ) ; m_DlgEudPurchaseAsk.ArrangeTop () ;
}

void CDlgMain::OpenDlg486(DWORD dwData)
{
	if ( m_DlgTotemRegister.m_bShow )
	{
		if ( dwData != 0 )
		{
			m_DlgTotemRegister.PutForward ( dwData ) ;
		}
		return ;
	}
	if ( !( m_uCurRDlgID == MAI_DLG_MONSTER && m_DlgMonster.m_bShow ) )
		CDlgMain::OnMainMonster () ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_486 ;
	m_DlgTotemRegister.Open () ;
	if ( dwData != 0 )
	{
		m_DlgTotemRegister.PutForward ( dwData ) ;
	}
}

void CDlgMain::OpenDlg474()
{
	BOOL bDlg474Show = m_DlgEudPurchaseType.m_bShow ;
	if ( bDlg474Show )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_474 ;
	m_DlgEudPurchaseType.EnableWindow ( true ) ; m_DlgEudPurchaseType.SetPage ( 0 ) ; m_DlgEudPurchaseType.Refresh () ;
}

void CDlgMain::SetDlg481Amount(int nAmount)
{
	if ( g_objHero.GetPackageType () != 0x78 )
		return ;
	g_objHero.m_objPackage.SetMaxItemAmount ( nAmount ) ;
	BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
	if ( bDlg481Show )
	{
		m_DlgHatchBatch.Reset () ; m_DlgHatchBatch.SetRoomLimit ( nAmount ) ; m_DlgHatchBatch.Refresh () ;
	}
}

void CDlgMain::OpenDlg481(int nAmount)
{
	g_objHero.OpenPackage ( g_objHero.GetData1C60 (), 0x78, nAmount, 0 ) ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurLDlgID = MAI_DLG_481 ;
	m_DlgHatchBatch.EnableWindow ( true ) ; m_DlgHatchBatch.Reset () ; m_DlgHatchBatch.SetRoomLimit ( nAmount ) ;
	if ( !m_DlgMonster.m_bShow )
	{
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
		CDlgMain::OnMainMonster () ;
	}
	g_objHero.QueryData5E10 ( true ) ;
}

void CDlgMain::OpenDlg469(DWORD dwData)
{
	BOOL bDlg469Show = m_DlgEudPurchaseList.m_bShow ;
	if ( !bDlg469Show )
	{
		CDlgMain::CloseCurDlg ( 2, 0 ) ;
		CDlgMain::CloseCurDlg ( 1, 0 ) ;
		m_uCurMDlgID = MAI_DLG_469 ;
		m_DlgEudPurchaseList.EnableWindow ( true ) ;
	}
	m_DlgEudPurchaseList.ShowList ( dwData ) ;
}

void CDlgMain::OpenDlg472(DWORD dwData)
{
	BOOL bDlg472Show = m_DlgEudPurchaseEdit.m_bShow ;
	if ( bDlg472Show )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_472 ;
	m_DlgEudPurchaseEdit.EnableWindow ( true ) ; m_DlgEudPurchaseEdit.SetPurchase ( dwData ) ;
	int nPage469 = m_DlgEudPurchaseList.GetListType () ; m_DlgEudPurchaseEdit.SetListPage ( nPage469 ) ;
}

void CDlgMain::OpenDlg468()
{
	BOOL bDlg468Show = m_DlgEudPurchase.m_bShow ;
	if ( bDlg468Show )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_uCurLDlgID = MAI_DLG_468 ;
	m_DlgEudPurchase.EnableWindow ( true ) ; m_DlgEudPurchase.ChangeState ( 0 ) ;
}

void CDlgMain::OpenDlg473(DWORD dwData)
{
	BOOL bDlg473Show = m_DlgEudPurchasePost.m_bShow ;
	if ( bDlg473Show )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_uCurLDlgID = MAI_DLG_473 ;
	m_DlgEudPurchasePost.EnableWindow ( true ) ; m_DlgEudPurchasePost.SetItem ( dwData ) ;
}

void CDlgMain::OpenPigeonQueue()
{
	if ( m_DlgPigeonQueue.m_bShow )
	{
		m_DlgPigeonQueue.HideRows () ;
		return ;
	}
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	g_objHero.SendAction25E2 ( 1 ) ;
	g_objHero.ShowHornPage ( 1, false ) ;
	m_uCurMDlgID = MAI_DLG_PIGEONQUEUE ;
	m_DlgPigeonQueue.EnableWindow ( true ) ;
	m_DlgPigeonQueue.SetMode ( 0 ) ;
}

void CDlgMain::OpenAffinity()
{
	if ( m_DlgAffinity.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_AFFINITY ;
	m_DlgAffinity.EnableWindow ( true ) ;
	m_DlgAffinity.ResetBtn () ;
}

void CDlgMain::OpenGodBless(BYTE btType)
{
	CRect rcRef, rcParent, rcBless ;
	if ( btType == 1 )
		m_DlgEnemyFriend.GetDlgRect ( rcRef ) ;
	else if ( btType == 2 )
	{
		m_DlgQuery.GetDlgRect ( rcRef ) ;
		::OffsetRect ( rcRef, 0, 120 ) ;
	}
	else
	{
		m_DlgGodBless.EnableWindow ( false ) ;
		return ;
	}
	m_DlgGodBless.EnableWindow ( true ) ;
	::GetWindowRect ( CDlgMain::GetParent ()->m_hWnd, rcParent ) ;
	m_DlgGodBless.GetDlgRect ( rcBless ) ;
	m_DlgGodBless.MoveWindow ( rcRef.left - rcBless.Width () - rcParent.left, rcRef.top - rcParent.top, rcBless.Width (), rcBless.Height (), false ) ;
}

void CDlgMain::OpenMorphResult(DWORD dwData, BOOL bSuccess)
{
	if ( m_DlgMonsterMorphResult.m_bShow )
		return ;
	m_DlgMonsterMorphResult.EnableWindow ( true ) ;
	m_uCurLDlgID = MAI_DLG_MORPHRESULT ;
	m_DlgMonsterMorphResult.SetResult ( m_DlgMonsterMorph.GetMode (), bSuccess, m_DlgMonsterMorph.GetMainLevel (),
										m_DlgMonsterMorph.GetMainQuality (), m_DlgMonsterMorph.GetStone (),
										m_DlgMonsterMorph.GetStoneName (), m_DlgMonsterMorph.GetMainLuck (),
										m_DlgMonsterMorph.GetMainID (), m_DlgMonsterMorph.GetMinorID (),
										m_DlgMonsterMorph.GetMainRebirth (), false, 0 ) ;
}

void CDlgMain::OpenMorphResult482(BOOL bSuccess)
{
	if ( m_DlgMonsterMorphResult.m_bShow )
		return ;
	m_DlgMonsterMorphResult.EnableWindow ( true ) ;
	m_uCurLDlgID = MAI_DLG_MORPHRESULT ;
	m_DlgMonsterMorphResult.SetResult ( m_DlgTrusteeMorph.GetMode (), bSuccess, m_DlgTrusteeMorph.GetLimit (), m_DlgTrusteeMorph.GetScore (),
		m_DlgTrusteeMorph.IsClover (), CString ( GameDataSetQuery()->GetStr ( 160198 ) ), m_DlgTrusteeMorph.GetLuck (), m_DlgTrusteeMorph.GetItemID (),
		0, m_DlgTrusteeMorph.GetData226C (), true, m_DlgTrusteeMorph.m_dwSelLimit ) ;
}

void CDlgMain::OpenExpBall(int nMode, int nData)
{
	if ( m_DlgExpBall.m_bShow )
		return ;
	if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
	{
		if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
			::PostCmd ( ::CMD_NORMAL + 859, 160884 ) ;
		else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
			::PostCmd ( ::CMD_NORMAL + 859, 160885 ) ;
		else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
			::PostCmd ( ::CMD_NORMAL + 859, 160886 ) ;
	}
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_DlgExpBall.SetType ( nMode, nData ) ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow ( true ) ;
	if ( nMode != 0 && !m_DlgMonster.m_bShow )
		CDlgMain::OnMainMonster () ;
	m_uCurLDlgID = MAI_DLG_EXPBALL ;
}

void CDlgMain::OpenMonsterExpCrystal()
{
	if ( m_DlgMonsterExpCrystal.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgMonsterExpCrystal.EnableWindow ( true ) ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow ( true ) ;
	m_uCurLDlgID = MAI_DLG_EXPCRYSTAL ;
}

void CDlgMain::OpenDepot(int nNpcType, OBJID idNpc)
{
	if ( m_DlgTrade.m_bShow )
		return ;
	CDlgMain::CloseCurDlg( 2, 0 ) ;
	m_uCurRDlgID = MAI_DLG_DEPOT ;
	m_DlgDepot.EnableWindow() ;
	if ( !m_DlgMpcGoods.m_bShow )
	{
		m_DlgMpcGoods.EnableWindow() ;
	}
	m_DlgDepot.OpenDepot ( idNpc ) ;
}

void CDlgMain::OnShellEnter()
{
	m_DlgTalk.m_TalkDataCob.SetFocus () ;
}

void CDlgMain::OnMainMagic()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if(!m_DlgQuery.m_bShow)
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::CloseCurDlg( 2, 0 );
		CDlgMain::CloseCurDlg( 1, 0 );
		m_uCurRDlgID = MAI_DLG_QUERY;
		m_DlgQuery.EnableWindow(true);
		m_DlgQuery.m_DlgSkill.EnableWindow(true);
		m_DlgQuery.PopupCurChk();
		m_DlgQuery.m_ChkSkill.SetCheckValue(1);
		m_DlgQuery.m_btCurChildDlgID = 2;
		m_DlgQuery.m_DlgSkill.SetMagicSkill();
		m_MagicBtn.SetCheck ( true ) ;
	}
	else
	{
		if(m_DlgQuery.m_btCurChildDlgID == 2)
		{
			if (m_DlgQuery.m_DlgSkill.m_nSkillListMode == 1)
				m_DlgQuery.m_DlgSkill.SetMagicSkill();
			else
			{
				CDlgMain::CloseCurDlg(2, 0);
				m_uCurRDlgID = -1;
				m_DlgQuery.EnableWindow(false);
			}
			return;
		}
		else
		{
			const char* pszSound = g_objFontScale.GetString ( &m_MagicBtn, m_MagicBtn.GetDlgCtrlID (), "SoundOpenSkill" ) ;
			if ( pszSound != NULL && pszSound[0] != 0 )
				RoleDataQuery ()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
			m_DlgQuery.HideCurDlg( m_DlgQuery.m_btCurChildDlgID);
			m_DlgQuery.PopupCurChk();
			m_DlgQuery.m_btCurChildDlgID = 2;
			m_DlgQuery.m_ChkSkill.SetCheckValue(1);
			m_DlgQuery.ShowCurDlg(2);
			m_MagicBtn.SetCheck ( true ) ;
		}
	}
}

void CDlgMain::WriteRecord()
{
	if ( g_uStatus == _STATUS_EXIT )
	{
		m_nXpShow = 0 ;
		m_DlgQuery.m_DlgSkill.m_bQueryCombie = 1 ;
		g_objHero.ClearCombieSkill () ;
	}
	if ( g_objHero.GetName () == NULL || strlen ( g_objHero.GetName () ) == 0 )
		return ;
	if ( strlen ( m_strOwnerIni ) == 0 )
		return ;

	if ( m_bReacord )
		return ;
	char strAppName[32] ;
	sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

	char* pstrTemp = strchr ( strAppName, '[' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = '(' ;
	pstrTemp = strchr ( strAppName, ']' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = ')' ;

	char strFile[256] = "" ;
	CDlgMain::ClearQuickBar () ;
	memset ( strFile, 0, sizeof ( strFile ) ) ;
	strncpy ( strFile, m_strOwnerIni, strlen ( m_strOwnerIni ) - 10 ) ;
	strcat ( strFile, "/ChatFriend.ini" ) ;
	char strValue[64] ;
	sprintf ( strValue, "%d", g_objHero.GetChatFriendAmount () ) ;
	WritePrivateProfileString ( strAppName, "FriendAcount", strValue, strFile ) ;
	for ( int nFriend = g_objHero.GetChatFriendAmount () - 1; nFriend >= 0; nFriend-- )
	{
		char* pszName = g_objHero.GetChatFriendByIndex ( nFriend ) ;
		if ( pszName != NULL )
		{
			char strKeyName[64] ;
			sprintf ( strKeyName, "Friend%d", nFriend ) ;
			WritePrivateProfileString ( strAppName, strKeyName, pszName, strFile ) ;
		}
	}
	sprintf ( strValue, "%d", g_objHero.GetChatCurAmount () ) ;
	WritePrivateProfileString ( strAppName, "CurAcount", strValue, strFile ) ;
	for ( int nCur = g_objHero.GetChatCurAmount () - 1; nCur >= 0; nCur-- )
	{
		char* pszName = g_objHero.GetChatCurByIndex ( nCur ) ;
		if ( pszName != NULL )
		{
			char strKeyName[64] ;
			sprintf ( strKeyName, "Cur%d", nCur ) ;
			WritePrivateProfileString ( strAppName, strKeyName, pszName, strFile ) ;
		}
	}

	char strInt[64] = "" ;
	int i = 0 ;

	int nValue = m_DlgSetup.m_DlgMusic.m_SliderMusic.GetSliderValue () ;
	if (m_DlgSetup.m_DlgMusic.m_MusicChk.GetCheckValue()==0)
	{
		nValue = m_DlgSetup.m_DlgMusic.m_SliderMusic.GetSliderValue()*10;
	}
	else
	{
		nValue = m_DlgSetup.m_DlgMusic.m_SliderMusic.GetSliderValue()*10 + 1;
	}
	itoa ( nValue, strInt, 10 ) ;
	WritePrivateProfileString( strAppName, "MusicRecord", strInt, m_strOwnerIni ) ;

	nValue = m_DlgSetup.m_DlgMusic.m_SliderSound.GetSliderValue () ;
	if (m_DlgSetup.m_DlgMusic.m_SoundChk.GetCheckValue()==0)
	{
		nValue = m_DlgSetup.m_DlgMusic.m_SliderSound.GetSliderValue()*10;
	}
	else
		nValue = m_DlgSetup.m_DlgMusic.m_SliderSound.GetSliderValue()*10 + 1;

	itoa ( nValue, strInt, 10 ) ;
	WritePrivateProfileString( strAppName, "EffectRecord", strInt, m_strOwnerIni ) ;

	for ( i = 0; i < 5; i++ )
		strInt[i] = m_DlgSetup.m_DlgSChat.m_nColorLog [i] + 48;
	strInt[5] = '\0' ;
	WritePrivateProfileString ( strAppName, "ChatColorRecord", strInt, m_strOwnerIni ) ;

	g_objGameMsg.DelBlackNameWithData () ;
	int nAmount = g_objGameMsg.GetBlackNameAmount();
	if (nAmount>0)
	{
		char strRecord[1024] = { 0 } ;
		char strTemp[32] = { 0 } ;
		itoa ( nAmount, strTemp, 10 ) ;
		strcpy ( strRecord, strTemp ) ;
		strcat ( strRecord, "|" ) ;
		for( i=0;i<__min(24,nAmount);i++)
		{
			strcat(strRecord,g_objGameMsg.GetBlackNameByIndex(i));
			strcat(strRecord,"|");
		}
		WritePrivateProfileString ( strAppName, "BlackNameRecord", strRecord, m_strOwnerIni ) ;
	}
	else
		WritePrivateProfileString ( strAppName, "BlackNameRecord", "", m_strOwnerIni ) ;
	char strMode[16];
	itoa ( CRole::s_nShadowType, strMode, 10 );
	WritePrivateProfileString ( strAppName, "ShadowRecord", strMode, m_strOwnerIni ) ;

	itoa ( m_DlgSetup.m_DlgGraph.m_ChkRoleName.GetCheckValue (), strInt, 10 ) ;
	WritePrivateProfileString ( strAppName, "ShiftRecord", strInt, m_strOwnerIni ) ;

	int nCount = m_DlgTalk.m_DlgListBox.m_ListBox.GetCount () ;

	if ( nCount > 0 )
	{
		char strRecord[432] ;
		char strTemp[32] ;
		itoa ( nCount, strTemp, 10 ) ;
		strcpy ( strRecord, strTemp ) ;
		strcat ( strRecord, "|" ) ;
		for ( int i = 0; i < __min(16, nCount); i++ )
		{
			sprintf ( strTemp, "%d_%s", m_DlgTalk.m_uTargetTalkMode[i], m_DlgTalk.m_strTargetName[i] ) ;
			strcat ( strRecord, strTemp ) ;
			strcat ( strRecord, "|" ) ;
		}

		WritePrivateProfileString ( strAppName, "TalkListRecord", strRecord, m_strOwnerIni ) ;
	}
	else
		WritePrivateProfileString ( strAppName, "TalkListRecord", "", m_strOwnerIni ) ;

	int ChannelOpen[5];
	ChannelOpen[0] = (int)m_DlgSetup.m_DlgSChat.m_ChkBan.GetCheckValue();
	ChannelOpen[1] = (int)m_DlgSetup.m_DlgSChat.m_ChkFriend.GetCheckValue();
	ChannelOpen[2] = (int)m_DlgSetup.m_DlgSChat.m_ChkPub.GetCheckValue();
	ChannelOpen[3] = (int)m_DlgSetup.m_DlgSChat.m_ChkSec.GetCheckValue();
	ChannelOpen[4] = (int)m_DlgSetup.m_DlgSChat.m_ChkTeam.GetCheckValue();

	sprintf(strInt,"%d|%d|%d|%d|%d",ChannelOpen[0],ChannelOpen[1],ChannelOpen[2],ChannelOpen[3],ChannelOpen[4]);

	WritePrivateProfileString(strAppName,"TalkChannelRecord",strInt,m_strOwnerIni);

	char strNewsKey[100] = "" ; char strNewsNum[10] = "" ;
	for ( int nNews = 0; nNews < 30; nNews++ ) { sprintf ( strNewsKey, "NewsChannel%d", nNews + 1 ) ; sprintf ( strNewsNum, "%d", m_DlgNewsChannel.GetChannel ( nNews ) ) ;
		WritePrivateProfileString ( strAppName, strNewsKey, strNewsNum, m_strOwnerIni ) ; }
	strcpy ( strNewsKey, "ShowNews" ) ; sprintf ( strNewsNum, "%d", m_DlgNewsChannel.m_bShowNews ) ; WritePrivateProfileString ( strAppName, strNewsKey, strNewsNum, m_strOwnerIni ) ;

	m_bReacord = true;
}

void CDlgMain::SetRecord( const char* strIniFile )
{
	if ( strIniFile == NULL )
		return ;
	strcpy ( m_strOwnerIni, strIniFile ) ;
	m_TyroHelpMgr.Clear () ;

	char strTyroIni[255] = "" ;
	sprintf ( strTyroIni, "Log/%s/%s/TyroHelp.ini", g_szServerName, g_objHero.GetName () ) ;
	m_btTyroHelp = ( GetPrivateProfileInt ( "TyroHelp", "NoShow", 0, strTyroIni ) == 0 ) ;
	if ( gpDlgShell->m_nData17BD08 > 0 )
	{
		gpDlgShell->m_nData17BD08 = 0 ;
		m_TyroHelpMgr.AddTyroHelp ( 10014, 0, 0 ) ;
	}

	char strAppName[32] ;
	sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;

	char* pstrTemp = strchr ( strAppName, '[' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = '(' ;
	pstrTemp = strchr ( strAppName, ']' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = ')' ;

	char strFile[64] = "" ;
	char strValue[32] = "" ;
	char strKeyName[16] = "" ;
	memset ( strFile, 0, sizeof ( strFile ) ) ;
	strncpy ( strFile, m_strOwnerIni, strlen ( m_strOwnerIni ) - 10 ) ;
	strcat ( strFile, "/ChatFriend.ini" ) ;
	int nFriend = GetPrivateProfileInt ( strAppName, "FriendAcount", -1, strFile ) ;
	g_objHero.ClearChatFriend () ;
	for ( int nf = 0; nf < nFriend; nf++ )
	{
		sprintf ( strKeyName, "Friend%d", nFriend - nf - 1 ) ;
		GetPrivateProfileString ( strAppName, strKeyName, "NULL", strValue, 32, strFile ) ;
		g_objHero.AddChatFriend ( strValue, true ) ;
	}
	int nCur = GetPrivateProfileInt ( strAppName, "CurAcount", -1, strFile ) ;
	g_objHero.ClearChatCur () ;
	for ( int nc = 0; nc < nCur; nc++ )
	{
		sprintf ( strKeyName, "Cur%d", nCur - nc - 1 ) ;
		GetPrivateProfileString ( strAppName, strKeyName, "NULL", strValue, 32, strFile ) ;
		g_objHero.AddChatCur ( strValue, true ) ;
	}

	m_DlgSetup.ResetPages () ;

	int nReturn = GetPrivateProfileInt ( strAppName, "RecordAmount", -1, m_strOwnerIni ) ;
	if ( nReturn == -1 )
	{
		CDlgMain::SetDefaultRecord () ;
		return ;
	}
	int nMusic = GetPrivateProfileInt ( strAppName, "MusicRecord", -1, m_strOwnerIni ) ;
	m_DlgSetup.m_DlgMusic.SetMusicData ( nMusic ) ;
	if ( nMusic != -1 )
	{
		if (nMusic%10 == 1)
		{
			DXSetMusicVolume ( nMusic/10 ) ;
			g_objHero.SetMusicVolume(nMusic/10);
			g_objHero.SetData4F9C ( 1 ) ;
		}
		else
		{
			DXSetMusicVolume ( 0 ) ;
			g_objHero.SetMusicVolume(0);
			g_objHero.SetData4F9C ( 0 ) ;
		}
	}
	else
	{
		g_objHero.SetData4F9C ( 1 ) ;
		DXSetMusicVolume ( 75) ;
		g_objHero.SetMusicVolume(75);
	}
	nMusic = GetPrivateProfileInt ( strAppName, "EffectRecord", -1, m_strOwnerIni ) ;
	m_DlgSetup.m_DlgMusic.SetSoundData ( nMusic ) ;
	if ( nMusic != -1 )
	{
		if (nMusic%10 == 1)
			DXSetSoundVolume ( nMusic/10 ) ;
		else
			DXSetSoundVolume ( 0 ) ;
	}
	else
		DXSetSoundVolume ( 75 ) ;

	nReturn = GetPrivateProfileInt ( strAppName, "ShadowRecord", -1, m_strOwnerIni ) ;
	if ( nReturn != -1 )
	{
		CRole::s_nShadowType = nReturn ;
		if (nReturn == CRole::SHADOW_REAL)
		{
			m_DlgSetup.m_DlgGraph.m_ChkShadow.SetCheckValue(1);
			m_DlgSetup.m_DlgGraph.m_ChkSimpleShadow.SetCheckValue(0);
		}
		else if(nReturn == CRole::SHADOW_NONE)
		{
			m_DlgSetup.m_DlgGraph.m_ChkShadow.SetCheckValue(0);
			m_DlgSetup.m_DlgGraph.m_ChkSimpleShadow.SetCheckValue(0);
		}
		else if ( nReturn == 1 )
		{
			m_DlgSetup.m_DlgGraph.m_ChkShadow.SetCheckValue(0);
			m_DlgSetup.m_DlgGraph.m_ChkSimpleShadow.SetCheckValue(1);
		}
	}

	nReturn = GetPrivateProfileInt ( strAppName, "ShiftRecord", 1, m_strOwnerIni ) ;
	if ( nReturn != -1 )
	{
		CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_SETUP_SHIFT, nReturn) ;
	}
	else
		nReturn = 1 ;
	m_DlgSetup.m_DlgGraph.m_ChkRoleName.SetCheckValue ( nReturn != 0 ) ;
	g_objGameMap.SetShowMapObjInfoFlag ( nReturn != 0 ) ;
	m_DlgSetup.m_DlgGraph.m_ChkWeather.SetCheckValue ( 1 ) ;

	char strColor[16] ;
	GetPrivateProfileString ( strAppName, "ChatColorRecord", "99999",strColor,16, m_strOwnerIni ) ;
	if ( strlen(strColor) >0 )
	{
		int nTemp = 0;
		char strTemp[16]="";
		nTemp = strColor[0] - 48;
		if (nTemp < 0 || nTemp >9)
			nTemp = 9;
		m_DlgSetup.m_DlgSChat.m_nColorLog [0] = nTemp ;
		g_objGameMsg.SetChannelColor ( _TXTATR_TALK, m_DlgSetup.m_DlgSChat.m_dwColor [nTemp] ) ;
		sprintf ( strTemp, "Image36%d", nTemp ) ;
		m_DlgSetup.m_DlgSChat.m_ImgPub.InsertImage ( strTemp ) ;

		nTemp = strColor[1] - 48;
		if (nTemp < 0 || nTemp >9)
			nTemp = 9;
		m_DlgSetup.m_DlgSChat.m_nColorLog [1] = nTemp ;
		g_objGameMsg.SetChannelColor ( _TXTATR_FRIEND, m_DlgSetup.m_DlgSChat.m_dwColor [nTemp] ) ;
		sprintf ( strTemp, "Image36%d", nTemp ) ;
		m_DlgSetup.m_DlgSChat.m_ImgFriend.InsertImage ( strTemp ) ;

		nTemp = strColor[2] - 48;
		if (nTemp < 0 || nTemp >9)
			nTemp = 9;
		m_DlgSetup.m_DlgSChat.m_nColorLog [2] = nTemp ;
		g_objGameMsg.SetChannelColor ( _TXTATR_SYNDICATE, m_DlgSetup.m_DlgSChat.m_dwColor [nTemp] ) ;
		sprintf ( strTemp, "Image36%d", nTemp ) ;
		m_DlgSetup.m_DlgSChat.m_ImgBan.InsertImage ( strTemp ) ;

		nTemp = strColor[3] - 48;
		if (nTemp < 0 || nTemp >9)
			nTemp = 9;
		m_DlgSetup.m_DlgSChat.m_nColorLog [3] = nTemp ;
		g_objGameMsg.SetChannelColor ( _TXTATR_TEAM, m_DlgSetup.m_DlgSChat.m_dwColor [nTemp] ) ;
		sprintf ( strTemp, "Image36%d", nTemp ) ;
		m_DlgSetup.m_DlgSChat.m_ImgTeam.InsertImage ( strTemp ) ;

		nTemp = strColor[4] - 48;
		if (nTemp < 0 || nTemp >9)
			nTemp = 9;
		m_DlgSetup.m_DlgSChat.m_nColorLog [4] = nTemp ;
		g_objGameMsg.SetChannelColor ( _TXTATR_PRIVATE, m_DlgSetup.m_DlgSChat.m_dwColor [nTemp] ) ;
		sprintf ( strTemp, "Image36%d", nTemp ) ;
		m_DlgSetup.m_DlgSChat.m_ImgSec.InsertImage ( strTemp ) ;

	}
	else
	{
		g_objGameMsg.SetChannelColor ( _TXTATR_TALK, m_DlgSetup.m_DlgSChat.m_dwColor [3] ) ;
		g_objGameMsg.SetChannelColor ( _TXTATR_FRIEND, m_DlgSetup.m_DlgSChat.m_dwColor [3] ) ;
		g_objGameMsg.SetChannelColor ( _TXTATR_SYNDICATE, m_DlgSetup.m_DlgSChat.m_dwColor [3] ) ;
		g_objGameMsg.SetChannelColor ( _TXTATR_TEAM, m_DlgSetup.m_DlgSChat.m_dwColor [3] ) ;
		g_objGameMsg.SetChannelColor ( _TXTATR_PRIVATE, m_DlgSetup.m_DlgSChat.m_dwColor [3] ) ;
	}

	g_objHero.SetPkMode ( 1, true ) ;

	char strBlack[1024] ;
	GetPrivateProfileString ( strAppName, "BlackNameRecord", "", strBlack, 1024, m_strOwnerIni ) ;
	if ( strBlack[0] != 0 )
	{
		char* pszSep = strchr ( strBlack, '|' ) ;
		if ( pszSep != NULL )
		{
			char strName[16] ;
			int nLen = pszSep - strBlack ;
			strncpy ( strName, strBlack, nLen ) ;
			strName[nLen] = 0 ;
			int nBlack = atoi ( strName ) ;
			if ( nBlack > 0 )
				g_objGameMsg.DestroyBlackName () ;
			for ( int nb = 0; nb < nBlack; nb++ )
			{
				char* pszStart = pszSep + 1 ;
				pszSep = strchr ( pszStart, '|' ) ;
				if ( pszSep == NULL )
					break ;
				nLen = pszSep - pszStart ;
				strncpy ( strName, pszStart, nLen ) ;
				strName[nLen] = 0 ;
				g_objGameMsg.AddBlackName ( strName, 0 ) ;
			}
		}
	}

	char strRecord[432] ;
	GetPrivateProfileString ( strAppName, "TalkListRecord", "", strRecord, 432, m_strOwnerIni ) ;
	if ( strRecord[0] != 0 && m_DlgTalk.m_DlgListBox.m_ListBox.GetCount () == 0 )
	{
		char strName[32] = "" ;
		char strMode[16] = "" ;
		char* pszSep = strchr ( strRecord, '|' ) ;
		if ( pszSep != NULL )
		{
			int nLen = pszSep - strRecord ;
			strncpy ( strName, strRecord, nLen ) ;
			strName[nLen] = 0 ;
			int nCount = atoi ( strName ) ;
			for ( int nt = 0; nt < __min(10, nCount); nt++ )
			{
				char* pszStart = pszSep + 1 ;
				char* pszNext = strchr ( pszStart, '|' ) ;
				if ( pszNext == NULL )
					break ;
				nLen = pszNext - pszStart ;
				strncpy ( strName, pszStart, nLen ) ;
				strName[nLen] = 0 ;
				char* pszMode = strchr ( strName, '_' ) ;
				if ( pszMode != NULL )
				{
					strncpy ( strMode, strName, pszMode - strName ) ;
					m_DlgTalk.m_uTargetTalkMode[m_DlgTalk.m_nTargetAmount] = atoi ( strMode ) ;
					strcpy ( m_DlgTalk.m_strTargetName[m_DlgTalk.m_nTargetAmount], pszMode + 1 ) ;
				}
				else
					strcpy ( m_DlgTalk.m_strTargetName[m_DlgTalk.m_nTargetAmount], strName ) ;
				m_DlgTalk.m_DlgListBox.m_ListBox.AddString ( m_DlgTalk.m_strTargetName[m_DlgTalk.m_nTargetAmount] ) ;
				m_DlgTalk.m_nTargetAmount++ ;
				pszSep = pszNext ;
			}
		}
	}

	char strChannel[16] ;
	GetPrivateProfileString ( strAppName, "TalkChannelRecord", "", strChannel, 16, m_strOwnerIni ) ;
	if ( strlen ( strChannel ) != 0 )
	{
		int ChannelOpen[5] = { 0 } ;
		sscanf ( strChannel, "%d|%d|%d|%d|%d", &ChannelOpen[0], &ChannelOpen[1], &ChannelOpen[2], &ChannelOpen[3], &ChannelOpen[4] ) ;
		m_DlgSetup.m_DlgSChat.m_ChkBan.SetCheckValue ( ChannelOpen[0] ) ;
		g_objGameMsg.SetChannelStatus ( _TXTATR_SYNDICATE, ChannelOpen[0] ) ;
		m_DlgSetup.m_DlgSChat.m_ChkFriend.SetCheckValue ( ChannelOpen[1] ) ;
		g_objGameMsg.SetChannelStatus ( _TXTATR_FRIEND, ChannelOpen[1] ) ;
		m_DlgSetup.m_DlgSChat.m_ChkPub.SetCheckValue ( ChannelOpen[2] ) ;
		g_objGameMsg.SetChannelStatus ( _TXTATR_TALK, ChannelOpen[2] ) ;
		m_DlgSetup.m_DlgSChat.m_ChkSec.SetCheckValue ( ChannelOpen[3] ) ;
		g_objGameMsg.SetPrivateChannelStatusExceptFriend ( ChannelOpen[3] ) ;
		m_DlgSetup.m_DlgSChat.m_ChkTeam.SetCheckValue ( ChannelOpen[4] ) ;
		g_objGameMsg.SetChannelStatus ( _TXTATR_TEAM, ChannelOpen[4] ) ;
	}

	m_DlgNewsChannel.ResetChannel () ;
	for ( int nNews = 0; nNews < 30; nNews++ )
	{
		char strNewsKey[100] = "" ;
		sprintf ( strNewsKey, "NewsChannel%d", nNews + 1 ) ;
		int nNewsValue = GetPrivateProfileInt ( strAppName, strNewsKey, -1, m_strOwnerIni ) ;
		if ( nNews == 0 && nNewsValue == -1 )
		{
			m_DlgNewsChannel.SetChannel ( 0, 1 ) ; m_DlgNewsChannel.SetShowNews ( 1 ) ;
			break ;
		}
		m_DlgNewsChannel.SetChannel ( nNews, nNewsValue == 1 ) ;
	}
	int nShowNews = GetPrivateProfileInt ( strAppName, "ShowNews", -1, m_strOwnerIni ) ;
	if ( nShowNews != -1 )
	{
		m_DlgNewsChannel.SetShowNews ( nShowNews == 1 ) ;
	}
	gpDlgShell->m_objNewsManager.StartLoad () ;
}

void CDlgMain::SetDefaultRecord()
{
	char strAppName[32] ;
	sprintf ( strAppName, "%sRecord", g_objHero.GetName () ) ;
	char* pstrTemp = strchr ( strAppName, '[' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = '(' ;
	pstrTemp = strchr ( strAppName, ']' ) ;
	if ( pstrTemp != NULL )
		*pstrTemp = ')' ;

	char strPath[128] ;
	strcpy ( strPath, m_strOwnerIni ) ;
	char* pszCut = strchr ( strchr ( m_strOwnerIni, '/' ) + 1, '/' ) ;
	strPath[pszCut - m_strOwnerIni] = 0 ;
	::CreateDirectory ( strPath, NULL ) ;
	strcpy ( strPath, m_strOwnerIni ) ;
	pszCut = strrchr ( m_strOwnerIni, '/' ) ;
	strPath[pszCut - m_strOwnerIni] = 0 ;
	::CreateDirectory ( strPath, NULL ) ;
	::WritePrivateProfileStruct ( strAppName, NULL, NULL, 0, m_strOwnerIni ) ;
	::WritePrivateProfileSection ( strAppName,
		" RecordAmount=1\0 MusicRecord=\0 EffectRecord=\0 PkModeRecord=\0 RunModeRecord=\0 MapModeRecord=\0 TalkModeRecord=\0"
		" QItem1Record=\0 QItem2Record=\0 QItem3Record=\0 QItem4Record=\0 QItem5Record=\0 QItem6Record=\0 QItem7Record=\0"
		" QItem8Record=\0 QItem9Record=\0 QItem10Record=\0 SkillHotKeyF1=\0 SkillHotKeyF2=\0 SkillHotKeyF3=\0 SkillHotKeyF4=\0"
		" SkillHotKeyF5=\0 SkillHotKeyF6=\0 SkillHotKeyF7=\0 SkillHotKeyF8=\0 TalkListRecord=\0 ShadowRecord=\0 LineRecord=\0"
		" LogRecord=\0 FacWordRecord=\0 ShiftRecord=\0 ChatColorRecord=\0 ChatChannelRecord=\0", m_strOwnerIni ) ;

	m_LeftBox0.RemoveIcon ( 0, 0, true ) ;
	if ( g_objHero.GetLev () == 1 )
	{
		::PostCmd ( CMD_CALL_PET_OUT ) ;
		if ( g_objHero.GetLev () == 1 && g_objHero.GetProfession () == 10 )
			CDlgMain::GetParent ()->PostMessage ( WM_MY_MESSAGE, MAI_TYRO_FIRST, 0 ) ;
	}
	for ( int i = 1; i <= 5; i++ )
	{
		int nItemTypeID ;
		if ( i == 1 )
			nItemTypeID = 1010000*10+ICON_TYPE_QUSE;
		else if (i == 2)
			nItemTypeID = 1011000*10+ICON_TYPE_QUSE;
		else
			continue ;
		if ( nItemTypeID % 10 == ICON_TYPE_QUSE )
		{
			for ( int j = 0; j < g_objHero.GetItemAmount ( 0 ); j++ )
			{
				CItem* pItem = g_objHero.GetItemByIndex ( j, 0 ) ;
				if ( pItem != NULL && pItem->GetTypeID () == ( OBJID )( nItemTypeID / 10 ) )
				{
					m_LeftBox0.InsertIcon ( 1, i, nItemTypeID / 10, j, ICON_TYPE_QUSE, true ) ;
					break ;
				}
			}
		}
	}
	m_DlgSetup.m_DlgMusic.SetMusicData ( 751 ) ;
	DXSetSoundVolume ( 75 ) ;
	m_DlgSetup.m_DlgMusic.SetSoundData ( 751 ) ;
	g_objHero.SetData4F9C ( 1 ) ;
	DXSetMusicVolume ( 75) ;
	g_objHero.SetMusicVolume(75);
	g_objGameMap.SetShowMapObjInfoFlag ( TRUE ) ;
	CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_SETUP_SHIFT, 1 ) ;
	g_objHero.SetPkMode ( 1, true ) ;
}

void CDlgMain::OnXpFull()
{
	if (m_DlgXp.m_btBoothType)
		return;
	if ( g_objHero.m_bData502C )
		return ;
	int nAmount = __min ( 14, g_objHero.GetXpSkillAmount() ) ;
	if ( nAmount <= 0 )
		return ;
	if ( g_objHero.GetUnknownStat () >= g_objHero.GetMaxXP () )
		nAmount += g_objHero.GetTeamSkillAmount () ;
	g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr ( 10342 ) ) ;
	if ( nAmount > 7 )
		m_DlgXp.MoveWindow ( CMyBitmap::GetScreenWidth () - 405,
							 CMyBitmap::GetScreenHeight () - 165,
							 nAmount * 50,
							 100, TRUE ) ;
	else
		m_DlgXp.MoveWindow ( CMyBitmap::GetScreenWidth () - 55 - nAmount * 50,
							 CMyBitmap::GetScreenHeight () - 165,
							 nAmount * 50,
							 100, TRUE ) ;
	if ( g_objHero.GetUnknownStat () < g_objHero.GetMaxXP () )
	{
		m_DlgXp.ClearXpImage () ;
		m_DlgXp.InitXpDialog ( 0 ) ;
	}
	else
		m_DlgXp.InitXpDialog ( 3 ) ;
	m_DlgXp.ArrangeTop () ;
}

void CDlgMain::HeroDie()
{
	m_DlgMonster.ResetMonsterDlg();
	m_DlgXp.SetReborn (true) ;
}

void CDlgMain::HeroReborn()
{
	m_DlgXp.SetReborn (false) ;
}

void CDlgMain::OpenImprove(int nType)
{
	if (!m_DlgImprove.m_bShow)
	{
		CloseCurDlg(0, 0);
		CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_IMPROVE;
		m_DlgImprove.SetImproveType(nType);
		m_DlgImprove.EnableWindow(true);

		if(!m_DlgMpcGoods.m_bShow)
				m_DlgMpcGoods.EnableWindow();
	}
}

void CDlgMain::OpenEmbed()
{
	if (m_DlgEmbed.m_bShow)
		return;
	CDlgMain::CloseCurDlg(1, 0);
	m_DlgEmbed.EnableWindow(true);
	m_uCurMDlgID = MAI_DLG_EMBED;
}

void CDlgMain::OpenGemInlay()
{
	if ( m_DlgGemInlay.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgGemInlay.EnableWindow ( true ) ;
	m_uCurMDlgID = MAI_DLG_GEMINLAY ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow () ;
}

void CDlgMain::OpenBooth(BOOL bOwner)
{
	if ( bOwner )
	{
		if ( !m_DlgNpcBooth.m_bShow && ( m_DlgMpcBooth.m_bShow || m_DlgTrade.m_bShow ) )
			return ;
		CDlgMain::CloseCurDlg ( 0, 0 ) ;
		m_DlgMpcBooth.OpenBooth () ;
		m_uCurLDlgID = MAI_DLG_MPCBOOTH;
		if( !m_DlgMpcGoods.m_bShow)
			m_DlgMpcGoods.EnableWindow();
		if ( m_DlgStarBreed.m_bShow )
		{
			m_DlgStarBreed.EnableWindow ( false ) ;
		}

		m_DlgXp.SetBooth(true);
	}
	else
	{
		CDlgMain::CloseCurDlg ( 0, 0 ) ;
		m_DlgNpcBooth.OpenBooth () ;
		if ( m_DlgMonster.m_bShow && m_DlgMonster.m_nListType )
		{
			m_DlgMonster.m_nPage = 0 ;
			m_DlgMonster.ClearMonsterList () ;
		}
		m_uCurLDlgID = MAI_DLG_NPCBOOTH ;
	}
}

void CDlgMain::ClearItemAction73(DWORD dwData)
{
	std::string str = "" ;
	g_objHero.m_wData5FD0 = 0 ;
	g_objHero.m_strData5FD4 = str ;
	g_objHero.SendItemAction73 () ;
	m_DlgBoothAdBar.OpenBar ( ( BYTE )dwData ) ; m_DlgBoothAdBar.ShowPage () ;
}

void CDlgMain::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( m_rcExpTip.PtInRect ( point ) == TRUE )
		CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_MAIN_EXPDOWN, 0 ) ;
	CDialog::OnLButtonDown(nFlags, point);
}

void CDlgMain::OpenDice(BOOL bOpen)
{
	if ( bOpen )
	{
		m_DlgDice.EnableWindow ( true ) ;
	}
	else
	{
		m_DlgDice.ResetDice () ;
		m_DlgDice.EnableWindow ( false ) ;
		if ( m_DlgDiceList.m_bShow )
			m_DlgDiceList.EnableWindow ( false ) ;
	}
}

void CDlgMain::OnBtnUpHide()
{
	m_bUpHide = !m_bUpHide ;

	CRect rect ;
	if ( m_bUpHide )
	{
		m_FriendBtn.EnableWindow( false ) ;
		m_GroupBtn.EnableWindow( false ) ;
		m_ChatBtn.EnableWindow( false ) ;
	}
	else
	{
		m_FriendBtn.EnableWindow() ;
		m_ChatBtn.EnableWindow() ;
		m_GroupBtn.EnableWindow() ;
	}
	CDlgMain::GetDlgRect( rect ) ;
	ReSetDlgRgn(m_bUpHide);
}

void CDlgMain::ReSetDlgRgn(BOOL bUpHide)
{
}

void CDlgMain::OnLButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnLButtonUp(nFlags, point);
}

void CDlgMain::OnRButtonDown(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonDown(nFlags, point);
}

void CDlgMain::OnRButtonUp(UINT nFlags, CPoint point)
{
	CDialog::OnRButtonUp(nFlags, point);
}

void CDlgMain::OnMainMonster()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( !m_DlgMonster.m_bShow )
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::CloseCurDlg( 2, 0 ) ;
		m_uCurRDlgID = MAI_DLG_MONSTER ;
		m_MonsterBtn.m_objEffect.Clear () ;
		m_DlgMonster.SetListType ( 0 ) ;
		m_DlgMonster.EnableWindow () ;
		m_MonsterBtn.SetCheck ( true ) ;
	}
	else
	{
		if ( m_DlgMonster.m_nListType == 0 )
		{
			m_uCurRDlgID = -1 ;
			m_DlgMonster.EnableWindow( false ) ;
		}
		else
		{
			m_uCurRDlgID = MAI_DLG_MONSTER ;
			m_DlgMonster.SetListType ( 0 ) ;
			m_DlgMonster.EnableWindow () ;
		}
		m_DlgMonster.SetCurMonster ( 0 ) ;
	}
	m_btPetFlash = 0 ;
	if ( m_DlgMonsterStorage.m_bShow )
		m_DlgMonster.SetCheckIn ( true ) ;
	if ( m_DlgTrade.m_bShow )
		m_DlgMonster.SetTrade ( true ) ;
	BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
	if ( !bDlg481Show )
		m_DlgMonster.SetContrast ( false ) ;
	if ( m_dwData36DF64 == 0 && g_objHero.GetLev () >= 20 )
		m_dwData36DF64 = 1 ;
}

void CDlgMain::OpenMonsterList1(int nList)
{
	if ( !m_DlgMonster.m_bShow )
	{
		if (m_DlgInsHelp.m_bShow)
			m_DlgInsHelp.EnableWindow(false);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		CDlgMain::CloseCurDlg( 2, 0 ) ;
	}
	else if ( m_DlgMonster.m_nListType == nList )
	{
		m_uCurRDlgID = -1 ;
		m_DlgMonster.EnableWindow( false ) ;
		m_DlgMonster.SetCurMonster ( 0 ) ;
		return ;
	}
	m_uCurRDlgID = MAI_DLG_MONSTER ;
	m_DlgMonster.EnableWindow () ;
	m_DlgMonster.SetListType ( nList ) ;
	m_DlgMonster.m_btMode = 0 ;
	m_DlgMonster.SetCurMonster ( 0 ) ;
}

void CDlgMain::OpenTaskList(int nKind)
{
	if (!m_DlgPlayerTaskList.m_bShow)
	{
		CloseCurDlg(2, 0);
		m_uCurRDlgID = MAI_DLG_TASKLIST;
		m_DlgPlayerTaskList.EnableWindow(true);
		m_DlgPlayerTaskList.SetTaskListKind(nKind);
	}
	else
	{
		m_DlgPlayerTaskList.ResetTaskList();
		m_DlgPlayerTaskList.SetTaskListKind(nKind);
	}
}

void CDlgMain::OpenTaskUpDlg()
{
	if (!m_DlgPlayerTaskUp.m_bShow)
	{
		CloseCurDlg(2, 0);
		m_uCurRDlgID = MAI_DLG_TASKGET;
		m_DlgPlayerTaskUp.EnableWindow(true);
	}
}

void CDlgMain::OpenTaskUpItem(UCHAR idTask)
{
	if (!m_DlgTaskUpItem.m_bShow)
	{
		CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_TASKUPITEM;
		m_DlgTaskUpItem.EnableWindow(true);
		m_DlgTaskUpItem.SetUptaskId(idTask);
	}
}

void CDlgMain::OpenAnnounceList()
{
	if (!m_DlgAnnounceList.m_bShow)
	{
		CloseCurDlg(2, 0);
		m_uCurRDlgID = MAI_DLG_TBOARDLIST;
		m_DlgAnnounceList.EnableWindow(true);
	}
}

void CDlgMain::OpenAnnounceUp()
{
	if (!m_DlgAnnounceUp.m_bShow)
	{
		CloseCurDlg(2, 0);
		m_uCurRDlgID = MAI_DLG_TBOARDUP;
		m_DlgAnnounceUp.EnableWindow(true);
	}
}

void CDlgMain::OpenDlg466(DWORD dwData)
{
	BOOL bDlg466Show = m_DlgFamilyNotice.m_bShow ;
	if ( bDlg466Show )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_466 ;
	m_DlgFamilyNotice.EnableWindow ( true ) ; m_DlgFamilyNotice.SetMode ( dwData ) ;
}

void CDlgMain::OpenAnnounceInfo()
{
	if (!m_DlgAnnounceInfo.m_bShow)
	{
		CloseCurDlg(0, 0);
		m_uCurLDlgID = MAI_DLG_TBOARDINFO;
	}
	m_DlgAnnounceInfo.EnableWindow(true);
}

void CDlgMain::CloseNpcDlg()
{
	BOOL bDlg501Show = m_DlgFamilyWar.m_bShow ;
	if ( bDlg501Show )
	{
		m_DlgFamilyWar.EnableWindow ( false ) ;
	}
	if ( m_DlgNpcBooth.m_bShow )
		m_DlgNpcBooth.EnableWindow ( false ) ;
	if ( m_DlgMonsterStorage.m_bShow )
		m_DlgMonsterStorage.EnableWindow ( false ) ;
	if ( m_DlgMonsterEvolve.m_bShow )
		m_DlgMonsterEvolve.EnableWindow ( false ) ;
	if ( m_DlgMonsterImprove.m_bShow )
		m_DlgMonsterImprove.EnableWindow ( false ) ;
	if ( m_DlgMonsterHatch.m_bShow )
		m_DlgMonsterHatch.EnableWindow ( false ) ;
	if ( m_DlgMonsterNewLife.m_bShow )
		m_DlgMonsterNewLife.EnableWindow ( false ) ;
	if ( m_DlgMonsterNewTalent.m_bShow )
		m_DlgMonsterNewTalent.EnableWindow ( false ) ;
	if ( m_DlgMonsterMorph.m_bShow )
		m_DlgMonsterMorph.EnableWindow ( false ) ;
	if ( m_DlgNpcBuy.m_bShow )
		m_DlgNpcBuy.OnCloseB () ;
	if ( m_DlgDepot.m_bShow )
		m_DlgDepot.OnDepotClose () ;
	if ( m_DlgEmbed.m_bShow )
		m_DlgEmbed.OnCloseB () ;
	if ( m_DlgGemInlay.m_bShow )
		m_DlgGemInlay.EnableWindow ( false ) ;
	if ( m_DlgImprove.m_bShow )
		m_DlgImprove.OnCloseB () ;
	if ( m_DlgPlayerTaskList.m_bShow )
		m_DlgPlayerTaskList.EnableWindow ( false ) ;
	if ( m_DlgPlayerTaskView.m_bShow )
		m_DlgPlayerTaskView.EnableWindow ( false ) ;
	if ( m_DlgPlayerTaskUp.m_bShow )
		m_DlgPlayerTaskUp.EnableWindow ( false ) ;
	if ( m_DlgAnnounceUp.m_bShow )
		m_DlgAnnounceUp.EnableWindow ( false ) ;
	if ( m_DlgAnnounceInfo.m_bShow )
		m_DlgAnnounceInfo.EnableWindow ( false ) ;
	if ( m_DlgAnnounceList.m_bShow )
		m_DlgAnnounceList.EnableWindow ( false ) ;
	if ( m_DlgTaskInfo.m_bShow )
		m_DlgTaskInfo.EnableWindow ( false ) ;
	if ( m_DlgNpcHair.m_bShow )
		m_DlgNpcHair.EnableWindow ( false ) ;
	if ( m_DlgNpcFace.m_bShow )
		m_DlgNpcFace.EnableWindow ( false ) ;
	if ( m_DlgMonsterMorph.m_bShow )
		m_DlgMonsterMorph.EnableWindow ( false ) ;
	if ( m_DlgMonsterMorphResult.m_bShow )
		m_DlgMonsterMorphResult.EnableWindow ( false ) ;
	if ( m_DlgMonsterScore.m_bShow )
		m_DlgMonsterScore.EnableWindow ( false ) ;
	if ( m_DlgMonsterScoreQuality.m_bShow )
	{
		m_DlgMonsterScoreQuality.EnableWindow ( false ) ;
		m_DlgMonsterScoreQuality.HidePages () ;
	}
	if ( m_DlgExpBall.m_bShow )
		m_DlgExpBall.EnableWindow ( false ) ;
	if ( m_DlgMonsterExpCrystal.m_bShow )
		m_DlgMonsterExpCrystal.EnableWindow ( false ) ;
	if ( m_DlgMonsterLuck.m_bShow )
		m_DlgMonsterLuck.EnableWindow ( false ) ;
	if ( m_DlgGetAward.m_bShow )
		m_DlgGetAward.EnableWindow ( false ) ;
}

void CDlgMain::OpenHatchDlg(OBJID idNpc, int nType)
{
	if (!m_DlgMonsterHatch.m_bShow)
	{
		CDlgMain::CloseCurDlg(0, 0);
		m_uCurLDlgID = MAI_DLG_MONSTERHATCH;
		m_DlgMonsterHatch.EnableWindow(true);
		m_DlgMonsterHatch.OpenHatch(idNpc, nType);
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
	}
}

void CDlgMain::OpenMonsterDepot(OBJID idNpc, int nDepot)
{
	if (!m_DlgMonsterStorage.m_bShow)
	{
		CDlgMain::CloseCurDlg(0, 0);
		m_uCurLDlgID = MAI_DLG_MONSTERDEPOT;
		g_objHero.OpenPackage(idNpc, nDepot != 0 ? 0x6E : PACKAGE_EUDEMON_STORAGE, -1, FALSE);
		m_DlgMonsterStorage.EnableWindow(true);
		m_DlgMonster.SetCheckIn ( true ) ;
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
		else
			m_DlgMonster.SetCurMonster ( 0 ) ;
		if ( m_DlgEudemonOrb.m_bShow )
		{
			m_DlgEudemonOrb.EnableWindow ( false ) ;
		}
		if ( m_DlgCounsellor.m_bShow )
		{
			m_DlgCounsellor.EnableWindow ( false ) ;
		}
	}
}

void CDlgMain::OpenMonsterEvolve(int nMode, OBJID idNpc)
{
	if (!m_DlgMonsterEvolve.m_bShow)
	{
		CDlgMain::CloseCurDlg(0, 0);
		m_uCurLDlgID = MAI_DLG_MONSTEREVOLVE;
		m_DlgMonsterEvolve.EnableWindow(true);
		m_DlgMonsterEvolve.SetEvoMode(nMode);
		m_DlgMonsterEvolve.m_idNpc = idNpc;
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
		if ( m_DlgEudemonOrb.m_bShow )
		{
			m_DlgEudemonOrb.EnableWindow ( false ) ;
		}
		if ( m_DlgCounsellor.m_bShow )
		{
			m_DlgCounsellor.EnableWindow ( false ) ;
		}
	}
}

void CDlgMain::OpenMonsterNewLife(OBJID idNpc)
{
	if (!m_DlgMonsterNewLife.m_bShow)
	{
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_NEWLIFE;
		m_DlgMonsterNewLife.EnableWindow(true);
		m_DlgMonsterNewLife.m_idNpc = idNpc;
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
	}
}

void CDlgMain::OpenMonsterNewTalent(OBJID idNpc)
{
	if (!m_DlgMonsterNewTalent.m_bShow)
	{
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_NEWTALENT;
		m_DlgMonsterNewTalent.EnableWindow(true);
		m_DlgMonsterNewTalent.m_idNpc = idNpc;
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
	}
}

void CDlgMain::OpenEidolonRank(int nIndex, int nList)
{
	CDlgMain::CloseCurDlg(1, 0);
	m_uCurMDlgID = MAI_DLG_EIDOLONRANK;
	m_DlgEidolonRank.EnableWindow(true);
	m_DlgEidolonRank.ClearInfo();
	m_DlgEidolonRank.SetInfo(nIndex, nList);
	int nRow = m_DlgMonster.m_nPage * 4 ;
	int nEnd = g_objHero.GetListItemAmount ( nList ) ;
	if ( nEnd - nRow > 4 )
		nEnd = nRow + 4 ;
	for ( ; nRow < nEnd; nRow++ )
	{
		CItem* pRowItem = g_objHero.GetListItem ( nRow, nList ) ;
		int nCrown = nRow % 4 ;
		if ( pRowItem->GetData278 () != 0 )
		{
			m_DlgMonster.m_pImgCrown[nCrown]->EnableWindow ( true ) ;
			IRoleData* pRowData = RoleDataQuery () ;
			DynaRankInfo* pRowInfo = pRowData->GetDynaRankInfo ( pRowItem->GetData27C (), 0 ) ;
			if ( pRowInfo != NULL )
			{
				m_DlgMonster.m_pImgCrown[nCrown]->DelImageEffect ( "", 0 ) ;
				m_DlgMonster.m_pImgCrown[nCrown]->AddImageEffect ( pRowInfo->setStr[0].c_str (), true, true ) ;
			}
		}
	}
	CItem* pItem = g_objHero.GetListItem(nIndex, nList);
	if (pItem == NULL)
		return ;
	IRoleData* pRoleData = RoleDataQuery () ;
	DynaRankInfo* pInfo = pRoleData->GetDynaRankInfo ( pItem->GetData27C (), 1 ) ;
	if (pInfo == NULL || pInfo->setStr.size () < 2)
		return ;
	m_DlgMonster.m_pImgCrown[nIndex % 4]->AddImageEffect ( pInfo->setStr[1].c_str (), true, true ) ;
	if (m_DlgMonster.m_DlgMonsterDetail.m_bShow)
		m_DlgMonster.m_DlgMonsterDetail.m_ImgCrown.AddImageEffect ( pInfo->setStr[1].c_str (), true, true ) ;
	else if (m_DlgMonster.m_DlgMonsterDetail2.m_bShow)
		m_DlgMonster.m_DlgMonsterDetail2.m_ImgCrown.AddImageEffect ( pInfo->setStr[1].c_str (), true, true ) ;
}

void CDlgMain::OpenMonsterImpDlg(int nMode)
{
	if(!m_DlgMonsterImprove.m_bShow)
	{
		CDlgMain::CloseCurDlg(0, 0);
		m_uCurLDlgID = MAI_DLG_MONSTERIMPROVE;
		m_DlgMonsterImprove.EnableWindow(true);
		m_DlgMonsterImprove.SetDlgMode(nMode);
		if (!m_DlgMonster.m_bShow)
		{
			CDlgMain::CloseCurDlg(2, 0);
			m_uCurRDlgID = MAI_DLG_MONSTER;
			CDlgMain::OnMainMonster();
		}
		if ( !m_DlgMpcGoods.m_bShow )
		{
			if (m_DlgGroupInfo.m_MenuGroup.m_bShow)
			{
				m_DlgGroupInfo.m_MenuGroup.EnableWindow(false);
			}
			m_DlgMpcGoods.EnableWindow() ;
		}
	}
}

void CDlgMain::OpenAddAucItemDlg(OBJID idNpc)
{
	if (!m_DlgAddAucItem.m_bShow && idNpc)
	{
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_ADDAUCITEM;
		m_DlgAddAucItem.EnableWindow(true);
		m_DlgAddAucItem.SetAuctionNpcId(idNpc);
		if (!m_DlgMpcGoods.m_bShow)
		{
			m_DlgMpcGoods.EnableWindow();
		}
	}
}

void CDlgMain::OpenBidAuctionDlg(OBJID idNpc)
{
	if (!m_DlgBidAuction.m_bShow)
	{
		if (!idNpc)
			return ;
		if ( g_objGameMap.GetType () & 0x100000 )
		{
			::PostCmd ( 0x4AD, 161656 ) ;
			return ;
		}
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_AUCTION;
		m_DlgBidAuction.EnableWindow(true);
		m_DlgBidAuction.SetAuctionNpcId(idNpc);
		return ;
	}
	m_DlgBidAuction.EnableWindow(false);
}

void CDlgMain::OpenAucPackage(OBJID idNpc, BOOL bForce)
{
	if (!m_DlgAucPackage.m_bShow)
	{
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_AUCPACKAGE;
		m_DlgAucPackage.EnableWindow(true);
		m_DlgAucPackage.SetAuctionNpcId(idNpc, bForce);
		if (!m_DlgMpcGoods.m_bShow)
		{
			m_DlgMpcGoods.EnableWindow();
		}
	}
}

void CDlgMain::OpenIdentifyDlg(int nType)
{
	if (!m_DlgIdentify.m_bShow)
	{
		CDlgMain::CloseCurDlg(0, 0);
		CDlgMain::CloseCurDlg(1, 0);
		m_uCurMDlgID = MAI_DLG_IDENTIFY;
		m_DlgIdentify.SetType(nType);
		if (!m_DlgMpcGoods.m_bShow)
		{
			m_DlgMpcGoods.EnableWindow();
		}
	}
}

void CDlgMain::OnMainEquip()
{
	if(!m_DlgQuery.m_bShow)
	{
		CDlgMain::CloseCurDlg(1, 0);
		CDlgMain::CloseCurDlg(2, 0);
		CDlgMain::GetParent()->PostMessage(WM_MY_MESSAGE,MAI_DLGTASK_CLOSE);
		m_uCurRDlgID = MAI_DLG_QUERY;
		m_DlgQuery.PopupCurChk();
		m_DlgQuery.m_ChkEquip.SetCheckValue(1);
		m_DlgQuery.m_btCurChildDlgID = 0;
		m_DlgQuery.EnableWindow(true);
	}
	else
	{
		if(m_DlgQuery.m_btCurChildDlgID != 0)
		{
			m_DlgQuery.PopupCurChk();
			m_DlgQuery.HideCurDlg(m_DlgQuery.m_btCurChildDlgID);
			m_DlgQuery.m_btCurChildDlgID = 0;
			m_DlgQuery.m_ChkEquip.SetCheckValue(1);
			m_DlgQuery.ShowCurDlg(0);
		}
		else if (m_DlgQuery.m_btCurChildDlgID == 0)
		{
			m_DlgQuery.EnableWindow(false);
			m_uCurRDlgID = -1;
		}
	}
}

void CDlgMain::OnMainTask()
{
	if ( m_dwData14777C == 1 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 130006 ) ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	if ( m_DlgTaskLog.m_bShow )
	{
		if ( m_DlgTaskInfo.m_bShow )
			m_DlgTaskInfo.EnableWindow ( false ) ;
		m_DlgTaskLog.EnableWindow ( false ) ;
		return ;
	}
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_uCurLDlgID = MAI_DLG_TASKLOG ;
	m_DlgTaskLog.EnableWindow ( true ) ;
	if ( m_DlgTaskLog.m_btNewTask )
		m_DlgTaskLog.m_btNewTask = 0 ;
	m_TaskBtn.SetCheck ( true ) ;
}

void CDlgMain::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
	if ( !m_bExpTip )
	{
		if ( m_rcExpTip.PtInRect ( point ) )
		{
			CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_MSGDLG_STATIC, 7 ) ;
			m_bExpTip = true ;
		}
	}
	else
	{
		if ( !m_rcExpTip.PtInRect ( point ) )
		{
			m_bExpTip = false ;
			CDlgMain::GetParent()->PostMessage( WM_MY_MESSAGE, MAI_MSGDLG_HIDE, 0 ) ;
		}
	}
}

void CDlgMain::OpenNpcHair(OBJID idNpc)
{
	if ( idNpc == 0 || m_DlgNpcHair.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_uCurLDlgID = MAI_DLG_NPCHAIR ;
	m_DlgNpcHair.EnableWindow ( true ) ;
	if ( m_DlgNpcHair.OpenHairShop ( idNpc ) == 1 )
		m_DlgNpcHair.InitHair ( g_objHero.GetSex () ) ;
}

void CDlgMain::OpenSpecialRepair(DWORD dwData, OBJID idNpc)
{
	if ( m_DlgSpecialRepair.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_SPECIALREPAIR ;
	m_DlgSpecialRepair.EnableWindow ( true ) ;
	m_DlgSpecialRepair.m_idNpc = idNpc ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow () ;
}

void CDlgMain::OpenMarketRepair(DWORD dwData, DWORD dwRepair)
{
	if ( m_DlgMarketRepair.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_MARKETREPAIR ;
	m_DlgMarketRepair.EnableWindow ( true ) ;
	m_DlgMarketRepair.SetRepairData ( dwRepair ) ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow () ;
}

void CDlgMain::OpenMonsterScore(BOOL bFree)
{
	if ( m_DlgMonsterScore.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgMonsterScore.OpenScore ( bFree ) ;
	if ( !m_DlgMonster.IsWindowEnabled () )
		CDlgMain::OnMainMonster () ;
	m_uCurMDlgID = MAI_DLG_SCORE ;
}

void CDlgMain::OpenMonsterScoreQuality(OBJID idMonster)
{
	if ( m_DlgMonsterScoreQuality.m_bShow )
		return ;
	BOOL bDlg481Show = m_DlgHatchBatch.m_bShow ;
	if ( !bDlg481Show )
		CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgMonsterScoreQuality.EnableWindow ( true ) ;
	m_uCurMDlgID = MAI_DLG_SCOREQUALITY ;
	if ( idMonster != 0 )
	{
		m_DlgMonsterScoreQuality.SetMonster ( idMonster, 3, 0 ) ;
		return ;
	}
	m_DlgMonsterScoreQuality.SetMonster ( m_DlgMonsterScore.m_idMonster, m_DlgMonsterScore.m_nSource, m_DlgMonsterScore.m_nIndex ) ;
}

void CDlgMain::OpenMonsterDetail(int nIndex)
{
	if ( m_DlgMonster.m_bShow )
	{
		if ( m_DlgMonster.GetCurMonster () == nIndex )
			m_DlgMonster.EnableWindow ( false ) ;
		else
			m_DlgMonster.SetCurMonster ( nIndex ) ;
		return ;
	}
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgMonster.SetListType ( 0 ) ;
	m_DlgMonster.m_btMode = 2 ;
	m_DlgMonster.SetCurMonsterIndex ( nIndex ) ;
	m_DlgMonster.EnableWindow ( true ) ;
	m_uCurRDlgID = MAI_DLG_MONSTER ;
}

void CDlgMain::OpenOfflineExercise(int nExeTime, int nBlessTime, BOOL bFlag)
{
	m_DlgOfflineExercise.OpenExercise ( nExeTime, nBlessTime, bFlag ) ;
	if ( m_DlgVipShop.m_bShow )
		m_DlgVipShop.EnableWindow ( false ) ;
}

void CDlgMain::OpenSetupMonster()
{
	CDlgMain::OnMainSetup () ;
	m_DlgSetup.OnSetupBtnMonster () ;
}

void CDlgMain::OpenSetupBlackName(const char* pszName)
{
	CDlgMain::OnMainSetup () ;
	m_DlgSetup.OnSetupBtnOther () ;
	m_DlgSetup.m_DlgSChat.SetBlackNameEdit ( pszName, 1 ) ;
}

void CDlgMain::OpenInvest(int nType)
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_uCurMDlgID = MAI_DLG_INVEST ;
	m_DlgInvest.SetType ( nType ) ;
}

void CDlgMain::OpenInvestMoney(int nType)
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_uCurMDlgID = MAI_DLG_INVESTMONEY ;
	m_DlgInvestMoney.SetType ( nType ) ;
}

void CDlgMain::OpenBoothInfo()
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgBoothInfo.UpdateInfo () ;
	m_uCurMDlgID = MAI_DLG_BOOTHINFO ;
}

void CDlgMain::OpenDlg510()
{
	if ( m_DlgNobilityDonate.m_bShow )
		return ;
	g_objHero.QueryNobility ()->SendMsgNameA5 () ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_uCurMDlgID = MAI_DLG_510 ;
	m_DlgNobilityDonate.EnableWindow ( true ) ;
	m_DlgNobilityDonate.Refresh () ;
}

void CDlgMain::OpenDlg513()
{
	if ( m_DlgShopChoose.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgShopChoose.EnableWindow ( true ) ;
	m_uCurMDlgID = MAI_DLG_513 ;
}

void CDlgMain::OpenDlg512()
{
	if ( m_DlgNobilityList.m_bShow )
		return ;
	g_objHero.QueryNobility ()->SendMsgNameA5 () ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgNobilityList.EnableWindow ( true ) ;
	m_uCurMDlgID = MAI_DLG_512 ;
	m_DlgNobilityList.Refresh () ;
}

void CDlgMain::OpenBoothPurchase()
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgBoothPurchase.UpdateInfo () ;
	m_uCurMDlgID = MAI_DLG_BOOTHPURCHASE ;
}

void CDlgMain::OpenBoothMoney(DWORD dwData)
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_DlgBoothMoney.ResetMoney ( dwData ) ;
	m_uCurMDlgID = MAI_DLG_BOOTHMONEY ;
}

void CDlgMain::OpenSellToken()
{
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_DlgSellToken.Open () ;
	m_uCurLDlgID = MAI_DLG_SELLTOKEN ;
	if ( !m_DlgMpcGoods.m_bShow )
		m_DlgMpcGoods.EnableWindow () ;
	if ( !m_DlgMonster.IsWindowEnabled () )
		CDlgMain::OnMainMonster () ;
}

void CDlgMain::OpenGetAward()
{
	if ( m_DlgGetAward.m_bShow )
		return ;
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_DlgGetAward.EnableWindow ( true ) ;
	if ( !m_DlgMonster.IsWindowEnabled () )
		CDlgMain::OnMainMonster () ;
	m_uCurLDlgID = MAI_DLG_GETAWARD ;
}

void CDlgMain::OpenPigeonQueue2(BYTE btAdNo, int nMode)
{
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	m_DlgPigeonQueue2.EnableWindow ( true ) ;
	m_DlgPigeonQueue2.m_btAdNo = btAdNo ;
	CRect rect ;
	m_DlgPigeonQueue2.GetDlgRect ( rect ) ;
	m_DlgPigeonQueue2.MoveWindow ( 0, 160, rect.Width (), rect.Height (), false ) ;
	m_uCurLDlgID = MAI_DLG_PIGEONQUEUE2 ;
	if ( nMode == 1 )
	{
		m_DlgPigeonQueue2.m_ChkMyAd.SetCheckValue ( 1 ) ;
		m_DlgPigeonQueue2.OnChkMyAd () ;
	}
	else if ( nMode == 2 )
	{
		m_DlgPigeonQueue2.m_ChkAdQueue.SetCheckValue ( 1 ) ;
		m_DlgPigeonQueue2.OnChkAdQueue () ;
	}
}

void CDlgMain::ShowPigeonQueue3()
{
	if ( m_DlgPigeonQueue2.m_bShow )
	{
		m_DlgPigeonQueue3.EnableWindow ( true ) ;
		CRect rcQueue2, rcQueue3 ;
		m_DlgPigeonQueue2.GetDlgRect ( rcQueue2 ) ;
		m_DlgPigeonQueue3.GetDlgRect ( rcQueue3 ) ;
		m_DlgPigeonQueue3.MoveWindow ( rcQueue2.Width (), 160, rcQueue3.Width (), rcQueue3.Height (), false ) ;
	}
}

void CDlgMain::OnMainBook()
{
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	BOOL bConfirmData37CC30 = gpDlgShell->m_DlgConfirm.m_dwData0E8 ;
	if ( bConfirmData37CC30 && ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) )
		return ;
	BOOL bDlg464Show = m_DlgEudBook.m_bShow ;
	if ( !bDlg464Show )
	{
		CDlgMain::CloseCurDlg ( 0, 0 ) ;
		CDlgMain::CloseCurDlg ( 1, 0 ) ;
		if ( m_DlgMpcGoods.m_bShow )
			m_DlgMpcGoods.EnableWindow ( false ) ;
		m_uCurMDlgID = MAI_DLG_464 ;
		m_DlgEudBook.Open () ;
		m_BookBtn.SetCheck ( true ) ;
		CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, MAI_TASK_FORCECLOSE, 0 ) ;
	}
	else
	{
		m_uCurMDlgID = -1 ;
		m_DlgEudBook.EnableWindow ( false ) ;
	}
}

void CDlgMain::OpenDlg470(DWORD dwData)
{
	if ( m_DlgKnightage.m_bShow )
		m_DlgKnightage.EnableWindow ( false ) ;
	m_DlgPotencyRank.SetData ( dwData ) ;
	m_uCurMDlgID = MAI_DLG_470 ;
}

void CDlgMain::ShowQuickBarCoolDown()
{
	if ( m_btRightPage != 0 )
		return ;
	CMyGrid* pGrid = &m_RightBox0 ;
	if ( pGrid == NULL )
		return ;
	for ( DWORD i = 0; i < m_deqQUse.size (); i++ )
	{
		QUseInfo* pInfo = m_deqQUse[i] ;
		if ( pInfo == NULL )
			continue ;
		int nLow = m_btRightPage * g_nQUseAmount + 1 ;
		int nHigh = ( m_btRightPage + 1 ) * g_nQUseAmount + 1 ;
		if ( pInfo->nPos < nLow || pInfo->nPos >= nHigh )
			continue ;
		int nCell = pInfo->nPos - m_btRightPage * g_nQUseAmount - 1 ;
		CMagic* pMagic = g_objHero.GetMagic ( pInfo->nCell ) ;
		if ( pMagic == NULL || !pMagic->IsCountDown () )
			continue ;
		pGrid->AddCoolEffect ( 1, nCell + 1, "cooldown" ) ;
		pGrid->SetCoolDown ( 1, nCell + 1, true, pMagic->GetCountDownBegin (), pMagic->GetCountDown () ) ;
	}
}

void CDlgMain::ShowQuickBarSortCoolDown(DWORD dwActionSort, BOOL bClear)
{
	std::vector<DWORD> setMagicType ;
	g_objHero.GetMagicTypeBySort ( dwActionSort, setMagicType ) ;
	if ( m_btRightPage != 0 )
		return ;
	CMyGrid* pGrid = &m_RightBox0 ;
	if ( pGrid == NULL )
		return ;
	for ( DWORD i = 0; i < m_deqQUse.size (); i++ )
	{
		QUseInfo* pInfo = m_deqQUse[i] ;
		if ( pInfo == NULL )
			continue ;
		int nLow = m_btRightPage * g_nQUseAmount + 1 ;
		int nHigh = ( m_btRightPage + 1 ) * g_nQUseAmount + 1 ;
		if ( pInfo->nPos < nLow || pInfo->nPos >= nHigh )
			continue ;
		int nCell = pInfo->nPos - m_btRightPage * g_nQUseAmount - 1 ;
		std::vector<DWORD>::iterator it = setMagicType.begin () ;
		for ( ; it != setMagicType.end (); it++ )
		{
			if ( *it == ( DWORD )pInfo->nCell )
				break ;
		}
		if ( it == setMagicType.end () )
			continue ;
		CMagic* pMagic = g_objHero.GetMagic ( pInfo->nCell ) ;
		if ( bClear )
		{
			if ( pMagic != NULL )
				m_RightBox0.DelIconEffect ( 1, nCell + 1, "cooldown", true ) ;
			continue ;
		}
		if ( pMagic == NULL || !pMagic->IsCountDown () )
			continue ;
		if ( pInfo->nCell == 2011 && g_objGameMap.IsRegionFlag80 () )
			continue ;
		pGrid->AddCoolEffect ( 1, nCell + 1, "cooldown" ) ;
		pGrid->SetCoolDown ( 1, nCell + 1, true, pMagic->GetCountDownBegin (), pMagic->GetCountDown () ) ;
	}
}

void CDlgMain::ShowTalentCoolDown(OBJID idPet, DWORD idTalent)
{
	if ( g_objHero.GetPet ( idPet, 0 ) == NULL )
		return ;
	if ( RoleDataQuery ()->GetTalentInfo ( idTalent ) == NULL )
		return ;
	if ( m_btRightPage != 0 )
		return ;
	CMyGrid* pGrid = &m_RightBox0 ;
	if ( pGrid == NULL )
		return ;
	for ( DWORD i = 0; i < m_deqQUse.size (); i++ )
	{
		QUseInfo* pInfo = m_deqQUse[i] ;
		if ( pInfo == NULL )
			continue ;
		if ( pInfo->nPos <= m_btRightPage * g_nQUseAmount || pInfo->nPos > ( m_btRightPage + 1 ) * g_nQUseAmount )
			continue ;
		int nCell = pInfo->nPos - m_btRightPage * g_nQUseAmount - 1 ;
		if ( pInfo->dwType != 5 )
			continue ;
		CPet* pPet = g_objHero.GetPetByItem ( pInfo->dwData, 0 ) ;
		if ( pPet != NULL && pPet->GetID () != idPet )
			continue ;
		if ( ( DWORD )pInfo->nCell != idTalent )
			continue ;
		pGrid->AddIconEffect ( 1, nCell + 1, "cooldowned" ) ;
	}
}

void CDlgMain::ToggleDlg477()
{
	BOOL bDlg477Show = m_DlgPathFind.m_bShow ;
	if ( bDlg477Show )
	{
		m_DlgPathFind.EnableWindow ( false ) ;
		return ;
	}
	if ( m_DlgBoothTarget.m_bShow )
	{
		m_DlgBoothTarget.EnableWindow ( false ) ;
	}
	m_DlgPathFind.EnableWindow ( true ) ;
}

void CDlgMain::ToggleDlg606()
{
	if ( m_DlgBoothTarget.m_bShow )
	{
		m_DlgBoothTarget.EnableWindow ( false ) ;
		return ;
	}
	BOOL bDlg477Show = m_DlgPathFind.m_bShow ;
	if ( bDlg477Show )
	{
		m_DlgPathFind.EnableWindow ( false ) ;
	}
	m_DlgBoothTarget.EnableWindow ( true ) ;
}

void CDlgMain::OpenDlg483(OBJID idNpc, int nType)
{
	BOOL bDlg483Show = m_DlgTrusteeship.m_bShow ;
	if ( bDlg483Show )
	{
		m_DlgTrusteeship.EnableWindow ( false ) ;
		return ;
	}
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurLDlgID = MAI_DLG_483 ;
	m_DlgTrusteeship.EnableWindow ( true ) ; m_DlgTrusteeship.Open ( idNpc, nType ) ;
}

void CDlgMain::OpenDlg485(DWORD dwData)
{
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurLDlgID = MAI_DLG_485 ;
	m_uCurMDlgID = MAI_DLG_485 ;
	if ( m_DlgHawk.m_bShow )
		m_DlgHawk.EnableWindow ( false ) ;
	BOOL bDlg467Show = m_DlgEudSell.m_bShow ;
	if ( bDlg467Show )
	{
		m_DlgEudSell.EnableWindow ( false ) ;
	}
	if ( m_DlgMonsterDrop.m_bShow )
		m_DlgMonsterDrop.EnableWindow ( false ) ;
	if ( m_DlgMonsterDropStar.m_bShow )
		m_DlgMonsterDropStar.EnableWindow ( false ) ;
	m_DlgPetAnima.EnableWindow ( true ) ;
	m_DlgPetAnima.m_nMode = dwData ;
	m_DlgPetAnima.Refresh () ;
}

void CDlgMain::OpenDlg501(DWORD dwData1, DWORD dwData2)
{
	CDlgMain::CloseCurDlg ( 0, 0 ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	CDlgMain::CloseCurDlg ( 2, 0 ) ;
	m_uCurMDlgID = MAI_DLG_501 ;
	m_DlgFamilyWar.EnableWindow ( true ) ; m_DlgFamilyWar.SetWarInfo ( dwData1, dwData2 ) ;
}

void CDlgMain::OpenDlg599()
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_599 ;
	m_DlgNewsChannel.EnableWindow ( true ) ;
}

void CDlgMain::OpenDlg598()
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_598 ;
	m_DlgNewsList.EnableWindow ( true ) ;
}

void CDlgMain::OpenDlg597(DWORD dwData)
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_597 ;
	m_DlgBoothReckon.Open ( dwData ) ;
}

void CDlgMain::OpenMonsterDlg486()
{
	if ( !m_DlgMonster.m_bShow )
		CDlgMain::OnMainMonster () ;
	CDlgMain::OpenDlg486 ( 0 ) ;
}

void CDlgMain::ShowDlg640()
{
	m_DlgGetMagicStone.EnableWindow ( true ) ;
}

void CDlgMain::OpenDlg644()
{
	m_DlgFriendShare.EnableWindow ( true ) ;
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_644 ;
}

void CDlgMain::OpenDlg646(DWORD dwData)
{
	CDlgMain::CloseCurDlg ( 1, 0 ) ;
	m_uCurMDlgID = MAI_DLG_646 ;
	m_DlgTeleportList.Open ( dwData ) ;
}

void CDlgMain::SaveQuickBarRight()
{
	std::string strRecord ;
	for ( DWORD i = 0; i < m_deqQUse.size (); i++ )
	{
		if ( m_deqQUse[i] == NULL )
			continue ;
		QUseInfo* pInfo = m_deqQUse[i] ;
		if ( pInfo == NULL || pInfo->nCell == 0 )
			continue ;
		if ( pInfo->nPos > g_nQUseAmount )
			continue ;
		CombieSkillInfo* pCombie = NULL ;
		if ( pInfo->dwType == 1 )
		{
			pCombie = g_objHero.GetCombieSkill ( pInfo->nCell ) ;
			if ( pCombie == NULL )
				continue ;
		}
		char szRecord[256] ;
		sprintf ( szRecord, "%d|%d|%d|%d|%d", pInfo->nPageCell, pInfo->nPos,
				  pInfo->dwType == 1 ? pCombie->dwIndex : pInfo->nCell, pInfo->dwType == 1 ? 1 : pInfo->dwType, pInfo->dwData ) ;
		if ( strRecord.length () != 0 )
			strRecord += "-" ;
		strRecord += szRecord ;
	}
	FeatureHubQuery ()->SendNameD7 ( 2, strRecord.c_str () ) ;
}

void CDlgMain::SaveQuickBarLeft()
{
	std::string strRecord ;
	for ( int i = 1; i <= 5; i++ )
	{
		if ( !m_LeftBox0.GetGridAble ( CPoint ( i, 1 ) ) )
			continue ;
		if ( m_LeftBox0.GetIconType ( i - 1 ) != ICON_TYPE_QUSE )
			continue ;
		char szRecord[256] ;
		sprintf ( szRecord, "%d|%d|%d", i, m_LeftBox0.GetIconTypeID ( i - 1 ), m_LeftBox0.GetIconRealID ( i - 1 ) ) ;
		if ( strRecord.length () != 0 )
			strRecord += "-" ;
		strRecord += szRecord ;
	}
	FeatureHubQuery ()->SendNameD7 ( 1, strRecord.c_str () ) ;
}

void CDlgMain::LoadQuickBar()
{
	const char* pszRecord = FeatureHubQuery ()->GetStr6C ( 2 ) ;
	m_RightBox0.RemoveIcon ( 0, 0, true ) ;
	if ( strlen ( pszRecord ) != 0 )
	{
		std::vector<std::string> setRecord ;
		StringSplit ( pszRecord, setRecord, '-' ) ;
		for ( DWORD i = 0; i < setRecord.size (); i++ )
		{
			QUseInfo* pInfo = new QUseInfo ;
			pInfo->nPos = 0 ;
			pInfo->dwType = 0 ;
			pInfo->dwData = 0 ;
			pInfo->nCell = 0 ;
			pInfo->nPageCell = 0 ;
			if ( sscanf ( setRecord[i].c_str (), "%d|%d|%d|%d|%d", &pInfo->nPageCell, &pInfo->nPos, &pInfo->nCell, &pInfo->dwType, &pInfo->dwData ) != 5 )
				continue ;
			BOOL bRefused = FALSE ;
			BYTE btIconType = 2 ;
			DWORD dwKind = pInfo->dwType ;
			if ( dwKind / 100 != 0 )
				pInfo->dwData = dwKind / 100 ;
			pInfo->dwType = dwKind % 100 ;
			if ( pInfo->dwType == 3 )
			{
				CPet* pPet = g_objHero.GetPetByItem ( pInfo->dwData, 0 ) ;
				if ( pPet == NULL || pPet->GetMagic ( pInfo->nCell ) == NULL )
					bRefused = TRUE ;
			}
			else if ( pInfo->dwType == 5 )
			{
				btIconType = 0x0C ;
				if ( RoleDataQuery ()->GetTalentInfo ( pInfo->nCell ) == NULL )
					bRefused = TRUE ;
				else if ( g_objHero.GetPetByItem ( pInfo->dwData, 0 ) == NULL )
					bRefused = TRUE ;
				else
				{
					CItem* pItem = g_objHero.GetItem ( pInfo->dwData, true ) ;
					if ( pItem == NULL )
						bRefused = TRUE ;
					else
					{
						DWORD dwSlot[5] ;
						dwSlot[0] = pItem->GetMagic1 () ;
						dwSlot[1] = pItem->GetMagic2 () ;
						dwSlot[2] = pItem->GetMagic3 () ;
						dwSlot[3] = pItem->GetData2B4 () ;
						dwSlot[4] = pItem->GetData2B5 () ;
						int k = 0 ;
						for ( ; k < 5; k++ )
						{
							if ( dwSlot[k] == ( DWORD )pInfo->nCell )
								break ;
						}
						if ( k >= 5 )
							bRefused = TRUE ;
					}
				}
			}
			else if ( pInfo->dwType == 6 )
				btIconType = 3 ;
			if ( !bRefused && ( pInfo->nPos - 1 ) / g_nQUseAmount != 0 )
				bRefused = TRUE ;
			if ( !bRefused )
			{
				m_RightBox0.InsertIcon ( 1, pInfo->nPageCell + 1, pInfo->nCell, pInfo->nPos, btIconType, false ) ;
				if ( pInfo->dwType == 1 )
				{
					CombieSkillInfo* pCombie = g_objHero.GetCombieSkillByIndex ( pInfo->nCell - 1 ) ;
					if ( pCombie == NULL )
						bRefused = TRUE ;
					else
						pInfo->nCell = pCombie->idSkill ;
				}
			}
			if ( !bRefused )
			{
				BOOL bFound = FALSE ;
				for ( DWORD j = 0; j < m_deqQUse.size (); j++ )
				{
					QUseInfo* pOld = m_deqQUse[j] ;
					if ( pOld != NULL && pOld->nPos == pInfo->nPos )
						bFound = TRUE ;
				}
				if ( !bFound )
				{
					m_deqQUse.push_back ( pInfo ) ;
					continue ;
				}
			}
			delete pInfo ;
		}
	}
	pszRecord = FeatureHubQuery ()->GetStr6C ( 1 ) ;
	m_LeftBox0.RemoveIcon ( 0, 0, true ) ;
	if ( strlen ( pszRecord ) == 0 )
		return ;
	std::vector<std::string> setRecord ;
	StringSplit ( pszRecord, setRecord, '-' ) ;
	for ( DWORD i = 0; i < setRecord.size (); i++ )
	{
		int nCell = 0, idType = 0, idItem = 0 ;
		if ( sscanf ( setRecord[i].c_str (), "%d|%d|%d", &nCell, &idType, &idItem ) != 3 )
			continue ;
		for ( int k = 0; k < g_objHero.GetItemAmount ( PACKAGE_BAG ); k++ )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( k, PACKAGE_BAG ) ;
			if ( pItem == NULL || ( int )pItem->GetTypeID () != idType || ( int )pItem->GetID () != idItem )
				continue ;
			m_LeftBox0.InsertIcon ( 1, nCell, idType, 0, ICON_TYPE_QUSE, true ) ;
			m_LeftBox0.SetIconRealID ( nCell - 1, idItem ) ;
		}
	}
}

void CDlgMain::SaveQuickBarTimed()
{
	if ( TimeGet () - m_dwData36DF60 <= 300000 )
		return ;
	if ( m_dwData36DF58 != 0 )
	{
		m_dwData36DF58 = 0 ;
		CDlgMain::SaveQuickBar () ;
		m_dwData36DF60 = TimeGet () ;
	}
	if ( m_dwData36DF5C != 0 )
	{
		m_dwData36DF5C = 0 ;
		CDlgMain::SaveQuickBarLeft () ;
		m_dwData36DF60 = TimeGet () ;
	}
}

void CDlgMain::SaveQuickBar()
{
	CDlgMain::SaveQuickBarLeft () ;
	CDlgMain::SaveQuickBarRight () ;
}

void CDlgMain::OnBtnSale()
{
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	CDlgMain::OpenBidAuctionDlg ( 1 ) ;
}

void CDlgMain::OnBtnBooth()
{
	if ( gpDlgShell == NULL )
		return ;
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	if ( g_objGameMap.GetType () & 0x100000 )
	{
		::PostCmd ( 0x4AD, 161655 ) ;
		return ;
	}
	if ( m_DlgBoothAdBar.m_bShow )
	{
		if ( m_DlgBoothAdBar.GetHeight () >= 100 )
		{
			m_DlgBoothAdBar.CloseBar () ;
			if ( gpDlgShell->m_pDlgMindCompete && gpDlgShell->m_pDlgMindCompete->GetHeight () > 0 )
				gpDlgShell->m_pDlgMindCompete->SetMini ( false ) ;
		}
		return ;
	}
	BYTE btBoothItem = 0 ;
	if ( gpDlgShell->m_pDlgMindCompete && gpDlgShell->m_pDlgMindCompete->GetHeight () > 0 )
	{
		gpDlgShell->m_pDlgMindCompete->SetMini ( true ) ;
		btBoothItem = 1 ;
	}
	CDlgMain::ClearItemAction73 ( btBoothItem ) ;
	if ( btBoothItem )
	{
		m_DlgBoothAdBar.SetMyBoothEnable ( true ) ;
		gpDlgShell->m_pDlgMindCompete->ShowWindow ( 0 ) ;
		gpDlgShell->m_pDlgMindCompete->EnableWindow ( 0 ) ;
	}
	else
	{
		m_DlgBoothAdBar.SetMyBoothEnable ( false ) ;
	}
	g_objHero.m_objEffect.Add ( "longdistance_shop+Screen", 0, 0, 0, 0 ) ;
}

void CDlgMain::OnBtnTeacherWin()
{
	if ( m_DlgTutor.m_bShow )
	{
		CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, MAI_TEACHER_WIN, -1 ) ;
		return ;
	}
	if ( m_DlgItemLockTip.m_bShow )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161466 ) ) ;
		return ;
	}
	FeatureHubQuery ()->Send1032_6B () ;
	FeatureHubQuery ()->SendDataArrayD9 () ;
	CDlgMain::GetParent()->PostMessage ( WM_MY_MESSAGE, MAI_TEACHER_WIN, 0 ) ;
}

void CDlgMain::OnBtnBattle()
{
	CDlgMain::OpenRolePotency ( !m_DlgQueryRolePotency.m_bShow, 1 ) ;
}

void CDlgMain::ShowBattlePower(int nPower)
{
	int nX = atoi ( GameDataSetQuery()->GetStr ( 127901 ) ) ;
	int nY = atoi ( GameDataSetQuery()->GetStr ( 127902 ) ) ;
	int nWidth = atoi ( GameDataSetQuery()->GetStr ( 127903 ) ) ;
	int nStep = atoi ( GameDataSetQuery()->GetStr ( 127904 ) ) ;
	if ( nX == 0 )
		nX = 500 ;
	if ( nY == 0 )
		nY = 720 ;
	if ( nWidth == 0 )
		nWidth = 120 ;
	if ( nStep == 0 )
		nStep = 18 ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "BattlePower", EXIGENCE_IMMEDIATE ) ;
	if ( pAni == NULL )
		return ;
	char szPower[16] = "" ;
	_itoa ( nPower, szPower, 10 ) ;
	int nLen = strlen ( szPower ) ;
	nX += ( nWidth - nLen * nStep ) / 2 ;
	for ( int i = 0; i < nLen; i++ )
	{
		int nDigit = szPower[i] - '0' ;
		if ( nDigit >= 0 && nDigit < 10 )
		{
			pAni->Show ( nDigit, nX, nY, 0, 0 ) ;
			nX += nStep ;
		}
	}
}

void CDlgMain::SetPowerChange(BYTE btUp, int nValue)
{
	m_objEffect37A3D0.Clear () ;
	for ( int i = 0; i < 5; i++ )
		m_objEffect37A3E4[i].Clear () ;
	m_objEffect37A3D0.Add ( btUp ? "PowerUp" : "PowerDown", 0, 0, 0, 0 ) ;
	char szValue[16] = "" ;
	_itoa ( nValue, szValue, 10 ) ;
	int nLen = strlen ( szValue ) ;
	if ( nLen > 4 )
		return ;
	m_dwData37A450 = nLen ;
	m_objEffect37A3E4[0].Add ( btUp ? "PowerUpP" : "PowerDownM", 0, 0, 0, 0 ) ;
	for ( int nDigitPos = 1; nDigitPos <= nLen; nDigitPos++ )
	{
		char szEffect[256] = "" ;
		int nDigit = szValue[nDigitPos - 1] - '0' ;
		if ( nDigit >= 0 && nDigit < 10 )
			sprintf ( szEffect, btUp ? "PowerUp%d" : "PowerDown%d", nDigit ) ;
		m_objEffect37A3E4[nDigitPos].Add ( szEffect, 0, 0, 0, 0 ) ;
	}
	m_dwData37A448 = TimeGet () ;
}

void CDlgMain::ShowPowerChange()
{
	if ( ( int )m_dwData37A450 > 4 )
		return ;
	CRect rect ;
	::GetWindowRect ( m_BtnData36E4B0.m_hWnd, rect ) ;
	CDlgMain::ScreenToClient ( rect ) ;
	int nY = m_Pnt.y + rect.top ;
	int nX = m_Pnt.x + rect.left ;
	CMyPos posBg ;
	FeatureHubQuery ()->GetBgPos ( &posBg, nX, nY ) ;
	m_objEffect37A3D0.Show ( posBg.x, posBg.y, NULL ) ;
	m_objEffect37A3D0.Process () ;
	int nWidth = rect.Width () ;
	int nStep = atoi ( GameDataSetQuery()->GetStr ( 127905 ) ) ;
	if ( nStep == 0 )
		nStep = 18 ;
	nX += ( nWidth - ( ( int )m_dwData37A450 + 1 ) * nStep ) / 2 ;
	if ( ( int )m_dwData37A450 < 0 )
		return ;
	for ( int i = 0; i <= ( int )m_dwData37A450; i++ )
	{
		CMyPos pos ;
		FeatureHubQuery ()->GetBgPos ( &pos, nX, nY ) ;
		m_objEffect37A3E4[i].Show ( pos.x, pos.y, NULL ) ;
		m_objEffect37A3E4[i].Process () ;
		nX += nStep ;
	}
}

void CDlgMain::ShowEffect37A454()
{
	CRect rect ;
	::GetWindowRect ( m_BtnData36DF68.m_hWnd, rect ) ;
	CDlgMain::ScreenToClient ( rect ) ;
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( rect.left, rect.top, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_objEffect37A454.Process () ;
	m_objEffect37A454.Show ( nBgX, nBgY, NULL ) ;
}

void CDlgMain::AddLotteryEffect()
{
	if ( !m_objEffect37A454.TestEffect ( "lottery_end2" ) )
		m_objEffect37A454.Add ( "lottery_end2", 0, 0, 0, 0 ) ;
}

void CDlgMain::SetHotKeyTips(int nIndex)
{
	CString strKey, strTip ;
	if ( nIndex == 0 || nIndex == 99 )
	{
		::GetHotkeyText ( 0, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10736 ), (LPCTSTR)strKey ) ;
		m_DlgQuery.m_ChkRole.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10741 ), (LPCTSTR)strKey ) ;
		m_QueryBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 1 || nIndex == 99 )
	{
		::GetHotkeyText ( 1, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10735 ), (LPCTSTR)strKey ) ;
		m_DlgQuery.m_ChkEquip.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 2 || nIndex == 99 )
	{
		::GetHotkeyText ( 2, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10742 ), (LPCTSTR)strKey ) ;
		m_GoodBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 3 || nIndex == 99 )
	{
		::GetHotkeyText ( 3, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10747 ), (LPCTSTR)strKey ) ;
		m_SetupBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 4 || nIndex == 99 )
	{
		::GetHotkeyText ( 4, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10740 ), (LPCTSTR)strKey ) ;
		m_DlgMipmap.m_BtnBigout.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 5 || nIndex == 99 )
	{
		::GetHotkeyText ( 5, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10748 ), (LPCTSTR)strKey ) ;
		m_FriendBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 6 || nIndex == 99 )
	{
		::GetHotkeyText ( 6, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10745 ), (LPCTSTR)strKey ) ;
		m_MagicBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10737 ), (LPCTSTR)strKey ) ;
		m_DlgQuery.m_ChkSkill.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 8 || nIndex == 99 )
	{
		::GetHotkeyText ( 8, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10746 ), (LPCTSTR)strKey ) ;
		m_FactionBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 9 || nIndex == 99 )
	{
		::GetHotkeyText ( 9, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10749 ), (LPCTSTR)strKey ) ;
		m_ChatBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 10 || nIndex == 99 )
	{
		::GetHotkeyText ( 10, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 10744 ), (LPCTSTR)strKey ) ;
		m_MonsterBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
	if ( nIndex == 11 || nIndex == 99 )
	{
		::GetHotkeyText ( 11, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery ()->GetStr ( 142015 ), (LPCTSTR)strKey ) ;
		m_BookBtn.SetTipShow ( ( char* )(LPCTSTR)strTip, 0xFFFFFF ) ;
	}
}

void CDlgMain::FlashGoodBtn(BOOL bFlash)
{
	if ( bFlash )
	{
		if ( !m_bBagFlash )
		{
			m_GoodBtn.AddEffect ( "PKamerce", true ) ;
			m_bBagFlash = TRUE ;
		}
	}
	else if ( m_bBagFlash )
	{
		m_bBagFlash = FALSE ;
		m_GoodBtn.m_objEffect.Clear () ;
	}
}

void CDlgMain::ShowGoodEffect()
{
	if ( !m_bBagFlash )
		return ;
	CRect rect ;
	::GetWindowRect ( m_GoodBtn.m_hWnd, rect ) ;
	CDlgMain::ScreenToClient ( rect ) ;
	int nWorldX, nWorldY, nBgX, nBgY ;
	g_objGameMap.Screen2World ( rect.Width () / 2 + m_Pnt.x + rect.left, rect.Height () / 2 + m_Pnt.y + rect.top, nWorldX, nWorldY ) ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_GoodBtn.ShowEffect ( m_GoodBtn.m_IntPnt.x - nBgX, m_GoodBtn.m_IntPnt.y - nBgY ) ;
}
