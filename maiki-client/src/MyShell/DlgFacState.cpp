#include "stdafx.h"
#include "myshell.h"
#include "DlgFacState.h"

#include "Hero.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	FAC_ON_PRIVATE_CHAT	= 0x1D8 ;

static void FacPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, IDD_DIALOG_FACSTATE, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

CDlgFacState::CDlgFacState(CWnd* pParent )
	: CMyDialog(CDlgFacState::IDD, pParent)
{
	m_bSelf = false ;
	m_bBless = false ;
	m_strTip = "" ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
}


void CDlgFacState::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3029, m_BtnAddress);
	DDX_Control(pDX, 2551, m_BtnPrivateChat);
	DDX_Control(pDX, 1794, m_Sta1794);
	DDX_Control(pDX, 1114, m_BtnBless);
	DDX_Control(pDX, 1932, m_Sta1932);
	DDX_Control(pDX, 1931, m_Sta1931);
	DDX_Control(pDX, 1930, m_Sta1930);
	DDX_Control(pDX, 1929, m_Sta1929);
	DDX_Control(pDX, 1928, m_Sta1928);
	DDX_Control(pDX, 1927, m_Sta1927);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_STA5, m_Sta5);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_STATE_IMAFACE, m_ImgFace);
	DDX_Control(pDX, IDC_STA_SYNJOB, m_StaSynJob);
	DDX_Control(pDX, IDC_STA_PROSITION, m_StaProsition);
	DDX_Control(pDX, IDC_STA_PK, m_StaPk);
	DDX_Control(pDX, IDC_STA_NOBILITY, m_StaNobility);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
	DDX_Control(pDX, 1390, m_StaMate);
	DDX_Control(pDX, IDC_STA_LEVEL, m_StaLevel);
	DDX_Control(pDX, IDC_FACSTATE_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgFacState, CMyDialog)
	ON_BN_CLICKED(IDC_FACSTATE_BTN_CLOSE, OnFacstateBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(2551, OnBtnPrivateChat)
	ON_BN_CLICKED(3029, OnBtnAddress)
END_MESSAGE_MAP()

LRESULT CDlgFacState::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			FacPlaySound ( this, "SoundOpen" ) ;
		}
		else
		{
			FacPlaySound ( this, "SoundClose" ) ;
			m_bSelf = false ;
		}
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgFacState::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_Sta5.Init ( rect.left, rect.top, 1 ) ;
	m_StaName.Init ( rect.left, rect.top, 3, NULL, "Nsyleagmesinput" ) ;
	m_StaName.SetStaticPosType ( 0 ) ;
	m_StaMate.Init ( rect.left, rect.top, 3 ) ;
	m_StaMate.SetStaticPosType ( 0 ) ;
	m_StaProsition.Init ( rect.left, rect.top, 3 ) ;
	m_StaProsition.SetStaticPosType ( 0 ) ;
	m_StaLevel.Init ( rect.left, rect.top, 3 ) ;
	m_StaLevel.SetStaticPosType ( 0 ) ;
	m_StaNobility.Init ( rect.left, rect.top, 3 ) ;
	m_StaNobility.SetStaticPosType ( 0 ) ;
	m_StaPk.Init ( rect.left, rect.top, 3 ) ;
	m_StaPk.SetStaticPosType ( 0 ) ;
	m_StaSynJob.Init ( rect.left, rect.top, 3 ) ;
	m_StaSynJob.SetStaticPosType ( 0 ) ;
	m_StaTitle.Init ( rect.left, rect.top, 3 ) ;
	m_StaTitle.SetFontType ( 2 ) ;
	m_Sta1927.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1927.SetStaticPosType ( 0 ) ;
	m_Sta1928.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1928.SetStaticPosType ( 0 ) ;
	m_Sta1929.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1929.SetStaticPosType ( 0 ) ;
	m_Sta1930.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1930.SetStaticPosType ( 0 ) ;
	m_Sta1931.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1931.SetStaticPosType ( 0 ) ;
	m_Sta1932.Init ( rect.left, rect.top, 3 ) ;
	m_Sta1932.SetStaticPosType ( 0 ) ;

	m_ImgFace.Init(rect.left, rect.top, NULL, FACE_IMAGE, -1, "Nsyheadrim") ;
	m_BtnClose.Init ( rect.left, rect.top, "PublicBtnClose" ) ;
	m_BtnHelp.Init ( rect.left, rect.top, "PublicBtnHelp" ) ;

	m_Sta1927.SetWindowText ( GameDataSetQuery()->GetStr ( 61053 ) ) ;
	m_Sta1928.SetWindowText ( GameDataSetQuery()->GetStr ( 61054 ) ) ;
	m_Sta1929.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
	m_Sta1931.SetWindowText ( GameDataSetQuery()->GetStr ( 61056 ) ) ;
	m_Sta1930.SetWindowText ( GameDataSetQuery()->GetStr ( 61072 ) ) ;
	m_Sta1932.SetWindowText ( GameDataSetQuery()->GetStr ( 61058 ) ) ;
	m_BtnBless.Init ( rect.left, rect.top, "GodBless" ) ;
	m_bBless = false ;

	m_Sta1794.Init ( rect.left, rect.top, 3 ) ;
	m_BtnPrivateChat.Init ( rect.left, rect.top, "Privatechat" ) ;
	m_BtnAddress.Init ( rect.left, rect.top, "NsyAddressList" ) ;
	CDlgFacState::ResetInfo () ;
	m_strBg = "Nsyleagmes";

	return TRUE;
}

BOOL CDlgFacState::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
													  m_strBg.c_str (),
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 3,
							m_Pnt.x,
							m_Pnt.y ) ;
		else
			return FALSE ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaMate.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaProsition.Show( m_Pnt.x, m_Pnt.y ) ;
		m_StaLevel.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNobility.Show(m_Pnt.x,m_Pnt.y ) ;
		m_StaPk.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaSynJob.Show(m_Pnt.x, m_Pnt.y ) ;
		m_ImgFace.Show(m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAddress.IsWindowEnabled () )
			m_BtnAddress.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1927.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1928.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1929.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1931.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1930.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1932.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaNobility.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_Sta1794.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnPrivateChat.IsWindowEnabled () )
			m_BtnPrivateChat.Show ( m_Pnt.x, m_Pnt.y ) ;

		if ( m_bBless & 1 )
		{
			CRect rectBless ;
			::GetWindowRect ( m_BtnBless.m_hWnd, rectBless ) ;
			CDlgFacState::ScreenToClient ( rectBless ) ;
			POINT ptMouse ;
			::GetCursorPos ( &ptMouse ) ;

			IAni* pBlessAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "GodBless", EXIGENCE_IMMEDIATE ) ;
			if ( pBlessAni != NULL )
			{
				UINT uFrame = 0 ;
				if ( pBlessAni->GetFrameAmount () > 1 )
				{
					UINT uAmount = pBlessAni->GetFrameAmount () ;
					uFrame = TimeGet () / 100 % uAmount ;
				}
				if ( pBlessAni->GetFrame ( uFrame ) == NULL )
					return FALSE ;
				pBlessAni->Show ( uFrame, m_Pnt.x + rectBless.left, m_Pnt.y + rectBless.top ) ;
			}

			if ( m_BtnBless.IsMouseFocus () )
			{
				CMySize sizeFont ;
				CMyBitmap::GetFontSize ( sizeFont ) ;
				IAni* pMsgAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pMsgAni != NULL )
				{
					CMyBitmap* pBmp = pMsgAni->GetFrame ( 0 ) ;
					if ( pBmp != NULL )
					{
						int nHeight = pBmp->GetHeight () ;
						int nWidth = pBmp->GetWidth () ;
						RECT rectSrc = { 0, 0, nWidth, nHeight } ;
						pMsgAni->ShowEx ( 0, m_Pnt.x + rectBless.right + 10, m_Pnt.y + rectBless.bottom, &rectSrc,
										  sizeFont.iWidth * 34 + 15, sizeFont.iHeight * 6 + 10 ) ;
					}
				}
				for ( int i = 0; i < 6; i++ )
				{
					CMyBitmap::ShowString ( m_Pnt.x + rectBless.right + 20, m_Pnt.y + i * sizeFont.iHeight + rectBless.bottom + 5,
											0xffffff, GameDataSetQuery()->GetStr ( 160001 + i ) ) ;
				}
			}
		}

		m_Sta5.Show ( m_Pnt.x, m_Pnt.y ) ;
		CRect rectTip ;
		::GetWindowRect ( m_Sta5.m_hWnd, rectTip ) ;
		POINT ptCursor ;
		::GetCursorPos ( &ptCursor ) ;
		if ( ::PtInRect ( rectTip, ptCursor ) )
		{
			CDlgFacState::ScreenToClient ( rectTip ) ;
			::ShowTipText ( m_strTip.c_str (), m_Pnt.x + rectTip.left, m_Pnt.y + rectTip.top, 4, 0xFFFFFF, 0 ) ;
		}
	}
	return TRUE ;
}

void CDlgFacState::ResetInfo()
{
	if ( !m_bCreated )
		return ;
	m_Sta1928.SetWindowText ( NULL ) ;
	m_Sta1929.SetWindowText ( NULL ) ;
	m_Sta1931.SetWindowText ( NULL ) ;
	m_Sta1930.SetWindowText ( NULL ) ;
	m_Sta1932.SetWindowText ( NULL ) ;
	m_StaSynJob.SetWindowText ( NULL ) ;
	m_StaMate.SetWindowText ( NULL ) ;
	m_StaProsition.SetWindowText ( NULL ) ;
	m_StaNobility.SetWindowText ( NULL ) ;
	m_StaPk.SetWindowText ( NULL ) ;
	m_StaLevel.SetWindowText ( NULL ) ;
	m_Sta1794.SetWindowText ( NULL ) ;
	m_bBless = false ;
	m_ImgFace.RemoveImage () ;
	m_BtnPrivateChat.EnableWindow ( false ) ;
	memset ( m_szName, 0, sizeof ( m_szName ) ) ;
	m_Sta5.SetPictureID ( "" ) ;
	m_strTip = "" ;
	m_BtnAddress.EnableWindow ( false ) ;
}

void CDlgFacState::SetFacState( const char* strMemName, int nMode )
{
	CDlgFacState::ResetInfo () ;
	if ( strMemName && strlen ( strMemName ) )
	{
		m_StaName.SetWindowText ( strMemName ) ;
		if ( strcmp ( strMemName, g_objHero.GetName () ) != 0
			&& g_objHero.GetFriendByName ( strMemName, 0 ) == NULL
			&& g_objHero.GetFriendByName ( strMemName, 1 ) == NULL
			&& g_objHero.GetContactByName ( strMemName ) == NULL )
			m_BtnAddress.EnableWindow ( true ) ;
	}

	if ( nMode == 1 )
	{
		m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 129038 ) ) ;
		const BYTE* pRecord = ( const BYTE* )g_objHero.GetData14DC () ;
		if ( !pRecord )
			return ;
		m_Sta1928.SetWindowText ( GameDataSetQuery()->GetStr ( 61054 ) ) ;
		m_Sta1929.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
		m_Sta1931.SetWindowText ( GameDataSetQuery()->GetStr ( 61056 ) ) ;
		m_Sta1930.SetWindowText ( GameDataSetQuery()->GetStr ( 61072 ) ) ;
		m_Sta1932.SetWindowText ( GameDataSetQuery()->GetStr ( 61058 ) ) ;
		m_bBless = ( *( const DWORD* )( pRecord + 0x30 ) != 0 ) ;
		m_StaSynJob.SetWindowText ( g_objHero.GetRecordTitle ( *( const USHORT* )( pRecord + 0x2E ) ) ) ;
		m_StaMate.SetWindowText ( ( const char* )( pRecord + 0x10 ) ) ;
		m_StaProsition.SetWindowText ( g_objHero.GetProfessionalName ( pRecord[0x25] ) ) ;

		char szProffer[32];
		sprintf(szProffer, "%d", *( const int* )( pRecord + 0x28 ));
		m_StaNobility.SetWindowText(szProffer);

		char szMsg[64]="";
		sprintf(szMsg, "%d", *( const SHORT* )( pRecord + 0x2C ));
		m_StaPk.SetWindowText(szMsg);
		sprintf(szMsg, "%d", pRecord[0x24]);
		m_StaLevel.SetWindowText(szMsg);

		DWORD dwLook = *( const DWORD* )( pRecord + 0x20 ) ;
		m_ImgFace.InsertImage(NULL, ( dwLook / 10000 ) % 1000, dwLook % 1000, true, 0xFF);
		return ;
	}
	if ( nMode != 0 && nMode != 2 )
		return ;

	char szText[256] = { 0 } ;
	UCHAR ucType = 0 ;
	if ( nMode == 0 )
	{
		ucType = g_objHero.GetDataEBC () ;
		if ( strcmp ( g_objHero.GetName (), strMemName ) != 0 )
		{
			strcpy ( m_szName, strMemName ) ;
			m_BtnPrivateChat.EnableWindow ( true ) ;
		}
	}
	else
	{
		ucType = g_objHero.GetSynInfo6328Data37 () ;
		strcpy ( m_szName, strMemName ) ;
		m_BtnPrivateChat.EnableWindow ( true ) ;
	}
	char* pszTitleRank = CPlayer::GetRankName ( 9999, ucType ) ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 63014 ), pszTitleRank ) ;
	m_StaTitle.SetWindowText ( szText ) ;

	SynMemberInfo* pMemberInfo = g_objHero.GetReturnSynMemberInfo () ;
	if ( !pMemberInfo )
		return ;
	m_bBless = ( pMemberInfo->dwData4C != 0 ) ;
	m_Sta1928.SetWindowText ( GameDataSetQuery()->GetStr ( 61054 ) ) ;
	m_StaMate.SetWindowText ( pMemberInfo->szMate ) ;
	m_Sta1929.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
	m_StaProsition.SetWindowText ( g_objHero.GetProfessionalName ( pMemberInfo->ucProfession ) ) ;
	m_Sta1930.SetWindowText ( GameDataSetQuery()->GetStr ( 61058 ) ) ;
	char* pszRank = CPlayer::GetRankName ( pMemberInfo->usRank, ucType ) ;
	if ( pszRank )
		m_StaNobility.SetWindowText ( pszRank ) ;

	const ChawDetailInfo* pChaw = RoleDataQueryEx()->GetChawDetail ( pMemberInfo->ucNobilityRank ) ;
	if ( pChaw && pMemberInfo->ucNobilityRank > 0 )
	{
		m_Sta5.SetPictureID ( pChaw->strText[2].c_str () ) ;
		m_strTip = pChaw->strText[0] ;
	}
	else
	{
		m_Sta5.SetPictureID ( "InsigniaNoble01" ) ;
		m_strTip = GameDataSetQuery()->GetStr ( 161022 ) ;
	}

	m_Sta1931.SetWindowText ( GameDataSetQuery()->GetStr ( 160700 ) ) ;
	if ( pMemberInfo->dwData44[3] )
		sprintf ( szText, "%d", pMemberInfo->dwData44[3] ) ;
	else
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160703 ) ) ;
	m_StaPk.SetWindowText ( szText ) ;
	m_Sta1932.SetWindowText ( GameDataSetQuery()->GetStr ( 160699 ) ) ;
	if ( pMemberInfo->dwData54 )
		sprintf ( szText, "%d", pMemberInfo->dwData54 ) ;
	else
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160703 ) ) ;
	m_StaSynJob.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pMemberInfo->ucLevel ) ;
	m_StaLevel.SetWindowText ( szText ) ;

	DWORD dwLook = pMemberInfo->dwLookFace ;
	m_ImgFace.InsertImage(NULL, ( dwLook / 10000 ) % 1000, dwLook % 1000, true, 0xFF);

	if ( nMode != 0 )
		return ;
	USHORT usRank = pMemberInfo->usRank ;
	if ( usRank == 980 || usRank == 880 || usRank == 840 || usRank == 680 )
	{
		char szMoney[256] = { 0 } ;
		DWORD dwMoney = g_objHero.m_dwData6304 ;
		sprintf ( szMoney, GameDataSetQuery()->GetStr ( 160418 ),
			dwMoney / 1000000, dwMoney % 1000000 / 10000, dwMoney % 10000 / 100 ) ;
		m_Sta1794.SetWindowText ( szMoney ) ;
	}
}

void CDlgFacState::OnFacstateBtnClose()
{
	CMyDialog::EnableWindow(false);
}

void CDlgFacState::OnBtnHelp()
{
}

void CDlgFacState::OnBtnPrivateChat()
{
	CDlgFacState::GetParent ()->PostMessage ( WM_MY_MESSAGE, FAC_ON_PRIVATE_CHAT, 0 ) ;
}

void CDlgFacState::OnBtnAddress()
{
	char szName[32] = { 0 } ;
	m_StaName.GetWindowText ( szName, 32 ) ;
	g_objHero.ApplyContact ( szName ) ;
}
