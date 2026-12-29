#include "stdafx.h"
#include "MyShell.h"
#include "DlgDecide.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "GamePlayerset.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "GameMsg.h"
#include "TeamSearch.h"
#include "MsgTeam.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DCD_FRIEND_AGREE	= 0x32 ;
const int	DCD_TRADE_AGREE		= 0x20 ;
const int	DCD_TEAM_JOIN		= 0x2D ;
const int	DCD_TEAM_INVITE		= 0x2E ;
const int	DCD_TEACH_0			= 0x94 ;
const int	DCD_TEACH_1			= 0x95 ;
const int	DCD_FAC_JOIN		= 0x40 ;
const int	DCD_FAC_INVITE		= 0x3F ;
const int	DCD_MARRY_AGREE		= 0x64 ;
const int	DCD_OPEN			= 0x17C ;
const int	DCD_FRIEND2_AGREE	= 0x1E2 ;
const int	DCD_FAMILY_JOIN		= 0x115 ;
const int	DCD_FAMILY_INVITE	= 0x116 ;
const int	DCD_FAC_JOIN_REFUSE	= 0x188 ;
const int	DCD_FAC_INVITE_REFUSE = 0x189 ;

const DWORD	DCD_TEXT_COLOR		= 0xFFF1A41C ;
const DWORD	DCD_NAME_COLOR		= 0xFFFF5400 ;

static void DcdPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgDecide::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgDecide::CDlgDecide(CWnd* pParent )
	: CMyDialog(CDlgDecide::IDD, pParent)
{
	m_nType = 0 ;
	m_nFlag = 0 ;
	m_dwEndTime = 0 ;
	m_dwData = 0 ;
	m_bAgreeFocus = false ;
	m_bRefuseFocus = false ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
	memset ( m_szSynName, 0, sizeof ( m_szSynName ) ) ;
	memset ( m_szText, 0, sizeof ( m_szText ) ) ;
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgDecide::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2104, m_ImgFamily4);
	DDX_Control(pDX, 2103, m_ImgFamily3);
	DDX_Control(pDX, 2102, m_ImgFamily2);
	DDX_Control(pDX, 2101, m_ImgFamily1);
	DDX_Control(pDX, 2100, m_ImgCombat4);
	DDX_Control(pDX, 2099, m_ImgCombat3);
	DDX_Control(pDX, 2098, m_ImgCombat2);
	DDX_Control(pDX, 2095, m_ImgCombat1);
	DDX_Control(pDX, 2082, m_StaText);
	DDX_Control(pDX, 2073, m_ImgTradeC);
	DDX_Control(pDX, 2072, m_ImgTradeB);
	DDX_Control(pDX, 2071, m_ImgTradeA);
	DDX_Control(pDX, 2078, m_ImgTeamB2);
	DDX_Control(pDX, 2077, m_ImgTeamB1);
	DDX_Control(pDX, 2076, m_ImgTeamA3);
	DDX_Control(pDX, 2075, m_ImgTeamA2);
	DDX_Control(pDX, 2074, m_ImgTeamA1);
	DDX_Control(pDX, 2094, m_ImgTeacherB2);
	DDX_Control(pDX, 2093, m_ImgTeacherB1);
	DDX_Control(pDX, 2092, m_ImgTeacherA3);
	DDX_Control(pDX, 2091, m_ImgTeacherA2);
	DDX_Control(pDX, 2090, m_ImgTeacherA1);
	DDX_Control(pDX, 2085, m_ImgSynB3);
	DDX_Control(pDX, 2369, m_ImgSynB2);
	DDX_Control(pDX, 2083, m_ImgSynB1);
	DDX_Control(pDX, 2081, m_ImgSynA3);
	DDX_Control(pDX, 2080, m_ImgSynA2);
	DDX_Control(pDX, 2079, m_ImgSynA1);
	DDX_Control(pDX, 2089, m_ImgMarryB2);
	DDX_Control(pDX, 2088, m_ImgMarryB1);
	DDX_Control(pDX, 2087, m_ImgMarryA2);
	DDX_Control(pDX, 2086, m_ImgMarryA1);
	DDX_Control(pDX, 2068, m_ImgFriend);
	DDX_Control(pDX, 2097, m_BtnMarryRefuse);
	DDX_Control(pDX, 2096, m_BtnMarryAgree);
	DDX_Control(pDX, 2070, m_BtnRefuse);
	DDX_Control(pDX, 2069, m_BtnAgree);
}

BEGIN_MESSAGE_MAP(CDlgDecide, CMyDialog)
	ON_BN_CLICKED(2069, OnBtnAgree)
	ON_BN_CLICKED(2096, OnBtnMarryAgree)
	ON_BN_CLICKED(2097, OnBtnMarryRefuse)
	ON_BN_CLICKED(2070, OnBtnRefuse)
END_MESSAGE_MAP()

BOOL CDlgDecide::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

LRESULT CDlgDecide::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (!wParam)
		{
			switch (m_nType)
			{
			case 0:
			case 8:
			case 9:
				DcdPlaySound(this, "SoundDelEnemyClose");
				break;
			case 1:
				DcdPlaySound(this, "SoundTradeClose");
				break;
			case 2:
				if (m_nFlag == 0)
					DcdPlaySound(this, "SoundTeamJoinClose");
				else
					DcdPlaySound(this, "SoundTeamInviteClose");
				break;
			case 3:
				DcdPlaySound(this, "SoundTeachClose");
				break;
			case 4:
				if (m_nFlag == 0)
					DcdPlaySound(this, "SoundFacJoinClose");
				else
					DcdPlaySound(this, "SoundFacInviteClose");
				break;
			}
			this->HideImages();
		}
		else
			CMyDialog::ArrangeTop();
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgDecide::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaText.SetWindowText("");
	m_StaText.Init(rect.left, rect.top);
	m_BtnAgree.Init(rect.left, rect.top, "PublicAgree");
	m_BtnRefuse.Init(rect.left, rect.top, "PublicRefuse");
	m_BtnMarryRefuse.Init(rect.left, rect.top, "ConfirmMarryBtnRefuse1");
	m_BtnMarryAgree.Init(rect.left, rect.top, "ConfirmMarryBtnAgree1");

	m_ImgFriend.Init(rect.left, rect.top, "ConFirmFrdBG", 2);
	m_ImgTradeA.Init(rect.left, rect.top, "ConfirmTradeBGA", 2);
	m_ImgTradeB.Init(rect.left, rect.top, "ConfirmTradeBGB", 2);
	m_ImgTradeC.Init(rect.left, rect.top, "ConfirmTradeBGC", 2);
	m_ImgTeamA1.Init(rect.left, rect.top, "ConfirmTeamBGA1", 2);
	m_ImgTeamA2.Init(rect.left, rect.top, "ConfirmTeamBGA2", 2);
	m_ImgTeamA3.Init(rect.left, rect.top, "ConfirmTeamBGA3", 2);
	m_ImgTeamB1.Init(rect.left, rect.top, "ConfirmTeamBGB1", 2);
	m_ImgTeamB2.Init(rect.left, rect.top, "ConfirmTeamBGB2", 2);
	m_ImgFamily1.Init(rect.left, rect.top, "FamilyBG1", 2);
	m_ImgFamily2.Init(rect.left, rect.top, "FamilyBG2", 2);
	m_ImgFamily3.Init(rect.left, rect.top, "FamilyBG3", 2);
	m_ImgFamily4.Init(rect.left, rect.top, "FamilyBG4", 2);
	m_ImgSynA1.Init(rect.left, rect.top, "ConfirmSynBGA1", 2);
	m_ImgSynA2.Init(rect.left, rect.top, "ConfirmSynBGA2", 2);
	m_ImgSynA3.Init(rect.left, rect.top, "ConfirmSynBGA3", 2);
	m_ImgSynB1.Init(rect.left, rect.top, "ConfirmSynBGB1", 2);
	m_ImgSynB2.Init(rect.left, rect.top, "ConfirmSynBGB2", 2);
	m_ImgSynB3.Init(rect.left, rect.top, "ConfirmSynBGB3", 2);
	m_ImgMarryA1.Init(rect.left, rect.top, "ConfirmMarryBGA1", 2);
	m_ImgMarryA2.Init(rect.left, rect.top, "ConfirmMarryBGA2", 2);
	m_ImgMarryB1.Init(rect.left, rect.top, "ConfirmMarryBGB1", 2);
	m_ImgMarryB2.Init(rect.left, rect.top, "ConfirmMarryBGB2", 2);
	m_ImgTeacherA1.Init(rect.left, rect.top, "ConfirmTeacherBGA1", 2);
	m_ImgTeacherA2.Init(rect.left, rect.top, "ConfirmTeacherBGA2", 2);
	m_ImgTeacherA3.Init(rect.left, rect.top, "ConfirmTeacherBGA3", 2);
	m_ImgTeacherB1.Init(rect.left, rect.top, "ConfirmTeacherBGB1", 2);
	m_ImgTeacherB2.Init(rect.left, rect.top, "ConfirmTeacherBGB2", 2);
	m_ImgCombat1.Init(rect.left, rect.top, "ConfirmCombatBG1", 2);
	m_ImgCombat2.Init(rect.left, rect.top, "ConfirmCombatBG2", 2);
	m_ImgCombat3.Init(rect.left, rect.top, "ConfirmCombatBG3", 2);
	m_ImgCombat4.Init(rect.left, rect.top, "ConfirmCombatBG4", 2);

	return TRUE;
}

BOOL CDlgDecide::Show()
{
	CMyDialog::Show();
	if (m_bShow)
	{
		m_StaText.Show(m_Pnt.x, m_Pnt.y);
		this->ShowType(m_nType);
	}
	return TRUE;
}

void CDlgDecide::ShowType(int nType)
{
	CRect rect;
	m_StaText.GetWindowRect(rect);
	CDlgDecide::ScreenToClient(rect);
	int nPosX = m_Pnt.x + rect.left;
	int nPosY = m_Pnt.y + rect.top;
	int nLineWidth = rect.Width() / 10 / 2 * 2;
	switch (nType)
	{
	case 0:
	case 8:
	case 9:
		if (m_ImgFriend.IsWindowEnabled())
		{
			m_ImgFriend.Show(m_Pnt.x, m_Pnt.y);
			if ((int)((m_dwEndTime - ::TimeGet()) / 1000) <= 1)
				this->OnBtnRefuse();
			this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
		}
		break;
	case 1:
		if (m_ImgTradeA.IsWindowEnabled())
		{
			m_ImgTradeA.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTradeB.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTradeC.Show(m_Pnt.x, m_Pnt.y);
			this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
		}
		break;
	case 2:
		if (m_ImgTeamA1.IsWindowEnabled())
		{
			m_ImgTeamA1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeamA2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeamA3.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeamB1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeamB2.Show(m_Pnt.x, m_Pnt.y);
			if (m_nFlag == 1)
			{
				const char* pszInviter = g_objHero.m_szTeamInviter;
				if (pszInviter)
				{
					sprintf(m_szText, GameDataSetQuery()->GetStr(140201), pszInviter);
					int nLineY = this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR) + 2;
					strcpy(m_szText, GameDataSetQuery()->GetStr(140213));
					nPosX += 14;
					CMyBitmap::ShowString(nPosX, nLineY, DCD_TEXT_COLOR, m_szText, GameDataSetQuery()->GetStr(50000), 14);
					nLineY += 14;
					sprintf(m_szText, GameDataSetQuery()->GetStr(140202), g_objHero.m_szTeamInviter,
						g_objHero.m_dwData17E8, g_objHero.m_szTeamInviterProfession);
					CMyBitmap::ShowString(nPosX, nLineY, DCD_NAME_COLOR, m_szText, GameDataSetQuery()->GetStr(50000), 14);
					if (m_dwData != 0)
					{
						nLineY += 14;
						CMyPos posWorld, posBg ;
						g_objGameMap.Screen2World ( nPosX, nLineY, posWorld.x, posWorld.y ) ;
						g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
						m_objEffect.Process () ;
						m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
					}
				}
			}
			else if (m_nFlag == 0)
				this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
		}
		break;
	case 10:
	case 11:
		m_ImgTeamA1.Show(m_Pnt.x, m_Pnt.y);
		m_ImgTeamA2.Show(m_Pnt.x, m_Pnt.y);
		m_ImgTeamA3.Show(m_Pnt.x, m_Pnt.y);
		m_ImgTeamB1.Show(m_Pnt.x, m_Pnt.y);
		m_ImgTeamB2.Show(m_Pnt.x, m_Pnt.y);
		this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
		break;
	case 7:
		if (m_ImgFamily1.IsWindowEnabled())
		{
			m_ImgFamily4.Show(m_Pnt.x, m_Pnt.y);
			m_ImgFamily3.Show(m_Pnt.x, m_Pnt.y);
			m_ImgFamily2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgFamily1.Show(m_Pnt.x, m_Pnt.y);
			if (m_nFlag == 1)
			{
				sprintf(m_szText, GameDataSetQuery()->GetStr(129036), g_objHero.GetRecord1448()->szName,
					g_objHero.GetRecord1448()->szData10);
				this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			}
			else if (m_nFlag == 0)
			{
				sprintf(m_szText, GameDataSetQuery()->GetStr(129037), g_objHero.GetRecord1474()->szName,
					g_objHero.GetRecord1474()->szData10);
				this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			}
		}
		break;
	case 3:
		if (m_ImgTeacherA1.IsWindowEnabled())
		{
			m_ImgTeacherA1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeacherA2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeacherA3.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeacherB1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgTeacherB2.Show(m_Pnt.x, m_Pnt.y);
			if (m_nFlag == 1)
			{
				sprintf(m_szText, GameDataSetQuery()->GetStr(140209), g_objHero.GetLastStudentApply());
				int nLineY = this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
				sprintf(m_szText, GameDataSetQuery()->GetStr(161212), g_objHero.m_dwData5A44);
				this->ShowTextMLine(nPosX, nLineY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			}
			else if (m_nFlag == 0)
			{
				sprintf(m_szText, GameDataSetQuery()->GetStr(140210), g_objHero.GetLastTeacherApply());
				int nLineY = this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
				strcpy(m_szText, GameDataSetQuery()->GetStr(140211));
				nLineY = this->ShowTextMLine(nPosX, nLineY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
				sprintf(m_szText, GameDataSetQuery()->GetStr(161212), g_objHero.m_dwData5A3C);
				this->ShowTextMLine(nPosX, nLineY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			}
		}
		break;
	case 4:
		if (m_ImgSynA1.IsWindowEnabled())
		{
			m_ImgSynA1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgSynA2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgSynA3.Show(m_Pnt.x, m_Pnt.y);
			m_ImgSynB1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgSynB2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgSynB3.Show(m_Pnt.x, m_Pnt.y);
			int nStr0, nStr1, nStr2;
			if (m_nFlag == 1)
			{
				nStr0 = 140204;
				nStr1 = 140205;
				nStr2 = 140206;
			}
			else if (m_nFlag == 0)
			{
				nStr0 = 160287;
				nStr1 = 140205;
				nStr2 = 160288;
			}
			sprintf(m_szText, GameDataSetQuery()->GetStr(nStr0), m_szName);
			int nLineY = this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			sprintf(m_szText, GameDataSetQuery()->GetStr(nStr1), m_szSynName);
			nLineY = this->ShowTextMLine(nPosX, nLineY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			strcpy(m_szText, GameDataSetQuery()->GetStr(nStr2));
			this->ShowTextMLine(nPosX, nLineY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
		}
		break;
	case 5:
		if (m_ImgMarryA1.IsWindowEnabled())
		{
			m_ImgMarryA1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgMarryA2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgMarryB1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgMarryB2.Show(m_Pnt.x, m_Pnt.y);
			this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, 0xFFFF19DC);
			if (m_BtnMarryRefuse.IsMouseFocus())
			{
				if (m_bRefuseFocus == 0)
				{
					m_bRefuseFocus = 1;
					m_BtnMarryRefuse.ChangeImage("ConfirmMarryBtnRefuse2");
				}
			}
			else if (m_bRefuseFocus == 1)
			{
				m_bRefuseFocus = 0;
				m_BtnMarryRefuse.ChangeImage("ConfirmMarryBtnRefuse1");
			}
			if (m_BtnMarryAgree.IsMouseFocus())
			{
				if (m_bAgreeFocus == 0)
				{
					m_bAgreeFocus = 1;
					m_BtnMarryAgree.ChangeImage("ConfirmMarryBtnAgree2");
				}
			}
			else if (m_bAgreeFocus == 1)
			{
				m_bAgreeFocus = 0;
				m_BtnMarryAgree.ChangeImage("ConfirmMarryBtnAgree1");
			}
		}
		m_BtnMarryRefuse.Show(m_Pnt.x, m_Pnt.y);
		m_BtnMarryAgree.Show(m_Pnt.x, m_Pnt.y);
		return;
	case 6:
		if (m_ImgCombat1.IsWindowEnabled())
		{
			m_ImgCombat1.Show(m_Pnt.x, m_Pnt.y);
			m_ImgCombat2.Show(m_Pnt.x, m_Pnt.y);
			m_ImgCombat3.Show(m_Pnt.x, m_Pnt.y);
			m_ImgCombat4.Show(m_Pnt.x, m_Pnt.y);
			sprintf(m_szText, GameDataSetQuery()->GetStr(142244), g_objHero.m_strData54AC.c_str());
			int nLineY = this->ShowTextMLine(nPosX, nPosY, m_szText, nLineWidth, 14, DCD_TEXT_COLOR);
			const char* pszProfession = g_objHero.m_strData54C4.c_str();
			DWORD dwLevel = g_objHero.m_dwData54C0;
			const char* pszName = g_objHero.m_strData54AC.c_str();
			sprintf(m_szText, GameDataSetQuery()->GetStr(142245), pszName, dwLevel, pszProfession);
			CMyBitmap::ShowString(nPosX, nLineY, DCD_NAME_COLOR, m_szText, GameDataSetQuery()->GetStr(50000), 14);
			strcpy(m_szText, GameDataSetQuery()->GetStr(142246));
			CMyBitmap::ShowString(nPosX + 14, nLineY + 20, 0xFFFFFFFF, m_szText, GameDataSetQuery()->GetStr(50000), 18);
		}
		break;
	}
	m_BtnAgree.Show(m_Pnt.x, m_Pnt.y);
	m_BtnRefuse.Show(m_Pnt.x, m_Pnt.y);
}

void CDlgDecide::EnableImages(int nType, BOOL bEnable)
{
	switch (nType)
	{
	case 0:
	case 8:
	case 9:
		m_ImgFriend.EnableWindow(bEnable);
		break;
	case 1:
		m_ImgTradeA.EnableWindow(bEnable);
		m_ImgTradeB.EnableWindow(bEnable);
		m_ImgTradeC.EnableWindow(bEnable);
		break;
	case 2:
	case 10:
	case 11:
		m_ImgTeamA1.EnableWindow(bEnable);
		m_ImgTeamA2.EnableWindow(bEnable);
		m_ImgTeamA3.EnableWindow(bEnable);
		m_ImgTeamB1.EnableWindow(bEnable);
		m_ImgTeamB2.EnableWindow(bEnable);
		break;
	case 7:
		m_ImgFamily4.EnableWindow(bEnable);
		m_ImgFamily3.EnableWindow(bEnable);
		m_ImgFamily2.EnableWindow(bEnable);
		m_ImgFamily1.EnableWindow(bEnable);
		break;
	case 3:
		m_ImgTeacherA1.EnableWindow(bEnable);
		m_ImgTeacherA2.EnableWindow(bEnable);
		m_ImgTeacherA3.EnableWindow(bEnable);
		m_ImgTeacherB1.EnableWindow(bEnable);
		m_ImgTeacherB2.EnableWindow(bEnable);
		break;
	case 4:
		m_ImgSynA1.EnableWindow(bEnable);
		m_ImgSynA2.EnableWindow(bEnable);
		m_ImgSynA3.EnableWindow(bEnable);
		m_ImgSynB1.EnableWindow(bEnable);
		m_ImgSynB2.EnableWindow(bEnable);
		m_ImgSynB3.EnableWindow(bEnable);
		break;
	case 5:
		m_ImgMarryA1.EnableWindow(bEnable);
		m_ImgMarryA2.EnableWindow(bEnable);
		m_ImgMarryB1.EnableWindow(bEnable);
		m_ImgMarryB2.EnableWindow(bEnable);
	case 6:
		m_ImgCombat1.EnableWindow(bEnable);
		m_ImgCombat2.EnableWindow(bEnable);
		m_ImgCombat3.EnableWindow(bEnable);
		m_ImgCombat4.EnableWindow(bEnable);
		break;
	}
}

void CDlgDecide::HideImages()
{
	for (int i = 0; i < 6; i++)
		this->EnableImages(i, false);
	m_objEffect.Clear();
}

void CDlgDecide::OnBtnAgree()
{
	switch (m_nType)
	{
	case 0:
		DcdPlaySound(this, "SoundAddFriendOK");
		CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FRIEND_AGREE, m_dwData);
		break;
	case 8:
		DcdPlaySound(this, "SoundAddFriendOK");
		CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FRIEND2_AGREE, m_dwData);
		break;
	case 9:
		DcdPlaySound(this, "SoundAddFriendOK");
		g_objHero.AcceptContact(m_dwData);
		break;
	case 1:
		DcdPlaySound(this, "SoundTradeOK");
		CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_TRADE_AGREE, 0);
		break;
	case 2:
		if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundTeamJoinOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_TEAM_JOIN, 0);
		}
		else
		{
			DcdPlaySound(this, "SoundTeamInviteOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_TEAM_INVITE, 0);
		}
		break;
	case 7:
		if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundTeamJoinOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAMILY_JOIN, 1);
		}
		else
		{
			DcdPlaySound(this, "SoundTeamInviteOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAMILY_INVITE, 1);
		}
		break;
	case 3:
		DcdPlaySound(this, "SoundTeachOK");
		if (m_nFlag == 0)
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_TEACH_0, 0);
		else
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_TEACH_1, 0);
		break;
	case 4:
		if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundFacJoinOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAC_JOIN, 0);
		}
		else
		{
			DcdPlaySound(this, "SoundFacInviteOK");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAC_INVITE, 0);
		}
		break;
	case 6:
		g_objHero.SendCombat(g_objHero.m_idData54BC, true);
		break;
	case 10:
		{
			CMsgTeam msg ;
			if ( msg.Create ( m_dwData, 37 ) )
				msg.Send () ;
		}
		break;
	case 11:
		{
			CMsgTeam msg ;
			if ( msg.Create ( m_dwData, 35 ) )
				msg.Send () ;
		}
		break;
	}
	this->EnableWindow(false);
}

void CDlgDecide::OnBtnRefuse()
{
	switch (m_nType)
	{
	case 0:
	case 8:
		DcdPlaySound(this, "SoundAddFriendCancel");
		g_objHero.Reject(m_nType ? REJECT_FRIEND1 : REJECT_FRIEND);
		break;
	case 1:
		DcdPlaySound(this, "SoundTradeCancel");
		g_objHero.Reject(1);
		break;
	case 2:
		if (m_nFlag == 0)
			DcdPlaySound(this, "SoundTeamJoinCancel");
		else
			DcdPlaySound(this, "SoundTeamInviteCancel");
		g_objHero.Reject(2);
		break;
	case 7:
		if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundTeamJoinCancel");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAMILY_JOIN, 0);
		}
		else
		{
			DcdPlaySound(this, "SoundTeamInviteCancel");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAMILY_INVITE, 0);
		}
		break;
	case 3:
		DcdPlaySound(this, "SoundTeachCancel");
		if (m_nFlag == 0)
			g_objHero.Reject(3);
		else
			g_objHero.Reject(4);
		break;
	case 4:
		if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundFacJoinCancel");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAC_JOIN_REFUSE, 0);
		}
		else
		{
			DcdPlaySound(this, "SoundFacInviteCancel");
			CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_FAC_INVITE_REFUSE, 0);
		}
		break;
	case 6:
		g_objHero.SendCombat(g_objHero.m_idData54BC, false);
		break;
	case 9:
		{
			DcdPlaySound(this, "SoundAddFriendCancel");
			if (strlen(g_objHero.GetContactApplyName()) == 0)
				break;
			char szMsg[256] = "";
			sprintf(szMsg, GameDataSetQuery()->GetStr(127343), g_objHero.GetContactApplyName());
			g_objGameMsg.AddMsg(szMsg, 0x7D5, 0xFF0000, 0, false, false);
			g_objHero.RefuseContact(m_dwData);
		}
		break;
	case 10:
		DcdPlaySound(this, "SoundTeamJoinCancel");
		g_objHero.Talk(g_objHero.QueryTeamSearch()->GetApplicantName(), "c", NULL, 0xFFFFFFFF, _TXTATR_REJECT, 0);
		break;
	case 11:
		DcdPlaySound(this, "SoundTeamInviteCancel");
		g_objHero.Talk(g_objHero.QueryTeamSearch()->GetInviterName(), "c", NULL, 0xFFFFFFFF, _TXTATR_REJECT, 0);
		break;
	}
	this->EnableWindow(false);
}

void CDlgDecide::OnBtnMarryAgree()
{
	m_bAgreeFocus = 0;
	m_BtnMarryAgree.ChangeImage("ConfirmMarryBtnAgree1");
	CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_MARRY_AGREE, m_dwData);
	this->EnableWindow(false);
}

void CDlgDecide::OnBtnMarryRefuse()
{
	m_bRefuseFocus = 0;
	m_BtnMarryRefuse.ChangeImage("ConfirmMarryBtnRefuse1");
	this->EnableWindow(false);
}

void CDlgDecide::SetInfo(int nType, const char* pszText, DWORD dwData, int nFlag)
{
	m_nType = nType;
	m_nFlag = nFlag;
	m_dwData = dwData;
	m_setKeyword.clear();
	if (pszText && strlen(pszText) < 256)
		strcpy(m_szText, pszText);
	this->EnableWindow(true);
	m_BtnMarryRefuse.EnableWindow(false);
	m_BtnMarryAgree.EnableWindow(false);
	m_BtnRefuse.EnableWindow(true);
	m_BtnAgree.EnableWindow(true);
	CDlgDecide::GetParent()->PostMessage(WM_MY_MESSAGE, DCD_OPEN, 0);
	switch (m_nType)
	{
	case 0:
	case 8:
	case 9:
		DcdPlaySound(this, "SoundAddFriendOpen");
		m_dwEndTime = ::TimeGet() + 30000;
		this->AddKeyword(g_objHero.GetNameFriendLastApply(0), DCD_NAME_COLOR);
		break;
	case 10:
	case 11:
		DcdPlaySound(this, "SoundAddFriendOpen");
		m_dwEndTime = ::TimeGet() + 30000;
		break;
	case 1:
		DcdPlaySound(this, "SoundTradeOpen");
		sprintf(m_szText, GameDataSetQuery()->GetStr(140200), g_objHero.GetApplyTradeName());
		this->AddKeyword(g_objHero.GetApplyTradeName(), DCD_NAME_COLOR);
		break;
	case 2:
		if (m_nFlag == 1)
		{
			DcdPlaySound(this, "SoundTeamJoinOpen");
			const char* pszInviter = g_objHero.m_szTeamInviter;
			if (pszInviter)
				this->AddKeyword(pszInviter, DCD_NAME_COLOR);
			if (m_dwData == 1)
				m_objEffect.Add("exp2invite", 0, 0, 0, 1);
			else if (m_dwData == 2)
				m_objEffect.Add("exp3invite", 0, 0, 0, 1);
		}
		else if (m_nFlag == 0)
		{
			DcdPlaySound(this, "SoundTeamInviteOpen");
			sprintf(m_szText, GameDataSetQuery()->GetStr(140203), g_objHero.GetTeamApplyerName());
			this->AddKeyword(g_objHero.GetTeamApplyerName(), DCD_NAME_COLOR);
		}
		break;
	case 3:
		DcdPlaySound(this, "SoundTeachOpen");
		if (m_nFlag == 1)
			this->AddKeyword(g_objHero.GetLastStudentApply(), DCD_NAME_COLOR);
		else if (m_nFlag == 0)
			this->AddKeyword(g_objHero.GetLastTeacherApply(), DCD_NAME_COLOR);
		break;
	case 4:
		{
			if (m_nFlag == 0)
				DcdPlaySound(this, "SoundFacJoinOpen");
			else
				DcdPlaySound(this, "SoundFacInviteOpen");
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(g_objHero.m_idLastSyndicateApply, false);
			if (pPlayer)
			{
				strcpy(m_szName, pPlayer->GetName());
				this->AddKeyword(pPlayer->GetName(), DCD_NAME_COLOR);
				CPlayer* pSyn = m_nFlag ? pPlayer : &g_objHero;
				char* pszSyn = pSyn->GetSyndicate();
				strcpy(m_szSynName, pszSyn);
				this->AddKeyword(pszSyn, DCD_NAME_COLOR);
			}
		}
		break;
	case 5:
		m_BtnMarryRefuse.EnableWindow(true);
		m_BtnMarryAgree.EnableWindow(true);
		m_BtnRefuse.EnableWindow(false);
		m_BtnAgree.EnableWindow(false);
		this->AddKeyword(m_szText, DCD_NAME_COLOR);
		sprintf(m_szText, GameDataSetQuery()->GetStr(140212), m_szText);
		break;
	case 6:
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(g_objHero.m_idData54BC, false);
			if (pPlayer)
				this->AddKeyword(pPlayer->GetName(), DCD_NAME_COLOR);
		}
		break;
	}
	this->EnableImages(nType, true);
}

void CDlgDecide::AddKeyword(const char* pszText, DWORD dwColor)
{
	DECIDE_KEYWORD info ;
	strcpy ( info.szText, pszText ) ;
	info.dwColor = dwColor ;
	m_setKeyword.push_back ( info ) ;
}

int CDlgDecide::ShowTextMLine(int nPosX, int nPosY, const char* pszText, int nLineWidth, int nFontSize, DWORD dwColor)
{
	int nDescLine = 0 ;
	int nCharIndex[64] = {0};
	nCharIndex[0] = 0;
	char strText[256] = "" ;

	int nSingle = 0;
	int nLineNum = 0;
	if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) != 0 )
		sprintf ( strText, "%s%s", "  ", pszText ) ;
	else
		strcpy ( strText, pszText ) ;
	UINT i = 0 ;
	for ( i = 0; i < strlen ( strText ) && nDescLine < 63; i++ )
	{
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
			if ( nSingle % 2 == 0 )
			{
				nSingle = 0;
				nLineNum = 0;
				nDescLine++;
				nCharIndex[nDescLine] = i + 1;
			}
			else
			{
				nSingle = 0;
				nDescLine++;
				nCharIndex[nDescLine] = i - nLineNum + nLineWidth + 2;
				nLineNum = 0;
			}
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
	int nLineY = nPosY ;
	for (int k = 0; k < nDescLine; k++ )
	{
		int nLen = nCharIndex[k + 1] - nCharIndex[k] ;
		strncpy ( strTemp, strText + nCharIndex[k], nLen );
		strTemp[nLen] = '\0';

		CMyBitmap::ShowString ( nPosX + 14, nLineY, dwColor, strTemp, GameDataSetQuery()->GetStr(50000), nFontSize ) ;
		for ( std::vector<DECIDE_KEYWORD>::iterator it = m_setKeyword.begin (); it != m_setKeyword.end (); it++ )
		{
			char* pszFind = strstr ( strTemp, it->szText ) ;
			if ( pszFind )
				CMyBitmap::ShowString ( nPosX + 14 + ( pszFind - strTemp ) * ( nFontSize / 2 ), nLineY,
					it->dwColor,
					it->szText, GameDataSetQuery()->GetStr(50000), nFontSize ) ;
		}
		nLineY += nFontSize ;
	}
	return nPosY + nDescLine * nFontSize ;
}
