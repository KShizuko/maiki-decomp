#include "stdafx.h"
#include "myshell.h"
#include "DlgMonster.h"

#include "Hero.h"
#include "Pet.h"
#include "GameMsg.h"
#include "3dgameMap.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "MyShellDlg.h"
#include "Counsellor.h"
#include "FeatureHub.h"
#include "MyGameDataImp.h"
#include "Shop.h"
#include "3DRoleDataEx.h"
#include "SynPrompt.h"
#include "SynTotem.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern CMyShellDlg* gpDlgShell ;

const int	MON_ON_ICON_PICKUP		= 0x12 ;
const int	MON_ON_ICON_DROP		= 0x13 ;
const int	MON_DLG_ALL				= 0x3A ;
const int	MON_DLG_MONSTER			= 0x3D ;
const int	MON_MSG_CALLED_DROP		= 0x48 ;
const int	MON_MSG_ATTACHED_DROP	= 0x49 ;
const int	MON_MSG_SELECT			= 0x50 ;
const int	MON_ON_MONSTER_DROP		= 0x9E ;
const int	MON_MSG_EVOLVE			= 0xAF ;
const int	MON_MSG_BA				= 0xBA ;
const int	MON_MSG_BF				= 0xBF ;
const int	MON_MSG_EGG_TIP			= 0x4DE ;
const int	MON_CMD_CALLED			= CMD_NORMAL + 304 ;
const int	MON_CMD_KILLED			= CMD_NORMAL + 305 ;

static void MonPlaySound(CWnd* pWnd, const char* pszIndex)
{
	const char* pszSound = g_objFontScale.GetString(pWnd, CDlgMonster::IDD, pszIndex);
	if (pszSound && pszSound[0] != 0)
		RoleDataQuery()->PlaySound(pszSound, 0, 0, 0, 0, 100);
}

static BOOL MonIsMouseFocus(CWnd* pWnd)
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	pWnd->GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
		return false;
	return true;
}

CDlgMonster::CDlgMonster(CWnd* pParent )
	: CMyDialog(CDlgMonster::IDD, pParent)
{
	m_dwData301B0 = 0;
	m_iCurMonster = 0 ;
	m_CurMonsterID = 0;
	m_nListType = 0;
	m_btMode = 0;
	m_nPage = 0;
	m_nCurRow = 0;
	m_btData115 = 0;
	m_dwData138 = 0;
	m_nData13C = 1;
	m_dwData301F8 = 0;
	m_dwData140 = 0;
	m_dwData148 = 0;
	m_dwData144 = 0;
	m_dwData150 = 0;
	m_dwData14C = 0;
	m_dwData154 = 0;
	m_nData158 = 1;
	m_dwData15C = 0;
	m_nPageAmount = 0;
	m_dwDataF4 = 0;
	m_dwDataF8 = 0;
	m_dwData30200 = 0;
	m_btData301FC = 0;
	m_btData30208 = 0;
	m_dwData1E0 = 0;
	m_idData1E4 = 0;
	m_setData30220.clear () ;
	int i;
	for ( i = 0; i < 4; i++ )
	{
		m_pImgAffinity[i] = NULL ;
		m_pBtnRename[i] = NULL ;
		m_pBtnCheckIn[i] = NULL ;
		m_pBtnEudStone[i] = NULL ;
		m_pBtnTrade[i] = NULL ;
		m_pBtnAppraise[i] = NULL ;
		m_pImgLock[i] = NULL ;
		m_pImgBound[i] = NULL ;
		m_pImgUnbind[i] = NULL ;
		m_pBtnRegister[i] = NULL ;
		m_bMagicFixed[i] = 0 ;
	}
	m_pBtnCall[0] = &m_BtnCall1 ;
	m_pBtnCall[1] = &m_BtnCall2 ;
	m_pBtnCall[2] = &m_BtnCall3 ;
	m_pBtnCall[3] = &m_BtnCall4 ;
	m_pBtnAttach[0] = &m_BtnAttach1 ;
	m_pBtnAttach[1] = &m_BtnAttach2 ;
	m_pBtnAttach[2] = &m_BtnAttach3 ;
	m_pBtnAttach[3] = &m_BtnAttach4 ;
	m_pBtnEvolve[0] = &m_BtnEvolve1 ;
	m_pBtnEvolve[1] = &m_BtnEvolve2 ;
	m_pBtnEvolve[2] = &m_BtnEvolve3 ;
	m_pBtnEvolve[3] = &m_BtnEvolve4 ;
	m_pBtnPurchase[0] = &m_BtnPurchase1 ;
	m_pBtnPurchase[1] = &m_BtnPurchase2 ;
	m_pBtnPurchase[2] = &m_BtnPurchase3 ;
	m_pBtnPurchase[3] = &m_BtnPurchase4 ;
	m_pBtnRegister[0] = &m_BtnRegister1 ;
	m_pBtnRegister[1] = &m_BtnRegister2 ;
	m_pBtnRegister[2] = &m_BtnRegister3 ;
	m_pBtnRegister[3] = &m_BtnRegister4 ;
	m_pBtnContrast[0] = &m_BtnContrast1 ;
	m_pBtnContrast[1] = &m_BtnContrast2 ;
	m_pBtnContrast[2] = &m_BtnContrast3 ;
	m_pBtnContrast[3] = &m_BtnContrast4 ;
	m_pEdtName[0] = &m_EditMonster1 ;
	m_pEdtName[1] = &m_EditMonster2 ;
	m_pEdtName[2] = &m_EditMonster3 ;
	m_pEdtName[3] = &m_EditMonster4 ;
	m_pImgMood[0] = &m_ImgMood1 ;
	m_pImgMood[1] = &m_ImgMood2 ;
	m_pImgMood[2] = &m_ImgMood3 ;
	m_pImgMood[3] = &m_ImgMood4 ;
	m_pImgHead[0] = &m_ImgHead1 ;
	m_pImgHead[1] = &m_ImgHead2 ;
	m_pImgHead[2] = &m_ImgHead3 ;
	m_pImgHead[3] = &m_ImgHead4 ;
	m_pStaQuality[0] = &m_StaQuality1 ;
	m_pStaQuality[1] = &m_StaQuality2 ;
	m_pStaQuality[2] = &m_StaQuality3 ;
	m_pStaQuality[3] = &m_StaQuality4 ;
	m_pStaLevel[0] = &m_StaLevel1 ;
	m_pStaLevel[1] = &m_StaLevel2 ;
	m_pStaLevel[2] = &m_StaLevel3 ;
	m_pStaLevel[3] = &m_StaLevel4 ;
	m_pImgCrown[0] = &m_ImgCrown1 ;
	m_pImgCrown[1] = &m_ImgCrown2 ;
	m_pImgCrown[2] = &m_ImgCrown3 ;
	m_pImgCrown[3] = &m_ImgCrown4 ;
	m_pImgBg[0] = &m_ImgBg1 ;
	m_pImgBg[1] = &m_ImgBg2 ;
	m_pImgBg[2] = &m_ImgBg3 ;
	m_pImgBg[3] = &m_ImgBg4 ;
	m_pStaIdent[0] = &m_StaIdent1 ;
	m_pStaIdent[1] = &m_StaIdent2 ;
	m_pStaIdent[2] = &m_StaIdent3 ;
	m_pStaIdent[3] = &m_StaIdent4 ;
	m_pStaRebirth[0] = &m_StaRebirth1 ;
	m_pStaRebirth[1] = &m_StaRebirth2 ;
	m_pStaRebirth[2] = &m_StaRebirth3 ;
	m_pStaRebirth[3] = &m_StaRebirth4 ;
	m_pImgRebirth[0] = &m_ImgRebirth1 ;
	m_pImgRebirth[1] = &m_ImgRebirth2 ;
	m_pImgRebirth[2] = &m_ImgRebirth3 ;
	m_pImgRebirth[3] = &m_ImgRebirth4 ;
	m_pImgAffinity[0] = &m_ImgAffinity1 ;
	m_pImgAffinity[1] = &m_ImgAffinity2 ;
	m_pImgAffinity[2] = &m_ImgAffinity3 ;
	m_pImgAffinity[3] = &m_ImgAffinity4 ;
	m_pBtnRename[0] = &m_BtnRename1 ;
	m_pBtnRename[1] = &m_BtnRename2 ;
	m_pBtnRename[2] = &m_BtnRename3 ;
	m_pBtnRename[3] = &m_BtnRename4 ;
	m_pBtnCheckIn[0] = &m_BtnCheckIn1 ;
	m_pBtnCheckIn[1] = &m_BtnCheckIn2 ;
	m_pBtnCheckIn[2] = &m_BtnCheckIn3 ;
	m_pBtnCheckIn[3] = &m_BtnCheckIn4 ;
	m_pBtnEudStone[0] = &m_BtnEudStone1 ;
	m_pBtnEudStone[1] = &m_BtnEudStone2 ;
	m_pBtnEudStone[2] = &m_BtnEudStone3 ;
	m_pBtnEudStone[3] = &m_BtnEudStone4 ;
	m_pBtnTrade[0] = &m_BtnTrade1 ;
	m_pBtnTrade[1] = &m_BtnTrade2 ;
	m_pBtnTrade[2] = &m_BtnTrade3 ;
	m_pBtnTrade[3] = &m_BtnTrade4 ;
	m_pBtnAppraise[0] = &m_BtnAppraise1 ;
	m_pBtnAppraise[1] = &m_BtnAppraise2 ;
	m_pBtnAppraise[2] = &m_BtnAppraise3 ;
	m_pBtnAppraise[3] = &m_BtnAppraise4 ;
	m_pImgLock[0] = &m_ImgLock1 ;
	m_pImgLock[1] = &m_ImgLock2 ;
	m_pImgLock[2] = &m_ImgLock3 ;
	m_pImgLock[3] = &m_ImgLock4 ;
	m_pImgBound[0] = &m_ImgBound1 ;
	m_pImgBound[1] = &m_ImgBound2 ;
	m_pImgBound[2] = &m_ImgBound3 ;
	m_pImgBound[3] = &m_ImgBound4 ;
	m_pBtnRide[0] = &m_BtnRide1 ;
	m_pBtnRide[1] = &m_BtnRide2 ;
	m_pBtnRide[2] = &m_BtnRide3 ;
	m_pBtnRide[3] = &m_BtnRide4 ;
	m_pImgUnbind[0] = &m_ImgUnbind1 ;
	m_pImgUnbind[1] = &m_ImgUnbind2 ;
	m_pImgUnbind[2] = &m_ImgUnbind3 ;
	m_pImgUnbind[3] = &m_ImgUnbind4 ;
	m_pImgCounsel[0] = &m_ImgCounsel1 ;
	m_pImgCounsel[1] = &m_ImgCounsel2 ;
	m_pImgCounsel[2] = &m_ImgCounsel3 ;
	m_pImgCounsel[3] = &m_ImgCounsel4 ;
	m_pBtnForget[0] = &m_BtnForget1 ;
	m_pBtnForget[1] = &m_BtnForget2 ;
	m_pBtnForget[2] = &m_BtnForget3 ;
	m_pBtnForget[3] = &m_BtnForget4 ;
	m_pBtnForget[4] = &m_BtnForget5 ;
	m_pBtnEnrol[0] = &m_BtnEnrol1 ;
	m_pBtnEnrol[1] = &m_BtnEnrol2 ;
	m_pBtnEnrol[2] = &m_BtnEnrol3 ;
	m_pBtnEnrol[3] = &m_BtnEnrol4 ;
	m_pImgSuspicious[0] = &m_ImgSuspicious1 ;
	m_pImgSuspicious[1] = &m_ImgSuspicious2 ;
	m_pImgSuspicious[2] = &m_ImgSuspicious3 ;
	m_pImgSuspicious[3] = &m_ImgSuspicious4 ;
	m_pBtnMagicFix[0] = &m_BtnMagicFix1 ;
	m_pBtnMagicFix[1] = &m_BtnMagicFix2 ;
	m_pBtnMagicFix[2] = &m_BtnMagicFix3 ;
	m_pBtnMagicFix[3] = &m_BtnMagicFix4 ;
	m_pImgRefine[0] = &m_ImgRefine1 ;
	m_pImgRefine[1] = &m_ImgRefine2 ;
	m_pImgRefine[2] = &m_ImgRefine3 ;
	m_pImgRefine[3] = &m_ImgRefine4 ;
	m_pImgSpecialBuy[0] = &m_ImgSpecialBuy1 ;
	m_pImgSpecialBuy[1] = &m_ImgSpecialBuy2 ;
	m_pImgSpecialBuy[2] = &m_ImgSpecialBuy3 ;
	m_pImgSpecialBuy[3] = &m_ImgSpecialBuy4 ;
	m_pBtnTotem[0] = &m_BtnTotem1 ;
	m_pBtnTotem[1] = &m_BtnTotem2 ;
	m_pBtnTotem[2] = &m_BtnTotem3 ;
	m_pBtnTotem[3] = &m_BtnTotem4 ;
	strcpy ( m_szAniLocked, "PetAnimalocked" ) ;
	strcpy ( m_szAniNewLocked, "PetAniNewlocked" ) ;
	m_setData0E4.clear () ;
	for ( i = 0; i < 5; i++ )
		m_bForgetFocus[i] = 0 ;
}


void CDlgMonster::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 3246, m_ImgSpecialBuy4);
	DDX_Control(pDX, 3245, m_ImgSpecialBuy3);
	DDX_Control(pDX, 3244, m_ImgSpecialBuy2);
	DDX_Control(pDX, 3243, m_ImgSpecialBuy1);
	DDX_Control(pDX, 1985, m_BtnTotem4);
	DDX_Control(pDX, 1984, m_BtnTotem3);
	DDX_Control(pDX, 1983, m_BtnTotem2);
	DDX_Control(pDX, 1982, m_BtnTotem1);
	DDX_Control(pDX, 3239, m_ImgRefine4);
	DDX_Control(pDX, 3238, m_ImgRefine3);
	DDX_Control(pDX, 3236, m_ImgRefine1);
	DDX_Control(pDX, 3237, m_ImgRefine2);
	DDX_Control(pDX, 3268, m_BtnMagicFix4);
	DDX_Control(pDX, 3267, m_BtnMagicFix3);
	DDX_Control(pDX, 3266, m_BtnMagicFix2);
	DDX_Control(pDX, 3265, m_BtnMagicFix1);
	DDX_Control(pDX, 3235, m_ImgCounsel4);
	DDX_Control(pDX, 3234, m_ImgCounsel3);
	DDX_Control(pDX, 3233, m_ImgCounsel2);
	DDX_Control(pDX, 3232, m_ImgCounsel1);
	DDX_Control(pDX, 3110, m_ChkCounsel);
	DDX_Control(pDX, 2098, m_ImgSuspicious4);
	DDX_Control(pDX, 2097, m_ImgSuspicious3);
	DDX_Control(pDX, 2096, m_ImgSuspicious2);
	DDX_Control(pDX, 2095, m_ImgSuspicious1);
	DDX_Control(pDX, 1981, m_BtnEnrol4);
	DDX_Control(pDX, 1980, m_BtnEnrol3);
	DDX_Control(pDX, 1979, m_BtnEnrol2);
	DDX_Control(pDX, 1978, m_BtnEnrol1);
	DDX_Control(pDX, 1787, m_BtnForget4);
	DDX_Control(pDX, 1786, m_BtnForget3);
	DDX_Control(pDX, 1785, m_BtnForget2);
	DDX_Control(pDX, 1788, m_BtnForget5);
	DDX_Control(pDX, 1784, m_BtnForget1);
	DDX_Control(pDX, 2332, m_StaPageNum);
	DDX_Control(pDX, 2373, m_BtnUpRoll);
	DDX_Control(pDX, 2094, m_ImgUnbind4);
	DDX_Control(pDX, 2093, m_ImgUnbind3);
	DDX_Control(pDX, 2092, m_ImgUnbind2);
	DDX_Control(pDX, 2091, m_ImgUnbind1);
	DDX_Control(pDX, 1801, m_BtnRide1);
	DDX_Control(pDX, 1802, m_BtnRide2);
	DDX_Control(pDX, 1803, m_BtnRide3);
	DDX_Control(pDX, 1804, m_BtnRide4);
	DDX_Control(pDX, 2090, m_BtnRegister4);
	DDX_Control(pDX, 2089, m_BtnRegister3);
	DDX_Control(pDX, 2088, m_BtnRegister2);
	DDX_Control(pDX, 2083, m_BtnRegister1);
	DDX_Control(pDX, 2087, m_ImgBound4);
	DDX_Control(pDX, 2086, m_ImgBound3);
	DDX_Control(pDX, 2085, m_ImgBound2);
	DDX_Control(pDX, 2084, m_ImgBound1);
	DDX_Control(pDX, 2081, m_BtnContrast3);
	DDX_Control(pDX, 2082, m_BtnContrast4);
	DDX_Control(pDX, 2370, m_BtnContrast2);
	DDX_Control(pDX, 2369, m_BtnContrast1);
	DDX_Control(pDX, 2080, m_ImgLock4);
	DDX_Control(pDX, 2079, m_ImgLock3);
	DDX_Control(pDX, 2078, m_ImgLock2);
	DDX_Control(pDX, 2077, m_ImgLock1);
	DDX_Control(pDX, 1977, m_BtnAppraise4);
	DDX_Control(pDX, 1976, m_BtnAppraise3);
	DDX_Control(pDX, 1975, m_BtnAppraise2);
	DDX_Control(pDX, 1974, m_BtnAppraise1);
	DDX_Control(pDX, 2076, m_BtnPurchase4);
	DDX_Control(pDX, 2075, m_BtnPurchase3);
	DDX_Control(pDX, 2368, m_BtnPurchase2);
	DDX_Control(pDX, 2367, m_BtnPurchase1);
	DDX_Control(pDX, 1973, m_BtnTrade4);
	DDX_Control(pDX, 1972, m_BtnTrade3);
	DDX_Control(pDX, 1971, m_BtnTrade2);
	DDX_Control(pDX, 1970, m_BtnTrade1);
	DDX_Control(pDX, 2074, m_BtnEudStone4);
	DDX_Control(pDX, 2073, m_BtnEudStone3);
	DDX_Control(pDX, 2072, m_BtnEudStone2);
	DDX_Control(pDX, 2071, m_BtnEudStone1);
	DDX_Control(pDX, 1780, m_ImgBack2);
	DDX_Control(pDX, 1534, m_BtnCheckIn4);
	DDX_Control(pDX, 1533, m_BtnCheckIn3);
	DDX_Control(pDX, 1532, m_BtnCheckIn2);
	DDX_Control(pDX, 1969, m_BtnCheckIn1);
	DDX_Control(pDX, 2372, m_BtnDownRoll);
	DDX_Control(pDX, 1641, m_BtnRename4);
	DDX_Control(pDX, 1640, m_BtnRename3);
	DDX_Control(pDX, 1639, m_BtnRename2);
	DDX_Control(pDX, 1638, m_BtnRename1);
	DDX_Control(pDX, 1948, m_ImgAffinity4);
	DDX_Control(pDX, 1947, m_ImgAffinity3);
	DDX_Control(pDX, 1946, m_ImgAffinity2);
	DDX_Control(pDX, 1945, m_ImgAffinity1);
	DDX_Control(pDX, 1530, m_BtnEvolveAll);
	DDX_Control(pDX, 2070, m_ImgCrown4);
	DDX_Control(pDX, 2069, m_ImgCrown3);
	DDX_Control(pDX, 2068, m_ImgCrown2);
	DDX_Control(pDX, 2063, m_ImgCrown1);
	DDX_Control(pDX, 2209, m_BtnAttach1);
	DDX_Control(pDX, 2210, m_BtnAttach2);
	DDX_Control(pDX, 1781, m_BtnAttach3);
	DDX_Control(pDX, 1783, m_BtnAttach4);
	DDX_Control(pDX, 1782, m_BtnCall4);
	DDX_Control(pDX, 1779, m_BtnCall3);
	DDX_Control(pDX, 1776, m_BtnCall2);
	DDX_Control(pDX, 1774, m_BtnCall1);
	DDX_Control(pDX, 1777, m_BtnPrev);
	DDX_Control(pDX, 1778, m_BtnNext);
	DDX_Control(pDX, 1564, m_StaRebirth3);
	DDX_Control(pDX, 1563, m_StaRebirth2);
	DDX_Control(pDX, 1562, m_StaRebirth1);
	DDX_Control(pDX, 1565, m_StaRebirth4);
	DDX_Control(pDX, 2064, m_ImgRebirth1);
	DDX_Control(pDX, 2065, m_ImgRebirth2);
	DDX_Control(pDX, 2066, m_ImgRebirth3);
	DDX_Control(pDX, 2067, m_ImgRebirth4);
	DDX_Control(pDX, 2041, m_ImgHead1);
	DDX_Control(pDX, 2042, m_ImgHead2);
	DDX_Control(pDX, 2043, m_ImgHead3);
	DDX_Control(pDX, 2044, m_ImgHead4);
	DDX_Control(pDX, 2051, m_ImgMood1);
	DDX_Control(pDX, 2052, m_ImgMood2);
	DDX_Control(pDX, 2061, m_ImgMood3);
	DDX_Control(pDX, 2062, m_ImgMood4);
	DDX_Control(pDX, 2039, m_ImgBg4);
	DDX_Control(pDX, 2038, m_ImgBg3);
	DDX_Control(pDX, 2037, m_ImgBg2);
	DDX_Control(pDX, 2036, m_ImgBg1);
	DDX_Control(pDX, 1093, m_EditMonster1);
	DDX_Control(pDX, 1094, m_EditMonster2);
	DDX_Control(pDX, 1095, m_EditMonster3);
	DDX_Control(pDX, 1096, m_EditMonster4);
	DDX_Control(pDX, 2045, m_BtnEvolve1);
	DDX_Control(pDX, 1791, m_BtnEvolve2);
	DDX_Control(pDX, 1792, m_BtnEvolve3);
	DDX_Control(pDX, 1793, m_BtnEvolve4);
	DDX_Control(pDX, 1540, m_StaTitle);
	DDX_Control(pDX, 2047, m_StaIdent1);
	DDX_Control(pDX, 2048, m_StaIdent2);
	DDX_Control(pDX, 2049, m_StaIdent3);
	DDX_Control(pDX, 2050, m_StaIdent4);
	DDX_Control(pDX, 2053, m_StaLevel1);
	DDX_Control(pDX, 2054, m_StaLevel2);
	DDX_Control(pDX, 2055, m_StaLevel3);
	DDX_Control(pDX, 2056, m_StaLevel4);
	DDX_Control(pDX, 2057, m_StaQuality1);
	DDX_Control(pDX, 2058, m_StaQuality2);
	DDX_Control(pDX, 2059, m_StaQuality3);
	DDX_Control(pDX, 2060, m_StaQuality4);
	DDX_Control(pDX, 1860, m_GriSkill);
	DDX_Control(pDX, 1525, m_ChkSkill);
	DDX_Control(pDX, 1528, m_ChkDetail);
	DDX_Control(pDX, 1526, m_DropBtn);
	DDX_Control(pDX, 1527, m_ChkList);
	DDX_Control(pDX, 1529, m_ChkBook);
	DDX_Control(pDX, 1113, m_BtnHelp);
	DDX_Control(pDX, 1180, m_CloseBtn);
}

BEGIN_MESSAGE_MAP(CDlgMonster, CMyDialog)
	ON_BN_CLICKED(2209, OnBtnAttach1)
	ON_BN_CLICKED(2210, OnBtnAttach2)
	ON_BN_CLICKED(1781, OnBtnAttach3)
	ON_BN_CLICKED(1783, OnBtnAttach4)
	ON_BN_CLICKED(2041, OnImgHead1)
	ON_BN_CLICKED(2042, OnImgHead2)
	ON_BN_CLICKED(2043, OnImgHead3)
	ON_BN_CLICKED(2044, OnImgHead4)
	ON_BN_CLICKED(1774, OnBtnCall1)
	ON_BN_CLICKED(1776, OnBtnCall2)
	ON_BN_CLICKED(1779, OnBtnCall3)
	ON_BN_CLICKED(1782, OnBtnCall4)
	ON_BN_CLICKED(2045, OnBtnEvolve1)
	ON_BN_CLICKED(1791, OnBtnEvolve2)
	ON_BN_CLICKED(1792, OnBtnEvolve3)
	ON_BN_CLICKED(1793, OnBtnEvolve4)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDOWN()
	ON_BN_CLICKED(1525, OnChkSkill)
	ON_BN_CLICKED(1529, OnChkBook)
	ON_BN_CLICKED(1527, OnChkList)
	ON_BN_CLICKED(1180, OnBtnClose)
	ON_BN_CLICKED(1526, OnBtnDrop)
	ON_BN_CLICKED(1528, OnChkDetail)
	ON_BN_CLICKED(1624, OnBtnPagedown)
	ON_BN_CLICKED(1623, OnBtnPageup)
	ON_BN_CLICKED(1777, OnBtnPrev)
	ON_BN_CLICKED(1778, OnBtnNext)
	ON_BN_CLICKED(2063, OnImgCrown1)
	ON_BN_CLICKED(2068, OnImgCrown2)
	ON_BN_CLICKED(2069, OnImgCrown3)
	ON_BN_CLICKED(2070, OnImgCrown4)
	ON_BN_CLICKED(1530, OnBtnEvolveAll)
	ON_WM_TIMER()
	ON_BN_CLICKED(1638, OnBtnRename1)
	ON_BN_CLICKED(1639, OnBtnRename2)
	ON_BN_CLICKED(2076, OnBtnPurchase4)
	ON_BN_CLICKED(2075, OnBtnPurchase3)
	ON_BN_CLICKED(2367, OnBtnPurchase1)
	ON_BN_CLICKED(2368, OnBtnPurchase2)
	ON_BN_CLICKED(1640, OnBtnRename3)
	ON_BN_CLICKED(1641, OnBtnRename4)
	ON_BN_CLICKED(2372, OnBtnDownRoll)
	ON_BN_CLICKED(1969, OnBtnCheckIn1)
	ON_BN_CLICKED(1532, OnBtnCheckIn2)
	ON_BN_CLICKED(1533, OnBtnCheckIn3)
	ON_BN_CLICKED(1534, OnBtnCheckIn4)
	ON_BN_CLICKED(1970, OnBtnTrade1)
	ON_BN_CLICKED(1971, OnBtnTrade2)
	ON_BN_CLICKED(1972, OnBtnTrade3)
	ON_BN_CLICKED(1973, OnBtnTrade4)
	ON_BN_CLICKED(1982, OnBtnTotem1)
	ON_BN_CLICKED(1983, OnBtnTotem2)
	ON_BN_CLICKED(1984, OnBtnTotem3)
	ON_BN_CLICKED(1985, OnBtnTotem4)
	ON_BN_CLICKED(2071, OnBtnEudStone1)
	ON_BN_CLICKED(2072, OnBtnEudStone2)
	ON_BN_CLICKED(2073, OnBtnEudStone3)
	ON_BN_CLICKED(2074, OnBtnEudStone4)
	ON_BN_CLICKED(1974, OnBtnAppraise1)
	ON_BN_CLICKED(1975, OnBtnAppraise2)
	ON_BN_CLICKED(1976, OnBtnAppraise3)
	ON_BN_CLICKED(1977, OnBtnAppraise4)
	ON_BN_CLICKED(2369, OnBtnContrast1)
	ON_BN_CLICKED(2370, OnBtnContrast2)
	ON_BN_CLICKED(2081, OnBtnContrast3)
	ON_BN_CLICKED(2082, OnBtnContrast4)
	ON_BN_CLICKED(2083, OnBtnRegister1)
	ON_BN_CLICKED(2088, OnBtnRegister2)
	ON_BN_CLICKED(2089, OnBtnRegister3)
	ON_BN_CLICKED(2090, OnBtnRegister4)
	ON_BN_CLICKED(1801, OnBtnRide1)
	ON_BN_CLICKED(1802, OnBtnRide2)
	ON_BN_CLICKED(1803, OnBtnRide3)
	ON_BN_CLICKED(1804, OnBtnRide4)
	ON_BN_CLICKED(2373, OnBtnUpRoll)
	ON_BN_CLICKED(1784, OnBtnForget1)
	ON_BN_CLICKED(1785, OnBtnForget2)
	ON_BN_CLICKED(1786, OnBtnForget3)
	ON_BN_CLICKED(1787, OnBtnForget4)
	ON_BN_CLICKED(1788, OnBtnForget5)
	ON_BN_CLICKED(3110, OnChkCounsel)
	ON_BN_CLICKED(3232, OnImgCounsel)
	ON_BN_CLICKED(3233, OnImgCounsel)
	ON_BN_CLICKED(3234, OnImgCounsel)
	ON_BN_CLICKED(3235, OnImgCounsel)
END_MESSAGE_MAP()

BOOL CDlgMonster::IsRowValid(int nRow)
{
	int nAmount = g_objHero.GetListItemAmount(m_nListType);
	bool bValid = false;
	if (nRow < nAmount - m_nPage * 4)
		bValid = true;
	return bValid;
}

void CDlgMonster::CallMonster(int nRow)
{
	if (CDlgMonster::IsRowValid(nRow))
	{
		CItem *pMonster = g_objHero.GetItemByIndex(nRow + m_nPage * 4, PACKAGE_PET);
		if (pMonster == NULL)
			return;
		if (!g_objHero.IsDead())
		{
			OBJID idMonster = pMonster->GetID();
			if (g_objHero.GetPetByItemID(idMonster) != NULL)
			{
				g_objHero.KillEudenmon(idMonster);
				::PostCmd(MON_CMD_KILLED, 0);
				return;
			}
			if (pMonster->GetAmount() < 50)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10822));
			}
			else if (pMonster->GetAmountLimit() >= g_objHero.GetLev() + 10)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
			}
			else if (g_objHero.GetCallPetAmount() + g_objHero.GetPetItemAmount() >= (int)g_objHero.m_dwMaxPetCall)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
			}
			else if (g_objHero.GetLev() < pMonster->GetLevelRequired())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
			}
			else
			{
				BYTE btProfession = pMonster->GetProfessionRequired();
				if (btProfession != 0 && g_objHero.GetProfession() != btProfession)
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10808));
				}
				else
				{
					g_objHero.CallEudenmon(idMonster, 0);
					::PostCmd(MON_CMD_CALLED, 0);
					return;
				}
			}
		}
	}
	m_pBtnCall[nRow]->ChangeImage("PetGo1");
}

void CDlgMonster::AttachMonster(int nRow)
{
	CItem *pMonster = g_objHero.GetItemByIndex(nRow + m_nPage * 4, PACKAGE_PET);
	if (pMonster)
	{
		OBJID idMonster = pMonster->GetID();
		if (g_objHero.HasPetItem(idMonster))
			g_objHero.UnAttachEudemon(idMonster);
		else if (g_objHero.GetPetByItemID(idMonster) && !g_objHero.HasPetItem(idMonster))
			g_objHero.AttachEudemon(idMonster);
	}
}

void CDlgMonster::OnImgHead1()		{ CDlgMonster::SelectMonster(0); }
void CDlgMonster::OnImgHead2()		{ CDlgMonster::SelectMonster(1); }
void CDlgMonster::OnImgHead3()		{ CDlgMonster::SelectMonster(2); }
void CDlgMonster::OnImgHead4()		{ CDlgMonster::SelectMonster(3); }
void CDlgMonster::OnBtnCall1()		{ CDlgMonster::CallMonster(0); }
void CDlgMonster::OnBtnCall2()		{ CDlgMonster::CallMonster(1); }
void CDlgMonster::OnBtnCall3()		{ CDlgMonster::CallMonster(2); }
void CDlgMonster::OnBtnCall4()		{ CDlgMonster::CallMonster(3); }
void CDlgMonster::OnBtnAttach1()	{ CDlgMonster::AttachMonster(0); }
void CDlgMonster::OnBtnAttach2()	{ CDlgMonster::AttachMonster(1); }
void CDlgMonster::OnBtnAttach3()	{ CDlgMonster::AttachMonster(2); }
void CDlgMonster::OnBtnAttach4()	{ CDlgMonster::AttachMonster(3); }

LRESULT CDlgMonster::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		{
			if ( wParam == false )
			{
				CDlgMonster::KillTimer ( 1 ) ;
				CDlgMonster::KillTimer ( 2 ) ;
				CDlgMonster::KillTimer ( 3 ) ;
				CDlgMonster::KillTimer ( 4 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
				m_btMode = 0 ;
				if ( m_DlgMonsterSkill.m_bShow )
					m_DlgMonsterSkill.EnableWindow ( false ) ;
				if ( m_DlgEidolonSac.m_bShow )
					m_DlgEidolonSac.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail.m_bShow )
					m_DlgMonsterDetail.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail2.m_bShow )
					m_DlgMonsterDetail2.EnableWindow ( false ) ;
				if ( m_DlgEidolonSac.m_bShow )
					m_DlgEidolonSac.EnableWindow ( false ) ;
				int i;
				for ( i = 0; i < 4; i++ )
				{
					m_pBtnCheckIn[i]->EnableWindow ( false ) ;
					m_pBtnTrade[i]->EnableWindow ( false ) ;
					m_pBtnContrast[i]->EnableWindow ( false ) ;
					m_pBtnEnrol[i]->EnableWindow ( false ) ;
					m_pBtnTotem[i]->EnableWindow ( false ) ;
					m_pImgSpecialBuy[i]->EnableWindow ( false ) ;
				}
				m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
				m_iCurMonster = 0 ;
				m_CurMonsterID = 0 ;
				m_nListType = 0 ;
				m_btMode = 0 ;
				m_nPage = 0 ;
				m_nCurRow = 0 ;
				m_btData301FC = 0 ;
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_BA, 0 ) ;
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_BF, 0xC3 ) ;
				if ( m_nListType == 0 )
					CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_EGG_TIP, 0 ) ;
			}
			else
			{
				MonPlaySound ( this, "SoundOpen" ) ;
				m_pImgHead[m_nCurRow]->AddImageEffect ( "PetSelect", true, false ) ;
				if ( m_DlgMonsterDetail.m_bShow )
					m_DlgMonsterDetail.EnableWindow ( false ) ;
				if ( m_DlgMonsterDetail2.m_bShow )
					m_DlgMonsterDetail2.EnableWindow ( false ) ;
				if ( !m_DlgEidolonSac.m_bShow )
					m_DlgEidolonSac.EnableWindow ( true ) ;
				m_ChkSkill.SetCheckValue ( 0 ) ;
				m_ChkBook.SetCheckValue ( 0 ) ;
				m_ChkDetail.SetCheckValue ( 0 ) ;
				m_ChkList.SetCheckValue ( 0 ) ;
				m_ChkCounsel.SetCheckValue ( 0 ) ;
				m_BtnEvolveAll.EnableWindow ( false ) ;
				CDlgMonster::CheckEvolveAll () ;
				m_objSimpleRole.SetIndex ( -1 ) ;
				m_nPage = 0 ;
				m_nData158 = 1 ;
				CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
				if ( m_btData301FC )
					m_dwData30200 = TimeGet () ;
				g_objHero.QuerySynTotem ()->CheckItemFlag () ;
			}
		}
		break ;
	case WM_COMMAND:
		{
			if ( wParam == 1 )
				return true ;
			else if ( wParam == 2 )
			{
				CDlgMonster::OnBtnClose () ;
				return true ;
			}
		}
		break ;
	case WM_MY_MESSAGE:
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, wParam, lParam ) ;
		break ;
	case WM_MY_MESSAGE + 1:
		CDlgMonster::OnMonsterDrop () ;
		break ;
	}

	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonster::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect;
	CDlgMonster::GetDlgRect(rect);
	m_nSlideFrom = 2 ;

	m_CloseBtn.Init(rect.left,rect.top,"PetClose",0,0,"NULL",2);
	m_CloseBtn.SetEffectType ( 1 ) ;
	m_BtnHelp.Init(rect.left,rect.top,"PetHelp",0,0,"NULL",2);
	m_BtnHelp.SetEffectType ( 1 ) ;
	m_ImgBack2.Init(rect.left,rect.top,"PetMainBG2",2);
	m_ImgBack2.EnableWindow ( false ) ;
	m_ChkSkill.Init(rect.left,rect.top,"PetSkill",2);
	m_ChkDetail.Init(rect.left,rect.top,"PetParticular",2);
	m_ChkList.Init(rect.left,rect.top,"PetList",2);
	m_ChkBook.Init(rect.left,rect.top,"PetCollection2",2);
	m_BtnEvolveAll.Init(rect.left,rect.top,"PetEvoAll",0,0,"NULL",2);
	m_BtnEvolveAll.EnableWindow ( false ) ;
	m_ChkBook.EnableWindow ( false ) ;
	m_DropBtn.Init(rect.left,rect.top,"PetDoff",0,0,"NULL",2);

	m_BtnCall1.Init(rect.left,rect.top,"PetGo1",2);
	m_BtnCall2.Init(rect.left,rect.top,"PetGo1",2);
	m_BtnCall3.Init(rect.left,rect.top,"PetGo1",2);
	m_BtnCall4.Init(rect.left,rect.top,"PetGo1",2);

	m_BtnAttach1.Init(rect.left,rect.top,"PetJoin",2);
	m_BtnAttach2.Init(rect.left,rect.top,"PetJoin",2);
	m_BtnAttach3.Init(rect.left,rect.top,"PetJoin",2);
	m_BtnAttach4.Init(rect.left,rect.top,"PetJoin",2);

	m_BtnRide1.Init(rect.left,rect.top,"PetrRide",2);
	m_BtnRide2.Init(rect.left,rect.top,"PetrRide",2);
	m_BtnRide3.Init(rect.left,rect.top,"PetrRide",2);
	m_BtnRide4.Init(rect.left,rect.top,"PetrRide",2);

	m_GriSkill.Init(rect.left,rect.top,1,5,0x3F);
	m_GriSkill.SetShowType ( 1 ) ;

	m_BtnEvolve1.Init(rect.left,rect.top,"PetEvolve");
	m_BtnEvolve2.Init(rect.left,rect.top,"PetEvolve");
	m_BtnEvolve3.Init(rect.left,rect.top,"PetEvolve");
	m_BtnEvolve4.Init(rect.left,rect.top,"PetEvolve");

	m_BtnPurchase4.Init(rect.left,rect.top,"EduPurchase-Btn");
	m_BtnPurchase3.Init(rect.left,rect.top,"EduPurchase-Btn");
	m_BtnPurchase2.Init(rect.left,rect.top,"EduPurchase-Btn");
	m_BtnPurchase1.Init(rect.left,rect.top,"EduPurchase-Btn");
	m_BtnRegister4.Init(rect.left,rect.top,"register");
	m_BtnRegister3.Init(rect.left,rect.top,"register");
	m_BtnRegister2.Init(rect.left,rect.top,"register");
	m_BtnRegister1.Init(rect.left,rect.top,"register");
	m_BtnContrast1.Init(rect.left,rect.top,"contrast");
	m_BtnContrast2.Init(rect.left,rect.top,"contrast");
	m_BtnContrast3.Init(rect.left,rect.top,"contrast");
	m_BtnContrast4.Init(rect.left,rect.top,"contrast");

	m_EditMonster1.SetParent ( this ) ;
	m_EditMonster2.SetParent ( this ) ;
	m_EditMonster3.SetParent ( this ) ;
	m_EditMonster4.SetParent ( this ) ;
	m_EditMonster1.Init(rect.left,rect.top,false,"PublicSashName03",0x000000,0xffffff);
	m_EditMonster1.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster2.Init(rect.left,rect.top,false,"PublicSashName03",0x000000,0xffffff);
	m_EditMonster2.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster3.Init(rect.left,rect.top,false,"PublicSashName03",0x000000,0xffffff);
	m_EditMonster3.SetLimitText (_MAX_NAMESIZE -1);
	m_EditMonster4.Init(rect.left,rect.top,false,"PublicSashName03",0x000000,0xffffff);
	m_EditMonster4.SetLimitText (_MAX_NAMESIZE -1);
	int i;
	for ( i = 0; i < 4; i++ )
	{
		m_pEdtName[i]->EnableWindow ( false ) ;
		m_pEdtName[i]->SetFontColor ( 0xFF9600 ) ;
	}

	m_DlgMonsterSkill.Register ( IDD_DIALOG_MONSTERSKILL, this, 2, 0 ) ;
	CRect Mrect;
	m_DlgMonsterSkill.GetDlgRect ( Mrect ) ;
	m_DlgMonsterSkill.SetDlgPos ( 45, 26, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterSkill.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterSkill.EnableWindow ( false ) ;
	m_DlgEidolonSac.Register ( 378, this, 0, 0 ) ;
	m_DlgEidolonSac.GetDlgRect ( Mrect ) ;
	m_DlgEidolonSac.SetDlgPos ( 48, rect.Height () - Mrect.Height () - 30, Mrect.Width (), Mrect.Height () ) ;
	m_DlgEidolonSac.ShowWindow ( SW_NORMAL ) ;
	m_DlgEidolonSac.EnableWindow ( false ) ;
	m_DlgMonsterDetail.Register ( 410, this, 2, 0 ) ;
	m_DlgMonsterDetail.GetDlgRect ( Mrect ) ;
	m_DlgMonsterDetail.SetDlgPos ( 45, 26, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterDetail.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterDetail.EnableWindow ( false ) ;
	m_DlgMonsterDetail2.Register ( 416, this, 2, 0 ) ;
	m_DlgMonsterDetail2.GetDlgRect ( Mrect ) ;
	m_DlgMonsterDetail2.SetDlgPos ( 45, 26, Mrect.Width (), Mrect.Height () ) ;
	m_DlgMonsterDetail2.ShowWindow ( SW_NORMAL ) ;
	m_DlgMonsterDetail2.EnableWindow ( false ) ;

	m_ImgMood1.Init(rect.left,rect.top,NULL,2);
	m_ImgMood2.Init(rect.left,rect.top,NULL,2);
	m_ImgMood3.Init(rect.left,rect.top,NULL,2);
	m_ImgMood4.Init(rect.left,rect.top,NULL,2);

	m_ImgCrown4.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown3.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown2.Init(rect.left,rect.top,NULL,2);
	m_ImgCrown1.Init(rect.left,rect.top,NULL,2);

	m_ImgHead1.Init(rect.left,rect.top,NULL,PETFACE_IMAGE);
	m_ImgHead2.Init(rect.left,rect.top,NULL,PETFACE_IMAGE);
	m_ImgHead3.Init(rect.left,rect.top,NULL,PETFACE_IMAGE);
	m_ImgHead4.Init(rect.left,rect.top,NULL,PETFACE_IMAGE);

	m_ImgBg1.Init(rect.left,rect.top,"PetShow",2);
	m_ImgBg2.Init(rect.left,rect.top,"PetShow",2);
	m_ImgBg3.Init(rect.left,rect.top,"PetShow",2);
	m_ImgBg4.Init(rect.left,rect.top,"PetShow",2);

	int nFontName = 2 ;
	int nFontType = 0 ;
	::IniDataGet ( "ini/VersionSetup.ini", GameDataSetQuery()->GetVersionInfo (), "PetFontName", nFontName, 0 ) ;
	::IniDataGet ( "ini/VersionSetup.ini", GameDataSetQuery()->GetVersionInfo (), "PetFontType", nFontType, 0 ) ;
	for ( i = 0; i < 4; i++ )
	{
		m_pStaQuality[i]->Init(rect.left,rect.top);
		m_pStaQuality[i]->SetFontName ( nFontName ) ;
		m_pStaQuality[i]->SetFontType ( nFontType ) ;
		m_pStaQuality[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaLevel[i]->Init(rect.left,rect.top);
		m_pStaLevel[i]->SetFontName ( nFontName ) ;
		m_pStaLevel[i]->SetFontType ( nFontType ) ;
		m_pStaLevel[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaIdent[i]->Init(rect.left,rect.top);
		m_pStaIdent[i]->SetFontName ( nFontName ) ;
		m_pStaIdent[i]->SetFontType ( nFontType ) ;
		m_pStaIdent[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaRebirth[i]->Init(rect.left,rect.top);
		m_pStaRebirth[i]->SetFontName ( nFontName ) ;
		m_pStaRebirth[i]->SetFontType ( nFontType ) ;
		m_pStaRebirth[i]->SetFontColor ( 0xFF9600 ) ;
		m_pImgSuspicious[i]->Init(rect.left,rect.top,"PetSuspicious",2);
		m_pImgRebirth[i]->Init(rect.left,rect.top,"PetDatum07",2);
		m_pImgAffinity[i]->Init(rect.left,rect.top,"PetStyle01",2);
		m_pBtnRename[i]->Init(rect.left,rect.top,"PetChange",0,0,"NULL",2);
		m_pBtnCheckIn[i]->Init(rect.left,rect.top,"PetCheck",0,0,"NULL",2);
		m_pBtnEnrol[i]->Init(rect.left,rect.top,"enrol",0,0,"NULL",2);
		m_pBtnEudStone[i]->Init(rect.left,rect.top,"Peteudstone");
		m_pBtnTrade[i]->Init(rect.left,rect.top,"PetTrade",0,0,"NULL",2);
		m_pImgLock[i]->Init(rect.left,rect.top,"PetLock",2);
		m_pBtnTotem[i]->Init(rect.left,rect.top,"pettotemenrol",0,0,"NULL",2);
		m_pImgBound[i]->Init(rect.left,rect.top,m_szAniLocked,2);
		m_pImgUnbind[i]->Init(rect.left,rect.top,m_szAniNewLocked,2);
		m_pImgCounsel[i]->Init(rect.left,rect.top,"counsellor-but-b",2);
		m_pBtnMagicFix[i]->Init(rect.left,rect.top,"PetMagicFix",0,0,"NULL",2);
		m_pImgRefine[i]->Init(rect.left,rect.top,"PetNo16",2);
		m_pImgSpecialBuy[i]->Init(rect.left,rect.top,"Petespecialbuy",2);
	}

	m_BtnPrev.Init(rect.left,rect.top,"PublicTurnL");
	m_BtnNext.Init(rect.left,rect.top,"PublicTurnR");
	m_StaTitle.Init(rect.left,rect.top,3);
	m_StaTitle.SetFontType ( 2 ) ;
	m_StaTitle.SetFontName ( 2 ) ;
	m_StaTitle.SetFontColor ( 0xFDE9AA ) ;
	m_StaTitle.SetWindowText ( GameDataSetQuery()->GetStr ( 160119 ) ) ;

	m_DlgMonsterDetail.EnableWindow ( false ) ;
	m_DlgMonsterDetail2.EnableWindow ( false ) ;
	m_DlgMonsterSkill.EnableWindow ( false ) ;

	m_BtnAppraise1.Init(rect.left,rect.top,"appraise",0,0,"NULL",2);
	m_BtnAppraise2.Init(rect.left,rect.top,"appraise",0,0,"NULL",2);
	m_BtnAppraise3.Init(rect.left,rect.top,"appraise",0,0,"NULL",2);
	m_BtnAppraise4.Init(rect.left,rect.top,"appraise",0,0,"NULL",2);
	m_BtnDownRoll.Init(rect.left,rect.top,"downroll");
	m_BtnUpRoll.Init(rect.left,rect.top,"Uproll");
	m_StaPageNum.Init(rect.left,rect.top,3);
	m_BtnForget1.Init(rect.left,rect.top,"PetClos");
	m_BtnForget2.Init(rect.left,rect.top,"PetClos");
	m_BtnForget3.Init(rect.left,rect.top,"PetClos");
	m_BtnForget4.Init(rect.left,rect.top,"PetClos");
	m_BtnForget5.Init(rect.left,rect.top,"PetClos");
	m_ChkCounsel.Init(rect.left,rect.top,"counsellor-counsellor",2);

	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetAniNewlocked", EXIGENCE_IMMEDIATE, 30000 ) ;
	if ( pAni )
		m_nAniFrames = pAni->GetFrameAmount () ;
	else
		m_nAniFrames = 0 ;
	m_nData30230 = 0 ;
	m_nData30234 = 0 ;
	sscanf ( GameDataSetQuery()->GetStr ( 127790 ), "%d %d", &m_nData30230, &m_nData30234 ) ;

	m_strBg = "PetMainBG1" ;
	return TRUE;
}

BOOL CDlgMonster::Show()
{
	if ( CMyDialog::Show () )
		CDlgMonster::ShowEggTip () ;
	if(m_bShow)
	{
		g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
		IAni* ShowAni ;
		if ( m_nPage == 2 )
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetMainBG3", EXIGENCE_IMMEDIATE ) ;
		else
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, m_strBg.c_str (), EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni == NULL )
			return FALSE ;
		ShowAni->Show( 0, m_Pnt.x, m_Pnt.y ) ;
		m_CloseBtn.Show(m_Pnt.x,m_Pnt.y);
		m_BtnHelp.Show(m_Pnt.x,m_Pnt.y);

		if ( m_btMode == 1 || m_btMode == 2 )
		{
			m_ImgBack2.Show ( m_Pnt.x, m_Pnt.y ) ;
			CItem* pPetItem = g_objHero.GetListItem ( CDlgMonster::GetCurMonster (), 0 ) ;
			if ( pPetItem != NULL )
			{
				CPet* pPet = g_objHero.GetPetByItem ( pPetItem->GetID () ) ;
				if ( pPet != NULL )
				{
					int i;
					for ( i = 0; i < 5; i++ )
						m_GriSkill.SetEnable ( true, i ) ;
					if ( pPetItem->IsMonsterDie () || pPetItem->GetWarGhostExp () == 0
						|| ( !g_objHero.HasPetItem ( pPetItem->GetID () ) && g_objHero.GetPetByItemID ( pPetItem->GetID () ) == NULL ) )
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
						}
					}
				}
			}
		}

		switch ( m_btMode )
		{
		case 2:
			if ( m_DlgMonsterDetail.IsWindowEnabled () )
				m_DlgMonsterDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
			if ( m_DlgMonsterDetail2.IsWindowEnabled () )
				m_DlgMonsterDetail2.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_GriSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
			{
				for ( int i = 0; i < 5; i++ )
				{
					if ( m_pBtnForget[i]->IsWindowEnabled () )
					{
						m_pBtnForget[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
						if ( m_pBtnForget[i]->IsMouseFocus () )
						{
							m_bForgetFocus[i] = true ;
							CRect rcForget ;
							m_pBtnForget[i]->GetWindowRect ( rcForget ) ;
							CDlgMonster::ScreenToClient ( rcForget ) ;
							char szText[64] = "" ;
							strcpy ( szText, GameDataSetQuery()->GetStr ( 160405 ) ) ;
							::ShowTipText ( szText, rcForget.left + m_Pnt.x, rcForget.top + m_Pnt.y, 4, 0xFFFFFF, 0 ) ;
						}
						else
							m_bForgetFocus[i] = false ;
					}
				}
			}
			break ;
		case 1:
			m_DlgMonsterSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnPrev.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_BtnNext.Show ( m_Pnt.x, m_Pnt.y ) ;
			m_GriSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
			{
				for ( int i = 0; i < 5; i++ )
				{
					if ( m_pBtnForget[i]->IsWindowEnabled () )
					{
						m_pBtnForget[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
						if ( m_pBtnForget[i]->IsMouseFocus () )
						{
							m_bForgetFocus[i] = true ;
							CRect rcForget ;
							m_pBtnForget[i]->GetWindowRect ( rcForget ) ;
							CDlgMonster::ScreenToClient ( rcForget ) ;
							char szText[64] = "" ;
							strcpy ( szText, GameDataSetQuery()->GetStr ( 160405 ) ) ;
							::ShowTipText ( szText, rcForget.left + m_Pnt.x, rcForget.top + m_Pnt.y, 4, 0xFFFFFF, 0 ) ;
						}
						else
							m_bForgetFocus[i] = false ;
					}
				}
			}
			break ;
		case 0:
			{
				IAni* pAniBg = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetInfoBG07", EXIGENCE_IMMEDIATE ) ;
				if ( pAniBg != NULL )
				{
					m_ImgBg1.Show ( m_Pnt.x, m_Pnt.y ) ;
					m_ImgBg2.Show ( m_Pnt.x, m_Pnt.y ) ;
					m_ImgBg3.Show ( m_Pnt.x, m_Pnt.y ) ;
					m_ImgBg4.Show ( m_Pnt.x, m_Pnt.y ) ;
				}
				int i;
				for ( i = 0; i < 4; i++ )
				{
					m_pEdtName[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pStaIdent[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pStaQuality[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pStaLevel[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pImgMood[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pBtnRename[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pStaRebirth[i]->IsWindowEnabled () )
						m_pStaRebirth[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pImgRebirth[i]->IsWindowEnabled () )
						m_pImgRebirth[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnCall[i]->IsWindowEnabled () )
						m_pBtnCall[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnAttach[i]->IsWindowEnabled () )
						m_pBtnAttach[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnRide[i]->IsWindowEnabled () )
						m_pBtnRide[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					m_pImgHead[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_dwData1E0 )
					{
						if ( m_bMagicFixed[i] )
						{
							IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetMagicRefine", EXIGENCE_IMMEDIATE ) ;
							if ( pAni != NULL )
							{
								CRect rcHead ;
								m_pImgHead[i]->GetWindowRect ( rcHead ) ;
								CDlgMonster::ScreenToClient ( rcHead ) ;
								pAni->Show ( 0, m_nData30230 + rcHead.left + m_Pnt.x, m_nData30234 + m_Pnt.y + rcHead.top ) ;
							}
						}
						if ( FeatureHubQuery()->IsMarked374 ( m_pImgHead[i]->GetImageRealID () ) )
						{
							IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetPutInto", EXIGENCE_IMMEDIATE ) ;
							if ( pAni != NULL )
							{
								CRect rcHead ;
								m_pImgHead[i]->GetWindowRect ( rcHead ) ;
								CDlgMonster::ScreenToClient ( rcHead ) ;
								pAni->Show ( 0, rcHead.left + m_Pnt.x, m_Pnt.y + rcHead.top ) ;
							}
						}
					}
					if ( m_pImgCrown[i]->IsWindowEnabled () )
						m_pImgCrown[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnEvolve[i]->IsWindowEnabled () )
						m_pBtnEvolve[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnRegister[i]->IsWindowEnabled () )
						m_pBtnRegister[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnPurchase[i]->IsWindowEnabled () )
					{
						CItem* pItem = g_objHero.GetItem ( m_pImgHead[i]->GetImageRealID (), true ) ;
						if ( pItem != NULL )
						{
							if ( pItem->GetRecord0A8 () == NULL )
							{
								pItem->FreeRecord0A8 () ;
								m_pBtnPurchase[i]->EnableWindow ( false ) ;
							}
							else if ( pItem->GetRecord0A8 () != NULL
								&& ( (DWORD*)pItem->GetRecord0A8 () )[2] + 600000 < ::TimeGet () )
							{
								pItem->FreeRecord0A8 () ;
								m_pBtnPurchase[i]->EnableWindow ( false ) ;
							}
						}
						m_pBtnPurchase[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					CPet* pPet = g_objHero.GetPetByItem ( m_pImgHead[i]->GetImageRealID () ) ;
					if ( pPet != NULL && pPet->m_bFlag1224 )
						m_pImgHead[i]->AddImageEffect ( "combatforbid2", false, false ) ;
					if ( m_pImgAffinity[i]->IsWindowEnabled () )
						m_pImgAffinity[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_dwData140 && m_pBtnCheckIn[i]->IsWindowEnabled () )
						m_pBtnCheckIn[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnEnrol[i]->IsWindowEnabled () )
						m_pBtnEnrol[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_dwData148 && m_pBtnTrade[i]->IsWindowEnabled () )
						m_pBtnTrade[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnTotem[i]->IsWindowEnabled () )
						m_pBtnTotem[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_setData30220.size () != 0 && m_pBtnContrast[i]->IsWindowEnabled () )
						m_pBtnContrast[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnEudStone[i]->IsWindowEnabled () )
						m_pBtnEudStone[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pBtnAppraise[i]->IsWindowEnabled () )
						m_pBtnAppraise[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( m_pImgSuspicious[i]->IsWindowEnabled () )
						m_pImgSuspicious[i]->Show ( m_Pnt.x, m_Pnt.y ) ;
				}
				m_StaPageNum.Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_BtnDownRoll.IsWindowEnabled () )
					m_BtnDownRoll.Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_BtnUpRoll.IsWindowEnabled () )
					m_BtnUpRoll.Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( pAniBg != NULL )
					m_DlgEidolonSac.Show ( m_Pnt.x, m_Pnt.y ) ;
				if ( m_BtnDownRoll.IsWindowEnabled () && m_BtnDownRoll.IsMouseFocus () )
				{
					CRect rcRoll ;
					m_BtnDownRoll.GetWindowRect ( rcRoll ) ;
					CDlgMonster::ScreenToClient ( rcRoll ) ;
					DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160117 ), NULL, 16 ) ;
					::ShowTipText ( GameDataSetQuery()->GetStr ( 160084 ), rcRoll.left + m_Pnt.x, rcRoll.top + m_Pnt.y, 12, dwColor, 0 ) ;
				}
				if ( m_BtnUpRoll.IsWindowEnabled () && m_BtnUpRoll.IsMouseFocus () )
				{
					CRect rcRoll ;
					m_BtnUpRoll.GetWindowRect ( rcRoll ) ;
					CDlgMonster::ScreenToClient ( rcRoll ) ;
					DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160117 ), NULL, 16 ) ;
					::ShowTipText ( GameDataSetQuery()->GetStr ( 160085 ), rcRoll.left + m_Pnt.x, rcRoll.top + m_Pnt.y, 12, dwColor, 0 ) ;
				}
				{
					POINT ptMouse ;
					::GetCursorPos ( &ptMouse ) ;
					int nFocus = -1 ;
					CRect rcRebirth ;
					for ( i = 0; i < 4; i++ )
					{
						if ( m_pStaRebirth[i]->IsWindowEnabled () )
						{
							m_pStaRebirth[i]->GetWindowRect ( rcRebirth ) ;
							if ( ::PtInRect ( rcRebirth, ptMouse ) )
							{
								nFocus = i ;
								break ;
							}
						}
					}
					if ( nFocus != -1 )
					{
						CDlgMonster::ScreenToClient ( rcRebirth ) ;
						CItem* pItem = g_objHero.GetItem ( m_pImgHead[nFocus]->GetImageRealID (), true ) ;
						if ( pItem != NULL )
						{
							char szTip[128] = "" ;
							int nAmount14 = 0 ;
							if ( pItem->QueryEudemonInfo () != NULL )
								nAmount14 = (int)pItem->QueryEudemonInfo ()->m_dwData14 ;
							if ( pItem->QueryEudemonInfo () != NULL && nAmount14 > 0 )
							{
								OBJID idType = pItem->GetTypeID () ;
								IRoleDataEx* pDataEx = RoleDataQueryEx () ;
								DWORD dwRank = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData274 : 0 ;
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 160729 ), dwRank, pDataEx->GetMergeInfo ( idType ), nAmount14 ) ;
							}
							else
							{
								OBJID idType = pItem->GetTypeID () ;
								IRoleDataEx* pDataEx = RoleDataQueryEx () ;
								DWORD dwRank = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData274 : 0 ;
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 127204 ), dwRank, pDataEx->GetMergeInfo ( idType ) ) ;
							}
							::ShowTipText ( szTip, rcRebirth.left + m_Pnt.x, rcRebirth.top + m_Pnt.y, (int)strlen ( szTip ) / 2 + 1, 0xFFFFFF, 0 ) ;
						}
					}
				}

				int nAmount = g_objHero.GetListItemAmount ( m_nListType ) ;
				int nStart = m_nPage * 4 ;
				if ( nAmount - nStart > 4 )
					nAmount = nStart + 4 ;
				for ( i = nStart; i < nAmount; i++ )
				{
					CItem* pMonster = g_objHero.GetListItem ( i, m_nListType ) ;
					if ( pMonster == NULL )
						continue ;
					int nRow = i % 4 ;
					if ( pMonster->GetData2E4 ( 7 ) & 0x02 )
					{
						m_pImgLock[nRow]->EnableWindow ( true ) ;
						m_pImgLock[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					else
						m_pImgLock[nRow]->EnableWindow ( false ) ;
					if ( pMonster->GetData2E4 ( 7 ) & 0x08 )
					{
						m_pImgBound[nRow]->EnableWindow ( true ) ;
						m_pImgBound[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					else
						m_pImgBound[nRow]->EnableWindow ( false ) ;
					if ( CounsellorQuery()->GetActive ( pMonster->GetID () ) )
					{
						m_pImgCounsel[nRow]->EnableWindow ( true ) ;
						IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "counsellor-but-b", EXIGENCE_IMMEDIATE ) ;
						int nFrames = 0 ;
						if ( pAni != NULL )
							nFrames = pAni->GetFrameAmount () ;
						if ( nFrames == 0 )
							nFrames = 1 ;
						m_pImgCounsel[nRow]->SetCurFrame ( ( ::TimeGet () / 100 ) % nFrames ) ;
						m_pImgCounsel[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					else
						m_pImgCounsel[nRow]->EnableWindow ( false ) ;
					BOOL bRefineTimed = false ;
					if ( (int)pMonster->GetData0B4 () > 0 )
					{
						if ( pMonster->TestRankLevel () )
							bRefineTimed = true ;
						else
						{
							m_pImgRefine[nRow]->SetCurFrame ( 2 ) ;
							if ( m_pImgRefine[nRow]->IsWindowEnabled () )
								m_pImgRefine[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
						}
					}
					else if ( pMonster->GetData0B4 () == 0 && pMonster->TestRankLevel () )
						bRefineTimed = true ;
					if ( bRefineTimed )
					{
						m_pImgRefine[nRow]->SetCurFrame ( ( ::TimeGet () / 200 ) % 3 ) ;
						m_pImgRefine[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					if ( m_pBtnMagicFix[nRow]->IsWindowEnabled () )
						m_pBtnMagicFix[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					if ( pMonster->QueryEudemonInfo () != NULL && pMonster->QueryEudemonInfo ()->m_dwData2C != 0 )
					{
						m_pImgUnbind[nRow]->EnableWindow ( true ) ;
						if ( m_btData301FC )
						{
							if ( m_nAniFrames > 0 )
								m_pImgUnbind[nRow]->SetCurFrame ( ::TimeGet () % (DWORD)m_nAniFrames ) ;
						}
						else
							m_pImgUnbind[nRow]->SetCurFrame ( 0 ) ;
						m_pImgUnbind[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
					}
					else
						m_pImgUnbind[nRow]->EnableWindow ( false ) ;
					if ( m_pImgMood[nRow]->IsWindowEnabled () && m_pImgMood[nRow]->IsMouseFocus () )
					{
						char szTip[32] ;
						sprintf ( szTip, "%d", pMonster->GetAmount () ) ;
						CRect rcMood ;
						m_pImgMood[nRow]->GetWindowRect ( rcMood ) ;
						CDlgMonster::ScreenToClient ( rcMood ) ;
						CMyBitmap::ShowString ( rcMood.left + m_Pnt.x + 4, rcMood.top + m_Pnt.y - 14, 0xffffff, szTip ) ;
					}
					if ( m_pStaQuality[nRow]->IsWindowEnabled () && m_pStaQuality[nRow]->IsMouseFocus () )
					{
						if ( !pMonster->HasRank () )
							continue ;
						int nRank = pMonster->GetData2B0 () ;
						int nRankInt = nRank / 100 ;
						CRect rcQuality ;
						m_pStaQuality[nRow]->GetWindowRect ( rcQuality ) ;
						CDlgMonster::ScreenToClient ( rcQuality ) ;
						int nShowY = rcQuality.top + m_Pnt.y - 20 ;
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
						CDlgMonster::ScreenToClient ( rcAffinity ) ;
						char szTip[255] = "" ;
						DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160118 ), NULL, 16 ) ;
						if ( pMonster->GetGem1 () == 5 )
						{
							strcpy ( szTip, GameDataSetQuery()->GetStr ( 160081 ) ) ;
							::ShowTipText ( szTip, rcAffinity.left + m_Pnt.x, rcAffinity.top + m_Pnt.y, 21, dwColor, 0 ) ;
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
							::ShowTipText ( szTip, rcAffinity.left + m_Pnt.x, rcAffinity.top + m_Pnt.y, 21, dwColor, 1 ) ;
						}
					}
					{
						int nStone = 0 ;
						if ( pMonster->QueryEudemonInfo () != NULL )
							nStone = (int)pMonster->QueryEudemonInfo ()->m_dwData24 ;
						if ( nStone < 2 && (DWORD)pMonster->GetAmountLimit () <= g_objHero.GetLev () + 3 )
							m_pBtnEudStone[nRow]->ChangeImage ( "Peteudstone" ) ;
						else if ( ( nStone < 2 && (DWORD)pMonster->GetAmountLimit () > g_objHero.GetLev () + 3 ) || ( nStone >= 2 && nStone < 5 ) )
							m_pBtnEudStone[nRow]->ChangeImage ( "Petexpball" ) ;
						else if ( nStone == 5 )
							m_pBtnEudStone[nRow]->ChangeImage ( "PeteudGraystone" ) ;
						if ( m_nListType == 0 )
							m_pBtnEudStone[nRow]->EnableWindow ( true ) ;
						if ( m_pBtnEudStone[nRow]->IsWindowEnabled () && m_pBtnEudStone[nRow]->IsMouseFocus () )
						{
							CRect rcStone ;
							m_pBtnEudStone[nRow]->GetWindowRect ( rcStone ) ;
							CDlgMonster::ScreenToClient ( rcStone ) ;
							DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160126 ), NULL, 16 ) ;
							char szTip[255] = "" ;
							if ( nStone < 2 )
							{
								if ( (DWORD)pMonster->GetAmountLimit () <= g_objHero.GetLev () + 3 )
									sprintf ( szTip, GameDataSetQuery()->GetStr ( 160123 ), pMonster->GetMonsterName () ) ;
								else if ( (DWORD)pMonster->GetAmountLimit () > g_objHero.GetLev () + 3 )
									sprintf ( szTip, GameDataSetQuery()->GetStr ( 160124 ), pMonster->GetMonsterName (), 5 - nStone ) ;
								else if ( nStone == 5 )
									sprintf ( szTip, GameDataSetQuery()->GetStr ( 160125 ) ) ;
							}
							else if ( nStone < 5 )
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 160122 ), pMonster->GetMonsterName (), 5 - nStone ) ;
							else if ( nStone == 5 )
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 160125 ) ) ;
							::ShowTipText ( szTip, rcStone.left + m_Pnt.x, rcStone.top + m_Pnt.y, 21, dwColor, 0 ) ;
						}
					}
					if ( m_pBtnPurchase[nRow]->IsWindowEnabled () && m_pBtnPurchase[nRow]->IsMouseFocus () )
					{
						CRect rcPurchase ;
						m_pBtnPurchase[nRow]->GetWindowRect ( rcPurchase ) ;
						CDlgMonster::ScreenToClient ( rcPurchase ) ;
						char szTip[255] = "" ;
						if ( pMonster->GetRecord0A8 () != NULL )
						{
							if ( ( (DWORD*)pMonster->GetRecord0A8 () )[5] == 1 )
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 129105 ), pMonster->GetName (), ( (DWORD*)pMonster->GetRecord0A8 () )[4] ) ;
							else
								sprintf ( szTip, GameDataSetQuery()->GetStr ( 129106 ), pMonster->GetName (), ( (DWORD*)pMonster->GetRecord0A8 () )[4] ) ;
						}
						::ShowTipText ( szTip, rcPurchase.left + m_Pnt.x, rcPurchase.top + m_Pnt.y, 21, 0xFFFFFF, 0 ) ;
					}
					if ( m_pImgBound[nRow]->IsWindowEnabled () && m_pImgBound[nRow]->IsMouseFocus () )
					{
						CRect rcBound ;
						m_pImgBound[nRow]->GetWindowRect ( rcBound ) ;
						CDlgMonster::ScreenToClient ( rcBound ) ;
						char szTip[256] = "" ;
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 160240 ) ) ;
						::ShowTipText ( szTip, rcBound.left + m_Pnt.x, rcBound.top + m_Pnt.y, 21, 0xFFFFFF, 0 ) ;
					}
					if ( m_pImgUnbind[nRow]->IsWindowEnabled () && m_pImgUnbind[nRow]->IsMouseFocus () )
					{
						CRect rcUnbind ;
						m_pImgUnbind[nRow]->GetWindowRect ( rcUnbind ) ;
						CDlgMonster::ScreenToClient ( rcUnbind ) ;
						DWORD dwTime = 0 ;
						if ( pMonster->QueryEudemonInfo () != NULL )
							dwTime = pMonster->QueryEudemonInfo ()->m_dwData2C ;
						char szTip[256] = "" ;
						sprintf ( szTip, GameDataSetQuery()->GetStr ( 160310 ), pMonster->GetMonsterName (),
							dwTime / 1000000, ( dwTime % 1000000 ) / 10000, ( dwTime % 10000 ) / 100 ) ;
						::ShowTipText ( szTip, rcUnbind.left + m_Pnt.x, rcUnbind.top + m_Pnt.y, 21, 0xFFFFFF, 0 ) ;
					}
					if ( m_pBtnEnrol[nRow]->IsWindowEnabled () && m_pBtnEnrol[nRow]->IsMouseFocus () )
					{
						CRect rcEnrol ;
						m_pBtnEnrol[nRow]->GetWindowRect ( rcEnrol ) ;
						CDlgMonster::ScreenToClient ( rcEnrol ) ;
						char szTip[256] = "" ;
						strcpy ( szTip, GameDataSetQuery()->GetStr ( 160600 ) ) ;
						::ShowTipText ( szTip, rcEnrol.left + m_Pnt.x, rcEnrol.top + m_Pnt.y, 21, 0xFFFFFF, 0 ) ;
					}
					if ( m_pImgCounsel[nRow]->IsWindowEnabled () && m_pImgCounsel[nRow]->IsMouseFocus () )
					{
						CRect rcCounsel ;
						m_pImgCounsel[nRow]->GetWindowRect ( rcCounsel ) ;
						CDlgMonster::ScreenToClient ( rcCounsel ) ;
						char szTip[256] = "" ;
						COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActive ( pMonster->GetID () ) ;
						if ( pInfo != NULL )
						{
							if ( CounsellorQuery()->IsKind ( pInfo, 6 ) )
							{
								COUNSELLOR_SHOW infoShow ;
								if ( CounsellorQuery()->GetShow ( pInfo, &infoShow, 0 ) )
								{
									CCounsellor* pCounsellor = CounsellorQuery () ;
									IGameDataSet* pDataSet = GameDataSetQuery () ;
									double dValue = (double)abs ( (int)infoShow.fValue ) ;
									sprintf ( szTip, pDataSet->GetStr ( 161286 ), pCounsellor->GetKindName ( pInfo->nType / 10 ), dValue ) ;
								}
							}
							else
							{
								CCounsellor* pCounsellor = CounsellorQuery () ;
								CCounsellor* pCounsellorKind = CounsellorQuery () ;
								IGameDataSet* pDataSet = GameDataSetQuery () ;
								const char* pszTip = pCounsellor->GetTip ( pInfo ) ;
								const char* pszKind = pCounsellorKind->GetKindName ( pInfo->nType / 10 ) ;
								sprintf ( szTip, pDataSet->GetStr ( 127424 ), pszKind, pszTip ) ;
							}
							::ShowTipText ( szTip, rcCounsel.left + m_Pnt.x, rcCounsel.top + m_Pnt.y, 23, 0xFFFFFF, 0 ) ;
						}
					}
					if ( m_pImgSuspicious[nRow]->IsWindowEnabled () )
					{
						m_pImgSuspicious[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
						if ( m_pImgHead[nRow]->IsMouseFocus () )
						{
							CRect rcHead ;
							m_pImgHead[nRow]->GetWindowRect ( rcHead ) ;
							CDlgMonster::ScreenToClient ( rcHead ) ;
							::ShowTipText ( GameDataSetQuery()->GetStr ( 127329 ), rcHead.left + m_Pnt.x, rcHead.top + m_Pnt.y, 4, 0xFF0000, 0 ) ;
						}
					}
					if ( m_pImgSpecialBuy[nRow]->IsWindowEnabled () )
					{
						m_pImgSpecialBuy[nRow]->Show ( m_Pnt.x, m_Pnt.y ) ;
						if ( m_pImgSpecialBuy[nRow]->IsMouseFocus () )
						{
							CRect rcBuy ;
							m_pImgSpecialBuy[nRow]->GetWindowRect ( rcBuy ) ;
							CDlgMonster::ScreenToClient ( rcBuy ) ;
							char szTip[512] = "" ;
							strcpy ( szTip, pMonster->GetMaskText ( 7 ) ) ;
							::RemoveChar ( szTip, '#' ) ;
							::ShowTipText ( szTip, rcBuy.left + m_Pnt.x, rcBuy.top + m_Pnt.y, 16, 0xFFFFFF, 0 ) ;
						}
					}
				}
			}
			break ;
		}

		if (m_DropBtn.IsWindowEnabled ())
			m_DropBtn.Show(m_Pnt.x,m_Pnt.y);
		if ( m_ChkSkill.IsWindowEnabled () )
			m_ChkSkill.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkDetail.IsWindowEnabled () )
			m_ChkDetail.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkList.IsWindowEnabled () )
			m_ChkList.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_ChkBook.IsWindowEnabled () )
			m_ChkBook.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_BtnEvolveAll.IsWindowEnabled () )
			m_BtnEvolveAll.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_dwData30200 > 0 && ::TimeGet () - m_dwData30200 > 10000 )
		{
			m_btData301FC = 0 ;
			m_dwData30200 = 0 ;
		}
		if ( m_ChkCounsel.IsWindowEnabled () )
			m_ChkCounsel.Show ( m_Pnt.x, m_Pnt.y ) ;
		if ( m_nListType == 0 && !m_btData30208 && g_objHero.GetLev () >= 20 && !CounsellorQuery()->IsAllAppointed () )
		{
			CRect rcCheck ;
			m_ChkCounsel.GetWindowRect ( rcCheck ) ;
			CDlgMonster::ScreenToClient ( rcCheck ) ;
			int nWorldX, nWorldY ;
			g_objGameMap.Screen2World ( rcCheck.left + m_Pnt.x, rcCheck.top + m_Pnt.y, nWorldX, nWorldY ) ;
			int nBgX, nBgY ;
			g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
			if ( !m_objEffect.TestEffect ( "counsellor_flash" ) )
				m_objEffect.Add ( "counsellor_flash", 0, 0, 0, 0 ) ;
			m_objEffect.Show ( nBgX, nBgY, "counsellor_flash" ) ;
		}
		if ( m_btMode == 0 )
		{
			int nAmount = g_objHero.GetListItemAmount ( m_nListType ) ;
			int nStart = m_nPage * 4 ;
			if ( nAmount - nStart > 4 )
				nAmount = nStart + 4 ;
			for ( int i = nStart; i < nAmount; i++ )
			{
				CItem* pMonster = g_objHero.GetListItem ( i, m_nListType ) ;
				if ( pMonster == NULL )
					continue ;
				int nRow = i % 4 ;
				if ( m_pImgRefine[nRow]->IsWindowEnabled () && m_pImgRefine[nRow]->IsMouseFocus () )
				{
					CRect rcRefine ;
					m_pImgRefine[nRow]->GetWindowRect ( rcRefine ) ;
					CDlgMonster::ScreenToClient ( rcRefine ) ;
					m_DlgMonsterDetail.ShowRefineTip ( rcRefine.left + m_Pnt.x, rcRefine.top + m_Pnt.y, pMonster, 1 ) ;
				}
			}
		}
	}
	return TRUE ;
}

void CDlgMonster::OnBtnClose()
{
	MonPlaySound ( this, "SoundClose" ) ;
	CDlgMonster::EnableWindow(false);
}

void CDlgMonster::SetCurMonsterIndex(int nIndex)
{
	m_iCurMonster = nIndex;
}

int CDlgMonster::GetCurMonster()
{
	return m_iCurMonster ;
}

void CDlgMonster::SetCurMonster(int nIndex)
{
	if ( !CDlgMonster::IsWindowEnabled () )
		return ;
	CItem *pMonster = g_objHero.GetListItem ( nIndex, m_nListType ) ;
	if ( pMonster == NULL )
	{
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		m_nCurRow = 0 ;
		m_iCurMonster = 0 ;
	}
	else
	{
		m_iCurMonster = nIndex ;
		pMonster->HasRank () ;
	}
	int i;
	switch ( m_btMode )
	{
	case 2:
		m_BtnPrev.EnableWindow ( true ) ;
		m_BtnNext.EnableWindow ( true ) ;
		m_DlgMonsterSkill.EnableWindow ( false ) ;
		m_DlgEidolonSac.EnableWindow ( false ) ;
		m_GriSkill.EnableWindow ( true ) ;
		m_ChkDetail.EnableWindow ( false ) ;
		m_ChkList.EnableWindow ( true ) ;
		for ( i = 0; i < 4; i++ )
		{
			m_pBtnRename[i]->EnableWindow ( false ) ;
			m_pImgBg[i]->EnableWindow ( false ) ;
			m_pBtnEudStone[i]->EnableWindow ( false ) ;
			m_pImgLock[i]->EnableWindow ( false ) ;
			m_pImgBound[i]->EnableWindow ( false ) ;
			m_pImgUnbind[i]->EnableWindow ( false ) ;
		}
		if ( !CDlgMonster::IsEvolved ( m_iCurMonster ) )
		{
			m_DlgMonsterDetail2.m_nMonster = m_iCurMonster ;
			m_DlgMonsterDetail2.EnableWindow ( true ) ;
			m_DlgMonsterDetail2.SetMonsterInfo ( m_nListType ) ;
			m_DlgMonsterDetail.EnableWindow ( false ) ;
		}
		else
		{
			m_DlgMonsterDetail.m_nMonster = m_iCurMonster ;
			m_DlgMonsterDetail.EnableWindow ( true ) ;
			m_DlgMonsterDetail.SetMonsterInfo ( m_nListType ) ;
			m_DlgMonsterDetail2.EnableWindow ( false ) ;
		}
		CDlgMonster::SetSkillGrid () ;
		CDlgMonster::ShowSelect () ;
		return ;
	case 1:
		m_BtnPrev.EnableWindow ( true ) ;
		m_BtnNext.EnableWindow ( true ) ;
		m_GriSkill.EnableWindow ( true ) ;
		m_DlgMonsterDetail.EnableWindow ( false ) ;
		m_DlgMonsterDetail2.EnableWindow ( false ) ;
		m_DlgEidolonSac.EnableWindow ( false ) ;
		m_DlgMonsterSkill.EnableWindow ( true ) ;
		for ( i = 0; i < 4; i++ )
		{
			m_pBtnRename[i]->EnableWindow ( false ) ;
			m_pImgBg[i]->EnableWindow ( false ) ;
			m_pBtnEudStone[i]->EnableWindow ( false ) ;
			m_pImgLock[i]->EnableWindow ( false ) ;
			m_pImgBound[i]->EnableWindow ( false ) ;
			m_pImgUnbind[i]->EnableWindow ( false ) ;
		}
		m_DlgMonsterSkill.SetMonsterID ( m_iCurMonster, m_nListType ) ;
		CDlgMonster::SetSkillGrid () ;
		CDlgMonster::ShowSelect () ;
		return ;
	case 0:
		m_BtnPrev.EnableWindow ( false ) ;
		m_BtnNext.EnableWindow ( false ) ;
		m_DlgEidolonSac.EnableWindow ( true ) ;
		m_GriSkill.EnableWindow ( false ) ;
		m_DlgEidolonSac.SetLock ( m_nListType ) ;
		m_DlgMonsterSkill.EnableWindow ( false ) ;
		m_DlgMonsterDetail.EnableWindow ( false ) ;
		m_DlgMonsterDetail2.EnableWindow ( false ) ;
		m_ChkDetail.EnableWindow ( true ) ;
		m_ChkList.EnableWindow ( false ) ;
		for ( i = 0; i < 4; i++ )
		{
			m_pBtnRename[i]->EnableWindow ( true ) ;
			m_pImgBg[i]->EnableWindow ( true ) ;
			m_pBtnEudStone[i]->EnableWindow ( false ) ;
		}
		for ( i = 0; i < 5; i++ )
			m_pBtnForget[i]->EnableWindow ( false ) ;
		CDlgMonster::SetMonsterList () ;
		break ;
	}
	CDlgMonster::ShowSelect () ;
}

void CDlgMonster::SetMonsterList()
{
	if ( !m_bCreated )
		return ;
	CDlgMonster::EnableRows ( true ) ;
	CDlgMonster::ClearMonsterList () ;
	int nAmount = g_objHero.GetListItemAmount ( m_nListType ) ;
	int nPages = ( nAmount % 4 == 0 ) ? nAmount / 4 : nAmount / 4 + 1 ;
	char szPage[32] = "" ;
	m_nPageAmount = nPages ;
	if ( nPages < m_nPage + 1 )
		m_nPageAmount = m_nPage + 1 ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageAmount ) ;
	m_StaPageNum.SetWindowText ( szPage ) ;
	m_BtnDownRoll.EnableWindow ( true ) ;
	m_BtnUpRoll.EnableWindow ( true ) ;
	if ( m_nListType == 0 )
	{
		g_objHero.SortPetPackage ( 0 ) ;
		g_objHero.SortPetPackage ( 2 ) ;
		g_objHero.SortPetPackage ( 1 ) ;
		g_objHero.FillIdData1A30 () ;
	}
	int i = m_nPage * 4 ;
	if ( nAmount - i > 4 )
		nAmount = i + 4 ;
	for ( ; i < nAmount; i++ )
	{
		CItem* pMonster = g_objHero.GetListItem ( i, m_nListType ) ;
		int nRow = i % 4 ;
		if ( pMonster == NULL )
			continue ;
		m_pImgHead[nRow]->InsertImage ( NULL, pMonster->GetID (), pMonster->GetTypeID (), pMonster->IsMonsterDie () ? false : true ) ;
		if ( pMonster->TestStatus ( 0x40 ) )
			m_pImgSuspicious[nRow]->EnableWindow ( true ) ;
		m_pEdtName[nRow]->SetWindowText ( pMonster->GetMonsterName () ) ;
		char szText[256] = "" ;
		m_pImgHead[nRow]->EnableWindow ( true ) ;
		if ( pMonster->GetData278 () != 0 )
		{
			m_pImgCrown[nRow]->EnableWindow ( true ) ;
			IRoleData* pRoleData = RoleDataQuery () ;
			DynaRankInfo* pInfo = pRoleData->GetDynaRankInfo ( pMonster->GetData27C (), 0 ) ;
			if ( pInfo != NULL )
				m_pImgCrown[nRow]->AddImageEffect ( pInfo->setStr[0].c_str (), true, true ) ;
		}
		_itoa ( pMonster->GetAmountLimit (), szText, 10 ) ;
		m_pStaLevel[nRow]->SetWindowText ( szText ) ;
		if ( pMonster->GetRecord0A8 () != NULL && pMonster->GetData390 () == 0 )
			m_pBtnPurchase[nRow]->EnableWindow ( true ) ;
		if ( pMonster->GetData28 () )
			m_pBtnRegister[nRow]->EnableWindow ( true ) ;
		if ( (int)pMonster->GetData0B4 () > 0 || pMonster->TestRankLevel () )
		{
			m_pImgRefine[nRow]->EnableWindow ( true ) ;
			char szRefine[256] = "" ;
			pMonster->GetPetLevelText ( 0x10, szRefine ) ;
			m_pImgRefine[nRow]->InsertImage ( szRefine ) ;
		}
		if ( m_nListType == 0 )
		{
			if ( m_dwData1E0 && pMonster->TestRankLevel () )
			{
				if ( m_idData1E4 == pMonster->GetID () )
				{
					m_pBtnMagicFix[nRow]->EnableWindow ( false ) ;
					m_bMagicFixed[nRow] = TRUE ;
				}
				else
					m_pBtnMagicFix[nRow]->EnableWindow ( true ) ;
			}
			m_pBtnEvolve[nRow]->EnableWindow ( CDlgMonster::CanEvolve ( i ) ? true : false ) ;
			CPet* pPet = g_objHero.GetPetByItemID ( pMonster->GetID () ) ;
			if ( pPet != NULL )
			{
				m_pBtnCall[nRow]->ChangeImage ( "PetRecall" ) ;
				if ( !m_pBtnCall[nRow]->IsWindowEnabled () )
					m_pBtnCall[nRow]->EnableWindow ( true ) ;
				if ( !g_objHero.HasPetItem ( pMonster->GetID () ) && pMonster->TestData270 ( 1 ) && g_objHero.GetLev () >= 10
					&& !pPet->TestStatus ( USERSTATUS_GHOST ) )
				{
					if ( !m_pBtnAttach[nRow]->IsWindowEnabled () )
						m_pBtnAttach[nRow]->EnableWindow ( true ) ;
					m_pBtnAttach[nRow]->ChangeImage ( "PetJoin" ) ;
				}
			}
			else
			{
				if ( g_objHero.HasPetItem ( pMonster->GetID () ) )
				{
					m_pBtnAttach[nRow]->ChangeImage ( "PetDisjoint" ) ;
					m_pBtnAttach[nRow]->EnableWindow ( true ) ;
					m_pBtnCall[nRow]->EnableWindow ( false ) ;
				}
				else
				{
					m_pBtnAttach[nRow]->EnableWindow ( false ) ;
					if ( !m_pBtnCall[nRow]->IsWindowEnabled () )
						m_pBtnCall[nRow]->EnableWindow ( true ) ;
					m_pBtnCall[nRow]->ChangeImage ( "PetGo1" ) ;
				}
			}
			if ( g_objHero.GetPetByItemID ( pMonster->GetID () ) != NULL )
				m_pBtnCall[nRow]->ChangeImage ( "PetRecall" ) ;
			else
				m_pBtnCall[nRow]->ChangeImage ( "PetGo1" ) ;
			if ( pMonster->TestData270 ( 4 ) )
			{
				m_pBtnRide[nRow]->EnableWindow ( true ) ;
				OBJID idRide = g_objHero.m_Info.dwData90 ;
				if ( idRide == pMonster->GetID () && g_objHero.GetMount () != 0 )
					m_pBtnRide[nRow]->ChangeImage ( "PetDismount" ) ;
				else
					m_pBtnRide[nRow]->ChangeImage ( "PetrRide" ) ;
			}
			if ( m_dwData148 )
				m_pBtnTrade[nRow]->EnableWindow ( true ) ;
			if ( g_objHero.QuerySynTotem ()->HasItemFlag ( pMonster->GetID (), 1 ) && !pMonster->TestStatus ( 0x40 ) )
				m_pBtnTotem[nRow]->EnableWindow ( true ) ;
			if ( m_setData30220.size () > 0 )
			{
				for ( UINT k = 0; k < m_setData30220.size (); k++ )
				{
					OBJID idType = m_setData30220[k] ;
					if ( ( CItem::TypeIs9899 ( idType ) && CItem::TypeIs7073 ( pMonster->GetTypeID () ) )
						|| ( CItem::TypeIs9899 ( pMonster->GetTypeID () ) && CItem::TypeIs7073 ( idType ) )
						|| ( pMonster->GetTypeID () / 10 % 100 == idType / 10 % 100 ) )
						m_pBtnContrast[nRow]->EnableWindow ( true ) ;
				}
			}
			if ( m_dwData140 )
				m_pBtnCheckIn[nRow]->EnableWindow ( true ) ;
			int nStone = 0 ;
			if ( pMonster->QueryEudemonInfo () != NULL )
				nStone = (int)pMonster->QueryEudemonInfo ()->m_dwData24 ;
			if ( nStone < 2 && (DWORD)pMonster->GetAmountLimit () <= g_objHero.GetLev () + 3 )
				m_pBtnEudStone[nRow]->ChangeImage ( "Peteudstone" ) ;
			else if ( ( nStone < 2 && (DWORD)pMonster->GetAmountLimit () > g_objHero.GetLev () + 3 ) || ( nStone >= 2 && nStone < 5 ) )
				m_pBtnEudStone[nRow]->ChangeImage ( "Petexpball" ) ;
			else if ( nStone == 5 )
				m_pBtnEudStone[nRow]->ChangeImage ( "PeteudGraystone" ) ;
			m_pBtnEudStone[nRow]->EnableWindow ( true ) ;
			if ( pMonster->GetData05 () )
				m_pBtnEnrol[nRow]->EnableWindow ( true ) ;
		}
		else
			m_pBtnAppraise[nRow]->EnableWindow ( true ) ;
		m_pImgSpecialBuy[nRow]->EnableWindow ( pMonster->GetData390 () ? true : false ) ;
		int nRebirth = (int)pMonster->GetData274 () ;
		if ( nRebirth > 0 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 140047 ), nRebirth ) ;
			m_pStaRebirth[nRow]->SetWindowText ( szText ) ;
			m_pStaRebirth[nRow]->EnableWindow ( true ) ;
			m_pImgRebirth[nRow]->EnableWindow ( true ) ;
		}
		m_pStaQuality[nRow]->SetWindowText ( pMonster->GetRankName () ) ;
		if ( pMonster->HasRank () )
		{
			m_pImgBg[nRow]->InsertImage ( "SPetShow" ) ;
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
			m_pImgBg[nRow]->InsertImage ( "PetShow" ) ;
			m_pEdtName[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaIdent[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaQuality[nRow]->SetFontColor ( 0xFF9600 ) ;
			m_pStaLevel[nRow]->SetFontColor ( 0xFF9600 ) ;
			if ( m_pImgRebirth[nRow]->IsWindowEnabled () )
				m_pImgRebirth[nRow]->InsertImage ( "PetDatum07" ) ;
			if ( m_pStaRebirth[nRow]->IsWindowEnabled () )
				m_pStaRebirth[nRow]->SetFontColor ( 0xFF9600 ) ;
		}
		m_pImgMood[nRow]->InsertImage ( "Mood" ) ;
		int nAmountMood = pMonster->GetAmount () ;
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
	}
}

void CDlgMonster::ClearMonsterList()
{
	if ( m_nListType == 1 || m_nListType == 4 || m_nListType == 5 )
	{
		m_ChkBook.EnableWindow ( false ) ;
		m_DropBtn.EnableWindow ( false ) ;
		m_BtnEvolveAll.EnableWindow ( false ) ;
		m_ChkCounsel.EnableWindow ( false ) ;
	}
	else
	{
		m_ChkCounsel.EnableWindow ( true ) ;
		m_DropBtn.EnableWindow ( true ) ;
	}
	m_ChkSkill.EnableWindow ( ( m_nListType == 4 || m_nListType == 5 ) ? false : true ) ;
	m_BtnDownRoll.EnableWindow ( false ) ;
	m_BtnUpRoll.EnableWindow ( false ) ;
	m_StaPageNum.SetWindowText ( "" ) ;
	for ( int i = 0; i < 4; i++ )
	{
		m_pStaIdent[i]->SetWindowText ( "" ) ;
		m_pStaQuality[i]->SetWindowText ( "" ) ;
		m_pStaLevel[i]->SetWindowText ( "" ) ;
		m_pEdtName[i]->SetWindowText ( "" ) ;
		m_pStaRebirth[i]->SetWindowText ( "" ) ;
		m_pBtnEvolve[i]->EnableWindow ( false ) ;
		m_pBtnCall[i]->EnableWindow ( false ) ;
		m_pBtnAttach[i]->EnableWindow ( false ) ;
		m_pStaRebirth[i]->EnableWindow ( false ) ;
		m_pImgRebirth[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pBtnPurchase[i]->EnableWindow ( false ) ;
		m_pBtnRegister[i]->EnableWindow ( false ) ;
		m_pImgCrown[i]->EnableWindow ( false ) ;
		m_pImgCrown[i]->DelImageEffect ( "" ) ;
		m_pImgMood[i]->RemoveImage () ;
		m_pImgHead[i]->RemoveImage () ;
		m_pImgCrown[i]->RemoveImage () ;
		m_pImgBg[i]->InsertImage ( "PetShow" ) ;
		m_pEdtName[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaIdent[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaQuality[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaLevel[i]->SetFontColor ( 0xFF9600 ) ;
		m_pStaRebirth[i]->SetFontColor ( 0xFF9600 ) ;
		m_pImgAffinity[i]->EnableWindow ( false ) ;
		m_pBtnCheckIn[i]->EnableWindow ( false ) ;
		m_pBtnEnrol[i]->EnableWindow ( false ) ;
		m_pBtnTrade[i]->EnableWindow ( false ) ;
		m_pBtnContrast[i]->EnableWindow ( false ) ;
		m_pBtnEudStone[i]->ChangeImage ( "" ) ;
		m_pBtnEudStone[i]->EnableWindow ( false ) ;
		m_pBtnCall[i]->ChangeImage ( "PetGo1" ) ;
		m_pBtnAppraise[i]->EnableWindow ( false ) ;
		m_pImgLock[i]->EnableWindow ( false ) ;
		m_pImgBound[i]->EnableWindow ( false ) ;
		m_pImgUnbind[i]->EnableWindow ( false ) ;
		m_pImgCrown[i]->DelImageEffect ( "" ) ;
		m_pBtnRide[i]->EnableWindow ( false ) ;
		m_pImgSuspicious[i]->EnableWindow ( false ) ;
		m_pBtnMagicFix[i]->EnableWindow ( false ) ;
		m_bMagicFixed[i] = FALSE ;
		m_pImgRefine[i]->EnableWindow ( false ) ;
		m_pBtnTotem[i]->EnableWindow ( false ) ;
		m_pImgSpecialBuy[i]->EnableWindow ( false ) ;
	}
	m_DlgEidolonSac.SetLock ( m_nListType ) ;
}

void CDlgMonster::ResetMonsterDlg()
{
	m_iCurMonster = 0;
}

void CDlgMonster::DropMonster()
{
	if (g_objHero.GetItemAmount(PACKAGE_PET)<=0)
	{
		return;
	}
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10694));
		return;
	}
	CItem *pMonster = g_objHero.GetItemByIndex(m_iCurMonster,PACKAGE_PET);
	if (pMonster)
	{
		int nPosX, nPosY;
		g_objHero.GetPos(nPosX, nPosY);
		g_objHero.DropItem(pMonster->GetID(),nPosX, nPosY);
	}
}

OBJID CDlgMonster::GetCurMonsterID()
{
	return m_CurMonsterID;
}

void CDlgMonster::CancelRename()
{
	CItem* pPet = g_objHero.GetItemByIndex(m_iCurMonster, PACKAGE_PET);
	if(pPet)
	{
		char szMsg[256] ="";
		sprintf(szMsg, GameDataSetQuery()->GetStr(10724), pPet->GetMonsterName());
		g_objGameMsg.AddMsg( szMsg );
	}
}

void CDlgMonster::RenameMonster(char* szName)
{
	if(!StringCheck(szName))
	{
		g_objGameMsg.AddMsg( GameDataSetQuery()->GetStr(10802) );
		return;
	}
	CItem* pPet = g_objHero.GetItemByIndex(m_iCurMonster, PACKAGE_PET);
	if(pPet)
	{
		g_objHero.RenameEudenmon(pPet->GetID(),szName);
	}
}

void CDlgMonster::EvolveMonster(int nRow)
{
	int nIndex = nRow + m_nPage * 4 ;
	CItem* pMonster = g_objHero.GetItemByIndex ( nIndex, PACKAGE_PET ) ;
	if ( CDlgMonster::CanEvolve ( nIndex ) && pMonster != NULL )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_EVOLVE, pMonster->GetID () ) ;
}

void CDlgMonster::OnBtnEvolve1()	{ CDlgMonster::EvolveMonster(0); }
void CDlgMonster::OnBtnEvolve2()	{ CDlgMonster::EvolveMonster(1); }
void CDlgMonster::OnBtnEvolve3()	{ CDlgMonster::EvolveMonster(2); }
void CDlgMonster::OnBtnEvolve4()	{ CDlgMonster::EvolveMonster(3); }

void CDlgMonster::SetListType(int nListType)
{
	m_nListType = nListType;
}

BOOL CDlgMonster::IsEvolved(int nIndex)
{
	CItem* pMonster = g_objHero.GetListItem ( nIndex, m_nListType ) ;
	if ( pMonster == NULL )
		return false ;
	if ( pMonster->GetTypeID () % 10 != 0 || (int)pMonster->GetData274 () > 0 )
		return true ;
	return false ;
}

BOOL CDlgMonster::CanEvolve(int nIndex)
{
	CItem* pMonster = g_objHero.GetItemByIndex ( nIndex, PACKAGE_PET ) ;
	if ( pMonster == NULL )
		return false ;
	if ( pMonster->GetWarGhostExp () == 0 )
		return false ;
	if ( pMonster->GetAmountLimit () < 20 )
		return false ;
	return pMonster->GetTypeID () % 10 == 0 ;
}

void CDlgMonster::SelectMonster(int nRow)
{
	if ( !CDlgMonster::IsRowValid ( nRow ) )
		return ;
	MonPlaySound ( this, "SoundPickEgg" ) ;
	CItem* pMonster = g_objHero.GetListItem ( nRow + m_nPage * 4, m_nListType ) ;
	if ( pMonster == NULL )
		return ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_pImgHead[nRow]->AddImageEffect ( "PetSelect", true, false ) ;
	m_nCurRow = nRow ;
	m_iCurMonster = nRow + m_nPage * 4 ;
	if ( m_nListType != 0 )
		return ;
	m_CurMonsterID = m_pImgHead[nRow]->GetImageRealID () ;
	if ( g_bPickUp )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_ON_ICON_DROP, MON_DLG_MONSTER ) ;
		return ;
	}
	CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_ON_ICON_PICKUP, MON_DLG_MONSTER ) ;
	CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_SELECT, pMonster->GetID () ) ;
}

void CDlgMonster::SetSkillGrid()
{
	m_GriSkill.RemoveIcon ( 0, 0, true ) ;
	int i;
	for ( i = 0; i < 5; i++ )
	{
		m_pBtnForget[i]->EnableWindow ( false ) ;
		m_bForgetFocus[i] = FALSE ;
	}
	m_dwDataF4 = 0 ;
	m_setData0E4.clear () ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
	if ( pMonster == NULL )
	{
		m_iCurMonster = 0 ;
		m_GriSkill.SetAble3E ( 0 ) ;
		return ;
	}
	const int nTalent[5] = { pMonster->GetMagic1 (), pMonster->GetLucky (), pMonster->GetAddition (),
		pMonster->GetData2B4 (), pMonster->GetData2B5 () } ;
	std::vector<int> setTalent ;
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
	for ( UINT j = 0; j < setTalent.size (); j++ )
	{
		m_GriSkill.InsertIcon ( 1, 1, setTalent[j], nAmount++, 12, true ) ;
		if ( setTalent[j] != 0xFF && m_nListType == 0 )
		{
			m_pBtnForget[j]->EnableWindow ( true ) ;
			CDlgMonster::PushData0E4 ( setTalent[j] ) ;
		}
	}
	m_GriSkill.SetAble3E ( nAmount ) ;
	while ( nAmount < 5 )
		m_GriSkill.InsertIcon ( 1, 1, 0, nAmount++, 12, true ) ;
}

void CDlgMonster::OnChkSkill()
{
	m_ChkDetail.SetCheckValue ( 0 ) ;
	m_ChkList.SetCheckValue ( 0 ) ;
	m_ChkBook.SetCheckValue ( 0 ) ;
	m_ChkSkill.SetCheckValue ( 1 ) ;
	CDlgMonster::EnableRows ( false ) ;
	if ( !m_DlgMonsterSkill.m_bShow )
	{
		m_DlgMonsterSkill.EnableWindow ( true ) ;
		m_DlgMonsterSkill.SetMonsterID ( m_iCurMonster, m_nListType ) ;
	}
	m_btMode = 1 ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonster::OnChkBook()
{
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140027 ) ) ;
	m_ChkBook.SetCheckValue ( 0 ) ;
}

void CDlgMonster::OnBtnDrop()
{
	CItem *pMonster = g_objHero.GetItemByIndex(m_iCurMonster,PACKAGE_PET);
	if (pMonster == NULL)
		return;
	OBJID idMonster = pMonster->GetID();
	if (pMonster->GetData28() > 0)
	{
		::PostCmd(CMD_NORMAL + 197, 143203);
		return;
	}
	CCounsellor* pCounsellor = CounsellorQuery () ;
	COUNSELLOR_INFO* pInfo = pCounsellor->GetActive ( pMonster->GetID () ) ;
	if (pInfo)
	{
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,0x284,pInfo->nType / 10);
		return;
	}
	if (g_objHero.HasPetItem(idMonster))
	{
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,0xEE,MON_MSG_ATTACHED_DROP);
		return;
	}
	if (g_objHero.GetPetByItemID(idMonster))
	{
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,0xEE,MON_MSG_CALLED_DROP);
		return;
	}
	if ((BYTE)pMonster->GetData2E4(7) & 2)
	{
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,0x145,idMonster);
		return;
	}
	if ((BYTE)pMonster->GetData2E4(7) & 8)
	{
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,0x171,0);
		return;
	}
	if (g_objHero.GetItemAmount(PACKAGE_PET)<=0)
	{
		return;
	}
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10694));
		return;
	}
	if (pMonster->GetData390())
	{
		::PostCmd(CMD_NORMAL + 2007, m_iCurMonster);
		return;
	}
	CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,MON_ON_MONSTER_DROP,-1);
}

void CDlgMonster::OnChkList()
{
	m_ChkSkill.SetCheckValue ( 0 ) ;
	m_ChkDetail.SetCheckValue ( 0 ) ;
	m_ChkBook.SetCheckValue ( 0 ) ;
	m_ChkList.SetCheckValue ( 1 ) ;
	m_btMode = 0 ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonster::OnChkDetail()
{
	MonPlaySound ( this, "SoundDetail" ) ;
	m_ChkSkill.SetCheckValue ( 0 ) ;
	m_ChkList.SetCheckValue ( 0 ) ;
	m_ChkBook.SetCheckValue ( 0 ) ;
	m_ChkDetail.SetCheckValue ( 1 ) ;
	if ( !m_DlgMonsterDetail.IsWindowEnabled () )
		m_DlgMonsterDetail.EnableWindow ( true ) ;
	CDlgMonster::EnableRows ( false ) ;
	m_btMode = 2 ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
}

void CDlgMonster::ShowSelect()
{
	if ( ( (UINT)m_iCurMonster >> 2 ) == (UINT)m_nPage )
		m_pImgHead[m_nCurRow]->AddImageEffect ( "PetSelect", true, false ) ;
}

void CDlgMonster::OnBtnPagedown()
{
	int nPageAmount = m_nPageAmount ;
	if ( m_nPage + 1 < nPageAmount )
	{
		m_nPage++ ;
		char szPage[32] = "" ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, nPageAmount ) ;
		m_StaPageNum.SetWindowText ( szPage ) ;
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		CDlgMonster::SetMonsterList () ;
		CDlgMonster::ShowSelect () ;
	}
}

void CDlgMonster::OnBtnPageup()
{
	if ( m_nPage != 0 )
	{
		char szPage[32] = "" ;
		m_nPage-- ;
		sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageAmount ) ;
		m_StaPageNum.SetWindowText ( szPage ) ;
		m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
		CDlgMonster::SetMonsterList () ;
		CDlgMonster::ShowSelect () ;
	}
}

void CDlgMonster::OnBtnPrev()
{
	int nAmount = g_objHero.GetListItemAmount ( m_nListType ) ;
	if ( nAmount == 0 )
		return ;
	if ( m_iCurMonster == 0 )
		m_iCurMonster = nAmount - 1 ;
	else
		m_iCurMonster-- ;
	m_nPage = (UINT)m_iCurMonster >> 2 ;
	if ( nAmount > 1 )
		MonPlaySound ( this, "SoundChgPage" ) ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
	CDlgMonster::SetSkillGrid () ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_nCurRow = m_iCurMonster & 3 ;
	CDlgMonster::ShowSelect () ;
}

void CDlgMonster::OnBtnNext()
{
	int nAmount = g_objHero.GetListItemAmount ( m_nListType ) ;
	if ( nAmount == 0 )
		return ;
	m_iCurMonster = (UINT)( m_iCurMonster + 1 ) % (UINT)nAmount ;
	m_nPage = (UINT)m_iCurMonster >> 2 ;
	if ( nAmount > 1 )
		MonPlaySound ( this, "SoundChgPage" ) ;
	CDlgMonster::SetCurMonster ( m_iCurMonster ) ;
	CDlgMonster::SetSkillGrid () ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_nCurRow = m_iCurMonster & 3 ;
	CDlgMonster::ShowSelect () ;
}

void CDlgMonster::EnableRows(BYTE btEnable)
{
	m_DlgEidolonSac.EnableWindow ( btEnable ) ;
	for ( int i = 0; i < 4; i++ )
	{
		m_pStaIdent[i]->EnableWindow ( btEnable ) ;
		m_pStaQuality[i]->EnableWindow ( btEnable ) ;
		m_pStaLevel[i]->EnableWindow ( btEnable ) ;
		m_pImgMood[i]->EnableWindow ( btEnable ) ;
		m_pStaRebirth[i]->EnableWindow ( btEnable ) ;
		m_pBtnEvolve[i]->EnableWindow ( false ) ;
		m_pImgHead[i]->EnableWindow ( false ) ;
		m_pBtnPurchase[i]->EnableWindow ( false ) ;
		m_pImgCrown[i]->EnableWindow ( false ) ;
		m_pBtnRegister[i]->EnableWindow ( false ) ;
		m_pImgSuspicious[i]->EnableWindow ( false ) ;
		if ( m_nListType == 1 || m_nListType == 4 || m_nListType == 5 )
			m_pBtnCall[i]->EnableWindow ( false ) ;
		else
			m_pBtnCall[i]->EnableWindow ( btEnable ) ;
	}
	if ( !btEnable && m_nListType == 0 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_EGG_TIP, 0 ) ;
}

BOOL CDlgMonster::PreTranslateMessage(MSG* pMsg)
{
	if ( ( pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN || pMsg->message == WM_LBUTTONDBLCLK )
		&& gpDlgShell != NULL
		&& ( gpDlgShell->m_DlgMain.m_DlgMonsterDrop.m_bShow || gpDlgShell->m_DlgMain.m_DlgMonsterDropStar.m_bShow ) )
		return TRUE ;
	if ( m_btMode != 0 )
		return CMyDialog::PreTranslateMessage(pMsg);
	POINT MousePoint ;
	::GetCursorPos ( &MousePoint ) ;
	int i;
	if ( pMsg->message == WM_LBUTTONDOWN )
	{
		for ( i = 0; i < 4; i++ )
		{
			if ( !CDlgMonster::IsRowValid ( i ) )
				break ;
			CRect rect ;
			m_pImgBg[i]->GetWindowRect ( rect ) ;
			if ( rect.PtInRect ( MousePoint ) )
			{
				MonPlaySound ( this, "SoundChsMonster" ) ;
				m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
				m_pImgHead[i]->AddImageEffect ( "PetSelect", true, false ) ;
				m_nCurRow = i ;
				m_iCurMonster = i + m_nPage * 4 ;
				if ( ( ::GetKeyState ( VK_SHIFT ) & 0xFF80 ) && m_nListType == 0 )
				{
					CItem* pItem = g_objHero.GetItemByIndex ( m_iCurMonster, PACKAGE_PET ) ;
					if ( pItem != NULL )
						CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x29D, pItem->GetID () ) ;
				}
				if ( g_bPickUp )
					CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_ON_ICON_DROP, MON_DLG_MONSTER ) ;
				break ;
			}
		}
		for ( i = 0; i < 4; i++ )
		{
			if ( m_nListType != 0 )
				break ;
			CRect rect ;
			m_pEdtName[i]->GetWindowRect ( rect ) ;
			CRect rcEdit ( rect.left, rect.top, rect.left + m_pEdtName[i]->GetWidth (), rect.top + m_pEdtName[i]->GetHeight () ) ;
			if ( rcEdit.PtInRect ( MousePoint ) )
			{
				if ( !CDlgMonster::IsRowValid ( i ) )
					break ;
				if ( !g_bPickUp )
				{
					m_CurMonsterID = m_pImgHead[i]->GetImageRealID () ;
					CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_ON_ICON_PICKUP, MON_DLG_MONSTER ) ;
				}
			}
			if ( m_pImgBound[i]->IsWindowEnabled () )
			{
				CRect rcBound ;
				m_pImgBound[i]->GetWindowRect ( rcBound ) ;
				if ( rcBound.PtInRect ( MousePoint ) )
				{
					m_iCurMonster = i + m_nPage * 4 ;
					CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
					if ( pMonster == NULL )
						break ;
					CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x267, pMonster->GetID () ) ;
				}
			}
			if ( m_pBtnMagicFix[i]->IsWindowEnabled () && m_pBtnMagicFix[i]->IsMouseFocus () )
			{
				m_iCurMonster = i + m_nPage * 4 ;
				CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
				if ( pMonster == NULL )
					break ;
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x2B9, pMonster->GetID () ) ;
			}
			if ( m_pImgRefine[i]->IsWindowEnabled () && m_pImgRefine[i]->IsMouseFocus () )
			{
				m_iCurMonster = i + m_nPage * 4 ;
				CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
				if ( pMonster == NULL )
					break ;
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x2B9, pMonster->GetID () ) ;
				if ( m_nListType == 0 )
				{
					CDlgMonster::SetData30209 ( 1 ) ;
				}
			}
		}
	}
	else if ( pMsg->message == WM_LBUTTONDBLCLK )
	{
		for ( i = 0; i < 4; i++ )
		{
			if ( !CDlgMonster::IsRowValid ( i ) )
				break ;
			CRect rect ;
			m_pImgHead[i]->GetWindowRect ( rect ) ;
			CRect rcBg ;
			m_pImgBg[i]->GetWindowRect ( rcBg ) ;
			if ( rect.PtInRect ( MousePoint ) || rcBg.PtInRect ( MousePoint ) )
				CDlgMonster::OnChkDetail () ;
		}
	}
	else if ( pMsg->message == WM_RBUTTONDOWN )
	{
		if ( g_bPickUp )
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_ON_ICON_DROP, MON_DLG_MONSTER ) ;
		else
		{
			for ( i = 0; i < 4; i++ )
			{
				if ( m_nListType == 1 )
					break ;
				CRect rect ;
				m_pEdtName[i]->GetWindowRect ( rect ) ;
				CRect rcEdit ( rect.left, rect.top, rect.left + m_pEdtName[i]->GetWidth (), rect.top + m_pEdtName[i]->GetHeight () ) ;
				if ( rcEdit.PtInRect ( MousePoint ) )
				{
					if ( !CDlgMonster::IsRowValid ( i ) )
						break ;
					m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
					m_pImgHead[i]->AddImageEffect ( "PetSelect", true, false ) ;
					m_nCurRow = i ;
					m_iCurMonster = i + m_nPage * 4 ;
					CDlgMonster::OnMonsterDrop () ;
				}
			}
		}
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgMonster::OnMonsterDrop()
{
	if (g_objHero.GetItemAmount(PACKAGE_PET)<=0)
		return;
	if (g_objHero.IsDead())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10694));
		return;
	}
	CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,MON_ON_MONSTER_DROP,m_iCurMonster + 1);
}

void CDlgMonster::OnImgCrown1()
{
	m_iCurMonster = m_nPage * 4 ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
	if ( pMonster != NULL )
		CDlgMonster::QueryCrown ( pMonster->GetID (), m_iCurMonster ) ;
}

void CDlgMonster::OnImgCrown2()
{
	m_iCurMonster = m_nPage * 4 + 1 ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
	if ( pMonster != NULL )
		CDlgMonster::QueryCrown ( pMonster->GetID (), m_iCurMonster ) ;
}

void CDlgMonster::OnImgCrown3()
{
	m_iCurMonster = m_nPage * 4 + 2 ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
	if ( pMonster != NULL )
		CDlgMonster::QueryCrown ( pMonster->GetID (), m_iCurMonster ) ;
}

void CDlgMonster::OnImgCrown4()
{
	m_iCurMonster = m_nPage * 4 + 3 ;
	CItem* pMonster = g_objHero.GetListItem ( m_iCurMonster, m_nListType ) ;
	if ( pMonster != NULL )
		CDlgMonster::QueryCrown ( pMonster->GetID (), m_iCurMonster ) ;
}

void CDlgMonster::ShowEggTip()
{
	if ( g_objHero.GetLev () <= 20 && g_objHero.GetPackage2ItemAmount () < 3 && g_objHero.GetItemAmount ( PACKAGE_EGG ) > 0 && m_nListType == 0 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, MON_MSG_EGG_TIP, 1 ) ;
}

void CDlgMonster::OnBtnEvolveAll()
{
	EnableWindow ( false ) ;
	m_BtnEvolveAll.EnableWindow ( false ) ;
	if ( m_btData115 == 1 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x128, 1 ) ;
	else if ( m_btData115 == 2 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x128, 2 ) ;
}

void CDlgMonster::CheckEvolveAll()
{
	int nHeroX, nHeroY ;
	g_objHero.GetPos ( nHeroX, nHeroY ) ;
	CMyPos posHero = { nHeroX, nHeroY } ;
	if ( !g_objGameMap.TestRegionType ( posHero, 0x80 ) )
		return ;
	int nBase = 0 ;
	int nEvolved = 0 ;
	OBJID idItem = 0 ;
	m_setData118.clear () ;
	m_setData128.clear () ;
	for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
		if ( pPet == NULL )
			continue ;
		idItem = pPet->GetItemID () ;
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->GetTypeID () % 10 == 0 && pItem->GetAmountLimit () >= 20 )
		{
			nBase++ ;
			m_setData118.push_back ( idItem ) ;
		}
		else if ( pItem->GetTypeID () % 10 == 1 && pItem->GetAmountLimit () >= 40 )
		{
			nEvolved++ ;
			m_setData128.push_back ( idItem ) ;
		}
	}
	m_BtnEvolveAll.EnableWindow ( false ) ;
	if ( nBase >= 2 )
	{
		m_btData115 = 1 ;
		m_BtnEvolveAll.ChangeImage ( "PetEvoAll" ) ;
		m_BtnEvolveAll.EnableWindow ( true ) ;
	}
	else if ( nEvolved >= 2 )
	{
		m_btData115 = 2 ;
		m_BtnEvolveAll.ChangeImage ( "PetEvo2All" ) ;
		m_BtnEvolveAll.EnableWindow ( true ) ;
	}
}

void CDlgMonster::StartEvolveAll()
{
	if ( !CDlgMonster::CanEvolveAll () )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 160114 ) ) ;
		m_BtnEvolveAll.EnableWindow ( false ) ;
		EnableWindow ( true ) ;
		return ;
	}
	g_objHero.KeepPetItem2AndKillPets () ;
	g_objHero.UnAttachPetItems () ;
	if ( m_btData115 == 1 )
	{
		m_dwData138 = 0 ;
		CDlgMonster::CallEvolveMonster ( m_setData118[0] ) ;
		CDlgMonster::SetTimer ( 1, 100, NULL ) ;
	}
	else if ( m_btData115 == 2 )
	{
		m_dwData138 = 0 ;
		CDlgMonster::CallEvolveMonster ( m_setData128[0] ) ;
		CDlgMonster::SetTimer ( 1, 100, NULL ) ;
	}
}

BOOL CDlgMonster::CallEvolveMonster(OBJID idItem)
{
	CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
	CPet* pPetData = g_objHero.GetPetByItem ( idItem, 0 ) ;
	if ( pItem == NULL || pPetData == NULL )
		return false ;
	if ( pItem->GetAmount () < 50
		|| pItem->GetAmountLimit () >= g_objHero.GetLev () + 10
		|| pItem->GetLevelRequired () > g_objHero.GetLev ()
		|| ( pItem->GetProfessionRequired () != 0 && g_objHero.GetProfession () != pItem->GetProfessionRequired () )
		|| pPetData->IsDead () )
	{
		m_nData13C = 0 ;
		return false ;
	}
	if ( m_btData115 == 2 && pItem->GetData2AC () == 0 )
	{
		m_nData13C = 0 ;
		return false ;
	}
	if ( g_objHero.GetCallPetAmount () + g_objHero.GetPetItemAmount () < (int)g_objHero.m_dwMaxPetCall )
	{
		g_objHero.CallEudenmon ( idItem, 0 ) ;
		CDlgMonster::SetTimer ( 2, 100, NULL ) ;
	}
	else if ( CPet* pPet = g_objHero.GetPetByIndex2 ( 0 ) )
	{
		g_objHero.KillEudenmon ( pPet->GetItemID () ) ;
		g_objHero.CallEudenmon ( idItem, 0 ) ;
		CDlgMonster::SetTimer ( 2, 100, NULL ) ;
	}
	else if ( CPet* pPetAttached = g_objHero.GetPetRoleByIndex ( 0, 0 ) )
	{
		g_objHero.UnAttachEudemon ( pPetAttached->GetItemID () ) ;
		g_objHero.CallEudenmon ( idItem, 0 ) ;
		CDlgMonster::SetTimer ( 2, 100, NULL ) ;
	}
	else
		return true ;
	m_dwData301F8 = ::TimeGet () ;
	return true ;
}

void CDlgMonster::OnTimer(UINT nIDEvent)
{
	switch ( nIDEvent )
	{
	case 1:
		if ( m_btData115 == 1 )
		{
			CItem* pItem = g_objHero.GetItem ( m_setData118[m_dwData138], true ) ;
			if ( pItem == NULL )
				return ;
			if ( m_nData13C && pItem->GetTypeID () % 10 == 1 )
			{
				CPet* pPet = g_objHero.GetPetByItemID ( pItem->GetID () ) ;
				if ( pPet )
					pPet->m_objEffect.Add ( "PetEvo", false, 0, pPet->GetLook (), false ) ;
				m_dwData301B0 = ::TimeGet () ;
				m_dwData138++ ;
				if ( m_dwData138 < m_setData118.size () )
				{
					CDlgMonster::SetTimer ( 4, 100, NULL ) ;
					break ;
				}
				CDlgMonster::KillTimer ( 1 ) ;
				CDlgMonster::KillTimer ( 4 ) ;
				CDlgMonster::KillEvolveMonsters () ;
				g_objHero.ReCallPetItem2 () ;
				g_objHero.CallPetItems3 () ;
				CDlgMonster::SetTimer ( 3, 100, NULL ) ;
				EnableWindow ( true ) ;
				return ;
			}
			else if ( m_nData13C == 0 )
			{
				m_nData13C = 1 ;
				m_dwData138++ ;
				if ( m_dwData138 < m_setData118.size () )
				{
					CDlgMonster::CallEvolveMonster ( m_setData118[m_dwData138] ) ;
					break ;
				}
				CDlgMonster::KillTimer ( 1 ) ;
				CDlgMonster::KillTimer ( 4 ) ;
				CDlgMonster::KillEvolveMonsters () ;
				g_objHero.ReCallPetItem2 () ;
				g_objHero.CallPetItems3 () ;
				CDlgMonster::SetTimer ( 3, 100, NULL ) ;
				EnableWindow ( true ) ;
				return ;
			}
		}
		else if ( m_btData115 == 2 )
		{
			CItem* pItem = g_objHero.GetItem ( m_setData128[m_dwData138], true ) ;
			if ( pItem == NULL )
				return ;
			if ( m_nData13C && ( pItem->GetTypeID () % 10 == 2 || pItem->GetTypeID () % 10 == 5 || pItem->GetTypeID () % 10 == 8 ) )
			{
				CPet* pPet = g_objHero.GetPetByItemID ( pItem->GetID () ) ;
				if ( pPet )
					pPet->m_objEffect.Add ( "PetEvo", false, 0, pPet->GetLook (), false ) ;
				m_dwData301B0 = ::TimeGet () ;
				m_dwData138++ ;
				if ( m_dwData138 < m_setData128.size () )
				{
					CDlgMonster::SetTimer ( 4, 100, NULL ) ;
					break ;
				}
				CDlgMonster::KillTimer ( 1 ) ;
				CDlgMonster::KillTimer ( 4 ) ;
				CDlgMonster::KillEvolveMonsters () ;
				g_objHero.ReCallPetItem2 () ;
				g_objHero.CallPetItems3 () ;
				CDlgMonster::SetTimer ( 3, 100, NULL ) ;
				EnableWindow ( true ) ;
				return ;
			}
			else if ( m_nData13C == 0 )
			{
				m_nData13C = 1 ;
				m_dwData138++ ;
				if ( m_dwData138 < m_setData128.size () )
				{
					CDlgMonster::CallEvolveMonster ( m_setData128[m_dwData138] ) ;
					break ;
				}
				CDlgMonster::KillTimer ( 1 ) ;
				CDlgMonster::KillTimer ( 4 ) ;
				CDlgMonster::KillEvolveMonsters () ;
				g_objHero.ReCallPetItem2 () ;
				g_objHero.CallPetItems3 () ;
				CDlgMonster::SetTimer ( 3, 100, NULL ) ;
				EnableWindow ( true ) ;
				return ;
			}
		}
		break ;
	case 2:
		if ( ::TimeGet () - m_dwData301F8 > 1500 )
		{
			if ( m_btData115 == 1 )
			{
				if ( g_objHero.GetPetByItemID ( m_setData118[m_dwData138] ) )
				{
					g_objHero.EvolveEudemon ( m_setData118[m_dwData138], 1 ) ;
					CDlgMonster::KillTimer ( 2 ) ;
				}
			}
			else if ( m_btData115 == 2 )
			{
				if ( g_objHero.GetPetByItemID ( m_setData128[m_dwData138] ) )
				{
					g_objHero.EvolveEudemon ( m_setData128[m_dwData138], 2 ) ;
					CDlgMonster::KillTimer ( 2 ) ;
				}
			}
		}
		break ;
	case 3:
		g_objHero.AttachPetItems3 () ;
		CDlgMonster::KillTimer ( 3 ) ;
		break ;
	case 4:
		if ( ::TimeGet () - m_dwData301B0 > 3000 )
		{
			if ( m_btData115 == 1 )
				CDlgMonster::CallEvolveMonster ( m_setData118[m_dwData138] ) ;
			else
				CDlgMonster::CallEvolveMonster ( m_setData128[m_dwData138] ) ;
			CDlgMonster::KillTimer ( 4 ) ;
		}
		break ;
	case 5:
		switch ( m_dwData154 )
		{
		case 1:
		case 7:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpballTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x14E, 0 ) ;
				g_objHero.SendItemAction ( pPet->GetID (), m_dwData150, 1, 1 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		case 2:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpcrystalTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				g_objHero.m_dwData5254 = m_dwData150 ;
				g_objHero.m_dwData5258 = pPet->GetID () ;
				g_objHero.SendItemAction36 ( 1, m_dwData150, pPet->GetID () ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		case 3:
		case 8:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpballTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x14E, 0 ) ;
				g_objHero.SendItemAction67 ( pPet->GetID (), m_dwData150 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		case 4:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpcrystalTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				g_objHero.m_dwData5254 = m_dwData150 ;
				g_objHero.m_dwData5258 = pPet->GetID () ;
				g_objHero.SendItemAction67 ( pPet->GetID (), m_dwData150 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		case 5:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpballTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x14E, 0 ) ;
				g_objHero.SendItemAction65 ( pPet->GetID (), 0xBB9 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		case 6:
			{
				CPet* pPet = g_objHero.GetPetByItemID ( m_dwData14C ) ;
				if ( pPet == NULL )
					break ;
				if ( !CDlgMonster::CheckExpcrystalTarget () )
				{
					CDlgMonster::KillTimer ( 5 ) ;
					return ;
				}
				g_objHero.m_dwData5254 = m_dwData150 ;
				g_objHero.m_dwData5258 = pPet->GetID () ;
				g_objHero.SendItemAction65 ( pPet->GetID (), 0xBB8 ) ;
				CDlgMonster::KillTimer ( 5 ) ;
			}
			break ;
		}
		break ;
	}
	CMyDialog::OnTimer ( nIDEvent ) ;
}

void CDlgMonster::KillEvolveMonsters()
{
	if ( m_btData115 == 1 )
	{
		for ( UINT i = 0; i < m_setData118.size (); i++ )
		{
			CItem* pItem = g_objHero.GetItem ( m_setData118[i], true ) ;
			if ( pItem && g_objHero.GetPetByItemID ( pItem->GetID () ) )
				g_objHero.KillEudenmon ( pItem->GetID () ) ;
		}
	}
	else if ( m_btData115 == 2 )
	{
		for ( UINT i = 0; i < m_setData128.size (); i++ )
		{
			CItem* pItem = g_objHero.GetItem ( m_setData128[i], true ) ;
			if ( pItem && g_objHero.GetPetByItemID ( pItem->GetID () ) )
				g_objHero.KillEudenmon ( pItem->GetID () ) ;
		}
	}
}

void CDlgMonster::OnBtnRename1()	{ CDlgMonster::OnRenameRow ( 0 ) ; }
void CDlgMonster::OnBtnRename2()	{ CDlgMonster::OnRenameRow ( 1 ) ; }
void CDlgMonster::OnBtnPurchase4()	{ CDlgMonster::PurchaseMonster ( 3 ) ; }
void CDlgMonster::OnBtnPurchase3()	{ CDlgMonster::PurchaseMonster ( 2 ) ; }
void CDlgMonster::OnBtnPurchase1()	{ CDlgMonster::PurchaseMonster ( 0 ) ; }
void CDlgMonster::OnBtnPurchase2()	{ CDlgMonster::PurchaseMonster ( 1 ) ; }
void CDlgMonster::OnBtnRename3()	{ CDlgMonster::OnRenameRow ( 2 ) ; }
void CDlgMonster::OnBtnRename4()	{ CDlgMonster::OnRenameRow ( 3 ) ; }

void CDlgMonster::OnBtnDownRoll()
{
	m_nPage = ( m_nPage + 1 != m_nPageAmount ) ? m_nPage + 1 : 0 ;
	char szPage[32] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageAmount ) ;
	m_StaPageNum.SetWindowText ( szPage ) ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	CDlgMonster::SetMonsterList () ;
	CDlgMonster::ShowSelect () ;
}

void CDlgMonster::OnBtnCheckIn1()	{ CDlgMonster::PostRowItem ( 0, 0 ) ; }
void CDlgMonster::OnBtnCheckIn2()	{ CDlgMonster::PostRowItem ( 1, 0 ) ; }
void CDlgMonster::OnBtnCheckIn3()	{ CDlgMonster::PostRowItem ( 2, 0 ) ; }
void CDlgMonster::OnBtnCheckIn4()	{ CDlgMonster::PostRowItem ( 3, 0 ) ; }

void CDlgMonster::PostRowItem(int nRow, int nMode)
{
	CItem* pMonster = g_objHero.GetItemByIndex ( nRow + m_nPage * 4, PACKAGE_PET ) ;
	if ( pMonster == NULL )
		return ;
	OBJID idMonster = pMonster->GetID () ;
	switch ( nRow )
	{
	case 0:
		CDlgMonster::PostItemMode ( nMode, idMonster ) ;
		break ;
	case 1:
		CDlgMonster::PostItemMode ( nMode, idMonster ) ;
		break ;
	case 2:
		CDlgMonster::PostItemMode ( nMode, idMonster ) ;
		break ;
	case 3:
		CDlgMonster::PostItemMode ( nMode, idMonster ) ;
		break ;
	}
}

BOOL CDlgMonster::CanEvolveAll()
{
	OBJID idItem = 0 ;
	if ( m_btData115 == 1 )
	{
		int nAmount = 0 ;
		m_setData118.clear () ;
		for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
		{
			CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
			if ( pPet == NULL )
				continue ;
			idItem = pPet->GetItemID () ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( pItem == NULL )
				continue ;
			if ( pItem->GetTypeID () % 10 == 0 && pItem->GetAmountLimit () >= 20 )
			{
				nAmount++ ;
				m_setData118.push_back ( idItem ) ;
			}
		}
		if ( nAmount >= 2 )
			return true ;
		return false ;
	}
	else if ( m_btData115 == 2 )
	{
		int nAmount = 0 ;
		m_setData128.clear () ;
		for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
		{
			CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
			if ( pPet == NULL )
				continue ;
			idItem = pPet->GetItemID () ;
			CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
			if ( pItem == NULL )
				continue ;
			if ( pItem->GetTypeID () % 10 == 1 && pItem->GetAmountLimit () >= 40 )
			{
				nAmount++ ;
				m_setData128.push_back ( idItem ) ;
			}
		}
		if ( nAmount >= 2 )
			return true ;
		return false ;
	}
	return true ;
}

BOOL CDlgMonster::CanEvolveAll2()
{
	OBJID idItem = 0 ;
	int nAmount = 0 ;
	m_setData128.clear () ;
	for ( int i = 0; i < g_objHero.GetPetRoleAmount ( 0 ); i++ )
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex ( i, 0 ) ;
		if ( pPet == NULL )
			continue ;
		idItem = pPet->GetItemID () ;
		CItem* pItem = g_objHero.GetItem ( idItem, true ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->GetTypeID () % 10 == 1 && pItem->GetAmountLimit () >= 40 )
		{
			nAmount++ ;
			m_setData128.push_back ( idItem ) ;
		}
	}
	if ( nAmount >= 2 )
		return true ;
	return false ;
}

void CDlgMonster::OnBtnTrade1()	{ CDlgMonster::PostRowItem ( 0, 1 ) ; }
void CDlgMonster::OnBtnTrade2()	{ CDlgMonster::PostRowItem ( 1, 1 ) ; }
void CDlgMonster::OnBtnTrade3()	{ CDlgMonster::PostRowItem ( 2, 1 ) ; }
void CDlgMonster::OnBtnTrade4()	{ CDlgMonster::PostRowItem ( 3, 1 ) ; }

void CDlgMonster::OnBtnTotem1()	{ CDlgMonster::PostRowItem ( 0, 2 ) ; }
void CDlgMonster::OnBtnTotem2()	{ CDlgMonster::PostRowItem ( 1, 2 ) ; }
void CDlgMonster::OnBtnTotem3()	{ CDlgMonster::PostRowItem ( 2, 2 ) ; }
void CDlgMonster::OnBtnTotem4()	{ CDlgMonster::PostRowItem ( 3, 2 ) ; }

void CDlgMonster::PostItemMode(int nMode, OBJID idItem)
{
	if ( nMode == 0 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1A9, idItem ) ;
	else if ( nMode == 1 )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x136, idItem ) ;
	else if ( nMode == 2 )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 1421, idItem ) ;
		g_objHero.QuerySynTotem ()->SetItemFlag ( idItem, 0 ) ;
		CDlgMonster::SetMonsterList () ;
	}
}

void CDlgMonster::OnBtnEudStone1()	{ CDlgMonster::UseEudStone ( 0 ) ; }
void CDlgMonster::OnBtnEudStone2()	{ CDlgMonster::UseEudStone ( 1 ) ; }
void CDlgMonster::OnBtnEudStone3()	{ CDlgMonster::UseEudStone ( 2 ) ; }
void CDlgMonster::OnBtnEudStone4()	{ CDlgMonster::UseEudStone ( 3 ) ; }

void CDlgMonster::UseEudStone(int nRow)
{
	if ( g_objHero.QueryAntiAddiction ()->IsEnable () && g_objHero.QueryAntiAddiction ()->GetState () == 2 )
	{
		::PostCmd ( CMD_NORMAL + 859, 160883 ) ;
		return ;
	}
	m_dwData14C = 0 ;
	CItem* pMonster = g_objHero.GetItemByIndex ( nRow + m_nPage * 4, PACKAGE_PET ) ;
	if ( pMonster == NULL )
		return ;
	if ( ( pMonster->QueryEudemonInfo () == NULL || !pMonster->QueryEudemonInfo ()->m_bMonsterDie ) && pMonster->GetWarGhostExp () > 0 )
	{
		int nStone = 0 ;
		if ( pMonster->QueryEudemonInfo () != NULL )
			nStone = (int)pMonster->QueryEudemonInfo ()->m_dwData24 ;
		m_dwData14C = pMonster->GetID () ;
		if ( nStone >= 5 )
		{
			CDlgMonster::FindSpecialExpball () ;
			return ;
		}
		if ( (DWORD)pMonster->GetAmountLimit () > g_objHero.GetLev () + 3 )
		{
			if ( !CDlgMonster::FindExpball ( 5 ) )
				CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x140, 0 ) ;
			return ;
		}
		if ( nStone < 2 )
		{
			if ( CDlgMonster::FindExpcrystal () )
				return ;
			if ( CDlgMonster::FindExpball ( 6 ) )
				return ;
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x140, 1 ) ;
			return ;
		}
		if ( !CDlgMonster::FindExpball ( 5 ) )
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x140, 0 ) ;
		return ;
	}
	char szMsg[256] ;
	strcpy ( szMsg, GameDataSetQuery()->GetStr ( 160154 ) ) ;
	g_objGameMsg.AddMsg ( szMsg ) ;
}

BOOL CDlgMonster::FindExpball(int nMode)
{
	int nAmount = g_objHero.GetItemAmount ( 0 ) ;
	m_dwData150 = 0 ;
	BOOL bFound = false ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, 0 ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->IsExpball () && !pItem->IsSpecialExpball () && (int)pItem->GetData318 () >= 1000000 )
		{
			m_dwData150 = pItem->GetID () ;
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x13A, m_dwData14C ) ;
			return true ;
		}
		if ( pItem->IsExpBallGift () )
		{
			m_dwData150 = pItem->GetID () ;
			bFound = true ;
		}
	}
	if ( bFound )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x13D, m_dwData14C ) ;
		return true ;
	}
	if ( nMode == 5 )
	{
		if ( ( (int)g_objHero.GetData6298 ()->GetData () > 0 && g_objHero.TestEmoney ( 29, true ) )
			|| g_objHero.TestEmoney ( 500, true ) )
		{
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1B6, m_dwData14C ) ;
			m_dwDataF8 = 5 ;
			return true ;
		}
	}
	else if ( nMode == 6 )
	{
		if ( ( (int)g_objHero.GetData6298 ()->GetData () > 0 && g_objHero.TestEmoney ( 19, true ) )
			|| g_objHero.TestEmoney ( 500, true ) )
		{
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1B6, m_dwData14C ) ;
			m_dwDataF8 = 6 ;
			return true ;
		}
	}
	return false ;
}

BOOL CDlgMonster::FindExpcrystal()
{
	int nAmount = g_objHero.GetItemAmount ( 0 ) ;
	m_dwData150 = 0 ;
	BOOL bFound = false ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, 0 ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->IsExpcrystal () && pItem->GetData318 () == 200 )
		{
			m_dwData150 = pItem->GetID () ;
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x13B, m_dwData14C ) ;
			return true ;
		}
		if ( pItem->IsExpcrystalGift () )
		{
			m_dwData150 = pItem->GetID () ;
			bFound = true ;
		}
	}
	if ( bFound )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x13E, m_dwData14C ) ;
		return true ;
	}
	return false ;
}

void CDlgMonster::UseExpball(int nMode)
{
	m_dwData154 = 0 ;
	int nHeroX, nHeroY ;
	g_objHero.GetPos ( nHeroX, nHeroY ) ;
	if ( nMode == 1 || nMode == 3 || nMode == 5 || nMode == 7 || nMode == 8 )
	{
		if ( !CDlgMonster::CallExpballTarget () )
		{
			CMyPos posHero = { nHeroX, nHeroY } ;
			if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
			{
				m_dwData154 = nMode ;
				CDlgMonster::SetTimer ( 5, 100, NULL ) ;
			}
			return ;
		}
		if ( CDlgMonster::CheckExpballTarget () )
		{
			CPet* pPet = g_objHero.GetPetByItem ( m_dwData14C, 0 ) ;
			if ( pPet == NULL )
				return ;
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x14E, 0 ) ;
			if ( nMode == 5 )
				g_objHero.SendItemAction65 ( pPet->GetID (), 0xBB9 ) ;
			else if ( nMode == 3 || nMode == 8 )
				g_objHero.SendItemAction67 ( pPet->GetID (), m_dwData150 ) ;
			else if ( nMode == 1 || nMode == 7 )
				g_objHero.SendItemAction ( pPet->GetID (), m_dwData150, 1, 1 ) ;
			return ;
		}
	}
	if ( nMode == 2 || nMode == 4 || nMode == 6 )
	{
		if ( !CDlgMonster::CallExpballTarget () )
		{
			CMyPos posHero = { nHeroX, nHeroY } ;
			if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
			{
				m_dwData154 = nMode ;
				CDlgMonster::SetTimer ( 5, 100, NULL ) ;
			}
			return ;
		}
		if ( !CDlgMonster::CheckExpcrystalTarget () )
			return ;
		g_objHero.m_dwData5254 = m_dwData150 ;
		CPet* pPet = g_objHero.GetPetByItem ( m_dwData14C, 0 ) ;
		if ( pPet == NULL )
			return ;
		g_objHero.m_dwData5258 = pPet->GetID () ;
		if ( nMode == 6 )
			g_objHero.SendItemAction65 ( pPet->GetID (), 0xBB8 ) ;
		else if ( nMode == 4 )
			g_objHero.SendItemAction67 ( pPet->GetID (), m_dwData150 ) ;
		else if ( nMode == 2 )
			g_objHero.SendItemAction36 ( 1, g_objHero.m_dwData5254, pPet->GetID () ) ;
	}
}

BOOL CDlgMonster::CallExpballTarget()
{
	int nHeroX, nHeroY ;
	g_objHero.GetPos ( nHeroX, nHeroY ) ;
	CMyPos posHero = { nHeroX, nHeroY } ;
	if ( g_objGameMap.TestRegionType ( posHero, 0x80 ) )
	{
		if ( g_objHero.GetPetByItemID ( m_dwData14C ) )
			return true ;
		for ( int i = 0; i < g_objHero.GetPetItemAmount (); i++ )
		{
			if ( m_dwData14C == g_objHero.GetPetItemID ( i ) )
			{
				g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( i ) ) ;
				break ;
			}
		}
		if ( g_objHero.GetCallPetAmount () + g_objHero.GetPetItemAmount () < (int)g_objHero.m_dwMaxPetCall )
		{
			g_objHero.CallEudenmon ( m_dwData14C, 0 ) ;
			return false ;
		}
		if ( CPet* pPet = g_objHero.GetPetByIndex2 ( 0 ) )
			g_objHero.KillEudenmon ( pPet->GetItemID () ) ;
		else
			g_objHero.UnAttachEudemon ( g_objHero.GetPetItemID ( 0 ) ) ;
		g_objHero.CallEudenmon ( m_dwData14C, 0 ) ;
		return false ;
	}
	if ( g_objHero.GetPetByItemID ( m_dwData14C ) )
		return true ;
	g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 110000 ) ) ;
	return false ;
}

BOOL CDlgMonster::CheckExpcrystalTarget()
{
	char szMsg[256] ;
	CItem* pMonster = g_objHero.GetItem ( m_dwData14C, true ) ;
	int nLev = g_objHero.GetLev () ;
	if ( nLev < 20 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140864 ) ) ;
		return false ;
	}
	if ( (int)pMonster->GetAmountLimit () - nLev >= 3 )
	{
		sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140868 ), pMonster->GetMonsterName () ) ;
		g_objGameMsg.AddMsg ( szMsg ) ;
		return false ;
	}
	if ( ( pMonster->QueryEudemonInfo () == NULL || !pMonster->QueryEudemonInfo ()->m_bMonsterDie ) && pMonster->GetWarGhostExp () > 0 )
		return true ;
	sprintf ( szMsg, GameDataSetQuery()->GetStr ( 140865 ), pMonster->GetMonsterName () ) ;
	g_objGameMsg.AddMsg ( szMsg ) ;
	return false ;
}

BOOL CDlgMonster::CheckExpballTarget()
{
	CItem* pMonster = g_objHero.GetItem ( m_dwData14C, true ) ;
	if ( pMonster->QueryEudemonInfo () != NULL && pMonster->QueryEudemonInfo ()->m_bMonsterDie && pMonster->GetWarGhostExp () == 0 )
	{
		g_objGameMsg.AddMsg ( GameDataSetQuery()->GetStr ( 140405 ) ) ;
		return false ;
	}
	return true ;
}

void CDlgMonster::OnRenameRow(int nRow)
{
	if ( !CDlgMonster::IsRowValid ( nRow ) )
		return ;
	if ( m_nListType == 1 || m_nListType == 4 || m_nListType == 5 )
		return ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	m_pImgHead[nRow]->AddImageEffect ( "PetSelect", 1, 0 ) ;
	m_nCurRow = nRow ;
	m_iCurMonster = nRow + m_nPage * 4 ;
	CDlgMonster::OnMonsterDrop () ;
}

void CDlgMonster::OnBtnAppraise1()	{ CDlgMonster::AppraiseMonster ( 0 ) ; }

void CDlgMonster::SetCheckIn(BOOL bCheckIn)
{
	if ( bCheckIn )
	{
		m_dwData140 = 1 ;
		m_dwData148 = 0 ;
		m_setData30220.clear () ;
	}
	else
		m_dwData140 = 0 ;
}

void CDlgMonster::SetContrast(BOOL bContrast)
{
	if ( bContrast )
	{
		m_dwData140 = 0 ;
		m_dwData148 = 0 ;
		m_setData30220.clear () ;
		int nAmount = g_objHero.GetPackageItemAmount () ;
		for ( int i = 0; i < nAmount; i++ )
		{
			CItem* pItem = g_objHero.GetPackageItemByIndex ( i ) ;
			if ( pItem && pItem->GetTypeID () % 10000000 / 10000 == 107 )
				m_setData30220.push_back ( pItem->GetTypeID () ) ;
		}
	}
	else
		m_setData30220.clear () ;
}

void CDlgMonster::SetTrade(BOOL bTrade)
{
	if ( bTrade )
	{
		m_dwData148 = 1 ;
		m_dwData140 = 0 ;
		m_setData30220.clear () ;
	}
	else
		m_dwData148 = 0 ;
}

void CDlgMonster::AppraiseMonster(int nRow)
{
	CItem* pMonster = g_objHero.GetListItem ( nRow + m_nPage * 4, m_nListType ) ;
	if ( pMonster == NULL )
		return ;
	if ( m_nData158 )
		m_nData158 = 0 ;
	m_CurMonsterID = pMonster->GetID () ;
	CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x149, nRow + m_nPage * 4 ) ;
}

void CDlgMonster::OnBtnAppraise2()	{ CDlgMonster::AppraiseMonster ( 1 ) ; }
void CDlgMonster::OnBtnAppraise3()	{ CDlgMonster::AppraiseMonster ( 2 ) ; }
void CDlgMonster::OnBtnAppraise4()	{ CDlgMonster::AppraiseMonster ( 3 ) ; }

void CDlgMonster::OnBtnContrast1()
{
	CItem* pMonster = g_objHero.GetItemByIndex ( m_nPage * 4, PACKAGE_PET ) ;
	if ( pMonster )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x15F, pMonster->GetID () ) ;
}

void CDlgMonster::OnBtnContrast2()
{
	CItem* pMonster = g_objHero.GetItemByIndex ( m_nPage * 4 + 1, PACKAGE_PET ) ;
	if ( pMonster )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x15F, pMonster->GetID () ) ;
}

void CDlgMonster::OnBtnContrast3()
{
	CItem* pMonster = g_objHero.GetItemByIndex ( m_nPage * 4 + 2, PACKAGE_PET ) ;
	if ( pMonster )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x15F, pMonster->GetID () ) ;
}

void CDlgMonster::OnBtnContrast4()
{
	CItem* pMonster = g_objHero.GetItemByIndex ( m_nPage * 4 + 3, PACKAGE_PET ) ;
	if ( pMonster )
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x15F, pMonster->GetID () ) ;
}

void CDlgMonster::PurchaseMonster(int nRow)
{
	if ( nRow < 0 || nRow > 3 )
		return ;
	OBJID idMonster = m_pImgHead[nRow]->GetImageRealID () ;
	CItem* pMonster = g_objHero.GetItem ( idMonster, true ) ;
	if ( pMonster == NULL )
		return ;
	if ( pMonster->GetData2E4 ( 7 ) & 0x08 )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x17A, 0 ) ;
		return ;
	}
	::PostCmd ( CMD_NORMAL + 252, idMonster ) ;
}

void CDlgMonster::RegisterMonster(int nRow)
{
	if ( nRow < 0 || nRow > 3 )
		return ;
	OBJID idMonster = m_pImgHead[nRow]->GetImageRealID () ;
	if ( g_objHero.GetItem ( idMonster, true ) )
		::PostCmd ( CMD_NORMAL + 423, idMonster ) ;
}

void CDlgMonster::OnBtnRegister1()	{ CDlgMonster::RegisterMonster ( 0 ) ; }
void CDlgMonster::OnBtnRegister2()	{ CDlgMonster::RegisterMonster ( 1 ) ; }
void CDlgMonster::OnBtnRegister3()	{ CDlgMonster::RegisterMonster ( 2 ) ; }
void CDlgMonster::OnBtnRegister4()	{ CDlgMonster::RegisterMonster ( 3 ) ; }

void CDlgMonster::OnBtnRide1()	{ CDlgMonster::RideEudemon ( m_pImgHead[0]->GetImageRealID () ) ; }
void CDlgMonster::OnBtnRide2()	{ CDlgMonster::RideEudemon ( m_pImgHead[1]->GetImageRealID () ) ; }
void CDlgMonster::OnBtnRide3()	{ CDlgMonster::RideEudemon ( m_pImgHead[2]->GetImageRealID () ) ; }
void CDlgMonster::OnBtnRide4()	{ CDlgMonster::RideEudemon ( m_pImgHead[3]->GetImageRealID () ) ; }

void CDlgMonster::RideEudemon(OBJID idItem)
{
	if ( g_objHero.m_Info.dwData90 == idItem )
		g_objHero.ClearHeroMount () ;
	else
		g_objHero.UseMountItem ( idItem ) ;
}

void CDlgMonster::OnBtnUpRoll()
{
	m_nPage = ( m_nPage == 0 ? m_nPageAmount : m_nPage ) - 1 ;
	char szPage[32] = "" ;
	sprintf ( szPage, "%d/%d", m_nPage + 1, m_nPageAmount ) ;
	m_StaPageNum.SetWindowText ( szPage ) ;
	m_pImgHead[m_nCurRow]->DelImageEffect ( "PetSelect" ) ;
	CDlgMonster::SetMonsterList () ;
	CDlgMonster::ShowSelect () ;
}

void CDlgMonster::OnBtnForget1()	{ CDlgMonster::ForgetTalent ( 0 ) ; }
void CDlgMonster::OnBtnForget2()	{ CDlgMonster::ForgetTalent ( 1 ) ; }
void CDlgMonster::OnBtnForget3()	{ CDlgMonster::ForgetTalent ( 2 ) ; }
void CDlgMonster::OnBtnForget4()	{ CDlgMonster::ForgetTalent ( 3 ) ; }
void CDlgMonster::OnBtnForget5()	{ CDlgMonster::ForgetTalent ( 4 ) ; }

void CDlgMonster::ForgetTalent(int nIndex)
{
	if ( nIndex < 0 || nIndex > 4 )
		return ;
	if ( (UINT)nIndex >= m_setData0E4.size () )
		return ;
	CItem* pMonster = g_objHero.GetItemByIndex ( m_iCurMonster, PACKAGE_PET ) ;
	if ( pMonster == NULL )
		return ;
	CPet* pPet = g_objHero.GetPetByItem ( pMonster->GetID (), 0 ) ;
	if ( pPet == NULL )
		return ;
	g_objHero.m_dwData62F0 = pPet->GetID () ;
	g_objHero.m_dwData62EC = m_setData0E4[nIndex] ;
	CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1B1, 0 ) ;
}

BOOL CDlgMonster::HasForgetFocus()
{
	for ( int i = 0; i < 5; i++ )
	{
		if ( m_bForgetFocus[i] )
			return true ;
	}
	return false ;
}

void CDlgMonster::PushData0E4(DWORD dwData)
{
	m_setData0E4.push_back ( dwData ) ;
}

BOOL CDlgMonster::FindSpecialExpball()
{
	int nAmount = g_objHero.GetItemAmount ( 0 ) ;
	m_dwData150 = 0 ;
	BOOL bFound = false ;
	for ( int i = 0; i < nAmount; i++ )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( i, 0 ) ;
		if ( pItem == NULL )
			continue ;
		if ( pItem->IsSpecialExpball () && (int)pItem->GetData318 () >= 1000000 )
		{
			m_dwData150 = pItem->GetID () ;
			CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1C1, m_dwData14C ) ;
			return true ;
		}
		if ( pItem->IsSpecialExpBallGift () )
		{
			m_dwData150 = pItem->GetID () ;
			bFound = true ;
		}
	}
	if ( bFound )
	{
		CDlgMonster::GetParent()->PostMessage ( WM_MY_MESSAGE, 0x1C2, m_dwData14C ) ;
		return true ;
	}
	return false ;
}

void CDlgMonster::ShowClockFresh(OBJID idItem)
{
	if ( idItem == 0 )
		return ;
	for ( int i = 0; i < 4; i++ )
	{
		if ( !m_pImgHead[i]->IsWindowEnabled () )
			return ;
		if ( m_pImgHead[i]->GetImageRealID () == idItem )
		{
			m_pImgAffinity[i]->AddImageEffect ( "clockfresh", 0, 0 ) ;
			return ;
		}
	}
}

void CDlgMonster::QueryCrown(OBJID idItem, int nIndex)
{
	if ( m_nListType == 0 )
		g_objHero.SendAction2624 ( idItem ) ;
	else if ( m_nListType == 1 )
		g_objHero.SendAction2624Ex ( idItem ) ;
	else if ( m_nListType == 4 || m_nListType == 5 )
		g_objHero.SendAction2624Ex ( idItem ) ;
}

void CDlgMonster::SetData301FC(BYTE btData)		{ m_btData301FC = btData ; }
void CDlgMonster::SetData30208(BYTE btData)		{ m_btData30208 = btData ; }
void CDlgMonster::SetData1E0(DWORD dwData)		{ m_dwData1E0 = dwData ; }
void CDlgMonster::SetData1E4(OBJID idData)		{ m_idData1E4 = idData ; }
void CDlgMonster::SetData30209(BYTE btData)		{ m_btData30209 = btData ; }

void CDlgMonster::OnChkCounsel()
{
	if ( !m_btData30208 && g_objHero.GetLev () >= 20 )
		m_btData30208 = 1 ;
	else if ( g_objHero.GetLev () < 20 )
		m_btData30208 = 0 ;
	::PostCmd ( CMD_NORMAL + 467, 0 ) ;
	CDlgMonster::OnBtnClose () ;
}

void CDlgMonster::OnImgCounsel()
{
	if ( m_btMode == 0 )
		CDlgMonster::OnChkCounsel () ;
}

void CDlgMonster::OnLButtonDown(UINT nFlags, CPoint point)
{
	CMyDialog::OnLButtonDown(nFlags, point);
}

void CDlgMonster::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CMyDialog::OnLButtonDblClk(nFlags, point);
}

void CDlgMonster::OnRButtonDown(UINT nFlags, CPoint point)
{
	if (g_bPickUp)
		CDlgMonster::GetParent()->PostMessage(WM_MY_MESSAGE,MON_ON_ICON_DROP,MON_DLG_ALL);
	CMyDialog::OnRButtonDown(nFlags, point);
}

void CDlgMonster::AfterCreate()
{
	if ( g_pGameFont )
	{
		m_EditMonster1.SetFont ( g_pGameFont ) ;
		m_EditMonster2.SetFont ( g_pGameFont ) ;
		m_EditMonster3.SetFont ( g_pGameFont ) ;
		m_EditMonster4.SetFont ( g_pGameFont ) ;
	}
}
