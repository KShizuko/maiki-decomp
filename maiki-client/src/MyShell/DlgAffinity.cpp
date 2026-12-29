#include "stdafx.h"
#include "MyShell.h"
#include "DlgAffinity.h"

#include "Hero.h"
#include "MsgAction.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const USHORT	ACTION_AFFINITY	= 0x25A2 ;

CDlgAffinity::CDlgAffinity(CWnd* pParent )
	: CMyDialog(CDlgAffinity::IDD, pParent)
{
}


void CDlgAffinity::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1930, m_BtnAffinity4);
	DDX_Control(pDX, 1929, m_BtnAffinity3);
	DDX_Control(pDX, 1928, m_BtnAffinity2);
	DDX_Control(pDX, 1927, m_BtnAffinity1);
	DDX_Control(pDX, 2277, m_StaInfo);
	DDX_Control(pDX, 2276, m_StaTitle);
	DDX_Control(pDX, 1926, m_BtnHelp);
	DDX_Control(pDX, 1221, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgAffinity, CMyDialog)
	ON_BN_CLICKED(1926, OnBtnHelp)
	ON_BN_CLICKED(1221, OnBtnClose)
	ON_BN_CLICKED(1927, OnBtnAffinity1)
	ON_BN_CLICKED(1928, OnBtnAffinity2)
	ON_BN_CLICKED(1929, OnBtnAffinity3)
	ON_BN_CLICKED(1930, OnBtnAffinity4)
END_MESSAGE_MAP()

LRESULT CDlgAffinity::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgAffinity::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_BtnAffinity1.Init(rect.left, rect.top, "Damage01a");
	m_BtnAffinity2.Init(rect.left, rect.top, "Damage02a");
	m_BtnAffinity3.Init(rect.left, rect.top, "Damage03a");
	m_BtnAffinity4.Init(rect.left, rect.top, "Damage04a");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(127028));
	m_StaTitle.SetFontType(2);
	m_StaInfo.Init(rect.left, rect.top, 3);
	m_StaInfo.SetWindowText(GameDataSetQuery()->GetStr(127029));
	m_strBg = "Tinfo" ;
	return TRUE;
}

BOOL CDlgAffinity::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show(0, m_Pnt.x, m_Pnt.y);
		else
			return FALSE;

		m_BtnAffinity4.Show(m_Pnt.x, m_Pnt.y);
		m_BtnAffinity3.Show(m_Pnt.x, m_Pnt.y);
		m_BtnAffinity2.Show(m_Pnt.x, m_Pnt.y);
		m_BtnAffinity1.Show(m_Pnt.x, m_Pnt.y);
		m_StaInfo.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	}
	return TRUE;
}

void CDlgAffinity::SetAffinityItem(OBJID idItem, OBJID idTarget, BYTE btAffinity)
{
	m_btAffinity = btAffinity;
	m_idTarget = idTarget;
	m_idItem = idItem;
}

void CDlgAffinity::ResetBtn()
{
	m_BtnAffinity4.EnableWindow(true);
	m_BtnAffinity4.SetCurFrame(0);
	m_BtnAffinity3.EnableWindow(true);
	m_BtnAffinity3.SetCurFrame(0);
	m_BtnAffinity2.EnableWindow(true);
	m_BtnAffinity2.SetCurFrame(0);
	m_BtnAffinity1.EnableWindow(true);
	m_BtnAffinity1.SetCurFrame(0);
	if (m_btAffinity == 1)
	{
		m_BtnAffinity2.EnableWindow(false);
		m_BtnAffinity2.SetCurFrame(1);
	}
	else if (m_btAffinity == 2)
	{
		m_BtnAffinity4.EnableWindow(false);
		m_BtnAffinity4.SetCurFrame(1);
	}
	else if (m_btAffinity == 3)
	{
		m_BtnAffinity3.EnableWindow(false);
		m_BtnAffinity3.SetCurFrame(1);
	}
	else
	{
		m_BtnAffinity1.EnableWindow(false);
		m_BtnAffinity1.SetCurFrame(1);
	}
}

void CDlgAffinity::OnBtnAffinity1()
{
	CMsgAction msg;
	if (msg.CreateDir(g_objHero.GetID(), m_idTarget, m_idItem, 4, ACTION_AFFINITY))
		msg.Send();
	OnBtnClose();
}

void CDlgAffinity::OnBtnAffinity2()
{
	CMsgAction msg;
	if (msg.CreateDir(g_objHero.GetID(), m_idTarget, m_idItem, 1, ACTION_AFFINITY))
		msg.Send();
	OnBtnClose();
}

void CDlgAffinity::OnBtnAffinity3()
{
	CMsgAction msg;
	if (msg.CreateDir(g_objHero.GetID(), m_idTarget, m_idItem, 3, ACTION_AFFINITY))
		msg.Send();
	OnBtnClose();
}

void CDlgAffinity::OnBtnAffinity4()
{
	CMsgAction msg;
	if (msg.CreateDir(g_objHero.GetID(), m_idTarget, m_idItem, 2, ACTION_AFFINITY))
		msg.Send();
	OnBtnClose();
}

void CDlgAffinity::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgAffinity::OnBtnHelp()
{
}
