#include "stdafx.h"
#include "myshell.h"
#include "DlgTaskUpItem.h"

#include "Hero.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TUI_ICON_DROP		= 0x13 ;
const int	TUI_DLG_ALL			= 0x3A ;

static void TuiPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgTaskUpItem::CDlgTaskUpItem(CWnd* pParent )
	: CMyDialog(CDlgTaskUpItem::IDD, pParent)
{
}


void CDlgTaskUpItem::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMG_TASKITEM, m_ImgTaskItem);
	DDX_Control(pDX, IDC_BTN_UPOK, m_BtnUpOk);
	DDX_Control(pDX, IDC_BTN_UPCANCEL, m_BtnUpCancel);
}


BEGIN_MESSAGE_MAP(CDlgTaskUpItem, CMyDialog)
	ON_BN_CLICKED(IDC_IMG_TASKITEM, OnImgTaskitem)
	ON_BN_CLICKED(IDC_BTN_UPCANCEL, OnBtnUpcancel)
	ON_BN_CLICKED(IDC_BTN_UPOK, OnBtnUpok)
	ON_BN_DOUBLECLICKED(IDC_IMG_TASKITEM, OnDoubleclickedImgTaskitem)
END_MESSAGE_MAP()

BOOL CDlgTaskUpItem::Show()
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

		m_ImgTaskItem.Show(m_Pnt.x, m_Pnt.y);
		m_BtnUpOk.Show(m_Pnt.x, m_Pnt.y);
		m_BtnUpCancel.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}



void CDlgTaskUpItem::OnImgTaskitem()
{
	if (g_bPickUp && m_TaskItemId)
	{
		CItem* pItem = g_objHero.GetItem(m_TaskItemId);
		if (pItem)
		{
			m_ImgTaskItem.InsertImage(NULL, pItem->GetID());
			m_TaskItemId = pItem->GetID();
			CDlgTaskUpItem::GetParent ()->PostMessage ( WM_MY_MESSAGE, TUI_ICON_DROP,  TUI_DLG_ALL) ;
			CDlgTaskUpItem::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
		}
	}
}


LRESULT CDlgTaskUpItem::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if (wParam)
		{
			m_TaskItemId = 0;
			m_ImgTaskItem.RemoveImage();
		}
		break ;
	case WM_COMMAND:
		if ( wParam == 1 )
		{
			return true ;
		}
		else if ( wParam == 2 )
		{
			CDlgTaskUpItem::OnBtnUpcancel();
			return true ;
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTaskUpItem::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgTaskUpItem::GetDlgRect(rect);

	m_ImgTaskItem.Init(rect.left, rect.top,NULL,ITEM_IMAGE);

	m_BtnUpOk.Init(rect.left,rect.top,"Button76");
	m_BtnUpCancel.Init(rect.left,rect.top,"Button77");
	m_strBg = "Dialog76" ;

	return TRUE;
}

void CDlgTaskUpItem::SetUptaskId(UCHAR idTask)
{
	m_ucIdTask = idTask;
}

void CDlgTaskUpItem::OnBtnUpcancel()
{
	TuiPlayLayoutSound ( this, CDlgTaskUpItem::IDD, "SoundClose" ) ;
	CDlgTaskUpItem::EnableWindow(false);
}

void CDlgTaskUpItem::OnBtnUpok()
{
	if (m_ucIdTask && m_TaskItemId)
	{
		g_objHero.CompletePlayerTaskForItem(m_ucIdTask,m_TaskItemId);
	}
	else
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10621));
	CDlgTaskUpItem::EnableWindow(false);
}

void CDlgTaskUpItem::SetTaskUpItem(OBJID idTaskItem)
{
	m_TaskItemId = idTaskItem;
}

void CDlgTaskUpItem::OnDoubleclickedImgTaskitem()
{
	if (m_ImgTaskItem.GetImageLoadState())
	{
		m_TaskItemId = 0;
		m_ImgTaskItem.RemoveImage();
		CDlgTaskUpItem::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
	}
}
