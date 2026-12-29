#include "stdafx.h"
#include "myshell.h"
#include "DlgTboardDetial.h"

#include "Hero.h"
#include "GameMsg.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgTboardDetial::CDlgTboardDetial(CWnd* pParent )
	: CMyDialog(CDlgTboardDetial::IDD, pParent)
{
	m_nViewMode = 0;
}


void CDlgTboardDetial::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1181, m_BtnCloseB);
	DDX_Control(pDX, 1697, m_StaCaption);
	DDX_Control(pDX, 1701, m_StaTDegreeLabel);
	DDX_Control(pDX, 1700, m_StaJobLabel);
	DDX_Control(pDX, 1708, m_StaNameLabel);
	DDX_Control(pDX, 1699, m_StaLevelLabel);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_STA_TITLE, m_StaTitle);
	DDX_Control(pDX, IDC_STA_TDEGREE, m_StaTDegree);
	DDX_Control(pDX, IDC_STA_NAME, m_StaName);
	DDX_Control(pDX, IDC_STA_LEVEL, m_StaLevel);
	DDX_Control(pDX, IDC_STA_JOB, m_StaJob);
	DDX_Control(pDX, IDC_STA_INFO, m_StaInfo);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
	DDX_Control(pDX, IDC_BTN_CANCELBOARD, m_BtnCancelBoard);
}


BEGIN_MESSAGE_MAP(CDlgTboardDetial, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CANCELBOARD, OnBtnCancelboard)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
	ON_BN_CLICKED(1113, OnBtnHelp)
	ON_BN_CLICKED(1181, OnBtnCloseB)
END_MESSAGE_MAP()

BOOL CDlgTboardDetial::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if (pShowAni!=NULL)
		{
			if(m_nViewMode == 1)
				pShowAni->Show(m_nViewMode,m_Pnt.x, m_Pnt.y);
			else
				pShowAni->Show(m_nViewMode,m_Pnt.x, m_Pnt.y );
		}

		if (m_BtnCancelBoard.IsWindowEnabled())
			m_BtnCancelBoard.Show(m_Pnt.x, m_Pnt.y );
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y );
		m_BtnCloseB.Show(m_Pnt.x, m_Pnt.y );
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y );

		m_StaInfo.Show(m_Pnt.x, m_Pnt.y );
		m_StaName.Show(m_Pnt.x, m_Pnt.y );
		m_StaLevel.Show(m_Pnt.x, m_Pnt.y );
		m_StaJob.Show(m_Pnt.x, m_Pnt.y );
		m_StaTDegree.Show(m_Pnt.x, m_Pnt.y );
		m_StaCaption.Show(m_Pnt.x, m_Pnt.y );
		m_StaTDegreeLabel.Show(m_Pnt.x, m_Pnt.y );
		m_StaJobLabel.Show(m_Pnt.x, m_Pnt.y );
		m_StaNameLabel.Show(m_Pnt.x, m_Pnt.y );
		m_StaLevelLabel.Show(m_Pnt.x, m_Pnt.y );
		m_StaTitle.Show(m_Pnt.x, m_Pnt.y );
	}
	return true ;
}

LRESULT CDlgTboardDetial::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
		{
			m_StaCaption.SetWindowText ( GameDataSetQuery()->GetStr ( 61154 ) ) ;
			m_StaTDegreeLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 61155 ) ) ;
			m_StaJobLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 61055 ) ) ;
			m_StaNameLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 61156 ) ) ;
			m_StaLevelLabel.SetWindowText ( GameDataSetQuery()->GetStr ( 50151 ) ) ;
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
			CDlgTboardDetial::OnBtnCancelboard();
			return true ;
		}
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgTboardDetial::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgTboardDetial::GetDlgRect(rect);

	m_BtnCancelBoard.Init(rect.left, rect.top,"DelEnemyBtn");
	m_BtnCancelBoard.SetEffectType(2);
	m_BtnClose.Init(rect.left, rect.top,"PublicBtnClose");
	m_BtnClose.SetEffectType(1);
	m_BtnCloseB.Init(rect.left, rect.top,"PublicClose");
	m_BtnCloseB.SetEffectType(2);
	m_BtnHelp.Init(rect.left, rect.top,"PublicBtnHelp");
	m_BtnHelp.SetEffectType(1);

	m_StaName.Init(rect.left, rect.top);
	m_StaLevel.Init(rect.left, rect.top);
	m_StaJob.Init(rect.left, rect.top);
	m_StaTDegree.Init(rect.left, rect.top);
	m_StaTitle.Init(rect.left,rect.top,2,NULL,"PublicSashName02");
	m_StaInfo.Init(rect.left, rect.top,2,NULL,"MessageBG");
	m_StaInfo.SetBkOffset(15, 15);

	m_StaCaption.Init(rect.left, rect.top,3);
	m_StaCaption.SetFontType(2);
	m_StaTDegreeLabel.Init(rect.left, rect.top,3);
	m_StaJobLabel.Init(rect.left, rect.top,3);
	m_StaNameLabel.Init(rect.left, rect.top,3);
	m_StaLevelLabel.Init(rect.left, rect.top,3);
	m_strBg = "PublicBG03" ;

	return TRUE;
}

void CDlgTboardDetial::OnBtnCancelboard()
{
	if (m_nViewMode == 1)
	{
		g_objHero.CancelTeacherBoard(g_objHero.m_infoAnnounce.idAnnounce);
		CDlgTboardDetial::EnableWindow(false);
	}
	else
	{
		if (g_objHero.GetLev() >= 40 )
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10640));
		}
		else if (g_objHero.IsHaveTeacher())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10641));
		}
		else
		{
			g_objHero.RequestTeacherBoard(g_objHero.m_infoAnnounce.user_id);
		}
		CDlgTboardDetial::EnableWindow(false);
	}
}

void CDlgTboardDetial::OnBtnClose()
{
	CDlgTboardDetial::EnableWindow(false);
}

void CDlgTboardDetial::OnBtnHelp()
{
}

void CDlgTboardDetial::OnBtnCloseB()
{
	CDlgTboardDetial::EnableWindow(false);
}

void CDlgTboardDetial::SetInfoMode(int nMode)
{
	m_nViewMode = nMode;
}

void CDlgTboardDetial::SetTboardInfo()
{
	if ( !m_bCreated )
		return ;
	m_StaName.SetWindowText(g_objHero.m_infoAnnounce.szName.c_str());
	if(strcmp(g_objHero.m_infoAnnounce.szName.c_str(),g_objHero.GetName()) == 0)
	{
		m_BtnCancelBoard.ChangeImage("DelEnemyBtn");
		m_nViewMode = 1;
	}
	else
	{
		m_BtnCancelBoard.ChangeImage("TeacherReqBtn");
 		m_nViewMode = 0;
	}
	m_StaJob.SetWindowText(g_objHero.GetProfessionalName(g_objHero.m_infoAnnounce.profession));

	char strmsg[16]="";

	sprintf(strmsg,"%d",g_objHero.m_infoAnnounce.level);
	m_StaLevel.SetWindowText(strmsg);

	int nStrTeacherLev = 10650+g_objHero.m_infoAnnounce.teacher_level-1;
	m_StaTDegree.SetWindowText(GameDataSetQuery()->GetStr(nStrTeacherLev));

	m_StaTitle.SetWindowText(g_objHero.m_infoAnnounce.szTitle.c_str());
	m_StaInfo.SetWindowText(g_objHero.m_infoAnnounce.szDesc.c_str());
}
