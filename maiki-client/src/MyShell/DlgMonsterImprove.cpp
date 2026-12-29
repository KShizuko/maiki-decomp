#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterImprove.h"
#include "Hero.h"
#include "Gamemsg.h"
#include "TaskDialog.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IMP_ON_MSGDLG_GOODS		= 0x0B ;
const int	IMP_ON_MSGDLG_HIDE		= 0x0C ;
const int	IMP_ON_MSGDLG_POINT		= 0x0D ;
const int	IMP_ON_MSGDLG_IMAGE		= 0x0F ;
const int	IMP_DLG_MONSTERIMPROVE	= 0x45 ;
const int	IMP_ON_ICON_DROP		= 0x13 ;
const int	IMP_DLG_ALL				= 0x3A ;

CDlgMonsterImprove::CDlgMonsterImprove(CWnd* pParent )
	: CMyDialog(CDlgMonsterImprove::IDD, pParent)
{
	m_IdMonster = 0;
	m_IdSoulStone = 0;
	m_nIconRealID = 0;
	m_nDlgMode = 0;
}


void CDlgMonsterImprove::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1457, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1181, m_BtnCancel);
	DDX_Control(pDX, 1698, m_StaNpcInfo);
	DDX_Control(pDX, 1611, m_ImgSoulStone);
	DDX_Control(pDX, 1609, m_ImgNpcFace);
	DDX_Control(pDX, 2063, m_ImgMonster);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1613, m_BtnAliveImp);
}

BEGIN_MESSAGE_MAP(CDlgMonsterImprove, CMyDialog)
	ON_BN_CLICKED(1613, OnBtnAliveimp)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(2063, OnImgMonster)
	ON_BN_CLICKED(1611, OnImgSoulstone)
	ON_BN_DOUBLECLICKED(2063, OnDoubleclickedImgMonster)
	ON_BN_DOUBLECLICKED(1611, OnDoubleclickedImgSoulstone)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1181, OnBtnClose)
END_MESSAGE_MAP()

LRESULT CDlgMonsterImprove::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			if(wParam)
			{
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
			{
				m_IdMonster = 0;
				m_IdSoulStone = 0;
				m_nIconRealID = 0;
				m_ImgMonster.RemoveImage();
				m_ImgSoulStone.RemoveImage();
			}
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true ;
			else if ( wParam == 2 )
			{
				CDlgMonsterImprove::OnBtnClose();
				return true ;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		switch(wParam)
		{
		case IMP_ON_MSGDLG_HIDE:
			CDlgMonsterImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_HIDE);
			break;
		case IMP_ON_MSGDLG_POINT:
			CDlgMonsterImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_POINT, lParam ) ;
			break;
		case IMP_ON_MSGDLG_IMAGE:
			CDlgMonsterImprove::GetParent()->PostMessage( WM_MY_MESSAGE, IMP_ON_MSGDLG_GOODS, IMP_DLG_MONSTERIMPROVE ) ;
			break ;
		default:
			break;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterImprove::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterImprove::GetDlgRect(rect);

	m_ImgNpcFace.Init(rect.left, rect.top, NULL, FACE_IMAGE);
	m_StaNpcInfo.Init(rect.left, rect.top, 2);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnAliveImp.Init(rect.left, rect.top,"PetRelife");
	m_BtnCancel.Init(rect.left, rect.top, "PublicCancel");

	m_ImgMonster.Init(rect.left, rect.top, NULL, ITEM_IMAGE, -1, "PublicSash50");

	m_ImgSoulStone.Init(rect.left,rect.top, NULL, ITEM_IMAGE, -1, "PublicSash50");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");
	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgMonsterImprove::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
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
		m_ImgNpcFace.Show(m_Pnt.x, m_Pnt.y);
		IAni* pFace = RoleDataQuery()->GetNpcFaceIcon(m_dwNpcFace, EXIGENCE_IMMEDIATE);
		if (pFace != NULL)
		{
			int nWidth = pFace->GetSize(0).iWidth;
			int nHeight = pFace->GetSize(0).iHeight;
			CRect rcFace(0, 0, nWidth, nHeight);
			pFace->ShowEx(0, m_Pnt.x + 0x17, m_Pnt.y + 0x20, rcFace, 0x5A, 0x5A);
		}
		m_StaNpcInfo.Show(m_Pnt.x, m_Pnt.y);

		m_ImgMonster.Show(m_Pnt.x, m_Pnt.y);
		m_ImgSoulStone.Show(m_Pnt.x, m_Pnt.y);

		m_BtnAliveImp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}

void CDlgMonsterImprove::SetDlgMode(int nMode)
{
	m_nDlgMode = nMode;
	if (m_nDlgMode == 0)
	{
		m_StaNpcInfo.SetWindowText((char*)GameDataSetQuery()->GetStr(10697));
		m_BtnAliveImp.ChangeImage("PetRelife");
		m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61063));
	}
	else if (m_nDlgMode == 1)
	{
		m_StaNpcInfo.SetWindowText((char*)GameDataSetQuery()->GetStr(10696));
		m_BtnAliveImp.ChangeImage("PetIntensify");
		m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61062));
	}
}

void CDlgMonsterImprove::OnBtnAliveimp()
{
	if (m_ImgSoulStone.GetImageLoadState() && m_ImgMonster.GetImageLoadState())
	{
		if (m_nDlgMode == 0)
			g_objHero.ReboneEudemon(m_IdMonster,m_IdSoulStone);
		else
			g_objHero.EnhanceEudemon(m_IdMonster,m_IdSoulStone);
		CDlgMonsterImprove::EnableWindow(false);
	}
	else if (!m_ImgSoulStone.GetImageLoadState())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10622));
	}
	else if (!m_ImgMonster.GetImageLoadState())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10623));
	}
}

void CDlgMonsterImprove::OnBtnClose()
{
	CDlgMonsterImprove::EnableWindow(false);
}

void CDlgMonsterImprove::InsertMonster(OBJID idMonster)
{
	CItem* pMonster = g_objHero.GetItem(idMonster);
	if (pMonster && pMonster->GetPackageType() == PACKAGE_PET && !m_ImgMonster.GetImageLoadState())
	{
		if (m_nDlgMode == 0 && !pMonster->IsMonsterDie())
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10725));
			m_IdMonster = 0;
		}
		else if (m_nDlgMode == 1 && pMonster->IsMonsterDie())
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10726));
			m_IdMonster = 0;
		}
		else
		{
			m_ImgMonster.RemoveImage();
			m_IdMonster = idMonster;
			m_ImgMonster.InsertImage(NULL,idMonster,NULL,true);
		}
		CDlgMonsterImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP,  IMP_DLG_ALL) ;
		CDlgMonsterImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
	}
}

void CDlgMonsterImprove::OnImgMonster()
{
	if (!m_ImgMonster.GetImageLoadState() && g_bPickUp && m_IdMonster)
	{
		CDlgMonsterImprove::InsertMonster(m_IdMonster);
	}
	else if (g_bPickUp && !m_ImgMonster.GetImageLoadState ())
	{
		if (m_nDlgMode == 0 )
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10800));
		else if (m_nDlgMode == 1)
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(10801));
	}
}

void CDlgMonsterImprove::OnImgSoulstone()
{
	if (g_bPickUp && !m_ImgSoulStone.GetImageLoadState() && m_nIconRealID)
	{
		CItem* pItem = g_objHero.GetItem ( m_nIconRealID ) ;
		if (pItem != NULL)
		{
			if ( (pItem->IsAliveSoulStoneClass() && m_nDlgMode == 0)
				|| (pItem->IsImproveSoulStoneClass() && m_nDlgMode == 1))
			{
					m_IdSoulStone = pItem->GetID () ;
					m_ImgSoulStone.InsertImage (NULL , m_IdSoulStone,9,true ) ;
					CDlgMonsterImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMP_ON_ICON_DROP,  IMP_DLG_ALL) ;
					CDlgMonsterImprove::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM ) ;
			}
			else
				m_IdSoulStone = 0;
		}
	}
}

OBJID CDlgMonsterImprove::GetSoulStoneID()
{
	return	m_IdSoulStone;
}

void CDlgMonsterImprove::SetPickUpMonsterId(OBJID idMonster)
{
	m_IdMonster = idMonster;
}

void CDlgMonsterImprove::OnDoubleclickedImgMonster()
{
	if (m_ImgMonster.GetImageLoadState() && m_IdMonster)
	{
		m_IdMonster = 0;
		m_ImgMonster.RemoveImage();
	}
}

void CDlgMonsterImprove::OnDoubleclickedImgSoulstone()
{
	if (m_ImgSoulStone.GetImageLoadState() && m_IdSoulStone)
	{
		m_ImgSoulStone.RemoveImage();
		m_IdSoulStone = 0;
		m_nIconRealID = 0;
	}
}

void CDlgMonsterImprove::OnBtnHelp()
{
	return;
}
