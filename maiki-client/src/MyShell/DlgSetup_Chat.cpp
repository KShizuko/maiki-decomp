#include "stdafx.h"
#include "myshell.h"
#include "DlgSetup_Chat.h"

#include "Gamemsg.h"
#include "3DRoleData.h"
#include "3DRoleDataEx.h"
#include "GameDataSetProvisional.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	SCH_ON_CHAT_LOOK	= 0xDE ;
const int	SCH_CHAT_FONTSIZE	= 9999 ;
const int	SCH_ON_BLACKNAME_ADD	= 0x166 ;
const int	SCH_ON_CUSTOMIZE		= 0x1D9 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;
extern CFont*	g_pGameFont ;

static void SchPlaySoundEvent(int nEvent)
{
	IRoleData* pRoleData = RoleDataQuery();
	IRoleData* pRoleData2 = RoleDataQuery();
	pRoleData2->PlaySound(pRoleData->GetSoundEvent(nEvent), 0, 0, 0, 0, 100);
}

CDlgSetup_Chat::CDlgSetup_Chat(CWnd* pParent )
	: CMyDialog(CDlgSetup_Chat::IDD, pParent)
{
	m_usCurChannel = 0 ;
	m_bColorImg = false;
	m_nChatSetMode = 0;
	m_nCurBlackName = 0;
	m_nColorLog[0] = 3;
	m_nColorLog[1] = 3;
	m_nColorLog[2] = 3;
	m_nColorLog[3] = 3;
	m_nColorLog[4] = 3;
	m_dwColor[0] = 0xff8000 ;
	m_dwColor[1] = 0xFF0000 ;
	m_dwColor[2] = 0x008080 ;
	m_dwColor[3] = 0xffff00 ;
	m_dwColor[4] = 0x808000 ;
	m_dwColor[5] = 0xff0080 ;
	m_dwColor[6] = 0x00ff00 ;
	m_dwColor[7] = 0x8000ff ;
	m_dwColor[8] = 0x0080ff ;
	m_dwColor[9] = 0xffffff ;
	m_setFontSize.clear () ;
	m_setFontName.clear () ;
	m_nCurFontSize = 0 ;
	m_nCurFontName = 0 ;
	m_dwBlackNameData = 0 ;
	memset ( m_szBlackName, 0, sizeof ( m_szBlackName ) ) ;
}


void CDlgSetup_Chat::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 1631, m_BtnCustomize);
	DDX_Control(pDX, IDC_BTN_CHANNELSET, m_BtnChannelSet);
	DDX_Control(pDX, 1630, m_ImgFontSet);
	DDX_Control(pDX, 2268, m_StaFontSize);
	DDX_Control(pDX, 2269, m_StaFontName);
	DDX_Control(pDX, 1629, m_ChkChatBg);
	DDX_Control(pDX, 1193, m_BtnFontSizeAdd);
	DDX_Control(pDX, 1192, m_BtnFontSizeSub);
	DDX_Control(pDX, 1195, m_BtnFontNameAdd);
	DDX_Control(pDX, 1194, m_BtnFontNameSub);
	DDX_Control(pDX, 1628, m_ChkName8);
	DDX_Control(pDX, 1627, m_ChkName7);
	DDX_Control(pDX, 1479, m_SliderBlackName);
	DDX_Control(pDX, 1477, m_BtnBlackNameUp);
	DDX_Control(pDX, 1478, m_BtnBlackNameDown);
	DDX_Control(pDX, 1912, m_GridColor);
	DDX_Control(pDX, 1626, m_ImgBlackName);
	DDX_Control(pDX, 1625, m_ImgChannel);
	DDX_Control(pDX, 1624, m_ImgColor);
	DDX_Control(pDX, IDC_CHK_NAME6, m_ChkName6);
	DDX_Control(pDX, IDC_CHK_NAME5, m_ChkName5);
	DDX_Control(pDX, IDC_CHK_NAME4, m_ChkName4);
	DDX_Control(pDX, IDC_CHK_NAME3, m_ChkName3);
	DDX_Control(pDX, IDC_CHK_NAME2, m_ChkName2);
	DDX_Control(pDX, IDC_CHK_NAME1, m_ChkName1);
	DDX_Control(pDX, IDC_EDIT_BLACKNAME, m_EditBlackName);
	DDX_Control(pDX, IDC_BTN_DELBLACKNAME, m_BtnDelBlackName);
	DDX_Control(pDX, IDC_BTN_BLACKNAME, m_BtnBlackName);
	DDX_Control(pDX, IDC_BTN_ADDBLACKNAME, m_BtnAddBlackName);
	DDX_Control(pDX, IDC_CHK_TEAM, m_ChkTeam);
	DDX_Control(pDX, IDC_CHK_SEC, m_ChkSec);
	DDX_Control(pDX, IDC_CHK_PUB, m_ChkPub);
	DDX_Control(pDX, IDC_CHK_FRIEND, m_ChkFriend);
	DDX_Control(pDX, IDC_CHK_BAN, m_ChkBan);
	DDX_Control(pDX, IDC_BTN_COLORSET, m_BtnColorSet);
	DDX_Control(pDX, IDC_BTN_COLOR1, m_ImgColor1);
	DDX_Control(pDX, IDC_BTN_COLOR2, m_ImgColor2);
	DDX_Control(pDX, IDC_BTN_COLOR3, m_ImgColor3);
	DDX_Control(pDX, IDC_BTN_COLOR4, m_ImgColor4);
	DDX_Control(pDX, IDC_BTN_COLOR5, m_ImgColor5);
	DDX_Control(pDX, IDC_BTN_COLOR6, m_ImgColor6);
	DDX_Control(pDX, IDC_BTN_COLOR7, m_ImgColor7);
	DDX_Control(pDX, IDC_BTN_COLOR8, m_ImgColor8);
	DDX_Control(pDX, IDC_BTN_COLOR9, m_ImgColor9);
	DDX_Control(pDX, IDC_BTN_COLOR10, m_ImgColor10);
	DDX_Control(pDX, IDC_BTN_FRIEND, m_ImgFriend);
	DDX_Control(pDX, IDC_BTN_PUB, m_ImgPub);
	DDX_Control(pDX, IDC_BTN_SEC, m_ImgSec);
	DDX_Control(pDX, IDC_BTN_TEAM, m_ImgTeam);
	DDX_Control(pDX, IDC_BTN_BAN, m_ImgBan);
}

BEGIN_MESSAGE_MAP(CDlgSetup_Chat, CMyDialog)
	ON_BN_CLICKED(IDC_BTN_BAN, OnBtnBan)
	ON_BN_CLICKED(IDC_BTN_COLOR1, OnBtnColor1)
	ON_BN_CLICKED(IDC_BTN_COLOR10, OnBtnColor10)
	ON_BN_CLICKED(IDC_BTN_COLOR2, OnBtnColor2)
	ON_BN_CLICKED(IDC_BTN_COLOR3, OnBtnColor3)
	ON_BN_CLICKED(IDC_BTN_COLOR4, OnBtnColor4)
	ON_BN_CLICKED(IDC_BTN_COLOR5, OnBtnColor5)
	ON_BN_CLICKED(IDC_BTN_COLOR6, OnBtnColor6)
	ON_BN_CLICKED(IDC_BTN_COLOR7, OnBtnColor7)
	ON_BN_CLICKED(IDC_BTN_COLOR8, OnBtnColor8)
	ON_BN_CLICKED(IDC_BTN_COLOR9, OnBtnColor9)
	ON_BN_CLICKED(IDC_BTN_FRIEND, OnBtnFriend)
	ON_BN_CLICKED(IDC_BTN_PUB, OnBtnPub)
	ON_BN_CLICKED(IDC_BTN_SEC, OnBtnSec)
	ON_BN_CLICKED(IDC_BTN_TEAM, OnBtnTeam)
	ON_BN_CLICKED(IDC_BTN_CHANNELSET, OnBtnChannelset)
	ON_BN_CLICKED(IDC_BTN_COLORSET, OnBtnColorset)
	ON_BN_CLICKED(IDC_CHK_BAN, OnChkBan)
	ON_BN_CLICKED(IDC_CHK_FRIEND, OnChkFriend)
	ON_BN_CLICKED(IDC_CHK_PUB, OnChkPub)
	ON_BN_CLICKED(IDC_CHK_SEC, OnChkSec)
	ON_BN_CLICKED(IDC_CHK_TEAM, OnChkTeam)
	ON_BN_CLICKED(IDC_BTN_ADDBLACKNAME, OnBtnAddblackname)
	ON_BN_CLICKED(IDC_BTN_BLACKNAME, OnBtnBlackname)
	ON_BN_CLICKED(IDC_BTN_CHATLOG, OnBtnChatlog)
	ON_BN_CLICKED(IDC_BTN_DELBLACKNAME, OnBtnDelblackname)
	ON_BN_CLICKED(IDC_CHK_NAME1, OnChkName1)
	ON_BN_CLICKED(IDC_CHK_NAME2, OnChkName2)
	ON_BN_CLICKED(IDC_CHK_NAME3, OnChkName3)
	ON_BN_CLICKED(IDC_CHK_NAME4, OnChkName4)
	ON_BN_CLICKED(IDC_CHK_NAME5, OnChkName5)
	ON_BN_CLICKED(IDC_CHK_NAME6, OnChkName6)
	ON_BN_CLICKED(1477, OnBtnBlackNameUp)
	ON_BN_CLICKED(1478, OnBtnBlackNameDown)
	ON_BN_CLICKED(1627, OnChkName7)
	ON_BN_CLICKED(1628, OnChkName8)
	ON_BN_CLICKED(1194, OnBtnFontNameSub)
	ON_BN_CLICKED(1195, OnBtnFontNameAdd)
	ON_BN_CLICKED(1192, OnBtnFontSizeSub)
	ON_BN_CLICKED(1193, OnBtnFontSizeAdd)
	ON_BN_CLICKED(1629, OnChkChatBg)
	ON_BN_CLICKED(1631, OnBtnCustomize)
END_MESSAGE_MAP()

LRESULT CDlgSetup_Chat::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	if ( message == WM_ENABLE )
	{
		if (wParam)
		{
			m_nBlackNameTop = 0 ;
			CDlgSetup_Chat::SetChatMode();
			CDlgSetup_Chat::SetChannelStatusAll () ;
		}
		m_dwBlackNameData = 0 ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

void CDlgSetup_Chat::SetChannelStatusAll()
{
	g_objGameMsg.SetChannelStatus ( _TXTATR_TEAM, m_ChkTeam.GetCheckValue () ) ;
	g_objGameMsg.SetChannelStatus ( _TXTATR_SYNDICATE, m_ChkBan.GetCheckValue () ) ;
	g_objGameMsg.SetPrivateChannelStatusExceptFriend ( m_ChkSec.GetCheckValue () ) ;
	g_objGameMsg.SetChannelStatus ( _TXTATR_TALK, m_ChkPub.GetCheckValue () ) ;
	g_objGameMsg.SetChannelStatus ( _TXTATR_FRIEND, m_ChkFriend.GetCheckValue () ) ;
}

void CDlgSetup_Chat::ResetData()
{
	m_ChkPub.SetCheckValue(1);
	m_ChkFriend.SetCheckValue(1);
	m_ChkSec.SetCheckValue(1);
	m_ChkTeam.SetCheckValue(1);
	m_ChkBan.SetCheckValue(1);
	m_BtnColorSet.SetCheckValue(1);
	m_ChkChatBg.SetCheckValue(0);
	int nAmount = 1 ;
	sscanf ( GameDataSetQuery()->GetStr ( 128000 ), "%d", &nAmount ) ;
	m_setFontSize.clear () ;
	m_setFontName.clear () ;
	for ( int i = 0; i < nAmount; i++ )
	{
		char szFont[256] ;
		strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
		int nFontSize = 7 ;
		if ( 2 == sscanf ( GameDataSetQuery()->GetStr ( 128001 + i ), "%d %s", &nFontSize, szFont ) )
		{
			unsigned short usFontSize = (unsigned short)nFontSize ;
			if ( usFontSize > 9 )
				usFontSize = 9 ;
			else if ( usFontSize < 5 )
				usFontSize = 5 ;
			std::string strFont = szFont ;
			m_setFontSize.push_back ( usFontSize ) ;
			if ( strcmp ( szFont, "NULL" ) != 0 )
				m_setFontName.push_back ( strFont ) ;
		}
	}
	if ( m_setFontSize.empty () )
	{
		::LogMsg ( "DlgSetup_Chat Font Type Not Define. Default Set To 7" ) ;
		unsigned short usDefault = 7 ;
		m_setFontSize.push_back ( usDefault ) ;
	}
}

BOOL CDlgSetup_Chat::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgSetup_Chat::GetDlgRect(rect);
	CMyDialog::AddKeyDlg ( this ) ;

	m_ImgColor1.Init(rect.left,rect.top,"Color1",2);
	m_ImgColor2.Init(rect.left,rect.top,"Color2",2);
	m_ImgColor3.Init(rect.left,rect.top,"Color3",2);
	m_ImgColor4.Init(rect.left,rect.top,"Color4",2);
	m_ImgColor5.Init(rect.left,rect.top,"Color5",2);
	m_ImgColor6.Init(rect.left,rect.top,"Color6",2);
	m_ImgColor7.Init(rect.left,rect.top,"Color7",2);
	m_ImgColor8.Init(rect.left,rect.top,"Color8",2);
	m_ImgColor9.Init(rect.left,rect.top,"Color9",2);
	m_ImgColor10.Init(rect.left,rect.top,"Color10",2);
	m_ImgColor.Init(rect.left,rect.top,"DialogSetChat1",2);
	m_ImgChannel.Init(rect.left,rect.top,"DialogSetChat2",2);
	m_ImgBlackName.Init(rect.left,rect.top,"BlackNameEnter",2);
	EnableColorImg(false);

	m_ImgPub.Init(rect.left,rect.top);
	m_ImgFriend.Init(rect.left,rect.top);
	m_ImgSec.Init(rect.left,rect.top);
	m_ImgTeam.Init(rect.left,rect.top);
	m_ImgBan.Init(rect.left,rect.top);

	m_ChkPub.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkFriend.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkSec.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkTeam.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_ChkBan.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");

	m_ChkName1.Init(rect.left,rect.top,"",2);
	m_ChkName1.SetStaticMode();
	m_ChkName2.Init(rect.left,rect.top,"",2);
	m_ChkName2.SetStaticMode();
	m_ChkName3.Init(rect.left,rect.top,"",2);
	m_ChkName3.SetStaticMode();
	m_ChkName4.Init(rect.left,rect.top,"",2);
	m_ChkName4.SetStaticMode();
	m_ChkName5.Init(rect.left,rect.top,"",2);
	m_ChkName5.SetStaticMode();
	m_ChkName6.Init(rect.left,rect.top,"",2);
	m_ChkName6.SetStaticMode();
	m_ChkName7.Init(rect.left,rect.top,"",2);
	m_ChkName7.SetStaticMode();
	m_ChkName8.Init(rect.left,rect.top,"",2);
	m_ChkName8.SetStaticMode();

	m_BtnChannelSet.Init(rect.left, rect.top,"FontSetup",2);
	m_BtnBlackName.Init(rect.left,rect.top,"DlgSetChatBlackBtn",2);
	m_BtnDelBlackName.Init(rect.left,rect.top,"DelEnemyBtn");
	m_BtnAddBlackName.Init(rect.left,rect.top,"DlgSetChatAddBtn");
	m_BtnBlackNameUp.Init(rect.left,rect.top,"PublicBtnPageU");
	m_BtnBlackNameDown.Init(rect.left,rect.top,"PublicBtnPageD");
	m_BtnCustomize.Init(rect.left,rect.top,"Customize");
	m_BtnColorSet.Init(rect.left, rect.top,"DlgSetChatSetBtn",2);
	m_EditBlackName.Init(rect.left,rect.top);
	m_EditBlackName.SetLimitText(15);
	m_EditBlackName.EnableWindow(false);

	m_ImgFontSet.Init(rect.left,rect.top,"Fontsetup01",2);
	m_StaFontSize.Init(rect.left,rect.top);
	m_StaFontName.Init(rect.left,rect.top);
	m_ChkChatBg.Init(rect.left,rect.top,"PublicBtnChecked",2,"SetupSash1");
	m_BtnFontSizeAdd.Init(rect.left,rect.top,"PublicSelectR");
	m_BtnFontSizeAdd.SetTipShow((char*)GameDataSetQuery()->GetStr(129003), 0xffffff);
	m_BtnFontSizeAdd.SetTipPos(0, 5);
	m_BtnFontSizeSub.Init(rect.left,rect.top,"PublicSelectL");
	m_BtnFontSizeSub.SetTipShow((char*)GameDataSetQuery()->GetStr(129003), 0xffffff);
	m_BtnFontSizeSub.SetTipPos(0, 5);
	m_BtnFontNameAdd.Init(rect.left,rect.top,"PublicSelectR");
	m_BtnFontNameAdd.SetTipShow((char*)GameDataSetQuery()->GetStr(129004), 0xffffff);
	m_BtnFontNameAdd.SetTipPos(0, 5);
	m_BtnFontNameSub.Init(rect.left,rect.top,"PublicSelectL");
	m_BtnFontNameSub.SetTipShow((char*)GameDataSetQuery()->GetStr(129004), 0xffffff);
	m_BtnFontNameSub.SetTipPos(0, 5);
	m_SliderBlackName.Init(rect.left,rect.top,"PublicBtnDrag",1,"ListPageSash");
	m_SliderBlackName.SetOffset(3, 12);
	m_SliderBlackName.SetSliderWidth(143);
	m_SliderBlackName.SetMaxValue(100);

	char szBuf[64] ;
	if ( m_setFontSize.size () > 0 )
	{
		if ( m_nCurFontSize < 0 || ( UINT )m_nCurFontSize >= m_setFontSize.size () )
			m_nCurFontSize = 0 ;
		sprintf ( szBuf, "%d", m_setFontSize[m_nCurFontSize] * 2 ) ;
		m_StaFontSize.SetWindowText ( szBuf ) ;
	}
	if ( m_setFontName.size () > 0 )
	{
		if ( m_nCurFontName < 0 || ( UINT )m_nCurFontName >= m_setFontName.size () )
			m_nCurFontName = 0 ;
		sprintf ( szBuf, "%s", m_setFontName[m_nCurFontName].c_str () ) ;
		m_StaFontName.SetWindowText ( szBuf ) ;
	}
	return TRUE;
}

void CDlgSetup_Chat::Show(int x, int y)
{
	CMyDialog::Show () ;
	if (m_bShow)
	{
		m_BtnColorSet.Show(m_Pnt.x +x, m_Pnt.y +y );
		m_BtnBlackName.Show(m_Pnt.x +x,m_Pnt.y +y );
		m_BtnChannelSet.Show(m_Pnt.x +x, m_Pnt.y +y );
		if (m_nChatSetMode == 0)
		{
			m_ImgColor.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgChannel.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgPub.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgFriend.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgTeam.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgSec.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgBan.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ChkPub.Show(m_Pnt.x +x, m_Pnt.y +y );
			m_ChkFriend.Show(m_Pnt.x +x, m_Pnt.y +y );
			m_ChkTeam.Show(m_Pnt.x +x, m_Pnt.y +y );
			m_ChkSec.Show(m_Pnt.x +x, m_Pnt.y +y );
			m_ChkBan.Show(m_Pnt.x +x, m_Pnt.y +y );
			m_BtnCustomize.Show(m_Pnt.x +x, m_Pnt.y +y );
			if (m_bColorImg)
			{
				m_ImgColor1.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor2.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor3.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor4.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor5.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor6.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor7.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor8.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor9.Show(m_Pnt.x+x,m_Pnt.y+y);
				m_ImgColor10.Show(m_Pnt.x+x,m_Pnt.y+y);
			}
		}
		else if(m_nChatSetMode == 1)
		{
			m_ImgFontSet.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_StaFontSize.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_StaFontName.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ChkChatBg.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnFontNameAdd.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnFontNameSub.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnFontSizeAdd.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnFontSizeSub.Show(m_Pnt.x+x,m_Pnt.y+y);
		}
		else if (m_nChatSetMode == 2)
		{
			if (m_ChkName1.IsWindowEnabled())
				m_ChkName1.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName2.IsWindowEnabled())
				m_ChkName2.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName3.IsWindowEnabled())
				m_ChkName3.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName4.IsWindowEnabled())
				m_ChkName4.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName5.IsWindowEnabled())
				m_ChkName5.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName6.IsWindowEnabled())
				m_ChkName6.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName7.IsWindowEnabled())
				m_ChkName7.Show(m_Pnt.x+x,m_Pnt.y+y);
			if (m_ChkName8.IsWindowEnabled())
				m_ChkName8.Show(m_Pnt.x+x,m_Pnt.y+y);

			m_BtnAddBlackName.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnDelBlackName.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_ImgBlackName.Show(m_Pnt.x+x,m_Pnt.y+y);

			m_EditBlackName.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnBlackNameUp.Show(m_Pnt.x+x,m_Pnt.y+y);
			m_BtnBlackNameDown.Show(m_Pnt.x+x,m_Pnt.y+y);
		}
	}
}

void CDlgSetup_Chat::OnBtnBan()
{
	if (!m_bColorImg)
	{
		CDlgSetup_Chat::EnableColorImg(true);
	}
	m_usCurChannel = _TXTATR_SYNDICATE ;
}

void CDlgSetup_Chat::OnBtnColor1()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[0] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 360 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}
}

void CDlgSetup_Chat::OnBtnColor10()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[9] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 369 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}
}

void CDlgSetup_Chat::OnBtnColor2()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[1] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 361 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}
}

void CDlgSetup_Chat::OnBtnColor3()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[2] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 362 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor4()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[3] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 363 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor5()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[4] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 364 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor6()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[5] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 365 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor7()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[6] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 366 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor8()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[7] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 367 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnColor9()
{
	if ( m_bColorImg )
	{
		g_objGameMsg.SetChannelColor ( m_usCurChannel, m_dwColor[8] ) ;
		CDlgSetup_Chat::ChangeColorImg ( 368 ) ;
		CDlgSetup_Chat::EnableColorImg(false);
	}

}

void CDlgSetup_Chat::OnBtnFriend()
{
	if (!m_bColorImg)
	{
		CDlgSetup_Chat::EnableColorImg(true);
	}
	m_usCurChannel = _TXTATR_FRIEND ;
}

void CDlgSetup_Chat::OnBtnPub()
{
	if (!m_bColorImg)
	{
		CDlgSetup_Chat::EnableColorImg(true);
	}
	m_usCurChannel = _TXTATR_TALK ;
}

void CDlgSetup_Chat::OnBtnSec()
{
	if (!m_bColorImg)
	{
		CDlgSetup_Chat::EnableColorImg(true);
	}
	m_usCurChannel = _TXTATR_PRIVATE ;
}

void CDlgSetup_Chat::OnBtnTeam()
{
	if (!m_bColorImg)
	{
		CDlgSetup_Chat::EnableColorImg(true);
	}
	m_usCurChannel = _TXTATR_TEAM ;
}

void CDlgSetup_Chat::EnableColorImg(BOOL bFlag)
{
	m_ImgColor1.EnableWindow(bFlag);
	m_ImgColor2.EnableWindow(bFlag);
	m_ImgColor3.EnableWindow(bFlag);
	m_ImgColor4.EnableWindow(bFlag);
	m_ImgColor5.EnableWindow(bFlag);
	m_ImgColor6.EnableWindow(bFlag);
	m_ImgColor7.EnableWindow(bFlag);
	m_ImgColor8.EnableWindow(bFlag);
	m_ImgColor9.EnableWindow(bFlag);
	m_ImgColor10.EnableWindow(bFlag);
	m_bColorImg = bFlag ;
}

void CDlgSetup_Chat::ChangeColorImg(int nColorIndex)
{
	char strImg[16] ;
	sprintf ( strImg, "Image%d", nColorIndex ) ;
	switch ( m_usCurChannel )
	{
	case _TXTATR_TALK:
		m_ImgPub.InsertImage ( strImg ) ;
		m_nColorLog[0] = nColorIndex % 10 ;
		break ;
	case _TXTATR_FRIEND:
		m_ImgFriend.InsertImage ( strImg ) ;
		m_nColorLog[1] = nColorIndex % 10 ;
		break ;
	case _TXTATR_SYNDICATE:
		m_ImgBan.InsertImage ( strImg ) ;
		m_nColorLog[2] = nColorIndex % 10 ;
		break ;
	case _TXTATR_TEAM:
		m_ImgTeam.InsertImage ( strImg ) ;
		m_nColorLog[3] = nColorIndex % 10 ;
		break ;
	case _TXTATR_PRIVATE:
		m_ImgSec.InsertImage ( strImg ) ;
		m_nColorLog[4] = nColorIndex % 10 ;
		break ;
	}
}

void CDlgSetup_Chat::OnBtnChannelset()
{
	if (m_nChatSetMode != 1)
	{
		m_nChatSetMode = 1;
		CDlgSetup_Chat::SetChatMode();
	}
	else
		m_BtnChannelSet.SetCheckValue(1);
}

void CDlgSetup_Chat::OnBtnColorset()
{
	if (m_nChatSetMode != 0)
	{
		m_nChatSetMode = 0;
		CDlgSetup_Chat::SetChatMode();
	}
	else
		m_BtnColorSet.SetCheckValue(1);
}

void CDlgSetup_Chat::SetChatMode()
{
	CDlgSetup_Chat::EnableColorImg(false);

	m_ImgPub.EnableWindow(false);
	m_ImgSec.EnableWindow(false);
	m_ImgTeam.EnableWindow(false);
	m_ImgBan.EnableWindow(false);
	m_ImgFriend.EnableWindow(false);

	m_ChkPub.EnableWindow(false);
	m_ChkFriend.EnableWindow(false);
	m_ChkSec.EnableWindow(false);
	m_ChkBan.EnableWindow(false);
	m_ChkTeam.EnableWindow(false);

	m_BtnAddBlackName.EnableWindow(false);
	m_BtnDelBlackName.EnableWindow(false);
	m_EditBlackName.EnableWindow(false);

	m_ChkName1.EnableWindow(false);
	m_ChkName2.EnableWindow(false);
	m_ChkName3.EnableWindow(false);
	m_ChkName4.EnableWindow(false);
	m_ChkName5.EnableWindow(false);
	m_ChkName6.EnableWindow(false);
	m_ChkName7.EnableWindow(false);
	m_ChkName8.EnableWindow(false);

	m_ImgColor.EnableWindow(false);
	m_ImgChannel.EnableWindow(false);
	m_ImgBlackName.EnableWindow(false);
	m_BtnBlackNameUp.EnableWindow(false);
	m_BtnBlackNameDown.EnableWindow(false);
	m_SliderBlackName.EnableWindow(false);

	m_ImgFontSet.EnableWindow(false);
	m_StaFontSize.EnableWindow(false);
	m_StaFontName.EnableWindow(false);
	m_ChkChatBg.EnableWindow(false);
	m_BtnFontSizeAdd.EnableWindow(false);
	m_BtnFontSizeSub.EnableWindow(false);
	m_BtnFontNameAdd.EnableWindow(false);
	m_BtnFontNameSub.EnableWindow(false);

	switch(m_nChatSetMode)
	{
	case 0:
		m_ImgPub.EnableWindow();
		m_ImgSec.EnableWindow();
		m_ImgTeam.EnableWindow();
		m_ImgBan.EnableWindow();
		m_ImgFriend.EnableWindow();

		m_BtnChannelSet.SetCheckValue(0);
		m_BtnBlackName.SetCheckValue(0);
		m_BtnColorSet.SetCheckValue(1);

		m_ChkPub.EnableWindow();
		m_ChkFriend.EnableWindow();
		m_ChkSec.EnableWindow();
		m_ChkBan.EnableWindow();
		m_ChkTeam.EnableWindow();
		m_ImgColor.EnableWindow();
		m_ImgChannel.EnableWindow();
		break;
	case 1:
		m_ImgFontSet.EnableWindow();
		m_StaFontSize.EnableWindow();
		m_StaFontName.EnableWindow();
		m_ChkChatBg.EnableWindow();
		m_BtnFontSizeAdd.EnableWindow();
		m_BtnFontSizeSub.EnableWindow();
		m_BtnFontNameAdd.EnableWindow();
		m_BtnFontNameSub.EnableWindow();

		m_BtnChannelSet.SetCheckValue(1);
		m_BtnBlackName.SetCheckValue(0);
		m_BtnColorSet.SetCheckValue(0);
		break;
	case 2:
		m_ImgBlackName.EnableWindow();
		m_BtnAddBlackName.EnableWindow();
		m_BtnDelBlackName.EnableWindow();
		m_EditBlackName.EnableWindow();

		m_ChkName1.EnableWindow();
		m_ChkName2.EnableWindow();
		m_ChkName3.EnableWindow();
		m_ChkName4.EnableWindow();
		m_ChkName5.EnableWindow();
		m_ChkName6.EnableWindow();
		m_ChkName7.EnableWindow();
		m_ChkName8.EnableWindow();

		m_BtnChannelSet.SetCheckValue(0);
		m_BtnBlackName.SetCheckValue(1);
		m_BtnColorSet.SetCheckValue(0);

		SetBlackNameStatic();
		m_BtnBlackNameUp.EnableWindow();
		m_BtnBlackNameDown.EnableWindow();
		m_SliderBlackName.EnableWindow();
		break;
	default:
		break;
	}
}

void CDlgSetup_Chat::OnChkBan()
{
	if(m_ChkBan.GetCheckValue())
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61137 ), GameDataSetQuery()->GetStr ( 61139 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_SYNDICATE,true);
	}
	else
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61138 ), GameDataSetQuery()->GetStr ( 61139 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_SYNDICATE,false);
	}
}

void CDlgSetup_Chat::OnChkFriend()
{
	if(m_ChkFriend.GetCheckValue())
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61137 ), GameDataSetQuery()->GetStr ( 61140 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_FRIEND,true);
	}
	else
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61138 ), GameDataSetQuery()->GetStr ( 61140 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_FRIEND,false);
	}
}

void CDlgSetup_Chat::OnChkPub()
{
	if(m_ChkPub.GetCheckValue())
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61137 ), GameDataSetQuery()->GetStr ( 61141 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_TALK,true);
	}
	else
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61138 ), GameDataSetQuery()->GetStr ( 61141 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_TALK,false);
	}
}

void CDlgSetup_Chat::OnChkSec()
{
	if(m_ChkSec.GetCheckValue())
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61137 ), GameDataSetQuery()->GetStr ( 61142 ) ) ;
		g_objGameMsg.SetPrivateChannelStatusExceptFriend(true);
	}
	else
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61138 ), GameDataSetQuery()->GetStr ( 61142 ) ) ;
		g_objGameMsg.SetPrivateChannelStatusExceptFriend(false);
	}
}

void CDlgSetup_Chat::OnChkTeam()
{
	if(m_ChkTeam.GetCheckValue())
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61137 ), GameDataSetQuery()->GetStr ( 61143 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_TEAM,true);
	}
	else
	{
		g_objGameMsg.AddMsg ( _TXTATR_SYSTEM, GameDataSetQuery()->GetStr ( 61138 ), GameDataSetQuery()->GetStr ( 61143 ) ) ;
		g_objGameMsg.SetChannelStatus(_TXTATR_TEAM,false);
	}
}

void CDlgSetup_Chat::SetBlackNameEdit(const char* pszName, DWORD dwData)
{
	CDlgSetup_Chat::OnBtnBlackname () ;
	m_EditBlackName.SetWindowText ( pszName ) ;
	m_dwBlackNameData = dwData ;
}

void CDlgSetup_Chat::OnBtnAddblackname()
{
	memset ( m_szBlackName, 0, sizeof ( m_szBlackName ) ) ;
	m_EditBlackName.GetWindowText(m_szBlackName,16);
	if(!StringCheck(m_szBlackName))
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 100500 ), _TXTATR_SYSTEM, 0xff0000, _TXT_NORMAL, false ) ;
		m_EditBlackName.SetWindowText ( NULL ) ;
		return;
	}
	if (strlen(m_szBlackName)>0)
	{
		CDlgSetup_Chat::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SCH_ON_BLACKNAME_ADD, 0 ) ;
	}
}

void CDlgSetup_Chat::AddBlackNameConfirmed()
{
	if ( gpDlgShell )
		SchPlaySoundEvent ( 10028 ) ;
	m_EditBlackName.SetWindowText("");
	g_objGameMsg.AddBlackName(m_szBlackName, m_dwBlackNameData);
	SetBlackNameStatic();
}

void CDlgSetup_Chat::OnBtnBlackname()
{
	if (m_nChatSetMode != 2)
	{
		m_nChatSetMode = 2;
		CDlgSetup_Chat::SetChatMode();
	}
	else
		m_BtnBlackName.SetCheckValue(1);
}

void CDlgSetup_Chat::OnBtnChatlog()
{
}

void CDlgSetup_Chat::OnBtnDelblackname()
{
	if (m_nCurBlackName >0)
	{
		if ( gpDlgShell )
			SchPlaySoundEvent ( 10029 ) ;
		g_objGameMsg.DelBlackName(m_nCurBlackName-1);
		SetBlackNameStatic();
	}
}

void CDlgSetup_Chat::SetBlackNameStatic()
{
	m_ChkName1.EnableWindow(false);
	m_ChkName1.SetCheckValue(0);
	m_ChkName2.EnableWindow(false);
	m_ChkName2.SetCheckValue(0);
	m_ChkName3.EnableWindow(false);
	m_ChkName3.SetCheckValue(0);
	m_ChkName4.EnableWindow(false);
	m_ChkName4.SetCheckValue(0);
	m_ChkName5.EnableWindow(false);
	m_ChkName5.SetCheckValue(0);
	m_ChkName6.EnableWindow(false);
	m_ChkName6.SetCheckValue(0);
	m_ChkName7.EnableWindow(false);
	m_ChkName7.SetCheckValue(0);
	m_ChkName8.EnableWindow(false);
	m_ChkName8.SetCheckValue(0);
	m_nCurBlackName = 0;
	int nAmount = g_objGameMsg.GetBlackNameAmount();
	for(int i=m_nBlackNameTop;i<nAmount;i++)
	{
		switch(i - m_nBlackNameTop)
		{
		case 0:
			m_ChkName1.SetWindowText(g_objGameMsg.GetBlackNameByIndex(0));
			m_ChkName1.EnableWindow();
			break;
		case 1:
			m_ChkName2.SetWindowText(g_objGameMsg.GetBlackNameByIndex(1));
			m_ChkName2.EnableWindow();
			break;
		case 2:
			m_ChkName3.SetWindowText(g_objGameMsg.GetBlackNameByIndex(2));
			m_ChkName3.EnableWindow();
			break;
		case 3:
			m_ChkName4.SetWindowText(g_objGameMsg.GetBlackNameByIndex(3));
			m_ChkName4.EnableWindow();
			break;
		case 4:
			m_ChkName5.SetWindowText(g_objGameMsg.GetBlackNameByIndex(4));
			m_ChkName5.EnableWindow();
			break;
		case 5:
			m_ChkName6.SetWindowText(g_objGameMsg.GetBlackNameByIndex(5));
			m_ChkName6.EnableWindow();
			break;
		case 6:
			m_ChkName7.SetWindowText(g_objGameMsg.GetBlackNameByIndex(6));
			m_ChkName7.EnableWindow();
			break;
		case 7:
			m_ChkName8.SetWindowText(g_objGameMsg.GetBlackNameByIndex(7));
			m_ChkName8.EnableWindow();
			break;
		default:
			break;
		}
	}
}

void CDlgSetup_Chat::PopupCurNameChk()
{
	switch(m_nCurBlackName)
	{
	case 1:
		m_ChkName1.SetCheckValue(0);
		break;
	case 2:
		m_ChkName2.SetCheckValue(0);
		break;
	case 3:
		m_ChkName3.SetCheckValue(0);
		break;
	case 4:
		m_ChkName4.SetCheckValue(0);
		break;
	case 5:
		m_ChkName5.SetCheckValue(0);
		break;
	case 6:
		m_ChkName6.SetCheckValue(0);
		break;
	case 7:
		m_ChkName7.SetCheckValue(0);
		break;
	case 8:
		m_ChkName8.SetCheckValue(0);
		break;
	default:
		break;
	}
}

void CDlgSetup_Chat::OnChkName1()
{
	if (m_ChkName1.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 1;
	}
	else
		m_ChkName1.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName2()
{
	if (m_ChkName2.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 2;
	}
	else
		m_ChkName2.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName3()
{
	if (m_ChkName3.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 3;
	}
	else
		m_ChkName3.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName4()
{
	if (m_ChkName4.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 4;
	}
	else
		m_ChkName4.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName5()
{
	if (m_ChkName5.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 5;
	}
	else
		m_ChkName5.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName6()
{
	if (m_ChkName6.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 6;
	}
	else
		m_ChkName6.SetCheckValue(1);
}

void CDlgSetup_Chat::OnBtnBlackNameUp()
{
	if ( m_nBlackNameTop > 0 )
	{
		m_nBlackNameTop -= 8 ;
		CDlgSetup_Chat::SetBlackNameStatic () ;
	}
}

void CDlgSetup_Chat::OnBtnBlackNameDown()
{
	if ( m_nBlackNameTop < g_objGameMsg.GetBlackNameAmount () )
	{
		m_nBlackNameTop += 8 ;
		CDlgSetup_Chat::SetBlackNameStatic () ;
	}
}

void CDlgSetup_Chat::OnChkName7()
{
	if (m_ChkName7.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 7;
	}
	else
		m_ChkName7.SetCheckValue(1);
}

void CDlgSetup_Chat::OnChkName8()
{
	if (m_ChkName8.GetCheckValue() == 1)
	{
		PopupCurNameChk();
		m_nCurBlackName = 8;
	}
	else
		m_ChkName8.SetCheckValue(1);
}

void CDlgSetup_Chat::OnBtnFontNameSub()
{
	if ( m_nCurFontName > 0 )
		m_nCurFontName-- ;
	else
		m_nCurFontName = m_setFontName.size () - 1 ;
	CDlgSetup_Chat::SetChatFont () ;
}

void CDlgSetup_Chat::OnBtnFontNameAdd()
{
	if ( (unsigned int)m_nCurFontName < m_setFontName.size () - 1 )
		m_nCurFontName++ ;
	else
		m_nCurFontName = 0 ;
	CDlgSetup_Chat::SetChatFont () ;
}

void CDlgSetup_Chat::OnBtnFontSizeSub()
{
	if ( m_nCurFontSize > 0 )
		m_nCurFontSize-- ;
	else
		m_nCurFontSize = m_setFontSize.size () - 1 ;
	CDlgSetup_Chat::SetChatFont () ;
	CDlgSetup_Chat::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SCH_ON_CHAT_LOOK, SCH_CHAT_FONTSIZE ) ;
}

void CDlgSetup_Chat::OnBtnFontSizeAdd()
{
	if ( (unsigned int)m_nCurFontSize < m_setFontSize.size () - 1 )
		m_nCurFontSize++ ;
	else
		m_nCurFontSize = 0 ;
	CDlgSetup_Chat::SetChatFont () ;
	CDlgSetup_Chat::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SCH_ON_CHAT_LOOK, SCH_CHAT_FONTSIZE ) ;
}

void CDlgSetup_Chat::SetChatFont()
{
	MSGAREA_INFO info ;
	info.pos.x = 20 ;
	info.pos.y = 620 ;
	info.strFont = m_setFontName[m_nCurFontName].c_str () ;
	info.wFontWidth = m_setFontSize[m_nCurFontSize] ;
	info.wArea = 2 ;
	info.wFontHeight = info.wFontWidth * 2 ;
	g_objGameMsg.SetAreaInfo ( 2, info ) ;
	info.pos.x = 2 ;
	info.wArea = 1 ;
	info.pos.y = ( info.wFontHeight + 16 ) * 5 ;
	g_objGameMsg.SetAreaInfo ( 1, info ) ;
	char szBuf[64] ;
	sprintf ( szBuf, "%d", info.wFontHeight ) ;
	m_StaFontSize.SetWindowText ( szBuf ) ;
	sprintf ( szBuf, "%s", info.strFont.c_str () ) ;
	m_StaFontName.SetWindowText ( szBuf ) ;
}

void CDlgSetup_Chat::OnChkChatBg()
{
	CDlgSetup_Chat::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SCH_ON_CHAT_LOOK, m_ChkChatBg.GetCheckValue () ) ;
}

void CDlgSetup_Chat::AfterCreate()
{
	if ( g_pGameFont )
		::SendMessage ( m_EditBlackName.m_hWnd, WM_SETFONT, ( WPARAM )( g_pGameFont ? g_pGameFont->m_hObject : NULL ), TRUE ) ;
}

BOOL CDlgSetup_Chat::IsCaptureKey()
{
	if ( m_bShow )
	{
		if ( CWnd::GetFocus () == &m_EditBlackName )
			return true ;
	}
	return false ;
}

void CDlgSetup_Chat::OnBtnCustomize()
{
	int nCompatible = 0 ;
	RoleDataQueryEx ()->GetCompatible ( "10000", &nCompatible ) ;
	if ( nCompatible )
	{
		CDlgSetup_Chat::GetParent ()->PostMessage ( WM_ENABLE, 0, 0 ) ;
		CDlgSetup_Chat::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, SCH_ON_CUSTOMIZE, 0 ) ;
	}
}
