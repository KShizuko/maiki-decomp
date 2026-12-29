#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterHatch.h"
#include "Hero.h"
#include "Package.h"
#include "TaskDialog.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	HAT_ON_ICON_DROP	= 0x13 ;
const int	HAT_DLG_ALL			= 0x3A ;
const int	HAT_DLG_MONSTERHATCH	= 0x43 ;
const int	HAT_PACKAGE_TYPE_50	= 0x50 ;

CDlgMonsterHatch::CDlgMonsterHatch(CWnd* pParent )
	: CMyDialog(CDlgMonsterHatch::IDD, pParent)
{
}


void CDlgMonsterHatch::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1611, m_BtnCheckOk);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1698, m_StaNpcInfo);
	DDX_Control(pDX, 1610, m_GridEggs);
	DDX_Control(pDX, 1180, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgMonsterHatch, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1611, OnBtnCheckok)
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(1113, OnBtnHelp)
END_MESSAGE_MAP()

void CDlgMonsterHatch::OnBtnClose()
{
	CDlgMonsterHatch::GetParent()->PostMessage(WM_MY_MESSAGE,HAT_ON_ICON_DROP,HAT_DLG_ALL);
	CDlgMonsterHatch::EnableWindow(false);
}

LRESULT CDlgMonsterHatch::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			CDlgMonsterHatch::ResetAddEggs();
			if (wParam)
			{
				CDlgMonsterHatch::SetVipBack();
				m_StaNpcInfo.SetWindowText((char*)GameDataSetQuery()->GetStr(10695));
				m_dwNpcFace = 0x1E ;
				for ( int i = 0; i < g_objHero.GetTaskDialogLineAmount (); i++ )
				{
					TaskDialogLine* pLine = g_objHero.GetTaskDialogLineByIndex ( i ) ;
					if ( pLine->nType == _TASKDIALOG_PIC )
					{
						m_dwNpcFace = pLine->dwData ;
						break ;
					}
				}
			}
			else
				g_objHero.ResetPackage () ;
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return wParam ;
			else if ( wParam == 2 )
			{
				CDlgMonsterHatch::OnBtnClose();
				return true ;
			}
		}
		break ;
	default:
		break;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterHatch::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterHatch::GetDlgRect(rect);

	m_StaNpcInfo.Init(rect.left, rect.top,2);
	m_StaNpcInfo.SetFontSize(7, 14);

	m_GridEggs.Init(rect.left, rect.top,1,5,HAT_DLG_MONSTERHATCH);
	m_GridEggs.ReSetGridSpace(11,1);
	m_GridEggs.SetShowType(2);
	m_GridEggs.SetShowScale(false);
	m_GridEggs.SetMiniSize(0x32);

	m_BtnCheckOk.Init(rect.left,rect.top,"PublicConfirm");
	m_BtnCancel.Init(rect.left, rect.top,"PublicCancel");

	m_BtnClose.Init(rect.left,rect.top,"PublicBtnClose");
	m_BtnHelp.Init(rect.left,rect.top,"PublicBtnHelp");
	m_StaTitle.Init(rect.left,rect.top,3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61061));
	return TRUE;
}

void CDlgMonsterHatch::SetVipBack()
{
	if ( g_objHero.GetData1C64 () )
	{
		m_strBack = "ItemInfoB1-vip" ;
		m_GridEggs.SetShowType ( 4 ) ;
	}
	else
	{
		m_strBack = "PublicBG03" ;
		m_GridEggs.SetShowType ( 2 ) ;
	}
	m_strBg = ( LPCSTR ) m_strBack ;
}

BOOL CDlgMonsterHatch::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			( LPCSTR ) m_strBack,
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show( 0,
				m_Pnt.x ,
				m_Pnt.y  );
		}
		else
			return false ;
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_StaNpcInfo.Show(m_Pnt.x, m_Pnt.y);
		IAni* pFace = RoleDataQuery()->GetNpcFaceIcon(m_dwNpcFace, EXIGENCE_IMMEDIATE);
		if (pFace != NULL)
		{
			int nWidth = pFace->GetSize(0).iWidth;
			int nHeight = pFace->GetSize(0).iHeight;
			CRect rcFace(0, 0, nWidth, nHeight);
			pFace->ShowEx(0, m_Pnt.x + 0x17, m_Pnt.y + 0x1C, rcFace, 0x5A, 0x5A);
		}
		m_GridEggs.Show(m_Pnt.x, m_Pnt.y);
		if (m_BtnCheckOk.IsWindowEnabled())
			m_BtnCheckOk.Show(m_Pnt.x, m_Pnt.y);
		if (m_BtnCancel.IsWindowEnabled())
			m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}

void CDlgMonsterHatch::OpenHatch(OBJID idNpc, int nType)
{
	if ( nType == PACKAGE_EUDEMON_BROODER )
	{
		m_dwNpcFace = 0x19 ;
		m_StaNpcInfo.SetWindowText((char*)GameDataSetQuery()->GetStr(10695));
	}
	else
	{
		m_dwNpcFace = 0x1E ;
		m_StaNpcInfo.SetWindowText((char*)GameDataSetQuery()->GetStr(129212));
	}
	g_objHero.OpenPackage(idNpc,nType,-1,0);
}

void CDlgMonsterHatch::SetGrid()
{
	if ( !m_bCreated )
		return ;
	m_GridEggs.RemoveIcon(0,0,true);
	if (g_objHero.GetPackageType() != PACKAGE_EUDEMON_BROODER && g_objHero.GetPackageType() != HAT_PACKAGE_TYPE_50)
		return;
	else
	{
		int nAmount = g_objHero.GetPackageItemAmount();
		for(int i=0;i<nAmount;i++)
		{
			CItem* pMonster = g_objHero.GetPackageItemByIndex(i);
			if (pMonster)
			{
				m_GridEggs.InsertIcon ( 1,
					1,
					pMonster->GetTypeID(),
					i,
					ICON_TYPE_DEPOT ) ;
				m_GridEggs.SetIconRealID(i,pMonster->GetID());
			}
		}
	}
}

void CDlgMonsterHatch::AddEgg(OBJID idEgg)
{
	CItem* pItem = g_objHero.GetItem(idEgg) ;
	if ( pItem && pItem->GetID () == idEgg && m_nAddEggs < 5)
	{
		CPoint InsertLandR = m_GridEggs.GetInsertLandR () ;

		m_IdAddEggs[m_nAddEggs++] = pItem->GetID();
		m_GridEggs.InsertIcon ( InsertLandR.y,
			InsertLandR.x,
			pItem->GetTypeID(),
			m_GridEggs.GetGridIndex(InsertLandR),
			ICON_TYPE_ITEM ) ;
		m_GridEggs.SetIconRealID(m_GridEggs.GetGridIndex(InsertLandR)-1,pItem->GetID());

		if (!m_BtnCheckOk.IsWindowEnabled())
			m_BtnCheckOk.EnableWindow();
		if (!m_BtnCancel.IsWindowEnabled())
			m_BtnCancel.EnableWindow();
	}
}

void CDlgMonsterHatch::ResetAddEggs()
{
	m_nAddEggs = 0;
	m_IdAddEggs[0]=0;
	m_IdAddEggs[1]=0;
	m_IdAddEggs[2]=0;
	m_IdAddEggs[3]=0;
	m_IdAddEggs[4]=0;
	m_GridEggs.RemoveIcon(0,0,true);
	m_BtnCheckOk.EnableWindow(false);
	m_BtnCancel.EnableWindow(false);
}

void CDlgMonsterHatch::OnBtnCancel()
{
	CDlgMonsterHatch::ResetAddEggs();
	CDlgMonsterHatch::GetParent()->PostMessage(WM_MY_MESSAGE,HAT_ON_ICON_DROP,HAT_DLG_ALL);
}

void CDlgMonsterHatch::OnBtnCheckok()
{
	if (m_nAddEggs>0 && m_nAddEggs<=5)
	{
		for(int i=0;i<m_nAddEggs;i++)
		{
			CItem* pItem = g_objHero.GetItem(m_IdAddEggs[i]);
			if (pItem)
			{
				g_objHero.CheckInItem(pItem->GetID());
			}
		}
		m_nAddEggs = 0;
		m_IdAddEggs[0]=0;
		m_IdAddEggs[1]=0;
		m_IdAddEggs[2]=0;
		m_IdAddEggs[3]=0;
		m_IdAddEggs[4]=0;
		m_BtnCheckOk.EnableWindow(false);
		m_BtnCancel.EnableWindow(false);
	}
}

void CDlgMonsterHatch::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgMonsterHatch::GetParent()->PostMessage(WM_MY_MESSAGE,HAT_ON_ICON_DROP,HAT_DLG_ALL);

	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgMonsterHatch::OnBtnHelp()
{
}
