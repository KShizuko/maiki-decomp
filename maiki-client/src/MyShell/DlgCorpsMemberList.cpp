#include "stdafx.h"
#include "myshell.h"
#include "DlgCorpsMemberList.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "Player.h"
#include "GameMsg.h"
#include "Instruct.h"
#include "SynPrompt.h"
#include "MyGameDataImp.h"
#include "3DRoleData.h"
#include "BaseFunc.h"

#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	CML_ON_MEMBER_EXPEL		= 0x37 ;
const int	CML_ON_MEMBER_UNPOST	= 0x18F ;
const int	CML_ON_MEMBER_SELECT	= 0x196 ;
const int	CML_ON_MEMBER_APPOINT	= 0x1B3 ;
const int	CML_ON_UNPOST_SELF		= 0x1F9 ;
const int	CML_ON_RETURN			= 0x224 ;
const int	CML_ON_MEMBER_NAME		= 0x14F ;

static DWORD	s_dwFlashCount = 0 ;

CDlgCorpsMemberList::CDlgCorpsMemberList(CWnd* pParent )
	: CMyDialog(CDlgCorpsMemberList::IDD, pParent)
{
	m_wRank = 0 ;
	m_nFirst = 0 ;
	m_idMember = 0 ;
	m_nSel = -1 ;
	m_nMode = -1 ;
	m_nUnpostMode = -1 ;
	m_strTargetName = "" ;
	m_strSelName = "" ;
	m_pImgMark[0] = &m_ImgMark1 ;
	m_pImgMark[1] = &m_ImgMark2 ;
	m_pImgMark[2] = &m_ImgMark3 ;
	m_pImgMark[3] = &m_ImgMark4 ;
	m_pImgMark[4] = &m_ImgMark5 ;
	m_pImgMark[5] = &m_ImgMark6 ;
	m_pImgMark[6] = &m_ImgMark7 ;
	m_pImgMark[7] = &m_ImgMark8 ;
	m_nType = -1 ;
}


void CDlgCorpsMemberList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2235, m_BtnReturn);
	DDX_Control(pDX, 3060, m_ImgMark8);
	DDX_Control(pDX, 3059, m_ImgMark7);
	DDX_Control(pDX, 3058, m_ImgMark6);
	DDX_Control(pDX, 3057, m_ImgMark5);
	DDX_Control(pDX, 3056, m_ImgMark4);
	DDX_Control(pDX, 3055, m_ImgMark3);
	DDX_Control(pDX, 3054, m_ImgMark2);
	DDX_Control(pDX, 3053, m_ImgMark1);
	DDX_Control(pDX, 1180, m_BtnClose);
	DDX_Control(pDX, 2332, m_StaPage);
	DDX_Control(pDX, 2411, m_BtnRight);
	DDX_Control(pDX, 2410, m_BtnLeft);
	DDX_Control(pDX, 2536, m_StaTitle);
	DDX_Control(pDX, 2539, m_StaRankName);
	DDX_Control(pDX, 2537, m_StaName);
	DDX_Control(pDX, 2538, m_StaLev);
	DDX_Control(pDX, 1620, m_LstMember);
	DDX_Control(pDX, 2541, m_BtnExpel);
	DDX_Control(pDX, 2507, m_BtnUnpost);
	DDX_Control(pDX, 1721, m_BtnDemise);
	DDX_Control(pDX, 1725, m_BtnTenure);
	DDX_Control(pDX, 1723, m_BtnAppoint);
}


BEGIN_MESSAGE_MAP(CDlgCorpsMemberList, CMyDialog)
	ON_BN_CLICKED(1723, OnBtnAppoint)
	ON_BN_CLICKED(1725, OnBtnTenure)
	ON_BN_CLICKED(1721, OnBtnDemise)
	ON_BN_CLICKED(2507, OnBtnUnpost)
	ON_BN_CLICKED(2541, OnBtnExpel)
	ON_BN_CLICKED(2411, OnBtnRight)
	ON_BN_CLICKED(2410, OnBtnLeft)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(2235, OnBtnReturn)
END_MESSAGE_MAP()

BOOL CDlgCorpsMemberList::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni == NULL )
			return false ;
		pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;

		m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaRankName.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaLev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_LstMember.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_StaPage.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnLeft.IsWindowEnabled () )
			m_BtnLeft.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnRight.IsWindowEnabled () )
			m_BtnRight.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnDemise.IsWindowEnabled () )
			m_BtnDemise.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnExpel.IsWindowEnabled () )
			m_BtnExpel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnAppoint.IsWindowEnabled () )
			m_BtnAppoint.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnUnpost.IsWindowEnabled () )
			m_BtnUnpost.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnTenure.IsWindowEnabled () )
			m_BtnTenure.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnReturn.Show ( m_Pnt.x, m_Pnt.y ) ;
		for ( int i = 0 ; i < 8 ; i++ )
		{
			if ( m_pImgMark[i]->IsWindowEnabled () )
				m_pImgMark[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		if ( m_DlgFacState.m_bShow )
			m_DlgFacState.Show () ;
		this->ShowFlash () ;
		this->ShowTip () ;
	}
	return true ;
}

BOOL CDlgCorpsMemberList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaName.Init(rect.left, rect.top, 3);
	m_StaRankName.Init(rect.left, rect.top, 3);
	m_StaLev.Init(rect.left, rect.top, 3);

	m_LstMember.Init(rect.left, rect.top, NULL, 2);
	m_LstMember.SetListLine(3);
	m_LstMember.SetParentCob(this);
	char szCol1[256] = "";
	char szCol2[256] = "";
	char szCol3[256] = "";
	strcpy(szCol1, GameDataSetQuery()->GetStr(160669));
	strcpy(szCol2, GameDataSetQuery()->GetStr(160670));
	strcpy(szCol3, GameDataSetQuery()->GetStr(160671));
	m_LstMember.SetColumn(atoi(szCol1), atoi(szCol2), atoi(szCol3), 30);

	m_BtnDemise.Init(rect.left, rect.top, "ss", 0, 0, "NULL", 2);
	m_BtnExpel.Init(rect.left, rect.top, "nexpel", 0, 0, "NULL", 2);
	m_BtnAppoint.Init(rect.left, rect.top, "cf", 0, 0, "NULL", 2);
	m_BtnUnpost.Init(rect.left, rect.top, "unpost", 0, 0, "NULL", 2);
	m_BtnTenure.Init(rect.left, rect.top, "tenure", 0, 0, "NULL", 2);
	m_BtnLeft.Init(rect.left, rect.top, "CorpsTurnLeft");
	m_BtnRight.Init(rect.left, rect.top, "CorpsTurnRight");
	m_StaPage.Init(rect.left, rect.top);
	m_BtnClose.Init(rect.left, rect.top, "CorpsClose");

	m_DlgFacState.Register ( 257, GetParent (), 2, 0 ) ;
	CRect rcState ;
	m_DlgFacState.GetDlgRect ( rcState ) ;
	m_DlgFacState.SetDlgPos ( rect.left - rcState.Width () - 100, rect.top, rcState.Width (), rcState.Height () ) ;
	m_DlgFacState.ShowWindow ( SW_SHOW ) ;
	m_DlgFacState.EnableWindow ( false ) ;

	for ( int i = 0 ; i < 8 ; i++ )
		m_pImgMark[i]->Init ( rect.left, rect.top, "AutoAttach" ) ;
	m_BtnReturn.Init(rect.left, rect.top, "NSreturn");
	this->ResetList () ;
	m_strBg = "elderlist" ;
	return TRUE;
}

void CDlgCorpsMemberList::ResetList()
{
	if ( m_bCreated )
	{
		::SendMessage ( m_LstMember.m_hWnd, LB_RESETCONTENT, 0, 0 ) ;
		m_BtnLeft.EnableWindow ( false ) ;
		m_BtnRight.EnableWindow ( false ) ;
		this->DisableButtons () ;
		m_StaPage.SetWindowText ( NULL ) ;
		m_StaTitle.SetWindowText ( NULL ) ;
		m_nSel = -1 ;
		for ( int i = 0 ; i < 8 ; i++ )
			m_pImgMark[i]->EnableWindow ( false ) ;
	}
}

void CDlgCorpsMemberList::ShowMemberList(int nType)
{
	this->ResetList () ;
	UCHAR ucType = 0 ;
	m_nType = nType ;
	if ( nType == 0 )
		ucType = g_objHero.GetDataEBC () ;
	else if ( nType == 1 )
		ucType = g_objHero.GetSynInfo6328Data37 () ;

	char szText[256] = "" ;
	if ( m_wRank == 0 )
		strcpy ( szText, GameDataSetQuery()->GetStr ( 160673 ) ) ;
	else if ( m_wRank == 200 )
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszRank = CPlayer::GetRankName ( 100, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160674 ), pszRank ) ;
	}
	else
	{
		IGameDataSet* pDataSet = GameDataSetQuery () ;
		char* pszRank = CPlayer::GetRankName ( m_wRank, ucType ) ;
		sprintf ( szText, pDataSet->GetStr ( 160674 ), pszRank ) ;
	}
	m_StaTitle.SetWindowText ( szText ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 160675 ) ) ;
	m_StaName.SetWindowText ( szText ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 160676 ) ) ;
	m_StaLev.SetWindowText ( szText ) ;
	strcpy ( szText, GameDataSetQuery()->GetStr ( 160677 ) ) ;
	m_StaRankName.SetWindowText ( szText ) ;

	if ( m_wRank != 0 && m_wRank != 200 )
	{
		int nAmount = ( int )g_objHero.m_setData6468.size () ;
		m_BtnLeft.EnableWindow ( m_nFirst > 0 ) ;
		m_BtnRight.EnableWindow ( m_nFirst + 8 < nAmount ) ;
		int nEnd = m_nFirst + 8 ;
		if ( nAmount <= nEnd )
			nEnd = nAmount ;
		for ( int i = m_nFirst ; i < nEnd ; i++ )
		{
			SynMemberInfo* pInfo = g_objHero.GetData6468 ( i ) ;
			if ( pInfo == NULL )
				continue ;
			char szLine[128] = "" ;
			char* pszRank = CPlayer::GetRankName ( pInfo->usRank, ucType ) ;
			sprintf ( szLine, "%-16s%-16d%-16s", pInfo->szName, ( UCHAR )pInfo->dwData44[0], pszRank ? pszRank : "unknow" ) ;
			int nIndex = ::SendMessage ( m_LstMember.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			::SendMessage ( m_LstMember.m_hWnd, LB_SETITEMDATA, nIndex, pInfo->dwData0C ) ;
			if ( pInfo->bOnLine )
				m_LstMember.SetListRealIndex ( nIndex, 1 ) ;
			else
				m_LstMember.SetListRealIndex ( nIndex, -1 ) ;
		}
		this->MarkMembers () ;
		char szPage[64] = "" ;
		int nPages = nAmount / 8 ;
		if ( nAmount % 8 )
			nPages++ ;
		if ( m_nFirst >= nAmount )
			m_nFirst -= 8 ;
		sprintf ( szPage, "%d/%d", m_nFirst / 8 + 1, nPages ) ;
		m_StaPage.SetWindowText ( szPage ) ;
		return ;
	}

	int nAmount = 0 ;
	if ( m_wRank == 0 )
	{
		if ( m_nType == 0 )
			nAmount = g_objHero.GetSyndicatePopulation () ;
		else if ( m_nType == 1 )
			nAmount = g_objHero.GetSynInfo6328Population () ;
	}
	else if ( m_wRank == 200 )
	{
		if ( m_nType == 0 )
			nAmount = g_objHero.m_dwData6460 ;
		else if ( m_nType == 1 )
			nAmount = g_objHero.m_dwData6460 ;
	}
	m_BtnLeft.EnableWindow ( m_nFirst > 0 ) ;
	m_BtnRight.EnableWindow ( m_nFirst + 8 < nAmount ) ;
	int nEnd = nAmount ;
	if ( nEnd > m_nFirst + 8 )
		nEnd = m_nFirst + 8 ;
	int nOnline = 0 ;
	for ( int i = m_nFirst ; i < nEnd ; i++ )
	{
		SynMemberInfo* pInfo = g_objHero.GetSynMemberByIndex ( i ) ;
		if ( pInfo && pInfo->bOnLine == 1 )
			nOnline++ ;
	}
	int nOffline = nOnline ;
	nOnline-- ;
	for ( int j = nEnd - 1 ; j >= m_nFirst ; j-- )
	{
		SynMemberInfo* pInfo = g_objHero.GetSynMemberByIndex ( j ) ;
		if ( pInfo == NULL )
			continue ;
		char szLine[128] = "" ;
		char* pszRank = CPlayer::GetRankName ( pInfo->usRank, ucType ) ;
		sprintf ( szLine, "%-16s%-16d%-16s", pInfo->szName, ( UCHAR )pInfo->dwData44[0], pszRank ? pszRank : "unknow" ) ;
		if ( pInfo->bOnLine == 1 )
		{
			int nIndex = ::SendMessage ( m_LstMember.m_hWnd, LB_INSERTSTRING, 0, ( LPARAM )szLine ) ;
			::SendMessage ( m_LstMember.m_hWnd, LB_SETITEMDATA, nIndex, pInfo->dwData0C ) ;
			m_LstMember.SetListRealIndex ( nOnline, pInfo->usRank > 100 ? 1 : 2 ) ;
			nOnline-- ;
		}
		else
		{
			int nIndex = ::SendMessage ( m_LstMember.m_hWnd, LB_ADDSTRING, 0, ( LPARAM )szLine ) ;
			::SendMessage ( m_LstMember.m_hWnd, LB_SETITEMDATA, nIndex, pInfo->dwData0C ) ;
			m_LstMember.SetListRealIndex ( nOffline, -1 ) ;
			nOffline++ ;
		}
	}
	this->MarkMembers () ;
	char szPage[64] = "" ;
	int nPages = nAmount / 8 ;
	if ( nAmount % 8 )
		nPages++ ;
	if ( m_nFirst >= nAmount )
		m_nFirst -= 8 ;
	sprintf ( szPage, "%d/%d", m_nFirst / 8 + 1, nPages ) ;
	m_StaPage.SetWindowText ( szPage ) ;
	if ( m_wRank == 0 && m_nType == 0 )
		this->UpdateButtons () ;
}

void CDlgCorpsMemberList::OnBtnAppoint()
{
	if ( m_nSel == -1 )
		return ;
	int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
	if ( ( USHORT ) g_objHero.GetSyndicateRank () == 1000 )
	{
		m_idMember = nData ;
		g_objHero.SendName114 () ;
		g_objHero.QuerySynRankAmount () ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_APPOINT, m_idMember ) ;
		return ;
	}
	g_objHero.SetSynMemberRank ( nData, 0 ) ;
	IRoleData* pRoleData = RoleDataQuery () ;
	IRoleData* pRoleData2 = RoleDataQuery () ;
	pRoleData2->PlaySound ( pRoleData->GetSoundEvent ( 10039 ), 0, 0, 0, 0, 100 ) ;
}

void CDlgCorpsMemberList::OnBtnTenure()
{
	if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 || m_nSel == -1 )
		return ;
	m_idMember = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
	SynMemberInfo* pInfo = g_objHero.FindSynMember ( m_idMember ) ;
	if ( pInfo && pInfo->szName )
	{
		m_nMode = 3 ;
		g_objHero.SendName109 ( m_idMember, 0 ) ;
	}
}

void CDlgCorpsMemberList::OnBtnDemise()
{
	if ( ( USHORT ) g_objHero.GetSyndicateRank () != 1000 || m_nSel == -1 )
		return ;
	if ( gpDlgShell )
		gpDlgShell->PlaySoundEvent ( 10026 ) ;
	int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
	SynMemberInfo* pInfo = g_objHero.FindSynMember ( nData ) ;
	if ( pInfo == NULL )
		return ;
	if ( !pInfo->bOnLine )
	{
		::PostCmd ( CMD_NORMAL + 197, 110109 ) ;
		return ;
	}
	if ( ( pInfo->usRank / 10 ) % 10 == 1 )
	{
		char szMsg[255] = "" ;
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 110110 ), pInfo->szName ) ;
		g_objGameMsg.AddMsg ( szMsg, 0x7D5, 0xFF0000, 0, false, false ) ;
		return ;
	}
	::PostCmd ( CMD_NORMAL + 1003, nData ) ;
}

void CDlgCorpsMemberList::OnBtnUnpost()
{
	USHORT usRank = g_objHero.GetSyndicateRank () ;
	if ( usRank == 1000 )
	{
		if ( m_nUnpostMode == 0 )
		{
			int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( nData ) ;
			if ( pInfo == NULL )
				return ;
			if ( pInfo->usRank == 990 )
			{
				m_strTargetName = pInfo->szName ;
				GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_UNPOST, 1 ) ;
				return ;
			}
			if ( pInfo->usRank == 980 || pInfo->usRank == 880 || pInfo->usRank == 840 || pInfo->usRank == 680 )
			{
				m_idMember = nData ;
				m_nMode = 4 ;
				g_objHero.SendName109 ( nData, 0 ) ;
			}
		}
		else if ( m_nUnpostMode == 1 )
		{
			if ( ( int )g_objHero.m_dwData63BC > 0 )
			{
				g_objHero.SendName115 () ;
				GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_UNPOST_SELF, 0 ) ;
			}
		}
		return ;
	}
	if ( usRank == 990 || usRank == 980 || usRank == 920 || usRank == 880 || usRank == 890 || usRank == 850 || usRank == 840 )
	{
		m_idTarget = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_UNPOST, 2 ) ;
		return ;
	}
	if ( ( usRank / 10 ) % 10 == 1 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_UNPOST, 3 ) ;
		return ;
	}
	if ( g_objHero.IsSynRank602 ( usRank ) )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_UNPOST, 4 ) ;
}

void CDlgCorpsMemberList::OnBtnExpel()
{
	if ( g_objHero.GetSyndicateRank () >= 920 && m_nSel != -1 )
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_EXPEL, 0 ) ;
}

void CDlgCorpsMemberList::OnBtnRight()
{
	if ( m_wRank != 0 && m_wRank != 200 )
	{
		if ( ( int )g_objHero.m_setData6468.size () > m_nFirst + 8 )
		{
			m_nFirst += 8 ;
			this->ShowMemberList ( m_nType ) ;
		}
		return ;
	}
	int nAmount = 0 ;
	if ( m_wRank == 0 )
	{
		if ( m_nType == 0 )
			nAmount = g_objHero.GetSyndicatePopulation () ;
		else if ( m_nType == 1 )
			nAmount = g_objHero.GetSynInfo6328Population () ;
	}
	else if ( m_wRank == 200 )
	{
		if ( m_nType == 0 || m_nType == 1 )
			nAmount = g_objHero.m_dwData6460 ;
	}
	int nHeld = g_objHero.GetSynMemberAmount () ;
	if ( nAmount > m_nFirst + 8 )
		m_nFirst += 8 ;
	DWORD dwData = 0 ;
	SynMemberInfo* pInfo = g_objHero.GetSynMemberByIndex ( m_nFirst - 1 ) ;
	if ( pInfo )
		dwData = pInfo->bOnLine ;
	if ( nHeld > m_nFirst )
	{
		this->ShowMemberList ( m_nType ) ;
		return ;
	}
	if ( m_nType == 0 )
	{
		if ( m_wRank == 0 )
			g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), dwData, 1 ) ;
		else if ( m_wRank == 200 )
			g_objHero.QuerySynMemberList ( g_objHero.GetSydicateID (), dwData, 0 ) ;
	}
	else if ( m_nType == 1 )
	{
		if ( m_wRank == 0 )
			g_objHero.QuerySynMemberList ( g_objHero.m_idData6360, dwData, 1 ) ;
		else if ( m_wRank == 200 )
			g_objHero.QuerySynMemberList ( g_objHero.m_idData6360, dwData, 0 ) ;
	}
}

void CDlgCorpsMemberList::OnBtnLeft()
{
	m_nFirst -= 8 ;
	if ( m_nFirst < 0 )
		m_nFirst = 0 ;
	this->ShowMemberList ( m_nType ) ;
}

LRESULT CDlgCorpsMemberList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			m_nFirst = 0 ;
			m_nSel = -1 ;
		}
		else
		{
			m_wRank = 0 ;
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
		}
	}
	else if ( message == LB_SETSEL )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_SELECT, 0 ) ;
		if ( wParam == 0 )
		{
			m_nSel = lParam ;
			if ( m_wRank == 0 && m_nType == 0 )
				this->UpdateButtons () ;
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
		}
		else if ( wParam == ( WPARAM )-1 )
		{
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
			if ( lParam != -1 )
			{
				m_nSel = lParam ;
				if ( m_wRank == 0 && m_nType == 0 )
					this->UpdateButtons () ;
			}
		}
		else if ( wParam == 1 )
		{
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
			char szName[16] = "" ;
			m_nSel = lParam ;
			if ( this->GetMemberName ( lParam, szName ) && m_nSel != -1 )
			{
				int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
				if ( m_nType == 0 )
				{
					m_nMode = 1 ;
					g_objHero.SendName109 ( nData, 0 ) ;
					g_objHero.QuerySynMember ( szName ) ;
				}
				else if ( m_nType == 1 )
				{
					m_nMode = 2 ;
					g_objHero.QuerySynMemberEx ( szName, g_objHero.m_idData6360 ) ;
				}
			}
		}
		else if ( wParam == 2 )
		{
			if ( m_DlgFacState.m_bShow )
				m_DlgFacState.EnableWindow ( false ) ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgCorpsMemberList::UpdateButtons()
{
	this->DisableButtons () ;
	this->EnableRankButtons () ;
	this->SetUnpostButton () ;
}

void CDlgCorpsMemberList::EnableRankButtons()
{
	if ( m_nSel == -1 )
		return ;
	USHORT usRank = g_objHero.GetSyndicateRank () ;
	int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
	SynMemberInfo* pInfo = g_objHero.FindSynMember ( nData ) ;
	if ( pInfo == NULL )
		return ;
	if ( usRank == 1000 )
	{
		if ( pInfo->usRank < usRank )
			m_BtnAppoint.EnableWindow ( true ) ;
		if ( ( OBJID )nData != g_objHero.GetID () )
			m_BtnDemise.EnableWindow ( true ) ;
		if ( pInfo->usRank != 1000 )
			m_BtnExpel.EnableWindow ( true ) ;
		if ( pInfo->usRank == 980 || pInfo->usRank == 880 || pInfo->usRank == 840 || pInfo->usRank == 680 )
			m_BtnTenure.EnableWindow ( true ) ;
		return ;
	}
	switch ( usRank )
	{
	case 920:
	case 990:
	case 980:
		if ( pInfo->usRank < 610 )
			m_BtnAppoint.EnableWindow ( true ) ;
		if ( pInfo->usRank <= 690 )
			m_BtnExpel.EnableWindow ( true ) ;
		break ;
	case 890:
	case 880:
	case 850:
	case 840:
		if ( pInfo->usRank < 510 )
			m_BtnAppoint.EnableWindow ( true ) ;
		break ;
	default:
		if ( usRank >= 920 && pInfo->usRank <= 690 )
			m_BtnExpel.EnableWindow ( true ) ;
		break ;
	}
}

void CDlgCorpsMemberList::SetUnpostButton()
{
	USHORT usRank = g_objHero.GetSyndicateRank () ;
	if ( usRank == 1000 )
	{
		if ( m_nSel != -1 )
		{
			int nData = ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, m_nSel, 0 ) ;
			SynMemberInfo* pInfo = g_objHero.FindSynMember ( nData ) ;
			if ( pInfo && ( pInfo->usRank == 990 || pInfo->usRank == 980 || pInfo->usRank == 880 || pInfo->usRank == 840 || pInfo->usRank == 680 ) )
			{
				m_BtnUnpost.ChangeImage ( "unpost" ) ;
				m_nUnpostMode = 0 ;
				m_BtnUnpost.EnableWindow ( true ) ;
				return ;
			}
			if ( ( int )g_objHero.m_dwData63BC <= 0 )
			{
				m_BtnUnpost.EnableWindow ( false ) ;
				return ;
			}
		}
		else if ( ( int )g_objHero.m_dwData63BC <= 0 )
		{
			if ( m_BtnUnpost.IsWindowEnabled () )
				m_BtnUnpost.EnableWindow ( false ) ;
			return ;
		}
		m_BtnUnpost.ChangeImage ( "Nsyretirelet" ) ;
		m_nUnpostMode = 1 ;
		m_BtnUnpost.EnableWindow ( true ) ;
		return ;
	}
	if ( ( usRank / 10 ) % 10 == 1 || g_objHero.IsSynRank602 ( usRank ) )
	{
		m_BtnUnpost.ChangeImage ( "Nsydemission" ) ;
		if ( !m_BtnUnpost.IsWindowEnabled () )
			m_BtnUnpost.EnableWindow ( true ) ;
		return ;
	}
	if ( usRank == 990 || usRank == 980 || usRank == 920 || usRank == 890 || usRank == 880 || usRank == 850 || usRank == 840 )
	{
		char* pszData = g_objHero.GetDataED4 () ;
		if ( pszData && strlen ( pszData ) )
		{
			m_BtnUnpost.ChangeImage ( "Nsyretireass" ) ;
			if ( !m_BtnUnpost.IsWindowEnabled () )
				m_BtnUnpost.EnableWindow ( true ) ;
			return ;
		}
	}
	if ( m_BtnUnpost.IsWindowEnabled () )
		m_BtnUnpost.EnableWindow ( false ) ;
}

BOOL CDlgCorpsMemberList::GetMemberName(int nIndex, char* pszName)
{
	char szText[256] = "" ;
	::SendMessage ( m_LstMember.m_hWnd, LB_GETTEXT, nIndex, ( LPARAM )szText ) ;
	if ( strlen ( szText ) == 0 )
		return FALSE ;
	char szWord3[64] = "" ;
	char szWord2[64] = "" ;
	if ( sscanf ( szText, "%s %s %s", pszName, szWord2, szWord3 ) == 3 )
		return TRUE ;
	return FALSE ;
}

void CDlgCorpsMemberList::ShowMemberState()
{
	char szName[16] = "" ;
	if ( !this->GetMemberName ( m_nSel, szName ) )
		return ;
	if ( m_nMode == 1 )
		m_DlgFacState.SetFacState ( szName, 0 ) ;
	else if ( m_nMode == 2 )
		m_DlgFacState.SetFacState ( szName, 2 ) ;
}

void CDlgCorpsMemberList::ShowFlash()
{
	BYTE btTop = ( BYTE )::SendMessage ( m_LstMember.m_hWnd, LB_GETTOPINDEX, 0, 0 ) ;
	BYTE btLines = m_LstMember.GetShowLineNum () ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	CPoint ptInt = m_LstMember.GetIntPoint () ;
	CPoint ptList = m_LstMember.GetListPoint () ;
	int nEnd = btTop + btLines ;
	for ( int i = btTop ; i < nEnd ; i++ )
	{
		RECT rect ;
		::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMRECT, i, ( LPARAM )&rect ) ;
		::OffsetRect ( &rect, ptInt.x, ptInt.y ) ;
		s_dwFlashCount++ ;
		DWORD dwPeriod = strtol ( GameDataSetQuery()->GetStr ( 160157 ), NULL, 10 ) ;
		DWORD dwColor = ( dwPeriod / 2 < s_dwFlashCount % ( dwPeriod + 1 ) ) ? 0xFF0000FF : 0xFFFFFF00 ;
		if ( ( ::GetKeyState ( VK_MENU ) & 0xff00 ) && ::PtInRect ( &rect, pt ) )
		{
			::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMRECT, i, ( LPARAM )&rect ) ;
			::OffsetRect ( &rect, ptList.x, ptList.y - 2 ) ;
			CMyBitmap::ShowRect ( rect.left, rect.top - 2, rect.right, rect.bottom - 1, dwColor ) ;
		}
	}
}

void CDlgCorpsMemberList::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( ::GetKeyState ( VK_MENU ) & 0xff00 )
	{
		char szName[128] = "" ;
		this->GetMemberName ( m_nSel, szName ) ;
		m_strSelName = szName ;
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_MEMBER_NAME, 0xB8 ) ;
	}
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgCorpsMemberList::DisableButtons()
{
	m_BtnDemise.EnableWindow ( false ) ;
	m_BtnExpel.EnableWindow ( false ) ;
	m_BtnAppoint.EnableWindow ( false ) ;
	m_BtnUnpost.EnableWindow ( false ) ;
	m_BtnTenure.EnableWindow ( false ) ;
}

void CDlgCorpsMemberList::ShowTip()
{
	if ( m_nType != 1 )
		return ;
	BYTE btTop = ( BYTE )::SendMessage ( m_LstMember.m_hWnd, LB_GETTOPINDEX, 0, 0 ) ;
	BYTE btLines = m_LstMember.GetShowLineNum () ;
	CPoint pt ;
	::GetCursorPos ( &pt ) ;
	::ScreenToClient ( m_hWnd, &pt ) ;
	CPoint ptInt = m_LstMember.GetIntPoint () ;
	CPoint ptList = m_LstMember.GetListPoint () ;
	int nEnd = btTop + btLines ;
	for ( int i = btTop ; i < nEnd ; i++ )
	{
		RECT rect ;
		::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMRECT, i, ( LPARAM )&rect ) ;
		::OffsetRect ( &rect, ptInt.x, ptInt.y ) ;
		if ( ::PtInRect ( &rect, pt ) )
			ShowTipText ( GameDataSetQuery()->GetStr ( 160701 ), m_Pnt.x + pt.x, m_Pnt.y + pt.y, 12, 0xFFFFFF, 0 ) ;
	}
}

void CDlgCorpsMemberList::MarkMembers()
{
	int nCompatible = 0 ;
	RoleDataQueryEx()->GetCompatible ( "10004", &nCompatible ) ;
	if ( nCompatible != 1 )
		return ;
	int nCount = ::SendMessage ( m_LstMember.m_hWnd, LB_GETCOUNT, 0, 0 ) ;
	for ( int i = 0 ; i < nCount ; i++ )
	{
		if ( i >= 8 )
			break ;
		SynMemberInfo* pInfo = g_objHero.FindSynMember ( ::SendMessage ( m_LstMember.m_hWnd, LB_GETITEMDATA, i, 0 ) ) ;
		if ( pInfo && g_objHero.QueryInstruct ()->IsNameIn ( pInfo->szName ) )
			m_pImgMark[i]->EnableWindow ( true ) ;
	}
}

void CDlgCorpsMemberList::OnBtnReturn()
{
	if ( m_nType == 0 )
	{
		GetParent ()->PostMessage ( WM_MY_MESSAGE, CML_ON_RETURN, 0 ) ;
	}
	else if ( m_nType == 1 )
	{
		if ( g_objHero.GetSynInfo6328 () )
			g_objHero.QuerySynPrompt ()->SendName1C ( g_objHero.GetSynInfo6328 ()->szName ) ;
	}
}

void CDlgCorpsMemberList::OnBtnClose()
{
	this->EnableWindow(false);
}
