#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterStorage.h"

#include "Hero.h"
#include "Pet.h"
#include "3DRoleData.h"
#include "Counsellor.h"
#include "MyGameDataImp.h"
#include "GameDataSetProvisional.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	STO_ON_ICON_PICKUP		= 0x12 ;
const int	STO_ON_ICON_DROP		= 0x13 ;
const int	STO_MSG_TAKEBACK		= 0x15 ;
const int	STO_DLG_ALL				= 0x3A ;
const int	STO_DLG_STORAGE			= 0x44 ;
const int	STO_PACKAGE_TYPE		= 50 ;
const int	STO_PACKAGE_TYPE2		= 110 ;
const int	STO_LIST				= 2 ;
const int	STO_MSG_HIDE			= 0x135 ;
const int	STO_MSG_REMOTE_CONFIRM	= 0x1A8 ;

static int StoGetPageAmount()
{
	DWORD dwLimit = g_objHero.m_dwData62E8 ;
	if ( dwLimit % 5 == 0 )
		return dwLimit / 5 ;
	return dwLimit / 5 + 1 ;
}

CDlgMonsterStorage::CDlgMonsterStorage(CWnd* pParent )
	: CMyDialog(CDlgMonsterStorage::IDD, pParent)
{
	m_iCurMonster = 0 ;
	m_btMode = 0 ;
	m_nPage = 0 ;
	m_nCurRow = 0 ;
	m_nOpenMode = 0 ;
	for ( int k = 0; k < 4; k++ )
	{
		m_pImgAffinity[0] = &m_ImgAffinity1 ;
		m_pImgAffinity[1] = &m_ImgAffinity2 ;
		m_pImgAffinity[2] = &m_ImgAffinity3 ;
		m_pImgAffinity[3] = &m_ImgAffinity4 ;
		m_pImgAffinity[4] = &m_ImgAffinity5 ;
		m_pImgCrown[0] = &m_ImgCrown1 ;
		m_pImgCrown[1] = &m_ImgCrown2 ;
		m_pImgCrown[2] = &m_ImgCrown3 ;
		m_pImgCrown[3] = &m_ImgCrown4 ;
		m_pImgCrown[4] = &m_ImgCrown5 ;
		m_pBtnGetBack[0] = &m_BtnGetBack1 ;
		m_pBtnGetBack[1] = &m_BtnGetBack2 ;
		m_pBtnGetBack[2] = &m_BtnGetBack3 ;
		m_pBtnGetBack[3] = &m_BtnGetBack4 ;
		m_pBtnGetBack[4] = &m_BtnGetBack5 ;
	}
}


void CDlgMonsterStorage::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3242, m_ImgRefine5);
	DDX_Control(pDX, 3241, m_ImgRefine4);
	DDX_Control(pDX, 3240, m_ImgRefine3);
	DDX_Control(pDX, 3239, m_ImgRefine2);
	DDX_Control(pDX, 3238, m_ImgRefine1);
	DDX_Control(pDX, 3237, m_ImgCounsel5);
	DDX_Control(pDX, 3236, m_ImgCounsel4);
	DDX_Control(pDX, 3235, m_ImgCounsel3);
	DDX_Control(pDX, 3234, m_ImgCounsel2);
	DDX_Control(pDX, 3233, m_ImgCounsel1);
	DDX_Control(pDX, 2332, m_StaPageNum);
	DDX_Control(pDX, 2487, m_BtnPrevPage);
	DDX_Control(pDX, 2488, m_BtnNextPage);
	DDX_Control(pDX, 1780, m_ImgBack2);
	DDX_Control(pDX, 2342, m_BtnGetBack5);
	DDX_Control(pDX, 2341, m_BtnGetBack4);
	DDX_Control(pDX, 2340, m_BtnGetBack3);
	DDX_Control(pDX, 2339, m_BtnGetBack2);
	DDX_Control(pDX, 2338, m_BtnGetBack1);
	DDX_Control(pDX, 1954, m_ImgCrown5);
	DDX_Control(pDX, 1953, m_ImgCrown4);
	DDX_Control(pDX, 1952, m_ImgCrown3);
	DDX_Control(pDX, 1951, m_ImgCrown2);
	DDX_Control(pDX, 1950, m_ImgCrown1);
	DDX_Control(pDX, 1949, m_ImgAffinity5);
	DDX_Control(pDX, 1948, m_ImgAffinity4);
	DDX_Control(pDX, 1947, m_ImgAffinity3);
	DDX_Control(pDX, 1946, m_ImgAffinity2);
	DDX_Control(pDX, 1945, m_ImgAffinity1);
	DDX_Control(pDX, 1777, m_BtnPrev);
	DDX_Control(pDX, 1778, m_BtnNext);
	DDX_Control(pDX, 1564, m_StaRebirth3);
	DDX_Control(pDX, 1563, m_StaRebirth2);
	DDX_Control(pDX, 1562, m_StaRebirth1);
	DDX_Control(pDX, 1565, m_StaRebirth4);
	DDX_Control(pDX, 1566, m_StaRebirth5);
	DDX_Control(pDX, 2064, m_ImgRebirth1);
	DDX_Control(pDX, 2065, m_ImgRebirth2);
	DDX_Control(pDX, 2066, m_ImgRebirth3);
	DDX_Control(pDX, 2067, m_ImgRebirth4);
	DDX_Control(pDX, 2068, m_ImgRebirth5);
	DDX_Control(pDX, 2041, m_ImgHead1);
	DDX_Control(pDX, 2042, m_ImgHead2);
	DDX_Control(pDX, 2043, m_ImgHead3);
	DDX_Control(pDX, 2044, m_ImgHead4);
	DDX_Control(pDX, 2045, m_ImgHead5);
	DDX_Control(pDX, 2051, m_ImgMood1);
	DDX_Control(pDX, 2052, m_ImgMood2);
	DDX_Control(pDX, 2061, m_ImgMood3);
	DDX_Control(pDX, 2062, m_ImgMood4);
	DDX_Control(pDX, 2063, m_ImgMood5);
	DDX_Control(pDX, 2040, m_ImgBg5);
	DDX_Control(pDX, 2039, m_ImgBg4);
	DDX_Control(pDX, 2038, m_ImgBg3);
	DDX_Control(pDX, 2037, m_ImgBg2);
	DDX_Control(pDX, 2036, m_ImgBg1);
	DDX_Control(pDX, 1093, m_EditMonster1);
	DDX_Control(pDX, 1094, m_EditMonster2);
	DDX_Control(pDX, 1095, m_EditMonster3);
	DDX_Control(pDX, 1096, m_EditMonster4);
	DDX_Control(pDX, 1097, m_EditMonster5);
	DDX_Control(pDX, 1540, m_StaTitle);
	DDX_Control(pDX, 2047, m_StaIdent1);
	DDX_Control(pDX, 2048, m_StaIdent2);
	DDX_Control(pDX, 2049, m_StaIdent3);
	DDX_Control(pDX, 2050, m_StaIdent4);
	DDX_Control(pDX, 2071, m_StaIdent5);
	DDX_Control(pDX, 2053, m_StaLevel1);
	DDX_Control(pDX, 2054, m_StaLevel2);
	DDX_Control(pDX, 2055, m_StaLevel3);
	DDX_Control(pDX, 2056, m_StaLevel4);
	DDX_Control(pDX, 2070, m_StaLevel5);
	DDX_Control(pDX, 2057, m_StaQuality1);
	DDX_Control(pDX, 2058, m_StaQuality2);
	DDX_Control(pDX, 2059, m_StaQuality3);
	DDX_Control(pDX, 2060, m_StaQuality4);
	DDX_Control(pDX, 2069, m_StaQuality5);
	DDX_Control(pDX, 1860, m_GriSkill);
	DDX_Control(pDX, 1525, m_ChkSkill);
	DDX_Control(pDX, 1528, m_ChkDetail);
	DDX_Control(pDX, 1526, m_DropBtn);
	DDX_Control(pDX, 1527, m_ChkList);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_CloseBtn);
}

BEGIN_MESSAGE_MAP(CDlgMonsterStorage, CMyDialog)
	ON_BN_CLICKED(2041, OnImgHead1)
	ON_BN_CLICKED(2042, OnImgHead2)
	ON_BN_CLICKED(2043, OnImgHead3)
	ON_BN_CLICKED(2044, OnImgHead4)
	ON_BN_CLICKED(2045, OnImgHead5)
	ON_BN_CLICKED(1525, OnChkSkill)
	ON_BN_CLICKED(1527, OnChkList)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1526, OnBtnDrop)
	ON_BN_CLICKED(1528, OnChkDetail)
	ON_BN_CLICKED(1624, OnBtnPagedown)
	ON_BN_CLICKED(1623, OnBtnPageup)
	ON_BN_CLICKED(1777, OnBtnPrev)
	ON_BN_CLICKED(1778, OnBtnNext)
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(2338, OnBtnGetBack1)
	ON_BN_CLICKED(2339, OnBtnGetBack2)
	ON_BN_CLICKED(2340, OnBtnGetBack3)
	ON_BN_CLICKED(2341, OnBtnGetBack4)
	ON_BN_CLICKED(2342, OnBtnGetBack5)
	ON_BN_CLICKED(2488, OnBtnNextPage)
	ON_BN_CLICKED(2487, OnBtnPrevPage)
END_MESSAGE_MAP()

LRESULT CDlgMonsterStorage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			if ( wParam == false )
			{
				m_btMode = 0 ;
				if ( m_DlgMonsterSkill.m_bShow )
					m_DlgMonsterSkill.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail.m_bShow )
					m_DlgMonsterDetail.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail2.m_bShow )
					m_DlgMonsterDetail2.EnableWindow ( false ) ;
				m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
				m_iCurMonster = 0 ;
				m_btMode = 0 ;
				m_nPage = 0 ;
				m_nCurRow = 0 ;
				m_CurMonsterID = 0 ;
				m_nOpenMode = 0 ;
				CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_MSG_HIDE, 0 ) ;
			}
			else
			{
				m_pImgHead[m_nCurRow]->AddImageEffect ( "PetSelect", true, false ) ;
				if ( m_DlgMonsterDetail.m_bShow )
					m_DlgMonsterDetail.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail2.m_bShow )
					m_DlgMonsterDetail2.EnableWindow ( false ) ;
				m_ChkDetail.SetCheckValue ( 0 ) ;
				m_ChkList.SetCheckValue ( 1 ) ;
				m_nPage = 0 ;
				CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
			}
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true ;
			else if ( wParam == 2 )
			{
				CDlgMonsterStorage::OnBtnClose () ;
				return true ;
			}
		}
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterStorage::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonsterStorage::GetDlgRect(rect);

	m_ImgBack2.Init(rect.left,rect.top,"PetMainBG2",2);
	m_ImgBack2.EnableWindow ( false ) ;
	m_CloseBtn.Init(rect.left,rect.top,"PetClose",0,0,"NULL",2);
	m_CloseBtn.SetEffectType ( 1 ) ;
	m_BtnHelp.Init(rect.left,rect.top,"PetHelp",0,0,"NULL",2);
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_ChkSkill.Init(rect.left,rect.top,"PetSkill",2);
	m_ChkSkill.EnableWindow ( false ) ;
	m_ChkDetail.Init(rect.left,rect.top,"PetParticular",2);
	m_ChkList.Init(rect.left,rect.top,"PetList",2);
	m_DropBtn.Init(rect.left,rect.top,"PetGetBack");

	m_GriSkill.Init(rect.left,rect.top,1,5,0x80);
	m_GriSkill.SetShowType ( 1 ) ;

	m_EditMonster1.SetParent ( this ) ;
	m_EditMonster2.SetParent ( this ) ;
	m_EditMonster3.SetParent ( this ) ;
	m_EditMonster4.SetParent ( this ) ;
	m_EditMonster5.SetParent ( this ) ;
	m_EditMonster1.Init(rect.left,rect.top,false,NULL,0x000000,0xffffff);
	m_EditMonster1.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster2.Init(rect.left,rect.top,false,NULL,0x000000,0xffffff);
	m_EditMonster2.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster3.Init(rect.left,rect.top,false,NULL,0x000000,0xffffff);
	m_EditMonster3.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster4.Init(rect.left,rect.top,false,NULL,0x000000,0xffffff);
	m_EditMonster4.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster5.Init(rect.left,rect.top,false,NULL,0x000000,0xffffff);
	m_EditMonster5.SetLimitText (_MAX_NAMESIZE -1);
	m_pEdtName[0] = &m_EditMonster1 ;
	m_pEdtName[1] = &m_EditMonster2 ;
	m_pEdtName[2] = &m_EditMonster3 ;
	m_pEdtName[3] = &m_EditMonster4 ;
	m_pEdtName[4] = &m_EditMonster5 ;
	int i;
	for ( i = 0; i < 5; i++ )
		m_pEdtName[i]->EnableWindow ( false ) ;

	m_DlgMonsterSkill.Register ( IDD_DIALOG_MONSTERSKILL, this, 2, 0 ) ;
	CRect Mrect;
	m_DlgMonsterSkill.GetDlgRect ( Mrect ) ;
	m_DlgMonsterSkill.SetDlgPos ( 20, 10, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterSkill.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterSkill.EnableWindow ( false ) ;
	m_DlgMonsterDetail.Register ( 410, this, 2, 0 ) ;
	m_DlgMonsterDetail.GetDlgRect ( Mrect ) ;
	m_DlgMonsterDetail.SetDlgPos ( 10, 10, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterDetail.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterDetail.EnableWindow ( false ) ;
	m_DlgMonsterDetail2.Register ( 416, this, 2, 0 ) ;
	m_DlgMonsterDetail2.GetDlgRect ( Mrect ) ;
	m_DlgMonsterDetail2.SetDlgPos ( 10, 10, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterDetail2.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterDetail2.EnableWindow ( false ) ;

	m_ImgMood1.Init(rect.left,rect.top,NULL,2);
	m_ImgMood2.Init(rect.left,rect.top,NULL,2);
	m_ImgMood3.Init(rect.left,rect.top,NULL,2);
	m_ImgMood4.Init(rect.left,rect.top,NULL,2);
	m_ImgMood5.Init(rect.left,rect.top,NULL,2);
	m_pImgMood[0] = &m_ImgMood1 ;
	m_pImgMood[1] = &m_ImgMood2 ;
	m_pImgMood[2] = &m_ImgMood3 ;
	m_pImgMood[3] = &m_ImgMood4 ;
	m_pImgMood[4] = &m_ImgMood5 ;

	m_ImgHead1.Init(rect.left,rect.top,NULL,PETICON_IMAGE);
	m_ImgHead2.Init(rect.left,rect.top,NULL,PETICON_IMAGE);
	m_ImgHead3.Init(rect.left,rect.top,NULL,PETICON_IMAGE);
	m_ImgHead4.Init(rect.left,rect.top,NULL,PETICON_IMAGE);
	m_ImgHead5.Init(rect.left,rect.top,NULL,PETICON_IMAGE);
	m_pImgHead[0] = &m_ImgHead1 ;
	m_pImgHead[1] = &m_ImgHead2 ;
	m_pImgHead[2] = &m_ImgHead3 ;
	m_pImgHead[3] = &m_ImgHead4 ;
	m_pImgHead[4] = &m_ImgHead5 ;

	m_ImgBg1.Init(rect.left,rect.top,"PetDepotBG",2);
	m_ImgBg2.Init(rect.left,rect.top,"PetDepotBG",2);
	m_ImgBg3.Init(rect.left,rect.top,"PetDepotBG",2);
	m_ImgBg4.Init(rect.left,rect.top,"PetDepotBG",2);
	m_ImgBg5.Init(rect.left,rect.top,"PetDepotBG",2);
	m_pImgBg[0] = &m_ImgBg1 ;
	m_pImgBg[1] = &m_ImgBg2 ;
	m_pImgBg[2] = &m_ImgBg3 ;
	m_pImgBg[3] = &m_ImgBg4 ;
	m_pImgBg[4] = &m_ImgBg5 ;

	m_ImgCrown1.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown2.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown3.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown4.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown5.Init(rect.left,rect.top,NULL,2);
	m_pImgCounsel[0] = &m_ImgCounsel1 ;
	m_pImgCounsel[1] = &m_ImgCounsel2 ;
	m_pImgCounsel[2] = &m_ImgCounsel3 ;
	m_pImgCounsel[3] = &m_ImgCounsel4 ;
	m_pImgCounsel[4] = &m_ImgCounsel5 ;
	m_pImgRefine[0] = &m_ImgRefine1 ;
	m_pImgRefine[1] = &m_ImgRefine2 ;
	m_pImgRefine[2] = &m_ImgRefine3 ;
	m_pImgRefine[3] = &m_ImgRefine4 ;
	m_pImgRefine[4] = &m_ImgRefine5 ;
	for ( i = 0; i < 5; i++ )
	{
		m_pImgCounsel[i]->Init(rect.left,rect.top,"counsellor-but-b",2);
		m_pImgRefine[i]->Init(rect.left,rect.top,"PetNo16",2);
	}

	m_StaQuality1.Init(rect.left,rect.top);
	m_StaQuality2.Init(rect.left,rect.top);
	m_StaQuality3.Init(rect.left,rect.top);
	m_StaQuality4.Init(rect.left,rect.top);
	m_StaQuality5.Init(rect.left,rect.top);
	m_pStaQuality[0] = &m_StaQuality1 ;
	m_pStaQuality[1] = &m_StaQuality2 ;
	m_pStaQuality[2] = &m_StaQuality3 ;
	m_pStaQuality[3] = &m_StaQuality4 ;
	m_pStaQuality[4] = &m_StaQuality5 ;
	for ( i = 0; i < 5; i++ )
	{
		m_pStaQuality[i]->SetFontName ( 2 ) ;
		m_pStaQuality[i]->SetFontType ( 0 ) ;
		m_pStaQuality[i]->SetFontColor ( 0xFF9600 ) ;
	}

	m_StaLevel1.Init(rect.left,rect.top);
	m_StaLevel2.Init(rect.left,rect.top);
	m_StaLevel3.Init(rect.left,rect.top);
	m_StaLevel4.Init(rect.left,rect.top);
	m_StaLevel5.Init(rect.left,rect.top);
	m_pStaLevel[0] = &m_StaLevel1 ;
	m_pStaLevel[1] = &m_StaLevel2 ;
	m_pStaLevel[2] = &m_StaLevel3 ;
	m_pStaLevel[3] = &m_StaLevel4 ;
	m_pStaLevel[4] = &m_StaLevel5 ;
	for ( i = 0; i < 5; i++ )
	{
		m_pStaLevel[i]->SetFontName ( 2 ) ;
		m_pStaLevel[i]->SetFontType ( 0 ) ;
		m_pStaLevel[i]->SetFontColor ( 0xFF9600 ) ;
	}

	m_StaIdent1.Init(rect.left,rect.top);
	m_StaIdent2.Init(rect.left,rect.top);
	m_StaIdent3.Init(rect.left,rect.top);
	m_StaIdent4.Init(rect.left,rect.top);
	m_StaIdent5.Init(rect.left,rect.top);
	m_pStaIdent[0] = &m_StaIdent1 ;
	m_pStaIdent[1] = &m_StaIdent2 ;
	m_pStaIdent[2] = &m_StaIdent3 ;
	m_pStaIdent[3] = &m_StaIdent4 ;
	m_pStaIdent[4] = &m_StaIdent5 ;
	for ( i = 0; i < 5; i++ )
	{
		m_pStaIdent[i]->SetFontName ( 2 ) ;
		m_pStaIdent[i]->SetFontType ( 0 ) ;
		m_pStaIdent[i]->SetFontColor ( 0xFF9600 ) ;
	}

	m_StaRebirth1.Init(rect.left,rect.top);
	m_StaRebirth2.Init(rect.left,rect.top);
	m_StaRebirth3.Init(rect.left,rect.top);
	m_StaRebirth4.Init(rect.left,rect.top);
	m_StaRebirth5.Init(rect.left,rect.top);
	m_pStaRebirth[0] = &m_StaRebirth1 ;
	m_pStaRebirth[1] = &m_StaRebirth2 ;
	m_pStaRebirth[2] = &m_StaRebirth3 ;
	m_pStaRebirth[3] = &m_StaRebirth4 ;
	m_pStaRebirth[4] = &m_StaRebirth5 ;
	for ( i = 0; i < 5; i++ )
	{
		m_pStaRebirth[i]->SetFontName ( 2 ) ;
		m_pStaRebirth[i]->SetFontType ( 0 ) ;
		m_pStaRebirth[i]->SetFontColor ( 0xFF9600 ) ;
	}

	m_ImgRebirth1.Init(rect.left,rect.top,"PetDatum07",2);
	m_ImgRebirth2.Init(rect.left,rect.top,"PetDatum07",2);
	m_ImgRebirth3.Init(rect.left,rect.top,"PetDatum07",2);
	m_ImgRebirth4.Init(rect.left,rect.top,"PetDatum07",2);
	m_ImgRebirth5.Init(rect.left,rect.top,"PetDatum07",2);
	m_pImgRebirth[0] = &m_ImgRebirth1 ;
	m_pImgRebirth[1] = &m_ImgRebirth2 ;
	m_pImgRebirth[2] = &m_ImgRebirth3 ;
	m_pImgRebirth[3] = &m_ImgRebirth4 ;
	m_pImgRebirth[4] = &m_ImgRebirth5 ;

	m_ImgAffinity1.Init(rect.left,rect.top,"PetStyle01",2);
	m_ImgAffinity2.Init(rect.left,rect.top,"PetStyle01",2);
	m_ImgAffinity3.Init(rect.left,rect.top,"PetStyle01",2);
	m_ImgAffinity4.Init(rect.left,rect.top,"PetStyle01",2);
	m_ImgAffinity5.Init(rect.left,rect.top,"PetStyle01",2);
	m_BtnGetBack1.Init(rect.left,rect.top,"PetGetBack");
	m_BtnGetBack2.Init(rect.left,rect.top,"PetGetBack");
	m_BtnGetBack3.Init(rect.left,rect.top,"PetGetBack");
	m_BtnGetBack4.Init(rect.left,rect.top,"PetGetBack");
	m_BtnGetBack5.Init(rect.left,rect.top,"PetGetBack");

	m_BtnPrev.Init(rect.left,rect.top,"PublicTurnL");
	m_BtnNext.Init(rect.left,rect.top,"PublicTurnR");
	m_StaTitle.Init(rect.left,rect.top,3);
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetFontName ( 2 ) ;
	m_StaTitle.SetFontColor ( 0xFDE9AA ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 61031 ) ) ;

	m_DlgMonsterDetail.EnableWindow ( false ) ;
	m_DlgMonsterDetail2.EnableWindow ( false ) ;
	m_DlgMonsterSkill.EnableWindow ( false ) ;
	m_BtnNextPage.Init(rect.left,rect.top,"PublicTurnR");
	m_BtnPrevPage.Init(rect.left,rect.top,"PublicTurnL");
	m_StaPageNum.Init(rect.left,rect.top,3);
	m_strBg = "PetMainBG1" ;
	return TRUE;
}

int CDlgMonsterStorage::GetPickIndex()
{
	return m_nPickIndex ;
}

void CDlgMonsterStorage::SelectMonster(int nRow)
{
	if ( g_bPickUp )
	{
		CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_ON_ICON_DROP, STO_DLG_STORAGE ) ;
		return ;
	}
	if ( !CDlgMonsterStorage::IsRowValid ( nRow ) )
		return ;
	g_objHero.GetListItemAmount ( STO_LIST ) ;
	int nIndex = m_nPage * 5 + nRow ;
	if ( g_objHero.GetListItem ( nIndex, STO_LIST ) == NULL )
		return ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_pImgHead[nRow]->AddImageEffect ( "PetSelect", true, false ) ;
	m_nCurRow = nRow ;
	m_nPickIndex = nIndex ;
	m_iCurMonster = m_nPage * 5 + nRow ;
	m_CurMonsterID = m_pImgHead[nRow]->GetImageRealID () ;
	if ( !g_bPickUp )
		CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_ON_ICON_PICKUP, STO_DLG_STORAGE ) ;
}

void CDlgMonsterStorage::OnImgHead1()	{ CDlgMonsterStorage::SelectMonster(0); }
void CDlgMonsterStorage::OnImgHead2()	{ CDlgMonsterStorage::SelectMonster(1); }
void CDlgMonsterStorage::OnImgHead3()	{ CDlgMonsterStorage::SelectMonster(2); }
void CDlgMonsterStorage::OnImgHead4()	{ CDlgMonsterStorage::SelectMonster(3); }
void CDlgMonsterStorage::OnImgHead5()	{ CDlgMonsterStorage::SelectMonster(4); }

BOOL CDlgMonsterStorage::IsEvolved(int nIndex)
{
	CItem* pMonster = g_objHero.GetPackageItemByIndex ( nIndex ) ;
	if ( pMonster == NULL )
		return false ;
	if ( pMonster->GetTypeID () % 10 != 0 || (int)pMonster->GetData274 () > 0 )
		return true ;
	return false ;
}

BOOL CDlgMonsterStorage::IsRowValid(int nRow)
{
	if ( g_objHero.GetPackageType () != STO_PACKAGE_TYPE && g_objHero.GetPackageType () != STO_PACKAGE_TYPE2 )
		return false ;
	int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
	bool bValid = false ;
	if ( m_nPage == 0 )
	{
		if ( nRow < nAmount )
			bValid = true ;
	}
	else
	{
		if ( nRow < nAmount - 5 )
			bValid = true ;
	}
	return bValid ;
}

BOOL CDlgMonsterStorage::Show()
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return true ;
	IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
	if ( ShowAni == NULL )
		return false ;
	ShowAni->Show ( 0, m_Pnt.x, m_Pnt.y ) ;
	g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( m_btMode == 1 || m_btMode == 2 )
	{
		m_ImgBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
		CItem* pPetItem = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
		CPet* pPet = NULL ;
		if ( pPetItem != NULL )
			pPet = g_objHero.GetPetByItem ( pPetItem->GetID () ) ;
		if ( pPetItem != NULL && pPet != NULL )
		{
			int i;
			for ( i = 0; i < 5; i++ )
				m_GriSkill.SetEnable ( true, i ) ;
			if ( ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () == 0 ) && !g_objHero.HasPetItem ( pPetItem->GetID () ) )
			{
				for ( i = 0; i < 5; i++ )
				{
					m_GriSkill.SetEnable ( false, i ) ;
					m_GriSkill.SetIconColor ( i, 0xAC000000 ) ;
				}
			}
			else
			{
				const UCHAR ucTalent[5] = { pPetItem->GetMagic1 (), pPetItem->GetLucky (), pPetItem->GetAddition (),
					pPetItem->GetData2B4 (), pPetItem->GetData2B5 () } ;
				for ( i = 0; i < 5; i++ )
				{
					UCHAR ucType = ucTalent[i] ;
					if ( ucType == 0 || ucType == 0xFF )
						continue ;
					TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo ( ucType ) ;
					if ( pInfo == NULL || pPet->GetCoolDownTime ( ucType ) == 0 )
						continue ;
					if ( pPet->GetCoolDownTime ( ucType ) + (WORD)pInfo->nData2[8] > ::TimeGet () )
					{
						DWORD dwTime = pPet->GetCoolDownTime ( ucType ) ;
						DWORD dwPass = ::TimeGet () - dwTime ;
						WORD wCoolDown = (WORD)pInfo->nData2[8] ;
						double dRate = 1.0 ;
						if ( wCoolDown > 0 )
							dRate = (double)(int)( wCoolDown - dwPass ) / (int)wCoolDown ;
						m_GriSkill.SetEnable ( false, i ) ;
						m_GriSkill.SetIconColor ( i, (DWORD)(int)( dRate * 172.0 ) << 24 ) ;
					}
					else
						m_GriSkill.AddIconEffect ( 1, i + 1, "cooldowned" ) ;
				}
			}
		}
	}
	m_StaTitle.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_CloseBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	m_BtnHelp.Show ( m_Pnt.x, m_Pnt.y ) ;

	switch ( m_btMode )
	{
	case 2:
		m_GriSkill.EnableWindow ( true ) ;
		m_ImgBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgMonsterDetail.IsWindowEnabled () )
			m_DlgMonsterDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_DlgMonsterDetail2.IsWindowEnabled () )
			m_DlgMonsterDetail2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case 1:
		m_GriSkill.EnableWindow ( true ) ;
		m_ImgBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_DlgMonsterSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
		m_GriSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
		break ;
	case 0:
		{
			m_GriSkill.EnableWindow ( false ) ;
			int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
			if ( m_nPage == 0 && nAmount > 5 )
				nAmount = 5 ;
			int i;
			for ( i = m_nPage * 5; i < nAmount; i++ )
				g_objHero.GetListItem ( i, STO_LIST ) ;
			if ( GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetInfoBG07", EXIGENCE_IMMEDIATE ) != NULL )
			{
				m_ImgBg1.Show ( m_Pnt.x, m_Pnt.y ) ;
				m_ImgBg2.Show ( m_Pnt.x, m_Pnt.y ) ;
				m_ImgBg3.Show ( m_Pnt.x, m_Pnt.y ) ;
				m_ImgBg4.Show ( m_Pnt.x, m_Pnt.y ) ;
				m_ImgBg5.Show ( m_Pnt.x, m_Pnt.y ) ;
			}
			for ( i = 0; i < 5; i++ )
			{
				m_pEdtName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pStaIdent[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pStaQuality[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pStaLevel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pImgMood[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pStaRebirth[i]->IsWindowEnabled () )
					m_pStaRebirth[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pImgRebirth[i]->IsWindowEnabled () )
					m_pImgRebirth[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pImgAffinity[i]->IsWindowEnabled () )
					m_pImgAffinity[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pBtnGetBack[i]->IsWindowEnabled () )
					m_pBtnGetBack[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
			}

			for ( i = m_nPage * 5; i < nAmount; i++ )
			{
				CItem* pMonster = g_objHero.GetPackageItemByIndex ( i ) ;
				if ( pMonster == NULL || pMonster->GetPackageType () == 2 )
					continue ;
				int nRow = i % 5 ;
				if ( CounsellorQuery()->GetActive ( pMonster->GetID () ) )
				{
					m_pImgCounsel[nRow]->EnableWindow ( true ) ;
					m_pImgCounsel[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
				}
				else
					m_pImgCounsel[nRow]->EnableWindow ( false ) ;
				if ( m_pImgRefine[nRow]->IsWindowEnabled () )
					m_pImgRefine[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_pImgMood[nRow]->IsWindowEnabled () && m_pImgMood[nRow]->IsMouseFocus () )
				{
					char szTip[32] ;
					sprintf ( szTip, "%d", pMonster->GetAmount () ) ;
					CRect rcMood ;
					m_pImgMood[nRow]->GetWindowRect ( rcMood ) ;
					CDlgMonsterStorage::ScreenToClient ( rcMood ) ;
					CMyBitmap::ShowString ( rcMood.left + m_Pnt.x + 4, m_Pnt.y + rcMood.top - 14, 0xffffff, szTip ) ;
				}
				if ( m_pStaQuality[nRow]->IsWindowEnabled () && m_pStaQuality[nRow]->IsMouseFocus () )
				{
					if ( !pMonster->HasRank () )
						continue ;
					int nRank = pMonster->GetData2B0 () ;
					int nRankInt = nRank / 100 ;
					CRect rcQuality ;
					m_pStaQuality[nRow]->GetWindowRect ( rcQuality ) ;
					CDlgMonsterStorage::ScreenToClient ( rcQuality ) ;
					int nShowY = m_Pnt.y + rcQuality.top - 20 ;
					int nShowX = rcQuality.left + m_Pnt.x ;
					char szText[256] ;
					sprintf ( szText, "%s = ", pMonster->GetRankName () ) ;
					int nWidth = 0 ;
					for ( UINT j = 0; j < strlen ( szText ); j++ )
					{
						if ( (BYTE)szText[j] > 0x80 && (BYTE)szText[j] < 0xFE )
							nWidth += 14 ;
						else
							nWidth += 4 ;
						if ( (BYTE)szText[j] > 0x80 && (BYTE)szText[j] < 0xFE )
							j++ ;
					}
					BYTE btPoint = 0 ;
					int nNumX = nShowX + nWidth ;
					int nFracX = nShowX + nWidth ;
					if ( nRankInt > 0 )
						btPoint = 1 ;
					char szNum[20] ;
					sprintf ( szNum, "%d", nRank ) ;
					CString strRank ( szNum ) ;
					char szInt[12] ;
					if ( btPoint )
					{
						strcpy ( szInt, strRank.Left ( strRank.GetLength () - 2 ) ) ;
						nWidth += strlen ( szInt ) * 12 ;
						nFracX = nShowX + nWidth ;
					}
					char szFrac[12] ;
					strcpy ( szFrac, strRank.Right ( 2 ) ) ;
					nWidth += strlen ( szFrac ) * 7 ;
					IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
						if ( pFrame != NULL )
						{
							CRect rcSrc ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
							pAni->ShowEx ( 0, nShowX - 5, nShowY - ( btPoint ? 5 : 2 ), rcSrc, nWidth + 8, btPoint ? 24 : 18 ) ;
						}
					}
					CMyBitmap::ShowString ( nShowX, nShowY, 0xffffffff, szText ) ;
					if ( btPoint )
						CMyBitmap::ShowString ( nNumX, nShowY - 8, 0xffff8a00, szInt, GameDataSetQuery()->GetStr ( 10049 ), 24 ) ;
					CMyBitmap::ShowString ( nFracX, nShowY, 0xffffffff, szFrac ) ;
				}
				if ( m_pImgAffinity[nRow]->IsWindowEnabled () && m_pImgAffinity[nRow]->IsMouseFocus () )
				{
					CRect rcAffinity ;
					m_pImgAffinity[nRow]->GetWindowRect ( rcAffinity ) ;
					CDlgMonsterStorage::ScreenToClient ( rcAffinity ) ;
					char szTip[255] = "" ;
					DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160118 ), NULL, 16 ) ;
					if ( pMonster->GetGem1 () == 5 )
					{
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 160081 ) ) ;
						::ShowTipText ( szTip, m_Pnt.x + rcAffinity.left, m_Pnt.y + rcAffinity.top, 21, dwColor, 0 ) ;
					}
					else
					{
						char szName[256] = "" ;
						if ( pMonster->GetGem1 () == 1 )
							strcpy ( szName, GameDataSetQuery()->GetStr ( 140120 ) ) ;
						else if ( pMonster->GetGem1 () == 2 )
							strcpy ( szName, GameDataSetQuery()->GetStr ( 140121 ) ) ;
						else if ( pMonster->GetGem1 () == 3 )
							strcpy ( szName, GameDataSetQuery()->GetStr ( 140122 ) ) ;
						else if ( pMonster->GetGem1 () == 4 )
							strcpy ( szName, GameDataSetQuery()->GetStr ( 140123 ) ) ;
						sprintf ( szTip, GameDataSetQuery()->GetStr ( 160082 ), szName ) ;
						::ShowTipText ( szTip, m_Pnt.x + rcAffinity.left, m_Pnt.y + rcAffinity.top, 21, dwColor, 0 ) ;
					}
				}
				if ( m_pImgCounsel[nRow]->IsWindowEnabled () && m_pImgCounsel[nRow]->IsMouseFocus () )
				{
					CRect rcCounsel ;
					m_pImgCounsel[nRow]->GetWindowRect ( rcCounsel ) ;
					CDlgMonsterStorage::ScreenToClient ( rcCounsel ) ;
					char szTip[256] = { 0 } ;
					COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive ( pMonster->GetID () ) ;
					CCounsellor* pCounsellor = CounsellorQuery () ;
					CCounsellor* pCounsellorKind = CounsellorQuery () ;
					IGameDataSet* pDataSet = GameDataSetQuery () ;
					const char* pszTip = pCounsellor->GetTip ( pInfo ) ;
					const char* pszKind = pCounsellorKind->GetKindName ( pInfo->nType / 10 ) ;
					sprintf ( szTip, pDataSet->GetStr ( 127424 ), pszKind, pszTip ) ;
					::ShowTipText ( szTip, m_Pnt.x + rcCounsel.left, m_Pnt.y + rcCounsel.top, 23, 0xFFFFFF, 0 ) ;
				}
			}
			m_StaPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnNextPage.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPrevPage.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_BtnPrevPage.IsMouseFocus () )
			{
				CRect rcBtn ;
				m_BtnPrevPage.GetWindowRect ( rcBtn ) ;
				CDlgMonsterStorage::ScreenToClient ( rcBtn ) ;
				char szTip[256] = { 0 } ;
				if ( m_nPage == 0 )
					strcpy ( szTip, GameDataSetQuery()->GetStr ( 160362 ) ) ;
				else
					strcpy ( szTip, GameDataSetQuery()->GetStr ( 160363 ) ) ;
				::ShowTipText ( szTip, m_Pnt.x + rcBtn.left, m_Pnt.y + rcBtn.top, 14, 0xFFFFFF, 0 ) ;
			}
			if ( m_BtnNextPage.IsMouseFocus () )
			{
				CRect rcBtn ;
				m_BtnNextPage.GetWindowRect ( rcBtn ) ;
				CDlgMonsterStorage::ScreenToClient ( rcBtn ) ;
				char szTip[256] = { 0 } ;
				if ( m_nPage + 1 < StoGetPageAmount () )
					strcpy ( szTip, GameDataSetQuery()->GetStr ( 160365 ) ) ;
				else
					strcpy ( szTip, GameDataSetQuery()->GetStr ( 160364 ) ) ;
				::ShowTipText ( szTip, m_Pnt.x + rcBtn.left, m_Pnt.y + rcBtn.top, 14, 0xFFFFFF, 0 ) ;
			}
		}
		break ;
	}

	if ( m_DropBtn.IsWindowEnabled () )
		m_DropBtn.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkSkill.IsWindowEnabled () )
		m_ChkSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkDetail.IsWindowEnabled () )
		m_ChkDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_ChkList.IsWindowEnabled () )
		m_ChkList.Show ( m_Pnt.x, m_Pnt.y ) ;
	if ( m_btMode == 0 )
	{
		int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
		int nStart = m_nPage * 5 ;
		if ( nAmount - nStart > 5 )
			nAmount = nStart + 5 ;
		for ( int i = nStart; i < nAmount; i++ )
		{
			CItem* pMonster = g_objHero.GetListItem ( i, STO_LIST ) ;
			if ( pMonster == NULL )
				continue ;
			int nRow = i % 5 ;
			if ( m_pImgRefine[nRow]->IsWindowEnabled () && m_pImgRefine[nRow]->IsMouseFocus () )
			{
				CRect rcHead ;
				m_pImgHead[nRow]->GetWindowRect ( rcHead ) ;
				CDlgMonsterStorage::ScreenToClient ( rcHead ) ;
				m_DlgMonsterDetail.ShowRefineTip ( rcHead.right + m_Pnt.x, rcHead.top + m_Pnt.y, pMonster, 0 ) ;
			}
		}
	}
	return true ;
}

OBJID CDlgMonsterStorage::GetPickID()
{
	return m_CurMonsterID ;
}

void CDlgMonsterStorage::SetMonsterList()
{
	g_objHero.ShowPwdProtectTip ( 3 ) ;
	m_DropBtn.EnableWindow ( true ) ;
	m_ChkList.EnableWindow ( true ) ;
	m_ChkDetail.EnableWindow ( true ) ;
	m_btSelectMask = 0 ;
	int i;
	for ( i = 0; i < 5; i++ )
	{
		m_pStaIdent[i]->SetWindowText ( "" ) ;
		m_pStaQuality[i]->SetWindowText ( "" ) ;
		m_pStaLevel[i]->SetWindowText ( "" ) ;
		m_pEdtName[i]->SetWindowText ( "" ) ;
		m_pStaRebirth[i]->SetWindowText ( "" ) ;
		m_pStaRebirth[i]->EnableWindow ( false ) ;
		m_pImgRebirth[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->EnableWindow ( true ) ;
		m_pBtnGetBack[i]->EnableWindow ( false ) ;
		m_pImgMood[i]->RemoveImage () ;
		m_pImgHead[i]->RemoveImage () ;
		m_pImgBg[i]->InsertImage ( "PetDepotBG" ) ;
		m_pEdtName[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaIdent[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaQuality[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaLevel[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaRebirth[i]->SetFontColor ( 0xFF9600 ) ;
		m_pImgAffinity[i]->EnableWindow ( false ) ;
		m_pImgRefine[i]->EnableWindow ( false ) ;
	}
	CDlgMonsterStorage::EnableRows ( true ) ;
	char szPage[256] = { 0 } ;
	int nPageAmount = StoGetPageAmount () ;
	sprintf ( szPage, GameDataSetQuery()->GetStr ( 160460 ), m_nPage + 1, nPageAmount ) ;
	m_StaPageNum.SetWindowText ( szPage ) ;
	int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
	int nStart = m_nPage * 5 ;
	if ( nAmount - nStart > 5 )
		nAmount = nStart + 5 ;
	for ( i = nStart; i < nAmount; i++ )
	{
		CItem* pMonster = g_objHero.GetListItem ( i, STO_LIST ) ;
		if ( pMonster == NULL )
			continue ;
		int nRow = i % 5 ;
		m_pEdtName[nRow]->SetWindowText ( pMonster->GetMonsterName () ) ;
		char szText[256] = "" ;
		m_pImgHead[nRow]->EnableWindow ( true ) ;
		if ( pMonster->GetPackageType () == 2 )
		{
			m_pImgHead[nRow]->InsertImage ( NULL, pMonster->GetID (), pMonster->GetTypeID (), 3 ) ;
			continue ;
		}
		m_pImgHead[nRow]->InsertImage ( NULL, pMonster->GetID (), pMonster->GetTypeID (), pMonster->IsMonsterDie () ? false : true ) ;
		m_pBtnGetBack[nRow]->EnableWindow ( true ) ;
		_itoa ( pMonster->GetAmountLimit (), szText, 10 ) ;
		m_pStaLevel[nRow]->SetWindowText ( szText ) ;
		int nRebirth = pMonster->GetData274 () ;
		if ( nRebirth > 0 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 140047 ), nRebirth ) ;
			m_pStaRebirth[nRow]->SetWindowText ( szText ) ;
			m_pStaRebirth[nRow]->EnableWindow ( true ) ;
			m_pImgRebirth[nRow]->EnableWindow ( true ) ;
		}
		m_pStaQuality[nRow]->SetWindowText ( pMonster->GetRankName () ) ;
		if ( (int)pMonster->GetData2B0 () >= 100 )
		{
			m_pImgBg[nRow]->InsertImage ( "SPetDepotBG" ) ;
			m_pEdtName[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaIdent[nRow]->SetFontColor ( 0 ) ;
			m_pStaQuality[nRow]->SetFontColor ( 0 ) ;
			m_pStaLevel[nRow]->SetFontColor ( 0 ) ;
			if ( m_pImgRebirth[nRow]->IsWindowEnabled () )
				m_pImgRebirth[nRow]->InsertImage ( "PetDatum06" ) ;
			if ( m_pStaRebirth[nRow]->IsWindowEnabled () )
				m_pStaRebirth[nRow]->SetFontColor ( 0 ) ;
		}
		else
		{
			m_pImgBg[nRow]->InsertImage ( "PetDepotBG" ) ;
			m_pEdtName[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaIdent[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaQuality[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaLevel[nRow]->SetFontColor ( 0xFF9600 ) ;
			if ( m_pImgRebirth[nRow]->IsWindowEnabled () )
				m_pImgRebirth[nRow]->InsertImage ( "PetDatum07" ) ;
			if ( m_pStaRebirth[nRow]->IsWindowEnabled () )
				m_pStaRebirth[nRow]->SetFontColor ( 0xFF9600 ) ;
		}
		int nAmountMood = pMonster->GetAmount () ;
		m_pImgMood[nRow]->InsertImage ( "Mood" ) ;
		int nFrame = 0 ;
		if ( nAmountMood >= 50 && nAmountMood < 80 )
			nFrame = 1 ;
		else if ( nAmountMood >= 80 && nAmountMood < 100 )
			nFrame = 2 ;
		else if ( nAmountMood >= 100 && nAmountMood < 120 )
			nFrame = 3 ;
		else if ( nAmountMood >= 120 )
			nFrame = 4 ;
		m_pImgMood[nRow]->SetCurFrame ( nFrame ) ;
		int nIdent = pMonster->GetData2AC () ;
		if ( nIdent == 0 )
			sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
		else
			_itoa ( nIdent, szText, 10 ) ;
		m_pStaIdent[nRow]->SetWindowText ( szText ) ;
		m_pImgAffinity[nRow]->EnableWindow ( true ) ;
		m_pImgAffinity[nRow]->SetCurFrame ( pMonster->GetGem1 () - 1 ) ;
		if ( (int)pMonster->GetData0B4 () > 0 || pMonster->TestRankLevel () )
		{
			m_pImgRefine[nRow]->EnableWindow ( true ) ;
			char szLevel[256] = { 0 } ;
			pMonster->GetPetLevelText ( 0x10, szLevel ) ;
			m_pImgRefine[nRow]->InsertImage ( szLevel ) ;
		}
	}
}

void CDlgMonsterStorage::ResetCurMonster()
{
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonsterStorage::SetCurMonster(int nIndex)
{
	if ( !IsWindowEnabled () )
		return ;
	CItem* pMonster = g_objHero.GetListItem ( nIndex, STO_LIST ) ;
	int nQuality ;
	if ( pMonster == NULL )
	{
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		nQuality = nIndex ;
		m_nCurRow = 0 ;
		m_iCurMonster = 0 ;
		pMonster = g_objHero.GetListItem ( 0, STO_LIST ) ;
	}
	else
	{
		m_iCurMonster = nIndex ;
		nQuality = pMonster->GetData2B0 () ;
	}
	int i;
	switch ( m_btMode )
	{
	case 2:
		for ( i = 0; i < 5; i++ )
		{
			m_pImgBg[i]->EnableWindow ( false ) ;
			m_pImgHead[i]->EnableWindow ( false ) ;
		}
		CDlgMonsterStorage::SetTitle ( nQuality, m_btMode ) ;
		m_DlgMonsterSkill.EnableWindow ( false ) ;
		if ( pMonster != NULL && ( pMonster->GetTypeID () % 10000000 ) / 10000 == 108 )
		{
			CDlgMonsterStorage::OnChkList () ;
			return ;
		}
		if ( !CDlgMonsterStorage::IsEvolved ( m_iCurMonster ) )
		{
			m_DlgMonsterDetail2.EnableWindow ( true ) ;
			m_DlgMonsterDetail2.m_nMonster = m_iCurMonster ;
			m_DlgMonsterDetail2.SetMonsterInfo ( STO_LIST ) ;
			m_DlgMonsterDetail.EnableWindow ( false ) ;
		}
		else
		{
			m_DlgMonsterDetail.EnableWindow ( true ) ;
			m_DlgMonsterDetail.m_nMonster = m_iCurMonster ;
			m_DlgMonsterDetail.SetMonsterInfo ( STO_LIST ) ;
			m_DlgMonsterDetail2.EnableWindow ( false ) ;
		}
		CDlgMonsterStorage::SetSkillGrid () ;
		CDlgMonsterStorage::ShowSelect () ;
		return ;
	case 1:
		for ( i = 0; i < 5; i++ )
		{
			m_pImgBg[i]->EnableWindow ( false ) ;
			m_pImgHead[i]->EnableWindow ( false ) ;
		}
		CDlgMonsterStorage::SetTitle ( nQuality, m_btMode ) ;
		m_DlgMonsterDetail.EnableWindow ( false ) ;
		m_DlgMonsterDetail2.EnableWindow ( false ) ;
		m_DlgMonsterSkill.EnableWindow ( true ) ;
		m_DlgMonsterSkill.SetMonsterID ( m_iCurMonster, STO_LIST ) ;
		CDlgMonsterStorage::SetSkillGrid () ;
		CDlgMonsterStorage::ShowSelect () ;
		return ;
	case 0:
		for ( i = 0; i < 5; i++ )
		{
			m_pImgBg[i]->EnableWindow ( true ) ;
			m_pImgHead[i]->EnableWindow ( true ) ;
		}
		CDlgMonsterStorage::SetTitle ( nQuality, m_btMode ) ;
		m_DlgMonsterSkill.EnableWindow ( false ) ;
		m_DlgMonsterDetail.EnableWindow ( false ) ;
		m_DlgMonsterDetail2.EnableWindow ( false ) ;
		CDlgMonsterStorage::SetMonsterList () ;
		break ;
	}
	CDlgMonsterStorage::ShowSelect () ;
}

void CDlgMonsterStorage::OnChkList()
{
	m_ChkDetail.SetCheckValue ( 0 ) ;
	m_ChkList.SetCheckValue ( 1 ) ;
	m_btMode = 0 ;
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonsterStorage::OnChkDetail()
{
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( pMonster == NULL || pMonster->GetPackageType () == 2 )
	{
		m_ChkDetail.SetCheckValue ( 0 ) ;
		return ;
	}
	m_ChkList.SetCheckValue ( 0 ) ;
	m_ChkDetail.SetCheckValue ( 1 ) ;
	CDlgMonsterStorage::EnableRows ( false ) ;
	m_btMode = 2 ;
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonsterStorage::ShowSelect()
{
	if ( ( (UINT)m_iCurMonster < 5 ? 0 : 1 ) == m_nPage )
		m_pImgHead[m_nCurRow]->AddImageEffect ( "PetSelect", true, false ) ;
	for ( int i = 0; i < 5; i++ )
	{
		if ( m_btSelectMask & (BYTE)(int)pow ( 2.0, (double)i ) )
			m_pImgHead[i]->AddImageEffect ( "interface184", true, false ) ;
		else
			m_pImgHead[i]->DelImageEffect ( "interface184" ) ;
	}
}

void CDlgMonsterStorage::OnBtnPagedown()
{
	if ( g_objHero.GetListItemAmount ( STO_LIST ) >= 6 )
	{
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		m_nPage = 1 ;
		CDlgMonsterStorage::SetMonsterList () ;
		CDlgMonsterStorage::ShowSelect () ;
	}
}

void CDlgMonsterStorage::OnBtnPageup()
{
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_nPage = 0 ;
	CDlgMonsterStorage::SetMonsterList () ;
	CDlgMonsterStorage::ShowSelect () ;
}

BOOL CDlgMonsterStorage::IsAllEggs()
{
	int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
	int nEggs = 0 ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pMonster = g_objHero.GetListItem ( i, STO_LIST ) ;
		if ( pMonster != NULL && pMonster->GetPackageType () == 2 )
			nEggs++ ;
	}
	return nEggs == nAmount ;
}

void CDlgMonsterStorage::OnBtnPrev()
{
	int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
	if ( nAmount == 0 )
		return ;
	if ( m_iCurMonster == 0 )
		m_iCurMonster = nAmount - 1 ;
	else
		m_iCurMonster-- ;
	m_nPage = (UINT)m_iCurMonster / 5 ;
	if ( CDlgMonsterStorage::IsAllEggs () )
		return ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( pMonster != NULL && pMonster->GetPackageType () == 2 )
		CDlgMonsterStorage::OnBtnPrev () ;
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
	CDlgMonsterStorage::SetSkillGrid () ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_nCurRow = (UINT)m_iCurMonster % 5 ;
	CDlgMonsterStorage::ShowSelect () ;
}

void CDlgMonsterStorage::OnBtnNext()
{
	int nAmount = g_objHero.GetListItemAmount ( STO_LIST ) ;
	if ( nAmount == 0 )
		return ;
	m_iCurMonster = (UINT)( m_iCurMonster + 1 ) % (UINT)nAmount ;
	m_nPage = (UINT)m_iCurMonster / 5 ;
	if ( CDlgMonsterStorage::IsAllEggs () )
		return ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( pMonster != NULL && pMonster->GetPackageType () == 2 )
		CDlgMonsterStorage::OnBtnNext () ;
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
	CDlgMonsterStorage::SetSkillGrid () ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_nCurRow = (UINT)m_iCurMonster % 5 ;
	CDlgMonsterStorage::ShowSelect () ;
}

void CDlgMonsterStorage::EnableRows(BYTE btEnable)
{
	for ( int i = 0; i < 5; i++ )
	{
		m_pStaIdent[i]->EnableWindow ( btEnable ) ;
		m_pStaQuality[i]->EnableWindow ( btEnable ) ;
		m_pStaLevel[i]->EnableWindow ( btEnable ) ;
		m_pImgMood[i]->EnableWindow ( btEnable ) ;
		m_pStaRebirth[i]->EnableWindow ( btEnable ) ;
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pBtnGetBack[i]->EnableWindow ( false ) ;
	}
}

void CDlgMonsterStorage::OnBtnDrop()
{
	CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_MSG_TAKEBACK, ( STO_DLG_STORAGE << 16 ) | (WORD)m_iCurMonster ) ;
}

void CDlgMonsterStorage::OnChkSkill()
{
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( pMonster == NULL || pMonster->GetPackageType () == 2 )
	{
		m_ChkSkill.SetCheckValue ( 0 ) ;
		return ;
	}
	m_ChkDetail.SetCheckValue ( 0 ) ;
	m_ChkList.SetCheckValue ( 0 ) ;
	m_ChkSkill.SetCheckValue ( 1 ) ;
	CDlgMonsterStorage::EnableRows ( false ) ;
	if ( !m_DlgMonsterSkill.m_bShow )
	{
		m_DlgMonsterSkill.EnableWindow ( true ) ;
		m_DlgMonsterSkill.SetMonsterID ( m_iCurMonster, STO_LIST ) ;
	}
	m_btMode = 1 ;
	CDlgMonsterStorage::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonsterStorage::SetSkillGrid()
{
	m_GriSkill.RemoveIcon ( 0, 0, true ) ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, STO_LIST ) ;
	if ( pMonster == NULL )
	{
		m_iCurMonster = 0 ;
		m_GriSkill.SetAble3E ( 0 ) ;
		return ;
	}
	const int nTalent[5] = { pMonster->GetMagic1 (), pMonster->GetLucky (), pMonster->GetAddition (),
		pMonster->GetData2B4 (), pMonster->GetData2B5 () } ;
	std::vector<int> setTalent ;
	int i;
	for ( i = 0; i < 5; i++ )
	{
		if ( nTalent[i] > 0 && nTalent[i] < 0xFF )
			setTalent.push_back ( nTalent[i] ) ;
	}
	for ( i = 0; i < 5; i++ )
	{
		if ( nTalent[i] == 0xFF )
			setTalent.push_back ( nTalent[i] ) ;
	}
	int nAmount = 0 ;
	for ( ; (UINT)nAmount < setTalent.size (); nAmount++ )
		m_GriSkill.InsertIcon ( 1, 1, setTalent[nAmount], nAmount, 12, true ) ;
	m_GriSkill.SetAble3E ( nAmount ) ;
	for ( ; nAmount < 5; nAmount++ )
		m_GriSkill.InsertIcon ( 1, 1, 0, nAmount, 12, true ) ;
}

BOOL CDlgMonsterStorage::PreTranslateMessage(MSG* pMsg)
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	int i;
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		if ( m_btMode != 0 )
			return CMyDialog::PreTranslateMessage(pMsg);
		if ( g_bPickUp )
		{
			if ( m_nOpenMode == 1 && (int)g_objHero.GetData6298 ()->GetData () < 5 )
			{
				CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_MSG_REMOTE_CONFIRM, 0 ) ;
				return CMyDialog::PreTranslateMessage(pMsg);
			}
			CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_ON_ICON_DROP, STO_DLG_STORAGE ) ;
		}
		for ( i = 0; i < 5; i++ )
		{
			if ( !CDlgMonsterStorage::IsRowValid ( i ) )
				break ;
			CRect rect ;
			m_pImgBg[i]->GetWindowRect ( rect ) ;
			rect.OffsetRect ( 0, 15 ) ;
			if ( rect.PtInRect ( MousePoint ) )
			{
				m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
				m_pImgHead[i]->AddImageEffect ( "PetSelect", true, false ) ;
				m_nCurRow = i ;
				m_iCurMonster = m_nPage * 5 + i ;
				break ;
			}
		}
	}
	else if ( pMsg->message == WM_RBUTTONDOWN )
	{
		if ( g_bPickUp )
			CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_ON_ICON_DROP, STO_DLG_ALL ) ;
		else
		{
			GetCursorPos ( &MousePoint ) ;
			for ( i = 0; i < 5; i++ )
			{
				if ( !CDlgMonsterStorage::IsRowValid ( i ) )
					break ;
				CRect rect ;
				m_pImgHead[i]->GetWindowRect ( rect ) ;
				CRect rcBg ;
				m_pImgBg[i]->GetWindowRect ( rcBg ) ;
				if ( rect.PtInRect ( MousePoint ) || rcBg.PtInRect ( MousePoint ) )
					CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_MSG_TAKEBACK,
						( STO_DLG_STORAGE << 16 ) | (WORD)( m_nPage * 5 + i ) ) ;
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONDBLCLK )
	{
		GetCursorPos ( &MousePoint ) ;
		for ( i = 0; i < 5; i++ )
		{
			if ( !CDlgMonsterStorage::IsRowValid ( i ) )
				break ;
			CRect rect ;
			m_pImgHead[i]->GetWindowRect ( rect ) ;
			CRect rcBg ;
			m_pImgBg[i]->GetWindowRect ( rcBg ) ;
			if ( rect.PtInRect ( MousePoint ) || rcBg.PtInRect ( MousePoint ) )
				CDlgMonsterStorage::OnChkDetail () ;
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgMonsterStorage::SetTitle(int nQuality, int nMode)
{
	if ( ( nMode == 2 || nMode == 1 ) && nQuality >= 100 )
	{
		m_GriSkill.SetShowType ( 3 ) ;
		return ;
	}
	m_GriSkill.SetShowType ( 1 ) ;
}

void CDlgMonsterStorage::OnBtnClose()
{
	CDlgMonsterStorage::EnableWindow ( false ) ;
}

void CDlgMonsterStorage::OnBtnGetBack1()	{ CDlgMonsterStorage::GetBack ( m_nPage * 5 ) ; }
void CDlgMonsterStorage::OnBtnGetBack2()	{ CDlgMonsterStorage::GetBack ( m_nPage * 5 + 1 ) ; }
void CDlgMonsterStorage::OnBtnGetBack3()	{ CDlgMonsterStorage::GetBack ( m_nPage * 5 + 2 ) ; }
void CDlgMonsterStorage::OnBtnGetBack4()	{ CDlgMonsterStorage::GetBack ( m_nPage * 5 + 3 ) ; }
void CDlgMonsterStorage::OnBtnGetBack5()	{ CDlgMonsterStorage::GetBack ( m_nPage * 5 + 4 ) ; }

void CDlgMonsterStorage::GetBack(int nIndex)
{
	if ( g_objHero.GetPackageItemByIndex ( nIndex ) )
		CDlgMonsterStorage::GetParent()->PostMessage ( WM_MY_MESSAGE, STO_MSG_TAKEBACK, ( STO_DLG_STORAGE << 16 ) | (WORD)nIndex ) ;
}

void CDlgMonsterStorage::OnBtnNextPage()
{
	if ( StoGetPageAmount () > m_nPage + 1 )
	{
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		m_nPage++ ;
		CDlgMonsterStorage::SetMonsterList () ;
		CDlgMonsterStorage::ShowSelect () ;
	}
}

void CDlgMonsterStorage::OnBtnPrevPage()
{
	if ( m_nPage != 0 )
	{
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		m_nPage-- ;
		CDlgMonsterStorage::SetMonsterList () ;
		CDlgMonsterStorage::ShowSelect () ;
	}
}
