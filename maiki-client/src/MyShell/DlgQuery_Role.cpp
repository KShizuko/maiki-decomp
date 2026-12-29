#include "stdafx.h"
#include "MyShell.h"
#include "DlgQuery_Role.h"

#include "Hero.h"
#include "3dRoleData.h"
#include "GameDataSetProvisional.h"
#include "3DRoleDataEx.h"
#include "FeatureHub.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	QRL_MSG_BF			= 0xBF ;
const int	QRL_MSG_CD			= 0xCD ;
const int	QRL_MSG_E5			= 0xE5 ;
const int	QRL_MSG_203			= 0x203 ;
const DWORD	QRL_PROFESSION_NOMANA	= 20 ;
const DWORD	QRL_PROFESSION_SOUL		= 30 ;

static void QrlPlayLayoutSound(CWnd* pWnd, int nID, const char* pszKey)
{
	const char* pszSound = g_objFontScale.GetString ( pWnd, nID, pszKey ) ;
	if ( pszSound && pszSound[0] != 0 )
		RoleDataQuery()->PlaySound ( pszSound, 0, 0, 0, 0, 100 ) ;
}

CDlgQuery_Role::CDlgQuery_Role(CWnd* pParent )
	: CMyDialog(CDlgQuery_Role::IDD, pParent)
{
	m_DlgPnt = CPoint ( 0, 0 ) ;
	m_nShowType = 0 ;
}


void CDlgQuery_Role::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1590, m_StaSoul);
	DDX_Control(pDX, 1591, m_StaSoulTitle);
	DDX_Control(pDX, 2154, m_ImgExpBall);
	DDX_Control(pDX, 2157, m_BtnBuyIcon);
	DDX_Control(pDX, 1398, m_StaBless);
	DDX_Control(pDX, 1397, m_StaBlessTitle);
	DDX_Control(pDX, 2156, m_BtnBless);
	DDX_Control(pDX, 2155, m_BtnDetail);
	DDX_Control(pDX, 1589, m_StaPotencyTitle);
	DDX_Control(pDX, 1588, m_StaPotency);
	DDX_Control(pDX, 1442, m_StaMana);
	DDX_Control(pDX, 1569, m_StaLife);
	DDX_Control(pDX, 1441, m_ImgLansquenet);
	DDX_Control(pDX, 1439, m_ImgNoble);
	DDX_Control(pDX, 1444, m_ImgLansquenetTxt);
	DDX_Control(pDX, 1443, m_ImgNoblesseTxt);
	DDX_Control(pDX, 1438, m_ImgFace);
	DDX_Control(pDX, 1586, m_StaTutorLevTitle);
	DDX_Control(pDX, 1585, m_StaTutorLev);
	DDX_Control(pDX, 1587, m_StaTutorExpTitle);
	DDX_Control(pDX, 1584, m_StaTutorExp);
	DDX_Control(pDX, 1576, m_StaDefTitle);
	DDX_Control(pDX, 1571, m_StaPkTitle);
	DDX_Control(pDX, 1389, m_StaName);
	DDX_Control(pDX, 1575, m_StaManaTitle);
	DDX_Control(pDX, 1579, m_StaMagicDefTitle);
	DDX_Control(pDX, 1578, m_StaMagicDef);
	DDX_Control(pDX, 1577, m_StaMagicAtkTitle);
	DDX_Control(pDX, 1573, m_StaMagicAtk);
	DDX_Control(pDX, 1574, m_StaLifeTitle);
	DDX_Control(pDX, 1440, m_StaLevTitle);
	DDX_Control(pDX, 1583, m_StaHitTitle);
	DDX_Control(pDX, 1582, m_StaHit);
	DDX_Control(pDX, 1581, m_StaDodgeTitle);
	DDX_Control(pDX, 1580, m_StaDodge);
	DDX_Control(pDX, 1396, m_StaFereTitle);
	DDX_Control(pDX, 1483, m_StaAtkTitle);
	DDX_Control(pDX, 1482, m_StaAtk);
	DDX_Control(pDX, 1572, m_StaDef);
	DDX_Control(pDX, IDC_STA_PK, m_StaPk);
	DDX_Control(pDX, IDC_STA_LEV, m_StaLev);
	DDX_Control(pDX, IDC_STA_FERE, m_StaFere);
	DDX_Control(pDX, IDC_STA_FAMOR, m_StaFamor);
}

BEGIN_MESSAGE_MAP(CDlgQuery_Role, CMyDialog)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(2155, OnBtnDetail)
	ON_BN_CLICKED(2156, OnBtnBless)
	ON_BN_CLICKED(2157, OnBtnBuyIcon)
END_MESSAGE_MAP()

BOOL CDlgQuery_Role::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CMyDialog::GetDlgRect ( rect ) ;

	m_StaFamor.Init(rect.left,rect.top);
	m_StaFere.Init(rect.left,rect.top);
	m_StaBless.Init(rect.left,rect.top);
	m_StaLev.Init(rect.left,rect.top);
	m_StaPk.Init(rect.left,rect.top);
	m_StaDef.Init(rect.left,rect.top);
	m_StaTutorLevTitle.Init(rect.left,rect.top,3);
	m_StaTutorLevTitle.SetFontType(1);
	m_StaTutorLevTitle.SetWindowText(GameDataSetQuery()->GetStr(61008));
	m_StaTutorLev.Init(rect.left,rect.top);
	m_StaTutorExpTitle.Init(rect.left,rect.top,3);
	m_StaTutorExpTitle.SetFontType(1);
	m_StaTutorExpTitle.SetWindowText(GameDataSetQuery()->GetStr(61009));
	m_StaTutorExp.Init(rect.left,rect.top);
	m_StaDefTitle.Init(rect.left,rect.top,3);
	m_StaDefTitle.SetFontType(1);
	m_StaDefTitle.SetWindowText(GameDataSetQuery()->GetStr(61010));
	m_StaPkTitle.Init(rect.left,rect.top,3);
	m_StaPkTitle.SetFontType(1);
	m_StaPkTitle.SetWindowText("PK:");
	m_StaName.Init(rect.left,rect.top,0,NULL,"PublicSashName");
	m_StaName.SetStaticPosType(1);
	m_StaManaTitle.Init(rect.left,rect.top,3);
	m_StaManaTitle.SetFontType(1);
	m_StaManaTitle.SetWindowText(GameDataSetQuery()->GetStr(61011));
	m_StaMana.Init(rect.left,rect.top);
	m_StaMagicDefTitle.Init(rect.left,rect.top,3);
	m_StaMagicDefTitle.SetFontType(1);
	m_StaMagicDefTitle.SetWindowText(GameDataSetQuery()->GetStr(61012));
	m_StaMagicDef.Init(rect.left,rect.top);
	m_StaMagicAtkTitle.Init(rect.left,rect.top,3);
	m_StaMagicAtkTitle.SetFontType(1);
	m_StaMagicAtkTitle.SetWindowText(GameDataSetQuery()->GetStr(61013));
	m_StaMagicAtk.Init(rect.left,rect.top);
	m_StaLifeTitle.Init(rect.left,rect.top,3);
	m_StaLifeTitle.SetFontType(1);
	m_StaLifeTitle.SetWindowText(GameDataSetQuery()->GetStr(61014));
	m_StaLife.Init(rect.left,rect.top);
	m_StaLevTitle.Init(rect.left,rect.top,3);
	m_StaLevTitle.SetFontType(1);
	m_StaLevTitle.SetWindowText(GameDataSetQuery()->GetStr(61015));
	m_StaHitTitle.Init(rect.left,rect.top,3);
	m_StaHitTitle.SetFontType(1);
	m_StaHitTitle.SetWindowText("");
	m_StaHit.Init(rect.left,rect.top);
	m_StaDodgeTitle.Init(rect.left,rect.top,3);
	m_StaDodgeTitle.SetFontType(1);
	m_StaDodgeTitle.SetWindowText(GameDataSetQuery()->GetStr(61017));
	m_StaDodge.Init(rect.left,rect.top);
	m_StaFereTitle.Init(rect.left,rect.top,3);
	m_StaFereTitle.SetFontType(1);
	m_StaFereTitle.SetWindowText(GameDataSetQuery()->GetStr(61018));
	m_StaBlessTitle.Init(rect.left,rect.top,3);
	m_StaBlessTitle.SetFontType(1);
	m_StaBlessTitle.SetWindowText(GameDataSetQuery()->GetStr(127025));
	m_StaAtkTitle.Init(rect.left,rect.top,3);
	m_StaAtkTitle.SetFontType(1);
	m_StaAtkTitle.SetWindowText(GameDataSetQuery()->GetStr(61019));
	m_StaAtk.Init(rect.left,rect.top);
	m_StaPotencyTitle.Init(rect.left,rect.top,3);
	m_StaPotencyTitle.SetFontType(1);
	m_StaPotencyTitle.SetWindowText(GameDataSetQuery()->GetStr(110015));
	m_StaPotency.Init(rect.left,rect.top);
	m_StaSoulTitle.Init(rect.left,rect.top,3);
	m_StaSoulTitle.SetFontType(1);
	m_StaSoulTitle.SetWindowText(GameDataSetQuery()->GetStr(146088));
	m_StaSoul.Init(rect.left,rect.top);

	m_ImgNoble.Init(rect.left,rect.top,NULL,2);
	m_ImgLansquenet.Init(rect.left,rect.top,NULL,2);
	m_ImgNoblesseTxt.Init(rect.left,rect.top,NULL,2);
	m_ImgLansquenetTxt.Init(rect.left,rect.top,NULL,2);
	m_ImgFace.Init(rect.left,rect.top,NULL,3);
	m_ImgFace.SetBkOffset(5,5);

	m_BtnDetail.Init(rect.left,rect.top,"PetDetail");
	m_BtnBless.Init(rect.left,rect.top,"PetDetail");
	m_BtnBuyIcon.Init(rect.left,rect.top,"PurIcon",0,0,"NULL",2);
	m_ImgExpBall.Init(rect.left,rect.top,NULL,0);

	return TRUE;
}

void CDlgQuery_Role::Show( int xPos, int yPos )
{
	char strText[64] ;

	CMyDialog::Show () ;

	sprintf ( strText, "%d/%d", g_objHero.GetData ( CPlayer::_PLAYER_LIFE ), g_objHero.GetMaxLife () ) ;
	m_StaLife.SetWindowText ( strText ) ;
	if ( g_objHero.GetProfession () != QRL_PROFESSION_NOMANA )
		sprintf ( strText, "%d/%d", g_objHero.GetData ( CPlayer::_PLAYER_MANA ), g_objHero.GetData13B4 () ) ;
	else
		strcpy ( strText, "0/0" ) ;
	m_StaMana.SetWindowText ( strText ) ;
	sprintf ( strText, "%d", g_objHero.GetTutorExp () / 6 ) ;
	m_StaTutorExp.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetLevTotal (), strText, 10 ) ;
	m_StaPotency.SetWindowText ( strText ) ;
	if ( g_objHero.GetPk () > 0 )
	{
		m_StaPkTitle.EnableWindow ( true ) ;
		m_StaPk.EnableWindow ( true ) ;
		itoa ( g_objHero.GetPk (), strText, 10 ) ;
		m_StaPk.SetWindowText ( strText ) ;
	}
	else
	{
		m_StaPk.EnableWindow ( false ) ;
		m_StaPkTitle.EnableWindow ( false ) ;
	}
	if ( g_objHero.GetProfession () == QRL_PROFESSION_SOUL )
	{
		sprintf ( strText, "%d/%d", g_objHero.GetData ( 3 ), g_objHero.GetData ( 0x11 ) ) ;
		m_StaSoul.SetWindowText ( strText ) ;
		m_StaSoul.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
		m_StaSoulTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	}

	m_StaDef.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaLev.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	if ( m_StaPkTitle.IsWindowEnabled () )
		m_StaPkTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	if ( m_StaPk.IsWindowEnabled () )
		m_StaPk.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFere.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFamor.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTutorLevTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTutorLev.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTutorExpTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaTutorExp.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaDefTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaName.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaManaTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMana.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMagicDefTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMagicDef.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMagicAtkTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaMagicAtk.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaLifeTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaLevTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaLife.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaHitTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaHit.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaDodgeTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaDodge.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaFereTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaAtkTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaAtk.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaPotencyTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_StaPotency.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);

	m_ImgFace.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_ImgNoble.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_ImgLansquenet.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_ImgNoblesseTxt.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_ImgLansquenetTxt.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	m_BtnDetail.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	if ( m_StaBless.IsWindowEnabled () )
	{
		m_StaBless.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
		m_StaBlessTitle.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
		m_BtnBless.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
	}
	m_BtnBuyIcon.Show(m_DlgPnt.x+xPos,m_DlgPnt.y+yPos);
}

LRESULT CDlgQuery_Role::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if ( wParam )
		{
			FeatureHubQuery ()->Send1032_6B () ;
			QrlPlayLayoutSound ( this, IDD, "SoundOpen" ) ;
			m_StaBlessTitle.EnableWindow ( false ) ;
			m_StaBless.EnableWindow ( false ) ;
			m_BtnBless.EnableWindow ( false ) ;
			CDlgQuery_Role::SetRoleInfo () ;
		}
		else
			CDlgQuery_Role::GetParent()->PostMessage(WM_MY_MESSAGE,QRL_MSG_BF,0xC0);
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgQuery_Role::SetRoleInfo ()
{
	char strText[64] ;

	if ( !m_bCreated )
		return ;
	if ( CDlgQuery_Role::GetSafeHwnd () == NULL )
	{
		::LogMsg ( "Control Edit not Create" ) ;
		return ;
	}

	m_ImgFace.InsertImage ( NULL, g_objHero.GetFace (), g_objHero.GetLook (), true ) ;
	m_StaName.SetWindowText ( g_objHero.GetName () ) ;

	itoa ( g_objHero.GetTutorLevel () + 1, strText, 10 ) ;
	m_StaTutorLev.SetWindowText ( strText ) ;
	itoa( g_objHero.GetLev (), strText, 10 ) ;
	m_StaLev.SetWindowText ( strText ) ;

	m_StaFamor.SetWindowText( g_objHero.GetProfessionalName(g_objHero.GetProfession())) ;

	m_StaFere.SetWindowText ( g_objHero.GetMate () ) ;

	itoa ( g_objHero.GetDex (), strText, 10 ) ;
	m_StaDodge.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetMaxAtk (), strText, 10 ) ;
	m_StaAtk.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetDef (), strText, 10 ) ;
	m_StaDef.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetMagicDef (), strText, 10 ) ;
	m_StaMagicDef.SetWindowText ( strText ) ;
	itoa ( g_objHero.GetMaxMagicAtk (), strText, 10 ) ;
	m_StaMagicAtk.SetWindowText ( strText ) ;

	const ChawDetailInfo* pChaw = RoleDataQueryEx ()->GetChawDetail ( g_objHero.GetNobilityRank () ) ;
	if ( pChaw != NULL )
	{
		m_ImgNoble.InsertImage ( ( char* )pChaw->strText[2].c_str () ) ;
		m_ImgNoblesseTxt.InsertImage ( ( char* )pChaw->strText[1].c_str () ) ;
	}
	else
	{
		m_ImgNoble.InsertImage ( "InsigniaNoble01" ) ;
		m_ImgNoblesseTxt.InsertImage ( "NoblesseTxt01" ) ;
	}
	char szImage[64] = "" ;
	sprintf ( szImage, "Lansquenet0%d", g_objHero.GetMercenaryLevel () + 1 ) ;
	m_ImgLansquenet.InsertImage ( szImage ) ;
	sprintf ( szImage, "LansquenetTxt0%d", g_objHero.GetMercenaryLevel () + 1 ) ;
	m_ImgLansquenetTxt.InsertImage ( szImage ) ;
}

void CDlgQuery_Role::SetBlessInfo ()
{
	if ( !m_bCreated )
		return ;
	int nDataD4 = 0 ;
	int nBlessHours = 0 ;
	float fDataDC = 0 ;
	FeatureHubQuery ()->GetDataD4 ( &nDataD4, &nBlessHours, &fDataDC ) ;
	if ( nBlessHours <= 0 )
	{
		if ( m_StaBlessTitle.IsWindowEnabled () )
			m_StaBlessTitle.EnableWindow ( false ) ;
		if ( m_StaBless.IsWindowEnabled () )
			m_StaBless.EnableWindow ( false ) ;
		if ( m_BtnBless.IsWindowEnabled () )
			m_BtnBless.EnableWindow ( false ) ;
		return ;
	}
	if ( !m_StaBlessTitle.IsWindowEnabled () )
		m_StaBlessTitle.EnableWindow ( true ) ;
	if ( !m_StaBless.IsWindowEnabled () )
		m_StaBless.EnableWindow ( true ) ;
	if ( !m_BtnBless.IsWindowEnabled () )
		m_BtnBless.EnableWindow ( true ) ;
	char szText[256] = "" ;
	sprintf ( szText, GameDataSetQuery()->GetStr ( 127035 ), nBlessHours ) ;
	m_StaBless.SetWindowText ( szText ) ;
}

void CDlgQuery_Role::OnMouseMove(UINT nFlags, CPoint point)
{
	LPARAM lParam ;
	lParam = MAKELONG( point.x + m_DlgPnt.x, point.y + m_DlgPnt.y ) ;
	CDlgQuery_Role::GetParent()->PostMessage(WM_MOUSEMOVE,nFlags,lParam);

	CMyDialog::OnMouseMove(nFlags, point);
}

void CDlgQuery_Role::OnBtnDetail()
{
	CDlgQuery_Role::GetParent()->PostMessage(WM_MY_MESSAGE,QRL_MSG_CD,0x10001);
}

void CDlgQuery_Role::OnBtnBless()
{
	CDlgQuery_Role::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE,QRL_MSG_E5,2);
}

void CDlgQuery_Role::OnBtnBuyIcon()
{
	CDlgQuery_Role::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE,QRL_MSG_203,0);
}
