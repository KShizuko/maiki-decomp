#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonSac.h"

#include "Hero.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const BYTE	ESC_OWNER_EGGS	= 0x3B ;
const BYTE	ESC_OWNER_BROOD	= 0x3E ;
const int	ESC_BROOD_GROWN	= 0x4DE ;
const int	ESC_BATCH_HATCH	= 0x22D ;

CDlgEidolonSac::CDlgEidolonSac(CWnd* pParent )
	: CMyDialog(CDlgEidolonSac::IDD, pParent)
{
	m_nBroodAmount = 0 ;
}


void CDlgEidolonSac::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1426, m_BtnBatchHatch);
	DDX_Control(pDX, 2039, m_StaTitle1);
	DDX_Control(pDX, 1458, m_StaTitle2);
	DDX_Control(pDX, 1533, m_GriEggs);
	DDX_Control(pDX, 1861, m_GriBrood);
}

BEGIN_MESSAGE_MAP(CDlgEidolonSac, CMyDialog)
	ON_BN_CLICKED(1861, OnGriBrood)
	ON_BN_CLICKED(1426, OnBtnBatchHatch)
END_MESSAGE_MAP()

void CDlgEidolonSac::SetLock(BOOL bLock)
{
	if (bLock == 0)
	{
		m_GriEggs.EnableWindow(true);
		m_GriBrood.EnableWindow(true);
		m_BtnBatchHatch.EnableWindow(true);
	}
	else
	{
		m_BtnBatchHatch.EnableWindow(false);
		m_GriEggs.EnableWindow(false);
		m_GriBrood.EnableWindow(false);
	}
}

LRESULT CDlgEidolonSac::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if (message == WM_ENABLE)
	{
		if (wParam)
		{
			g_objHero.ResetPackage2();
			g_objHero.OpenPackage2(g_objHero.GetID(), 0x46);
			this->ResetEggs();
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgEidolonSac::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		CRect rect ;
		::GetWindowRect ( m_StaTitle1.m_hWnd, rect ) ;
		CDlgEidolonSac::ScreenToClient ( rect ) ;
		if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "English" ) == 0 )
			::ShowTextVertical ( rect.left + x + m_Pnt.x, m_Pnt.y + rect.top + y, 0xffffff,
				GameDataSetQuery()->GetStr ( 50120 ), GameDataSetQuery()->GetStr ( 50000 ), 12, -3 ) ;
		else
			CMyBitmap::ShowTString ( rect.left + x + m_Pnt.x, m_Pnt.y + rect.top + y, 0xffffff,
				GameDataSetQuery()->GetStr ( 50120 ), ( char* )GameDataSetQuery()->GetStr ( 50000 ), 18, false ) ;
		::GetWindowRect ( m_StaTitle2.m_hWnd, rect ) ;
		CDlgEidolonSac::ScreenToClient ( rect ) ;
		CMyBitmap::ShowTString ( rect.left + x + m_Pnt.x, m_Pnt.y + rect.top + y, 0xffffff,
			GameDataSetQuery()->GetStr ( 140000 ), ( char* )GameDataSetQuery()->GetStr ( 50000 ), 18, false ) ;
		if (m_GriBrood.IsWindowEnabled())
			m_GriBrood.Show(m_Pnt.x + x, m_Pnt.y + y);
		if (m_GriEggs.IsWindowEnabled())
			m_GriEggs.Show(m_Pnt.x + x, m_Pnt.y + y);
		if ( m_BtnBatchHatch.IsWindowEnabled () )
		{
			m_BtnBatchHatch.Show ( x + m_Pnt.x, m_Pnt.y + y ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			CRect rcBtn ;
			::GetWindowRect ( m_BtnBatchHatch.m_hWnd, rcBtn ) ;
			if ( g_objHero.GetData1428 () )
				m_BtnBatchHatch.SetCurFrame ( ( ::TimeGet () / 200 ) & 1 ) ;
			if ( ::PtInRect ( rcBtn, pt ) )
			{
				CPoint posTip ( rcBtn.left, rcBtn.top ) ;
				::ScreenToClient ( CDlgEidolonSac::GetParent ()->GetParent ()->GetSafeHwnd (), &posTip ) ;
				::ShowTipText ( GameDataSetQuery()->GetStr ( 127240 ), posTip.x, posTip.y, 16, 0xffffff, 0 ) ;
			}
		}
	}
}

BOOL CDlgEidolonSac::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnBatchHatch.Init(rect.left, rect.top, "eud_BatchHatch");
	m_GriEggs.Init(rect.left, rect.top, 2, 3, ESC_OWNER_EGGS);
	m_GriEggs.ReSetGridSpace(2, 2);
	m_GriBrood.Init(rect.left, rect.top, 2, 3, ESC_OWNER_BROOD);
	m_GriBrood.ReSetGridSpace(2, 2);

	m_StaTitle1.Init(rect.left, rect.top, 3);
	m_StaTitle2.Init(rect.left, rect.top, 3);

	if (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0
		|| strcmp(GameDataSetQuery()->GetVersionInfo(), "Japanese") == 0)
	{
		m_StaTitle1.SetFontType(1);
		m_StaTitle2.SetFontType(1);
	}

	return TRUE;
}

void CDlgEidolonSac::OnGriBrood()
{
}

void CDlgEidolonSac::OnBtnBatchHatch()
{
	CDlgEidolonSac::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, ESC_BATCH_HATCH, 0 ) ;
}

void CDlgEidolonSac::ResetBrood()
{
	m_GriBrood.RemoveIcon(0, 0, true);
	if (g_objHero.GetPackage2ItemAmount() == 0)
	{
		m_nBroodAmount = 0;
		return;
	}
	int nAmount = g_objHero.GetPackage2ItemAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = g_objHero.GetPackage2ItemByIndex(i);
		if (pItem)
		{
			m_GriBrood.InsertIcon(1, 1, pItem->GetTypeID(), i, ICON_TYPE_PACKAGE2, true);
			m_GriBrood.SetIconRealID(i, pItem->GetID());
		}
	}
	if (nAmount > m_nBroodAmount)
		CDlgEidolonSac::GetParent()->PostMessage(WM_MY_MESSAGE, ESC_BROOD_GROWN, 0);
	m_nBroodAmount = nAmount;
}

void CDlgEidolonSac::ResetEggs()
{
	m_GriEggs.RemoveIcon(0, 0, true);
	m_GriBrood.SetAble3D(g_objHero.m_dwData4CD4);
	int nAmount = g_objHero.GetItemAmount(PACKAGE_EGG);
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = g_objHero.GetItemByIndex(i, PACKAGE_EGG);
		if (pItem)
		{
			int nIndex = m_GriEggs.InsertIcon(1, 1, i, 0, ICON_TYPE_ITEM, true);
			m_GriEggs.SetIconRealID(nIndex, pItem->GetID());
		}
	}
}
