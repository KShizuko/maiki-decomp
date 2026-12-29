#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery.h"
#include "DlgSetup_Hotkey.h"

#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "Hero.h"
#include "MonsterFace.h"
#include "FeatureHub.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define		MY_QUERY_ROLE		1
#define		MY_QUERY_WEAPON		2
#define		MY_QUERY_MISSION	3
#define		MY_QUERY_SKILL		4
#define		MY_QUERY_TITLE		5

#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const int	QRY_NPCBUY_FIX		= 0x1C ;
const int	QRY_DLG_QUERY		= 4 ;
const int	QRY_MSG_CD			= 0xCD ;
const int	QRY_MSG_E5			= 0xE5 ;
const int	QRY_ICON_DROP		= 0x13 ;
const int	QRY_IDD_SKILL		= 0x88 ;
const int	QRY_MSG_11F			= 0x11F ;
const int	QRY_MSG_133			= 0x133 ;
const int	QRY_MSG_134			= 0x134 ;
const int	QRY_IDD_478			= 0x1DE ;

static void QryPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgQuery::CDlgQuery(CWnd* pParent )
	: CMyDialog(CDlgQuery::IDD, pParent)
{
	m_bLoad = false ;
	m_bMouseMove = false;
	m_btCurChildDlgID = 0 ;
	m_btLastDlgID = 0 ;
}


void CDlgQuery::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1028, m_BtnHelp);
	DDX_Control(pDX, IDC_CHK_SKILL, m_ChkSkill);
	DDX_Control(pDX, IDC_CHK_ROLE, m_ChkRole);
	DDX_Control(pDX, IDC_CHK_EQUIP, m_ChkEquip);
	DDX_Control(pDX, IDC_CHK_TSKILL, m_ChkTSkill);
	DDX_Control(pDX, 1024, m_StaTitle);
	DDX_Control(pDX, IDC_QUERY_CLOSE, m_QueryCloseBtn);
}

BEGIN_MESSAGE_MAP(CDlgQuery, CMyDialog)
	ON_BN_CLICKED(IDC_QUERY_CLOSE, OnQueryClose)
	ON_BN_CLICKED(IDC_CHK_EQUIP, OnChkEquip)
	ON_BN_CLICKED(IDC_CHK_ROLE, OnChkRole)
	ON_BN_CLICKED(IDC_CHK_SKILL, OnChkSkill)
	ON_BN_CLICKED(IDC_CHK_TSKILL, OnChkTskill)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(1028, OnBtnHelp)
END_MESSAGE_MAP()

BOOL CDlgQuery::Show()
{
	if ( CMyDialog::Show () )
	{
		CString strKey ;
		CString strTip ;
		GetHotkeyText ( 1, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery()->GetStr(10735), ( LPCTSTR )strKey ) ;
		m_ChkEquip.SetTipShow ( ( char* )( LPCTSTR )strTip ) ;
		GetHotkeyText ( 0, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery()->GetStr(10736), ( LPCTSTR )strKey ) ;
		m_ChkRole.SetTipShow ( ( char* )( LPCTSTR )strTip ) ;
		GetHotkeyText ( 6, &strKey ) ;
		strTip.Format ( "%s(%s)", GameDataSetQuery()->GetStr(10737), ( LPCTSTR )strKey ) ;
		m_ChkSkill.SetTipShow ( ( char* )( LPCTSTR )strTip ) ;
		m_ChkTSkill.SetTipShow ((char*)GameDataSetQuery()->GetStr(10738));
		CDlgQuery::ShowCurDlg( m_btCurChildDlgID ) ;
	}
	if ( m_bLoad && m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
												  m_strBg.c_str (),
												  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		}
		else
			return false ;
		ShowChildDlg () ;

		m_StaTitle.Show(m_Pnt.x,m_Pnt.y);

		m_ChkRole.Show(m_Pnt.x, m_Pnt.y);
		m_ChkEquip.Show(m_Pnt.x, m_Pnt.y);
		m_ChkSkill.Show(m_Pnt.x, m_Pnt.y);
		m_ChkTSkill.Show(m_Pnt.x, m_Pnt.y);
		m_QueryCloseBtn.Show( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show( m_Pnt.x, m_Pnt.y ) ;

		if(m_btCurChildDlgID ==2 || m_btCurChildDlgID == 3)
		{
			m_DlgSkill.ShowSkillInfo ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}

BOOL CDlgQuery::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_QueryCloseBtn.Init ( rect.left, rect.top, "PublicBtnClose" );
	m_QueryCloseBtn.SetEffectType ( 1 ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" );
	m_BtnHelp.SetEffectType ( 1 ) ;

	m_ChkEquip.Init(rect.left,rect.top,"RoleInfoEquip",2);
	m_ChkEquip.SetEffectType ( 2 ) ;
	m_ChkRole.Init(rect.left,rect.top,"RoleInfo",2);
	m_ChkRole.SetEffectType ( 2 ) ;
	m_ChkSkill.Init(rect.left,rect.top,"RoleInfoSkill",2);
	m_ChkSkill.SetEffectType ( 2 ) ;
	m_ChkTSkill.Init(rect.left,rect.top,"RoleInfoCount",2);
	m_ChkTSkill.SetEffectType ( 2 ) ;

	m_StaTitle.Init( rect.left,rect.top, 3 );
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetStaticPosType(1);

	m_DlgEquip.Register(IDD_DIALOG_EQUIP,this,2,0);
	m_DlgEquip.ShowWindow(SW_SHOW);

	m_DlgRole.Register(IDD_DIALOG_QUERY_ROLE,this,2,0);
	m_DlgRole.ShowWindow(SW_SHOW);

	m_DlgSkill.Register(IDD_DIALOG_SKILL,this,2,0);
	m_DlgSkill.ShowWindow(SW_SHOW);

	m_DlgCount.Register ( QRY_IDD_478, this, 2, 0 ) ;
	m_DlgCount.ShowWindow ( SW_SHOW ) ;

	m_bLoad = true ;

	m_strBg = "RoleInfoBG01" ;

	return TRUE;
}

void CDlgQuery::OnQueryClose()
{
	switch ( m_btCurChildDlgID )
	{
	case 0:
		QryPlayLayoutSound ( &m_DlgEquip, IDD_DIALOG_EQUIP, "SoundClose" ) ;
		break ;
	case 1:
		QryPlayLayoutSound ( &m_DlgRole, CDlgQuery_Role::IDD, "SoundClose" ) ;
		break ;
	case 2:
		QryPlayLayoutSound ( &m_DlgSkill, QRY_IDD_SKILL, "SoundClose" ) ;
		break ;
	}
	this->GetParent()->PostMessage(WM_MY_MESSAGE,QRY_NPCBUY_FIX,QRY_DLG_QUERY);
	this->GetParent()->PostMessage(WM_MY_MESSAGE,QRY_MSG_CD,0);
	this->GetParent()->PostMessage(WM_MY_MESSAGE,QRY_MSG_11F,0);
	CDlgQuery::EnableWindow( false ) ;
}



LRESULT CDlgQuery::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			if ( wParam == false )
			{
				CDlgQuery::HideCurDlg( m_btCurChildDlgID ) ;
				CDlgQuery::GetParent()->PostMessage(WM_MY_MESSAGE,QRY_MSG_E5,3);
			}
			else
			{
				FeatureHubQuery ()->Send1032_6B () ;
				CRect rect ;
				CMyDialog::GetDlgRect ( rect ) ;
				m_ChkEquip.SetTipShow ((char*)"");
				m_ChkRole.SetTipShow ((char*)"");
				m_ChkSkill.SetTipShow ((char*)"");
				m_ChkTSkill.SetTipShow ((char*)"");
				m_DlgEquip.EnableWindow ( false ) ;
				m_DlgRole.EnableWindow ( false ) ;
				m_DlgSkill.EnableWindow ( false ) ;
				m_DlgCount.EnableWindow ( false ) ;
			}
			if ( !m_bShow )
				CDlgQuery::SetAddPoint () ;
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true ;
			else if ( wParam == 2 )
			{
				CDlgQuery::OnQueryClose () ;
				return true ;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		if ( wParam != QRY_ICON_DROP )
			CDlgQuery::GetParent()->PostMessage(WM_MY_MESSAGE,wParam,lParam);
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery::ShowCurDlg(BYTE btCurDlgID)
{
	switch(btCurDlgID)
	{
	case 0:
		m_DlgEquip.EnableWindow();
		break;
	case 1:
		m_DlgRole.EnableWindow();
		break;
	case 2:
		m_DlgSkill.EnableWindow();
		break;
	case 3:
		break;
	case 4:
		m_DlgCount.EnableWindow () ;
		break;
	default:
		break;
	}
}

void CDlgQuery::HideCurDlg(BYTE btCurDlgID)
{
	switch(btCurDlgID)
	{
	case 0:
		m_DlgEquip.EnableWindow(false);
		break;
	case 1:
		m_DlgRole.EnableWindow(false);
		break;
	case 2:
		m_DlgSkill.EnableWindow(false);
		break;
	case 3:
		break;
	case 4:
		m_DlgCount.EnableWindow ( false ) ;
		break;
	default:
		break;
	}
}

void CDlgQuery::ShowChildDlg()
{
	switch( m_btCurChildDlgID )
	{
	case 0:
		if ( !m_DlgEquip.IsWindowEnabled () )
			m_DlgEquip.EnableWindow ( true ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61004 ) ) ;
		m_DlgEquip.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 1:
		if ( !m_DlgRole.IsWindowEnabled () )
			m_DlgRole.EnableWindow ( true ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61005 ) ) ;
		m_DlgRole.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 2:
		if ( !m_DlgSkill.IsWindowEnabled () )
			m_DlgSkill.EnableWindow ( true ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61006 ) ) ;
		m_DlgSkill.Show(m_Pnt.x,m_Pnt.y);
		break;
	case 3:
		break;
	case 4:
		if ( !m_DlgCount.IsWindowEnabled () ) m_DlgCount.EnableWindow ( true ) ;
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 10738 ) ) ;
		m_DlgCount.Show ( m_Pnt.x, m_Pnt.y ) ;
		break;
	default:
		break;
	}
}

void CDlgQuery::PopupCurChk()
{
	switch(m_btCurChildDlgID)
	{
	case 0:
		m_ChkEquip.SetCheckValue(0);
		break;
	case 1:
		m_ChkRole.SetCheckValue(0);
		break;
	case 2:
		m_ChkSkill.SetCheckValue(0);
		break;
	case 3:
		break;
	case 4:
		m_ChkTSkill.SetCheckValue(0);
		break;
	default:
		break;
	}
}


void CDlgQuery::SetAddPoint()
{
}

void CDlgQuery::OnChkEquip()
{
	if (m_ChkEquip.GetCheckValue() == 1)
	{
		HideCurDlg(m_btCurChildDlgID);
		PopupCurChk();
		m_btCurChildDlgID = 0;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkEquip.SetCheckValue(1);
}

void CDlgQuery::OnChkRole()
{
	if (m_ChkRole.GetCheckValue() == 1)
	{
		HideCurDlg(m_btCurChildDlgID);
		PopupCurChk();
		m_btCurChildDlgID = 1;
		ShowCurDlg(m_btCurChildDlgID);
	}
	else
		m_ChkRole.SetCheckValue(1);
    this->GetParent()->PostMessage(WM_MY_MESSAGE,QRY_NPCBUY_FIX,QRY_DLG_QUERY);
}

void CDlgQuery::OnChkSkill()
{
	if (m_ChkSkill.GetCheckValue() == 1)
	{
		HideCurDlg(m_btCurChildDlgID);
		PopupCurChk();
		m_btCurChildDlgID = 2;
		ShowCurDlg(m_btCurChildDlgID);
		m_DlgSkill.SetMagicSkill();
	}
	else
		m_ChkSkill.SetCheckValue(1);
	this->GetParent()->PostMessage(WM_MY_MESSAGE,QRY_NPCBUY_FIX,QRY_DLG_QUERY);
}

void CDlgQuery::OnChkTskill()
{
	if (m_ChkTSkill.GetCheckValue() == 1)
	{
		PopupCurChk();
		g_objHero.QueryMonsterFace ()->QuerySpecial ( false, 1 ) ;
	}
	else
		m_ChkTSkill.SetCheckValue(1);
}

void CDlgQuery::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgQuery::OnBtnHelp()
{
}

void CDlgQuery::BeforeClose()
{
	m_btLastDlgID = m_btCurChildDlgID ;
}

void CDlgQuery::AfterOpen()
{
	switch ( m_btLastDlgID )
	{
	case 0:
		CDlgQuery::GetParent()->PostMessage(WM_MY_MESSAGE,QRY_MSG_133,0);
		break ;
	case 2:
		CDlgQuery::GetParent()->PostMessage(WM_MY_MESSAGE,QRY_MSG_134,0);
		break ;
	}
}
