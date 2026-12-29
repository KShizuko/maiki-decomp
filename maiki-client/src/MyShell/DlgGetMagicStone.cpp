#include "stdafx.h"
#include "myshell.h"
#include "DlgGetMagicStone.h"

#include "MsgName.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	GETMAGICSTONE_NAMEACT	= 169 ;

CDlgGetMagicStone::CDlgGetMagicStone(CWnd* pParent )
	: CMyDialog(CDlgGetMagicStone::IDD, pParent)
{
}


void CDlgGetMagicStone::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3041, m_BtnGet);
	DDX_Control(pDX, 3042, m_BtnClose);
}


BEGIN_MESSAGE_MAP(CDlgGetMagicStone, CMyDialog)
	ON_BN_CLICKED(3042, OnBtnClose)
	ON_BN_CLICKED(3041, OnBtnGet)
END_MESSAGE_MAP()

BOOL CDlgGetMagicStone::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CMyDialog::GetDlgRect(rect);

	m_BtnGet.Init(rect.left, rect.top, "rec_qbtq", 0, 0, "NULL", 2);
	m_BtnClose.Init(rect.left, rect.top, "rec_gb", 0, 0, "NULL", 2);
	m_strBg = "rec_lqms_d" ;
	return TRUE;
}

BOOL CDlgGetMagicStone::Show()
{
	CMyDialog::Show () ;
	if ( m_bShow )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni,
			m_strBg.c_str (),
			EXIGENCE_IMMEDIATE );
		if ( pShowAni != NULL )
			pShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
		m_BtnGet.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnClose.Show ( m_Pnt.x, m_Pnt.y ) ;
	}
	return true ;
}

void CDlgGetMagicStone::OnBtnClose()
{
	this->EnableWindow(false);
}

void CDlgGetMagicStone::OnBtnGet()
{
	CMsgName msg ;
	if ( msg.Create ( GETMAGICSTONE_NAMEACT, "", 0 ) )
		msg.Send () ;
	this->EnableWindow ( false ) ;
}
