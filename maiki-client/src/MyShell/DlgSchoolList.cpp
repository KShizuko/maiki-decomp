#include "stdafx.h"
#include "myshell.h"
#include "DlgSchoolList.h"

#include "Hero.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CDlgSchoolList::CDlgSchoolList(CWnd* pParent )
	: CMyDialog(CDlgSchoolList::IDD, pParent)
{
}


void CDlgSchoolList::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1861, m_StaTitle);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, IDC_LIST_SECSCHOOL, m_ListSecSchool);
	DDX_Control(pDX, IDC_BTN_CLOSE, m_BtnClose);
}

BEGIN_MESSAGE_MAP(CDlgSchoolList, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_CLOSE, OnBtnClose)
END_MESSAGE_MAP()

void CDlgSchoolList::OnBtnClose()
{
	CDlgSchoolList::EnableWindow(false);
}

BOOL CDlgSchoolList::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgSchoolList::GetDlgRect(rect);

	m_BtnClose.Init(rect.left, rect.top, "PublicBtnClose");
	m_BtnHelp.Init(rect.left, rect.top, "PublicBtnHelp");

	m_StaTitle.Init(rect.left, rect.top, 3);
	m_StaTitle.SetFontType(2);
	m_StaTitle.SetWindowText(GameDataSetQuery()->GetStr(61052));

	m_ListSecSchool.Init(rect.left,rect.top,NULL,2);
	m_ListSecSchool.SetParentCob(this);
	m_ListSecSchool.SetShowBack(true);
	m_strBg = "PublicBG04";
	return TRUE;
}

LRESULT CDlgSchoolList::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgSchoolList::Show()
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
			m_Pnt.x,
			m_Pnt.y  ) ;
		else
			return false ;

		m_StaTitle.Show(m_Pnt.x, m_Pnt.y);
		m_BtnClose.Show(m_Pnt.x, m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x, m_Pnt.y);

		m_ListSecSchool.Show(m_Pnt.x, m_Pnt.y);
	}
	return true ;
}

void CDlgSchoolList::SetSchoolList()
{
	m_ListSecSchool.ResetContent();
	int nAmount = g_objHero.GetSecSchoolMemberAmount();
	for(int i=0;i<nAmount;i++)
	{
		m_ListSecSchool.InsertString(i,g_objHero.GetSecSchoolMemberByIndex(i));
		m_ListSecSchool.SetListRealIndex(i,-1);
	}
}

void CDlgSchoolList::ClearSchoolList()
{
	if ( m_bCreated )
		m_ListSecSchool.ResetContent () ;
}
