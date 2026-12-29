#include "stdafx.h"
#include "myshell.h"
#include "DlgNpcEquip.h"

#include "Hero.h"
#include "GameMsg.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	NEQ_RSIDEDLG_OPEN	= 0x8A ;
const int	NEQ_RSIDEDLG_CLOSE	= 0x8B ;
const int	NEQ_MSGDLG_IMAGE	= 0x0F ;
const int	NEQ_MSGDLG_GOODS	= 0x0B ;
const int	NEQ_DLG_NPCEQUIP	= 0x2E ;
const int	NEQ_PET_QUERY		= 0x51 ;

const int	NEQ_ITEMPOSITION_12	= 12 ;

static void NeqPlaySound ( CWnd* pWnd, const char* pszIndex )
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, IDD_DIALOG_NPCEQUIP, pszIndex ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgNpcEquip::CDlgNpcEquip(CWnd* pParent )
	: CMyDialog(CDlgNpcEquip::IDD, pParent)
{
	m_nMouseMovePosition = 0 ;
	m_idDummyTemplate = 0 ;
	m_strNobleTip = "" ;
	m_btTurn = 0 ;
	m_nRotate = 0 ;
}


void CDlgNpcEquip::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3029, m_BtnAddContact);
	DDX_Control(pDX, 2155, m_BtnPowerAna);
	DDX_Control(pDX, 1028, m_StaSharePotency);
	DDX_Control(pDX, 1114, m_BtnGodBless);
	DDX_Control(pDX, 1026, m_StaFactionTitle);
	DDX_Control(pDX, 1027, m_StaPotency);
	DDX_Control(pDX, 1025, m_StaFaction);
	DDX_Control(pDX, 1463, m_BtnLeft);
	DDX_Control(pDX, 1115, m_BtnRight);
	DDX_Control(pDX, 1980, m_ImgNoble);
	DDX_Control(pDX, 1386, m_ChkPet);
	DDX_Control(pDX, 1385, m_BtnHelp);
	DDX_Control(pDX, 1915, m_ImgVr);
	DDX_Control(pDX, 1024, m_StaName);
	DDX_Control(pDX, IDC_NPCEQUIP_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_IMG_MOUNT, m_ImgMount);
	DDX_Control(pDX, IDC_IMG_WEAPON, m_ImgWeapon);
	DDX_Control(pDX, IDC_IMG_MANTLE, m_ImgMantle);
	DDX_Control(pDX, IDC_IMG_SHOE, m_ImgShoe);
	DDX_Control(pDX, IDC_IMG_NECK, m_ImgNeck);
	DDX_Control(pDX, IDC_IMG_HEAD, m_ImgHead);
	DDX_Control(pDX, IDC_IMG_GEAR, m_ImgGear);
	DDX_Control(pDX, IDC_IMG_BODY, m_ImgBody);
}

BEGIN_MESSAGE_MAP(CDlgNpcEquip, CMyDialog)
	ON_BN_CLICKED(2155, OnBtnPowerAna)
	ON_BN_CLICKED(IDC_NPCEQUIP_CLOSE, OnNpcequipClose)
	ON_BN_CLICKED(1385, OnBtnHelp)
	ON_BN_CLICKED(1386, OnChkPet)
	ON_BN_CLICKED(1115, OnBtnRight)
	ON_BN_CLICKED(1463, OnBtnLeft)
	ON_BN_CLICKED(3029, OnBtnAddContact)
END_MESSAGE_MAP()

LRESULT CDlgNpcEquip::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam == false )
		{
			g_objHero.m_objPlayerDummy.LockDummy ( 0, 0, 0 ) ;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, NEQ_RSIDEDLG_CLOSE ) ;
		}
		else
		{
			NeqPlaySound ( this, "SoundOpen" ) ;
			m_btTurn = 0 ;
			m_nRotate = 30 ;
			m_ChkPet.SetCheckValue ( 0 ) ;
			m_idDummyTemplate = g_objHero.m_objPlayerDummy.GetDummyTemplate () ;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, NEQ_RSIDEDLG_OPEN ) ;
		}
	}
	else if ( message == WM_COMMAND )
	{
		if ( wParam == 1 )
			return true ;
		else if (wParam == 2)
		{
			CDlgNpcEquip::OnNpcequipClose();
			return true;
		}
	}
	else if ( message == WM_MY_MESSAGE )
	{
		if ( wParam == NEQ_MSGDLG_IMAGE )
		{
			m_nMouseMovePosition = lParam ;
			CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, NEQ_MSGDLG_GOODS, NEQ_DLG_NPCEQUIP ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgNpcEquip::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 1 ;
	CRect rect ;
	CDlgNpcEquip::GetDlgRect ( rect ) ;

	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;
	m_BtnPowerAna.Init ( rect.left, rect.top, "powerana" ) ;
	m_ChkPet.Init ( rect.left, rect.top, "PetBtn", 2 ) ;

	m_ImgVr.Init ( rect.left, rect.top, NULL, BG_IMAGE, -1, "RoleVrBG" ) ;
	m_ImgMantle.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "NULL" ) ;
	m_ImgMantle.SetItemPos( NEQ_ITEMPOSITION_12 ) ;
	m_ImgMantle.SetBkOffset ( 5, 5 ) ;
	m_ImgShoe.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash06" );
	m_ImgShoe.SetBkOffset ( 10, 10 ) ;
	m_ImgShoe.SetItemPos( ITEMPOSITION_SHOES ) ;
	m_ImgWeapon.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash05" );
	m_ImgWeapon.SetBkOffset ( 10, 10 ) ;
	m_ImgWeapon.SetItemPos( ITEMPOSITION_WEAPONR ) ;
	m_ImgNeck.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash02" );
	m_ImgNeck.SetBkOffset ( 10, 10 ) ;
	m_ImgNeck.SetItemPos( ITEMPOSITION_NECKLACE ) ;
	m_ImgHead.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash01" );
	m_ImgHead.SetBkOffset ( 10, 10 ) ;
	m_ImgHead.SetItemPos( ITEMPOSITION_HELMET ) ;
	m_ImgGear.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash04" );
	m_ImgGear.SetBkOffset ( 10, 10 ) ;
	m_ImgGear.SetItemPos( ITEMPOSITION_TREASURE ) ;
	m_ImgBody.Init ( rect.left, rect.top, NULL, NPCITEM_IMAGE, -1, "RoleInfoSash03" );
	m_ImgBody.SetBkOffset ( 10, 10 ) ;
	m_ImgBody.SetItemPos( ITEMPOSITION_ARMOR ) ;
	m_ImgMount.Init(rect.left,rect.top,NULL,NPCITEM_IMAGE,-1,"RoleInfoSash07");
	m_ImgMount.SetBkOffset ( 5, 5 ) ;
	m_ImgMount.SetItemPos(ITEMPOSITION_MOUNT);
	m_ImgNoble.Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;

	m_StaName.Init(rect.left, rect.top, 3);
	m_StaName.SetStaticPosType(1);
	m_StaName.SetFontType ( 2 ) ;
	m_StaFaction.Init(rect.left,rect.top, 3);
	m_StaFactionTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaPotency.Init ( rect.left, rect.top, 3 ) ;

	m_BtnLeft.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnRight.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_BtnGodBless.Init ( rect.left, rect.top, "GodBless" ) ;
	m_StaSharePotency.Init ( rect.left, rect.top, 3 ) ;
	m_StaSharePotency.SetWindowText ( "" ) ;
	m_StaSharePotency.SetFontColor ( 0xFFB400 ) ;
	m_BtnAddContact.Init ( rect.left, rect.top, "Addr_jrtxl" ) ;
	m_ChkPet.EnableWindow ( true ) ;

	m_strBg = "RoleInfoBG01" ;

	return TRUE;
}

BOOL CDlgNpcEquip::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y );
		else
			return false ;

		m_ImgVr.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show(m_Pnt.x,m_Pnt.y );
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAddContact.IsWindowEnabled () )
			m_BtnAddContact.Show ( m_Pnt.x, m_Pnt.y ) ;

		m_ImgShoe.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgWeapon.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNeck.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgHead.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgGear.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgBody.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgMantle.Show(m_Pnt.x, m_Pnt.y ) ;
		m_ImgMount.Show(m_Pnt.x,m_Pnt.y);
		m_BtnPowerAna.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgNoble.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaFaction.Show(m_Pnt.x, m_Pnt.y );
		m_StaFactionTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkPet.IsWindowEnabled () )
			m_ChkPet.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ImgVr.ShowImageEffect () ;
		m_StaPotency.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( ( int ) g_objHero.m_dwData5E1C > 0 )
		{
			char szShare[255] = "" ;
			sprintf ( szShare, GameDataSetQuery()->GetStr ( 160151 ), g_objHero.m_dwData5E1C ) ;
			m_StaSharePotency.SetWindowText ( szShare ) ;
			if ( !m_StaSharePotency.IsWindowEnabled () )
				m_StaSharePotency.EnableWindow ( true ) ;
		}
		if ( m_StaSharePotency.IsWindowEnabled () )
			m_StaSharePotency.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_btTurn == 1 )
			m_nRotate = ( m_nRotate - 10 ) % 360 ;
		else if ( m_btTurn == 2 )
			m_nRotate = ( m_nRotate + 10 ) % 360 ;
		CMyPos RolePos;
		RolePos.x = m_Pnt.x + 110;
		RolePos.y = 350;
		g_objHero.m_objPlayerDummy.ShowDummy(RolePos,140,0,m_nRotate);

		if ( g_objHero.m_dwData5188 != 0 )
		{
			CRect rect ;
			::GetWindowRect ( m_BtnGodBless.m_hWnd, rect ) ;
			CDlgNpcEquip::ScreenToClient ( rect ) ;
			CPoint pt ;
			::GetCursorPos ( &pt ) ;
			IAni* pBlessAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "GodBless", EXIGENCE_IMMEDIATE ) ;
			if ( pBlessAni != NULL )
			{
				int nFrame = 0 ;
				if ( pBlessAni->GetFrameAmount () > 1 )
				{
					int nAmount = pBlessAni->GetFrameAmount () ;
					nFrame = ( TimeGet () / 100 ) % nAmount ;
				}
				if ( !pBlessAni->GetFrame ( nFrame ) )
					return false ;
				pBlessAni->Show ( nFrame, m_Pnt.x + rect.left, m_Pnt.y + rect.top ) ;
			}
			if ( m_BtnGodBless.IsMouseFocus () )
			{
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				IAni* pTipAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pTipAni != NULL )
				{
					CMyBitmap* pBmp = pTipAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						CRect rcSrc ( 0, 0, nWidth, nHeight ) ;
						pTipAni->ShowEx ( 0, m_Pnt.x + rect.right + 10, m_Pnt.y + rect.bottom, &rcSrc,
										  sizeFont.iWidth * 34 + 15, sizeFont.iHeight * 6 + 10 ) ;
					}
				}
				for ( int i = 0; i < 6; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + rect.right + 20, m_Pnt.y + rect.bottom + i * sizeFont.iHeight + 5, 0xffffff,
											GameDataSetQuery()->GetStr ( 160001 + i ) ) ;
				}
			}
		}

		if ( m_StaSharePotency.IsWindowEnabled () && m_StaSharePotency.IsMouseFocus () )
		{
			CRect rcShare ;
			::GetWindowRect ( m_StaSharePotency.m_hWnd, rcShare ) ;
			CDlgNpcEquip::ScreenToClient ( rcShare ) ;
			char szTip[255] = "" ;
			if ( g_objHero.GetData5E14Name () )
				sprintf ( szTip, GameDataSetQuery()->GetStr ( 160150 ), g_objHero.m_objPlayerDummy.GetName (),
						  g_objHero.GetData5E14Name (), g_objHero.m_dwData5E1C ) ;
			else
				sprintf ( szTip, GameDataSetQuery()->GetStr ( 142532 ), g_objHero.m_objPlayerDummy.GetName (),
						  g_objHero.m_dwData5E1C ) ;
			::ShowTipText ( szTip, m_Pnt.x + rcShare.left, m_Pnt.y + rcShare.top, 12, 0xFFFFFF, 0 ) ;
		}
		if ( m_ImgNoble.IsMouseFocus () )
		{
			CRect rcNoble ;
			::GetWindowRect ( m_ImgNoble.m_hWnd, rcNoble ) ;
			CDlgNpcEquip::ScreenToClient ( rcNoble ) ;
			::ShowTipText ( m_strNobleTip.c_str (), m_Pnt.x + rcNoble.left, m_Pnt.y + rcNoble.top, 4, 0xFFFFFF, 0 ) ;
		}
	}
	return true ;
}

void CDlgNpcEquip::SetNpcEquip()
{
	CItem* pItem = NULL;
	bool bMasterWork = true ;
	CPlayer* pPlayer = g_objHero.m_objPlayerDummy.GetDummyPlayer () ;

	m_StaSharePotency.EnableWindow ( false ) ;
	m_ImgVr.DelImageEffect ( "" ) ;

	m_ImgShoe.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_SHOES ) ;
	if ( pItem != NULL )
	{
		m_ImgShoe.InsertImage( NULL, pItem->GetID(),pItem->GetTypeID () );
		m_ImgShoe.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgShoe.SetBkID ( "RoleInfoSash06" ) ;
	}

	m_ImgWeapon.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_WEAPONR ) ;
	if ( pItem != NULL )
	{
		m_ImgWeapon.InsertImage( NULL, pItem->GetID() ,pItem->GetTypeID () );
		m_ImgWeapon.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgWeapon.SetBkID ( "RoleInfoSash05" ) ;
	}

	m_ImgNeck.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_NECKLACE ) ;
	if ( pItem != NULL )
	{
		m_ImgNeck.InsertImage( NULL, pItem->GetID() ,pItem->GetTypeID () );
		m_ImgNeck.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgNeck.SetBkID ( "RoleInfoSash02" ) ;
	}

	m_ImgHead.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_HELMET ) ;
	if ( pItem != NULL )
	{
		m_ImgHead.InsertImage( NULL, pItem->GetID() ,pItem->GetTypeID () );
		m_ImgHead.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgHead.SetBkID ( "RoleInfoSash01" ) ;
	}

	m_ImgGear.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_TREASURE ) ;
	if ( pItem != NULL )
	{
		m_ImgGear.InsertImage( NULL, pItem->GetID(),pItem->GetTypeID () );
		m_ImgGear.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgGear.SetBkID ( "RoleInfoSash04" ) ;
	}

	m_ImgBody.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_ARMOR ) ;
	if ( pItem != NULL )
	{
		m_ImgBody.InsertImage( NULL, pItem->GetID() ,pItem->GetTypeID () );
		m_ImgBody.SetBkID ( "PublicSash64" ) ;
		if ( pItem->GetTypeID () % 10 != 4 )
			bMasterWork = false ;
	}
	else
	{
		bMasterWork = false ;
		m_ImgBody.SetBkID ( "RoleInfoSash03" ) ;
	}

	m_ImgMount.RemoveImage() ;
	pItem = g_objHero.m_objPlayerDummy.GetEquipment( ITEMPOSITION_MOUNT ) ;
	if ( pItem != NULL )
	{
		m_ImgMount.InsertImage( NULL, pItem->GetID(),pItem->GetTypeID ()  );
		m_ImgMount.SetBkID ( "RoleSash" ) ;
	}
	else
		m_ImgMount.SetBkID ( "RoleInfoSash07" ) ;

	m_ImgMantle.RemoveImage();
	pItem = g_objHero.m_objPlayerDummy.GetEquipment(NEQ_ITEMPOSITION_12);
	if (pItem != NULL )
	{
		m_ImgMantle.InsertImage(NULL,pItem->GetID(),pItem->GetTypeID () );
		m_ImgMantle.SetBkID ( "RoleSash" ) ;
	}
	else
		m_ImgMantle.SetBkID ( "RoleInfoSash09" ) ;

	m_StaName.SetWindowText(g_objHero.m_objPlayerDummy.GetName());

	m_BtnAddContact.EnableWindow ( !g_objHero.GetFriendByName ( g_objHero.m_objPlayerDummy.GetName (), 0 )
		&& !g_objHero.GetFriendByName ( g_objHero.m_objPlayerDummy.GetName (), 1 )
		&& !g_objHero.GetContactByName ( g_objHero.m_objPlayerDummy.GetName () ) ) ;

	char* pszSyndicate = pPlayer->GetSyndicate () ;
	if ( strcmp ( GameDataSetQuery()->GetStr ( 100021 ), pszSyndicate ) == 0 )
		m_StaFaction.SetWindowText ( "" ) ;
	else
		m_StaFaction.SetWindowText ( pszSyndicate ) ;
	char* pszTitle = NULL ;
	if ( pPlayer->GetSydicateID () != 0 )
	{
		pszTitle = CPlayer::GetRankName ( pPlayer->GetSyndicateRank (), ( UCHAR )g_objHero.m_dwData5E24 ) ;
		if ( pszTitle != NULL && strcmp ( GameDataSetQuery()->GetStr ( 100021 ), pszTitle ) == 0 )
			pszTitle = NULL ;
	}
	if ( pszTitle != NULL )
		m_StaFactionTitle.SetWindowText ( pszTitle ) ;
	else
		m_StaFactionTitle.SetWindowText ( "" ) ;

	const ChawDetailInfo* pChaw = RoleDataQueryEx ()->GetChawDetail ( pPlayer->GetNobilityRank () ) ;
	if ( pChaw != NULL )
	{
		m_ImgNoble.InsertImage ( ( char* )pChaw->strText[2].c_str () ) ;
		m_strNobleTip = pChaw->strText[0] ;
	}
	else
	{
		m_ImgNoble.InsertImage ( "InsigniaNoble01" ) ;
		m_strNobleTip = GameDataSetQuery()->GetStr ( 161022 ) ;
	}

	char szText[256] = "" ;

	if ( bMasterWork )
	{
		if ( pPlayer->GetProfession () == 10 )
			m_ImgVr.AddImageEffect ( "MasterWork02", true, false ) ;
		else if ( pPlayer->GetProfession () == 20 )
			m_ImgVr.AddImageEffect ( "MasterWork01", true, false ) ;
		else
			m_ImgVr.AddImageEffect ( "MasterWork03", true, false ) ;
	}

	char szMsg[256] ;
	_itoa ( g_objHero.m_dwData5184, szMsg, 10 ) ;
	sprintf ( szText, "%s%s", GameDataSetQuery()->GetStr ( 140610 ), szMsg ) ;
	m_StaPotency.SetWindowText ( szText ) ;
	int nLev = g_objHero.GetLevTotal () ;
	if ( ( int ) g_objHero.m_dwData5184 > nLev )
		m_StaPotency.SetFontColor ( 0xffff0000 ) ;
	else if ( ( int ) g_objHero.m_dwData5184 == nLev )
		m_StaPotency.SetFontColor ( 0xffffffff ) ;
	else
		m_StaPotency.SetFontColor ( 0xff00ff00 ) ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140700 ), g_objHero.m_objPlayerDummy.GetName () ) ;
	g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, 0, 0 ) ;
}

int CDlgNpcEquip::GetMouseMovePosition()
{
	return m_nMouseMovePosition ;
}



void CDlgNpcEquip::OnNpcequipClose()
{
	NeqPlaySound ( this, "SoundClose" ) ;
	CDlgNpcEquip::EnableWindow(false);
}

void CDlgNpcEquip::OnBtnHelp()
{
}

void CDlgNpcEquip::OnChkPet()
{
	if ( m_ChkPet.GetCheckValue () == 1 )
		g_objHero.QueryPlayer260F ( g_objHero.m_objPlayerDummy.GetDummyTemplate () ) ;
	CDlgNpcEquip::GetParent()->PostMessage( WM_MY_MESSAGE, NEQ_PET_QUERY ) ;
}

void CDlgNpcEquip::OnBtnRight()
{
}

void CDlgNpcEquip::OnBtnLeft()
{
}

void CDlgNpcEquip::OnBtnPowerAna()
{
	g_objHero.SendName121 () ;
}

void CDlgNpcEquip::OnBtnAddContact()
{
	char szName[32] = "" ;
	m_StaName.GetWindowText ( szName, 32 ) ;
	g_objHero.ApplyContact ( szName ) ;
}

BOOL CDlgNpcEquip::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CRect rect ;
			CPoint pt ;
			::GetWindowRect ( m_BtnLeft.m_hWnd, rect ) ;
			::GetCursorPos ( &pt ) ;
			if ( ::PtInRect ( rect, pt ) )
			{
				m_btTurn = 1 ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			::GetWindowRect ( m_BtnRight.m_hWnd, rect ) ;
			if ( ::PtInRect ( rect, pt ) )
				m_btTurn = 2 ;
		}
		break ;
	case WM_LBUTTONUP:
		m_btTurn = 0 ;
		return CMyDialog::PreTranslateMessage(pMsg);
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}
