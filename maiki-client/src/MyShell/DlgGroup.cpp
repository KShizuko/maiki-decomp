#include "stdafx.h"
#include "MyShell.h"
#include "DlgGroup.h"

#include "Hero.h"
#include "GamePlayerset.h"
#include "GameMsg.h"
#include "3dGameMap.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "DefShare.h"
#include "MyGameDataImp.h"
#include "FieldTips.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GRP_ON_MSGDLG_HIDE		= 0x0C ;
const int	GRP_ON_GROUP_INVITE		= 0x2A ;
const int	GRP_ON_GROUP_JOIN		= 0x2B ;
const int	GRP_ON_GROUP_APPLY		= 0x2C ;
const int	GRP_ON_GROUP_SETUP		= 0x2F ;
const int	GRP_ON_GROUP_HIDE		= 0xBF ;
const int	GRP_ON_MEMBER_CLICK		= 0xD1 ;
const int	GRP_ON_MEMBER_DBLCLK	= 0xD5 ;
const int	GRP_ON_TEAM_CREATED		= 0x266 ;
const int	GRP_ON_TEAM_SEARCH_LEADER	= 0x264 ;
const int	GRP_ON_TEAM_SEARCH		= 0x265 ;

static void GrpPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgGroup::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
static void GrpPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgGroup::CDlgGroup(CWnd* pParent )
	: CMyDialog(CDlgGroup::IDD, pParent)
{
	m_uTeamMode = TEAM_MODE_NONE ;
	m_nSearchMode = 0 ;
	m_btOwnerPos = 0 ;
	m_dwFocusTime = 0;
	m_fFrameStep = 0.0f ;
	m_btMenuIndex = 0 ;
	m_bHideMembers = FALSE ;
	m_dwSearchTime = 0 ;
	m_pImgBack[0] = &m_Img1921 ;	m_pImgBack[1] = &m_Img1922 ;	m_pImgBack[2] = &m_Img1923 ;	m_pImgBack[3] = &m_Img1924 ;
	m_pImgFace[0] = &m_GroupImg1 ;	m_pImgFace[1] = &m_GroupImg2 ;	m_pImgFace[2] = &m_GroupImg3 ;	m_pImgFace[3] = &m_GroupImg4 ;
	m_pImgDock[0] = &m_Img1095 ;	m_pImgDock[1] = &m_Img1096 ;	m_pImgDock[2] = &m_Img1097 ;	m_pImgDock[3] = &m_Img1098 ;
	m_pPrgHp[0] = &m_PrgHp1 ;		m_pPrgHp[1] = &m_PrgHp2 ;		m_pPrgHp[2] = &m_PrgHp3 ;		m_pPrgHp[3] = &m_PrgHp4 ;
	m_pImgNobility[0] = &m_Img3066 ;	m_pImgNobility[1] = &m_Img3067 ;	m_pImgNobility[2] = &m_Img3068 ;	m_pImgNobility[3] = &m_Img3069 ;
}


void CDlgGroup::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1100, m_GroupBtnSearch);
	DDX_Control(pDX, 3069, m_Img3069);
	DDX_Control(pDX, 3068, m_Img3068);
	DDX_Control(pDX, 3067, m_Img3067);
	DDX_Control(pDX, 3066, m_Img3066);
	DDX_Control(pDX, 1098, m_Img1098);
	DDX_Control(pDX, 1097, m_Img1097);
	DDX_Control(pDX, 1096, m_Img1096);
	DDX_Control(pDX, 1095, m_Img1095);
	DDX_Control(pDX, 1090, m_Img1090);
	DDX_Control(pDX, 1094, m_Img1094);
	DDX_Control(pDX, 1924, m_Img1924);
	DDX_Control(pDX, 1923, m_Img1923);
	DDX_Control(pDX, 1922, m_Img1922);
	DDX_Control(pDX, 1921, m_Img1921);
	DDX_Control(pDX, 1526, m_PrgHp4);
	DDX_Control(pDX, 1525, m_PrgHp3);
	DDX_Control(pDX, 1529, m_PrgHp2);
	DDX_Control(pDX, 1920, m_PrgHp1);
	DDX_Control(pDX, 1093, m_GroupBtn5);
	DDX_Control(pDX, 1091, m_GroupBtn3);
	DDX_Control(pDX, 1086, m_GroupImg1);
	DDX_Control(pDX, 1087, m_GroupImg2);
	DDX_Control(pDX, 1088, m_GroupImg3);
	DDX_Control(pDX, 1089, m_GroupImg4);
	DDX_Control(pDX, 1083, m_GroupBtn1);
	DDX_Control(pDX, 1084, m_GroupBtn2);
	DDX_Control(pDX, 1092, m_GroupBtn4);
}

BEGIN_MESSAGE_MAP(CDlgGroup, CMyDialog)
	ON_BN_CLICKED(1083, OnGroupBtn1)
	ON_BN_CLICKED(1084, OnGroupBtn2)
	ON_BN_CLICKED(1091, OnGroupChk3)
	ON_BN_CLICKED(1092, OnGroupBtn4)
	ON_BN_CLICKED(1086, OnGroupImg1)
	ON_BN_CLICKED(1087, OnGroupImg2)
	ON_BN_CLICKED(1088, OnGroupImg3)
	ON_BN_CLICKED(1089, OnGroupImg4)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_BN_CLICKED(1093, OnGroupBtn5)
	ON_BN_DOUBLECLICKED(1086, OnGroupImg1DblClk)
	ON_BN_DOUBLECLICKED(1087, OnGroupImg2DblClk)
	ON_BN_DOUBLECLICKED(1088, OnGroupImg3DblClk)
	ON_BN_DOUBLECLICKED(1089, OnGroupImg4DblClk)
	ON_BN_CLICKED(1100, OnGroupBtnSearch)
END_MESSAGE_MAP()

LRESULT CDlgGroup::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( !m_bShow )
		{
			GrpPlaySound ( this, "SoundClose" ) ;
			if ( m_btShowType == 1 || m_btShowType == 2 )
				g_objHero.m_objTeam.ClearMemberExp () ;
			m_btShowType = 0 ;
			CRect rect ;
			CDlgGroup::GetDlgRect ( rect ) ;
			m_Pnt.x = CMyBitmap::GetScreenWidth () - rect.Width () ;
			m_btMenuIndex = 0 ;
			if ( m_MenuGroupInfo.GetSafeHwnd () && m_MenuGroupInfo.m_bShow )
				m_MenuGroupInfo.EnableWindow( false ) ;
			CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_GROUP_HIDE, 0xC7 ) ;
		}
		else
		{
			GrpPlaySound ( this, "SoundOpen" ) ;

			if ( m_uTeamMode )
				m_GroupBtn3.ChangeImage ( "TeamSetBtn04" ) ;
			else
				m_GroupBtn3.ChangeImage ( "TeamSetBtn17" ) ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgGroup::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	m_nSlideFrom = 2 ;

	CRect rect ;
	CDlgGroup::GetDlgRect ( rect ) ;
	m_fFrameStep = ( float ) ( rect.Width () + 100 ) * 0.05f ;

	m_GroupImg1.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg2.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg3.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_GroupImg4.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1095.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1096.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1097.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1098.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1090.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1094.Init ( rect.left, rect.top, NULL, FACE_IMAGE) ;
	m_Img1921.Init ( rect.left, rect.top, "TeamRoleInfo", BG_IMAGE) ;
	m_Img1922.Init ( rect.left, rect.top, "TeamRoleInfo", BG_IMAGE) ;
	m_Img1923.Init ( rect.left, rect.top, "TeamRoleInfo", BG_IMAGE) ;
	m_Img1924.Init ( rect.left, rect.top, "TeamRoleInfo", BG_IMAGE) ;

	m_PrgHp1.Init ( rect.left, rect.top, "TeamRoleHp", 0, 100, 0 ) ;
	m_PrgHp1.SetWidthAndHeight ( 40, 58, 40 ) ;
	m_PrgHp2.Init ( rect.left, rect.top, "TeamRoleHp", 0, 100, 0 ) ;
	m_PrgHp2.SetWidthAndHeight ( 40, 58, 40 ) ;
	m_PrgHp3.Init ( rect.left, rect.top, "TeamRoleHp", 0, 100, 0 ) ;
	m_PrgHp3.SetWidthAndHeight ( 40, 58, 40 ) ;
	m_PrgHp4.Init ( rect.left, rect.top, "TeamRoleHp", 0, 100, 0 ) ;
	m_PrgHp4.SetWidthAndHeight ( 40, 58, 40 ) ;

	m_GroupImg1.SetItemPos( 1 ) ;
	m_GroupImg2.SetItemPos( 2 ) ;
	m_GroupImg3.SetItemPos( 3 ) ;
	m_GroupImg4.SetItemPos( 4 ) ;

	m_Img1095.EnableWindow( false ) ;
	m_Img1096.EnableWindow( false ) ;
	m_Img1097.EnableWindow( false ) ;
	m_Img1098.EnableWindow( false ) ;
	m_Img1090.EnableWindow( false ) ;
	m_Img1094.EnableWindow( false ) ;

	m_GroupBtn1.Init ( rect.left, rect.top, "TeamSetBtn01" );
	m_GroupBtn2.Init ( rect.left, rect.top, "TeamSetBtn02" );
	m_GroupBtn3.Init ( rect.left, rect.top, "TeamSetBtn17" );
	m_GroupBtn4.Init ( rect.left, rect.top, "TeamSetBtn18" );
	m_GroupBtnSearch.Init ( rect.left, rect.top, "groseasearch" );

	m_MenuGroupInfo.Register ( CMenuGroupInfo::IDD, this->GetParent (), 0, 0 ) ;
	m_MenuGroupInfo.ShowWindow( SW_SHOW ) ;
	m_MenuGroupInfo.EnableWindow( false ) ;
	for ( int i = 0; i < 4; i++ )
		m_pImgNobility[i]->Init ( rect.left, rect.top, NULL, BG_IMAGE ) ;
	return TRUE;
}

static void GrpShowDockName(CMyImage& objImg, int nIndex, CPoint posDlg)
{
	CPoint& posImg = objImg.GetIntPoint () ;
	int nPosX = posImg.x ;
	int nPosY = posImg.y ;
	TeamMemberInfo* pInfo = g_objHero.m_objTeam.GetMemberInfoByIndex ( nIndex ) ;
	if ( pInfo )
		CMyBitmap::ShowString ( posDlg.x + nPosX - 63, posDlg.y + nPosY, 0xffffffff, pInfo->szName ) ;
}

BOOL CDlgGroup::Show()
{
	CMyDialog::Show () ;
	if ( m_btShowType == 2 )
	{
		m_Img1095.Show ( m_Pnt.x - 127, m_Pnt.y ) ;
		m_Img1096.Show ( m_Pnt.x - 127, m_Pnt.y ) ;
		m_Img1097.Show ( m_Pnt.x - 127, m_Pnt.y ) ;
		m_Img1098.Show ( m_Pnt.x - 127, m_Pnt.y ) ;
		m_Img1094.Show ( m_Pnt.x - 127, m_Pnt.y ) ;

		IAni* pTopAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Teamtop", EXIGENCE_IMMEDIATE ) ;
		if ( pTopAni != NULL )
			pTopAni->Show ( 0, m_Pnt.x - 127, m_Pnt.y - 30 ) ;
		IAni* pMemberAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Teamer", EXIGENCE_IMMEDIATE ) ;
		if ( pMemberAni != NULL && g_objHero.GetTeamMemberAmount () > 1 )
		{
			for ( int i = 1; i < g_objHero.GetTeamMemberAmount (); i++ )
				pMemberAni->Show ( 0, m_Pnt.x - 127, m_Pnt.y + i * 64 - 30 ) ;
		}
		IAni* pSingleAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "single", EXIGENCE_IMMEDIATE ) ;
		if ( pSingleAni != NULL )
			pSingleAni->Show ( 0, m_Pnt.x - 127, m_Pnt.y + g_objHero.GetTeamMemberAmount () * 64 - 30 ) ;

		if ( !m_Img1090.TestImageEffect ( "interface057" ) )
			m_Img1090.AddImageEffect ( "interface064", true, true ) ;
		m_Img1090.Show ( m_Pnt.x - 127, m_Pnt.y ) ;

		int nIndex = 0 ;
		if ( m_btOwnerPos == 0 )
			nIndex = 1 ;
		GrpShowDockName ( m_Img1095, nIndex, m_Pnt ) ;
		nIndex++ ;
		if ( m_btOwnerPos == nIndex )
			nIndex++ ;
		GrpShowDockName ( m_Img1096, nIndex, m_Pnt ) ;
		nIndex++ ;
		if ( m_btOwnerPos == nIndex )
			nIndex++ ;
		GrpShowDockName ( m_Img1097, nIndex, m_Pnt ) ;
		nIndex++ ;
		if ( m_btOwnerPos == nIndex )
			nIndex++ ;
		GrpShowDockName ( m_Img1098, nIndex, m_Pnt ) ;

		g_objHero.m_objTeam.ShowExp () ;
		return 0 ;
	}
	if ( m_btShowType == 1 )
	{
		if ( TimeGet() - m_dwLastShowTime <= 300 )
		{
			m_Pnt.x = ( TimeGet() - m_dwLastShowTime ) / 15 * m_fFrameStep + m_nPntX ;
		}
		else
		{
			CRect rect ;
			CDlgGroup::GetDlgRect ( rect ) ;
			m_Pnt.x = CMyBitmap::GetScreenWidth () - rect.Width () ;
			m_btShowType = 2 ;
			m_Img1090.AddImageEffect ( "interface057", false, true ) ;
			if ( gpDlgShell )
				GrpPlaySoundEvent ( 0x2779 ) ;
			m_Img1095.RemoveImage () ;
			m_Img1096.RemoveImage () ;
			m_Img1097.RemoveImage () ;
			m_Img1098.RemoveImage () ;
			m_Img1094.RemoveImage () ;
			int nSlot = 0 ;
			for ( int i = 0; i < g_objHero.GetTeamMemberAmount (); i++, nSlot++ )
			{
				TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo ( i ) ;
				if ( pInfo == NULL )
					continue ;
				if ( pInfo->id == g_objHero.GetID () )
				{
					nSlot-- ;
					m_Img1094.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, 3 ) ;
					continue ;
				}
				switch ( nSlot )
				{
				case 0:
					m_Img1095.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, 3 ) ;
					break ;
				case 1:
					m_Img1096.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, 3 ) ;
					break ;
				case 2:
					m_Img1097.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, 3 ) ;
					break ;
				case 3:
					m_Img1098.InsertImage ( NULL, pInfo->dwFace, pInfo->dwLook, 3 ) ;
					break ;
				}
			}
			m_Img1094.SetIntPoint ( m_Img1094.GetIntPoint ().x, g_objHero.GetTeamMemberAmount () * 64 - 30 ) ;
			if ( gpDlgShell )
				GrpPlaySoundEvent ( 0x277B ) ;
			if ( m_GroupImg1.GetImageLoadState () && gpDlgShell )
				GrpPlaySoundEvent ( 0x277A ) ;
			return 0 ;
		}
	}
	if ( !m_bHideMembers )
	{
		int nYPos = 0 ;
		for ( int i = 0; i < 4; i++, nYPos += 80 )
		{
			if ( !m_pImgFace[i]->GetImageLoadState () )
				continue ;
			int nIndex = i ;
			if ( !( ( int )m_btOwnerPos > i ) )
				nIndex++ ;
			TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
			if ( pInfo )
			{
				m_pPrgHp[i]->ResetValue ( 0, pInfo->dwMaxHp ) ;
				m_pPrgHp[i]->Show ( m_Pnt.x, m_Pnt.y, pInfo->dwHp, pInfo->dwHp ) ;

				CPoint 	point;
				::GetCursorPos(&point);
				CRect rect;
				m_pImgFace[i]->GetWindowRect(rect);
				if (rect.PtInRect(point))
				{
					CPoint posPosition;
					posPosition.x = m_Pnt.x - 25;
					posPosition.y = m_Pnt.y + nYPos + 17;
					CDlgGroup::ShowTeamMemberPosition(nIndex,posPosition);
				}
				CDefShare* pDefShare = g_objHero.QueryDefShare () ;
				if ( pDefShare->IsActive () )
				{
					OBJID idMDefMember = pDefShare->GetMDefMemberID () ;
					if ( pDefShare->GetDefMemberID () == pInfo->id )
						m_pImgBack[i]->AddImageEffect ( "phydefence", false, false ) ;
					if ( idMDefMember == pInfo->id )
						m_pImgBack[i]->AddImageEffect ( "magicdefence", false, false ) ;
				}
			}
			m_pImgFace[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			m_pImgBack[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			for ( int j = 0; j < 4; j++ )
			{
				if ( m_pImgNobility[j]->IsWindowEnabled () )
					m_pImgNobility[j]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pImgNobility[j]->IsWindowEnabled () && m_pImgNobility[j]->IsMouseFocus () )
				{
					CRect rectTip ;
					m_pImgNobility[j]->GetWindowRect ( rectTip ) ;
					CDlgGroup::ScreenToClient ( rectTip ) ;
					::ShowTipText ( m_strNobility[j].c_str (), m_Pnt.x + rectTip.left, rectTip.top + m_Pnt.y, 4, 0xFFFFFF, 0 ) ;
				}
			}
		}
		if ( m_uFocusPlayer >= 1 && m_uFocusPlayer <= 4 )
			m_pImgFace[m_uFocusPlayer - 1]->ShowFocus () ;
		if (m_dwFocusTime !=0 && ::TimeGet() - m_dwFocusTime >= 5000)
		{
			m_dwFocusTime = 0;
			m_uFocusPlayer = 0;
		}
		CDlgGroup::ShowMemberName();
		m_MenuGroupInfo.Show ( 0, 0 ) ;
		if ( m_GroupImg1.GetImageLoadState () )
		{
			RealmStatusTipsQuery ()->Process () ;
		}
	}
	CDlgGroup::ShowButtons () ;
	return 1 ;
}

void CDlgGroup::ShowButtons()
{
	if ( !m_bShow )
		return ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "SynBtnBG", EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return ;
	if ( m_GroupBtnSearch.IsWindowEnabled () )
	{
		ShowAni->Show ( 0, m_Pnt.x + 15, m_Pnt.y + 288 ) ;
		CMyBitmap* pFrame = ShowAni->GetFrame ( 1 ) ;
		if ( pFrame == NULL )
			return ;
		CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
		ShowAni->ShowEx ( 1, m_Pnt.x + 15, m_Pnt.y + 330, rect, pFrame->GetWidth (), 90 ) ;
		ShowAni->Show ( 2, m_Pnt.x + 15, m_Pnt.y + 395 ) ;
		m_GroupBtnSearch.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	else
	{
		ShowAni->Show ( 0, m_Pnt.x + 15, m_Pnt.y + 315 ) ;
		CMyBitmap* pFrame = ShowAni->GetFrame ( 1 ) ;
		if ( pFrame == NULL )
			return ;
		CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
		ShowAni->ShowEx ( 1, m_Pnt.x + 15, m_Pnt.y + 357, rect, pFrame->GetWidth (), 55 ) ;
		ShowAni->Show ( 2, m_Pnt.x + 15, m_Pnt.y + 397 ) ;
	}

	m_GroupBtn1.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_GroupBtn2.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_GroupBtn3.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_GroupBtn4.Show ( m_Pnt.x, m_Pnt.y ) ;
}

void CDlgGroup::SetButtonRgn()
{
	CRgn rgn1, rgn2, rgn3, rgn4 ;
	CRect rect1, rect2, rect3, rect4 ;
	m_GroupBtn1.GetWindowRect ( rect1 ) ;
	m_GroupBtn2.GetWindowRect ( rect2 ) ;
	m_GroupBtn3.GetWindowRect ( rect3 ) ;
	m_GroupBtn4.GetWindowRect ( rect4 ) ;
	CDlgGroup::ScreenToClient ( rect1 ) ;
	CDlgGroup::ScreenToClient ( rect2 ) ;
	CDlgGroup::ScreenToClient ( rect3 ) ;
	CDlgGroup::ScreenToClient ( rect4 ) ;
	rgn1.CreateRectRgnIndirect ( rect1 ) ;
	rgn2.CreateRectRgnIndirect ( rect2 ) ;
	rgn3.CreateRectRgnIndirect ( rect3 ) ;
	rgn4.CreateRectRgnIndirect ( rect4 ) ;
	rgn1.CombineRgn ( &rgn1, &rgn2, RGN_OR ) ;
	rgn1.CombineRgn ( &rgn1, &rgn3, RGN_OR ) ;
	rgn1.CombineRgn ( &rgn1, &rgn4, RGN_OR ) ;
	CDlgGroup::SetWindowRgn ( rgn1, TRUE ) ;
}

void CDlgGroup::ResetRgn()
{
	CRect rect ;
	CDlgGroup::GetDlgRect ( rect ) ;
	CDlgGroup::ScreenToClient ( rect ) ;
	CRgn rgn ;
	rgn.CreateRectRgnIndirect ( rect ) ;
	CDlgGroup::SetWindowRgn ( rgn, TRUE ) ;
}

void CDlgGroup::SetGroupContain()
{
	for ( int j = 0; j < 4; j++ )
	{
		m_strNobility[j] = "" ;
		m_pImgNobility[j]->RemoveImage () ;
		m_pImgNobility[j]->EnableWindow ( false ) ;
	}
	m_GroupImg1.RemoveImage ( ) ;
	m_GroupImg2.RemoveImage ( ) ;
	m_GroupImg3.RemoveImage ( ) ;
	m_GroupImg4.RemoveImage ( ) ;
	m_Img1921.DelImageEffect ( "" ) ;
	m_Img1922.DelImageEffect ( "" ) ;
	m_Img1923.DelImageEffect ( "" ) ;
	m_Img1924.DelImageEffect ( "" ) ;
	m_btOwnerPos = 255 ;
	m_uFocusPlayer = 0 ;
	m_dwFocusTime = 0;

	int i;
	for ( i = 0; i < g_objHero.GetTeamMemberAmount (); i++ )
	{
		TeamMemberInfo *pTeamInfo = g_objHero.GetTeamMemberInfo ( i ) ;
		if ( pTeamInfo != NULL )
		{
			if ( pTeamInfo->id != g_objHero.GetID() )
			{
				int nIndex = i ;
				if ( m_btOwnerPos != 255 && i > m_btOwnerPos )
				{
					nIndex-- ;
				}

				m_pImgFace[nIndex]->EnableWindow() ;
				m_pImgFace[nIndex]->InsertImage ( NULL, pTeamInfo->dwFace, pTeamInfo->dwLook, 2 ) ;
				if ( pTeamInfo->ucFlagB4 )
				{
					m_pImgBack[nIndex]->AddImageEffect ( "XPGR04", true, false ) ;
					if ( pTeamInfo->ucFlagB4 )
						pTeamInfo->ucFlagB4 = 0 ;
				}
				m_PlayerID[nIndex] = pTeamInfo->id ;
				if ( pTeamInfo->ucNobility > 0 )
				{
					const ChawDetailInfo* pChaw = RoleDataQueryEx()->GetChawDetail ( pTeamInfo->ucNobility ) ;
					if ( pChaw )
					{
						m_pImgNobility[nIndex]->InsertImage ( ( char * )pChaw->strText[5].c_str (), 0, 0, 0 ) ;
						m_pImgNobility[nIndex]->EnableWindow ( true ) ;
						m_strNobility[nIndex] = pChaw->strText[0] ;
					}
				}
			}
			else
			{
				m_btOwnerPos = i ;
			}
		}
	}

	CRect rect ;
	CDlgGroup::GetDlgRect( rect ) ;

	if ( g_objHero.IsTeamLeader () )
	{
		m_uTeamMode = TEAM_MODE_LEADER ;
		m_GroupBtn1.ChangeImage ( "TeamSetBtn03" ) ;
		m_GroupBtn2.ChangeImage ( "TeamSetBtn05" ) ;
		m_GroupBtn3.ChangeImage ( "TeamSetBtn04" ) ;
	}
	else if ( i > 0 )
	{
		m_uTeamMode = TEAM_MODE_MEMBER ;
		m_GroupBtn1.ChangeImage ( "TeamSetBtn03" ) ;
		m_GroupBtn2.ChangeImage ( "TeamSetBtn16" ) ;
		m_GroupBtn3.ChangeImage ( "TeamSetBtn04" ) ;
	}
	else
	{
		m_uTeamMode = TEAM_MODE_NONE ;
		m_GroupBtn1.ChangeImage ( "TeamSetBtn01" ) ;
		m_GroupBtn2.ChangeImage ( "TeamSetBtn02" ) ;
		m_GroupBtn3.ChangeImage ( "TeamSetBtn17" ) ;
	}
	if ( g_objHero.m_objTeam.GetMemberInfoAmount () )
	{
		if ( g_objHero.IsTeamLeader () )
		{
			m_GroupBtnSearch.ChangeImage ( "TeamSetBtn19" ) ;
			m_GroupBtnSearch.EnableWindow ( true ) ;
			m_nSearchMode = 1 ;
		}
		else
		{
			m_GroupBtnSearch.EnableWindow ( false ) ;
			m_nSearchMode = 0 ;
		}
	}
	else
	{
		m_GroupBtnSearch.ChangeImage ( "groseasearch" ) ;
		m_GroupBtnSearch.EnableWindow ( true ) ;
		m_nSearchMode = 2 ;
	}
}

void CDlgGroup::SetShowType(BYTE btType)
{
	m_dwLastShowTime = TimeGet () ;
	m_nPntX = m_Pnt.x ;
	m_btShowType = btType ;
}

void CDlgGroup::OnGroupBtn1()
{
	if ( m_btShowType == 2 )
		return ;
	switch ( m_uTeamMode )
	{
	case TEAM_MODE_NONE:
		if (g_objHero.TestStatus(USERSTATUS_GHOST))
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10700));
			CDlgGroup::EnableWindow(false);
			return;
		}
		g_objHero.TeamCreate () ;
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_TEAM_CREATED, 0 ) ;
		::PostCmd ( CMD_NORMAL + 456, 0 ) ;
		break ;
	case TEAM_MODE_LEADER:
	case TEAM_MODE_MEMBER:
		if ( g_objHero.m_objTeam.GetMemberInfoAmount () )
			CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_GROUP_INVITE, 0x64 ) ;
		break ;
	}
}

void CDlgGroup::OnGroupBtn2()
{
	if ( m_btShowType == 2 )
		return ;
	switch ( m_uTeamMode )
	{
	case TEAM_MODE_NONE:
		if (g_objHero.IsDead())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10705));
			CDlgGroup::EnableWindow(false);
		}
		else
			g_objHero.SetAutoAccept ( !g_objHero.m_bAutoInvite ) ;
		break ;
	case TEAM_MODE_LEADER:
		if (g_objHero.TestStatus(USERSTATUS_GHOST))
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10706));
			CDlgGroup::EnableWindow(false);
			return;
		}
		if (g_objHero.IsTeamClosed())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100112));
			return;
		}
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10701));
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_GROUP_APPLY ) ;
		break ;
	case TEAM_MODE_MEMBER:
		if(!g_objHero.IsDead ())
			g_objHero.TeamFollow () ;
 		break ;
	}
}

void CDlgGroup::OnGroupChk3()
{
	if ( m_btShowType == 2 )
		return ;
	switch ( m_uTeamMode )
	{
	case TEAM_MODE_NONE:
		if (g_objHero.IsDead())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10705));
			CDlgGroup::EnableWindow(false);
		}
		else
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10702));
			CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_GROUP_JOIN ) ;
		}
		break ;
	case TEAM_MODE_LEADER:
		if ( g_objHero.GetTeamMemberAmount () == 1 )
			CDlgGroup::GetParent()->PostMessage(WM_MY_MESSAGE,GRP_ON_GROUP_SETUP, 0);
		else
			CDlgGroup::GetParent()->PostMessage(WM_MY_MESSAGE,GRP_ON_GROUP_SETUP, 1);
		::PostCmd ( CMD_NORMAL + 457, 0 ) ;
		break ;
	case TEAM_MODE_MEMBER:
		CDlgGroup::GetParent()->PostMessage(WM_MY_MESSAGE,GRP_ON_GROUP_SETUP, 2);
		break ;
	}
}

void CDlgGroup::OnGroupBtn4()
{
	if ( m_btShowType != 2 )
		EnableWindow ( false ) ;
}

void CDlgGroup::OnGroupImg1()
{
	if ( m_GroupImg1.GetImageLoadState () )
	{
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_CLICK ) ;
		if ( m_uTeamMode == TEAM_MODE_LEADER )
			SetFocusPlayer(1);
	}
}

void CDlgGroup::OnGroupImg2()
{
	if ( m_GroupImg2.GetImageLoadState () )
	{
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_CLICK ) ;
		if ( m_uTeamMode == TEAM_MODE_LEADER )
			SetFocusPlayer(2);
	}
}

void CDlgGroup::OnGroupImg3()
{
	if ( m_GroupImg3.GetImageLoadState () )
	{
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_CLICK ) ;
		if ( m_uTeamMode == TEAM_MODE_LEADER )
			SetFocusPlayer(3);
	}
}

void CDlgGroup::OnGroupImg4()
{
	if ( m_GroupImg4.GetImageLoadState () )
	{
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_CLICK ) ;
		if ( m_uTeamMode == TEAM_MODE_LEADER )
			SetFocusPlayer(4);
	}
}


void CDlgGroup::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_MOUSEMOVE, nFlags, lParam ) ;
	CDlgGroup::GetParent()->PostMessage(WM_MY_MESSAGE, GRP_ON_MSGDLG_HIDE);
	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgGroup::OnLButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_LBUTTONDOWN, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgGroup::OnLButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_LBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgGroup::OnRButtonDown(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgGroup::OnRButtonUp(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_Pnt.x, point.y + m_Pnt.y ) ;
	CDlgGroup::GetParent()->PostMessage( WM_RBUTTONUP, nFlags, lParam ) ;
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgGroup::OnGroupBtn5()
{
}

void CDlgGroup::ShowTeamMemberPosition(int nIndex,CPoint posPosition)
{
	TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo(nIndex);
	if (pInfo != NULL)
	{
		if(nIndex != 0)
			g_objHero.SendAction2561(pInfo->id);
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			"Position",
			EXIGENCE_IMMEDIATE ) ;
		if (ShowAni != NULL)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(pInfo->id);
			if (pPlayer != NULL)
			{
				int nFrame = -1;
				CMyPos posTeamCell, posTeamBg,  posTeamWorld;

				pPlayer->GetPos(posTeamCell);
				g_objGameMap.Cell2World(posTeamCell.x, posTeamCell.y, posTeamWorld.x, posTeamWorld.y);
				g_objGameMap.World2Bg(posTeamWorld.x, posTeamWorld.y, posTeamBg.x, posTeamBg.y);

				CMyPos posHeroCell, posHeroBg,  posHeroWorld;
				g_objHero.GetPos(posHeroCell);
				g_objGameMap.Cell2World(posHeroCell.x, posHeroCell.y, posHeroWorld.x, posHeroWorld.y);
				g_objGameMap.World2Bg(posHeroWorld.x, posHeroWorld.y, posHeroBg.x, posHeroBg.y);

				if (posTeamBg.x < posHeroBg.x
					&& posTeamBg.y == posHeroBg.y)
				{
					nFrame = 0;
				}
				else if (posTeamBg.x > posHeroBg.x
					&& posTeamBg.y == posHeroBg.y)
				{
					nFrame = 1;
				}
				else if (posTeamBg.x == posHeroBg.x
					&& posTeamBg.y < posHeroBg.y)
				{
					nFrame = 2;
				}
				else if (posTeamBg.x == posHeroBg.x
					&& posTeamBg.y > posHeroBg.y)
				{
					nFrame = 3;
				}
				else if (posTeamBg.x > posHeroBg.x
					&& posTeamBg.y < posHeroBg.y)
				{
					nFrame = 4;
				}
				else if (posTeamBg.x < posHeroBg.x
					&& posTeamBg.y < posHeroBg.y)
				{
					nFrame = 5;
				}
				else if (posTeamBg.x > posHeroBg.x
					&& posTeamBg.y > posHeroBg.y)
				{
					nFrame = 6;
				}
				else if (posTeamBg.x < posHeroBg.x
					&& posTeamBg.y > posHeroBg.y)
				{
					nFrame = 7;
				}
				if (nFrame != -1)
					ShowAni->Show(nFrame,posPosition.x ,
					posPosition.y );
			}
		}
	}
}

void CDlgGroup::ShowMemberName()
{
	int nYPos = 0;
	if ( m_GroupImg1.GetImageLoadState() )
	{
		nYPos = 0 ;

		int nIndex = 0 ;
		if ( m_btOwnerPos <= 0 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg1.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);
				int nXPos = CMyBitmap::GetScreenWidth () - strlen(pInfo->szName)*FontSize.iWidth;
				CMyBitmap::ShowString( nXPos,
					m_Pnt.y + nYPos + 66,
					0xffffffff,
					pInfo->szName ) ;
			}
		}
	}

	if ( m_GroupImg2.GetImageLoadState() )
	{
		nYPos += 80 ;

		int nIndex = 1 ;
		if ( m_btOwnerPos <= 1 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg2.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);
				int nXPos = CMyBitmap::GetScreenWidth () - strlen(pInfo->szName)*FontSize.iWidth;
				CMyBitmap::ShowString( nXPos,
					m_Pnt.y + nYPos + 66,
					0xffffffff,
					pInfo->szName ) ;
			}
		}
	}

	if ( m_GroupImg3.GetImageLoadState() )
	{
		nYPos += 80 ;
		int nIndex = 2 ;
		if ( m_btOwnerPos <= 2 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{

			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg3.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);
				int nXPos = CMyBitmap::GetScreenWidth () - strlen(pInfo->szName)*FontSize.iWidth;
				CMyBitmap::ShowString( nXPos,
					m_Pnt.y + nYPos + 66,
					0xffffffff,
					pInfo->szName ) ;
			}
		}
	}

	if ( m_GroupImg4.GetImageLoadState() )
	{
		nYPos += 80 ;

		int nIndex = 3 ;
		if ( m_btOwnerPos <= 3 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg4.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);
				int nXPos = CMyBitmap::GetScreenWidth () - strlen(pInfo->szName)*FontSize.iWidth;
				CMyBitmap::ShowString( nXPos,
					m_Pnt.y + nYPos + 66,
					0xffffffff,
					pInfo->szName ) ;
			}
		}
	}
}

void CDlgGroup::TeamDismiss()
{
	if ( m_uTeamMode == TEAM_MODE_LEADER && g_objHero.GetTeamMemberAmount () == 1 )
	{
		g_objHero.TeamDismiss () ;
		m_GroupBtn5.EnableWindow(false);
		CDlgGroup::EnableWindow(false);
	}
	else
	{
		g_objHero.TeamLeave () ;
		CDlgGroup::EnableWindow(false);
	}
}

OBJID CDlgGroup::GetMouseInMember()
{
	if ( m_GroupImg1.GetImageLoadState() )
	{
		int nIndex = 0 ;
		if ( m_btOwnerPos <= 0 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg1.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				return pInfo->id;
			}
		}
	}

	if ( m_GroupImg2.GetImageLoadState() )
	{
		int nIndex = 1 ;
		if ( m_btOwnerPos <= 1 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg2.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				return pInfo->id;
			}
		}
	}

	if ( m_GroupImg3.GetImageLoadState() )
	{
		int nIndex = 2 ;
		if ( m_btOwnerPos <= 2 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{

			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg3.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				return pInfo->id;
			}
		}
	}

	if ( m_GroupImg4.GetImageLoadState() )
	{
		int nIndex = 3 ;
		if ( m_btOwnerPos <= 3 )
		{
			nIndex++ ;
		}
		TeamMemberInfo *pInfo = g_objHero.GetTeamMemberInfo( nIndex ) ;
		if ( pInfo )
		{
			CPoint 	point;
			::GetCursorPos(&point);
			CRect rect;
			m_GroupImg4.GetWindowRect(rect);
			if (rect.PtInRect(point))
			{
				return pInfo->id;
			}
		}
	}
	return 0;
}

void CDlgGroup::SetFocusPlayer(int nIndex)
{
	m_uFocusPlayer = nIndex;
	m_dwFocusTime = ::TimeGet();
}

void CDlgGroup::ShowMemberMenu(BYTE btIndex)
{
	int nHeight ;
	if ( g_objHero.IsTeamLeader () )
	{
		nHeight = 0x79 ;
		m_MenuGroupInfo.m_btMode = 1 ;
	}
	else
	{
		nHeight = 0x51 ;
		m_MenuGroupInfo.m_btMode = 2 ;
	}
	if ( m_btMenuIndex == btIndex )
	{
		m_MenuGroupInfo.EnableWindow ( !m_MenuGroupInfo.m_bShow ) ;
		m_btMenuIndex = btIndex ;
		return ;
	}
	m_MenuGroupInfo.MoveWindow ( m_Pnt.x - 91, m_Pnt.y + btIndex * 64 - 64, 91, nHeight, false ) ;
	m_MenuGroupInfo.EnableWindow ( true ) ;
	m_btMenuIndex = btIndex ;
}

BYTE CDlgGroup::GetMenuIndex()
{
	return m_btMenuIndex ;
}

void CDlgGroup::OnGroupImg1DblClk()
{
	if ( m_GroupImg1.GetImageLoadState () )
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_DBLCLK, 0 ) ;
}

void CDlgGroup::OnGroupImg2DblClk()
{
	if ( m_GroupImg2.GetImageLoadState () )
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_DBLCLK, 1 ) ;
}

void CDlgGroup::OnGroupImg3DblClk()
{
	if ( m_GroupImg3.GetImageLoadState () )
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_DBLCLK, 2 ) ;
}

void CDlgGroup::OnGroupImg4DblClk()
{
	if ( m_GroupImg4.GetImageLoadState () )
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_MEMBER_DBLCLK, 3 ) ;
}

BOOL CDlgGroup::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_RBUTTONUP )
	{
		int nAmount = g_objHero.GetTeamMemberAmount () ;
		if ( nAmount > 1 )
		{
			CPoint point ;
			::GetCursorPos ( &point ) ;
			for ( int i = 0; i < nAmount; i++ )
			{
				CRect rect ;
				if ( i == 0 )
					m_GroupImg1.GetWindowRect ( rect ) ;
				else if ( i == 1 )
					m_GroupImg2.GetWindowRect ( rect ) ;
				else if ( i == 2 )
					m_GroupImg3.GetWindowRect ( rect ) ;
				else
					m_GroupImg4.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( point ) )
				{
					CRect rectDlg ;
					CDlgGroup::GetDlgRect ( rectDlg ) ;
					LPARAM lParam = MAKELONG ( m_Pnt.x - rectDlg.left + point.x, m_Pnt.y - rectDlg.top + point.y ) ;
					CDlgGroup::GetParent ()->PostMessage ( WM_RBUTTONUP, pMsg->wParam, lParam ) ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgGroup::BeforeClose()
{
	m_bHideMembers = TRUE ;
}

void CDlgGroup::AfterOpen()
{
	m_bHideMembers = FALSE ;
}

void CDlgGroup::OnGroupBtnSearch()
{
	if ( ::TimeGet () - m_dwSearchTime < 30000 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127354 ) ) ;
		return ;
	}
	m_dwSearchTime = ::TimeGet () ;
	if ( m_nSearchMode == 1 )
	{
		if ( g_objHero.IsDead () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10706 ) ) ;
			EnableWindow ( false ) ;
			return ;
		}
		if ( g_objGameMap.IsAnyLimitFlag () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127355 ) ) ;
			return ;
		}
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_TEAM_SEARCH_LEADER, 0 ) ;
	}
	else if ( m_nSearchMode == 2 )
	{
		if ( g_objHero.IsDead () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 10705 ) ) ;
			EnableWindow ( false ) ;
			return ;
		}
		if ( g_objGameMap.IsAnyLimitFlag () )
		{
			g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 127352 ) ) ;
			return ;
		}
		CDlgGroup::GetParent ()->PostMessage ( WM_MY_MESSAGE, GRP_ON_TEAM_SEARCH, 0 ) ;
	}
}
