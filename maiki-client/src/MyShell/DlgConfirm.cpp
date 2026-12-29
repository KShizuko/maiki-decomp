#include "stdafx.h"
#include "MyShell.h"
#include "DlgConfirm.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "GameMsg.h"
#include "GamePlayerset.h"
#include "Item.h"
#include "Shop.h"
#include "SayHello.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "SynPrompt.h"
#include "3DGameMap.h"
#include "CastleManager.h"
#include "CorpsWar.h"
#include "Nobility.h"
#include "FeatureHub.h"
#include "SynTotem.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CFont*	g_pGameFont ;

const float _DLG_WIDTH = 126.0;
const float _DLG_WIDTH_WIDE = 204.0;

const int	CFM_TRADE_ACCEPT			= 0x20 ;
const int	CFM_TEAMJOIN_ACCEPT			= 0x2D ;
const int	CFM_TEAMINVITE_ACCEPT		= 0x2E ;
const int	CFM_TEAMDISMISS_ACCEPT		= 0x30 ;
const int	CFM_FRIENDDEL_ACCEPT		= 0x31 ;
const int	CFM_FRIENDADD_ACCEPT		= 0x32 ;
const int	CFM_TALKDEL_ACCEPT			= 0x33 ;
const int	CFM_FACTIONSUB_ACCEPT		= 0x34 ;
const int	CFM_FACTIONINVITE_ACCEPT	= 0x3F ;
const int	CFM_FACTIONJOIN_ACCEPT		= 0x40 ;
const int	CFM_MONEYDROP_ACCEPT		= 0x41 ;
const int	CFM_FACTIONOUT_ACCEPT		= 0x42 ;
const int	CFM_FACTIONDEL_ACCEPT		= 0x43 ;
const int	CFM_BOOTHOPEN_ACCEPT		= 0x5B ;
const int	CFM_MPCBOOTHADD_ACCEPT		= 0x5C ;
const int	CFM_MPCBOOTHCHG_ACCEPT		= 0x5F ;
const int	CFM_MPCCOURT_ACCEPT			= 0x64 ;
const int	CFM_IMPTITEM_ACCEPT			= 0x6E ;
const int	CFM_DROPITEM_ACCEPT			= 0x6F ;
const int	CFM_TACKOFF_ACCEPT			= 0x70 ;
const int	CFM_JOINDICE_ACCEPT			= 0x74 ;
const int	CFM_OUTDICE_ACCEPT			= 0x75 ;
const int	CFM_ENEMYDEL_ACCEPT			= 0x78 ;
const int	CFM_RESOURCE_ACCEPT			= 0x7E ;
const int	CFM_EXIT_ACCEPT				= 0x81 ;
const int	CFM_EXIT_REFUSE				= 0x82 ;
const int	CFM_ROLECREATE_ACCEPT		= 0x86 ;
const int	CFM_ROLECREATE_REFUSE		= 0x87 ;
const int	CFM_SPLITITEM_ACCEPT		= 0x88 ;
const int	CFM_TEACHER_ACCEPT			= 0x94 ;
const int	CFM_STUDENT_ACCEPT			= 0x95 ;
const int	CFM_MONSTERDROP_ACCEPT		= 0x9F ;
const int	CFM_CHECKOUTEGG_ACCEPT		= 0xA0 ;
const int	CFM_FACTION_ADDALLYOK		= 0xA6 ;
const int	CFM_MSG_1B	= 0x1B ;
const int	CFM_MSG_23	= 0x23 ;
const int	CFM_MSG_97	= 0x97 ;
const int	CFM_MSG_A1	= 0xA1 ;
const int	CFM_MSG_A6	= 0xA6 ;
const int	CFM_MSG_AF	= 0xAF ;
const int	CFM_MSG_B0	= 0xB0 ;
const int	CFM_MSG_B6	= 0xB6 ;
const int	CFM_MSG_B7	= 0xB7 ;
const int	CFM_MSG_B9	= 0xB9 ;
const int	CFM_MSG_BB	= 0xBB ;
const int	CFM_MSG_BC	= 0xBC ;
const int	CFM_MSG_CB	= 0xCB ;
const int	CFM_MSG_CE	= 0xCE ;
const int	CFM_MSG_D0	= 0xD0 ;
const int	CFM_MSG_D3	= 0xD3 ;
const int	CFM_MSG_D4	= 0xD4 ;
const int	CFM_MSG_D7	= 0xD7 ;
const int	CFM_MSG_D9	= 0xD9 ;
const int	CFM_MSG_DB	= 0xDB ;
const int	CFM_MSG_E2	= 0xE2 ;
const int	CFM_MSG_E3	= 0xE3 ;
const int	CFM_MSG_E4	= 0xE4 ;
const int	CFM_MSG_E7	= 0xE7 ;
const int	CFM_MSG_E9	= 0xE9 ;
const int	CFM_MSG_EC	= 0xEC ;
const int	CFM_MSG_F3	= 0xF3 ;
const int	CFM_MSG_F4	= 0xF4 ;
const int	CFM_MSG_F5	= 0xF5 ;
const int	CFM_MSG_F7	= 0xF7 ;
const int	CFM_MSG_F8	= 0xF8 ;
const int	CFM_MSG_F9	= 0xF9 ;
const int	CFM_MSG_FC	= 0xFC ;
const int	CFM_MSG_FF	= 0xFF ;
const int	CFM_MSG_104	= 0x104 ;
const int	CFM_MSG_109	= 0x109 ;
const int	CFM_MSG_10A	= 0x10A ;
const int	CFM_MSG_10B	= 0x10B ;
const int	CFM_MSG_10C	= 0x10C ;
const int	CFM_FOCUS_NAME = 0x465 ;

static const char* CfmFont() { return GameDataSetQuery()->GetStr(50000); }

static void CfmPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgConfirm::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgConfirm::CDlgConfirm(CWnd* pParent )
	: CMyDialog(CDlgConfirm::IDD, pParent)
{
	m_nEdtNum = 0 ;
	m_nLine = 0 ;
	m_dwData17C = 0 ;
	m_dwData0E8 = 0 ;
	m_bData0E4 = 0 ;
	m_bData5A8 = 0 ;
	memset ( m_strText, 0, sizeof ( m_strText ) ) ;
	memset ( m_strText2, 0, sizeof ( m_strText2 ) ) ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
	memset ( m_szText428, 0, sizeof ( m_szText428 ) ) ;
	CMyDialog::AddKeyDlg ( this ) ;
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgConfirm::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1106, m_ConfirmBtnExercise);
	DDX_Control(pDX, 1105, m_ConfirmBtnPartner);
	DDX_Control(pDX, 1103, m_ConfirmBtnRegister);
	DDX_Control(pDX, 2511, m_ConfirmStaRole);
	DDX_Control(pDX, 1144, m_ConfirmImg);
	DDX_Control(pDX, 1199, m_ConfirmEdtData);
	DDX_Control(pDX, 1200, m_ConfirmEdtName);
	DDX_Control(pDX, 1143, m_ConfirmBtnOk ) ;
	DDX_Control(pDX, 1102, m_ConfirmBtnCancel ) ;
	DDX_Control(pDX, 1104, m_ConfirmBtnSpecial ) ;
}

BEGIN_MESSAGE_MAP(CDlgConfirm, CMyDialog)
	ON_BN_CLICKED(1143, OnConfirmBtnOk)
	ON_BN_CLICKED(1102, OnConfirmBtnCancel)
	ON_EN_CHANGE(1199, OnChangeConfirmEdtData)
	ON_BN_CLICKED(1104, OnConfirmBtnSpecial)
	ON_BN_CLICKED(1103, OnConfirmBtnRegister)
	ON_BN_CLICKED(1105, OnConfirmBtnPartner)
	ON_BN_CLICKED(1106, OnConfirmBtnExercise)
END_MESSAGE_MAP()

BOOL CDlgConfirm::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	m_nWidth = rect.right - rect.left ;

	m_ConfirmEdtData.Init ( rect.left, rect.top ) ;
	m_ConfirmEdtData.SetLimitText ( 12 ) ;

	m_ConfirmEdtName.Init(rect.left, rect.top );
	m_ConfirmEdtName.SetLimitText(15);
	m_ConfirmBtnOk.Init ( rect.left, rect.top, "PublicConfirm" );
	m_ConfirmBtnOk.SetEffectType ( 2 ) ;
	m_ConfirmBtnCancel.Init ( rect.left, rect.top, "PublicCancel" );
	m_ConfirmBtnCancel.SetEffectType ( 2 ) ;
	m_ConfirmBtnSpecial.Init ( rect.left, rect.top, "Exercise" );
	m_ConfirmBtnSpecial.SetEffectType ( 2 ) ;
	m_ConfirmBtnSpecial.EnableWindow ( false ) ;
	m_ConfirmBtnExercise.Init ( rect.left, rect.top, "" ) ;
	m_ConfirmBtnExercise.SetEffectType ( 2 ) ;
	m_ConfirmBtnExercise.EnableWindow ( false ) ;
	m_ConfirmImg.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_ConfirmImg.EnableWindow ( false ) ;

	m_ConfirmBtnOk.GetWindowRect ( m_rcBtnOk ) ;
	m_ConfirmBtnCancel.GetWindowRect ( m_rcBtnCancel ) ;
	m_ConfirmBtnSpecial.GetWindowRect ( m_rcBtnSpecial ) ;
	m_ConfirmEdtName.GetWindowRect ( m_rcEdtName ) ;
	m_ConfirmBtnExercise.GetWindowRect ( m_rcBtnExercise ) ;
	m_ConfirmBtnRegister.Init ( rect.left, rect.top, "Avo_but_qwsfdj" ) ;
	m_ConfirmBtnPartner.Init ( rect.left, rect.top, "TradePartner" ) ;
	m_rcEdtName.right += m_ConfirmEdtName.GetWidth () ;
	m_rcEdtName.bottom += m_ConfirmEdtName.GetHeight () ;
	m_rcBtnOk.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcBtnCancel.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcBtnSpecial.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcEdtName.OffsetRect ( -rect.left, -rect.top ) ;
	m_rcBtnExercise.OffsetRect ( -rect.left, -rect.top ) ;

	m_ConfirmStaRole.Init ( rect.left, rect.top ) ;
	m_ConfirmStaRole.SetWindowText ( "" ) ;
	CRect rcRole ;
	::GetWindowRect ( m_ConfirmStaRole.m_hWnd, rcRole ) ;
	CPoint ptRole ( rcRole.left, rcRole.top ) ;
	::ScreenToClient ( CDlgConfirm::GetParent ()->m_hWnd, &ptRole ) ;
	m_ptRole = ptRole ;

	return TRUE;
}

LRESULT CDlgConfirm::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		m_nEdtNum = 0;
		m_ConfirmEdtData.SetFocus();
		if (!wParam)
		{
			const char* pszIndex = NULL ;
			switch ( m_uType )
			{
			case MONEYDROP_CONFIRM:		pszIndex = "SoundDropMoneyClose" ;	break ;
			case FRIENDDEL_CONFIRM:		pszIndex = "SoundDelFriendClose" ;	break ;
			case FACTIONDEL_CONFIRM:	pszIndex = "SoundFactionDelClose" ;	break ;
			case ENEMYDEL_CONFIRM:		pszIndex = "SoundDelEnemyClose" ;	break ;
			case EXIT_CONFIRM:
				if ( m_TargetID == 0 )
					pszIndex = "SoundExitClose" ;
				else if ( m_TargetID == 1 )
					pszIndex = "SoundReloginClose" ;
				break ;
			case TEAMDISMISS_CONFIRM:
				if ( m_TargetID == 0 )
					pszIndex = "SoundTeamDismissClose" ;
				else
					pszIndex = "SoundTeamLeaveClose" ;
				break ;
			case CONFIRM_TYPE_37:		pszIndex = "SoundOutBroodEggClose" ;	break ;
			case CONFIRM_TYPE_38:		pszIndex = "SoundRenameClose" ;		break ;
			case CONFIRM_TYPE_39:		pszIndex = "SoundMonsterForgetSkillClose" ;	break ;
			case CONFIRM_TYPE_40:		pszIndex = "SoundBroodEggClose" ;	break ;
			case CONFIRM_TYPE_69:		pszIndex = "SoundDropMonsterClose" ;	break ;
			case 223:					pszIndex = "SoundDepotPass" ;		break ;
			default:
				break ;
			}
			if ( pszIndex )
				CfmPlaySound ( this, pszIndex ) ;
			m_setKeyword.clear () ;
			this->NotifyClose () ;
			m_SimpleRole.Reset () ;
			if ( m_bData0E4 && g_objHero.m_ucData6394 )
			{
				g_objHero.ActTable ( 3, 0 ) ;
				g_objHero.m_ucData6394 = 0 ;
				m_bData0E4 = 0 ;
			}
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgConfirm::OnConfirmBtnCancel () ;
			return true ;
		}

	}
	else if ( message == CFM_FOCUS_NAME )
	{
		m_ConfirmEdtName.SetFocus () ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgConfirm::NotifyClose()
{
	if ( g_objHero.m_dwData5338 )
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MSG_FC, 0 ) ;
}

void CDlgConfirm::OnConfirmBtnOk()
{
	if ( !m_bCreated )
		return ;
	if ( m_ConfirmImg.IsWindowEnabled () )
	{
		m_ConfirmImg.RemoveImage () ;
		m_ConfirmImg.EnableWindow ( false ) ;
	}

	if(m_ConfirmEdtName.IsWindowVisible())
	{
		char szName[64];
		m_ConfirmEdtName.GetWindowText(szName,sizeof(szName));
		if(!StringCheck(szName))
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(100500));
			m_ConfirmEdtName.SetWindowText("");
			return;
		}
	}

	switch ( m_uType )
	{
	case TRADE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TRADE_ACCEPT ) ;
		break ;
	case TEAMJOIN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TEAMJOIN_ACCEPT ) ;
		break ;
	case TEAMINVITE_CONFIRM:
		if ( m_TargetID == g_objHero.GetID () )
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TEAMINVITE_ACCEPT, 10 ) ;
		else
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TEAMINVITE_ACCEPT ) ;
		break ;
	case FACTIONJOIN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTIONJOIN_ACCEPT ) ;
		break ;
	case FACTIONINVITE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTIONINVITE_ACCEPT ) ;
		break ;
	case MONEYDROP_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MONEYDROP_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case FRIENDDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FRIENDDEL_ACCEPT, m_TargetID ) ;
		break ;
	case FRIENDADD_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FRIENDADD_ACCEPT, m_TargetID ) ;
		break ;
	case TALKDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TALKDEL_ACCEPT ) ;
		break ;
	case FACTIONOUT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTIONOUT_ACCEPT ) ;
		break ;
	case FACTIONSUB_CONFIRM:
		if ( m_nEdtNum > 0 && (DWORD)m_nEdtNum <= g_objHero.GetMoney () )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTIONSUB_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case MPCBOOTHADD_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MPCBOOTHADD_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case MPCBOOTHCHG_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MPCBOOTHCHG_ACCEPT, m_nEdtNum ) ;
		}
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break ;
	case FACTIONDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTIONDEL_ACCEPT ) ;
		break ;
	case BOOTHOPEN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_BOOTHOPEN_ACCEPT, m_TargetID ) ;
		break ;
	case MPCCOURT_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MPCCOURT_ACCEPT, m_TargetID ) ;
		break ;
	case IMPTITEM_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_IMPTITEM_ACCEPT ,m_TargetID) ;
		break ;
	case DROPITEM_CONFIRM:
	case 532:
	case 601:
		if ( m_TargetID )
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_DROPITEM_ACCEPT ,m_TargetID) ;
		else
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MSG_B9, 20 ) ;
		break ;
	case TACKOFF_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_TACKOFF_ACCEPT ) ;
		break ;
	case JOINDICE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_JOINDICE_ACCEPT, m_TargetID ) ;
		break ;
	case OUTDICE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_OUTDICE_ACCEPT ) ;
		break ;
	case ENEMYDEL_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_ENEMYDEL_ACCEPT ) ;
		break ;
	case RESOURCE_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_RESOURCE_ACCEPT ) ;
		break ;
	case EXIT_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_EXIT_ACCEPT, m_TargetID ) ;
		break ;
	case ROLECREATE_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_ROLECREATE_ACCEPT, m_TargetID ) ;
		break ;
	case SPLITITEM_CONFIRM:
		if ( m_nEdtNum > 0 )
		{
			LPARAM lParam = MAKELONG( m_TargetID, m_nEdtNum ) ;
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_SPLITITEM_ACCEPT, lParam ) ;
		}
		break ;
	case TEACHER_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_TEACHER_ACCEPT);
		break;
	case STUDENT_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_STUDENT_ACCEPT);
		break;
	case MONSTERDROP_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_MONSTERDROP_ACCEPT);
		break;
	case TEAMDISMISS_CONFIRM:
		if ( m_TargetID == g_objHero.GetID () )
			CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_TEAMDISMISS_ACCEPT, 1);
		else
			CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_TEAMDISMISS_ACCEPT, 0);
		break;
	case CHECKOUT_MONSTEREGG:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE,CFM_CHECKOUTEGG_ACCEPT,m_TargetID);
		break ;
	case FACTIONADDALLY_CONFIRM:
		{
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_FACTION_ADDALLYOK , m_TargetID) ;
		}
		break;
	case FACTIONADDENEMY_CONFIRM:
		if ( g_objHero.IsDead () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160253 ) ) ;
			break ;
		}
		if ( g_objHero.IsGhost () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160253 ) ) ;
			break ;
		}
		{
			char szSynName[16] = "" ;
			m_ConfirmEdtName.GetWindowText ( szSynName, 16 ) ;
			if ( strlen ( szSynName ) == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160251 ) ) ;
				break ;
			}
			memset ( m_szText428, 0, sizeof ( m_szText428 ) ) ;
			strcpy ( m_szText428, szSynName ) ;
			CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x180, 0 ) ;
			EnableWindow ( false ) ;
		}
		break;
	case CONFIRM_TYPE_37:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_A1, m_TargetID);
		break;
	case CONFIRM_TYPE_38:
		m_ConfirmEdtName.GetWindowText ( m_strText, 16 ) ;
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_B0, 0);
		break;
	case CONFIRM_TYPE_39:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_B6, 0);
		break;
	case CONFIRM_TYPE_40:
		g_objHero.CheckInItem2 ( m_TargetID ) ;
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CMD_FLASHITEM, 0);
		break;
	case CONFIRM_TYPE_41:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_AF, m_TargetID);
		break;
	case CONFIRM_TYPE_42:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_BB, 0);
		break;
	case CONFIRM_TYPE_43:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_BC, 0);
		break;
	case CONFIRM_TYPE_45:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_CB, m_TargetID);
		break;
	case CONFIRM_TYPE_46:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_97, m_TargetID);
		break;
	case CONFIRM_TYPE_47:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_23, -1);
		break;
	case CONFIRM_TYPE_48:
		if ( g_objHero.IsDead () )
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(140756));
			return;
		}
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_CE, 1);
		break;
	case CONFIRM_TYPE_49:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_D0, -(int)m_TargetID);
		break;
	case CONFIRM_TYPE_50:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_D3, 1);
		break;
	case CONFIRM_TYPE_52:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_D3, m_TargetID);
		break;
	case CONFIRM_TYPE_53:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_1B, -1);
		break;
	case CONFIRM_TYPE_54:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_1B, -2);
		break;
	case CONFIRM_TYPE_55:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_D7, -(int)m_TargetID);
		break;
	case CONFIRM_TYPE_56:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_D9, m_TargetID);
		break;
	case CONFIRM_TYPE_58:
		if ( m_TargetID == 1 )
			CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_DB, m_TargetID);
		break;
	case CONFIRM_TYPE_64:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_E2, 2);
		break;
	case CONFIRM_TYPE_65:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_E3, -1);
		break;
	case CONFIRM_TYPE_67:
	case 408:
		m_ConfirmEdtName.GetWindowText ( m_strText, 16 ) ;
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_1B, (m_TargetID >> 16) == 1 ? -5 : -6);
		break;
	case CONFIRM_TYPE_68:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_E4, 0);
		break;
	case CONFIRM_TYPE_69:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_EC, m_TargetID);
		break;
	case CONFIRM_TYPE_70:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_E7, 1);
		break;
	case CONFIRM_TYPE_71:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_E9, m_TargetID % 1000);
		break;
	case CONFIRM_TYPE_74:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_F4, 1);
		break;
	case CONFIRM_TYPE_75:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_F7, 0);
		break;
	case CONFIRM_TYPE_76:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_F8, -1);
		break;
	case CONFIRM_TYPE_77:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_F7, -1);
		break;
	case CONFIRM_TYPE_78:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_F9, -1);
		break;
	case CONFIRM_TYPE_80:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_FF, 0);
		break;
	case CONFIRM_TYPE_81:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_104, m_TargetID % 1000);
		break;
	case CONFIRM_TYPE_82:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_109, m_TargetID);
		break;
	case CONFIRM_TYPE_83:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_10A, -1);
		break;
	case CONFIRM_TYPE_85:
		CDlgConfirm::GetParent()->PostMessage(WM_MY_MESSAGE, CFM_MSG_10B, -1);
		break;
	case 86:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x129, 0 ) ;
		break;
	case 87:
		if ( m_TargetID == 1 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x129, 0 ) ;
		break;
	case 90:
	case 413:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x121, m_TargetID ) ;
		break;
	case 91:
	case 411:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x123, m_TargetID ) ;
		break;
	case 92:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x122, m_TargetID ) ;
		break;
	case 93:
		if ( m_nEdtNum > 0 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x11D, m_nEdtNum ) ;
		break;
	case 94:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x11B, 0 ) ;
		break;
	case 95:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x11C, 0 ) ;
		break;
	case 96:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x13C, m_TargetID ) ;
		break;
	case 98:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x13F, m_TargetID ) ;
		break;
	case 99:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x14D, 0 ) ;
		break;
	case 100:
		EnableWindow ( false ) ;
		break;
	case 110:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x137, 1 ) ;
		break;
	case 111:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x14A, 1 ) ;
		break;
	case 112:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x142, m_TargetID ) ;
		break;
	case 113:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x143, m_TargetID ) ;
		break;
	case 116:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x147, 0 ) ;
		break;
	case 118:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x148, 0 ) ;
		break;
	case 119:
		if ( g_objHero.GetItemAmount ( PACKAGE_PET ) >= g_objHero.GetPackageLimit ( PACKAGE_PET ) )
		{
			char szMsg[255] = "" ;
			strcpy ( szMsg, GameDataSetQuery ()->GetStr ( 160183 ) ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
			return ;
		}
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x161, 0 ) ;
		break;
	case 220:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x167, 0 ) ;
		break;
	case 221:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x169, 0 ) ;
		break;
	case 222:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x16F, 0 ) ;
		break;
	case 223:
		{
			char szPassword[32] = { 0 } ;
			m_ConfirmEdtName.GetWindowText ( szPassword, 32 ) ;
			m_ConfirmEdtName.SetWindowText ( "" ) ;
			if ( strcmp ( szPassword, "" ) == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 110103 ) ) ;
				return ;
			}
			CEncryptString strPassword ;
			strPassword.SetString ( szPassword ) ;
			g_objHero.SendName31 ( &strPassword ) ;
		}
		break;
	case 224:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1A7, m_TargetID ) ;
		break;
	case 225:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x235, 1 ) ;
		break;
	case 300:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x18C, m_TargetID ) ;
		break;
	case 301:
	case 302:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x18D, 0 ) ;
		break;
	case 303:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x190, 1 ) ;
		break;
	case 304:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x191, 0 ) ;
		break;
	case 305:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x192, 0 ) ;
		break;
	case 306:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x176, 0 ) ;
		break;
	case 307:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x178, 0 ) ;
		break;
	case 308:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x179, 0 ) ;
		break;
	case 309:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x17D, m_TargetID ) ;
		break;
	case 310:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x17E, 1 ) ;
		break;
	case 311:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x17F, 1 ) ;
		break;
	case 313:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1E0, 0 ) ;
		break;
	case 314:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x19B, 0 ) ;
		break;
	case 315:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1DA, 0 ) ;
		break;
	case 316:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x202, 0 ) ;
		break;
	case 318:
		{
			m_ConfirmEdtName.GetWindowText ( m_strText, 16 ) ;
			CString strText ( m_strText ) ;
			strText.TrimLeft () ;
			strText.TrimRight () ;
			if ( strlen ( strText ) == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 145600 ) ) ;
				return ;
			}
			strcpy ( m_strText, strText ) ;
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x254, m_TargetID ) ;
		}
		break;
	case 319:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x26D, 0 ) ;
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1BC, 0 ) ;
		break;
	case 400:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x156, m_TargetID ) ;
		break;
	case 401:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x158, m_TargetID ) ;
		break;
	case 402:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x159, 1 ) ;
		break;
	case 403:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x15A, 1 ) ;
		break;
	case 404:
		{
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x15B, 0 ) ;
			if ( g_objHero.QueryData5E10 ( FALSE ) )
				m_TargetID-- ;
			if ( m_TargetID > 0 )
			{
				char szMsg[256] = { 0 } ;
				sprintf ( szMsg, GameDataSetQuery ()->GetStr ( 129239 ), m_TargetID ) ;
				g_objGameMsg.AddMsg ( szMsg ) ;
			}
		}
		break;
	case 405:
		{
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x15C, 0 ) ;
			char szMsg[256] = { 0 } ;
			sprintf ( szMsg, GameDataSetQuery ()->GetStr ( 129240 ), m_TargetID ) ;
			g_objGameMsg.AddMsg ( szMsg ) ;
		}
		break;
	case 409:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x119, 1 ) ;
		break;
	case 412:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x16D, m_TargetID ) ;
		break;
	case 414:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x18B, m_TargetID ) ;
		break;
	case 415:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1AF, m_TargetID ) ;
		break;
	case 416:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1C5, 1 ) ;
		break;
	case 421:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1E3, 0 ) ;
		break;
	case 422:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x204, m_TargetID ) ;
		break;
	case 423:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x205, 1 ) ;
		break;
	case 424:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x207, 1 ) ;
		break;
	case 425:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x208, 1 ) ;
		break;
	case 426:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x210, 0 ) ;
		break;
	case 427:
	case 428:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x213, 0 ) ;
		break;
	case 429:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x215, 0 ) ;
		break;
	case 430:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_1B, -8 ) ;
		break;
	case 431:
	case 432:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x218, 3 ) ;
		break;
	case 433:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x218, 4 ) ;
		break;
	case 434:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x200, 1 ) ;
		break;
	case 435:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x22E, 0 ) ;
		break;
	case 436:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x22F, 0 ) ;
		break;
	case 437:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x230, 0 ) ;
		break;
	case 438:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x231, 0 ) ;
		break;
	case 439:
		g_objHero.m_objEffect.Add ( "occupy", 0, 0, 0, 0 ) ;
		break;
	case 440:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x236, 1 ) ;
		break;
	case 441:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x237, 0 ) ;
		break;
	case 442:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x237, -1 ) ;
		break;
	case 443:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x23A, 1 ) ;
		break;
	case 445:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x262, m_TargetID ) ;
		break;
	case 448:
	case 449:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x174, 1 ) ;
		break;
	case 450:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x27C, m_TargetID + 1000 ) ;
		break;
	case 452:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x27D, m_TargetID + 1000 ) ;
		break;
	case 453:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x281, m_TargetID ) ;
		break;
	case 454:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x283, m_TargetID ) ;
		break;
	case 455:
		{
			OBJID idParam = m_TargetID ;
			if ( idParam == 0x848 )
				idParam = 20 ;
			else if ( idParam == 0x7E5 )
				idParam = 21 ;
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x293, idParam ) ;
		}
		break;
	case 456:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x291, -1 ) ;
		break;
	case 457:
		if ( m_nEdtNum > 0 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x29A, m_nEdtNum ) ;
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		break;
	case 458:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x29E, m_TargetID ) ;
		break;
	case 460:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x291, -1 ) ;
		break;
	case 461:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2BA, -1 ) ;
		break;
	case 462:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2BF, m_TargetID ) ;
		break;
	case 463:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2C2, -1 ) ;
		break;
	case 464:
		::PostCmd ( 0x5CE, -1 ) ;
		FeatureHubQuery ()->SendNameF4 ( m_TargetID ) ;
		break;
	case 501:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x181, 0 ) ;
		break;
	case 502:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x184, m_TargetID ) ;
		break;
	case 503:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x186, m_TargetID ) ;
		break;
	case 504:
		if ( m_nEdtNum >= 0 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x187, m_nEdtNum ) ;
		break;
	case 505:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x194, m_TargetID ) ;
		break;
	case 506:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x195, 0 ) ;
		break;
	case 507:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x197, 1 ) ;
		break;
	case 508:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x174, 1 ) ;
		break;
	case 509:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x19F, m_TargetID ) ;
		break;
	case 510:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1A5, 0 ) ;
		break;
	case 511:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1B2, 0 ) ;
		break;
	case 512:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1B4, 0 ) ;
		break;
	case 513:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1B5, 0 ) ;
		break;
	case 514:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1B7, 0 ) ;
		break;
	case 515:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1B4, 0 ) ;
		break;
	case 516:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1BA, 0 ) ;
		break;
	case 517:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1D3, m_TargetID ) ;
		break;
	case 518:
		{
			char szSynName[256] ;
			m_ConfirmEdtName.GetWindowText ( szSynName, 256 ) ;
			if ( strlen ( szSynName ) == 0 )
				return ;
			if ( strcmp ( szSynName, g_objHero.GetSyndicate () ) == 0 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160492 ) ) ;
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160492 ) ) ;
				break ;
			}
			memset ( m_szText428, 0, sizeof ( m_szText428 ) ) ;
			strcpy ( m_szText428, szSynName ) ;
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1D4, 0 ) ;
		}
		break;
	case 519:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1D6, 0 ) ;
		break;
	case 520:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1DB, 0 ) ;
		break;
	case 521:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1DD, 0 ) ;
		break;
	case 522:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1DE, 0 ) ;
		break;
	case 523:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1E0, 0 ) ;
		break;
	case 524:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1EB, 0 ) ;
		break;
	case 525:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1F1, 0 ) ;
		break;
	case 526:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1F2, m_TargetID ) ;
		break;
	case 527:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1F3, 1 ) ;
		break;
	case 528:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1FA, 0 ) ;
		break;
	case 530:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x23F, m_TargetID ) ;
		break;
	case 531:
		{
			char szName[256] = { 0 } ;
			m_ConfirmEdtName.GetWindowText ( szName, 256 ) ;
			if ( strlen ( szName ) > 15 )
			{
				g_objGameMsg.AddMsg ( GameDataSetQuery ()->GetStr ( 160766 ) ) ;
				break ;
			}
			CastleManagerQuery ()->SendName143 ( szName ) ;
		}
		break;
	case 533:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x245, m_TargetID ) ;
		break;
	case 534:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x246, m_TargetID ) ;
		break;
	case 535:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x24A, m_TargetID ) ;
		break;
	case 538:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x24B, m_TargetID ) ;
		break;
	case 539:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x24E, 0 ) ;
		break;
	case 541:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x252, 0 ) ;
		break;
	case 542:
	case 802:
		g_objHero.QueryNobility ()->SendDataArrayD6 ( m_TargetID ) ;
		::PostCmd ( 721, 0 ) ;
		break;
	case 543:
		CorpsWarQuery ()->SendAction0A () ;
		break;
	case 545:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x26F, m_TargetID ) ;
		break;
	case 547:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x272, 0 ) ;
		break;
	case 548:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x27B, 0 ) ;
		break;
	case 549:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1C9, 0 ) ;
		break;
	case 550:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1CA, 0 ) ;
		break;
	case 551:
	case 553:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2A6, m_TargetID ) ;
		break;
	case 552:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2A9, m_TargetID ) ;
		break;
	case 554:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2AB, 0 ) ;
		break;
	case 555:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2AC, m_TargetID ) ;
		break;
	case 556:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2B0, 0 ) ;
		break;
	case 557:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2B1, 0 ) ;
		break;
	case 558:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2B4, m_TargetID ) ;
		break;
	case 701:
	case 702:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x13, 0x5C ) ;
		break;
	case 801:
		g_objHero.QueryNobility ()->SendDataArrayD3 ( m_TargetID ) ;
		::PostCmd ( 721, 0 ) ;
		break;
	case 803:
		::PostCmd ( 734, m_TargetID ) ;
		break;
	case 901:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2C7, 0 ) ;
		break;
	case 902:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2C8, m_TargetID ) ;
		break;
	default:
		break ;
	}
	if ( m_ConfirmEdtData.IsWindowEnabled() )
	{
		m_ConfirmEdtData.SetWindowText( NULL ) ;
	}
	if (m_ConfirmEdtName.IsWindowEnabled())
	{
		m_ConfirmEdtName.SetWindowText( NULL );
	}
	m_nLine = 0 ;
	CDlgConfirm::EnableWindow( false ) ;
}

void CDlgConfirm::OnConfirmBtnCancel()
{
	if ( m_ConfirmImg.IsWindowEnabled () )
	{
		m_ConfirmImg.RemoveImage () ;
		m_ConfirmImg.EnableWindow ( false ) ;
	}
	switch ( m_uType )
	{
	case IMPTITEM_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
		break ;
	case DROPITEM_CONFIRM:
	case CONFIRM_TYPE_40:
	case 532:
	case 601:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
		break ;
	case EXIT_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_EXIT_REFUSE ) ;
		break ;
	case ROLECREATE_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_ROLECREATE_REFUSE, m_TargetID ) ;
		break ;
	case TEAMJOIN_CONFIRM:
		g_objHero.Reject( REJECT_TEAM ) ;
		break ;
	case TEAMINVITE_CONFIRM:
		if ( m_TargetID == g_objHero.GetID () )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_TEAMINVITE_ACCEPT, 1 ) ;
		else
			g_objHero.Reject( REJECT_TEAM ) ;
		break ;
	case TRADE_CONFIRM:
		g_objHero.Reject( REJECT_TRADE ) ;
		break ;
	case FRIENDADD_CONFIRM:
		g_objHero.Reject( REJECT_FRIEND ) ;
		break ;
	case TEACHER_CONFIRM:
		g_objHero.Reject( REJECT_TEACHER ) ;
		break;
	case STUDENT_CONFIRM:
		g_objHero.Reject( REJECT_STUDENT ) ;
		break;
	case MONSTERDROP_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MONSTERDROP_ACCEPT, 1 ) ;
		break;
	case FACTIONADDALLY_CONFIRM:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x183, m_TargetID ) ;
		break;
	case CONFIRM_TYPE_38:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_B0, 1 ) ;
		break;
	case CONFIRM_TYPE_39:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_B7, 0 ) ;
		break;
	case CONFIRM_TYPE_45:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_CB, -(int)m_TargetID ) ;
		break;
	case CONFIRM_TYPE_47:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_23, -2 ) ;
		break;
	case CONFIRM_TYPE_48:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_CE, 2 ) ;
		break;
	case CONFIRM_TYPE_51:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_D4, -1 ) ;
		break;
	case CONFIRM_TYPE_52:
		g_objHero.m_dwData5258 = 0 ;
		break;
	case CONFIRM_TYPE_67:
	case 408:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, CFM_MSG_1B, (m_TargetID >> 16) + 100 ) ;
		break;
	case 119:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x162, 0 ) ;
		break;
	case 303:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x190, 0 ) ;
		break;
	case 319:
		::PostCmd ( 0x742, m_TargetID ) ;
		break;
	case 416:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1C5, 2 ) ;
		break;
	case 423:
	case 425:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x20A, 0 ) ;
		break;
	case 440:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x236, 2 ) ;
		break;
	case 447:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x174, 1 ) ;
		break;
	case 455:
		if ( m_TargetID == 0x7E5 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x292, -1 ) ;
		else
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x293, -1 ) ;
		break;
	case 460:
		if ( m_TargetID / 1000 == 1 )
			CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x290, 20 ) ;
		break;
	case 508:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x28D, 0 ) ;
		break;
	case 524:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1EC, 0 ) ;
		break;
	case 527:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1F3, 0 ) ;
		break;
	case 538:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x24D, m_TargetID ) ;
		break;
	case 542:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x1F4, 0 ) ;
		break;
	case 701:
	case 702:
		CDlgConfirm::GetParent()->PostMessage( WM_MY_MESSAGE, 0x2D5, 0 ) ;
		break;
	default:
		break ;
	}
	m_nLine = 0 ;
	CDlgConfirm::GetParent()->SetFocus() ;
	CDlgConfirm::EnableWindow( false ) ;
}

BOOL CDlgConfirm::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni ;
		switch ( m_uType )
		{
		case CONFIRM_TYPE_54:
		case 417:
		case 419:
		case 420:
			m_strBg = "PublicInfoBG03" ;
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
			{
				int nUp = 0 ;
				if ( m_uType == 417 || m_uType == 419 || m_uType == 420 )
					nUp = 10 ;
				if ( ShowAni == NULL )
					return FALSE ;
				ShowAni->Show ( 0, m_Pnt.x - 101, m_Pnt.y - nUp ) ;
			}
			break ;
		case 96:
		case 98:
		case 514:
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni == NULL )
				return FALSE ;
			ShowAni->Show ( 0, m_Pnt.x - 100, m_Pnt.y ) ;
			break ;
		case CONFIRM_TYPE_50:
		case 413:
		case 411:
		case 410:
		case 423:
		case 425:
		case 90:
		case 541:
		case 540:
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni == NULL )
				return FALSE ;
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 318:
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni == NULL )
				return FALSE ;
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		default:
			m_strBg = "PublicInfoBG02" ;
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
			if ( ShowAni == NULL )
				return FALSE ;
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
			break ;
		}

		if (m_ConfirmBtnOk.IsWindowEnabled())
			m_ConfirmBtnOk.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmBtnCancel.IsWindowEnabled())
			m_ConfirmBtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmBtnSpecial.IsWindowEnabled())
			m_ConfirmBtnSpecial.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmBtnExercise.IsWindowEnabled())
			m_ConfirmBtnExercise.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmStaRole.IsWindowEnabled())
			m_ConfirmStaRole.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmBtnRegister.IsWindowEnabled())
			m_ConfirmBtnRegister.Show ( m_Pnt.x, m_Pnt.y ) ;
		if (m_ConfirmBtnPartner.IsWindowEnabled())
			m_ConfirmBtnPartner.Show ( m_Pnt.x, m_Pnt.y ) ;

		switch ( m_uType )
		{
		case TEACHER_CONFIRM:
			if ( m_strText )
			{
				CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
					m_Pnt.y + 40,
					0xffff00,
					m_strText, CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 57,
					m_Pnt.y + 58,
					0xffff00,
					GameDataSetQuery()->GetStr(10643), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 62,
					m_Pnt.y + 76,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break;
		case STUDENT_CONFIRM:
			if ( m_strText )
			{
				CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
					m_Pnt.y + 40,
					0xffff00,
					m_strText, CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 57,
					m_Pnt.y + 58,
					0xffff00,
					GameDataSetQuery()->GetStr(10644), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 62,
					m_Pnt.y + 76,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break;
		case TRADE_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft + 20,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 62,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10000 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 62,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break ;
		case TEAMJOIN_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft + 20,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 47,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10002 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 61,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break ;
		case TEAMINVITE_CONFIRM:
			if ( m_TargetID != 0 )
			{
				int nSecond = ( m_dwEndTime - ::TimeGet () ) / 1000 ;
				if ( nSecond >= 5 )
				{
					CDlgConfirm::OnConfirmBtnCancel () ;
					break ;
				}
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
				char szText[256] ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 61066 ), nSecond ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 76, m_Pnt.y + 80, 0xffff00, szText, CfmFont(), 18 ) ;
			}
			else if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft + 30,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 57,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10003 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 71,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break ;
		case FACTIONJOIN_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft + 20,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 47,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10004 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 61,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break ;
		case FACTIONINVITE_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft + 20,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 47,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10005 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 61,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001 ), CfmFont(), 18 ) ;
			}
			break ;
		case MONEYDROP_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 14,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10006 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case TALKDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 47,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10008 ), CfmFont(), 18 ) ;
			break ;
		case FACTIONOUT_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 47,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10009 ), CfmFont(), 18 ) ;
			break ;
		case FACTIONSUB_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10010 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case FACTIONADDENEMY_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
				m_Pnt.y + 48,
				0xffff00,
				GameDataSetQuery()->GetStr ( 160251 ), CfmFont(), 18) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break;
		case MPCBOOTHADD_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 30,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10353 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case MPCBOOTHCHG_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10353 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case BOOTHOPEN_CONFIRM:
			if ( m_strText[0] != 0 )
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			else
				CMyBitmap::ShowString ( m_Pnt.x + 12,
										m_Pnt.y + 58,
										0xffff00,
										GameDataSetQuery()->GetStr ( 10364 ), CfmFont(), 18 ) ;
			break ;
		case MPCCOURT_CONFIRM:
			if ( m_strText )
			{
			CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft,
									m_Pnt.y + 40,
									0xffff00,
									m_strText, CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10365 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 76,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10001), CfmFont(), 18 ) ;
			}
			break ;
		case IMPTITEM_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10371 ), CfmFont(), 18 ) ;
			break ;
		case DROPITEM_CONFIRM:
			if ( m_TargetID != 0 )
				CMyBitmap::ShowString ( m_Pnt.x + this->GetTextLeft ( GameDataSetQuery()->GetStr ( 10372 ), 18 ),
										m_Pnt.y + 48,
										0xffff00,
										GameDataSetQuery()->GetStr ( 10372 ), CfmFont(), 18 ) ;
			else
				CMyBitmap::ShowString ( m_Pnt.x + this->GetTextLeft ( GameDataSetQuery()->GetStr ( 61106 ), 18 ),
										m_Pnt.y + 48,
										0xffff00,
										GameDataSetQuery()->GetStr ( 61106 ), CfmFont(), 18 ) ;
			break ;
		case TACKOFF_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 34,
									m_Pnt.y + 40,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10381 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10380 ), CfmFont(), 18 ) ;
			break ;
		case JOINDICE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10394 ), CfmFont(), 18 ) ;
			break ;
		case OUTDICE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10395 ), CfmFont(), 18 ) ;
			break ;
		case ENEMYDEL_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10400 ), CfmFont(), 18 ) ;
			break ;
		case RESOURCE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 40,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10405 ), CfmFont(), 18 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 27,
									m_Pnt.y + 58,
									0xffff00,
									GameDataSetQuery()->GetStr ( 10406 ), CfmFont(), 18 ) ;
			break ;
		case EXIT_CONFIRM:
			if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
			{
				ShowConfirmTextMLine ( 20, 17, 0, 0, 0xffff00, false ) ;
				break ;
			}
			{
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				OBJID idStr = 0 ;
				int nPosX = 0 ;
				int nPosY = 0 ;
				DWORD dwColor = 0 ;
				DWORD dwLeftTime = 0xffffffff ;
				int nIndex = 0 ;
				int nAmount = g_objHero.GetPackage2ItemAmount () ;
				if ( nAmount > 0 )
				{
					for ( int i = 0; i < nAmount; i++ )
					{
						CItem* pItem = g_objHero.GetPackage2ItemByIndex ( i ) ;
						if ( pItem )
						{
							if ( (int)( pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ) >= 0 )
							{
								DWORD dwTime = pItem->GetAvailabeTime () - ( ::TimeGet () - pItem->GetData2A4 () ) / 1000 ;
								if ( dwTime != 0 && dwLeftTime > dwTime )
								{
									dwLeftTime = dwTime ;
									nIndex = i ;
								}
							}
						}
					}
				}
				int nFontSize = 18 ;
				if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "Japanese" ) == 0 )
					nFontSize = 14 ;
				if ( dwLeftTime != 0xffffffff )
				{
					CItem* pItem = g_objHero.GetPackage2ItemByIndex ( nIndex ) ;
					if ( pItem )
						pItem->ShowMiniItem ( m_Pnt.x + 20, m_Pnt.y + 20, true, -1 ) ;
					char szText[256] = "" ;
					DWORD dwMinute = dwLeftTime % 3600 / 60 ;
					DWORD dwSecond = dwLeftTime % 3600 % 60 ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 140029 ), dwMinute, dwSecond ) ;
					CMyBitmap::ShowString ( m_Pnt.x + 55, m_Pnt.y + 35, 0xffffff00, szText, CfmFont(), nFontSize ) ;
					sprintf ( szText, GameDataSetQuery()->GetStr ( 140033 ), dwMinute, dwSecond ) ;
					CMyBitmap::ShowString ( m_Pnt.x + 55, m_Pnt.y + 35, 0xfff72b47, szText, CfmFont(), nFontSize ) ;
					CMyBitmap::ShowString ( m_Pnt.x + 20, m_Pnt.y + 3 * sizeFont.iHeight / 2 + 40, 0xffffff00,
											GameDataSetQuery()->GetStr ( 140030 ), CfmFont(), nFontSize ) ;
					if ( m_TargetID == 0 )
					{
						idStr = 140031 ;
						nPosX = 20 ;
						dwColor = 0xffffff00 ;
						nPosY = 3 * sizeFont.iHeight + 45 ;
					}
					else if ( m_TargetID == 1 )
					{
						idStr = 140032 ;
						nPosX = 20 ;
						dwColor = 0xffffff00 ;
						nPosY = 3 * sizeFont.iHeight + 45 ;
					}
				}
				else
				{
					if ( m_TargetID == 0 )
						idStr = 10410 ;
					else if ( m_TargetID == 1 )
						idStr = 10411 ;
					nPosY = 48 ;
					dwColor = 0xffffff00 ;
					nPosX = this->GetTextLeft ( GameDataSetQuery()->GetStr ( idStr ), nFontSize ) ;
				}
				CMyBitmap::ShowString ( m_Pnt.x + nPosX, m_Pnt.y + nPosY, dwColor,
										GameDataSetQuery()->GetStr ( idStr ), CfmFont(), nFontSize ) ;
			}
			break ;
		case EMPTYMSG_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 50,
									m_Pnt.y + 48,
									0xffff00,
									GameDataSetQuery()->GetStr( 10415 ), CfmFont(), 18 ) ;
			break ;
		case WARNING_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 50,
									m_Pnt.y + 54,
									0xffff00,
									GameDataSetQuery()->GetStr( m_TargetID ), CfmFont(), 18 ) ;
			break ;
		case ROLECREATE_CONFIRM:
			CMyBitmap::ShowString ( m_Pnt.x + 50,
									m_Pnt.y + 54,
									0xffff00,
									GameDataSetQuery()->GetStr( 10021 ), CfmFont(), 18 ) ;
			break ;
		case FRIENDADD_CONFIRM:
			ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			if ( (int)( ( m_dwEndTime - ::TimeGet () ) / 1000 ) <= 1 )
				CDlgConfirm::OnConfirmBtnCancel () ;
			break ;
		case SPLITITEM_CONFIRM:
			CMyBitmap::ShowString( m_Pnt.x + 27,
								   m_Pnt.y + 48,
								   0xffff00,
								   GameDataSetQuery()->GetStr( 10027 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case MONSTERDROP_CONFIRM:
			{
				CItem* pItem = g_objHero.GetPetPackageItem ( m_TargetID ) ;
				if ( pItem == NULL )
					break ;
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				int nLineHeight = sizeFont.iHeight * 2 ;
				CMyBitmap::ShowString ( m_Pnt.x + 10, m_Pnt.y + 20, 0xfee709, GameDataSetQuery()->GetStr ( 140720 ), CfmFont(), 16 ) ;
				char szInfo[3][64] = { "" } ;
				char szText[256] = "" ;
				int nPosY = nLineHeight + 20 ;
				strcpy ( szInfo[0], pItem->GetMonsterName () ) ;
				strcpy ( szInfo[1], pItem->GetRankName () ) ;
				_itoa ( pItem->GetAmountLimit (), szInfo[2], 10 ) ;
				for ( int i = 0; i < 3; i++ )
				{
					sprintf ( szText, "%s%s", GameDataSetQuery()->GetStr ( 140721 + i ), szInfo[i] ) ;
					CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + nPosY, 0xfee709, szText, CfmFont(), 16 ) ;
					strcpy ( szText, GameDataSetQuery()->GetStr ( 140721 + i ) ) ;
					CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + nPosY, 0xff8b00, szText, CfmFont(), 16 ) ;
					nPosY += nLineHeight ;
				}
			}
			break;
		case TEAMDISMISS_CONFIRM:
			if ( m_TargetID == g_objHero.GetID () )
				CMyBitmap::ShowString ( m_Pnt.x + 14,
					m_Pnt.y + 48,
					0xffff00,
					GameDataSetQuery()->GetStr ( 61067 ), CfmFont(), 18 ) ;
			else if ( m_TargetID == 1 || m_TargetID == 2 )
				CMyBitmap::ShowString ( m_Pnt.x + 47,
					m_Pnt.y + 48,
					0xffff00,
					GameDataSetQuery()->GetStr ( 61107 ), CfmFont(), 18 ) ;
			else
				CMyBitmap::ShowString ( m_Pnt.x + 47,
					m_Pnt.y + 48,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10708), CfmFont(), 18 ) ;
			break ;
		case CHECKOUT_MONSTEREGG:
		case CONFIRM_TYPE_37:
			if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
			{
				CMyBitmap::ShowString ( m_Pnt.x + 12,
					m_Pnt.y + 40,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10685), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 12,
					m_Pnt.y + 58,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10686), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 12,
					m_Pnt.y + 76,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10687), CfmFont(), 18 ) ;
			}
			else
			{
				CMyBitmap::ShowString ( m_Pnt.x + 50,
					m_Pnt.y + 40,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10685), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 28,
					m_Pnt.y + 58,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10686), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 50,
					m_Pnt.y + 76,
					0xffff00,
					GameDataSetQuery()->GetStr ( 10687), CfmFont(), 18 ) ;
			}
			break;
		case CONFIRM_TYPE_38:
			if ( m_TargetID == 0 )
			{
				CMyBitmap::ShowString ( m_Pnt.x + 57, m_Pnt.y + 23, 0xffffff00, GameDataSetQuery()->GetStr ( 61038 ), CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + m_nLeftLeft, m_Pnt.y + 41, 0xffffff00, m_strText, CfmFont(), 18 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 68, m_Pnt.y + 59, 0xffffff00, GameDataSetQuery()->GetStr ( 61039 ), CfmFont(), 18 ) ;
				m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			}
			break ;
		case CONFIRM_TYPE_39:
			CMyBitmap::ShowString ( m_Pnt.x + 47, m_Pnt.y + 48, 0xffff00, GameDataSetQuery()->GetStr ( 64010 ), CfmFont(), 18 ) ;
			break ;
		case CONFIRM_TYPE_40:
			CMyBitmap::ShowString ( m_Pnt.x + 28, m_Pnt.y + 58, 0xffff00, GameDataSetQuery()->GetStr ( 10717 ), CfmFont(), 18 ) ;
			break ;
		case CONFIRM_TYPE_44:
			CMyBitmap::ShowString ( m_Pnt.x + 28, m_Pnt.y + 58, 0xffff00, GameDataSetQuery()->GetStr ( 10034 ), CfmFont(), 18 ) ;
			break ;
		case CONFIRM_TYPE_41:
		case CONFIRM_TYPE_42:
		case CONFIRM_TYPE_43:
		case CONFIRM_TYPE_58:
		case CONFIRM_TYPE_68:
		case 444:
		case 601:
		case CONFIRM_TYPE_TEXT:
			if ( m_strText )
				ShowConfirmTextMLine ( 20, 17, 0, 0, 0xffff00, false ) ;
			break ;
		case CONFIRM_TYPE_45:
			if ( m_TargetID == 103 )
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xff0000, false ) ;
			else
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			break ;
		case CONFIRM_TYPE_48:
			{
				if ( (int)( ( m_dwEndTime - ::TimeGet () ) / 1000 ) <= 1 )
				{
					g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140757 ) ) ;
					CDlgConfirm::OnConfirmBtnCancel () ;
				}
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				int nLineHeight = sizeFont.iHeight * 2 ;
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 140752 ), m_strText ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 20, 0xff8b00, szText, CfmFont(), 16 ) ;
				int nPosY = nLineHeight + 20 ;
				for ( int i = 0; i < 3; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + nPosY, 0xff8b00, GameDataSetQuery()->GetStr ( 140753 + i ), CfmFont(), 16 ) ;
					nPosY += nLineHeight ;
				}
			}
			break ;
		case CONFIRM_TYPE_50:
		case 90:
		case 410:
		case 411:
		case 413:
		case 423:
		case 425:
		case 541:
			if ( !m_bData5A8 )
				ShowConfirmTextMLine ( 22, 16, 0, 5, 0xffff00, false ) ;
			else
			{
				ShowConfirmTextMLine ( 22, 16, 0, 5, strtol ( GameDataSetQuery()->GetStr ( 160903 ), NULL, 16 ), false ) ;
				ShowConfirmTextMLine ( 22, 16, 130, 0, strtol ( GameDataSetQuery()->GetStr ( 160901 ), NULL, 16 ), true ) ;
			}
			break ;
		case CONFIRM_TYPE_54:
			{
				IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( m_idItemType, 0 ) ;
				if ( pIcon )
				{
					CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
					if ( pBmp )
						pBmp->ShowEx ( m_Pnt.x - 74, m_Pnt.y + 30, NULL, 64, 64 ) ;
				}
				IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSashMoney01", EXIGENCE_IMMEDIATE ) ;
				if ( pAni )
				{
					pAni->Show ( 0, m_Pnt.x - 90, m_Pnt.y + 115 ) ;
					CMyBitmap::ShowString ( m_Pnt.x - 88, m_Pnt.y + 117, 0xffff00, m_szName, CfmFont(), 12 ) ;
				}
				ShowConfirmTextMLine ( 20, 16, 0, 0, 0xffff00, false ) ;
			}
			break ;
		case CONFIRM_TYPE_67:
		case 408:
			{
				if ( m_uType == CONFIRM_TYPE_67 )
					CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 25, 0xffff00,
											GameDataSetQuery()->GetStr ( ( m_TargetID >> 16 ) == 1 ? 141509 : 141506 ), CfmFont(), 16 ) ;
				else if ( m_uType == 408 )
					CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 25, 0xffff00,
											GameDataSetQuery()->GetStr ( ( m_TargetID >> 16 ) == 1 ? 129252 : 141506 ), CfmFont(), 16 ) ;
				char szMsg[256] ;
				sprintf ( szMsg, GameDataSetQuery()->GetStr ( 141507 ), LOWORD ( m_TargetID ), m_strText ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 46, 0xffffff, szMsg, CfmFont(), 20 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 80, 0xffff00, GameDataSetQuery()->GetStr ( 141508 ), CfmFont(), 16 ) ;
			}
			break ;
		case CONFIRM_TYPE_61:
			if ( m_strText )
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			break ;
		case CONFIRM_TYPE_62:
			if ( m_strText )
				ShowConfirmTextMLine ( 24, 16, 0, 0, 0xffff00, false ) ;
			break ;
		case CONFIRM_TYPE_56:
		case CONFIRM_TYPE_71:
		case CONFIRM_TYPE_81:
		case 432:
		case 433:
			if ( m_strText )
				ShowConfirmTextMLine ( 24, 14, 0, 0, 0xffff00, false ) ;
			break ;
		case 424:
			ShowConfirmTextMLine ( 24, 14, 0, 0, 0xffff00, false ) ;
			break ;
		case CONFIRM_TYPE_70:
			if ( m_strText )
			{
				ShowConfirmTextMLine ( 24, 14, 4, 0, 0xffff00, false ) ;
				if ( FeatureHubQuery()->GetRest368 () > 0 )
					CMyBitmap::ShowString ( m_Pnt.x + 75, m_Pnt.y + 99, 0xffff00, GameDataSetQuery()->GetStr ( 161562 ), CfmFont(), 14 ) ;
				else
					CMyBitmap::ShowString ( m_Pnt.x + 57, m_Pnt.y + 99, 0xffff00, GameDataSetQuery()->GetStr ( 127052 ), CfmFont(), 14 ) ;
			}
			break ;
		case CONFIRM_TYPE_72:
			CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 25, 0xffff00, GameDataSetQuery()->GetStr ( 150001 ), CfmFont(), 16 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 46, 0xffff00, GameDataSetQuery()->GetStr ( 150004 ), CfmFont(), 16 ) ;
			break ;
		case CONFIRM_TYPE_73:
			CMyBitmap::ShowString ( m_Pnt.x + 25, m_Pnt.y + 25, 0xffff00, GameDataSetQuery()->GetStr ( 150002 ), CfmFont(), 16 ) ;
			CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 46, 0xffff00, GameDataSetQuery()->GetStr ( 150005 ), CfmFont(), 16 ) ;
			break ;
		case CONFIRM_TYPE_59:
		case CONFIRM_TYPE_60:
		case CONFIRM_TYPE_63:
		case CONFIRM_TYPE_79:
			break ;
		case 93:
		case 504:
			if ( m_uType == 93 )
				CMyBitmap::ShowString ( m_Pnt.x + 14, m_Pnt.y + 48, 0xffff00, GameDataSetQuery()->GetStr ( 129035 ), CfmFont(), 18 ) ;
			else
				ShowConfirmTextMLine ( 22, 16, -1, 0, 0xffff00, false ) ;
			if ( g_objHero.GetMoney () < (DWORD)m_nEdtNum )
			{
				char szMoney[64] = "" ;
				sprintf ( szMoney, "%d", g_objHero.GetMoney () ) ;
				m_ConfirmEdtData.SetWindowText ( szMoney ) ;
			}
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 223:
			ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 96:
		case 98:
		case 514:
			{
				char szName[255] = "" ;
				if ( m_TargetID == 0 )
				{
					IAni* pAni = GameDataSetQuery()->GetDataAni ( "ani/Control.ANI", "EXPball100", EXIGENCE_IMMEDIATE ) ;
					if ( pAni )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp == NULL )
							return FALSE ;
						pBmp->ShowEx ( m_Pnt.x - 75, m_Pnt.y + 30, NULL, 64, 64 ) ;
					}
					strcpy ( szName, GameDataSetQuery()->GetStr ( 160129 ) ) ;
				}
				else if ( m_TargetID == 1 )
				{
					std::vector<OBJID> setType ;
					MyGameDataImpQuery()->ListItemTypeOfClass ( "Expcrystal", setType ) ;
					if ( setType.size () > 0 )
					{
						IAni* pIcon = RoleDataQuery()->GetItemMinIcon ( setType[0], 0 ) ;
						if ( pIcon )
						{
							CMyBitmap* pBmp = pIcon->GetFrame ( 0 ) ;
							if ( pBmp == NULL )
								return FALSE ;
							pBmp->ShowEx ( m_Pnt.x - 75, m_Pnt.y + 30, NULL, 64, 64 ) ;
						}
					}
					strcpy ( szName, GameDataSetQuery()->GetStr ( 160135 ) ) ;
				}
				else if ( m_TargetID == 2 )
				{
					IAni* pAni = GameDataSetQuery()->GetDataAni ( "ani/Control.ANI", "ball100", EXIGENCE_IMMEDIATE ) ;
					if ( pAni )
					{
						CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
						if ( pBmp == NULL )
							return FALSE ;
						pBmp->ShowEx ( m_Pnt.x - 75, m_Pnt.y + 30, NULL, 64, 64 ) ;
					}
					strcpy ( szName, GameDataSetQuery()->GetStr ( 160449 ) ) ;
				}
				IAni* pSash = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSashMoney01", EXIGENCE_IMMEDIATE ) ;
				if ( pSash )
				{
					int nSashX = m_Pnt.x - 90 ;
					int nSashY = m_Pnt.y + 115 ;
					pSash->Show ( 0, nSashX, nSashY ) ;
					CMyBitmap* pBmp = pSash->GetFrame ( 0 ) ;
					if ( pBmp == NULL )
						return FALSE ;
					int nWidth, nHeight ;
					pBmp->GetSize ( nWidth, nHeight ) ;
					CMySize sizeFont ;
					CMyBitmap::GetFontSize ( sizeFont ) ;
					int nNameX = ( nWidth - strlen ( szName ) * sizeFont.iWidth ) / 4 ;
					CMyBitmap::ShowString ( nSashX + nNameX, nSashY + 2, 0xff00, szName, GameDataSetQuery()->GetStr ( 10049 ), 12 ) ;
				}
				if ( !m_bData5A8 )
				{
					if ( m_TargetID == 0 || m_TargetID == 1 || m_TargetID == 2 )
						ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
				}
				else
				{
					DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160903 ), NULL, 16 ) ;
					if ( m_TargetID == 0 || m_TargetID == 1 || m_TargetID == 2 )
						ShowConfirmTextMLine ( 22, 16, 0, 0, dwColor, false ) ;
					ShowConfirmTextMLine ( 32, 16, 150, -93, strtol ( GameDataSetQuery()->GetStr ( 160901 ), NULL, 16 ), true ) ;
				}
			}
			break ;
		case 300:
		case 303:
			{
				char szText[1024] = "" ;
				strcpy ( szText, m_strText ) ;
				ShowConfirmTextMLine ( 22, 16, 10, 0, 0xffff00, false ) ;
				char szTotem[128] = "" ;
				if ( m_TargetID == 0x262 || m_TargetID == 0x263 || m_TargetID == 0x1FE || m_TargetID == 0x1FF )
				{
					ISynTotem* pTotem = g_objHero.QuerySynTotem () ;
					int nPower = pTotem->GetTotemPower ( (USHORT)m_TargetID ) ;
					sprintf ( szTotem, GameDataSetQuery()->GetStr ( 160704 ),
								CPlayer::GetRankName ( (USHORT)m_TargetID, g_objHero.GetDataEBC () ), nPower ) ;
					strcpy ( m_strText, szTotem ) ;
					ShowConfirmTextMLine ( 22, 16, 60, 0, 0xff0000, false ) ;
					strcpy ( m_strText, szText ) ;
				}
			}
			break ;
		case 312:
		case 313:
		case 414:
		case 415:
		case 427:
			ShowConfirmTextMLine ( 22, 16, 0, 0, 0xff0000, false ) ;
			break ;
		case 317:
		case 431:
			ShowConfirmTextMLine ( 26, 14, 0, 0, 0xffff00, false ) ;
			break ;
		case 702:
			if ( m_strText )
				ShowConfirmTextMLine ( 26, 14, 0, 0, 0xffff00, false ) ;
			break ;
		case 701:
			if ( m_strText )
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			break ;
		case 318:
			CMyBitmap::ShowString ( m_Pnt.x + 14, m_Pnt.y + 75, 0xff8040, GameDataSetQuery()->GetStr ( 145600 ),
									GameDataSetQuery()->GetStr ( 10049 ), 12 ) ;
			break ;
		case 417:
		case 419:
		case 420:
			{
				int nRoleX = m_ptRole.x ;
				int nRoleY = m_ptRole.y ;
				int nZoom = 100 ;
				int nOffsetX = 0 ;
				int nOffsetY = 0 ;
				if ( RoleDataQueryEx()->GetMonsterPlantDataEx ( m_TargetID, &nZoom, &nOffsetX, &nOffsetY ) )
				{
					nRoleX += nOffsetX ;
					nRoleY += nOffsetY ;
				}
				CMyPos posRole = { nRoleX, nRoleY } ;
				m_SimpleRole.ShowPet ( m_TargetID % 10000, posRole, 0, 0, nZoom, 1.0f ) ;
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
				IAni* pSash = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSashMoney01", EXIGENCE_IMMEDIATE ) ;
				if ( pSash == NULL )
					break ;
				int nSashX = m_Pnt.x - 90 ;
				int nSashY = m_Pnt.y + 115 ;
				pSash->Show ( 0, nSashX, nSashY ) ;
				CMyBitmap* pBmp = pSash->GetFrame ( 0 ) ;
				if ( pBmp == NULL )
					return FALSE ;
				int nWidth, nHeight ;
				pBmp->GetSize ( nWidth, nHeight ) ;
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				int nNameX = ( nWidth - strlen ( m_szName ) * sizeFont.iWidth ) / 4 ;
				CMyBitmap::ShowString ( nSashX + nNameX, nSashY + 2, 0xff00, m_szName, GameDataSetQuery()->GetStr ( 10049 ), 12 ) ;
			}
			break ;
		case 418:
			{
				CMyBitmap::ShowString ( m_Pnt.x + 34, m_Pnt.y + 28, 0xffff00, GameDataSetQuery()->GetStr ( 129408 ), CfmFont(), 14 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 14, m_Pnt.y + 48, 0xffff00, GameDataSetQuery()->GetStr ( 129409 ), CfmFont(), 14 ) ;
				char szColor[256] = "" ;
				strcpy ( szColor, GameDataSetQuery()->GetStr ( 129410 ) ) ;
				ShowConfirmTextMLine ( 22, 16, 40, 0, strtol ( szColor, NULL, 16 ), false ) ;
			}
			break ;
		case 435:
			if ( m_TargetID <= 4 )
				ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			else
			{
				char szText[256] = "" ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127279 ), m_TargetID ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 38, m_Pnt.y + 18, 0xffff00, szText, CfmFont(), 14 ) ;
				sprintf ( szText, GameDataSetQuery()->GetStr ( 127280 ), m_TargetID / 2 + m_TargetID % 2 ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 12, m_Pnt.y + 34, 0xffff00, szText, CfmFont(), 14 ) ;
				ShowConfirmTextMLine ( 26, 14, 16, 0, 0xff00, false ) ;
				CMyBitmap::ShowString ( m_Pnt.x + 62, m_Pnt.y + 93, 0xffff00, GameDataSetQuery()->GetStr ( 127283 ), CfmFont(), 14 ) ;
			}
			break ;
		case 457:
			CMyBitmap::ShowString ( m_Pnt.x + 14, m_Pnt.y + 48, 0xffff00, GameDataSetQuery()->GetStr ( 127627 ), CfmFont(), 18 ) ;
			m_ConfirmEdtData.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 527:
			{
				char szText[1024] = "" ;
				strcpy ( szText, m_strText ) ;
				ShowConfirmTextMLine ( 22, 16, 10, 0, 0xffff00, false ) ;
				char szRank[256] = "" ;
				int nPower = RoleDataQueryEx()->GetTotemPower ( g_objHero.GetData1840 () ) ;
				char* pszRank = CPlayer::GetRankName ( g_objHero.GetData1840 (), g_objHero.GetDataEBC () ) ;
				if ( pszRank )
					sprintf ( szRank, GameDataSetQuery()->GetStr ( 160556 ), pszRank,
								g_objHero.QuerySynTotem ()->GetData94 () * nPower / 100 ) ;
				strcpy ( m_strText, szRank ) ;
				ShowConfirmTextMLine ( 22, 16, 60, 0, 0xff0000, false ) ;
				strcpy ( m_strText, szText ) ;
			}
			break ;
		case 518:
			{
				CMyBitmap::ShowString ( m_Pnt.x + 27, m_Pnt.y + 20, 0xffff00, GameDataSetQuery()->GetStr ( 160251 ), CfmFont(), 18 ) ;
				m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
				int idStr[3] = { 160469, 160470, 160471 } ;
				int nOffset = 0 ;
				for ( int i = 0; i < 3; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 75 + nOffset, 0xffff00, GameDataSetQuery()->GetStr ( idStr[i] ), CfmFont(), 14 ) ;
					nOffset += CMyBitmap::GetFontSize () ;
				}
				m_dwData0E8 = 1 ;
			}
			break ;
		case 531:
			CMyBitmap::ShowString ( m_Pnt.x + 14, m_Pnt.y + 35, 0xffff00, GameDataSetQuery()->GetStr ( 160765 ), CfmFont(), 18 ) ;
			m_ConfirmEdtName.Show ( m_Pnt.x, m_Pnt.y ) ;
			break ;
		case 532:
			if ( m_TargetID != 0 )
			{
				int idStr[2] = { 160768, 160769 } ;
				int nOffset = 0 ;
				for ( int i = 0; i < 2; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + 15, m_Pnt.y + 48 + nOffset, 0xffff00, GameDataSetQuery()->GetStr ( idStr[i] ), CfmFont(), 18 ) ;
					nOffset += CMyBitmap::GetFontSize () + 5 ;
				}
			}
			break ;
		case 540:
			{
				DWORD dwColor = 0xffff00 ;
				if ( m_bData5A8 )
					dwColor = strtol ( GameDataSetQuery()->GetStr ( 160901 ), NULL, 16 ) ;
				ShowConfirmTextMLine ( 32, 16, 0, 10, dwColor, false ) ;
			}
			break ;
		case FRIENDDEL_CONFIRM:
		case FACTIONDEL_CONFIRM:
		case FACTIONADDALLY_CONFIRM:
		case ACTION_CONFIRM:
		case FRIENDADDSUC_CONFIRM:
		case CONFIRM_TYPE_46: case CONFIRM_TYPE_47: case CONFIRM_TYPE_49: case CONFIRM_TYPE_51:
		case CONFIRM_TYPE_52: case CONFIRM_TYPE_53: case CONFIRM_TYPE_55: case CONFIRM_TYPE_57: case CONFIRM_TYPE_64:
		case CONFIRM_TYPE_65: case CONFIRM_TYPE_69: case CONFIRM_TYPE_74: case CONFIRM_TYPE_75: case CONFIRM_TYPE_76:
		case CONFIRM_TYPE_77: case CONFIRM_TYPE_78: case CONFIRM_TYPE_80: case CONFIRM_TYPE_82: case CONFIRM_TYPE_83:
		case CONFIRM_TYPE_85:
		case 86: case 87: case 91: case 92: case 94: case 95: case 99: case 100:
		case 110: case 111: case 112: case 113: case 114: case 115: case 116: case 117: case 118: case 119:
		case 220: case 221: case 222: case 224: case 225:
		case 301: case 302: case 304: case 305: case 306: case 307: case 308: case 309: case 310: case 311:
		case 314: case 315: case 316: case 319:
		case 400: case 401: case 402: case 403: case 404: case 405: case 406:
		case 409: case 412: case 416: case 421: case 422: case 426: case 428: case 429: case 430:
		case 434: case 436: case 437: case 438: case 439: case 440: case 441: case 442: case 443:
		case 445: case 446: case 447: case 448: case 449: case 450:
		case 452: case 453: case 454: case 455: case 456:
		case 458: case 459: case 460: case 461: case 462: case 463: case 464:
		case 501: case 502: case 503: case 505: case 506: case 507: case 508: case 509: case 510: case 511: case 512: case 513:
		case 515: case 516: case 517: case 519: case 520: case 521: case 522: case 523: case 524: case 525: case 526:
		case 528: case 530: case 533: case 534: case 535: case 538: case 539: case 542: case 543: case 545:
		case 547: case 548: case 549: case 550: case 551: case 552: case 553: case 554: case 555: case 556: case 557: case 558:
		case 901: case 902:
		case 801: case 802: case 803:
			ShowConfirmTextMLine ( 22, 16, 0, 0, 0xffff00, false ) ;
			break ;
		default:
			break ;
		}

		if ( m_ConfirmImg.IsWindowEnabled () )
			m_ConfirmImg.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return TRUE ;
}

void CDlgConfirm::SetRichText(int nIconWidth, int nIconHeight)
{
	m_nIconWidth = nIconWidth ;
	m_nIconHeight = nIconHeight ;
	m_bRichText = true ;
}

BOOL CDlgConfirm::SetConfirmDlg(UINT uType, const char *strName, OBJID TargetID, DWORD dwData)
{
	this->EnableWindow ( true ) ;
	CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x1AD, 0 ) ;
	m_ConfirmEdtData.EnableWindow ( false ) ;
	m_ConfirmEdtData.SetWindowText ( "" ) ;
	m_ConfirmEdtName.EnableWindow(false);
	m_ConfirmBtnRegister.EnableWindow ( false ) ;
	m_ConfirmBtnPartner.EnableWindow ( false ) ;
	m_uType = uType ;
	m_TargetID = TargetID ;
	m_bRichText = false ;
	m_dwData17C = dwData ;
	m_bData5A8 = 0 ;

	CDlgConfirm::SetButtons(1);
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	rect.right = rect.left + 209 ;
	rect.bottom = rect.top + 170 ;
	CDlgConfirm::MoveWindow ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2, 209, 170, false ) ;
	m_ConfirmEdtData.SetNumber ( false ) ;
	m_ConfirmEdtData.SetZeroFirst ( false ) ;
	m_ConfirmEdtName.SetNumber ( false ) ;
	m_ConfirmEdtName.SetZeroFirst ( false ) ;
	m_ConfirmEdtName.SetPasswordType ( false ) ;

	switch ( uType )
	{
	case TRADE_CONFIRM:
	case TEAMJOIN_CONFIRM:
	case FACTIONJOIN_CONFIRM:
	case MPCCOURT_CONFIRM:
	case CONFIRM_TYPE_41:
		if ( strName )
		{
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case TEAMINVITE_CONFIRM:
		{
			if ( strName )
			{
				strcpy ( m_strText, strName ) ;
				int len = strlen ( m_strText ) ;
				m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
			}
			if ( m_TargetID )
			{
				m_dwEndTime = ::TimeGet () + 5000 ;
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 61068 ), strName ) ;
			}
		}
		break ;
	case FACTIONINVITE_CONFIRM:
		{
			if ( strName )
			{
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 10011 ) ) ;
				strcat ( m_strText, strName ) ;
				int len = strlen ( m_strText ) ;
				m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
			}
			CDlgConfirm::SetButtons(2);
		}
		break ;
	case MONEYDROP_CONFIRM:
		{
			CfmPlaySound ( this, "SoundDropMoneyOpen" ) ;
			m_nSkip = 0 ;
			m_ConfirmImg.EnableWindow ( true ) ;
			m_ConfirmImg.InsertImage ( "PublicBtnMoney01", 0, 0, false, 0xFF ) ;
			m_ConfirmEdtData.EnableWindow ( true ) ;
			m_ConfirmEdtData.SetNumber ( true ) ;
			m_ConfirmEdtData.SetZeroFirst ( false ) ;
			m_ConfirmEdtData.SetEditBkID("PublicSashName");
			m_ConfirmEdtData.SetFocus () ;
		}
		break ;
	case FRIENDDEL_CONFIRM:
		if ( m_TargetID == 3 )
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129902 ), strName ) ;
		else
			strcpy ( m_strText, GameDataSetQuery()->GetStr ( 10007 ) ) ;
		CfmPlaySound ( this, "SoundDelFriendOpen" ) ;
		break ;
	case ENEMYDEL_CONFIRM:
		CfmPlaySound ( this, "SoundDelEnemyOpen" ) ;
		break ;
	case FACTIONADDALLY_CONFIRM:
		{
			m_TargetID = TargetID;

			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(TargetID, false);
			if (pPlayer)
				sprintf( m_strText,GameDataSetQuery()->GetStr(160260),pPlayer->GetSyndicate(),pPlayer->GetName()) ;
			CDlgConfirm::SetButtons(1);
		}
		break;
	case FACTIONADDENEMY_CONFIRM:
		{
			CDlgConfirm::SetButtons(8);
			m_ConfirmBtnSpecial.ChangeImage ( "Synmousechoose" ) ;
			m_nSkip = 0;
			m_ConfirmEdtName.EnableWindow ( true ) ;
			CRect rcEdt ;
			m_ConfirmEdtName.GetWindowRect ( rcEdt ) ;
			CDlgConfirm::ScreenToClient ( rcEdt ) ;
			m_ConfirmEdtName.MoveWindow ( rcEdt.left - 20, rcEdt.top, rcEdt.Width (), rcEdt.Height (), false ) ;
			m_ConfirmEdtName.m_EditRect.MoveWindow ( m_rcEdtName.left - 20, m_rcEdtName.top, m_rcEdtName.Width (), m_rcEdtName.Height (), false ) ;
			if ( m_ConfirmImg.IsWindowEnabled () )
				m_ConfirmImg.EnableWindow ( false ) ;
			m_ConfirmEdtName.SetEditBkID("PublicSashName");
			m_ConfirmEdtName.SetFocus () ;
		}
		break;
	case FACTIONSUB_CONFIRM:
	case SPLITITEM_CONFIRM:
		{
			m_nSkip = 0 ;
			m_ConfirmEdtData.EnableWindow ( true ) ;
			m_ConfirmEdtData.SetEditBkID("PublicSashName");
			m_ConfirmEdtData.SetFocus () ;
		}
		break ;
	case MPCBOOTHADD_CONFIRM:
	case MPCBOOTHCHG_CONFIRM:
		{
			m_nSkip = 0 ;
			m_ConfirmEdtData.EnableWindow ( true ) ;
			m_ConfirmEdtData.SetEditBkID("PublicSashName");
			m_ConfirmEdtData.SetFocus () ;
			m_ConfirmEdtData.SetNumber ( true ) ;
			m_ConfirmEdtData.SetZeroFirst ( false ) ;
		}
		break ;
	case FACTIONDEL_CONFIRM:
		{
			CfmPlaySound ( this, "SoundFactionDelOpen" ) ;
			if ( strName )
			{
				strcpy ( m_strText, strName ) ;
				CDlgConfirm::SetButtons ( 1 ) ;
			}
		}
		break ;
	case BOOTHOPEN_CONFIRM:
		m_strText[0] = 0 ;
		if ( strName )
		{
			CDlgConfirm::SetButtons(5);
			m_ConfirmBtnSpecial.ChangeImage ( "BoothBuy" ) ;
			m_ConfirmBtnSpecial.SetImageOffset ( 0, -21 ) ;
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
		}
		m_TargetID = TargetID ;
		break ;
	case IMPTITEM_CONFIRM:
	case DROPITEM_CONFIRM:
	case MONSTERDROP_CONFIRM:
	case 532:
		m_TargetID = TargetID;
		break;
	case EXIT_CONFIRM:
		if ( g_objHero.TestStatus ( USERSTATUS_SORB_REFLECT ) )
		{
			strcpy ( m_strText, GameDataSetQuery()->GetStr ( 142243 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		else
		{
			if ( TargetID == 1 )
				CfmPlaySound ( this, "SoundReloginOpen" ) ;
			else if ( TargetID == 0 )
				CfmPlaySound ( this, "SoundExitOpen" ) ;
			CDlgConfirm::SetButtons(8);
			m_ConfirmBtnSpecial.ChangeImage ( "Exercise" ) ;
		}
		break ;
	case FRIENDADD_CONFIRM:
		if ( strName != NULL )
		{
			m_dwEndTime = ::TimeGet () + 30000 ;
			strcpy( m_strText, strName ) ;
			CDlgConfirm::SetButtons(2);
		}
		break ;
	case FRIENDADDSUC_CONFIRM:
		if ( strName != NULL )
		{
			strcpy( m_strText, strName ) ;
		}
		break ;
	case ACTION_CONFIRM:
		if ( strName != NULL )
		{
			strcpy( m_strText, strName ) ;

			CDlgConfirm::SetButtons(0);

		}
		break ;
	case TEAMDISMISS_CONFIRM:
		if ( TargetID == 0 )
			CfmPlaySound ( this, "SoundTeamDismissOpen" ) ;
		else
			CfmPlaySound ( this, "SoundTeamLeaveOpen" ) ;
		break ;
	case CONFIRM_TYPE_37:
		CfmPlaySound ( this, "SoundOutBroodEggOpen" ) ;
		break ;
	case CONFIRM_TYPE_38:
		{
			CfmPlaySound ( this, "SoundRenameOpen" ) ;
			const char* pszName = strName ;
			if ( pszName == NULL )
				pszName = GameDataSetQuery()->GetStr ( 10313 ) ;
			strcpy ( m_strText, pszName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_nSkip = 0 ;
			m_ConfirmEdtName.SetWindowText ( m_strText ) ;
			m_ConfirmEdtName.EnableWindow ( true ) ;
			m_ConfirmEdtName.SetEditBkID ( "PublicSashName" ) ;
			::PostMessage ( m_hWnd, CFM_FOCUS_NAME, 0, 0 ) ;
		}
		break ;
	case CONFIRM_TYPE_39:
		CfmPlaySound ( this, "SoundMonsterForgetSkillOpen" ) ;
		break ;
	case CONFIRM_TYPE_40:
		CfmPlaySound ( this, "SoundBroodEggOpen" ) ;
		break ;
	case CONFIRM_TYPE_42:
	case CONFIRM_TYPE_43:
		{
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case CONFIRM_TYPE_44:
		CDlgConfirm::SetButtons(0);
		break ;
	case CONFIRM_TYPE_45:
		{
			switch ( TargetID )
			{
			case 1:
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140010 ) ) ;
				break ;
			case 2:
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140049 ) ) ;
				break ;
			case 101:
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 140055 ), strName ) ;
				break ;
			case 102:
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 140056 ), strName ) ;
				break ;
			case 103:
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160034 ), strName ) ;
				break ;
			default:
				strcpy ( m_strText, "ERROR" ) ;
				break ;
			}
			int len = strlen ( m_strText ) ;
			m_TargetID = TargetID ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
		}
		break ;
	case CONFIRM_TYPE_46:
		{
			if ( TargetID == 1 )
			{
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140401 ) ) ;
			}
			else if ( TargetID == 2 )
			{
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 161216 ), strName ) ;
			}
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
			m_TargetID = TargetID ;
		}
		break ;
	case CONFIRM_TYPE_47:
		{
			m_TargetID = TargetID ;
			if ( TargetID == 1 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140502 ) ) ;
			else if ( TargetID == 2 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140503 ) ) ;
			else if ( TargetID == 3 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140504 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case CONFIRM_TYPE_48:
		m_dwEndTime = ::TimeGet () + 120000 ;
		strcpy ( m_strText, strName ) ;
		break ;
	case CONFIRM_TYPE_49:
		{
			m_TargetID = TargetID ;
			if ( TargetID == 1 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140804 ) ) ;
			else if ( TargetID == 2 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 140805 ) ) ;
			else if ( TargetID == 3 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 160039 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case CONFIRM_TYPE_50:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		m_strBg = "PublicInfoBG02" ;
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160881 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160882 ) ) ;
			CDlgConfirm::SetButtons ( 12 ) ;
		}
		break ;
	case CONFIRM_TYPE_53:
	case 430:
		{
			char szMsg[256] ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140706 ), m_TargetID ) ;
			strcpy ( m_strText, szMsg ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
		}
		break ;
	case CONFIRM_TYPE_54:
		{
			char szMsg[256] ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 129002 ), m_TargetID, strName ) ;
			strcpy ( m_strText, szMsg ) ;
			strcpy ( m_szName, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			CDlgConfirm::OffsetButtons ( 0, 12 ) ;
		}
		break ;
	case CONFIRM_TYPE_56:
		{
			if ( m_TargetID == 0 )
			{
				char szExp[64] = "" ;
				_i64toa ( g_objHero.m_objTeam.GetMemberExp ( g_objHero.GetID () ), szExp, 10 ) ;
				InsertComma ( szExp ) ;
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120130 ), szExp ) ;
			}
			else
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 120131 ) ) ;
			if ( m_strText )
			{
				int len = strlen ( m_strText ) ;
				m_nLeftLeft = ( ACTION_MSG_WIDTH*CMyBitmap::GetFontSize()/2 - ( float )len * CMyBitmap::GetFontSize()/2  - 86) / 2;
			}
		}
		break ;
	case CONFIRM_TYPE_58:
		{
			if ( m_TargetID == 0 )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120147 ) ) ;
			else if ( m_TargetID == 1 )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120148 ) ) ;
			else if ( m_TargetID == 3 )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120149 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case CONFIRM_TYPE_61:
		if ( m_TargetID )
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120163 ) ) ;
		else
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120164 ) ) ;
		CDlgConfirm::SetButtons(0);
		break ;
	case CONFIRM_TYPE_62:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 120162 ) ) ;
		CDlgConfirm::SetButtons(0);
		break ;
	case CONFIRM_TYPE_67:
	case 408:
		strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		break ;
	case CONFIRM_TYPE_68:
		{
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127022 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case CONFIRM_TYPE_69:
		{
			CfmPlaySound ( this, "SoundDropMonsterOpen" ) ;
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
		}
		break ;
	case CONFIRM_TYPE_70:
		strcpy ( m_strText, strName ) ;
		this->SetRichText ( 20, 20 ) ;
		break ;
	case CONFIRM_TYPE_71:
	case CONFIRM_TYPE_81:
		if ( TargetID % 1000 == 15 )
			strcpy ( m_strText, GameDataSetQuery()->GetStr ( 142552 ) ) ;
		else
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127053 ), TargetID % 1000, TargetID % 1000, TargetID / 1000 ) ;
		break ;
	case CONFIRM_TYPE_72:
	case CONFIRM_TYPE_73:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			else
				strcpy ( m_strText, "" ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons(0);
		}
		break ;
	case CONFIRM_TYPE_75:
	case 441:
		{
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons(7);
			m_ConfirmBtnSpecial.ChangeImage ( "PayFromDepot" ) ;
			m_ConfirmBtnOk.ChangeImage ( "PayFromEmony" ) ;
		}
		break ;
	case CONFIRM_TYPE_80:
		{
			strcpy ( m_strText, GameDataSetQuery()->GetStr ( 141909 ) ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
		}
		break ;
	case TEACHER_CONFIRM:
	case STUDENT_CONFIRM:
	case CONFIRM_TYPE_51: case CONFIRM_TYPE_52: case CONFIRM_TYPE_55: case CONFIRM_TYPE_57:
	case CONFIRM_TYPE_64: case CONFIRM_TYPE_65: case CONFIRM_TYPE_74: case CONFIRM_TYPE_76: case CONFIRM_TYPE_77:
	case CONFIRM_TYPE_78: case CONFIRM_TYPE_82: case CONFIRM_TYPE_83: case CONFIRM_TYPE_85:
	case 91: case 92: case 99: case 111: case 118:
	case 300: case 301: case 302: case 304: case 305: case 306: case 307: case 308: case 310: case 311: case 314: case 315: case 316:
	case 412: case 434: case 442: case 443:
	case 543: case 545: case 547: case 548: case 550: case 551: case 552: case 553: case 554: case 555:
	case 901: case 902:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
		}
		break;
	case CONFIRM_TYPE_TEXT:
	case 117:
		if ( strName )
		{
			CDlgConfirm::SetButtons(0);
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;

	case 86:
		strcpy ( m_strText, GameDataSetQuery()->GetStr ( 160052 ) ) ;
		break ;
	case 87:
		if ( TargetID == 0 )
		{
			CDlgConfirm::SetButtons ( 0 ) ;
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160053 ) ) ;
		}
		else
		{
			CDlgConfirm::SetButtons ( 1 ) ;
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160054 ) ) ;
		}
		m_TargetID = TargetID ;
		break ;
	case 90:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		m_strBg = "PublicInfoBG02" ;
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160890 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160891 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160892 ) ) ;
			CDlgConfirm::SetButtons ( 12 ) ;
		}
		break ;
	case 93:
	case 504:
		{
			CDlgConfirm::MoveWindow ( CMyBitmap::GetScreenWidth () / 2 - rect.Width () / 2 - 50, CMyBitmap::GetScreenHeight () / 2 - rect.Height () / 2,
									  rect.Width (), rect.Height (), false ) ;
			m_nSkip = 0 ;
			m_ConfirmImg.EnableWindow ( true ) ;
			m_ConfirmImg.InsertImage ( "PublicBtnMoney01", 0, 0, false, 0xFF ) ;
			m_ConfirmEdtData.SetNumber ( true ) ;
			m_ConfirmEdtData.SetZeroFirst ( false ) ;
			m_ConfirmEdtData.EnableWindow ( true ) ;
			m_ConfirmEdtData.SetEditBkID ( "PublicSashName" ) ;
			m_ConfirmEdtData.SetFocus () ;
			if ( m_uType == 504 )
				strcpy ( m_strText, GameDataSetQuery()->GetStr ( 160290 + ( ( int )g_objHero.GetData2768 () > 300000 ) ) ) ;
		}
		break ;
	case 94:
		{
			HeroRecord14AC* pRecord = g_objHero.GetRecord14AC ( m_TargetID ) ;
			if ( pRecord )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129068 ), pRecord->szName ) ;
			else
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129068 ), m_TargetID ) ;
			CDlgConfirm::SetButtons ( 1 ) ;
		}
		break ;
	case 95:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129069 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 96:
	case 98:
	case 514:
		{
			if ( !strName )
				break ;
			m_TargetID = TargetID ;
			if ( uType == 96 || uType == 98 )
			{
				if ( TargetID == 0 )
					sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160127 ), strName ) ;
				else if ( TargetID == 1 )
					sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160128 ), strName ) ;
				else if ( TargetID == 2 )
					sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160448 ), strName ) ;
			}
			else if ( uType == 514 )
				strcpy ( m_strText, strName ) ;
			CDlgConfirm::SetButtons ( 1 ) ;
			CRect rcOk, rcCancel ;
			m_ConfirmBtnOk.GetWindowRect ( rcOk ) ;
			CDlgConfirm::ScreenToClient ( rcOk ) ;
			m_ConfirmBtnCancel.GetWindowRect ( rcCancel ) ;
			CDlgConfirm::ScreenToClient ( rcCancel ) ;
			m_ConfirmBtnOk.MoveWindow ( rcOk.left, rcOk.top + 18, rcOk.Width (), rcOk.Height (), true ) ;
			m_ConfirmBtnCancel.MoveWindow ( rcCancel.left, rcCancel.top + 18, rcCancel.Width (), rcCancel.Height (), true ) ;
			m_strBg = "PublicInfoBG03" ;
			if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
			{
				if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160881 ) ) ;
				else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160882 ) ) ;
				else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160883 ) ) ;
				CDlgConfirm::SetButtons ( 13 ) ;
			}
		}
		break ;
	case 100:
		{
			HeroRecord61E0* pRecord = &g_objHero.m_rec61E0 ;
			if ( !pRecord )
			{
				this->EnableWindow ( false ) ;
				return false ;
			}
			char szName[64] = "" ;
			strcpy ( szName, pRecord->szName ) ;
			char szAmount1[128] = "" ;
			char szAmount2[128] = "" ;
			_ui64toa ( ( ( unsigned __int64 )pRecord->dwData44 << 32 ) | pRecord->dwData40, szAmount1, 10 ) ;
			_ui64toa ( ( ( unsigned __int64 )pRecord->dwData4C << 32 ) | pRecord->dwData48, szAmount2, 10 ) ;
			InsertComma ( szAmount1 ) ;
			InsertComma ( szAmount2 ) ;
			char szMsg[256] = "" ;
			sprintf ( szMsg, GameDataSetQuery()->GetStr ( 160111 ), szName, szAmount1, szAmount2 ) ;
			strcpy ( m_strText, szMsg ) ;
			this->AddKeyword ( szAmount1, 0xFF0000 ) ;
			this->AddKeyword ( szAmount2, 0xFF0000 ) ;
			CDlgConfirm::SetButtons ( 0 ) ;
		}
		break ;
	case 110:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129107 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 112:
	case 113:
		{
			m_TargetID = TargetID ;
			if ( uType == 112 )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160146 ), strName ) ;
			else
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160145 ), strName ) ;
			if ( strlen ( strName ) <= 12 )
			{
				this->AddKeyword ( strName, 0xFF0000 ) ;
				CDlgConfirm::SetButtons ( 1 ) ;
			}
			else
			{
				char szName[255] = "" ;
				strncpy ( szName, strName, 12 ) ;
				this->AddKeyword ( szName, 0xFF0000 ) ;
				memset ( szName, 0, sizeof ( szName ) ) ;
				strcpy ( szName, strName + 12 ) ;
				this->AddKeyword ( szName, 0xFF0000 ) ;
				CDlgConfirm::SetButtons ( 1 ) ;
			}
		}
		break ;
	case 114:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160147 ), strName ) ;
		this->AddKeyword ( strName, 0xFF0000 ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 115:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 160148 ), strName ) ;
		this->AddKeyword ( strName, 0xFF0000 ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 116:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129209 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 119:
		strcpy ( m_strText, GameDataSetQuery()->GetStr ( 160182 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 220:
	case 221:
	case 416:
	case 422:
	case 501:
	case 509:
	case 549:
	case 556:
		strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 222:
		strcpy ( m_strText, GameDataSetQuery()->GetStr ( 160239 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 223:
		CfmPlaySound ( this, "SoundDepotPassOpen" ) ;
		strcpy ( m_strText, strName ? strName : "" ) ;
		m_ConfirmEdtName.SetWindowText ( "" ) ;
		m_ConfirmEdtName.EnableWindow ( true ) ;
		m_ConfirmEdtName.SetPasswordType ( true ) ;
		m_ConfirmEdtName.SetFocus () ;
		m_ConfirmEdtName.SetEditBkID ( "PublicSashName" ) ;
		break ;
	case 224:
	case 517:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 225:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 110113 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 303:
	case 527:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons ( 2 ) ;
		}
		break ;
	case 309:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons ( 0 ) ;
		}
		break ;
	case 312:
		CDlgConfirm::SetButtons ( 0 ) ;
	case 313:
	case 427:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
		}
		break ;
	case 317:
	case 429:
	case 449:
	case 520:
	case 521:
	case 522:
	case 523:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 318:
		{
			m_TargetID = TargetID ;
			m_strBg = "letter_skyrocket" ;
			CDlgConfirm::SetButtons ( 4 ) ;
			m_ConfirmEdtName.EnableWindow ( true ) ;
			::PostMessage ( m_hWnd, CFM_FOCUS_NAME, 0, 0 ) ;
			int nX = atoi ( GameDataSetQuery()->GetStr ( 145601 ) ) ;
			int nY = atoi ( GameDataSetQuery()->GetStr ( 145602 ) ) ;
			if ( nX > 0 || nY != 0 )
			{
				int nWidth = m_rcEdtName.right - m_rcEdtName.left ;
				int nHeight = m_rcEdtName.bottom - m_rcEdtName.top ;
				m_ConfirmEdtName.MoveWindow ( nX, nY, 0, 0, false ) ;
				m_ConfirmEdtName.m_EditRect.MoveWindow ( nX, nY, ( nWidth + nX ) - nX, ( nHeight + nY ) - nY, false ) ;
				CPoint pt ( 0, 0 ) ;
				CDlgConfirm::ClientToScreen ( &pt ) ;
				m_ConfirmEdtName.ReInit ( pt.x, pt.y ) ;
			}
		}
		break ;
	case 319:
	case 524:
	case 525:
	case 526:
	case 530:
	case 533:
	case 534:
	case 535:
	case 538:
	case 539:
		m_TargetID = TargetID ;
	case 447:
	case 448:
	case 450:
	case 452:
	case 506:
	case 511:
	case 512:
	case 513:
	case 515:
	case 516:
	case 519:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 400:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129247 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 401:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129246 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 402:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129245 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 403:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129244 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 404:
		if ( g_objHero.QueryData5E10 ( 0 ) )
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129998 ), m_TargetID ) ;
		else
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129241 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 405:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129242 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 406:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129243 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 409:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129255 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 410:
	case 411:
	case 413:
		{
			if ( strName )
				strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons ( uType == 410 ? 9 : 8 ) ;
			m_ConfirmBtnSpecial.ChangeImage ( "PublicBtnBuy" ) ;
			m_strBg = "PublicInfoBG02" ;
			if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
			{
				if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160890 ) ) ;
				else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160891 ) ) ;
				else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
					strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160892 ) ) ;
				CDlgConfirm::SetButtons ( 12 ) ;
			}
		}
		break ;
	case 414:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129286 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 415:
		sprintf ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 417:
		strcpy ( m_szName, strName ) ;
		strcpy ( m_strText, strName ) ;
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129406 ), strName ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 418:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129407 ), strName, m_nIconWidth, m_nIconHeight * m_nIconWidth ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 419:
		strcpy ( m_szName, strName ) ;
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129411 ), m_nIconHeight, m_nIconWidth * m_nIconHeight ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 420:
		strcpy ( m_szName, strName ) ;
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129412 ), m_nIconHeight ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 421:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127200 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 423:
		strcpy ( m_strText, GameDataSetQuery()->GetStr ( 127220 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		m_strBg = "PublicInfoBG02" ;
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () && g_objHero.QueryAntiAddiction ()->GetState () != 0 )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160896 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160897 ) ) ;
			CDlgConfirm::SetButtons ( 12 ) ;
		}
		break ;
	case 425:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		m_strBg = "PublicInfoBG02" ;
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () && g_objHero.QueryAntiAddiction ()->GetState () != 0 )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160896 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160897 ) ) ;
			CDlgConfirm::SetButtons ( 12 ) ;
		}
		break ;
	case 424:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( m_TargetID + 128199 ) ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 426:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127256 ) ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 431:
	case 432:
		{
			GameMapFileInfo* pMap = GetGameMapFile ( g_objHero.GetData1440 () ) ;
			if ( pMap )
			{
				const char* pszMap = pMap->strName.c_str () ;
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( uType == 431 ? 127263 : 127264 ), pszMap, pszMap ) ;
			}
			else
				sprintf ( m_strText, "" ) ;
			CDlgConfirm::SetButtons ( 1 ) ;
		}
		break ;
	case 433:
		{
			HERO_RECORD1C04* pRecord = g_objHero.GetRecord1C04 () ;
			if ( g_objHero.GetData1440 () != pRecord->dwData0C )
				break ;
			GameMapFileInfo* pMap = GetGameMapFile ( g_objHero.GetData1440 () ) ;
			if ( pMap )
				sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127265 ), pMap->strName.c_str (), pRecord->dwData18, pMap->strName.c_str () ) ;
			else
				sprintf ( m_strText, "" ) ;
			CDlgConfirm::SetButtons ( 1 ) ;
		}
		break ;
	case 435:
		if ( m_TargetID <= 4 )
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127286 ), m_TargetID, m_TargetID / 2 + m_TargetID % 2 ) ;
		else
			sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127281 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 436:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127282 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 437:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127285 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 438:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127284 ), m_TargetID ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 439:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127268 ) ) ;
		CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 440:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 121004 ), strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 444:
		CDlgConfirm::SetButtons ( 0 ) ;
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127318 ), strName ) ;
		break ;
	case 445:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 127344 ), strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 446:
		m_TargetID = TargetID ;
		if ( strName )
			strcpy ( m_strText, strName ) ;
		if ( TargetID == 0 )
			CDlgConfirm::SetButtons ( 0 ) ;
		else
			CDlgConfirm::SetButtons ( 15 ) ;
		break ;
	case 453:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 454:
	case 455:
	case 458:
	case 460:
	case 462:
	case 463:
	case 464:
	case 456:
	case 461:
		strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 457:
		m_nSkip = 0 ;
		m_ConfirmEdtData.EnableWindow ( true ) ;
		m_ConfirmEdtData.SetNumber ( true, false ) ;
		m_ConfirmEdtData.SetEditBkID ( "PublicSashName" ) ;
		m_ConfirmEdtData.SetFocus () ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 459:
		m_TargetID = TargetID ;
		if ( strName )
			strcpy ( m_strText, strName ) ;
		if ( m_TargetID != 0 )
			CDlgConfirm::SetButtons ( 15 ) ;
		else
			CDlgConfirm::SetButtons ( 0 ) ;
		break ;
	case 502:
	case 503:
	case 528:
	case 557:
	case 558:
		m_TargetID = TargetID ;
		strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 505:
		m_TargetID = TargetID ;
		if ( strName )
			strcpy ( m_strText, strName ) ;
		CDlgConfirm::SetButtons ( 4 ) ;
		break ;
	case 507:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129317 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 508:
		sprintf ( m_strText, GameDataSetQuery()->GetStr ( 129319 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 510:
		strcpy ( m_strText, GameDataSetQuery()->GetStr ( 129286 ) ) ;
		CDlgConfirm::SetButtons ( 1 ) ;
		break ;
	case 518:
	case 531:
		{
			int nUp = ( uType == 518 ) ? 40 : 15 ;
			m_TargetID = TargetID ;
			CDlgConfirm::SetButtons ( 1 ) ;
			m_nSkip = 0 ;
			m_ConfirmEdtName.SetWindowText ( "" ) ;
			m_ConfirmEdtName.EnableWindow ( true ) ;
			CRect rcEdt ;
			m_ConfirmEdtName.GetWindowRect ( rcEdt ) ;
			CDlgConfirm::ScreenToClient ( rcEdt ) ;
			m_ConfirmEdtName.MoveWindow ( rcEdt.left - 20, rcEdt.top - nUp, rcEdt.Width (), rcEdt.Height (), false ) ;
			m_ConfirmEdtName.m_EditRect.MoveWindow ( m_rcEdtName.left - 20, m_rcEdtName.top - nUp, m_rcEdtName.Width (), m_rcEdtName.Height (), false ) ;
			if ( m_ConfirmImg.IsWindowEnabled () )
				m_ConfirmImg.EnableWindow ( false ) ;
			m_ConfirmEdtName.SetEditBkID ( "PublicSashName" ) ;
			m_ConfirmEdtName.SetFocus () ;
		}
		break ;
	case 540:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		m_strBg = "Avo_d3" ;
		CDlgConfirm::SetButtons ( 14 ) ;
		break ;
	case 541:
		if ( strName )
			strcpy ( m_strText, strName ) ;
		m_TargetID = TargetID ;
		CDlgConfirm::SetButtons ( 1 ) ;
		m_strBg = "PublicInfoBG02" ;
		if ( g_objHero.QueryAntiAddiction ()->IsEnable () )
		{
			if ( g_objHero.QueryAntiAddiction ()->GetState () == 0 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160893 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 1 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160894 ) ) ;
			else if ( g_objHero.QueryAntiAddiction ()->GetState () == 2 )
				strcpy ( m_strText2, GameDataSetQuery()->GetStr ( 160895 ) ) ;
			CDlgConfirm::SetButtons ( 12 ) ;
		}
		break ;
	case 542:
		if ( strName )
		{
			CDlgConfirm::SetButtons ( 5 ) ;
			m_ConfirmBtnSpecial.ChangeImage ( "anewinput" ) ;
			m_ConfirmBtnSpecial.SetImageOffset ( -10, 0 ) ;
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
		}
		m_TargetID = TargetID ;
		break ;
	case 601:
		if ( strName )
		{
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
			m_TargetID = TargetID ;
		}
		else
		{
			strcpy ( m_strText, " " ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
			m_TargetID = TargetID ;
		}
		break ;
	case 701:
	case 702:
		{
			CDlgConfirm::SetButtons ( 1 ) ;
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH - ( float )len * CMyBitmap::GetFontSize()/2 ) / 2;
		}
		break ;
	case 801:
		if ( strName )
		{
			CDlgConfirm::SetButtons ( 5 ) ;
			m_ConfirmBtnSpecial.ChangeImage ( "PayFromEmony" ) ;
			m_ConfirmBtnSpecial.SetImageOffset ( -10, 0 ) ;
			strcpy ( m_strText, strName ) ;
			int len = strlen ( m_strText ) ;
			m_nLeftLeft = ( _DLG_WIDTH_WIDE - len * 18 / 2 ) / 2 ;
		}
		m_TargetID = TargetID ;
		break ;
	case 802:
	case 803:
		if ( strName )
		{
			CDlgConfirm::SetButtons ( 1 ) ;
			strcpy ( m_strText, strName ) ;
		}
		m_TargetID = TargetID ;
		break ;
	default:
		break ;
	}
	return true ;
}

void CDlgConfirm::OnChangeConfirmEdtData()
{
	char strTemp[12] ;
	m_ConfirmEdtData.GetWindowText ( strTemp, 12 ) ;
	if ( !strcmp ( strTemp, "0" ) )
	{
		m_ConfirmEdtData.SetWindowText ( NULL ) ;
		return ;
	}

	m_nSkip++ ;
	if ( m_nSkip % 2 == 0 )
		return ;

	int nLength = m_ConfirmEdtData.GetWindowTextLength () ;
	if ( nLength >= 3 )
	{
		char* pstrTemp = strchr ( strTemp, ',' ) ;
		if ( pstrTemp != NULL )
		{
			char strText[12] ;
			char strNum[12] ;
			strncpy ( strText, strTemp, pstrTemp - strTemp ) ;
			strText[pstrTemp - strTemp] = 0 ;
			strcat ( strText, pstrTemp + 1 ) ;
			pstrTemp = strchr ( strText, ',' ) ;
			if ( pstrTemp != NULL )
			{
				strncpy ( strTemp, strText, pstrTemp - strText ) ;
				strTemp[pstrTemp - strText] = 0 ;
				strcat ( strTemp, pstrTemp + 1 ) ;
				strcpy ( strNum, strTemp ) ;
			}
			else
				strcpy ( strNum, strText ) ;

			if ( strNum != NULL )
			{
				m_nEdtNum = atoi ( strNum ) ;
				int nlen = strlen ( strNum ) ;
				CString cstrText = strNum;
				if ( nlen > 3 && nlen < 7 )
					cstrText.Insert ( nlen - 3, ',' ) ;
				else if ( nlen >= 7 )
				{
					if ( nlen >= 10 )
						cstrText.Delete ( 9, nlen - 9 ) ;
					m_nEdtNum = atoi ( cstrText ) ;
					int nNewLen = cstrText.GetLength () ;
					cstrText.Insert ( nNewLen - 6, ',' ) ;
					cstrText.Insert ( nNewLen - 2, ',' ) ;
				}
				m_ConfirmEdtData.SetWindowText ( cstrText ) ;
				m_ConfirmEdtData.SetSel ( 12, 12 ) ;

			}
		}
		else
		{
			m_nEdtNum = atoi ( strTemp ) ;
			CString cstrText = strTemp;
			int nlen = strlen ( strTemp ) ;
			if ( nlen > 3 && nlen < 7 )
				cstrText.Insert ( nlen - 3, ',' ) ;
			else if ( nlen >= 7 )
			{
				if ( nlen >= 10 )
					cstrText.Delete ( 9, nlen - 9 ) ;
				m_nEdtNum = atoi ( cstrText ) ;
				int nNewLen = cstrText.GetLength () ;
				cstrText.Insert ( nNewLen - 6, ',' ) ;
				cstrText.Insert ( nNewLen - 2, ',' ) ;
			}
			m_ConfirmEdtData.SetWindowText ( cstrText ) ;
			m_ConfirmEdtData.SetSel ( 12, 12 ) ;
		}
	}
	else
	{
		m_nSkip = 0 ;
		m_nEdtNum = atoi ( strTemp ) ;
	}

}

void CDlgConfirm::SetButtons(int nMode)
{
	CRect rcWnd ;
	CMyDialog::GetDlgRect ( rcWnd ) ;
	m_ConfirmBtnExercise.EnableWindow ( false ) ;
	if ( nMode != 12 && nMode != 13 && nMode != 14 )
	{
		m_ConfirmBtnCancel.MoveWindow ( m_rcBtnCancel, false ) ;
		m_ConfirmBtnOk.MoveWindow ( m_rcBtnOk, false ) ;
		m_ConfirmEdtName.MoveWindow ( m_rcEdtName.left, m_rcEdtName.top, 0, 0, false ) ;
		m_ConfirmEdtName.m_EditRect.MoveWindow ( m_rcEdtName, false ) ;
		m_ConfirmBtnSpecial.SetImageOffset ( 0, 0 ) ;
		CPoint pt ( 0, 0 ) ;
		CDlgConfirm::ClientToScreen ( &pt ) ;
		m_ConfirmEdtName.ReInit ( pt.x, pt.y ) ;
		m_ConfirmBtnSpecial.EnableWindow ( false ) ;
	}

	switch(nMode)
	{
	case 0:
		{
			m_ConfirmBtnCancel.EnableWindow(false);
			m_ConfirmBtnOk.ChangeImage ( "PublicConfirm" ) ;
			CRect rc = m_rcBtnOk ;
			rc.OffsetRect ( rcWnd.Width () / 2 - ( m_rcBtnOk.left + m_rcBtnOk.right ) / 2, 0 ) ;
			m_ConfirmBtnOk.MoveWindow ( rc, false ) ;
			m_ConfirmBtnOk.EnableWindow();
		}
		break;
	case 1:
	case 11:
		m_ConfirmBtnCancel.ChangeImage ( "PublicCancel" ) ;
		m_ConfirmBtnOk.ChangeImage ( "PublicConfirm" ) ;
		m_ConfirmBtnOk.EnableWindow();
		m_ConfirmBtnCancel.EnableWindow();
		m_ConfirmBtnSpecial.EnableWindow ( false ) ;
		break;
	case 2:
		m_ConfirmBtnCancel.ChangeImage ( "PublicRefuse" ) ;
		m_ConfirmBtnOk.ChangeImage ( "PublicAgree" ) ;
		m_ConfirmBtnOk.EnableWindow();
		m_ConfirmBtnCancel.EnableWindow();
		break;
	case 3:
	case 7:
	case 8:
		{
			m_ConfirmBtnOk.ChangeImage ( "PublicConfirm" ) ;
			m_ConfirmBtnCancel.ChangeImage ( "PublicCancel" ) ;
			int nSpecialWidth ;
			if ( nMode == 7 || nMode == 8 )
				nSpecialWidth = m_rcBtnSpecial.Width () / 3 + m_rcBtnSpecial.Width () ;
			else
				nSpecialWidth = m_rcBtnSpecial.Width () ;
			int nOkWidth ;
			if ( nMode == 7 )
				nOkWidth = m_rcBtnOk.Width () / 3 + m_rcBtnOk.Width () ;
			else
				nOkWidth = m_rcBtnOk.Width () ;
			int nCancelWidth = m_rcBtnCancel.Width () ;
			int nSpace = ( rcWnd.right - nCancelWidth - nOkWidth - nSpecialWidth - rcWnd.left - 32 ) / 2 ;
			int nOkLeft = nSpace + nSpecialWidth + 16 ;
			int nCancelLeft = nOkLeft + nSpace + nOkWidth ;
			CRect rc = m_rcBtnSpecial ;
			m_ConfirmBtnSpecial.MoveWindow ( 16, rc.top, nSpecialWidth, rc.Height (), false ) ;
			rc = m_rcBtnOk ;
			rc.left = nOkLeft ;
			rc.right = nOkLeft + nOkWidth ;
			m_ConfirmBtnOk.MoveWindow ( rc, false ) ;
			rc = m_rcBtnCancel ;
			rc.left = nCancelLeft ;
			rc.right = nCancelLeft + nCancelWidth ;
			m_ConfirmBtnCancel.MoveWindow ( rc, false ) ;
			m_ConfirmBtnSpecial.EnableWindow ( true ) ;
			m_ConfirmBtnOk.EnableWindow ( true ) ;
			m_ConfirmBtnCancel.EnableWindow ( true ) ;
		}
		break;
	case 4:
		{
			CRect rc ( 20, 42, 20 + m_rcEdtName.Width (), 42 + m_rcEdtName.Height () ) ;
			m_ConfirmEdtName.MoveWindow ( rc.left, rc.top, 0, 0, false ) ;
			m_ConfirmEdtName.m_EditRect.MoveWindow ( rc, false ) ;
			CPoint ptEdit ( 0, 0 ) ;
			CDlgConfirm::ClientToScreen ( &ptEdit ) ;
			m_ConfirmEdtName.ReInit ( ptEdit.x, ptEdit.y ) ;
		}
		break;
	case 5:
	case 6:
		{
			int nSpecialWidth ;
			if ( nMode == 6 )
				nSpecialWidth = m_rcBtnSpecial.Width () / 3 + m_rcBtnSpecial.Width () ;
			else
				nSpecialWidth = m_rcBtnSpecial.Width () ;
			int nCancelWidth = m_rcBtnCancel.Width () ;
			int nOkWidth = m_rcBtnOk.Width () ;
			int nSpace = ( rcWnd.right - nCancelWidth - nOkWidth - nSpecialWidth - rcWnd.left - 32 ) / 2 ;
			int nCancelLeft = nSpace + nOkWidth + 16 ;
			int nSpecialLeft = nSpace + nCancelLeft + nCancelWidth ;
			CRect rc = m_rcBtnOk ;
			m_ConfirmBtnOk.MoveWindow ( 16, rc.top, nOkWidth, rc.Height (), false ) ;
			rc = m_rcBtnCancel ;
			rc.left = nCancelLeft ;
			rc.right = nCancelLeft + nCancelWidth ;
			m_ConfirmBtnCancel.MoveWindow ( rc, false ) ;
			rc = m_rcBtnSpecial ;
			rc.left = nSpecialLeft ;
			rc.right = nSpecialLeft + nSpecialWidth ;
			m_ConfirmBtnSpecial.MoveWindow ( rc, false ) ;
			m_ConfirmBtnSpecial.EnableWindow ( true ) ;
			m_ConfirmBtnOk.EnableWindow ( true ) ;
			m_ConfirmBtnCancel.EnableWindow ( true ) ;
		}
		break;
	case 9:
		m_ConfirmBtnOk.MoveWindow ( m_rcBtnCancel, false ) ;
		m_ConfirmBtnSpecial.MoveWindow ( m_rcBtnOk, false ) ;
		m_ConfirmBtnSpecial.EnableWindow ( true ) ;
		m_ConfirmBtnOk.EnableWindow ( true ) ;
		m_ConfirmBtnCancel.EnableWindow ( false ) ;
		break;
	case 10:
		m_ConfirmBtnOk.EnableWindow ( false ) ;
		m_ConfirmBtnCancel.EnableWindow ( false ) ;
		m_ConfirmBtnSpecial.EnableWindow ( false ) ;
		break;
	case 12:
	case 13:
		{
			if ( nMode == 12 )
				m_strBg = "Avo_d2" ;
			else
				m_strBg = "Avo_d1" ;
			m_bData5A8 = 1 ;
			CRect rc ;
			CMyDialog::GetDlgRect ( rc ) ;
			int nWidth = ( nMode == 12 ) ? 220 : 210 ;
			int nHeight = ( nMode == 12 ) ? 300 : 290 ;
			rc.right = rc.left + nWidth ;
			rc.bottom = rc.top + nHeight ;
			int x = CMyBitmap::GetScreenWidth () / 2 - rc.Width () / 2 ;
			if ( nMode == 13 )
				x += 50 ;
			this->MoveWindow ( x, CMyBitmap::GetScreenHeight () / 2 - rc.Height () / 2, rc.Width (), rc.Height (), false ) ;
			CRect rcBtn ;
			::GetWindowRect ( m_ConfirmBtnRegister.m_hWnd, rcBtn ) ;
			if ( nMode == 12 )
				m_ConfirmBtnRegister.MoveWindow ( 85, 260, rcBtn.Width (), rcBtn.Height (), true ) ;
			else
				m_ConfirmBtnRegister.MoveWindow ( 80, 250, rcBtn.Width (), rcBtn.Height (), false ) ;
			m_ConfirmBtnRegister.EnableWindow ( true ) ;
		}
		break;
	case 14:
		{
			m_bData5A8 = 1 ;
			m_ConfirmBtnOk.EnableWindow ( false ) ;
			m_ConfirmBtnCancel.EnableWindow ( false ) ;
			m_ConfirmBtnSpecial.EnableWindow ( false ) ;
			CRect rc ;
			CMyDialog::GetDlgRect ( rc ) ;
			rc.right = rc.left + 320 ;
			rc.bottom = rc.top + 170 ;
			this->MoveWindow ( CMyBitmap::GetScreenWidth () / 2 - rc.Width () / 2, CMyBitmap::GetScreenHeight () / 2 - rc.Height () / 2,
				rc.Width (), rc.Height (), false ) ;
			CRect rcBtn ;
			::GetWindowRect ( m_ConfirmBtnRegister.m_hWnd, rcBtn ) ;
			m_ConfirmBtnRegister.MoveWindow ( 185, 137, rcBtn.Width (), rcBtn.Height (), false ) ;
			m_ConfirmBtnRegister.EnableWindow ( true ) ;
		}
		break;
	case 15:
		m_ConfirmBtnCancel.EnableWindow ( false ) ;
		m_ConfirmBtnSpecial.EnableWindow ( false ) ;
		m_ConfirmBtnOk.EnableWindow ( true ) ;
		m_ConfirmBtnPartner.EnableWindow ( true ) ;
		break;
	case 16:
		{
			m_strBg = "PublicQuitBG" ;
			CRect rc ;
			CMyDialog::GetDlgRect ( rc ) ;
			rc.right = rc.left + 270 ;
			rc.bottom = rc.top + 160 ;
			this->MoveWindow ( ( CMyBitmap::GetScreenWidth () - rc.Width () ) / 2, ( CMyBitmap::GetScreenHeight () - rc.Height () ) / 2,
				rc.Width (), rc.Height (), false ) ;
			int nSpecialWidth = m_rcBtnSpecial.Width () / 3 + m_rcBtnSpecial.Width () ;
			int nOkWidth = m_rcBtnOk.Width () ;
			int nCancelWidth = m_rcBtnCancel.Width () ;
			int nExerciseWidth = m_rcBtnExercise.Width () ;
			int nSpace = ( rc.right - nExerciseWidth - nCancelWidth - nOkWidth - nSpecialWidth - rc.left - 20 ) / 3 ;
			int nSpecialLeft = nSpace + nExerciseWidth + 10 ;
			int nOkLeft = nSpecialLeft + nSpace + nSpecialWidth ;
			int nCancelLeft = nSpace + nOkLeft + nOkWidth ;
			m_ConfirmBtnExercise.MoveWindow ( 10, m_rcBtnExercise.top, nExerciseWidth, m_rcBtnExercise.Height (), false ) ;
			m_ConfirmBtnSpecial.MoveWindow ( nSpecialLeft, m_rcBtnSpecial.top, nSpecialWidth, m_rcBtnSpecial.Height (), false ) ;
			m_ConfirmBtnOk.MoveWindow ( nOkLeft, m_rcBtnOk.top, nOkWidth, m_rcBtnOk.Height (), false ) ;
			m_ConfirmBtnCancel.MoveWindow ( nCancelLeft, m_rcBtnCancel.top, nCancelWidth, m_rcBtnCancel.Height (), false ) ;
			m_ConfirmBtnExercise.EnableWindow ( true ) ;
			m_ConfirmBtnSpecial.EnableWindow ( true ) ;
			m_ConfirmBtnOk.EnableWindow ( true ) ;
			m_ConfirmBtnCancel.EnableWindow ( true ) ;
		}
		break;
	default:
		break;
	}
}

void CDlgConfirm::ShowConfirmTextMLine(int nLineWidth, int nFontSize, int nPosY, int nPosX, DWORD dwColor, bool bText2)
{
	int nDescLine = 0 ;
	int nCharIndex[64] = {0};
	nCharIndex[0] = 0;
	char strText[256] = "" ;

	int nSingle = 0;
	int nLineNum = 0;
	const char* pszText = bText2 ? m_strText2 : m_strText ;
	if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) != 0 )
		sprintf ( strText, "%s%s", "  ", pszText ) ;
	else
		strcpy ( strText, pszText ) ;
	UINT i = 0 ;
	for ( i = 0; i < strlen ( strText ); i++ )
	{
		if ( nDescLine >= 63 )
			break ;
		if ( CMyBitmap::IsDBCSLeadByte( strText, i ) )
		{
			nLineNum += 2;
			i++;
		}
		else
		{
			nSingle++;
			nLineNum++;
		}
		if ( nLineNum >= nLineWidth )
		{
			if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
			{
				for ( int j = i; j > (int)i - nLineWidth; j-- )
				{
					if ( strText[j] == ' ' )
					{
						i = j;
						break;
					}
				}
			}
			int nIndex ;
			if ( nSingle % 2 == 0 )
				nIndex = i + 1;
			else
				nIndex = i - nLineNum + nLineWidth + 2;
			if ( m_bRichText == 1 )
			{
				char c = strText[nIndex - 1] ;
				if ( c == '#' )
				{
					if ( (UINT)( nIndex + 1 ) < strlen ( strText ) &&
						strText[nIndex] >= '0' && strText[nIndex] <= '9' &&
						strText[nIndex + 1] >= '0' && strText[nIndex + 1] <= '9' )
						nIndex-- ;
				}
				else if ( c >= '0' && c <= '9' )
				{
					char c2 = strText[nIndex - 2] ;
					if ( c2 >= '0' && c2 <= '9' && strText[nIndex - 3] == '#' )
						nIndex -= 3 ;
					else if ( (UINT)nIndex < strlen ( strText ) && c2 == '#' &&
						strText[nIndex] >= '0' && strText[nIndex] <= '9' )
						nIndex -= 2 ;
				}
			}
			nSingle = 0;
			nLineNum = 0;
			nDescLine++;
			nCharIndex[nDescLine] = nIndex;
		}
	}
	if ( nLineNum < nLineWidth && nLineNum != 0 )
	{
		nDescLine++ ;
		nCharIndex[nDescLine] = i;
	}

	CMySize psizeFont;
	CMyBitmap::GetFontSize(psizeFont);
	char strTemp[256] = "" ;
	int nOffset = 0;
	int nLineY = ( 90 - nDescLine * nFontSize ) / 2 ;
	int nLineX = 0 ;
	if ( nPosX )
		nLineX = nPosX ;
	if ( nPosY )
		nLineY = nPosY ;
	for (int k = 0; k < nDescLine; k++ )
	{
		int nLen = nCharIndex[k + 1] - nCharIndex[k] ;
		strncpy ( strTemp, strText + nCharIndex[k], nLen );
		strTemp[nLen] = '\0';

		if ( m_bRichText == 1 )
			::ShowEmotionText ( m_Pnt.x + nLineX + 14, m_Pnt.y + nLineY + nOffset + 20, dwColor, strTemp,
				GameDataSetQuery()->QueryInterface ( 0 ), m_nIconWidth, m_nIconHeight, CfmFont(), nFontSize, 1 ) ;
		else
			CMyBitmap::ShowString ( m_Pnt.x + nLineX + 14,
				m_Pnt.y + nLineY + nOffset + 20,
				dwColor,
				strTemp, CfmFont(), nFontSize ) ;
		for ( std::vector<CONFIRM_KEYWORD>::iterator it = m_setKeyword.begin (); it != m_setKeyword.end (); it++ )
		{
			char* pszFind = strstr ( strTemp, it->szText ) ;
			if ( pszFind )
				CMyBitmap::ShowString ( m_Pnt.x + ( pszFind - strTemp ) * ( nFontSize / 2 ) + nLineX + 14,
					m_Pnt.y + nLineY + nOffset + 20,
					it->dwColor,
					it->szText, CfmFont(), nFontSize ) ;
		}
		if ( m_bRichText == 1 )
			nOffset += 20 ;
		else
			nOffset += nFontSize ;
	}
}

void CDlgConfirm::AddKeyword(const char* pszText, DWORD dwColor)
{
	CONFIRM_KEYWORD info ;
	strcpy ( info.szText, pszText ) ;
	info.dwColor = dwColor ;
	m_setKeyword.push_back ( info ) ;
}

int CDlgConfirm::GetTextLeft(const char* pszText, int nFontSize)
{
	if ( pszText == NULL )
		return 0 ;
	int nLen = strlen ( pszText ) ;
	return ( m_nWidth - nLen * nFontSize / 2 ) / 2 ;
}

void CDlgConfirm::OnConfirmBtnSpecial()
{
	switch ( m_uType )
	{
	case BOOTHOPEN_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MSG_F3, 0 ) ;
		break ;
	case EXIT_CONFIRM:
		if ( !g_objHero.GetData11D8 () )
			::PostCmd ( CMD_NORMAL + 214, 4 ) ;
		else
		{
			g_objHero.RequestTable ( 0 ) ;
			g_objHero.m_dwData5280 = m_TargetID ;
		}
		break ;
	case FACTIONADDENEMY_CONFIRM:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x182, 0 ) ;
		break ;
	case CONFIRM_TYPE_75:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MSG_F5, 0 ) ;
		break ;
	case 410:
	case 411:
	case 413:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x16C, m_TargetID ) ;
		break ;
	case 441:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x238, 0 ) ;
		break ;
	case 542:
		CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x2D2, 0 ) ;
		break ;
	case 801:
		if ( g_objHero.GetEmoney () < ( DWORD )NobilityGoldToEmoney ( m_TargetID ) )
			::PostCmd ( 1197, 127915 ) ;
		else
			::PostCmd ( 720, m_TargetID ) ;
		break ;
	default:
		break ;
	}
	m_nLine = 0 ;
	CDlgConfirm::EnableWindow ( false ) ;
}

void CDlgConfirm::OffsetButtons(int x, int y)
{
	CRect rcOk, rcCancel, rcSpecial ;
	::GetWindowRect ( m_ConfirmBtnOk.m_hWnd, rcOk ) ;
	::GetWindowRect ( m_ConfirmBtnCancel.m_hWnd, rcCancel ) ;
	::GetWindowRect ( m_ConfirmBtnSpecial.m_hWnd, rcSpecial ) ;
	rcOk.OffsetRect ( x, y ) ;
	rcCancel.OffsetRect ( x, y ) ;
	rcSpecial.OffsetRect ( x, y ) ;
	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;
	rcOk.OffsetRect ( -rect.left, -rect.top ) ;
	rcCancel.OffsetRect ( -rect.left, -rect.top ) ;
	rcSpecial.OffsetRect ( -rect.left, -rect.top ) ;
	m_ConfirmBtnOk.MoveWindow ( rcOk.left, rcOk.top, rcOk.Width (), rcOk.Height (), false ) ;
	m_ConfirmBtnCancel.MoveWindow ( rcCancel.left, rcCancel.top, rcCancel.Width (), rcCancel.Height (), false ) ;
	m_ConfirmBtnSpecial.MoveWindow ( rcSpecial.left, rcSpecial.top, rcSpecial.Width (), rcSpecial.Height (), false ) ;
}

void CDlgConfirm::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_ConfirmEdtData.SetFont ( g_pGameFont ) ;
		m_ConfirmEdtName.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgConfirm::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_ConfirmEdtData || CWnd::GetFocus () == &m_ConfirmEdtName ) )
		return true ;
	return false ;
}

void CDlgConfirm::SetNameText(const char* pszText)
{
	if ( pszText && m_uType == 518 )
	{
		memset ( m_szText428, 0, sizeof ( m_szText428 ) ) ;
		strcpy ( m_szText428, pszText ) ;
		m_ConfirmEdtName.SetWindowText ( pszText ) ;
	}
}

void CDlgConfirm::OnConfirmBtnRegister()
{
	CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, 0x250, 0 ) ;
	if ( m_uType == 540 )
		EnableWindow ( false ) ;
}

void CDlgConfirm::OnConfirmBtnPartner()
{
	g_objHero.MakeFriend ( m_TargetID, 1 ) ;
	CDlgConfirm::GetParent ()->PostMessage ( WM_MY_MESSAGE, CFM_MSG_23, -1 ) ;
	EnableWindow ( false ) ;
}

void CDlgConfirm::OnConfirmBtnExercise()
{
	if ( m_uType == EXIT_CONFIRM )
	{
		EnableWindow ( false ) ;
		::PostCmd ( 0x5CC, 0 ) ;
	}
}
