#include "stdafx.h"
#include "myshell.h"
#include "DlgTaskItem.h"

#include "Item.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TKI_TASKSET_OK		= 0x6B ;

CDlgTaskItem::CDlgTaskItem(CWnd* pParent )
	: CMyDialog(CDlgTaskItem::IDD, pParent)
{
	m_bSetOk = false;
	m_nItemAmount = 0;
	m_nItemMark = 0;
	m_nItemSoul = 0;
}


void CDlgTaskItem::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_ITEMSOUL, m_EditItemSoul);
	DDX_Control(pDX, IDC_EDIT_ITEMNAME, m_EditItemName);
	DDX_Control(pDX, IDC_EDIT_ITEMMARK, m_EditItemMark);
	DDX_Control(pDX, IDC_EDIT_ITEMAMOUNT, m_EditItemAmount);
	DDX_Control(pDX, IDC_BTN_SETOK, m_BtnSetOk);
	DDX_Control(pDX, IDC_BTN_SETCANCEL, m_BtnSetCancel);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Text(pDX, IDC_EDIT_ITEMAMOUNT, m_nItemAmount);
	DDX_Text(pDX, IDC_EDIT_ITEMMARK, m_nItemMark);
	DDX_Text(pDX, IDC_EDIT_ITEMSOUL, m_nItemSoul);
}


BEGIN_MESSAGE_MAP(CDlgTaskItem, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_SETOK, OnBtnSetok)
	ON_BN_CLICKED(IDC_BTN_SETCANCEL, OnBtnSetcancel)
END_MESSAGE_MAP()

BOOL CDlgTaskItem::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni != NULL )
		{
			pShowAni->Show(0,m_Pnt.x,m_Pnt.y);
		}
		m_BtnClose.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetOk.Show(m_Pnt.x,m_Pnt.y);
		m_BtnSetCancel.Show(m_Pnt.x,m_Pnt.y);

		m_EditItemAmount.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemName.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemSoul.Show(m_Pnt.x,m_Pnt.y);
		m_EditItemMark.Show(m_Pnt.x,m_Pnt.y);
	}
	return true ;
}

void CDlgTaskItem::OnBtnClose()
{
	CDlgTaskItem::EnableWindow(false);
}

LRESULT CDlgTaskItem::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if (wParam)
		{
			m_EditItemName.SetFocus();
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTaskItem::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgTaskItem::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_BtnClose.Init(rect.left,rect.top,"Button540");
	m_BtnSetOk.Init(rect.left,rect.top,"Button76");
	m_BtnSetCancel.Init(rect.left,rect.top,"Button77");

	m_EditItemAmount.Init(rect.left,rect.top);
	m_EditItemAmount.SetLimitText(4);
	m_EditItemName.Init(rect.left,rect.top);
	m_EditItemName.SetLimitText(_MAX_NAMESIZE);
	m_EditItemMark.Init(rect.left,rect.top);
	m_EditItemMark.SetLimitText(4);
	m_EditItemSoul.Init(rect.left,rect.top);
	m_EditItemSoul.SetLimitText(4);
	m_strBg = "Dialog73" ;
	return TRUE;
}

void CDlgTaskItem::ReSetDlg()
{
	m_EditItemAmount.SetWindowText("");
	m_EditItemName.SetWindowText("");
	m_EditItemMark.SetWindowText("");
	m_EditItemSoul.SetWindowText("");
}

void CDlgTaskItem::OnBtnSetok()
{
	m_bSetOk = true;
	UpdateData(true);
	char strItemName[16]="";
	m_EditItemName.GetWindowText(strItemName,16);
	if(CItem::s_ItemData.CheckItem(strItemName))
		CDlgTaskItem::GetParent()->PostMessage(WM_MY_MESSAGE,TKI_TASKSET_OK,2);
	else
		g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10616));
	CDlgTaskItem::EnableWindow(false);
}

void CDlgTaskItem::OnBtnSetcancel()
{
	m_bSetOk = false;
	CDlgTaskItem::EnableWindow(false);
}

BOOL CDlgTaskItem::IsSetOk()
{
	return m_bSetOk;
}

BOOL CDlgTaskItem::IsCaptureKey()
{
	return m_bShow ;
}
