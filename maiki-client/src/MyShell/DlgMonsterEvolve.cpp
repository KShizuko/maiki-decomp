#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterEvolve.h"
#include "Gamemsg.h"

#include "Hero.h"
#include "Pet.h"
#include "3dgamemap.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	EVO_ON_ICON_DROP	= 0x13 ;
const int	EVO_DLG_ALL			= 0x3A ;
const int	EVO_MSG_PUT			= 0x113 ;

CDlgMonsterEvolve::CDlgMonsterEvolve(CWnd* pParent )
	: CMyDialog(CDlgMonsterEvolve::IDD, pParent)
{
	m_IdMonster = 0;
	m_nEvoMode  = 0;
	m_bPreview = false;
}


void CDlgMonsterEvolve::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1788, m_StaTitle);
	DDX_Control(pDX, 1787, m_StaMonsterName);
	DDX_Control(pDX, 1789, m_ImgAfterEvolve);
	DDX_Control(pDX, 2063, m_ImgMonster);
	DDX_Control(pDX, 1790, m_BtnEvolve);
	DDX_Control(pDX, 1258, m_BtnCancel);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1791, m_BtnView);
	DDX_Control(pDX, 1862, m_GridStone);
}

BEGIN_MESSAGE_MAP(CDlgMonsterEvolve, CMyDialog)
	ON_BN_CLICKED(1791, OnBtnView)
	ON_BN_CLICKED(2063, OnBtnMonster)
	ON_BN_CLICKED(1790, OnBtnEvolve)
	ON_BN_CLICKED(1258, OnBtnCancel)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_DOUBLECLICKED(2063, OnDoubleclickedImgMonster)
END_MESSAGE_MAP()

LRESULT CDlgMonsterEvolve::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			if (wParam)
			{
				m_IdMonster = 0;
				m_idTypeBefore = 0;
				m_idTypeAfter = 0;
				m_bPreview = false;
				m_3dPetEvoAfter.Reset();
				m_3dPetEvoBefore.Reset();
				m_StaMonsterName.SetWindowText("");
				m_BtnEvolve.EnableWindow(false);
				m_BtnCancel.EnableWindow(false);
			}
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true;
			if( wParam == 2)
			{
				CDlgMonsterEvolve::OnBtnClose();
				return true;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		{
			switch(wParam)
			{
			case WM_RBUTTONDOWN:
				if (m_ImgMonster.GetImageLoadState() && !g_bPickUp && m_IdMonster)
				{
					m_BtnEvolve.EnableWindow(false);
					m_BtnCancel.EnableWindow(false);
					m_StaMonsterName.SetWindowText("");
					m_IdMonster = 0;
				}
				break;
			default:
				break;
			}
		}
	default:
		break;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterEvolve::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterEvolve::GetDlgRect(rect);

	m_StaMonsterName.Init(rect.left,rect.top,3);
	m_StaMonsterName.SetFontType(2);
	m_StaTitle.Init(rect.left,rect.top,3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(50130));

	m_ImgAfterEvolve.Init(rect.left,rect.top,NULL,2);
	m_ImgAfterEvolve.InsertImage("PetVrBg");
	m_ImgMonster.Init(rect.left, rect.top, NULL, 2);
	m_ImgMonster.InsertImage("PetVrBg");

	CRect rcImage;
	m_ImgAfterEvolve.GetWindowRect(rcImage);
	::OffsetRect(rcImage, -rect.left, -rect.top);
	m_AfterPnt.x = rcImage.left;
	m_AfterPnt.y = rcImage.top;
	m_ImgMonster.GetWindowRect(rcImage);
	::OffsetRect(rcImage, -rect.left, -rect.top);
	m_BeforePnt.x = rcImage.left;
	m_BeforePnt.y = rcImage.top;

	m_BtnEvolve.Init(rect.left,rect.top,"PetEvolve");
	m_BtnCancel.Init(rect.left,rect.top,"cancel-1");
	m_BtnClose.Init(rect.left,rect.top,"PublicBtnClose");
	m_BtnHelp.Init(rect.left,rect.top,"PublicBtnHelp");
	m_BtnView.Init(rect.left,rect.top,"PetPreview");
	m_GridStone.Init(rect.left,rect.top,1,2,0x47);
	m_GridStone.SetShowType(1);
	m_strBg = "PublicBG03" ;

	return TRUE;
}

void CDlgMonsterEvolve::InsertMonster(OBJID idMonster)
{
	if (m_idTypeBefore == 0)
	{
		CItem* pMonster = g_objHero.GetItem(idMonster);
		if (pMonster)
			m_IdMonster = idMonster;
	}
}

void CDlgMonsterEvolve::SelectMonster(OBJID idMonster)
{
	if (!m_bCreated)
		return;
	if (m_idTypeBefore != 0)
		return;
	CItem* pPet = g_objHero.GetItem(idMonster);
	if (pPet == NULL)
		return;
	m_IdMonster = idMonster;
	if (!CheckEvoMonster(m_nEvoMode))
	{
		m_IdMonster  = 0;
	}
	else
	{
		m_idTypeBefore = pPet->GetTypeID();
		m_StaMonsterName.SetWindowText(pPet->GetMonsterName());
		m_BtnEvolve.EnableWindow();
		m_BtnCancel.EnableWindow();
	}
	CDlgMonsterEvolve::GetParent ()->PostMessage ( WM_MY_MESSAGE, EVO_ON_ICON_DROP, EVO_DLG_ALL ) ;
	CDlgMonsterEvolve::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
}

void CDlgMonsterEvolve::OnBtnMonster()
{
	if (m_idTypeBefore == 0 && g_bPickUp && m_IdMonster)
	{
		CItem* pPet = g_objHero.GetItem(m_IdMonster);
		if (pPet == NULL)
			return;
		if (!CheckEvoMonster(m_nEvoMode))
		{
			m_IdMonster  = 0;
		}
		else
		{
			m_idTypeBefore = pPet->GetTypeID();
			m_StaMonsterName.SetWindowText(pPet->GetMonsterName());
			m_BtnEvolve.EnableWindow();
			m_BtnCancel.EnableWindow();
		}
		CDlgMonsterEvolve::GetParent ()->PostMessage ( WM_MY_MESSAGE, EVO_ON_ICON_DROP, EVO_DLG_ALL ) ;
		CDlgMonsterEvolve::GetParent ()->PostMessage ( WM_MY_MESSAGE, CMD_FLASHITEM, 0 ) ;
		CDlgMonsterEvolve::GetParent ()->PostMessage ( WM_MY_MESSAGE, EVO_MSG_PUT, pPet->GetID () ) ;
	}
	else if (!m_ImgMonster.GetImageLoadState() && g_bPickUp)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10819));
	}
}

void CDlgMonsterEvolve::OnBtnClose()
{
	CDlgMonsterEvolve::EnableWindow(false);
}

BOOL CDlgMonsterEvolve::CheckEvoMonster(OBJID idMonster)
{
	CItem* pPet = g_objHero.GetItem(m_IdMonster);
	if (pPet == NULL)
		return false;
	if (pPet->GetWarGhostExp() <= 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10803));
		return false;
	}
	if (m_nEvoMode == 1)
	{
		DWORD dwKind = pPet->GetTypeID()%10;
		if (dwKind == 0 && pPet->GetAmountLimit() < 20 )
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10804));
			return false;
		}
		else if (dwKind == 1)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10805));
			return false;
		}
		else if (dwKind == 2 || dwKind == 5 || dwKind == 8)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10807));
			return false;
		}
	}
	else if (m_nEvoMode == 2)
	{
		DWORD dwKind = pPet->GetTypeID()%10;
		if (dwKind == 0)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10809));
			return false;
		}
		else if (dwKind == 2 || dwKind == 5 || dwKind == 8)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10807));
			return false;
		}
		else if (pPet->GetAmountLimit() < 40 )
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10810));
			return false;
		}
	}
	m_idTypeAfter = pPet->GetTypeID() + 1;
	if (m_idTypeAfter == 0)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10821));
		return false;
	}
	return true;
}


void CDlgMonsterEvolve::OnBtnEvolve()
{
	CMyPos posHero ;
	g_objHero.GetPos ( posHero ) ;
	if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) && !g_objHero.GetPetByItemID ( m_IdMonster ) )
	{
		for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
		{
			OBJID idPetItem = g_objHero.GetPetItemID ( i ) ;
			if ( m_IdMonster == idPetItem )
			{
				g_objHero.UnAttachEudemon ( idPetItem ) ;
				break ;
			}
		}
		int nCalled = g_objHero.GetCallPetAmount () ;
		if ( g_objHero.GetPetItemAmount () + nCalled >= (int)g_objHero.m_dwMaxPetCall )
		{
			CPet* pCalled = g_objHero.GetPetByIndex2 ( 0 ) ;
			if ( pCalled )
				g_objHero.KillEudenmon ( pCalled->GetItemID () ) ;
			else
				g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
		}
		g_objHero.CallEudenmon ( m_IdMonster, 0 ) ;
	}
	if (m_idTypeBefore && m_IdMonster && m_idTypeAfter)
	{
		CPet* pPet = g_objHero.GetPetByItem(m_IdMonster);
		if (pPet && !pPet->IsDead())
			g_objHero.EvolveEudemon(m_IdMonster, m_nEvoMode);
	}
}

void CDlgMonsterEvolve::EvolveEudemonOk()
{
	if (m_idTypeBefore && m_IdMonster)
	{
		CItem* pPet = g_objHero.GetItem(m_IdMonster);
		if (pPet)
		{
			m_3dPetEvoBefore.SetFlashEffect();

			char szMsg[256]="";
			sprintf(szMsg,GameDataSetQuery()->GetStr(10820),pPet->GetMonsterName());
			g_objGameMsg.AddMsg(szMsg);

			m_idTypeBefore = pPet->GetTypeID();

			m_BtnEvolve.EnableWindow(false);
			m_BtnCancel.EnableWindow(false);

			m_idTypeAfter = 0;
		}
		else
			m_idTypeAfter = 0;
	}
}

void CDlgMonsterEvolve::OnBtnCancel()
{
	m_BtnEvolve.EnableWindow(false);
	m_BtnCancel.EnableWindow(false);
	m_StaMonsterName.SetWindowText("");
}

BOOL CDlgMonsterEvolve::Show()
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

		m_ImgMonster.Show(m_Pnt.x,m_Pnt.y);
		m_ImgAfterEvolve.Show(m_Pnt.x,m_Pnt.y);
		m_StaMonsterName.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);

		if (m_BtnEvolve.IsWindowEnabled())
			m_BtnEvolve.Show(m_Pnt.x, m_Pnt.y);
		if (m_BtnCancel.IsWindowEnabled())
			m_BtnCancel.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnView.Show(m_Pnt.x, m_Pnt.y);

		if (m_idTypeBefore)
		{
			CMyPos posBefore = {m_BeforePnt.x + m_Pnt.x, m_BeforePnt.y + m_Pnt.y};
			m_3dPetEvoBefore.ShowPet(m_idTypeBefore%10000, posBefore);
		}
		if (m_idTypeAfter && m_bPreview)
		{
			CMyPos posAfter = {m_AfterPnt.x + m_Pnt.x, m_AfterPnt.y + m_Pnt.y};
			m_3dPetEvoAfter.ShowPet(m_idTypeAfter%10000, posAfter);
		}
	}
	return true ;
}

void CDlgMonsterEvolve::SetEvoMode(int nMode)
{
	m_nEvoMode = nMode;
}

void CDlgMonsterEvolve::OnDoubleclickedImgMonster()
{
	return;
}

void CDlgMonsterEvolve::OnBtnView()
{
	m_bPreview = true;
}
