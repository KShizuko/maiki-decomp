#include "stdafx.h"
#include "myshell.h"
#include "DlgEnemy.h"

#include "Hero.h"
#include "Player.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "Friend.h"
#include "Enemy.h"
#include "SchoolMember.h"
#include "ContactPerson.h"
#include "FeatureHub.h"
#include "PotencyShare.h"
#include "MyGameDataImp.h"
#include "ND_Bitmap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"

extern CMyShellDlg* gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	ENY_ON_FRIEND_ADD		= 0x45 ;
const int	ENY_ON_FRIEND_CHAT		= 0x46 ;
const int	ENY_ON_FRIEND_LEAVE		= 0x47 ;
const int	ENY_ON_FRDSTATE_DEL		= 0x48 ;
const int	ENY_ON_MSGSEND_VIEW		= 0x56 ;
const int	ENY_ON_ENMSTATE_DEL		= 0x77 ;
const int	ENY_ON_TEACHER_REQUEST	= 0x92 ;
const int	ENY_ON_STUDENT_REQUEST	= 0x93 ;
const int	ENY_ON_SCHOOL_CONFIRM	= 0x96 ;
const int	ENY_MSG_BF				= 0xBF ;
const int	ENY_MSG_E5				= 0xE5 ;
const int	ENY_MSG_14F				= 0x14F ;
const int	ENY_MSG_1BB				= 0x1BB ;
const int	ENY_MSG_1BC				= 0x1BC ;
const int	ENY_MSG_260				= 0x260 ;
const int	ENY_MSG_261				= 0x261 ;
const int	ENY_MSG_263				= 0x263 ;
const int	ENY_MSG_26D				= 0x26D ;
const int	ENY_MSG_29B				= 0x29B ;

static void EnyPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgEnemy::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

static DWORD s_dwNameTipBlink = 0 ;

CDlgEnemy::CDlgEnemy(CWnd* pParent )
	: CMyDialog(CDlgEnemy::IDD, pParent)
{
	m_nCurrentQueryIndex = -1 ;
	m_iShowMode = 0;
	m_nTsStatus = 0;
	m_nSchoolOffset = 0 ;
	m_nCurPage = 0;
	m_nLastPage = 0;
	for (int i = 0; i < ENEMY_LIST_AMOUNT; i++)
	{
		m_bFlash[i] = 0;
		m_dwFlashTime[i] = 0;
		m_EnemyInfo[i].strName = "";
		m_EnemyInfo[i].nStatus = -1;
	}
	m_lstInfo.clear();
	m_strTalkName = "" ;
	m_bListTip = 0 ;
	m_bTrackMode = 0 ;
}


void CDlgEnemy::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1626, m_BtnPageUp2);
	DDX_Control(pDX, 1625, m_BtnPageDown2);
	DDX_Control(pDX, 1441, m_BtnContactFriend);
	DDX_Control(pDX, 1440, m_ContactListChk);
	DDX_Control(pDX, 1925, m_EnemyBtnClose2);
	DDX_Control(pDX, 1114, m_BtnHelp2);
	DDX_Control(pDX, 1439, m_SchoolmateListChk);
	DDX_Control(pDX, 1963, m_Sta7AB);
	DDX_Control(pDX, 1962, m_Sta7AA);
	DDX_Control(pDX, 1438, m_BtnRelation);
	DDX_Control(pDX, 1426, m_ImgTeacherFace);
	DDX_Control(pDX, 1525, m_Img5F5);
	DDX_Control(pDX, 1956, m_StaTeacherName);
	DDX_Control(pDX, 1961, m_StaTeacherInfo);
	DDX_Control(pDX, 1958, m_StaTeacherLevel);
	DDX_Control(pDX, 1957, m_Sta7A5);
	DDX_Control(pDX, 1960, m_StaTeacherData58);
	DDX_Control(pDX, 1959, m_Sta7A7);
	DDX_Control(pDX, 1505, m_BtnFellow);
	DDX_Control(pDX, 2553, m_StaListInfo);
	DDX_Control(pDX, 1437, m_BusinessListChk);
	DDX_Control(pDX, 1954, m_StaMessage);
	DDX_Control(pDX, 1436, m_BtnDetail);
	DDX_Control(pDX, 1621, m_StaPage);
	DDX_Control(pDX, 1624, m_BtnPageDown);
	DDX_Control(pDX, 1623, m_BtnPageUp);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, IDC_BTN_TEACHER, m_TeacherBtn);
	DDX_Control(pDX, IDC_BTN_DELSTUDENT, m_DelStuBtn);
	DDX_Control(pDX, IDC_ENEMY_BTN_TEACHER, m_TeacherListChk);
	DDX_Control(pDX, IDC_ENEMY_BTN_ENEMY, m_EnemyListChk);
	DDX_Control(pDX, IDC_ENEMY_BTN_FRIEND, m_FriendListChk);
	DDX_Control(pDX, IDC_ENEMY_BTN_ADD, m_AddBtn);
	DDX_Control(pDX, IDC_ENEMY_BTN_CLOSE, m_EnemyBtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1952, m_StaName[6]);
	DDX_Control(pDX, 1951, m_StaName[5]);
	DDX_Control(pDX, 1950, m_StaName[4]);
	DDX_Control(pDX, 1949, m_StaName[3]);
	DDX_Control(pDX, 1948, m_StaName[2]);
	DDX_Control(pDX, 1947, m_StaName[1]);
	DDX_Control(pDX, 1946, m_StaName[0]);
	DDX_Control(pDX, 1953, m_BtnMessage[6]);
	DDX_Control(pDX, 1186, m_BtnMessage[5]);
	DDX_Control(pDX, 1185, m_BtnMessage[4]);
	DDX_Control(pDX, 1184, m_BtnMessage[3]);
	DDX_Control(pDX, 1183, m_BtnMessage[2]);
	DDX_Control(pDX, 1182, m_BtnMessage[1]);
	DDX_Control(pDX, 1181, m_BtnMessage[0]);
	DDX_Control(pDX, 1955, m_ImgBusiness[6]);
	DDX_Control(pDX, 1192, m_ImgBusiness[5]);
	DDX_Control(pDX, 1191, m_ImgBusiness[4]);
	DDX_Control(pDX, 1190, m_ImgBusiness[3]);
	DDX_Control(pDX, 1189, m_ImgBusiness[2]);
	DDX_Control(pDX, 1188, m_ImgBusiness[1]);
	DDX_Control(pDX, 1187, m_ImgBusiness[0]);
}

BEGIN_MESSAGE_MAP(CDlgEnemy, CMyDialog)
	ON_BN_CLICKED(IDC_ENEMY_BTN_CLOSE, OnEnemyBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(IDC_ENEMY_BTN_FRIEND, OnEnemyBtnFriend)
	ON_BN_CLICKED(IDC_ENEMY_BTN_ADD, OnEnemyBtnAdd)
	ON_BN_CLICKED(IDC_ENEMY_BTN_ENEMY, OnEnemyBtnEnemy)
	ON_BN_CLICKED(IDC_ENEMY_BTN_TEACHER, OnEnemyBtnTeacher)
	ON_BN_CLICKED(IDC_BTN_TEACHER, OnBtnTeacher)
	ON_BN_CLICKED(IDC_BTN_DELSTUDENT, OnBtnDelstudent)
	ON_BN_CLICKED(1623, OnBtnPageUp)
	ON_BN_CLICKED(1624, OnBtnPageDown)
	ON_BN_CLICKED(1436, OnBtnDetail)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(1437, OnEnemyBtnBusiness)
	ON_BN_CLICKED(1505, OnBtnFellow)
	ON_BN_CLICKED(1438, OnBtnRelation)
	ON_BN_CLICKED(1439, OnEnemyBtnSchoolmate)
	ON_BN_CLICKED(1925, OnEnemyBtnClose)
	ON_BN_CLICKED(1114, OnBtnHelp)
	ON_BN_CLICKED(1625, OnBtnPageDown)
	ON_BN_CLICKED(1626, OnBtnPageUp)
	ON_BN_CLICKED(1440, OnEnemyBtnContact)
	ON_BN_CLICKED(1441, OnBtnContactFriend)
	ON_BN_CLICKED(3240, OnBtnEnemyTrack)
END_MESSAGE_MAP()

LRESULT CDlgEnemy::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam )
		{
			FeatureHubQuery ()->Send1032_6B () ;
			EnyPlaySound ( this, "SoundOpen" ) ;
			m_EnemyListChk.SetCheckValue(0);
			m_TeacherListChk.SetCheckValue(0);
			m_BusinessListChk.SetCheckValue(0);
			m_SchoolmateListChk.SetCheckValue(0);
			m_FriendListChk.SetCheckValue(1);
			m_ContactListChk.SetCheckValue(0);
			m_iShowMode = 0;
			m_AddBtn.EnableWindow();
			m_AddBtn.SetCurFrame ( 0 ) ;
			m_BtnFellow.EnableWindow () ;
			m_BtnFellow.SetCurFrame ( 0 ) ;
			m_DlgEnmState.m_iShowMode = m_iShowMode;
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61040 ) ) ;
			m_nCurPage = 0 ;
			CDlgEnemy::SetFriendList () ;
			for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
				m_BtnMessage[i].EnableWindow ( true ) ;
			m_nCurrentQueryIndex = -1 ;
			CDlgEnemy::SetTeacherPage ( 0, 0 ) ;
			CDlgEnemy::SetListTip ( 1 ) ;
		}
		else
		{
			if ( m_iShowMode == 2 )
				CDlgEnemy::ResizeSchool ( 1 ) ;
			if ( m_DlgEnmState.m_bShow )
				m_DlgEnmState.EnableWindow(false) ;
			if (m_DlgSchoolList.m_bShow)
				m_DlgSchoolList.EnableWindow(false) ;
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_BF, 0xC5 ) ;
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_E5, 3 ) ;
			m_bTrackMode = 0 ;
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgEnemy::OnEnemyBtnClose () ;
			return true ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEnemy::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	m_nSlideFrom = 2 ;

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		m_StaName[i].Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
		m_StaName[i].SetFontType ( 1 ) ;
		m_BtnMessage[i].Init ( rect.left, rect.top, "MessageA", 0, 0, "NULL", 2 ) ;
		m_ImgBusiness[i].Init ( rect.left, rect.top, "businesstime", 2, -1, "NULL" ) ;
	}

	m_EnemyBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_EnemyBtnClose.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnHelp.SetEffectType ( 1 ) ;

	m_DelStuBtn.Init(rect.left,rect.top,"DelEnemyBtn");
	m_DelStuBtn.SetEffectType ( 2 ) ;
	m_DelStuBtn.EnableWindow(false);
	m_TeacherBtn.Init(rect.left,rect.top,"TeacherReqBtn");
	m_TeacherBtn.SetEffectType ( 2 ) ;
	m_TeacherBtn.EnableWindow(false);

	m_BtnDetail.Init ( rect.left, rect.top, "detail" ) ;
	m_AddBtn.Init ( rect.left, rect.top,"AddFriendBtn");
	m_AddBtn.SetEffectType ( 2 ) ;

	m_FriendListChk.Init(rect.left,rect.top,"Teac_haoyou",2);
	m_FriendListChk.SetEffectType ( 2 ) ;
	m_BusinessListChk.Init ( rect.left, rect.top, "Teac_shangye", 2 ) ;
	m_BusinessListChk.SetEffectType ( 2 ) ;
	m_EnemyListChk.Init(rect.left,rect.top,"Teac_chouren",2);
	m_EnemyListChk.SetEffectType ( 2 ) ;
	m_TeacherListChk.Init(rect.left,rect.top,"Teac_shitu",2);
	m_TeacherListChk.SetEffectType ( 2 ) ;
	m_FriendListChk.SetCheckValue(1);
	m_ContactListChk.Init ( rect.left, rect.top, "Teac_txl", 2 ) ;
	m_ContactListChk.SetEffectType ( 2 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaPage.Init ( rect.left, rect.top, 3 ) ;
	m_StaMessage.Init ( rect.left, rect.top ) ;

	m_DlgEnmState.Register ( IDD_DIALOG_ENMSTATE, CDlgEnemy::GetParent (), 2, 0 ) ;
	CRect Temprect ;
	m_DlgEnmState.GetDlgRect ( Temprect ) ;
	m_DlgEnmState.SetDlgPos ( 0,
							   450 -rect.Height(),
							   Temprect.Width (),
							   Temprect.Height () ) ;
	m_DlgEnmState.ShowWindow ( SW_SHOW);
	m_DlgEnmState.EnableWindow(false);

	m_DlgSchoolList.Register(IDD_DIALOG_SCHOOLLIST,CDlgEnemy::GetParent(), 0, 0);
	m_DlgSchoolList.GetDlgRect(Temprect);
	m_DlgSchoolList.SetDlgPos( 0,
							  450 - rect.Height(),
							  Temprect.Width(),
							  Temprect.Height());
	m_DlgSchoolList.ShowWindow(SW_SHOW);
	m_DlgSchoolList.EnableWindow(false);

	m_BtnFellow.Init ( rect.left, rect.top, "hail_fellow_hy" ) ;
	m_BtnFellow.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 145919 ), 0xFFFFFF ) ;
	m_BtnContactFriend.Init ( rect.left, rect.top, "Addr_jwhy" ) ;
	m_BtnPageUp.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnPageDown.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_StaListInfo.Init ( rect.left, rect.top ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_Img5F5.Init ( rect.left, rect.top, "", 2, -1, "NULL" ) ;
	m_ImgTeacherFace.Init ( rect.left, rect.top, NULL, 3, -1, "" ) ;
	m_StaTeacherName.Init ( rect.left, rect.top ) ;
	m_Sta7A5.Init ( rect.left, rect.top ) ;
	m_Sta7A5.SetWindowText ( GameDataSetQuery()->GetStr ( 161075 ) ) ;
	m_Sta7A5.SetFontColor ( 0xC69608 ) ;
	m_StaTeacherLevel.Init ( rect.left, rect.top ) ;
	m_Sta7A7.Init ( rect.left, rect.top ) ;
	m_Sta7A7.SetWindowText ( GameDataSetQuery()->GetStr ( 161076 ) ) ;
	m_Sta7A7.SetFontColor ( 0xC69608 ) ;
	m_StaTeacherData58.Init ( rect.left, rect.top ) ;
	m_StaTeacherInfo.Init ( rect.left, rect.top, 2 ) ;
	m_StaTeacherInfo.SetFontName ( 1 ) ;
	m_StaTeacherInfo.SetFontColor ( 0xFF00 ) ;
	m_Sta7AA.Init ( rect.left, rect.top, 2 ) ;
	m_Sta7AA.SetFontName ( 1 ) ;
	strtol ( GameDataSetQuery()->GetStr ( 161073 ), NULL, 16 ) ;
	m_nSchoolOffset = strtol ( GameDataSetQuery()->GetStr ( 161220 ), NULL, 10 ) ;
	if ( m_nSchoolOffset == 0 )
		m_nSchoolOffset = 48 ;
	m_BtnRelation.Init ( rect.left, rect.top, "Teac_lqgx" ) ;
	m_BtnRelation.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161234 ), 0xFFFFFF ) ;
	m_Sta7AB.Init ( rect.left, rect.top, 3 ) ;
	m_Sta7AB.SetStaticPosType ( 0 ) ;
	m_SchoolmateListChk.Init ( rect.left, rect.top, "Teac_shixiong", 2 ) ;
	m_SchoolmateListChk.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161230 ), 0xFFFFFF ) ;
	m_BtnHelp2.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_EnemyBtnClose2.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnPageUp2.Init ( rect.left, rect.top, "PublicBtnPageU" ) ;
	m_BtnPageDown2.Init ( rect.left, rect.top, "PublicBtnPageD" ) ;
	m_strBg = "Addr_BG" ;
	return TRUE;
}

BOOL CDlgEnemy::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
							m_Pnt.x,
							m_Pnt.y ) ;
		}
		else
			return FALSE ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		char szPage[64] = "" ;
		sprintf ( szPage, "%d/%d", m_nCurPage + 1, m_nLastPage + 1 ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_StaMessage.IsWindowEnabled () )
			m_StaMessage.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDetail.IsWindowEnabled () )
			m_BtnDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		CDlgEnemy::ShowList () ;
		CDlgEnemy::ShowNameTip () ;
		if ( m_iShowMode == 0 || m_iShowMode == 3 || m_iShowMode == 4 )
		{
			for ( int i = ENEMY_LIST_AMOUNT - 1; i >= 0; i-- )
			{
				m_BtnMessage[i].Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_iShowMode == 3 && m_ImgBusiness[i].IsWindowEnabled () )
					m_ImgBusiness[i].Show ( m_Pnt.x, m_Pnt.y ) ;
			}
			m_StaListInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_AddBtn.Show ( m_Pnt.x, m_Pnt.y );
		}

		if ( m_EnemyBtnClose2.IsWindowEnabled () )
			m_EnemyBtnClose2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHelp2.IsWindowEnabled () )
			m_BtnHelp2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_EnemyBtnClose.IsWindowEnabled () )
			m_EnemyBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnHelp.IsWindowEnabled () )
			m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUp.IsWindowEnabled () )
			m_BtnPageUp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown.IsWindowEnabled () )
			m_BtnPageDown.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageDown2.IsWindowEnabled () )
			m_BtnPageDown2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPageUp2.IsWindowEnabled () )
			m_BtnPageUp2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnContactFriend.IsWindowEnabled () )
			m_BtnContactFriend.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_FriendListChk.Show (m_Pnt.x, m_Pnt.y);
		m_EnemyListChk.Show (m_Pnt.x, m_Pnt.y);
		m_TeacherListChk.Show (m_Pnt.x, m_Pnt.y);
		m_ContactListChk.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgEnmState.m_bShow )
			m_DlgEnmState.Show() ;
		if ( m_DlgSchoolList.m_bShow)
			m_DlgSchoolList.Show();
		if ( m_BtnFellow.IsWindowEnabled () )
			m_BtnFellow.Show ( m_Pnt.x, m_Pnt.y ) ;
		CDlgEnemy::ShowSelect () ;
		if ( m_iShowMode == 3 )
		{
			POINT ptCursor ;
			::GetCursorPos ( &ptCursor ) ;
			for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			{
				CRect rectImg ;
				if ( m_ImgBusiness[i].IsWindowEnabled ()
					&& ( ::GetWindowRect ( m_ImgBusiness[i].m_hWnd, rectImg ), ::PtInRect ( rectImg, ptCursor ) ) )
				{
					if ( m_EnemyInfo[i].strName != "" )
					{
						ptCursor.x = rectImg.left ;
						ptCursor.y = rectImg.top ;
						::ScreenToClient ( CDlgEnemy::GetParent ()->GetSafeHwnd (), &ptCursor ) ;
						CFriend* pFriend = g_objHero.GetFriendByName ( m_EnemyInfo[i].strName.c_str (), 1 ) ;
						if ( pFriend == NULL )
							return FALSE ;
						char szTip[64] = "" ;
						sprintf ( szTip, GameDataSetQuery()->GetStr ( 129903 ), pFriend->GetData08 () ) ;
						::ShowTipText ( szTip, ptCursor.x, ptCursor.y, 10, 0xFFFFFF, 0 ) ;
					}
					break ;
				}
			}
		}
		if ( m_Img5F5.IsWindowEnabled () )
			m_Img5F5.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ImgTeacherFace.IsWindowEnabled () )
			m_ImgTeacherFace.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta7A5.IsWindowEnabled () )
			m_Sta7A5.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta7A7.IsWindowEnabled () )
			m_Sta7A7.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTeacherName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTeacherLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTeacherData58.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTeacherInfo.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta7AA.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta7AB.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_DelStuBtn.IsWindowEnabled())
		{
			m_DelStuBtn.Show(m_Pnt.x,m_Pnt.y);
		}
		m_BusinessListChk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_SchoolmateListChk.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRelation.IsWindowEnabled () )
			m_BtnRelation.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_iShowMode == 2)
		{
			if (m_TeacherBtn.IsWindowEnabled())
			{
				m_TeacherBtn.Show(m_Pnt.x, m_Pnt.y);
			}
		}
		if (m_DelStuBtn.IsWindowEnabled())
		{
			m_DelStuBtn.Show(m_Pnt.x,m_Pnt.y);
		}
	}
	return TRUE ;
}

void CDlgEnemy::OnEnemyBtnClose()
{
	EnyPlaySound ( this, "SoundClose" ) ;
	CMyDialog::EnableWindow(false) ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_1BB, 0 ) ;
}

void CDlgEnemy::OnBtnHelp()
{
}

void CDlgEnemy::SetEnemyList()
{
	if ( !m_bCreated )
		return ;
	m_DelStuBtn.ChangeImage("DelEnemyBtn");
	m_DelStuBtn.EnableWindow(true);
	m_DelStuBtn.SetTipShow ( "", 0xFFFFFF ) ;
	m_nCurrentQueryIndex = -1 ;

	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	while ( it != m_lstInfo.end () )
		m_lstInfo.erase ( it++ ) ;

	int nAmount = g_objHero.GetEnemyAmount () ;
	m_nLastPage = nAmount / ENEMY_LIST_AMOUNT ;
	if ( nAmount % ENEMY_LIST_AMOUNT == 0 && m_nLastPage != 0 )
		m_nLastPage-- ;
	m_nCurPage = 0 ;
	for (int i = 0; i < nAmount; i++)
	{
		CEnemy* pEnemy	= g_objHero.GetEnemyByIndex(i);
		if (pEnemy)
		{
			ENEMY_LIST_INFO info ;
			char strListData[64] ;
			strcpy ( strListData, pEnemy->GetName () ) ;
			info.strName = strListData ;
			if ( pEnemy->IsOnline () )
			{
				info.nStatus = 1 ;
				m_lstInfo.insert ( m_lstInfo.begin (), info ) ;
			}
			else
			{
				info.nStatus = -1 ;
				m_lstInfo.insert ( m_lstInfo.end (), info ) ;
			}
		}
	}
	CDlgEnemy::SetPage () ;
}

void CDlgEnemy::SetEnemyState()
{
	if ( m_nCurrentQueryIndex >= 0 && m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
	{
		if(m_DlgSchoolList.m_bShow)
			m_DlgSchoolList.EnableWindow(false);
		if ( !m_DlgEnmState.m_bShow )
			m_DlgEnmState.EnableWindow( ) ;
		m_DlgEnmState.SetEnemyState ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), m_iShowMode) ;
	}
}

void CDlgEnemy::OnEnemyBtnFriend()
{
	CDlgEnemy::SetTeacherPage ( 0, 0 ) ;
	if ( m_iShowMode == 2 )
		CDlgEnemy::ResizeSchool ( 1 ) ;
	CDlgEnemy::SetListTip ( 1 ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61040 ) ) ;
	if(m_FriendListChk.GetCheckValue() ==1)
	{
		PopCurListChk();
		m_iShowMode = 0;
		m_AddBtn.EnableWindow();
		m_BtnFellow.EnableWindow ( true ) ;
		m_DlgEnmState.m_iShowMode = m_iShowMode;
		SetFriendList();
		m_DlgEnmState.EnableWindow(false);
		m_nCurrentQueryIndex = -1;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( true ) ;
	}
	else
	{
		m_FriendListChk.SetCheckValue(1);
		m_EnemyListChk.SetCheckValue ( 0 ) ;
		m_TeacherListChk.SetCheckValue ( 0 ) ;
		m_BusinessListChk.SetCheckValue ( 0 ) ;
		m_ContactListChk.SetCheckValue ( 0 ) ;
	}
}

void CDlgEnemy::SetFriendList()
{
	if ( !m_bCreated )
		return ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	if ( m_iShowMode == 0 )
	{
		int nFriendCap[7][2] = { { 0, 50 }, { 1, 60 }, { 2, 70 }, { 3, 80 }, { 4, 90 }, { 5, 100 }, { 6, 100 } } ;
		int nData = ( int )g_objHero.GetData6298 ()->GetData () ;
		nData = nData > 0 ? nData : 0 ;
		if ( nData >= 6 )
			nData = 6 ;
		char szInfo[256] = "" ;
		if ( nData == 0 )
			sprintf ( szInfo, GameDataSetQuery()->GetStr ( 160727 ), 50 ) ;
		else
			sprintf ( szInfo, GameDataSetQuery()->GetStr ( 160728 ), nData, nFriendCap[nData][1] ) ;
		m_StaListInfo.SetWindowText ( szInfo ) ;
	}
	m_DelStuBtn.ChangeImage("DelFriendBtn");
	m_DelStuBtn.EnableWindow(true);
	m_nCurrentQueryIndex = -1 ;

	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	while ( it != m_lstInfo.end () )
		m_lstInfo.erase ( it++ ) ;

	int nAmount = g_objHero.GetFriendAmount ( m_iShowMode != 0 ) ;
	m_nLastPage = nAmount / ENEMY_LIST_AMOUNT ;
	if ( nAmount % ENEMY_LIST_AMOUNT == 0 && m_nLastPage != 0 )
		m_nLastPage-- ;
	char strListData[64] = "" ;
	m_nCurPage = 0 ;
	for (int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend	= g_objHero.GetFriendByIndex( i, m_iShowMode != 0 );
		if (pFriend)
		{
			ENEMY_LIST_INFO info ;
			strcpy ( strListData, pFriend->GetName () ) ;
			info.strName = strListData ;
			if ( pFriend->IsOnline () )
			{
				info.nStatus = 1 ;
				m_lstInfo.insert ( m_lstInfo.begin (), info ) ;
			}
			else
			{
				info.nStatus = -1 ;
				m_lstInfo.insert ( m_lstInfo.end (), info ) ;
			}
		}
	}
	CDlgEnemy::SetPage () ;
}

void CDlgEnemy::OnEnemyBtnAdd()
{
	if ( m_iShowMode == 4 )
	{
		CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_260, 0 ) ;
		return ;
	}
	if ( m_iShowMode == 0 || m_iShowMode == 3 )
	{
		if ( m_iShowMode == 0 && g_objGameMap.IsRegionFlag2000 () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161537 ) ) ;
			return ;
		}
		CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_FRIEND_ADD, m_iShowMode ) ;
	}
}

void CDlgEnemy::SetTsList()
{
	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	while ( it != m_lstInfo.end () )
		m_lstInfo.erase ( it++ ) ;
	m_nCurrentQueryIndex = -1 ;
	int nAmount = g_objHero.GetTeacher () ? g_objHero.GetSchoolMemberAmount() - 1 : g_objHero.GetSchoolMemberAmount() ;
	m_nLastPage = nAmount / ENEMY_LIST_AMOUNT ;
	if ( nAmount % ENEMY_LIST_AMOUNT == 0 && m_nLastPage != 0 )
		m_nLastPage-- ;
	char strListData[64] = "" ;
	m_nCurPage = 0 ;

	for(int i=0;i<g_objHero.GetSchoolMemberAmount();i++)
	{
		CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByIndex(i);
		if (pSchoolMember)
		{
			ENEMY_LIST_INFO info ;
			strcpy ( strListData, pSchoolMember->GetName () ) ;
			info.strName = strListData ;

			if (pSchoolMember->GetRelation() == 8)
			{
				info.nStatus = pSchoolMember->GetStatus() ? 1 : -1 ;
				m_lstInfo.push_back ( info ) ;
			}
		}
	}

	CDlgEnemy::SetPage () ;
	SetTeacherStatus();
	SetTeacherBtn();
}

void CDlgEnemy::OnEnemyBtnEnemy()
{
	CDlgEnemy::SetTeacherPage ( 0, 1 ) ;
	if ( m_iShowMode == 2 )
		CDlgEnemy::ResizeSchool ( 1 ) ;
	CDlgEnemy::SetListTip ( 0 ) ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_1BB, 0 ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61041 ) ) ;
	if (m_EnemyListChk.GetCheckValue()==1)
	{
		PopCurListChk();
		m_iShowMode = 1;
		m_DlgEnmState.m_iShowMode = m_iShowMode;
		SetEnemyList();
		m_DlgEnmState.EnableWindow(false);
		m_BtnFellow.EnableWindow ( false ) ;
		m_nCurrentQueryIndex = -1;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( false ) ;
	}
	else
	{
		m_EnemyListChk.SetCheckValue(1);
	}
}

void CDlgEnemy::PopCurListChk()
{
	switch(m_iShowMode)
	{
	case 0:
		m_FriendListChk.SetCheckValue(0);
		m_AddBtn.EnableWindow(false);
		break;
	case 1:
		m_EnemyListChk.SetCheckValue(0);
		break;
	case 2:
		m_TeacherListChk.SetCheckValue(0);
		m_DelStuBtn.EnableWindow(false);
		m_TeacherBtn.EnableWindow(false);
		m_BtnFellow.EnableWindow ( false ) ;
		break;
	case 3:
		m_BusinessListChk.SetCheckValue ( 0 ) ;
		m_AddBtn.EnableWindow ( false ) ;
		m_BtnFellow.EnableWindow ( false ) ;
		break ;
	case 4:
		m_ContactListChk.SetCheckValue ( 0 ) ;
		m_AddBtn.EnableWindow ( false ) ;
		break ;
	case 5:
		m_SchoolmateListChk.SetCheckValue ( 0 ) ;
		break ;
	default:
		break;
	}
}

void CDlgEnemy::OnEnemyBtnTeacher()
{
	if ( g_objHero.IsHaveTeacher () )
		CDlgEnemy::SetTeacherPage ( 1, 2 ) ;
	else
	{
		CDlgEnemy::SetTeacherPage ( 0, 2 ) ;
		m_Img5F5.EnableWindow ( true ) ;
		m_Sta7AA.SetWindowText ( GameDataSetQuery()->GetStr ( 161074 ) ) ;
	}
	if ( m_iShowMode != 2 )
		CDlgEnemy::ResizeSchool ( 0 ) ;
	CSchoolMember* pTeacher = g_objHero.GetTeacher () ;
	if ( g_objHero.IsHaveTeacher () && pTeacher )
	{
		if ( pTeacher->GetStatus () )
		{
			FeatureHubQuery ()->Send1032_78 ( pTeacher->GetID () ) ;
			m_StaTeacherName.SetWindowText ( pTeacher->GetName () ) ;
			m_ImgTeacherFace.InsertImage ( NULL, pTeacher->GetData44 (), pTeacher->GetData40 (), true, 0xFF ) ;
			char szText[256] = "" ;
			sprintf ( szText, "%d", pTeacher->GetLevel () ) ;
			m_StaTeacherLevel.SetWindowText ( szText ) ;
			sprintf ( szText, "%d", pTeacher->GetData58 () ) ;
			m_StaTeacherData58.SetWindowText ( szText ) ;
			UCHAR ucData4A = pTeacher->GetData4A () ;
			if ( ucData4A == 0 )
			{
				BOOL bOver = FALSE ;
				CPotencyShare* pShare = g_objHero.QueryPotencyShare () ;
				if ( pShare != NULL )
				{
					DWORD dwBand = FeatureHubQuery ()->GetDataA0 () < 0 ? 0 : FeatureHubQuery ()->GetDataA0 () ;
					if ( pShare->GetPotency () > dwBand )
					{
						sprintf ( szText, GameDataSetQuery()->GetStr ( 161239 ) ) ;
						bOver = TRUE ;
					}
				}
				if ( !bOver )
					sprintf ( szText, GameDataSetQuery()->GetStr ( 161077 ), FeatureHubQuery ()->GetDataA0 () < 0 ? 0 : FeatureHubQuery ()->GetDataA0 () ) ;
			}
			else
				sprintf ( szText, GameDataSetQuery()->GetStr ( 161205 ), ucData4A ) ;
			m_StaTeacherInfo.SetWindowText ( szText ) ;
		}
		else
		{
			m_Sta7A5.EnableWindow ( false ) ;
			m_Sta7A7.EnableWindow ( false ) ;
			m_ImgTeacherFace.EnableWindow ( false ) ;
			m_Sta7AB.SetWindowText ( GameDataSetQuery()->GetStr ( 161174 ) ) ;
		}
	}
	CDlgEnemy::SetListTip ( 0 ) ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_1BB, 0 ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61042 ) ) ;
	if (m_TeacherListChk.GetCheckValue()==1)
	{
		PopCurListChk();
		m_AddBtn.EnableWindow(false);
		m_TeacherBtn.EnableWindow(true);
		m_DelStuBtn.EnableWindow(true);
		m_BtnFellow.EnableWindow ( false ) ;
		m_iShowMode = 2;
		m_DlgEnmState.EnableWindow(false);
		SetTsList();
		m_nCurrentQueryIndex = -1;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( false ) ;
	}
	else
	{
		m_TeacherListChk.SetCheckValue(1);
	}
}

void CDlgEnemy::RefreshTsList()
{
	CDlgEnemy::OnEnemyBtnTeacher () ;
}

void CDlgEnemy::SetTeacherStatus()
{
	CSchoolMember* pTeacher = g_objHero.GetTeacher () ;
	if (!pTeacher)
	{
		m_nTsStatus = 0;
	}
	else if ( pTeacher->GetData4A () == 0 )
		m_nTsStatus = 1;
	else
		m_nTsStatus = 5 ;
}

void CDlgEnemy::OnBtnTeacher()
{
	m_StaListInfo.SetWindowText ( NULL ) ;
	switch(m_nTsStatus)
	{
	case 0:
	case 5:
		{
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_TEACHER_REQUEST );
		}
		break;
	case 1:
	case 2:
		{
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_SCHOOL_CONFIRM, 1 );
		}
		break;
	case 3:
	case 4:
		{
			if ( m_nCurrentQueryIndex >= 0 && m_nCurrentQueryIndex < ENEMY_LIST_AMOUNT && m_EnemyInfo[m_nCurrentQueryIndex].strName != ""
				&& m_EnemyInfo[m_nCurrentQueryIndex].strName.size () > 0 )
			{
				CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByName(( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str ());
				if (pSchoolMember && pSchoolMember->GetRelation() == 8)
				{
					g_objHero.QuerySecSchoolMember(pSchoolMember->GetID());
					if (!m_DlgSchoolList.m_bShow)
					{
						if (m_DlgEnmState.m_bShow)
							m_DlgEnmState.EnableWindow(false);
						m_DlgSchoolList.EnableWindow(true);
						m_DlgSchoolList.ClearSchoolList () ;
					}
					else
						m_DlgSchoolList.EnableWindow ( false ) ;
				}
			}
		}
		break;
	default:
		break;
	}
}

void CDlgEnemy::SetTeacherBtn()
{
	m_TeacherBtn.SetTipShow ( "", 0xFFFFFF ) ;
	m_DelStuBtn.SetTipShow ( "", 0xFFFFFF ) ;
	switch(m_nTsStatus)
	{
	case 0:
	case 5:
		m_TeacherBtn.EnableWindow(true);
		m_TeacherBtn.ChangeImage("Teac_baishi");
		m_TeacherBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161089 ), 0xFFFFFF ) ;

		m_DelStuBtn.EnableWindow(true);
		m_DelStuBtn.ChangeImage("Teac_shoutu");
		m_DelStuBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161088 ), 0xFFFFFF ) ;
		break;
	case 1:
	case 2:
		m_TeacherBtn.EnableWindow(true);
		m_TeacherBtn.ChangeImage("Teac_panshi");
		m_TeacherBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161242 ), 0xFFFFFF ) ;

		m_DelStuBtn.EnableWindow(true);
		m_DelStuBtn.ChangeImage("Teac_shoutu");
		m_DelStuBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 161088 ), 0xFFFFFF ) ;
		break;
	case 3:
	case 4:
		m_TeacherBtn.EnableWindow(true);
		m_TeacherBtn.ChangeImage("StudentList");

		m_DelStuBtn.EnableWindow(true);
		m_DelStuBtn.ChangeImage("Teac_kaichu");
		break;
	case 6:
		m_TeacherBtn.EnableWindow(true);
		m_TeacherBtn.ChangeImage("StudentList");

		m_DelStuBtn.EnableWindow(false);
		break;
	default:
		break;
	}
}

void CDlgEnemy::OnBtnDelstudent()
{
	if (m_iShowMode == 0 || m_iShowMode == 3)
	{
		if (m_DlgEnmState.m_bShow)
			m_DlgEnmState.EnableWindow (false);

		if (m_nCurrentQueryIndex == -1)
			return;
		if ( m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
			CDlgEnemy::GetParent()->PostMessage ( WM_MY_MESSAGE, ENY_ON_FRDSTATE_DEL, m_iShowMode);
	}
	else if (m_iShowMode == 1)
	{
		if (m_DlgEnmState.m_bShow)
			m_DlgEnmState.EnableWindow (false);

		if (m_nCurrentQueryIndex == -1)
			return;
		if ( m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_ENMSTATE_DEL ) ;
	}
	else if (m_iShowMode == 2)
	{
		switch(m_nTsStatus)
		{
		case 0:
		case 1:
		case 5:
		case 6:
			{
				DWORD dwLevNeed = ( DWORD )strtol ( GameDataSetQuery()->GetStr ( 161244 ), NULL, 10 ) ;
				if ( dwLevNeed == 0 )
					dwLevNeed = 50 ;
				if (g_objHero.GetLev ()< dwLevNeed)
				{
					g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(10771));
					return;
				}
				int nRefuse[10] = { 110120, 110121, 110122, 110123, 110124, 110125, 110126, 110127, 110128, 110129 } ;
				int nTypeAmount = MyGameDataImpQuery ()->GetTutorTypeAmount () ;
				for ( int i = 0; i < nTypeAmount && i < 10; i++ )
				{
					TUTORTYPE_INFO* pType = MyGameDataImpQuery ()->GetTutorType ( i + 1 ) ;
					int nStudent = g_objHero.GetTeacher () ? g_objHero.GetSchoolMemberAmount () - 1 : g_objHero.GetSchoolMemberAmount () ;
					if ( pType && g_objHero.GetTutorLevel () == i && nStudent >= pType->ucStudentNum )
					{
						g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( nRefuse[i] ) ) ;
						return ;
					}
				}
				g_objGameMsg.AddMsg (GameDataSetQuery()->GetStr(10773));
				CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_STUDENT_REQUEST );
			}
			break;
		case 2:
			break;
		case 3:
		case 4:
			{
				if (m_DlgEnmState.m_bShow)
					m_DlgEnmState.EnableWindow (false);

				if (m_nCurrentQueryIndex == -1)
					return;
				CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_SCHOOL_CONFIRM, 2 );
			}
			break;
		default:
			break;
		}
	}
	else if ( m_iShowMode == 4 )
	{
		if ( m_nCurrentQueryIndex < 0 )
		{
			::PostCmd ( CMD_NORMAL + 197, 127372 ) ;
			return ;
		}
		if (m_DlgEnmState.m_bShow)
			m_DlgEnmState.EnableWindow (false);
		if ( m_nCurrentQueryIndex == -1 )
			return ;
		if ( m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
		{
			CContactPerson* pContact = g_objHero.GetContactByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
			if ( pContact )
				CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_261, pContact->GetID () ) ;
		}
	}
}

void CDlgEnemy::DismissStudent()
{
	if ( m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
	{
		CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByName(( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str ());
		if (pSchoolMember && pSchoolMember->GetRelation() == 8)
		{
			g_objHero.DismissStudent(pSchoolMember->GetID());
		}
	}
}

void CDlgEnemy::LeaveTeacher()
{
	g_objHero.LeaveTeacher();
	if (m_DlgEnmState.m_bShow)
		m_DlgEnmState.EnableWindow (false);
}

void CDlgEnemy::DeleteEnemy()
{
	if ( m_nCurrentQueryIndex != -1 && m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
	{
		CEnemy* pEnemy = g_objHero.GetEnemyByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
		if ( pEnemy )
			g_objHero.DelEnemy ( pEnemy->GetID () ) ;
	}
}

void CDlgEnemy::DeleteFriend(int nType)
{
	if ( m_nCurrentQueryIndex != -1 && m_EnemyInfo[m_nCurrentQueryIndex].strName != "" )
	{
		if ( nType == 0 )
		{
			CFriend* pFriend = g_objHero.GetFriendByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) ;
			if ( pFriend )
				g_objHero.BreakOffFriend ( pFriend->GetID (), 0 ) ;
		}
		else if ( nType == 3 )
		{
			CFriend* pFriend = g_objHero.GetFriendByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 1 ) ;
			if ( pFriend )
				g_objHero.BreakOffFriend ( pFriend->GetID (), 1 ) ;
		}
	}
}

void CDlgEnemy::OnBtnPageUp()
{
	if ( m_nCurPage > 0 )
	{
		m_nCurrentQueryIndex = -1 ;
		m_nCurPage-- ;
		CDlgEnemy::SetPage () ;
	}
}

void CDlgEnemy::OnBtnPageDown()
{
	if ( ( UINT )( ( m_nCurPage + 1 ) * ENEMY_LIST_AMOUNT ) < m_lstInfo.size () )
	{
		m_nCurPage++ ;
		m_nCurrentQueryIndex = -1 ;
		CDlgEnemy::SetPage () ;
	}
}

void CDlgEnemy::GetListName(int nIndex, char* pszName)
{
	if ( nIndex == -1 || ( UINT )nIndex >= m_lstInfo.size () )
		return ;
	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	for ( int i = 0; i < nIndex; i++ )
		it++ ;
	strcpy ( pszName, it->strName.c_str () ) ;
}

const char* CDlgEnemy::GetCurName()
{
	if ( m_nCurrentQueryIndex < 0 || m_nCurrentQueryIndex >= ENEMY_LIST_AMOUNT )
		return "" ;
	return m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ;
}

BOOL CDlgEnemy::TestRow()
{
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	m_nFirstIndex = m_nCurPage * ENEMY_LIST_AMOUNT ;
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		CRect rect ;
		m_StaName[i].GetWindowRect ( rect ) ;
		if ( rect.PtInRect ( pt ) && m_StaName[i].GetWindowTextLength () )
		{
			m_nCurrentQueryIndex = i ;
			return true ;
		}
	}
	return false ;
}

void CDlgEnemy::OpenRowMessage(int nRow)
{
	if ( m_iShowMode != 0 && m_iShowMode != 3 && m_iShowMode != 4 )
		return ;
	if ( m_DlgSchoolList.m_bShow )
		m_DlgSchoolList.EnableWindow ( false ) ;
	if ( m_DlgEnmState.m_bShow )
		m_DlgEnmState.EnableWindow ( false ) ;
	if ( m_iShowMode == 4 )
	{
		if ( m_bFlash[nRow] && g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[nRow].strName.c_str (), 2 ) > 0 )
		{
			m_bFlash[nRow] = 0 ;
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_MSGSEND_VIEW, m_nFirstIndex + nRow ) ;
		}
		else
			CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_FRIEND_LEAVE, m_nFirstIndex + nRow + 6000 ) ;
		return ;
	}
	if ( g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[nRow].strName.c_str (), 0 ) > 0 )
	{
		m_bFlash[nRow] = 0 ;
		CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_MSGSEND_VIEW, m_nFirstIndex + nRow ) ;
	}
	else
		CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_FRIEND_LEAVE, m_nFirstIndex + ( m_iShowMode != 0 ? 4000 : 2000 ) + nRow ) ;
}

BOOL CDlgEnemy::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		if ( m_iShowMode == 2 && g_objHero.IsHaveTeacher () )
		{
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			CRect rect ;
			::GetWindowRect ( m_Img5F5.m_hWnd, rect ) ;
			CSchoolMember* pTeacher = g_objHero.GetTeacher () ;
			if ( pTeacher && ::PtInRect ( rect, pt ) )
			{
				if ( pTeacher->GetStatus () )
				{
					if ( m_DlgSchoolList.m_bShow )
						m_DlgSchoolList.EnableWindow ( false ) ;
					m_DlgEnmState.m_iShowMode = 2 ;
					m_DlgEnmState.EnableWindow ( TRUE ) ;
					m_DlgEnmState.SetStuInfo ( pTeacher->GetName () ) ;
					g_objHero.SendName163 ( pTeacher->GetID (), 0 ) ;
				}
				else
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161079 ) ) ;
				m_nTsStatus = pTeacher->GetData4A () == 0 ? 2 : 5 ;
				CDlgEnemy::SetTeacherBtn () ;
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			}
		}
		if ( CDlgEnemy::TestRow () )
		{
			if ( m_iShowMode == 0 && g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) > 0 )
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			if ( m_iShowMode == 3 && g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) > 0 )
				return CMyDialog::PreTranslateMessage ( pMsg ) ;
			if ( m_iShowMode == 1 && m_bTrackMode )
				CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_29B, 0 ) ;
			if ( m_EnemyInfo[m_nCurrentQueryIndex].nStatus == 1 )
			{
				EnyPlaySound ( this, "SoundChoose" ) ;
				if ( m_iShowMode == 0 )
				{
					CFriend* pFriend = g_objHero.GetFriendByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) ;
					if ( pFriend )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						g_objHero.QueryFriend ( pFriend->GetID (), 0 ) ;
					}
				}
				else if ( m_iShowMode == 3 )
				{
					CFriend* pFriend = g_objHero.GetFriendByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 1 ) ;
					if ( pFriend )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						g_objHero.QueryFriend ( pFriend->GetID (), 1 ) ;
					}
				}
				else if ( m_iShowMode == 1 )
				{
					CEnemy* pEnemy = g_objHero.GetEnemyByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
					if ( pEnemy && pEnemy->IsOnline () )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						g_objHero.QueryEnemy ( pEnemy->GetID () ) ;
					}
				}
				else if ( m_iShowMode == 2 )
				{
					CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
					if ( pSchoolMember )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						m_DlgEnmState.m_iShowMode = 2 ;
						m_DlgEnmState.EnableWindow ( TRUE ) ;
						m_DlgEnmState.SetStuInfo ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
						if ( pSchoolMember->GetRelation () == 4 )
							m_nTsStatus = pSchoolMember->GetData4A () == 0 ? 2 : 5 ;
						else
							m_nTsStatus = pSchoolMember->GetData4A () == 0 ? 3 : 6 ;
						CDlgEnemy::SetTeacherBtn () ;
						g_objHero.SendName163 ( pSchoolMember->GetID (), 0 ) ;
						FeatureHubQuery ()->Send1032_78 ( pSchoolMember->GetID () ) ;
					}
				}
				else if ( m_iShowMode == 5 )
				{
					if ( g_objHero.GetSchoolMemberByName2 ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						m_DlgEnmState.m_iShowMode = 5 ;
						m_DlgEnmState.EnableWindow ( TRUE ) ;
						CDlgEnemy::SetEnemyState () ;
					}
				}
				else if ( m_iShowMode == 4 )
				{
					CContactPerson* pContact = g_objHero.GetContactByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
					if ( pContact )
					{
						if ( m_DlgSchoolList.m_bShow )
							m_DlgSchoolList.EnableWindow ( false ) ;
						g_objHero.QueryContact ( pContact->GetID () ) ;
					}
					if ( g_objHero.GetFriendByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 1 ) == NULL
						&& g_objHero.GetFriendByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) == NULL )
						m_BtnContactFriend.EnableWindow ( true ) ;
					else
						m_BtnContactFriend.EnableWindow ( false ) ;
				}
			}
			if ( m_EnemyInfo[m_nCurrentQueryIndex].nStatus == -1 )
			{
				if ( m_DlgEnmState.m_bShow )
					m_DlgEnmState.EnableWindow ( false ) ;
				if ( m_DlgSchoolList.m_bShow )
				{
					m_DlgSchoolList.EnableWindow ( false ) ;
					m_nTsStatus = 4 ;
					CDlgEnemy::SetTeacherBtn () ;
				}
				if ( m_iShowMode == 2 )
				{
					CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByName ( ( char* )m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
					if ( pSchoolMember )
					{
						if ( pSchoolMember->GetRelation () == 4 )
						{
							m_nTsStatus = pSchoolMember->GetData4A () == 0 ? 2 : 5 ;
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161079 ) ) ;
						}
						if ( pSchoolMember->GetRelation () == 8 )
						{
							m_nTsStatus = pSchoolMember->GetData4A () == 0 ? 4 : 6 ;
							g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 161078 ) ) ;
						}
						CDlgEnemy::SetTeacherBtn () ;
					}
				}
				if ( m_iShowMode == 5 )
				{
					CSchoolMember* pMember = g_objHero.GetSchoolMemberByName2 ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
					if ( pMember )
					{
						char szMsg[256] = "" ;
						sprintf ( szMsg, GameDataSetQuery()->GetStr ( 161175 ), pMember->GetName () ) ;
						g_objGameMsg.AddMsg ( szMsg ) ;
					}
				}
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONUP )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_BtnMessage[i].m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				if ( m_BtnMessage[i].IsWindowEnabled ()
					&& ( m_iShowMode == 0 || m_iShowMode == 3 || m_iShowMode == 4 )
					&& m_EnemyInfo[i].strName != "" )
					CDlgEnemy::OpenRowMessage ( i ) ;
				break ;
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONDBLCLK )
	{
		if ( CDlgEnemy::TestRow () )
		{
			if ( m_EnemyInfo[m_nCurrentQueryIndex].nStatus == 1 )
			{
				if ( m_iShowMode == 0 || m_iShowMode == 3 || m_iShowMode == 2 )
				{
					CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_FRIEND_CHAT, m_nFirstIndex + m_nCurrentQueryIndex ) ;
					if ( g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 0 ) > 0 )
					{
						m_bFlash[m_nCurrentQueryIndex] = 0 ;
						CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_MSGSEND_VIEW, m_nFirstIndex + m_nCurrentQueryIndex ) ;
					}
				}
				else if ( m_iShowMode == 4 )
				{
					CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_263, 0 ) ;
					if ( m_bFlash[m_nCurrentQueryIndex]
						&& g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str (), 2 ) > 0 )
					{
						m_bFlash[m_nCurrentQueryIndex] = 0 ;
						CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_ON_MSGSEND_VIEW, 6000 ) ;
					}
				}
			}
			if ( m_EnemyInfo[m_nCurrentQueryIndex].nStatus == -1 )
				CDlgEnemy::OpenRowMessage ( m_nCurrentQueryIndex ) ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgEnemy::SetPage()
{
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		m_EnemyInfo[i].strName = "" ;
		m_EnemyInfo[i].nStatus = -1 ;
		if ( m_iShowMode == 3 )
			m_ImgBusiness[i].EnableWindow ( false ) ;
		m_StaName[i].SetWindowText ( "" ) ;
		m_bFlash[i] = 0 ;
	}
	if ( m_lstInfo.size () == 0 )
		return ;
	m_nFirstIndex = m_nCurPage * ENEMY_LIST_AMOUNT ;
	int nEnd = m_nFirstIndex + ENEMY_LIST_AMOUNT ;
	if ( ( UINT )m_nFirstIndex > m_lstInfo.size () )
		return ;
	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	for ( int j = 0; j < m_nFirstIndex; j++ )
	{
		it++ ;
		if ( it == m_lstInfo.end () )
			break ;
	}
	for ( int k = m_nFirstIndex; k < nEnd; k++ )
	{
		if ( ( UINT )k >= m_lstInfo.size () )
			break ;
		int nRow = k - m_nFirstIndex ;
		if ( it == m_lstInfo.end () )
			continue ;
		m_EnemyInfo[nRow].strName = it->strName ;
		m_EnemyInfo[nRow].nStatus = it->nStatus ;
		m_StaName[nRow].SetWindowText ( m_EnemyInfo[nRow].strName.c_str () ) ;
		char szName[16] = "" ;
		m_StaName[nRow].GetWindowText ( szName, 16 ) ;
		if ( ( m_iShowMode == 0 || m_iShowMode == 3 ) && g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[nRow].strName.c_str (), 0 ) > 0 )
			m_bFlash[nRow] = 1 ;
		if ( m_iShowMode == 4 && g_objGameMsg.GetUnreadLeaveWordAmount ( m_EnemyInfo[nRow].strName.c_str (), 2 ) > 0 )
			m_bFlash[nRow] = 1 ;
		it++ ;
	}
	if ( m_iShowMode == 3 )
	{
		for ( int k = m_nFirstIndex; k < m_nFirstIndex + ENEMY_LIST_AMOUNT; k++ )
		{
			int nRow = k - m_nFirstIndex ;
			if ( k >= g_objHero.GetFriendAmount ( 1 ) )
				return ;
			if ( m_StaName[nRow].GetWindowTextLength () == 0 )
				return ;
			CFriend* pFriend = g_objHero.GetFriendByName ( m_EnemyInfo[nRow].strName.c_str (), 1 ) ;
			if ( pFriend && pFriend->GetData08 () > 0 )
				m_ImgBusiness[nRow].EnableWindow ( true ) ;
		}
	}
	else if ( m_iShowMode == 4 )
	{
		m_BtnPageUp.EnableWindow ( true ) ;
		m_BtnPageDown.EnableWindow ( true ) ;
		if ( m_nCurPage <= 0 )
			m_BtnPageUp.EnableWindow ( false ) ;
		if ( m_nCurPage >= m_nLastPage )
			m_BtnPageDown.EnableWindow ( false ) ;
	}
}

void CDlgEnemy::ShowList()
{
	DWORD dwColor ;
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		char szName[16] ;
		m_StaName[i].GetWindowText ( szName, 16 ) ;
		if ( m_bFlash[i] == 1 )
		{
			DWORD dwTime = TimeGet () ;
			if ( m_dwFlashTime[i] == 0 )
				m_dwFlashTime[i] = dwTime ;
			else
			{
				DWORD dwPass = dwTime - m_dwFlashTime[i] ;
				if ( dwPass > 0 && dwPass <= 500 )
					dwColor = 0xff0000 ;
				else if ( dwPass > 500 && dwPass <= 1000 )
				{
					dwColor = 0xffffff ;
					m_dwFlashTime[i] = 0 ;
				}
				else if ( dwPass > 1000 )
					m_dwFlashTime[i] = 0 ;
			}
			m_StaName[i].SetFontColor ( dwColor ) ;
			m_StaName[i].Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else if ( m_EnemyInfo[i].nStatus == 1 )
		{
			m_StaName[i].SetFontColor ( 0xffffff ) ;
			m_StaName[i].Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		else if ( m_EnemyInfo[i].nStatus == -1 )
		{
			m_StaName[i].SetFontColor ( 0xff0000 ) ;
			m_StaName[i].Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
}

void CDlgEnemy::ShowSelect()
{
	if ( m_nCurrentQueryIndex < 0 || m_nCurrentQueryIndex >= ENEMY_LIST_AMOUNT )
		return ;
	IAni* pSelectAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "HotkeySetSelect", EXIGENCE_IMMEDIATE ) ;
	if ( pSelectAni == NULL )
		return ;
	CRect rect, rectRow ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_StaName[m_nCurrentQueryIndex].GetWindowRect ( rectRow ) ;
	pSelectAni->Show ( 0, m_Pnt.x - rect.left + rectRow.left, m_Pnt.y - rect.top + rectRow.top ) ;
}

void CDlgEnemy::OnBtnDetail()
{
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_E5, 1 ) ;
}

void CDlgEnemy::ShowNameTip()
{
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		s_dwNameTipBlink++ ;
		DWORD dwPeriod = ( DWORD )strtol ( GameDataSetQuery()->GetStr ( 160156 ), NULL, 10 ) ;
		DWORD dwColor = ( dwPeriod >> 1 ) < s_dwNameTipBlink % ( dwPeriod + 1 ) ? 0xFF0000FF : 0xFFFFFF00 ;
		char szText[255] = "" ;
		m_StaName[i].GetWindowText ( szText, 255 ) ;
		if ( ( ::GetKeyState ( VK_MENU ) & 0xFF00 ) && m_StaName[i].IsMouseFocus () && strlen ( szText ) != 0 )
		{
			CRect rect ;
			::GetWindowRect ( m_StaName[i].m_hWnd, rect ) ;
			CDlgEnemy::ScreenToClient ( rect ) ;
			CMyBitmap::ShowRect ( m_Pnt.x + rect.left, m_Pnt.y + rect.top, m_Pnt.x + rect.right, m_Pnt.y + rect.bottom, dwColor ) ;
		}
	}
}

void CDlgEnemy::OnLButtonDown(UINT nFlags, CPoint point)
{
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		CRect rect ;
		::GetWindowRect ( m_StaName[i].m_hWnd, rect ) ;
		char szText[255] = "" ;
		m_StaName[i].GetWindowText ( szText, 255 ) ;
		if ( ( ::GetKeyState ( VK_MENU ) & 0xFF00 ) && m_StaName[i].IsMouseFocus () && strlen ( szText ) != 0 )
		{
			m_strTalkName = szText ;
			::PostMessage ( CDlgEnemy::GetParent ()->m_hWnd, WM_MY_MESSAGE, ENY_MSG_14F, 48 ) ;
		}
	}
	CMyDialog::OnLButtonDown ( nFlags, point ) ;
}

void CDlgEnemy::OnEnemyBtnBusiness()
{
	CDlgEnemy::SetTeacherPage ( 0, 3 ) ;
	if ( m_iShowMode == 2 )
		CDlgEnemy::ResizeSchool ( 1 ) ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_1BB, 0 ) ;
	CDlgEnemy::SetListTip ( 0 ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129900 ) ) ;
	if ( m_BusinessListChk.GetCheckValue () == 1 )
	{
		CDlgEnemy::PopCurListChk () ;
		m_iShowMode = 3 ;
		m_AddBtn.EnableWindow ( true ) ;
		m_DlgEnmState.m_iShowMode = m_iShowMode ;
		CDlgEnemy::SetFriendList () ;
		g_objHero.QueryFriendList () ;
		m_DlgEnmState.EnableWindow ( false ) ;
		m_BtnFellow.EnableWindow ( false ) ;
		m_nCurrentQueryIndex = -1 ;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( true ) ;
	}
	else
		m_BusinessListChk.SetCheckValue ( 1 ) ;
}

void CDlgEnemy::SetListTip(BYTE bTip)
{
	m_bListTip = bTip ;
	if ( bTip )
	{
		m_BusinessListChk.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 127203 ), 0xFFFFFF ) ;
		m_AddBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160907 ), 0xFFFFFF ) ;
		m_DelStuBtn.SetTipShow ( ( char* )GameDataSetQuery()->GetStr ( 160908 ), 0xFFFFFF ) ;
	}
	else
	{
		m_BusinessListChk.SetTipShow ( "", 0xFFFFFF ) ;
		m_AddBtn.SetTipShow ( "", 0xFFFFFF ) ;
		m_DelStuBtn.SetTipShow ( "", 0xFFFFFF ) ;
	}
}

void CDlgEnemy::ResizeSchool(int bRestore)
{
	int nOffset = m_nSchoolOffset ;
	if ( bRestore == 0 )
		m_strBg = "Teac_shitumdK_BG" ;
	else
	{
		nOffset = -nOffset ;
		m_strBg = "Addr_BG" ;
	}
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	POINT pt = { rect.left, rect.top } ;
	::ScreenToClient ( gpDlgShell->m_hWnd, &pt ) ;
	MoveWindow ( pt.x, pt.y, rect.right - rect.left, rect.bottom - rect.top + nOffset, TRUE ) ;
	for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
	{
		::GetWindowRect ( m_StaName[i].m_hWnd, rect ) ;
		CDlgEnemy::ScreenToClient ( rect ) ;
		m_StaName[i].MoveWindow ( rect.left, rect.top + nOffset, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
	}
	CWnd* pCtrl[14] = { &m_AddBtn, &m_TeacherBtn, &m_DelStuBtn, &m_TeacherListChk, &m_FriendListChk, &m_ContactListChk, &m_EnemyListChk,
						&m_BusinessListChk, &m_SchoolmateListChk, &m_BtnPageUp, &m_BtnPageDown, &m_StaPage, &m_BtnDetail, &m_BtnRelation } ;
	for ( int j = 0; j < 14; j++ )
	{
		::GetWindowRect ( pCtrl[j]->m_hWnd, rect ) ;
		CDlgEnemy::ScreenToClient ( rect ) ;
		if ( pCtrl[j] == &m_TeacherListChk )
			pCtrl[j]->MoveWindow ( rect.left, rect.top + nOffset, rect.right - rect.left, rect.bottom - rect.top + nOffset, FALSE ) ;
		else
			pCtrl[j]->MoveWindow ( rect.left, rect.top + nOffset, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
	}
}

void CDlgEnemy::OnBtnRelation()
{
	FeatureHubQuery ()->Send1032_6B () ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_26D, 0 ) ;
}

void CDlgEnemy::SetTeacherPage(BYTE bTeacher, int nMode)
{
	m_ImgTeacherFace.EnableWindow ( bTeacher ) ;
	m_ImgTeacherFace.RemoveImage () ;
	m_Sta7A5.EnableWindow ( bTeacher ) ;
	m_Sta7A7.EnableWindow ( bTeacher ) ;
	m_StaTeacherName.SetWindowText ( NULL ) ;
	m_StaTeacherLevel.SetWindowText ( NULL ) ;
	m_StaTeacherData58.SetWindowText ( NULL ) ;
	m_StaTeacherInfo.SetWindowText ( NULL ) ;
	m_Sta7AA.SetWindowText ( NULL ) ;
	m_Sta7AB.SetWindowText ( NULL ) ;
	m_TeacherBtn.SetTipShow ( "", 0xFFFFFF ) ;
	m_DelStuBtn.SetTipShow ( "", 0xFFFFFF ) ;
	m_EnemyBtnClose2.EnableWindow ( false ) ;
	m_BtnHelp2.EnableWindow ( false ) ;
	m_EnemyBtnClose.EnableWindow ( false ) ;
	m_BtnHelp.EnableWindow ( false ) ;
	m_BtnPageDown2.EnableWindow ( false ) ;
	m_BtnPageUp2.EnableWindow ( false ) ;
	m_BtnPageUp.EnableWindow ( false ) ;
	m_BtnPageDown.EnableWindow ( false ) ;
	if ( nMode == 2 )
	{
		m_BtnHelp2.EnableWindow ( true ) ;
		m_EnemyBtnClose2.EnableWindow ( true ) ;
		m_BtnPageDown2.EnableWindow ( true ) ;
		m_BtnPageUp2.EnableWindow ( true ) ;
		if ( g_objHero.GetLev () >= 70 )
			m_BtnRelation.EnableWindow ( true ) ;
	}
	else
	{
		m_EnemyBtnClose.EnableWindow ( true ) ;
		m_BtnHelp.EnableWindow ( true ) ;
		m_BtnPageUp.EnableWindow ( true ) ;
		m_BtnPageDown.EnableWindow ( true ) ;
		if ( m_BtnRelation.IsWindowEnabled () )
			m_BtnRelation.EnableWindow ( false ) ;
	}
	m_AddBtn.ChangeImage ( "AddFriendBtn" ) ;
	m_BtnContactFriend.EnableWindow ( false ) ;
	if ( nMode == 4 )
		m_BtnFellow.EnableWindow ( false ) ;
}

void CDlgEnemy::OnEnemyBtnSchoolmate()
{
	if ( m_BtnFellow.IsWindowEnabled () )
		m_BtnFellow.EnableWindow ( false ) ;
	FeatureHubQuery ()->ClearTeacher () ;
	CDlgEnemy::SetTeacherPage ( 0, 5 ) ;
	if ( m_iShowMode == 2 )
		CDlgEnemy::ResizeSchool ( 1 ) ;
	CDlgEnemy::SetListTip ( 0 ) ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161177 ) ) ;
	if ( m_SchoolmateListChk.GetCheckValue () == 1 )
	{
		CDlgEnemy::PopCurListChk () ;
		m_iShowMode = 5 ;
		m_DlgEnmState.m_iShowMode = 5 ;
		CDlgEnemy::SetSchoolmateList () ;
		m_DlgEnmState.EnableWindow ( false ) ;
		m_nCurrentQueryIndex = -1 ;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( false ) ;
		m_DelStuBtn.EnableWindow ( false ) ;
	}
	else
	{
		m_SchoolmateListChk.SetCheckValue ( 1 ) ;
		m_DelStuBtn.EnableWindow ( false ) ;
	}
}

void CDlgEnemy::SetSchoolmateList()
{
	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	while ( it != m_lstInfo.end () )
		m_lstInfo.erase ( it++ ) ;
	m_nCurrentQueryIndex = -1 ;
	int nAmount = g_objHero.GetSchoolMemberAmount2 () ;
	m_nLastPage = nAmount / ENEMY_LIST_AMOUNT ;
	if ( nAmount % ENEMY_LIST_AMOUNT == 0 && m_nLastPage != 0 )
		m_nLastPage-- ;
	m_nCurPage = 0 ;
	char strListData[64] = "" ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CSchoolMember* pMember = g_objHero.GetSchoolMemberByIndex2 ( i ) ;
		if ( pMember )
		{
			ENEMY_LIST_INFO info ;
			strcpy ( strListData, pMember->GetName () ) ;
			info.strName = strListData ;
			if ( pMember->GetRelation () == 0x40 )
			{
				info.nStatus = pMember->GetStatus () ? 1 : -1 ;
				m_lstInfo.insert ( m_lstInfo.begin (), info ) ;
			}
		}
	}
	CDlgEnemy::SetPage () ;
}

void CDlgEnemy::OnBtnFellow()
{
	FeatureHubQuery ()->Send1032_6B () ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_26D, 0 ) ;
	CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_1BC, 0 ) ;
}

void CDlgEnemy::UpdateMessageCount()
{
	int nDataD4 = 0, nCount = 0 ;
	float fDataDC = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nCount, &fDataDC ) ;
	if ( nCount <= 0 )
	{
		if ( m_StaMessage.IsWindowEnabled () )
			m_StaMessage.EnableWindow ( false ) ;
		if ( m_BtnDetail.IsWindowEnabled () )
			m_BtnDetail.EnableWindow ( false ) ;
		return ;
	}
	if ( !m_StaMessage.IsWindowEnabled () )
		m_StaMessage.EnableWindow ( true ) ;
	if ( !m_BtnDetail.IsWindowEnabled () )
		m_BtnDetail.EnableWindow ( true ) ;
	char szMsg[256] = "" ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110041 ), nCount ) ;
	m_StaMessage.SetWindowText ( szMsg ) ;
}

void CDlgEnemy::OnEnemyBtnContact()
{
	CDlgEnemy::SetTeacherPage ( 0, 4 ) ;
	if ( m_iShowMode == 2 )
		CDlgEnemy::ResizeSchool ( 1 ) ;
	CDlgEnemy::SetListTip ( 0 ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61086 ) ) ;
	if ( m_ContactListChk.GetCheckValue () == 1 )
	{
		CDlgEnemy::PopCurListChk () ;
		m_ContactListChk.SetCheckValue ( 1 ) ;
		m_iShowMode = 4 ;
		m_AddBtn.EnableWindow ( true ) ;
		m_DlgEnmState.m_iShowMode = m_iShowMode ;
		CDlgEnemy::SetContactList ( TRUE ) ;
		m_DlgEnmState.EnableWindow ( false ) ;
		m_BtnFellow.EnableWindow ( false ) ;
		m_nCurrentQueryIndex = -1 ;
		for ( int i = 0; i < ENEMY_LIST_AMOUNT; i++ )
			m_BtnMessage[i].EnableWindow ( true ) ;
	}
	else
		m_ContactListChk.SetCheckValue ( 1 ) ;
}

void CDlgEnemy::SetContactList(BOOL bResetPage)
{
	if ( !m_bCreated )
		return ;
	m_StaListInfo.SetWindowText ( NULL ) ;
	int nData = ( int )g_objHero.GetData6298 ()->GetData () ;
	char szInfo[256] = "" ;
	if ( nData <= 0 )
		sprintf ( szInfo, GameDataSetQuery()->GetStr ( 127330 ), g_objHero.GetContactLimit () ) ;
	else
		sprintf ( szInfo, GameDataSetQuery()->GetStr ( 127331 ), nData, g_objHero.GetContactLimit () ) ;
	m_StaListInfo.SetWindowText ( szInfo ) ;
	m_DelStuBtn.ChangeImage ( "DelEnemyBtn" ) ;
	m_AddBtn.ChangeImage ( "DlgSetChatAddBtn" ) ;
	m_DelStuBtn.EnableWindow ( true ) ;
	m_nCurrentQueryIndex = -1 ;
	std::list<ENEMY_LIST_INFO>::iterator it = m_lstInfo.begin () ;
	while ( it != m_lstInfo.end () )
		m_lstInfo.erase ( it++ ) ;
	int nAmount = g_objHero.GetContactAmount () ;
	m_nLastPage = nAmount / ENEMY_LIST_AMOUNT ;
	if ( nAmount % ENEMY_LIST_AMOUNT == 0 && m_nLastPage != 0 )
		m_nLastPage-- ;
	if ( bResetPage )
		m_nCurPage = 0 ;
	char strListData[64] = "" ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CContactPerson* pContact = g_objHero.GetContactByIndex ( i ) ;
		if ( pContact )
		{
			ENEMY_LIST_INFO info ;
			strcpy ( strListData, pContact->GetName () ) ;
			info.strName = strListData ;
			if ( pContact->GetOnline () )
			{
				info.nStatus = 1 ;
				m_lstInfo.insert ( m_lstInfo.begin (), info ) ;
			}
			else
			{
				info.nStatus = -1 ;
				m_lstInfo.insert ( m_lstInfo.end (), info ) ;
			}
		}
	}
	CDlgEnemy::SetPage () ;
}

void CDlgEnemy::OnBtnContactFriend()
{
	if ( m_nCurrentQueryIndex < 0 )
	{
		::PostCmd ( CMD_NORMAL + 197, 127371 ) ;
		return ;
	}
	CContactPerson* pContact = g_objHero.GetContactByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
	if ( pContact )
		g_objHero.MakeFriend ( pContact->GetID (), 0 ) ;
}

void CDlgEnemy::UpdateTeacherInfo()
{
	CSchoolMember* pTeacher = g_objHero.GetTeacher () ;
	if ( g_objHero.IsHaveTeacher () && pTeacher && pTeacher->GetStatus () )
	{
		char szText[256] = "" ;
		sprintf ( szText, "%d", pTeacher->GetLevel () ) ;
		m_StaTeacherLevel.SetWindowText ( szText ) ;
		sprintf ( szText, "%d", pTeacher->GetData58 () ) ;
		m_StaTeacherData58.SetWindowText ( szText ) ;
	}
}

void CDlgEnemy::OnBtnEnemyTrack()
{
	if ( m_nCurrentQueryIndex < 0 || m_nCurrentQueryIndex >= ENEMY_LIST_AMOUNT )
	{
		::PostCmd ( CMD_NORMAL + 197, 127626 ) ;
		return ;
	}
	CEnemy* pEnemy = g_objHero.GetEnemyByName ( m_EnemyInfo[m_nCurrentQueryIndex].strName.c_str () ) ;
	if ( pEnemy )
		CDlgEnemy::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENY_MSG_29B, pEnemy->GetID () ) ;
}

void CDlgEnemy::SetTrackMode(BYTE bTrack)
{
	m_bTrackMode = bTrack ;
}
