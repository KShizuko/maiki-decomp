#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleCreate.h"

#include "3DRoleData.h"
#include "ND_Bitmap.h"
#include "DlgRoleRegist.h"
#include <new>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#ifdef _SOUND_DISABLE
	#define DXPlaySound
#endif

const int	RCR_SCENE_WIDTH		= 0xA33 ;
const int	RCR_ON_CANCEL		= 1 ;
const int	RCR_ON_RETURN		= 7 ;

CDlgRoleCreate::CDlgRoleCreate(CWnd* pParent )
	: CMyDialog(CDlgRoleCreate::IDD, pParent)
{
	m_nMoveDir = 0 ;
	m_dwMoveTime = ::GetTickCount () ;
	m_nPosX = 0 ;
	m_nStartX = 0 ;
	m_nMoveRate = 60 ;
	m_nFocusRole = 0 ;
	m_nSelRole = 0 ;
	m_bRoleOver = false ;
	m_dwRoleTime = ::GetTickCount () ;
	m_bShow = false ;
	m_dwSceneTime = 0 ;
	m_pDlgRoleRegist = NULL ;
	m_uMusicIndex = 0 ;
	m_nPlayTimes = 0 ;
	m_nRepeat = 0 ;
}


void CDlgRoleCreate::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1112, m_RoleCreateReturnBtn);
	DDX_Control(pDX, 2032, m_BtnWarriorMale);
	DDX_Control(pDX, 1109, m_BtnWarriorFemale);
	DDX_Control(pDX, 2030, m_BtnMagicMale);
	DDX_Control(pDX, 1110, m_BtnFormaMale);
	DDX_Control(pDX, 1111, m_BtnFormaFemale);
	DDX_Control(pDX, 2031, m_BtnMagicFemale);
}

BEGIN_MESSAGE_MAP(CDlgRoleCreate, CMyDialog)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(2030, OnBtnMagicMale)
	ON_BN_CLICKED(2031, OnBtnMagicFemale)
	ON_BN_CLICKED(2032, OnBtnWarriorMale)
	ON_BN_CLICKED(1109, OnBtnWarriorFemale)
	ON_BN_CLICKED(1110, OnBtnFormaMale)
	ON_BN_CLICKED(1111, OnBtnFormaFemale)
	ON_BN_CLICKED(1112, OnRolecreateBtnReturn)
	ON_WM_DESTROY()
END_MESSAGE_MAP()

LRESULT CDlgRoleCreate::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		m_bShow = wParam ;
		if ( wParam )
		{
			CMyBitmap::GameCameraCreate () ;
			CMySize sizeScr = { CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight () } ;
			CMyBitmap::GameCameraBuild ( sizeScr ) ;
			float fX = CMyBitmap::GetScreenWidth () * 0.5f ;
			float fY = CMyBitmap::GetScreenHeight () * 0.5f ;
			CMyBitmap::GameCameraSet ( fX, fY, -1000.0f, 3 ) ;
			if ( m_pDlgRoleRegist == NULL )
			{
#pragma push_macro("new")
#undef new
				m_pDlgRoleRegist = ::new ( std::nothrow ) CDlgRoleRegist ( NULL ) ;
#pragma pop_macro("new")
				m_pDlgRoleRegist->Register ( CDlgRoleRegist::IDD, CWnd::FromHandle ( ::GetParent ( CWnd::FromHandle ( ::GetParent ( m_hWnd ) )->m_hWnd ) ), 0, 0 ) ;
				m_pDlgRoleRegist->ShowWindow ( SW_HIDE ) ;
			}
			CDlgRoleCreate::ReInit () ;
		}
		else
		{
			if ( m_pDlgRoleRegist )
				delete m_pDlgRoleRegist ;
			m_pDlgRoleRegist = NULL ;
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
			RoleDataQuery()->PlaySound ( g_objFontScale.GetString ( this, CDlgRoleCreate::IDD, "SoundClose" ), 0, 0, 0, 0, 100 ) ;
			::PostCmd ( RCR_ON_CANCEL, 0 ) ;
			return true ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgRoleCreate::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CMyDialog::AddKeyDlg ( this ) ;

	CRect rect ;
	m_BtnMagicMale.GetWindowRect ( rect ) ;
	m_BtnMagicMale.MoveWindow ( 1420, 190, 130, 460 ) ;
	m_BtnMagicFemale.GetWindowRect ( rect ) ;
	m_BtnMagicFemale.MoveWindow ( 480, 190, 160, 430 ) ;
	m_BtnFormaFemale.GetWindowRect ( rect ) ;
	m_BtnFormaFemale.MoveWindow ( 1750, 210, 110, 350 ) ;
	m_BtnFormaMale.GetWindowRect ( rect ) ;
	m_BtnFormaMale.MoveWindow ( 1120, 280, 160, 190 ) ;
	m_BtnWarriorFemale.GetWindowRect ( rect ) ;
	m_BtnWarriorFemale.MoveWindow ( 800, 130, 220, 519 ) ;
	m_BtnWarriorMale.GetWindowRect ( rect ) ;
	m_BtnWarriorMale.MoveWindow ( 1980, 180, 290, 680 ) ;

	CDlgRoleCreate::GetDlgRect ( rect ) ;
	m_BtnMagicMale.Init ( rect.left, rect.top, "" ) ;
	m_BtnMagicFemale.Init ( rect.left, rect.top, "" ) ;
	m_BtnFormaFemale.Init ( rect.left, rect.top, "" ) ;
	m_BtnFormaMale.Init ( rect.left, rect.top, "" ) ;
	m_BtnWarriorFemale.Init ( rect.left, rect.top, "" ) ;
	m_BtnWarriorMale.Init ( rect.left, rect.top, "" ) ;
	m_RoleCreateReturnBtn.Init ( rect.left, rect.top, "RoleReturn" ) ;

	m_RoleCreateReturnBtn.GetWindowRect ( m_rcReturn ) ;
	int nWidth = m_rcReturn.Width () ;
	int nHeight = m_rcReturn.Height () ;
	m_rcReturn.left -= rect.left ;
	m_rcReturn.right = m_rcReturn.left + nWidth ;
	m_rcReturn.top -= rect.top ;
	m_rcReturn.bottom = m_rcReturn.top + nHeight ;

	int nPosX = ( RCR_SCENE_WIDTH - CMyBitmap::GetScreenWidth () ) / 2 ;
	m_RoleCreateReturnBtn.MoveWindow ( m_rcReturn.left + nPosX, m_rcReturn.top, m_rcReturn.Width (), m_rcReturn.Height (), false ) ;
	MoveWindow ( -nPosX, 0, RCR_SCENE_WIDTH, CMyBitmap::GetScreenHeight (), false ) ;
	m_nPosX = nPosX ;
	m_nStartX = nPosX ;

	int nAmount = ::GetPrivateProfileInt ( "RoleCreateMusic", "MusicAmount", 0, "ini/GameSetup.Ini" ) ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		char szKey[64] ;
		sprintf ( szKey, "MusicFile%d", i ) ;
		char szFile[260] ;
		::GetPrivateProfileString ( "RoleCreateMusic", szKey, "", szFile, 260, "ini/GameSetup.Ini" ) ;
		m_setMusic.push_back ( szFile ) ;
	}
	m_nPlayCount = ::GetPrivateProfileInt ( "RoleCreateMusic", "PlayCount", 0, "ini/GameSetup.Ini" ) ;
	m_dwSpaceTime = ::GetPrivateProfileInt ( "RoleCreateMusic", "SpaceTime", 5000, "ini/GameSetup.Ini" ) ;
	m_nRepeat = ::GetPrivateProfileInt ( "RoleCreateMusic", "Repeat", 1, "ini/GameSetup.Ini" ) ;
	m_nSoundVolume = ::GetPrivateProfileInt ( "RoleCreateMusic", "SoundVolume", 100, "ini/GameSetup.Ini" ) ;
	m_nMusicVolume = ::GetPrivateProfileInt ( "RoleCreateMusic", "MusicVolume", 100, "ini/GameSetup.Ini" ) ;
	if ( m_nRepeat == 1 )
		m_nRepeat = -1 ;
	m_dwMusicTime = ::GetTickCount () ;
	m_nMoveRate = ::GetPrivateProfileInt ( "RoleCreate", "MoveRate", 600, "ini/GameSetup.Ini" ) ;

	return TRUE;
}

BOOL CDlgRoleCreate::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;

	if ( m_nSelRole == 0 )
		m_nPosX = (int)( ::GetTickCount () - m_dwMoveTime ) * m_nMoveRate * m_nMoveDir / 1000 + m_nStartX ;
	if ( m_nPosX < 0 )
		m_nPosX = 0 ;
	if ( CMyBitmap::GetScreenWidth () + m_nPosX > RCR_SCENE_WIDTH )
		m_nPosX = RCR_SCENE_WIDTH - CMyBitmap::GetScreenWidth () ;
	CMyBitmap::GetScreenWidth () ;
	CMyBitmap::GetScreenHeight () ;
	CMyBitmap::GetScreenWidth () ;
	if ( m_nMoveDir != 0 )
	{
		MoveWindow ( -m_nPosX, 0, RCR_SCENE_WIDTH, CMyBitmap::GetScreenHeight (), false ) ;
		m_RoleCreateReturnBtn.MoveWindow ( m_rcReturn.left + m_nPosX, m_rcReturn.top, m_rcReturn.Width (), m_rcReturn.Height (), false ) ;
	}

	CDlgRoleCreate::ShowPosAni ( "CreateRoleScene", 0, false, false ) ;
	CDlgRoleCreate::ShowRole () ;

	if ( m_bRoleOver )
	{
		if ( m_dwSceneTime == 0 )
			m_dwSceneTime = ::GetTickCount () ;
		int nScene = ::GetTickCount () - m_dwSceneTime ;
		if ( nScene > CMyBitmap::GetScreenHeight () + 200
			 && m_pDlgRoleRegist
			 && !m_pDlgRoleRegist->IsWindowVisible () )
		{
			DXCloseAllMedia () ;
			m_pDlgRoleRegist->ShowWindow ( SW_SHOWNORMAL ) ;
			m_pDlgRoleRegist->SetRoleType ( m_nSelRole ) ;
		}
		if ( nScene > CMyBitmap::GetScreenHeight () )
			nScene = CMyBitmap::GetScreenHeight () ;

		IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, "BlackScene", EXIGENCE_IMMEDIATE, 30*1000 ) ;
		if ( pAni )
		{
			CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
			if ( pBmp )
			{
				RECT rect = { 0, 0, pBmp->GetWidth (), pBmp->GetHeight () } ;
				pBmp->ShowEx ( 0, CMyBitmap::GetScreenHeight () - nScene, &rect, CMyBitmap::GetScreenWidth (), CMyBitmap::GetScreenHeight (), 0, 0, 0 ) ;
			}
		}
	}

	if ( m_nSelRole > 0 )
	{
		if ( m_RoleCreateReturnBtn.IsWindowEnabled () )
			m_RoleCreateReturnBtn.EnableWindow ( false ) ;
	}
	else if ( !m_RoleCreateReturnBtn.IsWindowEnabled () )
		m_RoleCreateReturnBtn.EnableWindow ( true ) ;
	if ( m_RoleCreateReturnBtn.IsWindowEnabled () )
		m_RoleCreateReturnBtn.Show ( m_Pnt.x, m_Pnt.y ) ;

	if ( m_setMusic.size () > 0
		 && m_pDlgRoleRegist
		 && !m_pDlgRoleRegist->IsWindowVisible () )
	{
		if ( m_uMusicIndex == 0 )
		{
			DXCloseAllMedia () ;
			m_dwMusicTime = ::GetTickCount () ;
			m_uMusicIndex = 1 ;
			m_nPlayTimes = 0 ;
			DXPlayMedia ( ( char* )m_setMusic[0].c_str (), m_nRepeat ) ;
		}
		if ( m_nPlayCount == 0 || m_nPlayTimes < m_nPlayCount )
		{
			if ( ::GetTickCount () - m_dwMusicTime >= m_dwSpaceTime )
			{
				std::string strMusic = m_setMusic[m_uMusicIndex - 1] ;
				m_uMusicIndex ++ ;
				if ( m_uMusicIndex > m_setMusic.size () )
				{
					m_uMusicIndex = 1 ;
					m_nPlayTimes ++ ;
				}
				if ( strMusic != m_setMusic[m_uMusicIndex - 1] || m_nRepeat != -1 )
				{
					DXCloseAllMedia () ;
					DXPlayMedia ( ( char* )m_setMusic[m_uMusicIndex - 1].c_str (), m_nRepeat ) ;
					m_dwMusicTime = ::GetTickCount () ;
				}
			}
		}
	}
	DXSetMusicVolume ( m_nMusicVolume ) ;
	DXSetSoundVolume ( m_nSoundVolume ) ;
	return true ;
}

void CDlgRoleCreate::OnMouseMove(UINT nFlags, CPoint point)
{
	int nMoveDir ;
	if ( point.x - m_nPosX > CMyBitmap::GetScreenWidth () * 3 / 4 )
		nMoveDir = 1 ;
	else if ( point.x - m_nPosX < CMyBitmap::GetScreenWidth () / 4 )
		nMoveDir = -1 ;
	else
	{
		m_nStartX = m_nPosX ;
		m_nMoveDir = 0 ;
		CMyDialog::OnMouseMove(nFlags, point);
		return ;
	}
	if ( m_nMoveDir != nMoveDir )
	{
		m_nMoveDir = nMoveDir ;
		m_nStartX = m_nPosX ;
		m_dwMoveTime = ::GetTickCount () ;
	}

	CMyDialog::OnMouseMove(nFlags, point);
}

BOOL CDlgRoleCreate::ShowPosAni(const char* pszTitle, int nFrame, BOOL bLoop, BOOL bNoShow)
{
	int nAmount = RoleDataQuery()->GetPosAniAmount ( pszTitle ) ;
	if ( nAmount == 0 )
		return true ;

	BOOL bEnd = false ;
	int nPosX = 0, nPosY = 0 ;
	for ( int i = 0 ; i < nAmount ; i++ )
	{
		char szAni[256] ;
		if ( !RoleDataQuery()->GetPosAniInfo ( pszTitle, i, szAni, &nPosX, &nPosY ) )
			continue ;
		IAni* pAni = GameDataSetQuery()->GetDataAni ( g_strControlAni, szAni, EXIGENCE_IMMEDIATE, 30*1000 ) ;
		if ( pAni == NULL || bNoShow )
			continue ;
		if ( !bLoop )
		{
			int nFrameAmount = pAni->GetFrameAmount () ;
			if ( nFrame >= nFrameAmount )
			{
				nFrame = nFrameAmount - 1 ;
				bEnd = true ;
			}
		}
		pAni->Show ( nFrame, nPosX - m_nPosX, nPosY, 0, 0 ) ;
	}
	return bEnd ;
}

void CDlgRoleCreate::ShowRole()
{
	static DWORD s_dwFocusTime = ::GetTickCount () ;

	if ( m_nMoveDir == 0
		 && m_pDlgRoleRegist
		 && !m_pDlgRoleRegist->IsWindowVisible ()
		 && m_nSelRole == 0 )
	{
		BOOL bFocus = false ;
		if ( m_BtnMagicMale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 1 )
			{
				m_nFocusRole = 1 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/MagicMale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnMagicMale.AddEffect ( "interface072", true ) ;
		}
		else
		{
			m_BtnMagicMale.m_objEffect.Clear () ;
			DXCloseSound ( "Sound/MagicMale.wav", 0, 0 ) ;
		}
		if ( m_BtnMagicFemale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 2 )
			{
				m_nFocusRole = 2 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/MagicFemale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnMagicFemale.AddEffect ( "interface077", true ) ;
		}
		else
		{
			DXCloseSound ( "Sound/MagicFemale.wav", 0, 0 ) ;
			m_BtnMagicFemale.m_objEffect.Clear () ;
		}
		if ( m_BtnFormaMale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 3 )
			{
				m_nFocusRole = 3 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/FormaMale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnFormaMale.AddEffect ( "interface073", true ) ;
			m_BtnFormaMale.AddEffect ( "interface074", true ) ;
			m_BtnFormaMale.AddEffect ( "interface075", true ) ;
		}
		else
		{
			m_BtnFormaMale.m_objEffect.Clear () ;
			DXCloseSound ( "Sound/FormaMale.wav", 0, 0 ) ;
		}
		if ( m_BtnFormaFemale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 4 )
			{
				m_nFocusRole = 4 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/FormaFemale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnFormaFemale.AddEffect ( "interface078", true ) ;
		}
		else
		{
			m_BtnFormaFemale.m_objEffect.Clear () ;
			DXCloseSound ( "Sound/FormaFemale.wav", 0, 0 ) ;
		}
		if ( m_BtnWarriorFemale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 5 )
			{
				m_nFocusRole = 5 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/WarrierFemale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnWarriorFemale.AddEffect ( "interface079", true ) ;
		}
		else
		{
			m_BtnWarriorFemale.m_objEffect.Clear () ;
			DXCloseSound ( "Sound/WarrierFemale.wav", 0, 0 ) ;
		}
		if ( m_BtnWarriorMale.IsMouseFocus () )
		{
			bFocus = true ;
			if ( m_nFocusRole != 6 )
			{
				m_nFocusRole = 6 ;
				s_dwFocusTime = ::GetTickCount () ;
				RoleDataQuery()->PlaySound ( "Sound/WarrierMale.wav", 0, 0, 0, -1, 100 ) ;
			}
			m_BtnWarriorMale.AddEffect ( "interface076", true ) ;
		}
		else
		{
			DXCloseSound ( "Sound/WarrierMale.wav", 0, 0 ) ;
			m_BtnWarriorMale.m_objEffect.Clear () ;
		}
		if ( !bFocus )
		{
			m_nFocusRole = 0 ;
			s_dwFocusTime = ::GetTickCount () ;
		}
	}
	else
	{
		m_nFocusRole = 0 ;
		s_dwFocusTime = ::GetTickCount () ;
		DXCloseSound ( "Sound/MagicMale.wav", 0, 0 ) ;
		DXCloseSound ( "Sound/MagicFemale.wav", 0, 0 ) ;
		DXCloseSound ( "Sound/FormaMale.wav", 0, 0 ) ;
		DXCloseSound ( "Sound/FormaFemale.wav", 0, 0 ) ;
		DXCloseSound ( "Sound/WarrierFemale.wav", 0, 0 ) ;
		DXCloseSound ( "Sound/WarrierMale.wav", 0, 0 ) ;
		m_BtnMagicMale.m_objEffect.Clear () ;
		m_BtnMagicFemale.m_objEffect.Clear () ;
		m_BtnFormaMale.m_objEffect.Clear () ;
		m_BtnFormaFemale.m_objEffect.Clear () ;
		m_BtnWarriorFemale.m_objEffect.Clear () ;
		m_BtnWarriorMale.m_objEffect.Clear () ;
	}

	DWORD dwFrame = ( ::GetTickCount () - m_dwRoleTime ) / 100 ;
	if ( m_nSelRole == 5 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "FormaMaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "FormaMale", 0, false, false ) ;
		m_BtnFormaMale.ShowEffect ( m_nPosX, 0 ) ;
	}
	if ( m_nSelRole == 6 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "FormaFemaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "FormaFemale", 0, false, false ) ;
		m_BtnFormaFemale.ShowEffect ( m_nPosX, 0 ) ;
	}
	if ( m_nSelRole == 1 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "MagicMaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "MagicMale", 0, false, false ) ;
		m_BtnMagicMale.ShowEffect ( m_nPosX, 0 ) ;
	}
	if ( m_nSelRole == 2 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "MagicFemaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "MagicFemale", 0, false, false ) ;
		m_BtnMagicFemale.ShowEffect ( m_nPosX, 0 ) ;
	}
	if ( m_nSelRole == 3 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "WarrierMaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "WarrierMale", 0, false, false ) ;
		m_BtnWarriorMale.ShowEffect ( m_nPosX, 0 ) ;
	}
	if ( m_nSelRole == 4 )
		m_bRoleOver = CDlgRoleCreate::ShowPosAni ( "WarrierFemaleDisppear", dwFrame, false, false ) ;
	else
	{
		CDlgRoleCreate::ShowPosAni ( "WarrierFemale", 0, false, false ) ;
		m_BtnWarriorFemale.ShowEffect ( m_nPosX, 0 ) ;
	}

	if ( m_nFocusRole > 0 && m_nSelRole == 0 )
	{
		DWORD dwFocus = ( ::GetTickCount () - s_dwFocusTime ) / 100 ;
		char szAni[256] = "" ;
		switch ( m_nFocusRole )
		{
		case 1:
			strcpy ( szAni, "MagicMaleProfessinal" ) ;
			break ;
		case 2:
			strcpy ( szAni, "MagicFemaleProfessinal" ) ;
			break ;
		case 3:
			strcpy ( szAni, "FormaMaleProfessinal" ) ;
			break ;
		case 4:
			strcpy ( szAni, "FormaFemaleProfessinal" ) ;
			break ;
		case 5:
			strcpy ( szAni, "WarrierFemaleProfessinal" ) ;
			break ;
		case 6:
			strcpy ( szAni, "WarrierMaleProfessinal" ) ;
			break ;
		}
		CDlgRoleCreate::ShowPosAni ( szAni, dwFocus, false, false ) ;
	}
}

void CDlgRoleCreate::OnBtnMagicMale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 1 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnBtnMagicFemale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 2 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnBtnWarriorMale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 3 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnBtnWarriorFemale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 4 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnBtnFormaMale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 5 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnBtnFormaFemale()
{
	if ( m_nSelRole <= 0 )
	{
		m_nSelRole = 6 ;
		m_bRoleOver = false ;
		m_dwRoleTime = ::GetTickCount () ;
	}
}

void CDlgRoleCreate::OnRolecreateBtnReturn()
{
	CDlgRoleCreate::GetParent ()->PostMessage ( WM_MY_MESSAGE, RCR_ON_RETURN, 0 ) ;
	DXCloseAllMedia () ;
	this->EnableWindow ( false ) ;
}

void CDlgRoleCreate::ResetPos()
{
	if ( !m_bCreated )
		return ;
	int nPosX = ( RCR_SCENE_WIDTH - CMyBitmap::GetScreenWidth () ) / 2 ;
	m_RoleCreateReturnBtn.MoveWindow ( m_rcReturn.left + nPosX, m_rcReturn.top, m_rcReturn.Width (), m_rcReturn.Height (), false ) ;
	MoveWindow ( -nPosX, 0, RCR_SCENE_WIDTH, CMyBitmap::GetScreenHeight (), false ) ;
	m_nPosX = nPosX ;
	m_nStartX = nPosX ;
}

void CDlgRoleCreate::ReInit()
{
	m_nFocusRole = 0 ;
	m_nSelRole = 0 ;
	m_bRoleOver = false ;
	m_dwSceneTime = 0 ;
	m_uMusicIndex = 0 ;
	m_dwMusicTime = ::GetTickCount () ;
	if ( m_setMusic.size () > 0 && m_uMusicIndex == 0 )
	{
		DXCloseAllMedia () ;
		m_dwMusicTime = ::GetTickCount () ;
		m_uMusicIndex = 1 ;
		m_nPlayTimes = 0 ;
		DXPlayMedia ( ( char* )m_setMusic[0].c_str (), m_nRepeat ) ;
	}
}

void CDlgRoleCreate::OnDestroy()
{
	if ( m_pDlgRoleRegist )
		delete m_pDlgRoleRegist ;
	m_pDlgRoleRegist = NULL ;
	CMyDialog::OnDestroy();
}

BOOL CDlgRoleCreate::IsCaptureKey()
{
	if ( m_bShow && IsWindowEnabled () )
		return true ;
	return false ;
}
