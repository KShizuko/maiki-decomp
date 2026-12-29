#include "stdafx.h"
#include "myshell.h"
#include "DlgTeacherBoard.h"
#include "Hero.h"
#include "FeatureHub.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

extern CFont*	g_pGameFont ;

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTeacherBoard::CDlgTeacherBoard(CWnd* pParent )
	: CMyDialog(CDlgTeacherBoard::IDD, pParent)
{
}


void CDlgTeacherBoard::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1181, m_BtnCloseB);
	DDX_Control(pDX, 1708, m_StaTitleLabel);
	DDX_Control(pDX, 1709, m_StaInfoLabel);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaCaption);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_EDIT_TITLE, m_EditTitle);
	DDX_Control(pDX, IDC_EDIT_INFO, m_EditInfo);
	DDX_Control(pDX, IDC_BTN_UPBOARD, m_BtnUpBoard);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgTeacherBoard, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(IDC_BTN_UPBOARD, OnBtnUpboard)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1181, OnBtnCloseB)
END_MESSAGE_MAP()

LRESULT CDlgTeacherBoard::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
		{
			m_EditInfo.SetWindowText("");
			m_EditTitle.SetWindowText("");
			m_StaCaption.SetWindowText ( GameDataSetQuery()->GetStr ( 61158 ) ) ;
			m_StaTitleLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 61159 ) ) ;
			m_StaInfoLabel.SetWindowText ( "" ) ;
			m_EditTitle.SetFocus();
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
			CDlgTeacherBoard::OnBtnClose();
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTeacherBoard::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect	rect;
	CDlgTeacherBoard::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_EditTitle.Init(rect.left,rect.top,false,"PublicSashName02");
	m_EditTitle.SetLimitText(16);
	m_EditInfo.Init(rect.left, rect.top,true);
	m_EditInfo.SetLimitText(128);

	m_StaCaption.Init(rect.left, rect.top,3);
	m_StaCaption.SetFontType(2);
	m_StaTitleLabel.Init(rect.left, rect.top,3);
	m_StaTitleLabel.SetFontType(1);
	m_StaInfoLabel.Init(rect.left, rect.top,1,"MessageBG");
	m_StaInfoLabel.InsertImage();

	m_BtnClose.Init(rect.left, rect.top,"PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_BtnCloseB.Init(rect.left, rect.top,"PublicClose");
	m_BtnCloseB.SetEffectType(2);
	m_BtnHelp.Init(rect.left,rect.top,"PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);
	m_BtnUpBoard.Init(rect.left,rect.top,"SynAdBtn");
	m_BtnUpBoard.SetEffectType(2);
	m_strBg = "PublicBG03" ;
	return TRUE;
}

BOOL CDlgTeacherBoard::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if (pShowAni!=NULL)
		{
			pShowAni->Show(0,m_Pnt.x, m_Pnt.y);
		}

		m_StaCaption.Show(m_Pnt.x, m_Pnt.y);
		m_StaTitleLabel.Show(m_Pnt.x, m_Pnt.y);
		m_StaInfoLabel.Show(m_Pnt.x, m_Pnt.y);

		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnCloseB.Show(m_Pnt.x, m_Pnt.y);
		m_BtnUpBoard.Show(m_Pnt.x,m_Pnt.y);

		m_EditInfo.Show(m_Pnt.x, m_Pnt.y);
		m_EditTitle.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}



void CDlgTeacherBoard::OnBtnClose()
{
	CDlgTeacherBoard::EnableWindow(false);
}

void CDlgTeacherBoard::OnBtnHelp()
{
}

void CDlgTeacherBoard::OnBtnCloseB()
{
	CDlgTeacherBoard::EnableWindow(false);
}

void CDlgTeacherBoard::OnBtnUpboard()
{
	char szTitle[32]="";
	char szInfo[128]="";

	m_EditTitle.GetWindowText(szTitle,32);
	m_EditInfo.GetWindowText(szInfo,128);
	FeatureHubQuery ()->MaskMutedWord ( szTitle ) ;
	FeatureHubQuery ()->MaskMutedWord ( szInfo ) ;

	if (szTitle && strlen(szTitle)>0
		&& szInfo && strlen(szInfo)>0 )
	{
		g_objHero.UpTeacherBoard(szTitle,szInfo);
		CDlgTeacherBoard::EnableWindow(false);
	}
	else
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10642));
}

void CDlgTeacherBoard::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EditInfo.SetFont ( g_pGameFont ) ;
		m_EditTitle.SetFont ( g_pGameFont ) ;
	}
}

BOOL CDlgTeacherBoard::IsCaptureKey()
{
	if ( m_bShow && ( CWnd::GetFocus () == &m_EditInfo || CWnd::GetFocus () == &m_EditTitle ) )
		return true ;
	return false ;
}
