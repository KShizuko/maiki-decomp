#include "stdafx.h"
#include "myshell.h"
#include "DlgXp.h"

#include "Hero.h"
#include "Magic.h"
#include "3DGameMap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyGameDataImp.h"
#include "ImgNumCounter.h"
#include "PkGame.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DXP_DLG_HIDE		= 0x0C ;
const int	DXP_XP_CHOOSE		= 0x4E ;
const __int64 DXP_USERSTATUS_XP2 = 0x0200000000000000i64 ;

static CRoleStatus DlgXpStatusLow ( __int64 i64Low )
{
	CRoleStatus status ;
	status.i64Low = i64Low ;
	return status ;
}

CDlgXp::CDlgXp(CWnd* pParent )
	: CMyDialog(CDlgXp::IDD, pParent)
{
	m_bDie = false ;
	m_bTransform = false ;
	m_bFly = false ;
	m_btBoothType = 0 ;
	m_bMouseMove = false;
	m_bTeamSkill = false ;
	m_bXpSkill = false ;
	m_dwXpTime = 0 ;
	m_btChoose = 0 ;
	m_btScaleTimes = 0 ;
	m_bLeaderFar = false ;
	m_btMode = 0 ;
	m_nReviveMode = 0 ;
}


void CDlgXp::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1199, m_XpImg14);
	DDX_Control(pDX, 1198, m_XpImg13);
	DDX_Control(pDX, 1197, m_XpImg12);
	DDX_Control(pDX, 1196, m_XpImg11);
	DDX_Control(pDX, IDC_XP_IMG10, m_XpImg10);
	DDX_Control(pDX, IDC_XP_IMG9, m_XpImg9);
	DDX_Control(pDX, IDC_XP_IMG8, m_XpImg8);
	DDX_Control(pDX, IDC_XP_IMG7, m_XpImg7);
	DDX_Control(pDX, IDC_XP_IMG6, m_XpImg6);
	DDX_Control(pDX, IDC_XP_IMG5, m_XpImg5);
	DDX_Control(pDX, IDC_XP_IMG4, m_XpImg4);
	DDX_Control(pDX, IDC_XP_IMG3, m_XpImg3);
	DDX_Control(pDX, IDC_XP_IMG2, m_XpImg2);
	DDX_Control(pDX, IDC_XP_IMG1, m_XpImg1);
}


BEGIN_MESSAGE_MAP(CDlgXp, CMyDialog)
	ON_BN_CLICKED(IDC_XP_IMG1, OnXpImg1)
	ON_BN_CLICKED(IDC_XP_IMG2, OnXpImg2)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_XP_IMG3, OnXpImg3)
END_MESSAGE_MAP()

LRESULT CDlgXp::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_SHOWWINDOW )
	{
		m_bShow = wParam ;
		if ( !m_bShow )
		{
			memset ( m_bSkillEnable, 0, sizeof ( m_bSkillEnable ) ) ;
			m_bLeaderFar = false ;
			m_btScaleTimes = 0 ;
			m_dwXpTime = 0 ;
			m_btMode = 1 ;
			m_objEffect.Clear () ;
			this->ClearXpImage () ;
			CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_DLG_HIDE ) ;
			if ( m_btChoose )
			{
				m_btChoose = 0 ;
				CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, 0 ) ;
			}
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
			return true ;
		}

	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgXp::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgXp::GetDlgRect ( rect ) ;

	m_pXpImg[0] = &m_XpImg1 ;
	m_pXpImg[1] = &m_XpImg2 ;
	m_pXpImg[2] = &m_XpImg3 ;
	m_pXpImg[3] = &m_XpImg4 ;
	m_pXpImg[4] = &m_XpImg5 ;
	m_pXpImg[5] = &m_XpImg6 ;
	m_pXpImg[6] = &m_XpImg7 ;
	m_pXpImg[7] = &m_XpImg8 ;
	m_pXpImg[8] = &m_XpImg9 ;
	m_pXpImg[9] = &m_XpImg10 ;
	m_pXpImg[10] = &m_XpImg11 ;
	m_pXpImg[11] = &m_XpImg12 ;
	m_pXpImg[12] = &m_XpImg13 ;
	m_pXpImg[13] = &m_XpImg14 ;

	for ( int i = 0; i < XPDLG_IMAGE_AMOUNT; i++ )
		m_pXpImg[i]->Init ( rect.left, rect.top, NULL, EFFECT_IMAGE, -1, "NULL" ) ;

	return TRUE;
}

BOOL CDlgXp::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		if (m_btBoothType  && m_XpImg1.m_bMouseMove)
		{
			if (m_bInJustNow)
			{
				m_dwInTime = TimeGet();
				m_bInJustNow = false;
			}
			else if (TimeGet() - m_dwInTime >= 500)
			{
				ShowTipText ( GameDataSetQuery()->GetStr ( 10754 ), m_Pnt.x, m_Pnt.y + 50,
					strlen ( GameDataSetQuery()->GetStr ( 10754 ) ) / 2, 0xFFFFFF, 0 ) ;
			}
		}
		else
		{
			m_bInJustNow = true;

			if ( m_bDie )
			{
				if ( ( int )g_objHero.GetData6298 ()->GetData () >= 5 && g_objHero.QueryPkGame ()->IsActive ()
					&& !g_objHero.IsMap2249 () )
				{
					CPoint pt ;
					::GetCursorPos ( &pt ) ;
					CRect rcFirst, rcSecond ;
					::GetWindowRect ( m_pXpImg[0]->m_hWnd, rcFirst ) ;
					::GetWindowRect ( m_pXpImg[1]->m_hWnd, rcSecond ) ;
					int nStrId ;
					if ( !g_objHero.m_ucData6644 && ::PtInRect ( rcFirst, pt ) )
						nStrId = 160706 ;
					else if ( g_objHero.m_ucData6644 && ::PtInRect ( rcFirst, pt ) )
						nStrId = 160707 ;
					else if ( g_objHero.GetData11D8 () && ::PtInRect ( rcSecond, pt ) )
						nStrId = 120136 ;
					else
						nStrId = 0 ;
					if ( nStrId )
					{
						int nLineWidth = strtol ( GameDataSetQuery()->GetStr ( 160770 ), NULL, 10 ) ;
						int nPosX = strtol ( GameDataSetQuery()->GetStr ( 160771 ), NULL, 10 ) ;
						int nPosY = strtol ( GameDataSetQuery()->GetStr ( 160772 ), NULL, 10 ) ;
						ShowTipText ( GameDataSetQuery()->GetStr ( nStrId ), nPosX, nPosY, nLineWidth, 0xFFFFFF, 0 ) ;
					}
				}
				else if ( g_objHero.GetData11D8 () && !( g_objGameMap.GetType () & 0x80 ) )
				{
					CPoint pt ;
					::GetCursorPos ( &pt ) ;
					char szTip[256] = "" ;
					CRect rect ;
					::GetWindowRect ( m_pXpImg[0]->m_hWnd, rect ) ;
					if ( ::PtInRect ( rect, pt ) )
					{
						ShowTipText ( GameDataSetQuery()->GetStr ( 120136 ), m_Pnt.x - strlen ( szTip ) * 14 / 2, m_Pnt.y + 36,
							strlen ( GameDataSetQuery()->GetStr ( 120136 ) ) / 2, 0xFFFFFF, 0 ) ;
					}
				}
			}
			else if(!m_btBoothType)
			{
				CheckXpSkill();

				char szTip[256] = "" ;
				CRect rect ;
				if ( !m_btChoose )
				{
					int nPosX = m_Pnt.x ;
					int nPosY = m_Pnt.y + 22 ;
					if ( m_btMode == 2 )
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 142560 ) ) ;
					else if ( m_btMode == 1 )
					{
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 120000 ) ) ;
						if ( nPosX + strlen ( szTip ) * 14 / 2 > ( UINT )CMyBitmap::GetScreenWidth () )
							nPosX = CMyBitmap::GetScreenWidth () - 50 - strlen ( szTip ) * 14 / 2 ;
						nPosY = m_Pnt.y + 36 ;
						if ( m_bSkillEnable[7] )
							nPosY -= 50 ;
					}
					else if ( m_btMode == 4 )
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 110117 ) ) ;
					if ( szTip[0] )
						ShowTipText ( szTip, nPosX, nPosY, strlen ( szTip ) / 2, 0xFFFFFF, 0 ) ;
				}

				CPoint pt ;
				::GetCursorPos ( &pt ) ;

				if ( m_btChoose )
				{
					sprintf ( szTip, "%d%d", m_XpIdType[0], 0 ) ;
					if ( m_bFly )
						m_pXpImg[1]->AddImageEffect ( szTip, true, true ) ;
					else
						m_pXpImg[0]->AddImageEffect ( szTip, true, true ) ;
					if ( g_objHero.IsFlying () )
					{
						::GetWindowRect ( m_pXpImg[0]->m_hWnd, rect ) ;
						if ( ::PtInRect ( rect, pt ) )
						{
							strcpy ( szTip, GameDataSetQuery()->GetStr ( 120108 ) ) ;
							ShowTipText ( szTip, m_Pnt.x - strlen ( szTip ) * 14 / 4, m_Pnt.y + 36, strlen ( szTip ) / 2, 0xFFFFFF, 0 ) ;
						}
					}
				}
				else
				{
					this->ShowXpState ( pt.x, pt.y ) ;
				}

				if ( g_objHero.GetTeamMemberAmount () && m_btChoose && m_bTeamEffect )
				{
					if ( !m_objEffect.TestEffect ( "interface057" ) && !m_objEffect.TestEffect ( "interface064" )
						&& !m_objEffect.TestEffect ( "interface061" ) )
					{
						m_objEffect.Add ( "interface064" ) ;
						m_objEffect.EverPlay () ;
					}
				}
				if ( m_btScaleTimes > 0 && ::RandGet ( 2 ) == 1 )
				{
					m_btScaleTimes-- ;
					m_objEffect.Scale ( 0.75f, 1.0f, 0.75f, -1 ) ;
				}
				g_objHero.m_objTeam.ShowExp () ;
				this->ShowEffect () ;
			}
			else
				m_dwXpTime = 0 ;
		}
		for ( int i = 0; i < XPDLG_IMAGE_AMOUNT; i++ )
		{
			if ( m_pXpImg[i] )
				m_pXpImg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}

	else
	{
		m_bInJustNow = true;
	}
	return TRUE ;
}

void CDlgXp::ShowXpState(int x, int y)
{
	CPoint pt ( x, y ) ;
	for ( int i = 0; i < XPDLG_IMAGE_AMOUNT; i++ )
	{
		if ( m_bSkillEnable[i] && m_XpIdType[i] )
		{
			CRect rect ;
			::GetWindowRect ( m_pXpImg[i]->m_hWnd, rect ) ;
			int nState ;
			if ( ::PtInRect ( rect, pt ) )
				nState = 1 ;
			else if ( m_dwXpTime + 25000 < ::TimeGet () )
				nState = 3 ;
			else if ( m_dwXpTime + 20000 < ::TimeGet () )
				nState = 2 ;
			else
				nState = 0 ;
			char szTip[512] = "" ;
			sprintf ( szTip, "%d%d", m_XpIdType[i], nState ) ;
			m_pXpImg[i]->AddImageEffect ( szTip, true, true ) ;
			if ( nState == 1 )
				m_pXpImg[i]->GetImageEffect ().Scale ( 1.3f, 1.0f, 1.3f, -1 ) ;
		}
	}
}

void CDlgXp::ShowEffect()
{
	CMyPos posWorld, posBg ;
	if ( m_bFly )
		g_objGameMap.Screen2World ( m_Pnt.x + 50, m_Pnt.y, posWorld.x, posWorld.y ) ;
	else
		g_objGameMap.Screen2World ( m_Pnt.x, m_Pnt.y, posWorld.x, posWorld.y ) ;
	g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
}

void CDlgXp::InitXpDialog(int nType)
{
	if ( g_objHero.GetLev () >= 2 && g_objHero.GetLev () <= 6 )
		::PostCmd ( CMD_NORMAL + 245, 0 ) ;

	m_btMode = 1 ;
	m_btBoothType = 0 ;
	m_nCurBase = 0 ;
	m_bFly = false ;
	m_btXpType = ( BYTE )nType ;
	int nAmount = 0 ;
	switch ( nType )
	{
	case 0:
		nAmount = g_objHero.GetXpSkillAmount () ;
		m_bXpSkill = true ;
		break ;
	case 1:
		nAmount = g_objHero.GetTeamSkillAmount () ;
		m_bTeamSkill = true ;
		break ;
	case 2:
	case 3:
		nAmount = g_objHero.GetTeamSkillAmount () + g_objHero.GetXpSkillAmount () ;
		m_bTeamSkill = true ;
		m_bXpSkill = true ;
		break ;
	}

	for ( int i = 0; i < nAmount; i++ )
	{
		if ( i >= XPDLG_IMAGE_AMOUNT )
			break ;
		CMagic* pXp ;
		if ( nType != 0 )
		{
			if ( i < g_objHero.GetTeamSkillAmount () )
				pXp = g_objHero.GetTeamSkillByIndex ( i ) ;
			else
				pXp = g_objHero.GetXpSkillByIndex ( i - g_objHero.GetTeamSkillAmount () ) ;
		}
		else
			pXp = g_objHero.GetXpSkillByIndex(i) ;
		if ( pXp )
		{
			if ( g_objHero.IsTransform () && pXp->IsTransformMagic () )
				continue ;

			char SkillType[32] ;
			BOOL bDisable = TRUE ;
			if (g_objHero.GetProfession() == 20 && pXp->GetWeaponRequired()!= ID_NONE)
			{
				CItem* pItem = g_objHero.GetEquipment(ITEMPOSITION_WEAPONR);
				if (pItem == NULL)
				{
					pItem = g_objHero.GetEquipment(ITEMPOSITION_WEAPONL);
					if (pItem != NULL)
					{
						if (pXp->GetWeaponRequired() == 400)
						{
							if (pItem->GetTypeID()/1000 != 410 && pItem->GetTypeID()/1000 != 420)
								bDisable = FALSE;
						}
						else if (pItem->GetTypeID()/1000 != pXp->GetWeaponRequired())
								bDisable = FALSE;
					}
					else
						bDisable = FALSE;
				}
				else
				{
					if (pXp->GetWeaponRequired() == 400)
					{
						if (pItem->GetTypeID()/1000 != 410 && pItem->GetTypeID()/1000 != 420)
							bDisable = FALSE;
					}
					else if (pItem->GetTypeID()/1000 != pXp->GetWeaponRequired())
							bDisable = FALSE;
				}
			}
			if ( pXp->m_infoMagicType.dwXp == 3 && g_objHero.GetTeamMemberAmount () == 1 )
				bDisable = FALSE ;
			m_XpIdType[i] = pXp->GetIDType () ;
			sprintf ( SkillType, "%d", m_XpIdType[i] * 10 ) ;
			m_bSkillEnable[i] = bDisable;
			if ( m_pXpImg[i] )
			{
				m_pXpImg[i]->ChangeImageType ( EFFECT_IMAGE ) ;
				m_pXpImg[i]->InsertImage ( SkillType, m_XpIdType[i], bDisable ) ;
			}
		}
	}
	CDlgXp::ShowWindow ( SW_SHOW ) ;
}

void CDlgXp::CheckXpSkill()
{
}

void CDlgXp::SetLeaderFar(bool bFar)
{
	m_bLeaderFar = bFar ;
	if ( bFar )
	{
		if ( !m_objEffect.TestEffect ( "interface061" ) )
		{
			m_btScaleTimes = 4 ;
			m_objEffect.Clear () ;
			m_objEffect.Add ( "interface061" ) ;
			m_objEffect.EverPlay () ;
		}
	}
	else
	{
		if ( !m_objEffect.TestEffect ( "interface064" ) )
		{
			m_btScaleTimes = 0 ;
			m_objEffect.Clear () ;
			m_objEffect.Add ( "interface064" ) ;
			m_objEffect.EverPlay () ;
		}
	}
}

void CDlgXp::OnXpImg1()
{
	if ( m_btMode == 2 )
		return ;
	if ( m_bDie )
	{
		if ( !g_objHero.IsGhostTimeOut () || g_objHero.IsMoving () )
			return ;
		switch ( m_nReviveMode )
		{
		case 1:
		case 2:
			g_objHero.ReBorn ( 2 ) ;
			break ;
		case 3:
			if ( g_objGameMap.GetType () & 0x40000 )
			{
				::PostCmd ( CMD_NORMAL + 197, 141910 ) ;
				return ;
			}
			g_objHero.ReBorn ( 1 ) ;
			break ;
		case 4:
			g_objHero.ReBorn ( 0 ) ;
			break ;
		}
		m_bDie = false ;
		return ;
	}
	else if (m_btBoothType)
	{
		CRect rect ;
		::GetWindowRect ( m_pXpImg[0]->m_hWnd, rect ) ;
		rect.right = rect.left + 30 ;
		rect.bottom = rect.top + 30 ;
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		if ( ::PtInRect ( rect, pt ) )
			g_objHero.m_objBoothManager.SendDestroy () ;
		return;
	}
	else if ( m_bFly && g_objHero.IsFlying () )
	{
		if ( g_objHero.TestStatus ( USERSTATUS_SLOWDOWN2 ) )
			g_objHero.SendAction25A0 () ;
		else
			g_objHero.SendMountAction84 () ;
		return ;
	}
	if ( m_bSkillEnable[0] && !g_objHero.TestStatus ( USERSTATUS_XPFULL ) && !g_objHero.TestStatus ( DXP_USERSTATUS_XP2 ) )
	{
		m_pXpImg[0]->AddImageEffect ( "interface000", false, false ) ;
		CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, m_XpIdType[0] ) ;
	}
}

void CDlgXp::ClearXpImage()
{
	m_bXpSkill = false ;
	m_bTeamSkill = false ;
	for ( int i = 0; i < XPDLG_IMAGE_AMOUNT; i++ )
	{
		if ( m_pXpImg[i] )
		{
			m_pXpImg[i]->RemoveImage();
			m_pXpImg[i]->DelImageEffect ( "" ) ;
		}
	}
}

void CDlgXp::SetBooth(BOOL bOpen)
{
	this->ClearXpImage () ;
	if (bOpen)
	{
		m_btBoothType = true;
		m_btMode = 3 ;
		CRect rect;
		CDlgXp::GetDlgRect(rect);
		CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth ()  - 110,
			CMyBitmap::GetScreenHeight () - 160,
			rect.Width(),
			rect.Height() ) ;
		m_pXpImg[0]->ChangeImageType(NORMAL_IMAGE);
		m_pXpImg[0]->InsertImage("Image141",0,0,true);
		CDlgXp::ShowWindow( SW_SHOW );
		if ( m_btChoose )
		{
			m_btChoose = 0 ;
			CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, 0 ) ;
		}
	}
	else
	{
		m_btBoothType = false;
		m_pXpImg[0]->ChangeImageType(EFFECT_IMAGE);
		CDlgXp::ShowWindow ( SW_HIDE ) ;
	}
}

void CDlgXp::SetReborn(BOOL bDie)
{
	this->ClearXpImage () ;
	if (bDie)
	{
		m_bDie = true ;
		CRect rect ;
		CDlgXp::GetDlgRect ( rect ) ;
		if ( ( int )g_objHero.GetData6298 ()->GetData () >= 5 && g_objHero.QueryPkGame ()->IsActive ()
			&& !g_objHero.IsMap2249 () )
		{
			if ( g_objHero.GetData11D8 () )
			{
				m_nReviveMode = 1 ;
				CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 205, CMyBitmap::GetScreenHeight () - 165, 150, 150 ) ;
				m_pXpImg[0]->ChangeImageType(NORMAL_IMAGE);
				m_pXpImg[0]->InsertImage ( ( char* )( g_objHero.m_ucData6644 ? "viprelive2" : "viprelive1" ), 0, 0, true ) ;
				m_pXpImg[1]->ChangeImageType(NORMAL_IMAGE);
				m_pXpImg[1]->InsertImage ( "relive", 0, 0, true ) ;
				m_pXpImg[2]->ChangeImageType(NORMAL_IMAGE);
				m_pXpImg[2]->InsertImage ( "Image140", 0, 0, true ) ;
			}
			else
			{
				m_nReviveMode = 2 ;
				CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 155, CMyBitmap::GetScreenHeight () - 165, 100, 100 ) ;
				m_pXpImg[0]->ChangeImageType(NORMAL_IMAGE);
				m_pXpImg[0]->InsertImage ( ( char* )( g_objHero.m_ucData6644 ? "viprelive2" : "viprelive1" ), 0, 0, true ) ;
				m_pXpImg[1]->ChangeImageType(NORMAL_IMAGE);
				m_pXpImg[1]->InsertImage ( "Image140", 0, 0, true ) ;
			}
		}
		else if ( g_objHero.GetData11D8 () && !( g_objGameMap.GetType () & 0x80 ) )
		{
			m_nReviveMode = 3 ;
			CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 155, CMyBitmap::GetScreenHeight () - 165, 100, 100 ) ;
			m_pXpImg[0]->ChangeImageType(NORMAL_IMAGE);
			m_pXpImg[0]->InsertImage ( "relive", 0, 0, true ) ;
			m_pXpImg[1]->ChangeImageType(NORMAL_IMAGE);
			m_pXpImg[1]->InsertImage ( "Image140", 0, 0, true ) ;
		}
		else
		{
			CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 105, CMyBitmap::GetScreenHeight () - 165, 50, 100 ) ;
			m_nReviveMode = 4 ;
			m_pXpImg[0]->ChangeImageType(NORMAL_IMAGE);
			m_pXpImg[0]->InsertImage ( "Image140", 0, 0, true ) ;
		}
		CDlgXp::ShowWindow ( SW_SHOW ) ;
		if ( m_btChoose )
		{
			m_btChoose = 0 ;
			CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, 0 ) ;
		}
		m_btMode = 0 ;
	}
	else
	{
		m_bDie = false;
	}
}

void CDlgXp::ShowReliveEgis()
{
	if ( m_dwXpTime > 0 )
	{
		g_objImgNumCounter.End () ;
		return ;
	}
	this->ClearXpImage () ;
	CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 105, CMyBitmap::GetScreenHeight () - 165, 50, 100 ) ;
	m_pXpImg[0]->ChangeImageType ( NORMAL_IMAGE ) ;
	m_pXpImg[0]->InsertImage ( "ReliveEgis", 0, 0, true ) ;
	CDlgXp::ShowWindow ( SW_SHOW ) ;
	m_btMode = 2 ;
}

void CDlgXp::HideReliveEgis()
{
	if ( m_btMode == 2 )
	{
		if ( g_objHero.GetData11D8 () )
			m_pXpImg[1]->ChangeImageType ( EFFECT_IMAGE ) ;
		CDlgXp::ShowWindow ( SW_HIDE ) ;
	}
	if ( g_objHero.TestStatus ( DlgXpStatusLow ( 0x20 ) ) )
		this->SetFlyDescent ( TRUE ) ;
}

void CDlgXp::OnXpImg2()
{
	if ( m_btMode == 2 )
		return ;
	if ( m_bDie )
	{
		if ( !g_objHero.IsGhostTimeOut () || g_objHero.IsMoving () )
			return ;
		if ( m_nReviveMode == 1 )
		{
			if ( g_objGameMap.GetType () & 0x40000 )
			{
				::PostCmd ( CMD_NORMAL + 197, 141910 ) ;
				return ;
			}
			g_objHero.ReBorn ( 1 ) ;
		}
		else if ( m_nReviveMode == 2 || m_nReviveMode == 3 )
			g_objHero.ReBorn ( 0 ) ;
		m_bDie = false ;
		return ;
	}
	if (m_bSkillEnable[1] && !g_objHero.TestStatus ( USERSTATUS_XPFULL ) && !g_objHero.TestStatus ( DXP_USERSTATUS_XP2 ))
	{
		m_pXpImg[1]->AddImageEffect ( "interface000", false, false ) ;
		CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, m_XpIdType[1] ) ;
	}
}

void CDlgXp::OnXpImg3()
{
	if ( m_btMode == 2 || !m_bDie )
		return ;
	if ( !g_objHero.IsGhostTimeOut () || g_objHero.IsMoving () )
		return ;
	if ( m_nReviveMode == 1 )
		g_objHero.ReBorn ( 0 ) ;
	m_bDie = false ;
}

void CDlgXp::ChooseXp(OBJID XpId)
{
	for ( int i = 0; i < XPDLG_IMAGE_AMOUNT; i++ )
	{
		if ( XpId == m_XpIdType[i] )
		{
			m_btChoose = i + 1 ;
			memset ( m_XpIdType, 0, sizeof ( m_XpIdType ) ) ;
			break ;
		}
	}
	this->ClearXpImage () ;

	CMagic* pXp = g_objHero.GetMagic(XpId) ;
	if ( pXp && pXp->GetIDType() == XpId)
	{
		BOOL bDisable = !pXp->IsEnable () ;
		char SkillType[32]="" ;
		m_XpIdType[0] = XpId;

		sprintf ( SkillType, "%d", m_XpIdType[0] ) ;
		if ( pXp->m_infoMagicType.dwFlags & 1 )
		{
			g_objHero.SendAction259F () ;
			m_bFly = true ;
			CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 155, CMyBitmap::GetScreenHeight () - 165, 100, 100 ) ;
			m_pXpImg[0]->ChangeImageType ( BG_IMAGE ) ;
			m_pXpImg[0]->InsertImage ( "flydown", 0, 0, true ) ;
			m_pXpImg[1]->InsertImage ( SkillType, m_XpIdType[0], bDisable ) ;
		}
		else
		{
			CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 105,
				CMyBitmap::GetScreenHeight () - 165,
				50,
				100 ) ;
			m_pXpImg[0]->InsertImage(SkillType, m_XpIdType[0],bDisable);
		}
	}
	if ( g_objHero.GetTeamMemberAmount () )
	{
		m_objEffect.Add ( "interface057" ) ;
		m_bTeamEffect = true ;
	}
	else
		m_bTeamEffect = false ;
}

void CDlgXp::OnMouseMove(UINT nFlags, CPoint point)
{
	CMyDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgXp::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP && m_btMode == 1 )
	{
		CPoint pt ;
		::GetCursorPos ( &pt ) ;
		for ( int i = 2; i < XPDLG_IMAGE_AMOUNT; i++ )
		{
			CRect rect ;
			::GetWindowRect ( m_pXpImg[i]->m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) && m_bSkillEnable[i] )
			{
				m_pXpImg[i]->AddImageEffect ( "interface000", false, false ) ;
				CDlgXp::GetParent ()->PostMessage ( WM_MY_MESSAGE, DXP_XP_CHOOSE, m_XpIdType[i] ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgXp::SetFlyDescent(BOOL bShow)
{
	if ( m_bShow && ( m_btMode == 1 || m_btMode == 3 ) )
		return ;
	if ( !bShow )
	{
		this->ShowWindow ( SW_HIDE ) ;
		return ;
	}
	if ( m_bShow )
		this->ShowWindow ( SW_HIDE ) ;
	m_bFly = true ;
	CDlgXp::MoveWindow ( CMyBitmap::GetScreenWidth () - 105, CMyBitmap::GetScreenHeight () - 165, 50, 100 ) ;
	m_pXpImg[0]->ChangeImageType ( BG_IMAGE ) ;
	m_pXpImg[0]->InsertImage ( "Flydescentskill", 0, 0, true ) ;
	m_btMode = 4 ;
	this->ShowWindow ( SW_SHOW ) ;
}
