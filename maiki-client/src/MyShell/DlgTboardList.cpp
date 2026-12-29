#include "stdafx.h"
#include "myshell.h"
#include "DlgTboardList.h"

#include "Hero.h"
#include "ND_Bitmap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TBL_ANNOUNCEINFO_OPEN	= 0x8F ;

CDlgTboardList::CDlgTboardList(CWnd* pParent )
	: CMyDialog(CDlgTboardList::IDD, pParent)
{
}


void CDlgTboardList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_LIST_TBOARD, m_ListTboard);
	DDX_Control(pDX, IDC_BTN_UPPAGE, m_BtnUppage);
	DDX_Control(pDX, IDC_BTN_DOWNPAGE, m_BtnDownPage);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTboardList, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_DOWNPAGE, OnBtnDownpage)
	ON_BN_CLICKED(IDC_BTN_UPPAGE, OnBtnUppage)
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgTboardList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
		{
			m_ListTboard.ResetContent();
			m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61157 ) ) ;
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
			CDlgTboardList::OnBtnClose();
			return true ;
		}
	}
	else if(message == LB_SETSEL)
	{
		if ( wParam == 0 )
		{
			if ( lParam != -1 )
			{
				ST_ANNOUNCE_TITLE* pAnnounce = g_objHero.GetAnnounceByIndex(lParam);
				if (pAnnounce!=NULL)
				{
					g_objHero.QueryTeacherBoardInfo(pAnnounce->idAnnounce);
					CDlgTboardList::GetParent()->PostMessage(WM_MY_MESSAGE,TBL_ANNOUNCEINFO_OPEN);
				}
			}
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTboardList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgTboardList::GetDlgRect(rect);

	m_BtnHelp.Init(rect.left,rect.top,"PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_BtnClose.Init(rect.left,rect.top,"PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_BtnUppage.Init(rect.left,rect.top,"Button161");
	m_BtnDownPage.Init(rect.left,rect.top,"Button162");

	m_ListTboard.Init(rect.left,rect.top,NULL,2);
	m_ListTboard.SetParentCob(this);

	m_StaTitle.Init(rect.left,rect.top,3);
	m_StaTitle.SetFontType(2);
	m_strBg = "PublicBG04" ;
	return TRUE;
}

BOOL CDlgTboardList::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if (pShowAni!=NULL)
		{
			pShowAni->Show(0,m_Pnt.x, m_Pnt.y);
		}

		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		CRect rectList;
		m_ListTboard.GetWindowRect(rectList);
		CPoint pt(rectList.left, rectList.top);
		::ScreenToClient(CDlgTboardList::GetParent()->GetSafeHwnd(), &pt);
		CMyBitmap::ShowRect(pt.x - 5, pt.y - 3, pt.x + 166, pt.y + 230, 0xffc69608);
		m_ListTboard.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}

void CDlgTboardList::OnBtnClose()
{
	CDlgTboardList::EnableWindow(false);
}

void CDlgTboardList::OnBtnDownpage()
{
}

void CDlgTboardList::OnBtnUppage()
{
}

void CDlgTboardList::OnBtnHelp()
{
}

void CDlgTboardList::SetTboardList()
{
	if ( !m_bCreated )
		return ;
	m_ListTboard.ResetContent();

	int nAmount = g_objHero.GetAnnounceAmount();
	for(int i=0;i<nAmount;i++)
	{
		ST_ANNOUNCE_TITLE* pAnnounceTitle = g_objHero.GetAnnounceByIndex(i);
		m_ListTboard.InsertString(i,pAnnounceTitle->szTitle);
		m_ListTboard.SetListRealIndex(i,1);
	}
}
