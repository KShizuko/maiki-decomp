#include "stdafx.h"
#include "myshell.h"
#include "DlgToDoSummary.h"

#include "Hero.h"
#include "Instruct.h"
#include "GameDataSetProvisional.h"
#include <algorithm>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	TODOSUMMARY_AMOUNT		= 8 ;
const DWORD	TODOSUMMARY_FLAG_DONE	= 0x02 ;
const DWORD	TODOSUMMARY_FLAG_OPEN	= 0x04 ;
const DWORD	TODOSUMMARY_FLAG_SHUT	= 0x08 ;
const DWORD	TODOSUMMARY_FLAG_MASK10	= 0x10 ;
const DWORD	TODOSUMMARY_FLAG_MASK20	= 0x20 ;
const DWORD	TODOSUMMARY_FLAG_MASK40	= 0x40 ;

CDlgToDoSummary::CDlgToDoSummary(CWnd* pParent )
	: CMyDialog(CDlgToDoSummary::IDD, pParent)
{
	m_pStaItem[0] = &m_StaItem1 ;
	m_pStaItem[1] = &m_StaItem2 ;
	m_pStaItem[2] = &m_StaItem3 ;
	m_pStaItem[3] = &m_StaItem4 ;
	m_pStaItem[4] = &m_StaItem5 ;
	m_pStaItem[5] = &m_StaItem6 ;
	m_pStaItem[6] = &m_StaItem7 ;
	m_pBtnImg[0] = &m_BtnImg1 ;
	m_pBtnImg[1] = &m_BtnImg2 ;
	m_pBtnImg[2] = &m_BtnImg3 ;
	m_pBtnImg[3] = &m_BtnImg4 ;
	m_pBtnImg[4] = &m_BtnImg5 ;
	m_pBtnImg[5] = &m_BtnImg6 ;
	m_pBtnImg[6] = &m_BtnImg7 ;
	m_dwColorDone = 0 ;
	m_dwColorOpen = 0 ;
	m_dwColorShut = 0 ;
	m_pStaItem[7] = &m_StaItem8 ;
	m_pBtnImg[7] = &m_BtnImg8 ;
	m_setInfo.clear () ;
}


void CDlgToDoSummary::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3042, m_StaItem8);
	DDX_Control(pDX, 3041, m_StaItem7);
	DDX_Control(pDX, 3040, m_StaItem6);
	DDX_Control(pDX, 3045, m_BtnImg8);
	DDX_Control(pDX, 3044, m_BtnImg7);
	DDX_Control(pDX, 3043, m_BtnImg6);
	DDX_Control(pDX, 3068, m_StaMore);
	DDX_Control(pDX, 3039, m_ImgMore);
	DDX_Control(pDX, 3032, m_StaItem5);
	DDX_Control(pDX, 3031, m_StaItem4);
	DDX_Control(pDX, 3030, m_StaItem3);
	DDX_Control(pDX, 3029, m_StaItem2);
	DDX_Control(pDX, 3028, m_StaItem1);
	DDX_Control(pDX, 3037, m_BtnImg5);
	DDX_Control(pDX, 3036, m_BtnImg4);
	DDX_Control(pDX, 3035, m_BtnImg3);
	DDX_Control(pDX, 3034, m_BtnImg2);
	DDX_Control(pDX, 3033, m_BtnImg1);
	DDX_Control(pDX, 3038, m_BtnMore);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgToDoSummary, CMyDialog)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(3038, OnBtnMore)
END_MESSAGE_MAP()

BOOL CDlgToDoSummary::Show()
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
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnMore.Show ( m_Pnt.x, m_Pnt.y ) ;
		int i;
		for ( i = 0; i < TODOSUMMARY_AMOUNT; i++ )
		{
			m_pStaItem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_pBtnImg[i]->IsWindowEnabled () )
				m_pBtnImg[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
		}
		CPoint ptMouse ;
		::GetCursorPos ( &ptMouse ) ;
		for ( i = 0; i < TODOSUMMARY_AMOUNT; i++ )
		{
			if ( ( UINT )i >= m_setInfo.size () )
				break ;
			CRect rect ;
			::GetWindowRect ( m_pStaItem[i]->m_hWnd, rect ) ;
			InstructInfo* pInfo = m_setInfo[i] ;
			if ( pInfo == NULL )
				continue ;
			if ( !::PtInRect ( rect, ptMouse ) )
				continue ;
			if ( pInfo->strDesc.size () <= 0 )
				continue ;
			if ( _stricmp ( pInfo->strDesc.c_str (), "null" ) == 0 )
				continue ;
			CDlgToDoSummary::ScreenToClient ( rect ) ;
			ShowTipText ( pInfo->strDesc.c_str (), m_Pnt.x + rect.left, m_Pnt.y + rect.top, 20, 0xFFFFFF, 0 ) ;
		}
	}
	return true ;
}

BOOL CDlgToDoSummary::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "To_but_gb", 0, 0, "NULL", 0);
	m_BtnHelp.Init(rect.left, rect.top, "To_but_wh", 0, 0, "NULL", 0);
	m_BtnMore.Init(rect.left, rect.top, "To_but_djjygdjl", 0, 0, "NULL", 0);
	for ( int i = 0; i < TODOSUMMARY_AMOUNT; i++ )
	{
		m_pStaItem[i]->Init(rect.left, rect.top, 2);
		m_pStaItem[i]->SetFontName(1);
		m_pBtnImg[i]->Init(rect.left, rect.top, "To_but_gx1", 0, 0, "NULL", 0);
	}
	m_dwColorDone = strtol ( GameDataSetQuery()->GetStr ( 160919 ), NULL, 16 ) ;
	m_dwColorShut = strtol ( GameDataSetQuery()->GetStr ( 160918 ), NULL, 16 ) ;
	m_dwColorOpen = strtol ( GameDataSetQuery()->GetStr ( 160917 ), NULL, 16 ) ;
	m_ImgMore.Init(rect.left, rect.top, "To_but_djjygdjl", 2, -1, "NULL");
	m_StaMore.Init(rect.left, rect.top, 0);
	m_strBg = "To_db" ;
	return TRUE;
}

void CDlgToDoSummary::ResetList()
{
	if ( !m_bCreated )
		return ;
	for ( int i = 0; i < TODOSUMMARY_AMOUNT; i++ )
	{
		m_pStaItem[i]->SetWindowText ( "" ) ;
		m_pBtnImg[i]->ChangeImage ( "To_but_gx1" ) ;
		m_pBtnImg[i]->EnableWindow ( false ) ;
	}
	m_setInfo.clear () ;
}

void CDlgToDoSummary::Refresh()
{
	this->ResetList () ;
	this->FillInfo ( m_setInfo ) ;
	for ( int i = 0; i < TODOSUMMARY_AMOUNT; i++ )
	{
		if ( ( UINT )i >= m_setInfo.size () )
			break ;
		InstructInfo* pInfo = m_setInfo[i] ;
		if ( pInfo == NULL )
			continue ;
		m_pBtnImg[i]->EnableWindow ( true ) ;
		const char* pszText = NULL ;
		if ( pInfo->dwFlag & TODOSUMMARY_FLAG_MASK10 )
		{
			if ( ( pInfo->dwFlag & TODOSUMMARY_FLAG_DONE ) && _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
			else if ( ( pInfo->dwFlag & ( TODOSUMMARY_FLAG_OPEN | TODOSUMMARY_FLAG_SHUT ) ) && _stricmp ( pInfo->strFalse.c_str (), "null" ) != 0 )
				pszText = pInfo->strFalse.c_str () ;
		}
		else if ( pInfo->dwFlag & TODOSUMMARY_FLAG_MASK20 )
		{
			if ( _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
		}
		else if ( pInfo->dwFlag & TODOSUMMARY_FLAG_MASK40 )
		{
			if ( _stricmp ( pInfo->strTrue.c_str (), "null" ) != 0 )
				pszText = pInfo->strTrue.c_str () ;
		}
		if ( pszText )
			m_pStaItem[i]->SetWindowText ( pszText ) ;
		if ( pInfo->dwFlag & TODOSUMMARY_FLAG_DONE )
		{
			m_pBtnImg[i]->ChangeImage ( "To_but_gx2" ) ;
			m_pStaItem[i]->SetFontColor ( m_dwColorDone ) ;
		}
		else if ( pInfo->dwFlag & TODOSUMMARY_FLAG_OPEN )
			m_pStaItem[i]->SetFontColor ( m_dwColorOpen ) ;
		else if ( pInfo->dwFlag & TODOSUMMARY_FLAG_SHUT )
			m_pStaItem[i]->SetFontColor ( m_dwColorShut ) ;
	}
}

void CDlgToDoSummary::FillInfo(VEC_INSTRUCTINFO& setInfo)
{
	VEC_INSTRUCTINFO setInfoB8 = *g_objHero.QueryInstruct ()->GetInfoB8Set () ;
	std::random_shuffle ( setInfoB8.begin (), setInfoB8.end () ) ;
	VEC_INSTRUCTINFO::iterator it ;
	for ( it = setInfoB8.begin (); it != setInfoB8.end (); it++ )
	{
		if ( setInfo.size () >= TODOSUMMARY_AMOUNT )
			return ;
		if ( *it )
			setInfo.insert ( setInfo.end (), *it ) ;
	}
	if ( setInfo.size () >= TODOSUMMARY_AMOUNT )
		return ;
	VEC_INSTRUCTINFO setInfo98 = *g_objHero.QueryInstruct ()->GetInfo98Set () ;
	std::random_shuffle ( setInfo98.begin (), setInfo98.end () ) ;
	for ( it = setInfo98.begin (); it != setInfo98.end (); it++ )
	{
		if ( setInfo.size () >= TODOSUMMARY_AMOUNT )
			return ;
		if ( *it )
			setInfo.insert ( setInfo.end (), *it ) ;
	}
}

void CDlgToDoSummary::OnBtnMore()
{
	CDlgToDoSummary::GetParent()->PostMessage(WM_MY_MESSAGE, 595, 0);
	EnableWindow ( false ) ;
}

LRESULT CDlgToDoSummary::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE && m_bShow )
		CDlgToDoSummary::GetParent()->PostMessage(WM_MY_MESSAGE, 632, 0);
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgToDoSummary::PreTranslateMessage(MSG* pMsg)
{
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgToDoSummary::OnBtnClose()
{
	EnableWindow ( false ) ;
}

void CDlgToDoSummary::OnBtnHelp()
{
}
