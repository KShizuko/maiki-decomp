#include "stdafx.h"
#include "MyShell.h"
#include "DlgDelay.h"
#include "ND_Bitmap.h"

#include "Hero.h"
#include "AutoRun.h"
#include "FeatureHub.h"
#include "SayHello.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DLY_TIMEOUT		= 0x81 ;
const int	DLY_TRAIN_END	= 0x2C3 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

static void DlyPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgDelay::CDlgDelay(CWnd* pParent )
	: CMyDialog(CDlgDelay::IDD, pParent)
{
	m_dwOpenTime = 0 ;
	m_nType = 0 ;
	m_nMode = 0 ;
	CMyDialog::AddTopDlg ( this ) ;
}


void CDlgDelay::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2029, m_BtnContinue);
}

BEGIN_MESSAGE_MAP(CDlgDelay, CMyDialog)
	ON_BN_CLICKED(2029, OnBtnContinue)
END_MESSAGE_MAP()

void CDlgDelay::OnBtnContinue()
{
	if (m_nMode == 0)
	{
		const char* pszIndex = NULL;
		if (m_nType == 0)
			pszIndex = "SoundExitCancel";
		else if (m_nType == 1)
			pszIndex = "SoundReloginCancel";
		if (pszIndex)
		{
			const char* pszSound = g_objFontScale.GetString(this, CDlgDelay::IDD, pszIndex);
			if (pszSound && pszSound[0] != 0)
				RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
		}
		g_objHero.SendAction259E();
	}
	else if (m_nMode == 1)
		CDlgDelay::GetParent()->PostMessage(WM_MY_MESSAGE, DLY_TRAIN_END, -1);
	CDlgDelay::EnableWindow(false);
}

LRESULT CDlgDelay::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
		{
			IRoleData* pRoleData = RoleDataQuery();
			pRoleData->PlaySound(g_objFontScale.GetString(this, CDlgDelay::IDD, "SoundOpen"), 0, 0, 0, 0, 100);
			m_dwOpenTime = ::TimeGet();
			g_objHero.QueryAutoRun()->Interrupt();
			if (!g_objHero.TestStatus(USERSTATUS_CANNOTMOVE))
				g_objHero.SetStatus(USERSTATUS_CANNOTMOVE);
			if (m_nMode == 0)
				g_objHero.SendAction259D();
			else if (m_nMode == 1)
				FeatureHubQuery()->SendNameF6();
		}
		else
		{
			IRoleData* pRoleData = RoleDataQuery();
			pRoleData->PlaySound(g_objFontScale.GetString(this, CDlgDelay::IDD, "SoundClose"), 0, 0, 0, 0, 100);
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgDelay::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnContinue.Init(rect.left, rect.top, "Continue");

	m_strBg = "PublicInfoBG02" ;
	return TRUE;
}

BOOL CDlgDelay::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return FALSE;
		ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
		m_BtnContinue.Show(m_Pnt.x, m_Pnt.y);

		DWORD dwPass = ::TimeGet() - m_dwOpenTime;
		if (dwPass >= 6000)
		{
			if (m_nMode == 0)
			{
				if (m_nType == 0)
					CDlgDelay::GetParent()->PostMessage(WM_MY_MESSAGE, DLY_TIMEOUT, 2);
				if (m_nType == 1)
					CDlgDelay::GetParent()->PostMessage(WM_MY_MESSAGE, DLY_TIMEOUT, 3);
			}
			else if (m_nMode == 1)
				CDlgDelay::GetParent()->PostMessage(WM_MY_MESSAGE, DLY_TRAIN_END, 0);
		}
		if ((DWORD)(m_nSecond * 1000) < dwPass)
		{
			if (gpDlgShell)
				DlyPlaySoundEvent(10002);
			m_nSecond++;
		}
		CDlgDelay::ShowText(m_Pnt.x + 18, m_Pnt.y + 20, dwPass);
	}
	return TRUE;
}

void CDlgDelay::SetType(int nType)
{
	m_nSecond = 0;
	m_nType = nType;
}

void CDlgDelay::SetMode(int nMode)
{
	m_nMode = nMode;
}

void CDlgDelay::ShowText(int nPosX, int nPosY, DWORD dwPass)
{
	char szSecond[64];
	sprintf(szSecond, "%d", 6 - dwPass / 1000);
	CMySize sizeFont;
	CMyBitmap::GetFontSize(sizeFont);
	if (m_nMode == 0)
	{
		if ( strcmp( GameDataSetQuery()->GetVersionInfo(), "English" ) == 0 )
		{
			CMyBitmap::ShowString(nPosX, nPosY, 0xE08000, GameDataSetQuery()->GetStr(130000), GameDataSetQuery()->GetStr(50000), 14);
			CMyBitmap::ShowString(nPosX + 56, nPosY, 0xFF0000, szSecond, GameDataSetQuery()->GetStr(50000), 14);
			nPosY += 24;
			CMyBitmap::ShowString(nPosX, nPosY, 0xFFFFFF00, GameDataSetQuery()->GetStr(130001), GameDataSetQuery()->GetStr(50000), 12);
			nPosY += 18;
			CMyBitmap::ShowString(nPosX, nPosY, 0xFFFFFF00, GameDataSetQuery()->GetStr(130002), GameDataSetQuery()->GetStr(50000), 12);
			CMyBitmap::ShowString(nPosX + 63, nPosY, 0xFF0000, GameDataSetQuery()->GetStr(130003), GameDataSetQuery()->GetStr(50000), 12);
		}
		else
		{
			CMyBitmap::ShowString(nPosX + 24, nPosY, 0xE08000, GameDataSetQuery()->GetStr(130000), GameDataSetQuery()->GetStr(50000), 14);
			CMyBitmap::ShowString(nPosX + 70, nPosY, 0xFF0000, szSecond, GameDataSetQuery()->GetStr(50000), 14);
			nPosY += 24;
			CMyBitmap::ShowString(nPosX + 24, nPosY, 0xFFFFFF00, GameDataSetQuery()->GetStr(130001), GameDataSetQuery()->GetStr(50000), 12);
			nPosY += 18;
			CMyBitmap::ShowString(nPosX, nPosY, 0xFFFFFF00, GameDataSetQuery()->GetStr(130002), GameDataSetQuery()->GetStr(50000), 12);
			CMyBitmap::ShowString(nPosX + 70, nPosY, 0xFF0000, GameDataSetQuery()->GetStr(130003), GameDataSetQuery()->GetStr(50000), 12);
		}
		nPosY += 18;
		CMyBitmap::ShowString(nPosX, nPosY, 0xFFFFFF00, GameDataSetQuery()->GetStr(130004), GameDataSetQuery()->GetStr(50000), 12);
	}
	else if (m_nMode == 1)
	{
		CMyBitmap::ShowString(nPosX + 24, nPosY, 0xE08000, GameDataSetQuery()->GetStr(127711), GameDataSetQuery()->GetStr(10049), 14);
		CMyBitmap::ShowString(nPosX + 70, nPosY, 0xFF0000, szSecond, GameDataSetQuery()->GetStr(10049), 14);
		nPosY += 24;
		std::string str = GameDataSetQuery()->GetStr(127710);
		std::vector<std::string> setLine;
		CutText(str, 13, &setLine);
		int nAmount = setLine.size();
		for (int i = 0; i < nAmount; i++)
		{
			CMyBitmap::ShowString(nPosX, nPosY, 0xFFFFFFFF, setLine[i].c_str(), GameDataSetQuery()->GetStr(10049), 12);
			nPosY += 18;
		}
	}
}
