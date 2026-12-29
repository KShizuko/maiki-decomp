#include "stdafx.h"
#include "myshell.h"
#include "DlgEnmState.h"

#include "Hero.h"
#include "Friend.h"
#include "Enemy.h"
#include "SchoolMember.h"
#include "ContactPerson.h"
#include "Player.h"
#include "MsgPlayer.h"
#include "FeatureHub.h"
#include "PotencyShare.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"

extern CMyShellDlg* gpDlgShell ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	ENS_CMD_TRACK		= CMD_NORMAL + 197 ;
const int	ENS_TRACK_STR		= 0x22873 ;
const int	ENS_ON_SHOW			= 0x206 ;
const int	ENS_ON_SCHOOL		= 0x96 ;
const int	ENS_ON_TEAC_CKGX	= 0x26D ;

static void EnsPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_ENMSTATE, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgEnmState::CDlgEnmState(CWnd* pParent )
	: CMyDialog(CDlgEnmState::IDD, pParent)
{
	m_iShowMode = 0;
	m_bBless = false ;
	m_strTip = "" ;
	m_nPage = -1 ;
	m_strName = "" ;
	m_nPageHeight = 0 ;
}


void CDlgEnmState::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1943, m_Sta1943);
	DDX_Control(pDX, 1944, m_Sta1944);
	DDX_Control(pDX, 3076, m_Sta3076);
	DDX_Control(pDX, 1433, m_Img1433);
	DDX_Control(pDX, 3075, m_Sta3075);
	DDX_Control(pDX, 2507, m_Btn2507);
	DDX_Control(pDX, 1432, m_Btn1432);
	DDX_Control(pDX, 1219, m_Sta1219);
	DDX_Control(pDX, 3074, m_Sta3074);
	DDX_Control(pDX, 1217, m_Sta1217);
	DDX_Control(pDX, 1940, m_Sta1940);
	DDX_Control(pDX, 1218, m_Sta1218);
	DDX_Control(pDX, 1941, m_Sta1941);
	DDX_Control(pDX, 1220, m_Sta1220);
	DDX_Control(pDX, 1942, m_Sta1942);
	DDX_Control(pDX, 1215, m_Sta1215);
	DDX_Control(pDX, 1939, m_Sta1939);
	DDX_Control(pDX, 1431, m_Btn1431);
	DDX_Control(pDX, 1211, m_Sta1211);
	DDX_Control(pDX, 1212, m_Sta1212);
	DDX_Control(pDX, 1936, m_Sta1936);
	DDX_Control(pDX, 1935, m_Sta1935);
	DDX_Control(pDX, 3073, m_Sta3073);
	DDX_Control(pDX, 1937, m_Sta1937);
	DDX_Control(pDX, 1933, m_Sta1933);
	DDX_Control(pDX, 1209, m_Sta1209);
	DDX_Control(pDX, 1210, m_Sta1210);
	DDX_Control(pDX, 1934, m_Sta1934);
	DDX_Control(pDX, 1213, m_Sta1213);
	DDX_Control(pDX, 3071, m_Sta3071);
	DDX_Control(pDX, 1214, m_Sta1214);
	DDX_Control(pDX, 3072, m_Sta3072);
	DDX_Control(pDX, 1216, m_Sta1216);
	DDX_Control(pDX, 1938, m_Sta1938);
	DDX_Control(pDX, 1430, m_BtnExamine);
	DDX_Control(pDX, 1115, m_ImgBusinessTime);
	DDX_Control(pDX, 1114, m_BtnBless);
	DDX_Control(pDX, 1931, m_Sta1931);
	DDX_Control(pDX, 1930, m_Sta1930);
	DDX_Control(pDX, 1929, m_Sta1929);
	DDX_Control(pDX, 1928, m_Sta1928);
	DDX_Control(pDX, 1927, m_Sta1927);
	DDX_Control(pDX, 1926, m_Sta1926);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_ENMSTATE_BTN_DEL, m_BtnHelp);
	DDX_Control(pDX, 1429, m_BtnTrack);
	DDX_Control(pDX, IDC_STA_NOBILITY, m_StaNobility);
	DDX_Control(pDX, IDC_ENMSTATE_IMAFACE, m_EnmStateImaface);
	DDX_Control(pDX, IDC_STA6, m_Sta6);
	DDX_Control(pDX, IDC_STA5, m_Sta5);
	DDX_Control(pDX, IDC_STA1, m_Sta1);
	DDX_Control(pDX, IDC_STA2, m_Sta2);
	DDX_Control(pDX, IDC_STA3, m_Sta3);
	DDX_Control(pDX, IDC_STA4, m_Sta4);
	DDX_Control(pDX, IDC_STA7, m_Sta7);
	DDX_Control(pDX, IDC_ENMSTATE_BTN_CLOSE, m_EnmStateBtnClose);
}

BEGIN_MESSAGE_MAP(CDlgEnmState, CMyDialog)
	ON_BN_CLICKED(IDC_ENMSTATE_BTN_CLOSE, OnEnmstateBtnClose)
	ON_BN_CLICKED(1429, OnBtnTrack)
	ON_BN_CLICKED(1430, OnBtnExamine)
	ON_BN_CLICKED(1431, OnBtnGraduate)
	ON_BN_CLICKED(1432, OnBtnTeacCkgx)
	ON_BN_CLICKED(2507, OnBtnTeacKaichu)
END_MESSAGE_MAP()

LRESULT CDlgEnmState::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_idEnemy = 0 ;
			EnsPlaySound(this, "SoundOpen");
			SetEnemyNull("");
			CDlgEnmState::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENS_ON_SHOW, 0 ) ;
		}
		else
		{
			EnsPlaySound(this, "SoundClose");
			if ( m_nPage == 1 )
			{
				CRect rect ;
				::GetWindowRect ( m_BtnExamine.m_hWnd, rect ) ;
				CDlgEnmState::ScreenToClient ( rect ) ;
				m_BtnExamine.MoveWindow ( rect.left, rect.top - 45, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
			}
			m_nPage = -1 ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgEnmState::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_EnmStateImaface.Init ( rect.left, rect.top, NULL, FACE_IMAGE, -1, "PublicSash96" ) ;
	m_EnmStateImaface.SetBkOffset ( 8, 8 ) ;

	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_Sta1.Init ( rect.left, rect.top, 3, NULL, "PublicSashName" ) ;
	m_Sta1.InsertImage () ;
	m_Sta2.Init ( rect.left, rect.top, 3 ) ;
	m_Sta2.SetStaticPosType ( 0 ) ;
	m_Sta3.Init ( rect.left, rect.top, 3 ) ;
	m_Sta3.SetStaticPosType ( 0 ) ;
	m_Sta4.Init ( rect.left, rect.top, 3 ) ;
	m_Sta4.SetStaticPosType ( 0 ) ;
	m_Sta5.Init ( rect.left, rect.top, 3 ) ;
	m_Sta5.SetStaticPosType ( 0 ) ;
	m_Sta6.Init ( rect.left, rect.top, 3 ) ;
	m_Sta6.SetStaticPosType ( 0 ) ;
	m_Sta7.Init ( rect.left, rect.top, 3 ) ;
	m_Sta7.SetStaticPosType ( 0 ) ;
	m_StaNobility.Init(rect.left, rect.top, 1);
	m_EnmStateBtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnTrack.Init ( rect.left, rect.top, "Track" ) ;
	m_BtnExamine.Init ( rect.left, rect.top, "examine" ) ;
	m_Sta1926.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1927.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1928.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1929.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1930.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1931.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1926.SetWindowText ( GameDataSetQuery()->GetStr ( 61053 ) ) ;
	m_Sta1927.SetWindowText ( GameDataSetQuery()->GetStr ( 61054 ) ) ;
	m_Sta1928.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
	m_Sta1929.SetWindowText ( GameDataSetQuery()->GetStr ( 61056 ) ) ;
	m_Sta1930.SetWindowText ( GameDataSetQuery()->GetStr ( 61057 ) ) ;
	m_Sta1931.SetWindowText ( GameDataSetQuery()->GetStr ( 61058 ) ) ;
	m_BtnBless.Init ( rect.left, rect.top, "GodBless" ) ;
	m_ImgBusinessTime.Init ( rect.left, rect.top, "businesstime", 2, -1 ) ;
	m_BtnTrack.EnableWindow ( false ) ;
	m_BtnExamine.EnableWindow ( false ) ;

	m_Sta3071.Init ( rect.left, rect.top ) ;
	m_Sta3071.SetWindowText ( GameDataSetQuery()->GetStr ( 61054 ) ) ;
	m_Sta3071.SetFontColor ( 0xC69608 ) ;
	m_Sta1213.Init ( rect.left, rect.top ) ;
	m_Sta1933.Init ( rect.left, rect.top ) ;
	m_Sta1933.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
	m_Sta1933.SetFontColor ( 0xC69608 ) ;
	m_Sta1209.Init ( rect.left, rect.top ) ;
	m_Sta1934.Init ( rect.left, rect.top ) ;
	m_Sta1934.SetWindowText ( GameDataSetQuery()->GetStr ( 61056 ) ) ;
	m_Sta1934.SetFontColor ( 0xC69608 ) ;
	m_Sta1210.Init ( rect.left, rect.top ) ;
	m_Sta1935.Init ( rect.left, rect.top ) ;
	m_Sta1935.SetWindowText ( GameDataSetQuery()->GetStr ( 61057 ) ) ;
	m_Sta1935.SetFontColor ( 0xC69608 ) ;
	m_Sta1211.Init ( rect.left, rect.top ) ;
	m_Sta1936.Init ( rect.left, rect.top ) ;
	m_Sta1936.SetWindowText ( GameDataSetQuery()->GetStr ( 61058 ) ) ;
	m_Sta1936.SetFontColor ( 0xC69608 ) ;
	m_Sta1212.Init ( rect.left, rect.top ) ;
	m_Sta1938.Init ( rect.left, rect.top ) ;
	m_Sta1938.SetWindowText ( GameDataSetQuery()->GetStr ( 161076 ) ) ;
	m_Sta1938.SetFontColor ( 0xC69608 ) ;
	m_Sta1216.Init ( rect.left, rect.top ) ;
	m_Sta3072.Init ( rect.left, rect.top ) ;
	m_Sta3072.SetWindowText ( GameDataSetQuery()->GetStr ( 161214 ) ) ;
	m_Sta3072.SetFontColor ( 0xC69608 ) ;
	m_Sta1214.Init ( rect.left, rect.top ) ;
	m_Sta1937.Init ( rect.left, rect.top ) ;
	m_Sta1937.SetWindowText ( GameDataSetQuery()->GetStr ( 161215 ) ) ;
	m_Sta1937.SetFontColor ( 0xC69608 ) ;
	m_Sta3073.Init ( rect.left, rect.top ) ;
	m_Sta3075.Init ( rect.left, rect.top, 2 ) ;
	m_Sta3075.SetFontName ( 1 ) ;
	m_Sta3075.SetFontColor ( 0xFF00 ) ;
	m_Btn1431.Init ( rect.left, rect.top, "Graduate" ) ;
	m_Sta3074.Init ( rect.left, rect.top ) ;
	m_Sta3074.SetWindowText ( GameDataSetQuery()->GetStr ( 161081 ) ) ;
	m_Sta3074.SetFontColor ( 0xC69608 ) ;
	m_Sta1219.Init ( rect.left, rect.top ) ;
	m_Sta1939.Init ( rect.left, rect.top ) ;
	m_Sta1939.SetWindowText ( GameDataSetQuery()->GetStr ( 161082 ) ) ;
	m_Sta1939.SetFontColor ( 0xC69608 ) ;
	m_Sta1215.Init ( rect.left, rect.top ) ;
	m_Sta1940.Init ( rect.left, rect.top ) ;
	m_Sta1940.SetWindowText ( GameDataSetQuery()->GetStr ( 161083 ) ) ;
	m_Sta1940.SetFontColor ( 0xC69608 ) ;
	m_Sta1217.Init ( rect.left, rect.top ) ;
	m_Sta1941.Init ( rect.left, rect.top ) ;
	m_Sta1941.SetWindowText ( GameDataSetQuery()->GetStr ( 161084 ) ) ;
	m_Sta1941.SetFontColor ( 0xC69608 ) ;
	m_Sta1218.Init ( rect.left, rect.top ) ;
	m_Sta1942.Init ( rect.left, rect.top ) ;
	m_Sta1942.SetWindowText ( GameDataSetQuery()->GetStr ( 161085 ) ) ;
	m_Sta1942.SetFontColor ( 0xC69608 ) ;
	m_Sta1220.Init ( rect.left, rect.top ) ;
	m_Img1433.Init ( rect.left, rect.top, NULL, 2, -1 ) ;
	m_Btn1432.Init ( rect.left, rect.top, "Teac_ckgx" ) ;
	m_Btn2507.Init ( rect.left, rect.top, "Teac_kaichu" ) ;
	m_Sta3076.Init ( rect.left, rect.top, 2 ) ;
	m_Sta3076.SetFontName ( 1 ) ;
	m_Sta3076.SetFontColor ( 0xFF00 ) ;
	m_nPageHeight = strtol ( GameDataSetQuery()->GetStr ( 161229 ), NULL, 10 ) ;
	if ( m_nPageHeight == 0 )
		m_nPageHeight = 40 ;
	m_Sta1943.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1943.SetFontName ( 0 ) ;
	m_Sta1943.SetWindowText ( GameDataSetQuery()->GetStr ( 161076 ) ) ;
	m_Sta1944.Init ( rect.left, rect.top, 3 ) ;
	m_strBg = "PublicBG04" ;

	return TRUE;
}

BOOL CDlgEnmState::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			if (m_iShowMode == 2)
			{
				ShowAni->Show ( m_iShowMode,
								m_Pnt.x - 2,
								m_Pnt.y - 1 ) ;
			}
			else
				ShowAni->Show ( m_iShowMode,
				m_Pnt.x,
				m_Pnt.y  ) ;
		}
		else
			return FALSE ;

		m_Sta1213.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1209.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1210.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1211.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1212.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1216.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1214.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta3073.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1219.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1215.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1218.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1220.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1217.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta3075.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta3076.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta3071.IsWindowEnabled () )
			m_Sta3071.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1933.IsWindowEnabled () )
			m_Sta1933.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1934.IsWindowEnabled () )
			m_Sta1934.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1935.IsWindowEnabled () )
			m_Sta1935.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1936.IsWindowEnabled () )
			m_Sta1936.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1938.IsWindowEnabled () )
			m_Sta1938.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta3072.IsWindowEnabled () )
			m_Sta3072.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1937.IsWindowEnabled () )
			m_Sta1937.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn1431.IsWindowEnabled () )
			m_Btn1431.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta3074.IsWindowEnabled () )
			m_Sta3074.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1939.IsWindowEnabled () )
			m_Sta1939.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1940.IsWindowEnabled () )
			m_Sta1940.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1941.IsWindowEnabled () )
			m_Sta1941.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1942.IsWindowEnabled () )
			m_Sta1942.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn1432.IsWindowEnabled () )
			m_Btn1432.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Btn2507.IsWindowEnabled () )
			m_Btn2507.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1927.IsWindowEnabled () )
			m_Sta1927.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1928.IsWindowEnabled () )
			m_Sta1928.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1929.IsWindowEnabled () )
			m_Sta1929.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1930.IsWindowEnabled () )
			m_Sta1930.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1931.IsWindowEnabled () )
			m_Sta1931.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta3.IsWindowEnabled () )
			m_Sta3.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta4.IsWindowEnabled () )
			m_Sta4.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta5.IsWindowEnabled () )
			m_Sta5.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta6.IsWindowEnabled () )
			m_Sta6.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta7.IsWindowEnabled () )
			m_Sta7.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_EnmStateImaface.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_Sta1926.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_Sta1.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta2.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_StaNobility.Show(m_Pnt.x, m_Pnt.y);
		m_EnmStateBtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnTrack.IsWindowEnabled () )
			m_BtnTrack.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnExamine.IsWindowEnabled () )
			m_BtnExamine.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1943.IsWindowEnabled () )
			m_Sta1943.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_Sta1944.IsWindowEnabled () )
			m_Sta1944.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_iShowMode == 3 )
		{
			char szName[64] = "" ;
			m_Sta1.GetWindowText ( szName, 64 ) ;
			CFriend* pFriend = g_objHero.GetFriendByName ( szName, 1 ) ;
			if ( pFriend != NULL && pFriend->GetData08 () > 0 )
			{
				m_ImgBusinessTime.Show ( m_Pnt.x, m_Pnt.y ) ;
				POINT ptCursor ;
				::GetCursorPos ( &ptCursor ) ;
				CRect rectImg ;
				::GetWindowRect ( m_ImgBusinessTime.m_hWnd, rectImg ) ;
				if ( ::PtInRect ( rectImg, ptCursor ) )
				{
					ptCursor.x = rectImg.left ;
					ptCursor.y = rectImg.top ;
					::ScreenToClient ( CDlgEnmState::GetParent ()->GetSafeHwnd (), &ptCursor ) ;
					char szTip[256] = "" ;
					sprintf ( szTip, GameDataSetQuery()->GetStr ( 129903 ), pFriend->GetData08 () ) ;
					::ShowTipText ( szTip, ptCursor.x, ptCursor.y, 10, 0xFFFFFF, 0 ) ;
				}
			}
		}

		if ( m_bBless )
		{
			CRect rectBless ;
			::GetWindowRect ( m_BtnBless.m_hWnd, rectBless ) ;
			CDlgEnmState::ScreenToClient ( rectBless ) ;
			POINT ptMouse ;
			::GetCursorPos ( &ptMouse ) ;

			IAni* pBlessAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "GodBless", EXIGENCE_IMMEDIATE ) ;
			if ( pBlessAni != NULL )
			{
				UINT uFrame = 0 ;
				if ( pBlessAni->GetFrameAmount () > 1 )
				{
					UINT uAmount = pBlessAni->GetFrameAmount () ;
					uFrame = TimeGet () / 100 % uAmount ;
				}
				if ( pBlessAni->GetFrame ( uFrame ) == NULL )
					return FALSE ;
				pBlessAni->Show ( uFrame, m_Pnt.x + rectBless.left, m_Pnt.y + rectBless.top ) ;
			}

			if ( m_BtnBless.IsMouseFocus () )
			{
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				IAni* pMsgAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pMsgAni != NULL )
				{
					CMyBitmap* pBmp = pMsgAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						RECT rectSrc = { 0, 0, nWidth, nHeight } ;
						pMsgAni->ShowEx ( 0, m_Pnt.x + rectBless.right + 10, m_Pnt.y + rectBless.bottom, &rectSrc,
										  sizeFont.iWidth * 34 + 15, sizeFont.iHeight * 6 + 10 ) ;
					}
				}
				for ( int i = 0; i < 6; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + rectBless.right + 20, m_Pnt.y + i * sizeFont.iHeight + rectBless.bottom + 5,
											0xffffff, GameDataSetQuery()->GetStr ( 160001 + i ) ) ;
				}
			}
		}

		CRect rectTip ;
		::GetWindowRect ( m_StaNobility.m_hWnd, rectTip ) ;
		POINT ptCursor ;
		::GetCursorPos ( &ptCursor ) ;
		if ( ::PtInRect ( rectTip, ptCursor ) )
		{
			CDlgEnmState::ScreenToClient ( rectTip ) ;
			::ShowTipText ( m_strTip.c_str (), m_Pnt.x + rectTip.left, m_Pnt.y + rectTip.top, 4, 0xFFFFFF, 0 ) ;
		}

		if ( m_Img1433.IsWindowEnabled () )
		{
			CRect rectBar ;
			::GetWindowRect ( m_Img1433.m_hWnd, rectBar ) ;
			CDlgEnmState::ScreenToClient ( rectBar ) ;
			IAni* pBarAni = GameDataSetQuery()->GetDataAni ( "ani/Control.ANI", "EXPball100", EXIGENCE_IMMEDIATE ) ;
			if ( pBarAni != NULL )
			{
				CMyBitmap* pBmp = pBarAni->GetFrame ( 0 ) ;
				if ( pBmp != NULL )
					pBmp->ShowEx ( m_Pnt.x + rectBar.left, m_Pnt.y + rectBar.top, NULL,
								   rectBar.right - rectBar.left, rectBar.bottom - rectBar.top ) ;
			}
		}
	}
	return TRUE ;
}

void CDlgEnmState::OnEnmstateBtnClose()
{
	CMyDialog::EnableWindow ( false ) ;
}

static void EnsSetNobility ( CMyStatic& staNobility, std::string& strTip, UCHAR ucRank )
{
	const ChawDetailInfo* pChaw = RoleDataQueryEx()->GetChawDetail ( ucRank ) ;
	if ( pChaw && ucRank > 0 )
	{
		staNobility.SetPictureID ( pChaw->strText[2].c_str () ) ;
		strTip = pChaw->strText[0] ;
	}
	else
	{
		staNobility.SetPictureID ( "InsigniaNoble01" ) ;
		strTip = GameDataSetQuery()->GetStr ( 161022 ) ;
	}
}

void CDlgEnmState::SetEnemyState(char* strEnemyName,int mode)
{
	m_iShowMode = mode;
	m_idEnemy = 0 ;
	m_strTip = "" ;
	if ( m_iShowMode == 0 || m_iShowMode == 1 || m_iShowMode == 3 || m_iShowMode == 5 || m_iShowMode == 4 )
		m_BtnExamine.EnableWindow ( true ) ;
	SetPage ( 3 ) ;

	if ( m_iShowMode == 0 || m_iShowMode == 3 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( m_iShowMode != 0 ? 129908 : 61048 ) ) ;
		CFriend* pFriend = g_objHero.GetFriendByName ( strEnemyName, m_iShowMode == 3 ) ;
		if ( pFriend != NULL )
		{
			m_EnmStateImaface.RemoveImage () ;
			m_EnmStateImaface.InsertImage ( NULL, pFriend->GetFace(), pFriend->GetLook(), true, 0xFF) ;

			m_Sta1.SetWindowText ( pFriend->GetName () ) ;
			m_Sta3.SetWindowText ( pFriend->GetProfessionalName () ) ;
			m_Sta6.SetWindowText ( pFriend->GetRankName () ) ;
			m_Sta7.SetWindowText ( pFriend->GetMate () ) ;

			char strText[64]="";
			itoa ( pFriend->GetLevel (), strText, 10 ) ;
			m_Sta2.SetWindowText ( strText ) ;
			itoa ( pFriend->GetPK (), strText, 10 ) ;
			m_Sta4.SetWindowText ( strText ) ;
			sprintf(strText,"%s",pFriend->GetSyndicateName ());
			m_Sta5.SetWindowText ( strText ) ;
			EnsSetNobility ( m_StaNobility, m_strTip, pFriend->GetNobilityRank () ) ;
			m_BtnTrack.EnableWindow ( false ) ;
			m_bBless = false ;
			m_idEnemy = pFriend->GetID () ;
			if ( pFriend->GetExtra () & 1 )
				m_bBless = true ;
		}
	}
	else if ( m_iShowMode == 4 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 127345 ) ) ;
		CContactPerson* pContact = g_objHero.GetContactByName ( strEnemyName ) ;
		if ( pContact != NULL )
		{
			m_EnmStateImaface.RemoveImage () ;
			m_EnmStateImaface.InsertImage ( NULL, pContact->GetFace (), pContact->GetLook (), true, 0xFF ) ;
			m_Sta1.SetWindowText ( pContact->GetName () ) ;
			m_Sta3.SetWindowText ( pContact->GetProfessionalName () ) ;
			m_Sta6.SetWindowText ( pContact->GetRankName () ) ;
			m_Sta7.SetWindowText ( pContact->GetMate () ) ;

			char strText[64] = "" ;
			itoa ( pContact->GetLevel (), strText, 10 ) ;
			m_Sta2.SetWindowText ( strText ) ;
			itoa ( pContact->GetPK (), strText, 10 ) ;
			m_Sta4.SetWindowText ( strText ) ;
			sprintf ( strText, "%s", pContact->GetSyndicateName () ) ;
			m_Sta5.SetWindowText ( strText ) ;
			EnsSetNobility ( m_StaNobility, m_strTip, pContact->GetNobilityRank () ) ;
			m_BtnTrack.EnableWindow ( false ) ;
			m_bBless = false ;
			m_idEnemy = pContact->GetID () ;
		}
	}
	else if ( m_iShowMode == 1 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61049 ) ) ;
		CEnemy* pEnemy = g_objHero.GetEnemyByName ( strEnemyName ) ;
		if ( pEnemy != NULL )
		{
			m_EnmStateImaface.RemoveImage () ;

			m_EnmStateImaface.InsertImage ( NULL, pEnemy->GetFace(), pEnemy->GetLook(), true, 0xFF) ;
			m_Sta1.SetWindowText ( pEnemy->GetName () ) ;
			m_Sta3.SetWindowText ( pEnemy->GetProfessionalName () ) ;
			m_Sta6.SetWindowText ( pEnemy->GetRankName () ) ;
			m_Sta7.SetWindowText ( pEnemy->GetMate () ) ;

			char strText[64] ;
			itoa ( pEnemy->GetLevel (), strText, 10 ) ;
			m_Sta2.SetWindowText ( strText ) ;
			itoa ( pEnemy->GetPK (), strText, 10 ) ;
			m_Sta4.SetWindowText ( strText ) ;

			sprintf(strText,"%s",pEnemy->GetSyndicateName ());
			m_Sta5.SetWindowText ( strText ) ;
			EnsSetNobility ( m_StaNobility, m_strTip, pEnemy->GetNobilityRank () ) ;
			m_idEnemy = pEnemy->GetID () ;
			m_BtnTrack.EnableWindow ( true ) ;
			m_bBless = false ;
			if ( pEnemy->GetExtra () & 1 )
				m_bBless = true ;
		}
	}
	else if ( m_iShowMode == 5 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 161176 ) ) ;
		CSchoolMember* pMember = g_objHero.GetSchoolMemberByName2 ( strEnemyName ) ;
		if ( pMember != NULL )
		{
			m_EnmStateImaface.RemoveImage () ;
			m_EnmStateImaface.InsertImage ( NULL, pMember->GetData44 (), pMember->GetData40 (), true, 0xFF ) ;
			m_Sta1.SetWindowText ( pMember->GetName () ) ;
			m_Sta3.SetWindowText ( pMember->GetProfession () ) ;
			m_Sta6.SetWindowText ( pMember->GetSynRank () ) ;
			m_Sta7.SetWindowText ( pMember->GetMate () ) ;

			char strText[64] = { 0 } ;
			itoa ( pMember->GetLevel (), strText, 10 ) ;
			m_Sta2.SetWindowText ( strText ) ;
			itoa ( pMember->GetPk (), strText, 10 ) ;
			m_Sta4.SetWindowText ( strText ) ;
			sprintf ( strText, "%s", pMember->GetSynName () ) ;
			m_Sta5.SetWindowText ( strText ) ;
			EnsSetNobility ( m_StaNobility, m_strTip, pMember->GetNobilityRank () ) ;
			m_idEnemy = pMember->GetID () ;
			m_BtnTrack.EnableWindow ( false ) ;
			m_bBless = false ;
			if ( pMember->GetData48 () & 1 )
				m_bBless = true ;
			m_Sta1943.EnableWindow ( true ) ;
			m_Sta1944.EnableWindow ( true ) ;
			sprintf ( strText, "%d", pMember->GetData58 () ) ;
			m_Sta1944.SetWindowText ( strText ) ;
		}
	}
}


void CDlgEnmState::SetEnemyNull(char *strName)
{
	m_EnmStateImaface.RemoveImage () ;
	m_Sta1.SetWindowText ( strName ) ;
	m_Sta2.SetWindowText ( NULL ) ;
	m_Sta3.SetWindowText ( NULL ) ;
	m_Sta4.SetWindowText ( NULL ) ;
	m_Sta5.SetWindowText ( NULL ) ;
	m_Sta6.SetWindowText ( NULL ) ;
	m_Sta7.SetWindowText ( NULL ) ;
	m_StaNobility.RemoveImage ();
}

void CDlgEnmState::SetStuInfo(char* szName)
{
	if ( szName == NULL )
		return ;
	m_strTip = "" ;
	CSchoolMember* pSchoolMember = g_objHero.GetSchoolMemberByName ( szName ) ;
	m_strName = szName ;
	SetPage ( ( pSchoolMember && pSchoolMember->GetRelation () == 4 ) ? 0 : 1 ) ;
	if ( pSchoolMember != NULL )
	{
		m_EnmStateImaface.RemoveImage () ;
		m_EnmStateImaface.InsertImage ( NULL, pSchoolMember->GetData44 (), pSchoolMember->GetData40 (), true, 0xFF ) ;
		if ( pSchoolMember->GetRelation () == 4 )
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61050 ) ) ;
		else
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61051 ) ) ;

		m_Sta1.SetWindowText ( pSchoolMember->GetName () ) ;
		char strText[128] = { 0 } ;
		itoa ( pSchoolMember->GetLevel (), strText, 10 ) ;
		m_Sta2.SetWindowText ( strText ) ;
		m_Sta1213.SetWindowText ( pSchoolMember->GetMate () ) ;
		m_Sta1209.SetWindowText ( pSchoolMember->GetProfession () ) ;
		itoa ( pSchoolMember->GetPk (), strText, 10 ) ;
		m_Sta1210.SetWindowText ( strText ) ;
		sprintf ( strText, "%s", pSchoolMember->GetSynName () ) ;
		m_Sta1211.SetWindowText ( strText ) ;
		m_Sta1212.SetWindowText ( pSchoolMember->GetSynRank () ) ;
		sprintf ( strText, "%d", pSchoolMember->GetData58 () ) ;
		m_Sta1216.SetWindowText ( strText ) ;

		if ( m_nPage == 0 )
		{
			std::string strNum ;
			pSchoolMember->GetData54Str ( strNum ) ;
			m_Sta1214.SetWindowText ( strNum.c_str () ) ;
			UCHAR ucData4A = pSchoolMember->GetData4A () ;
			if ( ucData4A == 0 )
			{
				BOOL bOver = FALSE ;
				CPotencyShare* pShare = g_objHero.QueryPotencyShare () ;
				if ( pShare != NULL )
				{
					DWORD dwBand = FeatureHubQuery ()->GetDataA0 () < 0 ? 0 : FeatureHubQuery ()->GetDataA0 () ;
					if ( pShare->GetPotency () > dwBand )
					{
						sprintf ( strText, GameDataSetQuery()->GetStr ( 161239 ) ) ;
						bOver = TRUE ;
					}
				}
				if ( !bOver )
				{
					sprintf ( strText, "%d", FeatureHubQuery ()->GetDataA0 () < 0 ? 0 : FeatureHubQuery ()->GetDataA0 () ) ;
					m_Sta3073.SetWindowText ( strText ) ;
					m_Sta1937.EnableWindow ( true ) ;
				}
				else
				{
					m_Sta3075.SetWindowText ( strText ) ;
					m_Sta1937.EnableWindow ( false ) ;
					m_Btn1431.EnableWindow ( false ) ;
				}
			}
			else
			{
				sprintf ( strText, GameDataSetQuery()->GetStr ( 161205 ), ucData4A ) ;
				m_Sta3075.SetWindowText ( strText ) ;
				m_Sta1937.EnableWindow ( false ) ;
				m_Btn1431.EnableWindow ( false ) ;
			}
		}
		else if ( m_nPage == 1 )
		{
			sprintf ( strText, "%d", FeatureHubQuery ()->GetLevelBand ( pSchoolMember->GetLevel () ) ) ;
			m_Sta1219.SetWindowText ( strText ) ;
			std::string strNum ;
			pSchoolMember->GetData54Str ( strNum ) ;
			m_Sta1215.SetWindowText ( strNum.c_str () ) ;
			UCHAR ucData4A = pSchoolMember->GetData4A () ;
			if ( ucData4A != 0 )
			{
				sprintf ( strText, GameDataSetQuery()->GetStr ( 161205 ), ucData4A ) ;
				m_Sta3076.SetWindowText ( strText ) ;
				m_Sta1940.EnableWindow ( false ) ;
				m_Sta1941.EnableWindow ( false ) ;
				m_Sta1942.EnableWindow ( false ) ;
				m_Btn2507.EnableWindow ( false ) ;
			}
			else
			{
				sprintf ( strText, GameDataSetQuery()->GetStr ( 161143 ), ( double )pSchoolMember->GetData5C () ) ;
				m_Sta1217.SetWindowText ( strText ) ;
				sprintf ( strText, GameDataSetQuery()->GetStr ( 161086 ), pSchoolMember->GetData60 () ) ;
				m_Sta1218.SetWindowText ( strText ) ;
				sprintf ( strText, GameDataSetQuery()->GetStr ( 161087 ), ( double )pSchoolMember->GetData64 () ) ;
				m_Sta1220.SetWindowText ( strText ) ;
			}
		}

		EnsSetNobility ( m_StaNobility, m_strTip, pSchoolMember->GetNobilityRank () ) ;
		m_bBless = false ;
		m_idEnemy = pSchoolMember->GetID () ;
		if ( pSchoolMember->GetData48 () & 1 )
			m_bBless = true ;
	}
}

void CDlgEnmState::OnBtnTrack()
{
	if ( g_objHero.GetData11D8 () )
	{
		if ( m_idEnemy != 0 )
			g_objHero.SendAction25A1 ( m_idEnemy ) ;
	}
	else
		::PostCmd ( ENS_CMD_TRACK, ENS_TRACK_STR ) ;
}

void CDlgEnmState::OnBtnExamine()
{
	if ( m_idEnemy == 0 )
		return ;
	g_idViewPlayer = m_idEnemy ;
	SAFE_DELETE ( g_pViewPlayer ) ;
	if ( !g_objHero.m_objPlayerDummy.LockDummy ( m_idEnemy, 0, 0 ) )
		g_objHero.SendAction266D ( m_idEnemy ) ;
}

void CDlgEnmState::SetPage(int nPage)
{
	int nOffset = 0 ;
	if ( nPage == 1 )
	{
		if ( m_nPage != 1 )
			nOffset = m_nPageHeight ;
	}
	else if ( nPage == 3 || nPage == 0 )
	{
		if ( m_nPage == 1 )
			nOffset = -m_nPageHeight ;
	}
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	POINT pt = { rect.left, rect.top } ;
	::ScreenToClient ( gpDlgShell->m_hWnd, &pt ) ;
	MoveWindow ( pt.x, pt.y, rect.right - rect.left, rect.bottom - rect.top + nOffset, TRUE ) ;
	::GetWindowRect ( m_BtnExamine.m_hWnd, rect ) ;
	CDlgEnmState::ScreenToClient ( rect ) ;
	m_BtnExamine.MoveWindow ( rect.left, rect.top + nOffset, rect.right - rect.left, rect.bottom - rect.top, FALSE ) ;
	m_Sta1213.SetWindowText ( NULL ) ;
	m_Sta1209.SetWindowText ( NULL ) ;
	m_Sta1210.SetWindowText ( NULL ) ;
	m_Sta1211.SetWindowText ( NULL ) ;
	m_Sta1212.SetWindowText ( NULL ) ;
	m_Sta1216.SetWindowText ( NULL ) ;
	m_Sta1214.SetWindowText ( NULL ) ;
	m_Sta3073.SetWindowText ( NULL ) ;
	m_Sta3075.SetWindowText ( NULL ) ;
	m_Sta1219.SetWindowText ( NULL ) ;
	m_Sta1215.SetWindowText ( NULL ) ;
	m_Sta1218.SetWindowText ( NULL ) ;
	m_Sta1220.SetWindowText ( NULL ) ;
	m_Sta1217.SetWindowText ( NULL ) ;
	m_Sta3076.SetWindowText ( NULL ) ;
	m_Btn1431.SetCurFrame ( 0 ) ;
	m_Btn2507.SetCurFrame ( 0 ) ;
	m_Btn1432.SetCurFrame ( 0 ) ;

	BOOL bPage0 = FALSE ;
	BOOL bSchool = FALSE ;
	BOOL bPage1 = FALSE ;
	BOOL bPerson = FALSE ;
	if ( nPage == 0 || nPage == 1 )
	{
		bSchool = TRUE ;
		if ( nPage == 0 )
		{
			m_nPage = 0 ;
			bPage0 = TRUE ;
		}
		else
		{
			m_nPage = 1 ;
			bPage1 = TRUE ;
			m_strBg = "hierohierdi" ;
		}
		m_BtnExamine.EnableWindow ( true ) ;
	}
	else if ( nPage == 3 )
	{
		m_nPage = 3 ;
		bPerson = TRUE ;
	}
	m_Sta3071.EnableWindow ( bSchool ) ;
	m_Sta1933.EnableWindow ( bSchool ) ;
	m_Sta1934.EnableWindow ( bSchool ) ;
	m_Sta1935.EnableWindow ( bSchool ) ;
	m_Sta1936.EnableWindow ( bSchool ) ;
	m_Sta1938.EnableWindow ( bSchool ) ;
	m_Sta3072.EnableWindow ( bPage0 ) ;
	m_Sta1937.EnableWindow ( bPage0 ) ;
	m_Btn1431.EnableWindow ( bPage0 ) ;
	m_Sta3074.EnableWindow ( bPage1 ) ;
	m_Sta1939.EnableWindow ( bPage1 ) ;
	m_Sta1940.EnableWindow ( bPage1 ) ;
	m_Sta1941.EnableWindow ( bPage1 ) ;
	m_Sta1942.EnableWindow ( bPage1 ) ;
	m_Img1433.EnableWindow ( bPage1 ) ;
	m_Btn1432.EnableWindow ( bPage1 ) ;
	m_Btn2507.EnableWindow ( bPage1 ) ;
	m_Sta1927.EnableWindow ( bPerson ) ;
	m_Sta1928.EnableWindow ( bPerson ) ;
	m_Sta1929.EnableWindow ( bPerson ) ;
	m_Sta1930.EnableWindow ( bPerson ) ;
	m_Sta1931.EnableWindow ( bPerson ) ;
	m_Sta3.EnableWindow ( bPerson ) ;
	m_Sta4.EnableWindow ( bPerson ) ;
	m_Sta5.EnableWindow ( bPerson ) ;
	m_Sta6.EnableWindow ( bPerson ) ;
	m_Sta7.EnableWindow ( bPerson ) ;
	m_Sta1943.EnableWindow ( false ) ;
	m_Sta1944.EnableWindow ( false ) ;
}

void CDlgEnmState::OnBtnGraduate()
{
	CDlgEnmState::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENS_ON_SCHOOL, 1 ) ;
}

void CDlgEnmState::OnBtnTeacCkgx()
{
	CDlgEnmState::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENS_ON_TEAC_CKGX, 0 ) ;
	EnableWindow ( false ) ;
}

void CDlgEnmState::OnBtnTeacKaichu()
{
	CDlgEnmState::GetParent ()->PostMessage ( WM_MY_MESSAGE, ENS_ON_SCHOOL, 2 ) ;
	EnableWindow ( false ) ;
}
