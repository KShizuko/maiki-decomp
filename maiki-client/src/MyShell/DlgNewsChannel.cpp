#include "stdafx.h"
#include "myshell.h"
#include "DlgNewsChannel.h"
#include "MyShellDlg.h"

#include "GameMsg.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

CDlgNewsChannel::CDlgNewsChannel(CWnd* pParent )
	: CMyDialog(CDlgNewsChannel::IDD, pParent)
{
	CDlgNewsChannel::ResetChannel () ;
}


void CDlgNewsChannel::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3023, m_StaTitle);
	DDX_Control(pDX, 3021, m_StaAllLabel);
	DDX_Control(pDX, 3022, m_StaHideLabel);
	DDX_Control(pDX, 3020, m_ChkAll);
	DDX_Control(pDX, 3019, m_ChkHide);
	DDX_Control(pDX, 3002, m_BtnHelp);
	DDX_Control(pDX, 3018, m_BtnClose);
	DDX_Control(pDX, 2970, m_StaChannel1);
	DDX_Control(pDX, 2988, m_StaChannel2);
	DDX_Control(pDX, 2989, m_StaChannel3);
	DDX_Control(pDX, 2990, m_StaChannel4);
	DDX_Control(pDX, 2991, m_StaChannel5);
	DDX_Control(pDX, 2992, m_StaChannel6);
	DDX_Control(pDX, 2993, m_StaChannel7);
	DDX_Control(pDX, 2994, m_StaChannel8);
	DDX_Control(pDX, 2995, m_StaChannel9);
	DDX_Control(pDX, 2996, m_StaChannel10);
	DDX_Control(pDX, 2997, m_StaChannel11);
	DDX_Control(pDX, 2998, m_StaChannel12);
	DDX_Control(pDX, 2999, m_StaChannel13);
	DDX_Control(pDX, 3000, m_StaChannel14);
	DDX_Control(pDX, 3001, m_StaChannel15);
	DDX_Control(pDX, 3003, m_StaChannel16);
	DDX_Control(pDX, 3004, m_StaChannel17);
	DDX_Control(pDX, 3005, m_StaChannel18);
	DDX_Control(pDX, 3006, m_StaChannel19);
	DDX_Control(pDX, 3007, m_StaChannel20);
	DDX_Control(pDX, 3008, m_StaChannel21);
	DDX_Control(pDX, 3009, m_StaChannel22);
	DDX_Control(pDX, 3010, m_StaChannel23);
	DDX_Control(pDX, 3011, m_StaChannel24);
	DDX_Control(pDX, 3012, m_StaChannel25);
	DDX_Control(pDX, 3013, m_StaChannel26);
	DDX_Control(pDX, 3014, m_StaChannel27);
	DDX_Control(pDX, 3015, m_StaChannel28);
	DDX_Control(pDX, 3016, m_StaChannel29);
	DDX_Control(pDX, 3017, m_StaChannel30);
	DDX_Control(pDX, 2963, m_ChkChannel9);
	DDX_Control(pDX, 2962, m_ChkChannel8);
	DDX_Control(pDX, 2961, m_ChkChannel7);
	DDX_Control(pDX, 2960, m_ChkChannel6);
	DDX_Control(pDX, 2959, m_ChkChannel5);
	DDX_Control(pDX, 2958, m_ChkChannel4);
	DDX_Control(pDX, 2985, m_ChkChannel30);
	DDX_Control(pDX, 2957, m_ChkChannel3);
	DDX_Control(pDX, 2984, m_ChkChannel29);
	DDX_Control(pDX, 2983, m_ChkChannel28);
	DDX_Control(pDX, 2982, m_ChkChannel27);
	DDX_Control(pDX, 2981, m_ChkChannel26);
	DDX_Control(pDX, 2980, m_ChkChannel25);
	DDX_Control(pDX, 2979, m_ChkChannel24);
	DDX_Control(pDX, 2978, m_ChkChannel23);
	DDX_Control(pDX, 2977, m_ChkChannel22);
	DDX_Control(pDX, 2976, m_ChkChannel21);
	DDX_Control(pDX, 2975, m_ChkChannel20);
	DDX_Control(pDX, 2956, m_ChkChannel2);
	DDX_Control(pDX, 2974, m_ChkChannel19);
	DDX_Control(pDX, 2973, m_ChkChannel18);
	DDX_Control(pDX, 2972, m_ChkChannel17);
	DDX_Control(pDX, 2971, m_ChkChannel16);
	DDX_Control(pDX, 2969, m_ChkChannel15);
	DDX_Control(pDX, 2968, m_ChkChannel14);
	DDX_Control(pDX, 2967, m_ChkChannel13);
	DDX_Control(pDX, 2966, m_ChkChannel12);
	DDX_Control(pDX, 2965, m_ChkChannel11);
	DDX_Control(pDX, 2964, m_ChkChannel10);
	DDX_Control(pDX, 2955, m_ChkChannel1);
	DDX_Control(pDX, 2986, m_BtnConfirm);
	DDX_Control(pDX, 2987, m_BtnCancel);
}


BEGIN_MESSAGE_MAP(CDlgNewsChannel, CMyDialog)
	ON_BN_CLICKED(2987, OnBtnCancel)
	ON_BN_CLICKED(2986, OnBtnConfirm)
	ON_BN_CLICKED(3020, OnChkAll)
	ON_BN_CLICKED(3019, OnChkHide)
	ON_BN_CLICKED(3018, OnBtnClose)
	ON_BN_CLICKED(3002, OnBtnHelp)
END_MESSAGE_MAP()

LRESULT CDlgNewsChannel::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && wParam )
	{
		CDlgNewsChannel::LoadChecks () ;
		CDlgNewsChannel::SetChannelNames () ;
	}
	return CMyDialog::WindowProc ( message, wParam, lParam ) ;
}

BOOL CDlgNewsChannel::PreTranslateMessage(MSG* pMsg)
{
	if ( pMsg->message == WM_LBUTTONUP )
	{
		for ( int i = 0; i < 30; i++ )
		{
			if ( m_pChkChannel[i] != NULL && m_pChkChannel[i]->m_hWnd == pMsg->hwnd )
			{
				CDlgNewsChannel::OnChkChannel ( i ) ;
				break ;
			}
		}
	}
	return CMyDialog::PreTranslateMessage ( pMsg ) ;
}

void CDlgNewsChannel::OnChkChannel(int nIndex)
{
}

BOOL CDlgNewsChannel::OnInitDialog()
{
	CMyDialog::OnInitDialog();
	CRect rect ;
	this->GetDlgRect ( rect ) ;
	CDlgNewsChannel::SetCheckPointer () ;
	CDlgNewsChannel::SetStaticPointer () ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp", 0, 0, "NULL", 0 ) ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose", 0, 0, "NULL", 0 ) ;
	m_BtnCancel.Init ( rect.left, rect.top, "PublicClose", 0, 0, "NULL", 0 ) ;
	m_BtnConfirm.Init ( rect.left, rect.top, "PublicConfirm", 0, 0, "NULL", 0 ) ;
	m_ChkAll.Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SetupSash1" ) ;
	m_ChkHide.Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SetupSash1" ) ;
	m_StaAllLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaHideLabel.Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3, NULL, "NULL", 0 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	for ( int i = 0; i < 30; i++ )
	{
		m_pChkChannel[i]->Init ( rect.left, rect.top, "PublicBtnChecked", 2, "SetupSash1" ) ;
		m_pStaChannel[i]->Init ( rect.left, rect.top, 0, NULL, "NULL", 0 ) ;
		m_pStaChannel[i]->SetFontColor ( 0xC69608 ) ;
	}
	m_StaAllLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143362 ) ) ;
	m_StaHideLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 143363 ) ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 143364 ) ) ;
	m_strBg = "PetBG02" ;
	return TRUE ;
}

void CDlgNewsChannel::ResetChannel()
{
	for ( int i = 0; i < 30; i++ )
	{
		m_pChkChannel[i] = NULL ;
		m_pStaChannel[i] = NULL ;
		m_nChannel[i] = 0 ;
	}
	CDlgNewsChannel::SetShowNews ( 1 ) ;
}

void CDlgNewsChannel::OnBtnConfirm()
{
	EnableWindow ( false ) ;
	int nOldChannel[30] ;
	memcpy ( nOldChannel, m_nChannel, sizeof ( nOldChannel ) ) ;
	CDlgNewsChannel::SaveChecks () ;
	int nNewChannel[30] ;
	memcpy ( nNewChannel, m_nChannel, sizeof ( nNewChannel ) ) ;
	if ( m_bShowNews )
	{
		if ( memcmp ( nOldChannel, nNewChannel, sizeof ( nOldChannel ) ) != 0 )
			gpDlgShell->m_objNewsManager.StartLoad () ;
		g_objGameMsg.SetTopMsg ( 1 ) ;
	}
	else
	{
		gpDlgShell->m_objNewsManager.Reset () ;
		g_objGameMsg.SetTopMsg ( 0 ) ;
	}
}

void CDlgNewsChannel::SetShowNews(BOOL bShow)
{
	m_bShowNews = bShow ;
	g_objGameMsg.SetTopMsg ( bShow ) ;
}

void CDlgNewsChannel::OnChkAll()
{
	if ( m_ChkAll.GetCheckValue () )
	{
		for ( int i = 0; i < 30; i++ )
			m_pChkChannel[i]->SetCheckValue ( 1 ) ;
	}
	else
	{
		for ( int i = 0; i < 30; i++ )
			m_pChkChannel[i]->SetCheckValue ( 0 ) ;
	}
}

void CDlgNewsChannel::OnChkHide()
{
}

void CDlgNewsChannel::OnBtnCancel()
{
	EnableWindow ( false ) ;
}

void CDlgNewsChannel::OnBtnClose()
{
	CDlgNewsChannel::OnBtnCancel () ;
}

void CDlgNewsChannel::OnBtnHelp()
{
}

void CDlgNewsChannel::SetCheckPointer()
{
	CMyCheck* pChk[30] =
	{
		&m_ChkChannel1, &m_ChkChannel2, &m_ChkChannel3, &m_ChkChannel4, &m_ChkChannel5,
		&m_ChkChannel6, &m_ChkChannel7, &m_ChkChannel8, &m_ChkChannel9, &m_ChkChannel10,
		&m_ChkChannel11, &m_ChkChannel12, &m_ChkChannel13, &m_ChkChannel14, &m_ChkChannel15,
		&m_ChkChannel16, &m_ChkChannel17, &m_ChkChannel18, &m_ChkChannel19, &m_ChkChannel20,
		&m_ChkChannel21, &m_ChkChannel22, &m_ChkChannel23, &m_ChkChannel24, &m_ChkChannel25,
		&m_ChkChannel26, &m_ChkChannel27, &m_ChkChannel28, &m_ChkChannel29, &m_ChkChannel30,
	} ;
	memcpy ( m_pChkChannel, pChk, sizeof ( m_pChkChannel ) ) ;
}

void CDlgNewsChannel::SetStaticPointer()
{
	CMyStatic* pSta[30] =
	{
		&m_StaChannel1, &m_StaChannel2, &m_StaChannel3, &m_StaChannel4, &m_StaChannel5,
		&m_StaChannel6, &m_StaChannel7, &m_StaChannel8, &m_StaChannel9, &m_StaChannel10,
		&m_StaChannel11, &m_StaChannel12, &m_StaChannel13, &m_StaChannel14, &m_StaChannel15,
		&m_StaChannel16, &m_StaChannel17, &m_StaChannel18, &m_StaChannel19, &m_StaChannel20,
		&m_StaChannel21, &m_StaChannel22, &m_StaChannel23, &m_StaChannel24, &m_StaChannel25,
		&m_StaChannel26, &m_StaChannel27, &m_StaChannel28, &m_StaChannel29, &m_StaChannel30,
	} ;
	memcpy ( m_pStaChannel, pSta, sizeof ( m_pStaChannel ) ) ;
}

void CDlgNewsChannel::LoadChecks()
{
	for ( int i = 0; i < 30; i++ )
		m_pChkChannel[i]->SetCheckValue ( ( BYTE )m_nChannel[i] ) ;
	m_ChkHide.SetCheckValue ( m_bShowNews == 0 ) ;
}

void CDlgNewsChannel::SaveChecks()
{
	for ( int i = 0; i < 30; i++ )
		m_nChannel[i] = m_pChkChannel[i]->GetCheckValue () ;
	m_bShowNews = !m_ChkHide.GetCheckValue () ;
}

void CDlgNewsChannel::SetChannelNames()
{
	NewsChannelData* pData = RoleDataQueryEx ()->GetNewsChannel () ;
	int nAmount = pData->setChannel.size () ;
	CMyStatic** ppSta = &m_pStaChannel[0] ;
	CMyCheck** ppChk = &m_pChkChannel[0] ;
	for ( int i = 0; i < nAmount; i++ )
	{
		if ( ppSta[i] == NULL )
			break ;
		ppSta[i]->SetWindowText ( pData->setChannel[i].strName.c_str () ) ;
		ppSta[i]->EnableWindow ( true ) ;
		ppChk[i]->EnableWindow ( true ) ;
	}
	for ( int j = nAmount; j < 30; j++ )
	{
		if ( m_pStaChannel[j] == NULL )
			break ;
		m_pStaChannel[j]->SetWindowText ( "" ) ;
		m_pStaChannel[j]->EnableWindow ( false ) ;
		m_pChkChannel[j]->EnableWindow ( false ) ;
	}
}

int CDlgNewsChannel::GetChannel(UINT uIndex)
{
	if ( uIndex < 30 )
		return m_nChannel[uIndex] ;
	return 0 ;
}

void CDlgNewsChannel::SetChannel(int nIndex, int nValue)
{
	if ( nIndex >= 0 && nIndex < 30 )
		m_nChannel[nIndex] = nValue ;
}

BOOL CDlgNewsChannel::IsAnyChannel()
{
	for ( int i = 0; i < 30; i++ )
	{
		if ( m_nChannel[i] != 0 )
			return 1 ;
	}
	return 0 ;
}

BOOL CDlgNewsChannel::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnCancel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnConfirm.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_ChkHide.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaAllLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaHideLabel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0; i < 30; i++ )
		{
			if ( m_pChkChannel[i]->IsWindowEnabled () )
				m_pChkChannel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pStaChannel[i]->IsWindowEnabled () )
				m_pStaChannel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
	}
	return true ;
}
