#include "stdafx.h"
#include "myshell.h"
#include "DlgKnightage.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "MyGameDataImp.h"
#include "3DRoleDataEx.h"
#include "SynTotem.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	KNT_ON_HIDE		= 0xBF ;
const int	KNT_HIDE_ARG	= 0xC4 ;
const int	KNT_ON_SYN_JOIN		= 0x3A ;
const int	KNT_ON_SYN_OUT		= 0x3B ;
const int	KNT_ON_RECRUIT		= 0x39 ;
const int	KNT_ON_FAMILY_JOIN	= 0x117 ;
const int	KNT_ON_FAMILY_ADD	= 0x118 ;
const int	KNT_ON_FAMILY_EXIT	= 0x119 ;
const int	KNT_ON_DISBAND		= 0x11C ;
const int	KNT_ON_BILLBOARD	= 0x11E ;
const int	KNT_ON_RECON		= 0x1D2 ;

CDlgKnightage::CDlgKnightage(CWnd* pParent )
	: CMyDialog(CDlgKnightage::IDD, pParent)
{
	m_iCurDlg = 0;
}


void CDlgKnightage::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2552, m_BtnUpPower);
	DDX_Control(pDX, 1604, m_BtnRecon);
	DDX_Control(pDX, 1116, m_BtnRecruit);
	DDX_Control(pDX, 1628, m_ChkFamily);
	DDX_Control(pDX, 1606, m_BtnDisband);
	DDX_Control(pDX, 1706, m_Sta1706);
	DDX_Control(pDX, 1705, m_Sta1705);
	DDX_Control(pDX, 1704, m_Sta1704);
	DDX_Control(pDX, 1703, m_Sta1703);
	DDX_Control(pDX, 1702, m_Sta1702);
	DDX_Control(pDX, 1701, m_Sta1701);
	DDX_Control(pDX, 1700, m_Sta1700);
	DDX_Control(pDX, 1699, m_Sta1699);
	DDX_Control(pDX, 1698, m_Sta1698);
	DDX_Control(pDX, 1697, m_Sta1697);
	DDX_Control(pDX, 1696, m_Sta1696);
	DDX_Control(pDX, 1695, m_Sta1695);
	DDX_Control(pDX, 1601, m_ImgSynIcon);
	DDX_Control(pDX, 1602, m_ImgFamilyIcon);
	DDX_Control(pDX, 1115, m_BtnQuitFamily);
	DDX_Control(pDX, 1114, m_BtnQuitSyn);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1627, m_ChkMember);
	DDX_Control(pDX, 1605, m_ChkEnemy);
	DDX_Control(pDX, 1603, m_ChkBillBoard);
	DDX_Control(pDX, 1600, m_ChkBase);
	DDX_Control(pDX, 1180, m_CloseBtn);
}


BEGIN_MESSAGE_MAP(CDlgKnightage, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1600, OnChkBase)
	ON_BN_CLICKED(1603, OnChkBillboard)
	ON_BN_CLICKED(1605, OnChkEnemy)
	ON_BN_CLICKED(1627, OnChkMember)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1114, OnBtnQuitSyn)
	ON_BN_CLICKED(1115, OnBtnQuitFamily)
	ON_BN_CLICKED(1606, OnBtnDisband)
	ON_BN_CLICKED(1628, OnChkFamily)
	ON_BN_CLICKED(1116, OnBtnRecruit)
	ON_BN_CLICKED(1604, OnBtnRecon)
	ON_BN_CLICKED(1116, OnBtnRecruit)
	ON_BN_CLICKED(2552, OnBtnUpPower)
END_MESSAGE_MAP()

LRESULT CDlgKnightage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam == false)
		{
			HideCurDlg(false);
			CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_HIDE, KNT_HIDE_ARG);
			m_ImgSynIcon.EnableWindow(false);
			m_ImgFamilyIcon.EnableWindow(false);
			return CMyDialog::WindowProc(message, wParam, lParam);
		}
		const char* pszSound = g_objFontScale.GetString ( this, CDlgKnightage::IDD, "SoundOpen" ) ;
		if ( pszSound && pszSound[0] != 0 )
			RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
		CDlgKnightage::OpenSynPage();
		g_objHero.SetSynListIndex(-1);
		return CMyDialog::WindowProc(message, wParam, lParam);
	}
	if (message == WM_MY_MESSAGE)
		::PostMessage(CDlgKnightage::GetParent()->m_hWnd, message, wParam, lParam);

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgKnightage::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;
	CRect rect;
	CDlgKnightage::GetDlgRect(rect);

	m_ChkBase.Init( rect.left, rect.top, "SynInfo",2);
	m_ChkMember.Init(rect.left, rect.top, "SynWeave", 2);
	m_ChkFamily.Init(rect.left, rect.top, "Fam-Info", 2);
	m_ChkBillBoard.Init(rect.left, rect.top, "SynAD", 2);
	m_ChkEnemy.Init(rect.left, rect.top, "SynForeign", 2);
	m_BtnDisband.Init(rect.left, rect.top, "Fam-Disband", 2);

	m_CloseBtn.Init(rect.left,rect.top,"PublicBtnClose");
	m_CloseBtn.SetEffectType(1);
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);

	m_DlgKnightageBase.Register( 308,this, 2, 0);
	m_DlgKnightageBase.ShowWindow(SW_SHOW);
	m_DlgKnightageBase.EnableWindow(false);

	m_DlgKnightageMemList.Register( 309,this, 2, 0);
	m_DlgKnightageMemList.ShowWindow(SW_SHOW);
	m_DlgKnightageMemList.EnableWindow(false);

	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(63000));

	m_ImgSynIcon.Init(rect.left, rect.top, "SyndicateIcon0", 2, -1, "NULL");
	m_ImgFamilyIcon.Init(rect.left, rect.top, "FamilyIcon0", 2, -1, "NULL");
	m_ImgSynIcon.EnableWindow(false);
	m_ImgFamilyIcon.EnableWindow(false);
	m_BtnQuitFamily.Init(rect.left, rect.top, "");
	m_BtnQuitSyn.Init(rect.left, rect.top, "");
	m_BtnRecruit.Init(rect.left, rect.top, "Fam-Recruit");
	m_BtnRecon.Init(rect.left, rect.top, "SynRecon");
	m_BtnUpPower.Init(rect.left, rect.top, "UpPowerBtn");
	m_Sta1706.Init(rect.left, rect.top);
	m_Sta1706.SetFontType(2);
	m_Sta1705.Init(rect.left, rect.top, 3);
	m_Sta1705.SetFontType(2);
	m_Sta1704.Init(rect.left, rect.top);
	m_Sta1704.SetFontType(2);
	m_Sta1703.Init(rect.left, rect.top, 3);
	m_Sta1703.SetFontType(2);
	m_Sta1702.Init(rect.left, rect.top, 3);
	m_Sta1702.SetFontType(2);
	m_Sta1701.Init(rect.left, rect.top);
	m_Sta1701.SetFontType(2);
	m_Sta1700.Init(rect.left, rect.top, 3);
	m_Sta1700.SetFontType(2);
	m_Sta1697.Init(rect.left, rect.top);
	m_Sta1697.SetFontType(2);
	m_Sta1696.Init(rect.left, rect.top, 3);
	m_Sta1696.SetFontType(2);
	m_Sta1695.Init(rect.left, rect.top, 3);
	m_Sta1695.SetFontType(2);
	m_strBg = "SyndicateBG" ;

	return TRUE;
}

BOOL CDlgKnightage::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;

		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y);
		}
		else
			return FALSE ;
		if (m_ChkBase.IsWindowEnabled())
			m_ChkBase.Show(m_Pnt.x, m_Pnt.y);
		if (m_ChkMember.IsWindowEnabled())
			m_ChkMember.Show(m_Pnt.x, m_Pnt.y);
		if (m_ChkFamily.IsWindowEnabled())
			m_ChkFamily.Show(m_Pnt.x, m_Pnt.y);
		if (m_ChkBillBoard.IsWindowEnabled())
			m_ChkBillBoard.Show(m_Pnt.x, m_Pnt.y);
		if (m_ChkEnemy.IsWindowEnabled())
			m_ChkEnemy.Show(m_Pnt.x, m_Pnt.y);
		if (m_BtnDisband.IsWindowEnabled())
			m_BtnDisband.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_CloseBtn.Show(m_Pnt.x,m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		ShowChildDlg();
	}
	return TRUE ;
}

void CDlgKnightage::OnBtnClose()
{
	const char* pszSound = g_objFontScale.GetString ( this, CDlgKnightage::IDD, "SoundClose" ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
	CDlgKnightage::EnableWindow(false);
}

void CDlgKnightage::ShowChildDlg()
{
	switch(m_iCurDlg)
	{
	case -1:
		CDlgKnightage::ShowSynPage();
		break;
	case 0:
		m_DlgKnightageBase.Show(m_Pnt.x, m_Pnt.y);
		break;
	case 1:
		m_DlgKnightageMemList.Show(m_Pnt.x, m_Pnt.y);
		break;
	default:
		break;
	}
}

void CDlgKnightage::HideCurDlg(BOOL flag)
{
	if (m_nPageMode == 1 && g_objHero.GetSydicateID() == ID_NONE)
	{
		m_iCurDlg = 0;
		m_ChkBase.SetCheckValue(flag);
		m_DlgKnightageBase.EnableWindow(flag);
		m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(63000));
		return;
	}
	if (m_nPageMode == 2 && g_objHero.GetDataDD8()->idLink == 0)
		return;
	switch(m_iCurDlg)
	{
	case -1:
		m_BtnQuitFamily.EnableWindow(flag);
		m_BtnQuitSyn.EnableWindow(flag);
		m_BtnRecon.EnableWindow(flag);
		if (g_objHero.GetSydicateID() != ID_NONE && g_objHero.GetSyndicateRank() <= 200)
			m_BtnUpPower.EnableWindow(flag);
		else
			m_BtnUpPower.EnableWindow(0);
		if (g_objHero.GetSyndicateRank() >= 880)
			m_BtnRecruit.EnableWindow(flag);
		else
			m_BtnRecruit.EnableWindow(0);
		break;
	case 0:
		m_ChkBase.SetCheckValue(flag);
		m_DlgKnightageBase.EnableWindow(flag);
		break;
	case 1:
		m_ChkMember.SetCheckValue(flag);
		m_DlgKnightageMemList.EnableWindow(flag);
		break;
	case 2:
		break;
	case 3:
		m_ChkEnemy.SetCheckValue(flag);
		break;
	default:
		break;
	}
	if (flag)
		CDlgKnightage::FlashKnightage();
}



void CDlgKnightage::OnChkBase()
{
	if (m_iCurDlg == -1)
	{
		g_objHero.SendAction2671();
		FeatureHubQuery ()->QueryBoard ();
		m_nPageMode = 1;
		::PostCmd ( CMD_NORMAL + 834, 0 ) ;
		EnableWindow(false);
		return;
	}
	BOOL bLinked;
	if (m_nPageMode == 1)
	{
		g_objHero.SendAction2671();
		bLinked = g_objHero.GetSydicateID() != ID_NONE;
	}
	else if (m_nPageMode == 2)
		bLinked = g_objHero.GetDataDD8()->idLink != 0;
	else
		goto DisableMarks;
	if (bLinked)
	{
		HideCurDlg(false);
		m_iCurDlg = 0;
		HideCurDlg(true);
	}
	else
		m_ChkBase.SetCheckValue(0);
DisableMarks:
	m_ImgSynIcon.EnableWindow(false);
	m_ImgFamilyIcon.EnableWindow(false);
}

void CDlgKnightage::OnChkBillboard()
{
	if (m_nPageMode == 2)
	{
		m_ChkBillBoard.SetCheckValue(0);
		g_objHero.Send2051Action20();
		BOOL bLeader = FALSE;
		if (g_objHero.GetDataDD8()->usData == 100)
			bLeader = TRUE;
		CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_BILLBOARD, bLeader);
	}
	m_ImgSynIcon.EnableWindow(false);
	m_ImgFamilyIcon.EnableWindow(false);
}

void CDlgKnightage::OnChkEnemy()
{
	if (m_nPageMode == 2)
	{
		if (g_objHero.GetDataDD8()->idLink)
		{
			HideCurDlg(false);
			m_iCurDlg = 3;
			HideCurDlg(true);
		}
		else
			m_ChkEnemy.SetCheckValue(0);
	}
	m_ImgSynIcon.EnableWindow(false);
	m_ImgFamilyIcon.EnableWindow(false);
}


void CDlgKnightage::OnChkMember()
{
	if (m_nPageMode == 2)
	{
		if (g_objHero.GetDataDD8()->idLink)
		{
			HideCurDlg(false);
			m_iCurDlg = 1;
			HideCurDlg(true);
			g_objHero.ClearRecord14AC();
			g_objHero.Send2051Action11();
		}
		else
			m_ChkMember.SetCheckValue(0);
	}
	m_ImgSynIcon.EnableWindow(false);
	m_ImgFamilyIcon.EnableWindow(false);
}

void CDlgKnightage::OnBtnHelp()
{
}


void CDlgKnightage::FlashKnightage()
{
	if (!m_bCreated)
		return;
	BYTE bLinked;
	if (m_nPageMode == 1)
		bLinked = g_objHero.GetSydicateID() != ID_NONE;
	else
		bLinked = g_objHero.GetDataDD8()->idLink != 0;
	m_ChkBase.EnableWindow(bLinked);
	m_ChkMember.EnableWindow(bLinked);
	m_ChkBillBoard.EnableWindow(bLinked);
	m_ChkEnemy.EnableWindow(bLinked);
	if (g_objHero.GetDataDD8()->usData == 100 && m_nPageMode != 1)
		m_BtnDisband.EnableWindow(1);
	else
		m_BtnDisband.EnableWindow(0);
	switch(m_iCurDlg)
	{
	case 0:
		if (m_nPageMode == 1)
		{
			if (g_objHero.GetSydicateID() == ID_NONE)
				m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(63000));
			else
				m_StaTitle.SetWindowText(g_objHero.GetSyndicate());
		}
		else
		{
			m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129039));
			m_DlgKnightageBase.SetKnightBaseData();
		}
		break;
	case 1:
		if (m_nPageMode == 1)
			m_StaTitle.SetWindowText(g_objHero.GetSyndicate());
		else if (g_objHero.GetRecord149C(g_objHero.GetDataDD8()->idLink, 0))
			m_StaTitle.SetWindowText(g_objHero.GetRecord149C(g_objHero.GetDataDD8()->idLink, 0)->szName);
		break;
	case 2:
		if (m_nPageMode == 2)
			m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129040));
		break;
	case 3:
		if (m_nPageMode == 2)
			m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129041));
		break;
	default:
		break;
	}
}

void CDlgKnightage::OnBtnQuitSyn()
{
	if (g_objHero.GetSydicateID() == ID_NONE)
	{
		if (g_objGameMap.GetType() & 0x80)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161289), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0);
			return;
		}
		CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_SYN_JOIN, 0);
		return;
	}
	if (g_objHero.GetSyndicateRank() > 100
		&& g_objHero.GetData2768Sum() < 10)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10851), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0);
		return;
	}
	CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_SYN_OUT, 0);
}

void CDlgKnightage::OnBtnQuitFamily()
{
	if (g_objHero.GetDataDD8()->idLink)
	{
		if (g_objHero.GetDataDD8()->usData == 100)
		{
			int nAmount = g_objHero.GetRecord14ACAmount() - g_objHero.GetRecord14ACAmountByData6(50);
			if (nAmount >= 6)
			{
				g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129208));
				::PostCmd ( CMD_NORMAL + 86, 0 ) ;
				return;
			}
			CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_FAMILY_ADD, 0);
			return;
		}
		CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_FAMILY_EXIT, 0);
		return;
	}
	CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_FAMILY_JOIN, 0);
}

void CDlgKnightage::ShowSynPage()
{
	m_Sta1706.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1705.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1704.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1703.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1702.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1701.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1700.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1697.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1696.Show(m_Pnt.x, m_Pnt.y);
	m_Sta1695.Show(m_Pnt.x, m_Pnt.y);
	m_BtnQuitFamily.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnQuitSyn.IsWindowEnabled())
		m_BtnQuitSyn.Show(m_Pnt.x, m_Pnt.y);
	if (m_ImgFamilyIcon.IsWindowEnabled())
		m_ImgFamilyIcon.Show(m_Pnt.x, m_Pnt.y);
	if (m_ImgSynIcon.IsWindowEnabled())
		m_ImgSynIcon.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnRecruit.IsWindowEnabled())
		m_BtnRecruit.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnRecon.IsWindowEnabled())
		m_BtnRecon.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnUpPower.IsWindowEnabled())
		m_BtnUpPower.Show(m_Pnt.x, m_Pnt.y);
	if (m_BtnUpPower.IsWindowEnabled() && m_BtnUpPower.IsMouseFocus())
	{
		CRect rect;
		::GetWindowRect(m_BtnUpPower.m_hWnd, rect);
		CDlgKnightage::ScreenToClient(rect);
		char szText[256] = "";
		int nPower = RoleDataQueryEx()->GetTotemPower(201);
		int nValue = g_objHero.QuerySynTotem()->GetData94() * nPower / 100;
		sprintf(szText, GameDataSetQuery()->GetStr(160702), g_objHero.GetSynTotemBonus(), nValue);
		::ShowTipText(szText, rect.left + m_Pnt.x, rect.top + m_Pnt.y, 20, 0xFFFFFF, 0);
	}
}

void CDlgKnightage::OpenSynPage()
{
	m_nPageMode = 1;
	m_iCurDlg = -1;
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(129042));
	m_Sta1702.SetWindowText(GameDataSetQuery()->GetStr(129043));
	m_Sta1703.SetWindowText(GameDataSetQuery()->GetStr(129044));
	m_Sta1705.SetWindowText(GameDataSetQuery()->GetStr(129045));
	m_ChkMember.EnableWindow(0);
	m_ChkFamily.EnableWindow(1);
	m_ChkFamily.SetCheckValue(0);
	m_ChkBase.ChangeImage("SynInfo");
	m_ChkMember.SetCheckValue(0);
	m_ChkBase.SetCheckValue(0);
	m_BtnQuitFamily.EnableWindow(1);
	m_BtnQuitFamily.SetCurFrame(0);
	m_BtnQuitSyn.EnableWindow(1);
	m_BtnQuitSyn.SetCurFrame(0);
	m_BtnRecon.EnableWindow(1);
	m_BtnRecon.SetCurFrame(0);
	m_BtnRecruit.EnableWindow(0);
	if (g_objHero.GetSydicateID() != ID_NONE)
		m_ChkBase.EnableWindow(1);
	else
		m_ChkBase.EnableWindow(0);
	if (g_objHero.GetSydicateID() != ID_NONE && g_objHero.GetSyndicateRank() <= 200)
		m_BtnUpPower.EnableWindow(1);
	else
		m_BtnUpPower.EnableWindow(0);
	if (g_objHero.GetDataDD8()->idLink)
		m_ChkFamily.EnableWindow(1);
	else
		m_ChkFamily.EnableWindow(0);
	m_ChkBillBoard.EnableWindow(0);
	m_ChkEnemy.EnableWindow(0);
	m_BtnDisband.EnableWindow(0);
	g_objHero.GetRecord149C(g_objHero.GetDataDD8()->idLink, 0);
	HeroInfo1510* pInfo = g_objHero.GetInfo1510();
	if (g_objHero.GetDataDD8()->idLink && pInfo)
	{
		m_ImgFamilyIcon.EnableWindow(1);
		if (g_objHero.GetDataDD8()->usData == 100)
			m_BtnQuitFamily.ChangeImage("Fam-Recruit");
		else
			m_BtnQuitFamily.ChangeImage("Fam-Exit");
		m_Sta1706.SetWindowText(g_objHero.GetDataDD8Title());
		m_Sta1704.SetWindowText((char*)pInfo->dwData04);
	}
	else
	{
		m_ImgFamilyIcon.EnableWindow(0);
		m_BtnQuitFamily.ChangeImage("SynJoinBtn");
		m_Sta1706.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1704.SetWindowText(GameDataSetQuery()->GetStr(129046));
	}
	m_Sta1695.SetWindowText(GameDataSetQuery()->GetStr(129047));
	m_Sta1700.SetWindowText(GameDataSetQuery()->GetStr(129048));
	m_Sta1696.SetWindowText(GameDataSetQuery()->GetStr(129049));
	if (g_objHero.GetSydicateID() != ID_NONE)
	{
		m_Sta1701.SetWindowText(g_objHero.GetSynRankName());
		m_Sta1697.SetWindowText(g_objHero.GetSyndicate());
		m_ImgSynIcon.EnableWindow(1);
		if (g_objHero.GetSyndicateRank() == 1000)
		{
			m_BtnQuitSyn.EnableWindow(0);
			m_BtnRecruit.EnableWindow(1);
		}
		else
		{
			m_BtnQuitSyn.ChangeImage("SynExitBtn");
			if (g_objHero.GetSyndicateRank() >= 880)
				m_BtnRecruit.EnableWindow(1);
			else
				m_BtnRecruit.EnableWindow(0);
		}
	}
	else
	{
		m_ImgSynIcon.EnableWindow(0);
		m_BtnRecruit.EnableWindow(0);
		m_ImgFamilyIcon.EnableWindow(0);
		m_BtnQuitSyn.ChangeImage("SynJoinBtn");
		m_Sta1701.SetWindowText(GameDataSetQuery()->GetStr(129046));
		m_Sta1697.SetWindowText(GameDataSetQuery()->GetStr(129046));
	}
}

void CDlgKnightage::OnBtnDisband()
{
	if (g_objHero.GetDataDD8()->idLink)
		CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_DISBAND, 1);
}

void CDlgKnightage::OnChkFamily()
{
	if (m_iCurDlg != -1)
		return;
	m_ChkMember.EnableWindow(1);
	m_ChkMember.ChangeImage("SynWeave");
	m_ChkBase.ChangeImage("PetDetail");
	m_ChkMember.SetCheckValue(0);
	m_BtnDisband.EnableWindow(1);
	m_ChkFamily.EnableWindow(0);
	int nCurDlg = m_iCurDlg;
	m_nPageMode = 2;
	if (nCurDlg != 0)
	{
		HideCurDlg(false);
		m_iCurDlg = 0;
		HideCurDlg(true);
		g_objHero.Send2051Action10();
	}
	m_ImgSynIcon.EnableWindow(0);
	m_ImgFamilyIcon.EnableWindow(0);
}

void CDlgKnightage::OnBtnRecruit()
{
	if (g_objGameMap.GetType() & 0x80)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161342), _TXTATR_SYSTEM, 0xFF0000, 0, 0, 0);
		return;
	}
	if (g_objHero.GetSyndicateRank() >= 880)
		CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_RECRUIT, 0);
}

void CDlgKnightage::OnBtnRecon()
{
	CDlgKnightage::GetParent()->PostMessage(WM_MY_MESSAGE, KNT_ON_RECON, 0);
}

void CDlgKnightage::OnBtnUpPower()
{
	::PostCmd ( CMD_NORMAL + 828, 0 ) ;
}
