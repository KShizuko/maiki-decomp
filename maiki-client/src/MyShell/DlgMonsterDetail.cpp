#include "stdafx.h"
#include "myshell.h"
#include "DlgMonsterDetail.h"
#include "DlgMonster.h"

#include "Hero.h"
#include "Item.h"
#include "Pet.h"
#include "3DRoleData.h"
#include "GameDataSetProvisional.h"
#include "BaseFunc.h"
#include "Shop.h"
#include "MyGameDataImp.h"
#include "3DRoleDataEx.h"
#include "3dgamemap.h"
#include <string>
#include <vector>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	DTL_MSG_SELECT		= 0x50 ;
const int	DTL_MSG_BOUND		= 0x267 ;
const int	DTL_MSG_REFINE		= 0x2B9 ;

CDlgMonsterDetail::CDlgMonsterDetail(CWnd* pParent )
	: CMyDialog(CDlgMonsterDetail::IDD, pParent)
{
	m_nMonster = 0 ;
	m_btDescribe = 0 ;
	m_nListType = 0 ;
	strcpy ( m_szPicture4988, "PetAniNewlocked" ) ;
}


void CDlgMonsterDetail::DoDataExchange(CDataExchange* pDX)
{
	CMyDialog::DoDataExchange(pDX);
	DDX_Control(pDX, 2495, m_ImgSpecial);
	DDX_Control(pDX, 1193, m_BtnRefine);
	DDX_Control(pDX, 2078, m_ImgSuspicious);
	DDX_Control(pDX, 2494, m_ImgUnbind);
	DDX_Control(pDX, 2493, m_BtnRegister);
	DDX_Control(pDX, 2492, m_ImgCrown);
	DDX_Control(pDX, 2491, m_ImgLocked);
	DDX_Control(pDX, 2077, m_ImgLock);
	DDX_Control(pDX, 1945, m_ImgType);
	DDX_Control(pDX, 2055, m_ImgBigBg);
	DDX_Control(pDX, 2052, m_ImgBg4);
	DDX_Control(pDX, 2050, m_ImgBg3);
	DDX_Control(pDX, 2049, m_ImgBg2);
	DDX_Control(pDX, 1115, m_BtnTurnR);
	DDX_Control(pDX, 1463, m_BtnTurnL);
	DDX_Control(pDX, 2054, m_ImgRebirthBg);
	DDX_Control(pDX, 2038, m_StaDesc);
	DDX_Control(pDX, 1523, m_PrgExp);
	DDX_Control(pDX, 1539, m_StaCommand);
	DDX_Control(pDX, 1561, m_StaRebirth);
	DDX_Control(pDX, 1549, m_StaInitMagicDef);
	DDX_Control(pDX, 1548, m_StaMagicDef);
	DDX_Control(pDX, 1547, m_StaInitMagicAtk);
	DDX_Control(pDX, 1545, m_StaMagicAtk);
	DDX_Control(pDX, 1556, m_StaLuck);
	DDX_Control(pDX, 1541, m_StaLevel);
	DDX_Control(pDX, 1542, m_StaIdent);
	DDX_Control(pDX, 1553, m_StaLife);
	DDX_Control(pDX, 1546, m_StaInitLife);
	DDX_Control(pDX, 1552, m_StaQuality);
	DDX_Control(pDX, 1554, m_StaAttack);
	DDX_Control(pDX, 1558, m_StaInitDef);
	DDX_Control(pDX, 1555, m_StaDefence);
	DDX_Control(pDX, 1544, m_StaInitAtk);
	DDX_Control(pDX, 1538, m_StaExp);
	DDX_Control(pDX, 1864, m_StaHeadBg);
	DDX_Control(pDX, 1560, m_StaName);
	DDX_Control(pDX, 1527, m_BtnRename);
	DDX_Control(pDX, 1865, m_BtnCollect);
	DDX_Control(pDX, 1868, m_ImgExpBg);
	DDX_Control(pDX, 2051, m_ImgMood);
	DDX_Control(pDX, 2048, m_ImgBgTop);
	DDX_Control(pDX, 2053, m_ImgBgBig);
}

BEGIN_MESSAGE_MAP(CDlgMonsterDetail, CMyDialog)
	ON_BN_CLICKED(1527, OnBtnRename)
	ON_BN_CLICKED(1115, OnBtnTurnR)
	ON_BN_CLICKED(1463, OnBtnTurnL)
	ON_BN_CLICKED(2492, OnImgCrown)
	ON_BN_CLICKED(2493, OnBtnRegister)
	ON_BN_CLICKED(1193, OnBtnRefine)
END_MESSAGE_MAP()

LRESULT CDlgMonsterDetail::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		if ( wParam == 0 )
		{
			m_EffectRefine.Clear () ;
			return CMyDialog::WindowProc(message, wParam, lParam);
		}
		m_nTurn = 0 ;
		m_nRotate = 0 ;
		m_SimpleRole.SetIndex ( -1 ) ;
		break ;
	}
	return CMyDialog::WindowProc(message, wParam, lParam);
}

BOOL CDlgMonsterDetail::OnInitDialog()
{
	CMyDialog::OnInitDialog();

	CRect rect ;
	CDlgMonsterDetail::GetDlgRect ( rect ) ;
	m_ImgSuspicious.Init ( rect.left, rect.top, "PetSuspicious", 2 ) ;
	m_StaCommand.Init ( rect.left, rect.top ) ;
	m_StaCommand.SetFontName ( 2 ) ;
	m_StaCommand.SetFontType ( 0 ) ;
	m_StaRebirth.Init ( rect.left, rect.top ) ;
	m_StaRebirth.SetFontName ( 2 ) ;
	m_StaRebirth.SetFontType ( 0 ) ;
	m_StaInitMagicDef.Init ( rect.left, rect.top ) ;
	m_StaInitMagicDef.SetFontName ( 2 ) ;
	m_StaInitMagicDef.SetFontType ( 0 ) ;
	m_StaMagicDef.Init ( rect.left, rect.top ) ;
	m_StaMagicDef.SetFontName ( 2 ) ;
	m_StaMagicDef.SetFontType ( 0 ) ;
	m_StaInitMagicAtk.Init ( rect.left, rect.top ) ;
	m_StaInitMagicAtk.SetFontName ( 2 ) ;
	m_StaInitMagicAtk.SetFontType ( 0 ) ;
	m_StaMagicAtk.Init ( rect.left, rect.top ) ;
	m_StaMagicAtk.SetFontName ( 2 ) ;
	m_StaMagicAtk.SetFontType ( 0 ) ;
	m_StaLuck.Init ( rect.left, rect.top ) ;
	m_StaLuck.SetFontName ( 2 ) ;
	m_StaLuck.SetFontType ( 0 ) ;
	m_StaLevel.Init ( rect.left, rect.top ) ;
	m_StaLevel.SetFontName ( 2 ) ;
	m_StaLevel.SetFontType ( 0 ) ;
	m_StaIdent.Init ( rect.left, rect.top ) ;
	m_StaIdent.SetFontName ( 2 ) ;
	m_StaIdent.SetFontType ( 0 ) ;
	m_StaLife.Init ( rect.left, rect.top ) ;
	m_StaLife.SetFontName ( 2 ) ;
	m_StaLife.SetFontType ( 0 ) ;
	m_StaInitLife.Init ( rect.left, rect.top ) ;
	m_StaInitLife.SetFontName ( 2 ) ;
	m_StaInitLife.SetFontType ( 0 ) ;
	m_StaQuality.Init ( rect.left, rect.top ) ;
	m_StaQuality.SetFontName ( 2 ) ;
	m_StaQuality.SetFontType ( 0 ) ;
	m_StaAttack.Init ( rect.left, rect.top ) ;
	m_StaAttack.SetFontName ( 2 ) ;
	m_StaAttack.SetFontType ( 0 ) ;
	m_StaInitDef.Init ( rect.left, rect.top ) ;
	m_StaInitDef.SetFontName ( 2 ) ;
	m_StaInitDef.SetFontType ( 0 ) ;
	m_StaDefence.Init ( rect.left, rect.top ) ;
	m_StaDefence.SetFontName ( 2 ) ;
	m_StaDefence.SetFontType ( 0 ) ;
	m_StaInitAtk.Init ( rect.left, rect.top ) ;
	m_StaInitAtk.SetFontName ( 2 ) ;
	m_StaInitAtk.SetFontType ( 0 ) ;
	m_StaExp.Init ( rect.left, rect.top ) ;
	m_StaExp.SetFontName ( 2 ) ;
	m_StaExp.SetFontType ( 0 ) ;
	m_StaDesc.Init ( rect.left, rect.top ) ;
	m_StaDesc.SetFontName ( 2 ) ;
	m_StaDesc.SetFontType ( 0 ) ;
	m_StaName.Init ( rect.left, rect.top ) ;
	m_StaName.SetFontName ( 2 ) ;
	m_StaName.SetFontType ( 0 ) ;
	m_BtnRename.Init ( rect.left, rect.top, "PetChange", 0, 0, "NULL", 2 ) ;
	m_BtnCollect.Init ( rect.left, rect.top, "PetCollect" ) ;
	m_ImgType.Init ( rect.left, rect.top, "PetStyle01", 2 ) ;
	m_ImgExpBg.Init ( rect.left, rect.top, "PetExpBg", 2 ) ;
	m_PrgExp.Init ( rect.left, rect.top, "PetExp2", 0, 100, 0 ) ;
	m_ImgRebirthBg.Init ( rect.left, rect.top, "PetDatum07", 2 ) ;
	m_StaHeadBg.Init ( rect.left, rect.top, 1, "PetVrBg" ) ;
	m_StaHeadBg.InsertImage () ;
	CRect rcHead ;
	m_StaHeadBg.GetWindowRect ( rcHead ) ;
	m_RolePnt.x = rcHead.left - rect.left ;
	m_RolePnt.y = rcHead.top - rect.top ;
	m_ImgMood.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_ImgBgTop.Init ( rect.left, rect.top, "PetDatum05", 2 ) ;
	m_ImgBgBig.Init ( rect.left, rect.top, "PetDatum03", 2 ) ;
	m_ImgBg2.Init ( rect.left, rect.top, "PetDatum02", 2 ) ;
	m_ImgBg3.Init ( rect.left, rect.top, "PetDatum01", 2 ) ;
	m_ImgBg4.Init ( rect.left, rect.top, "PetDatum04", 2 ) ;
	m_ImgBigBg.Init ( rect.left, rect.top, "PetAttributeBG", 2 ) ;
	m_StaDesc.SetWindowText ( "" ) ;
	m_BtnTurnL.Init ( rect.left, rect.top, "PublicTurnL" ) ;
	m_BtnTurnR.Init ( rect.left, rect.top, "PublicTurnR" ) ;
	m_ImgLock.Init ( rect.left, rect.top, "PetLock", 2 ) ;
	m_ImgLocked.Init ( rect.left, rect.top, "PetAnimalocked", 2 ) ;
	m_ImgUnbind.Init ( rect.left, rect.top, m_szPicture4988, 2 ) ;
	m_ImgCrown.Init ( rect.left, rect.top, NULL, 2 ) ;
	m_BtnRegister.Init ( rect.left, rect.top, "register" ) ;
	m_BtnRefine.Init ( rect.left, rect.top, "PetNo16", 0, 0, "NULL", 2 ) ;
	m_ImgSpecial.Init ( rect.left, rect.top, "Petespecialbuy", 2 ) ;
	return TRUE;
}

void CDlgMonsterDetail::Show(int x, int y)
{
	CMyDialog::Show () ;
	if ( !m_bShow )
		return ;
	CItem* pItem = g_objHero.GetListItem ( m_nMonster, m_nListType ) ;
	if ( pItem == NULL )
	{
		m_ImgBigBg.InsertImage ( "PetAttributeBG" ) ;
		m_ImgBgTop.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBgBig.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		return ;
	}
	if ( pItem->HasRank () )
	{
		m_ImgBigBg.InsertImage ( "SPetAttributeBG" ) ;
		m_ImgBigBg.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
	{
		m_ImgBigBg.InsertImage ( "PetAttributeBG" ) ;
		m_ImgBigBg.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBgTop.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBgBig.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg2.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg3.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
		m_ImgBg4.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	__int64 i64Next = g_objHero.GetNextLevelExp ( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData31C : 1, pItem->GetAmountLimit () ) ;
	__int64 i64Exp = 0 ;
	if ( pItem->QueryEudemonInfo () )
		i64Exp = ( (__int64)pItem->QueryEudemonInfo ()->m_dwData34 << 32 ) | pItem->QueryEudemonInfo ()->m_dwData30 ;
	double dRate = (double)Int64MulDiv ( i64Exp, i64Next, 100000 ) * 0.001 ;
	m_PrgExp.ResetValue ( 0, 100 ) ;
	int nRate = (int)dRate ;
	m_PrgExp.Show ( m_Pnt.x + x, m_Pnt.y + y, nRate, nRate, 255, false ) ;
	m_StaInitMagicDef.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMagicDef.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaInitMagicAtk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaMagicAtk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLuck.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLevel.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaIdent.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaLife.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaInitLife.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaQuality.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaAttack.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaInitDef.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDefence.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaInitAtk.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaExp.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaName.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgType.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_ImgMood.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_ImgMood.IsMouseFocus () )
	{
		char szTip[32] ;
		sprintf ( szTip, "%d", pItem->GetAmount () ) ;
		CRect rcMood ;
		m_ImgMood.GetWindowRect ( rcMood ) ;
		CDlgMonsterDetail::ScreenToClient ( rcMood ) ;
		CMyBitmap::ShowString ( m_Pnt.x + rcMood.left + x + 0x20, m_Pnt.y + rcMood.top + y + 4, 0xffffff, szTip ) ;
	}
	CMyPos posPet ;
	posPet.x = m_RolePnt.x + m_Pnt.x + x ;
	posPet.y = m_RolePnt.y + m_Pnt.y + y ;
	if ( m_nTurn == 1 )
		m_nRotate = ( m_nRotate - 10 ) % 360 ;
	else if ( m_nTurn == 2 )
		m_nRotate = ( m_nRotate + 10 ) % 360 ;
	m_SimpleRole.ShowPet ( pItem->GetTypeID () % 10000, posPet, m_nRotate, 0 ) ;
	if ( m_ImgRebirthBg.IsWindowEnabled () )
		m_ImgRebirthBg.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_StaRebirth.IsWindowEnabled () )
		m_StaRebirth.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnRename.IsWindowEnabled () )
		m_BtnRename.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnCollect.IsWindowEnabled () )
		m_BtnCollect.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( (BYTE)pItem->GetData2E4 ( 7 ) & 2 )
	{
		m_ImgLock.EnableWindow ( true ) ;
		m_ImgLock.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
		m_ImgLock.EnableWindow ( false ) ;
	if ( pItem->GetData28 () )
	{
		m_BtnRegister.EnableWindow ( true ) ;
		m_BtnRegister.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
		m_BtnRegister.EnableWindow ( false ) ;
	if ( (BYTE)pItem->GetData2E4 ( 7 ) & 8 )
	{
		m_ImgLocked.EnableWindow ( true ) ;
		m_ImgLocked.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
		m_ImgLocked.EnableWindow ( false ) ;
	if ( pItem->QueryEudemonInfo () && pItem->QueryEudemonInfo ()->m_dwData2C != 0 )
	{
		m_ImgUnbind.EnableWindow ( true ) ;
		m_ImgUnbind.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
		m_ImgUnbind.EnableWindow ( false ) ;
	if ( m_ImgSuspicious.IsWindowEnabled () )
		m_ImgSuspicious.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnTurnL.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_BtnTurnR.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	m_StaDesc.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( pItem->GetData390 () )
	{
		m_ImgSpecial.EnableWindow ( true ) ;
		m_ImgSpecial.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	}
	else
		m_ImgSpecial.EnableWindow ( false ) ;
	if ( m_BtnRefine.IsWindowEnabled () )
		m_BtnRefine.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_BtnRefine.IsWindowEnabled () && m_BtnRefine.IsMouseFocus () )
	{
		CRect rcRefine ;
		m_BtnRefine.GetWindowRect ( rcRefine ) ;
		CDlgMonsterDetail::ScreenToClient ( rcRefine ) ;
		CDlgMonsterDetail::ShowRefineTip ( m_Pnt.x + rcRefine.left + x, m_Pnt.y + rcRefine.top + y, pItem, 1 ) ;
	}
	if ( pItem->GetData390 () && m_ImgSpecial.IsWindowEnabled () && m_ImgSpecial.IsMouseFocus () )
	{
		CRect rcSpecial ;
		m_ImgSpecial.GetWindowRect ( rcSpecial ) ;
		CDlgMonsterDetail::ScreenToClient ( rcSpecial ) ;
		rcSpecial.left += x ; rcSpecial.top += y ;
		char szTip[512] = { 0 } ;
		strcpy ( szTip, pItem->GetMaskText ( 7 ) ) ;
		RemoveChar ( szTip, '#' ) ;
		::ShowTipText ( szTip, m_Pnt.x + rcSpecial.left, m_Pnt.y + rcSpecial.top, 10, 0xFFFFFF, 0 ) ;
	}
	CRect rcDesc ;
	m_StaDesc.GetWindowRect ( rcDesc ) ;
	CDlgMonsterDetail::ScreenToClient ( rcDesc ) ;
	CMySize sizeFont ;
	CMyBitmap::GetFontSize ( sizeFont ) ;
	int i ;
	if ( pItem->HasRank () )
	{
		for ( i = 0; i < m_setDesc.GetSize (); i++ )
			CMyBitmap::ShowString ( m_Pnt.x + rcDesc.left + x, i * sizeFont.iHeight + m_Pnt.y + rcDesc.top + y, 0x000000, m_setDesc.GetAt ( i ) ) ;
	}
	else
	{
		for ( i = 0; i < m_setDesc.GetSize (); i++ )
			CMyBitmap::ShowString ( m_Pnt.x + rcDesc.left + x, i * sizeFont.iHeight + m_Pnt.y + rcDesc.top + y, 0xff9600, m_setDesc.GetAt ( i ) ) ;
	}
	if ( m_StaQuality.IsWindowEnabled () && m_StaQuality.IsMouseFocus () )
	{
		if ( !pItem->HasRank () )
			return ;
		int nRank = pItem->GetData2B0 () ;
		int nRankInt = nRank / 100 ;
		CRect rcQuality ;
		m_StaQuality.GetWindowRect ( rcQuality ) ;
		CDlgMonsterDetail::ScreenToClient ( rcQuality ) ;
		int nShowY = m_Pnt.y + rcQuality.top + y - 20 ;
		int nShowX = m_Pnt.x + rcQuality.left + x ;
		char szText[256] ;
		sprintf ( szText, "%s = ", pItem->GetRankName () ) ;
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
	if ( m_ImgType.IsWindowEnabled () && m_ImgType.IsMouseFocus () )
	{
		CRect rcType ;
		m_ImgType.GetWindowRect ( rcType ) ;
		CDlgMonsterDetail::ScreenToClient ( rcType ) ;
		rcType.left += x ; rcType.top += y ;
		char szTip[255] = "" ;
		DWORD dwColor = strtol ( GameDataSetQuery()->GetStr ( 160118 ), NULL, 16 ) ;
		if ( pItem->GetGem1 () == 5 )
		{
			strcpy ( szTip, GameDataSetQuery()->GetStr ( 160081 ) ) ;
			::ShowTipText ( szTip, m_Pnt.x + rcType.left, m_Pnt.y + rcType.top, 21, dwColor, 0 ) ;
		}
		else
		{
			char szName[256] = "" ;
			if ( pItem->GetGem1 () == 1 )
				strcpy ( szName, GameDataSetQuery()->GetStr ( 140120 ) ) ;
			else if ( pItem->GetGem1 () == 2 )
				strcpy ( szName, GameDataSetQuery()->GetStr ( 140121 ) ) ;
			else if ( pItem->GetGem1 () == 3 )
				strcpy ( szName, GameDataSetQuery()->GetStr ( 140122 ) ) ;
			else if ( pItem->GetGem1 () == 4 )
				strcpy ( szName, GameDataSetQuery()->GetStr ( 140123 ) ) ;
			sprintf ( szTip, GameDataSetQuery()->GetStr ( 160082 ), szName ) ;
			::ShowTipText ( szTip, m_Pnt.x + rcType.left, m_Pnt.y + rcType.top, 21, dwColor, 0 ) ;
		}
	}
	if ( m_ImgCrown.IsWindowEnabled () )
		m_ImgCrown.Show ( m_Pnt.x + x, m_Pnt.y + y ) ;
	if ( m_ImgLocked.IsWindowEnabled () && m_ImgLocked.IsMouseFocus () )
	{
		CRect rcLocked ;
		m_ImgLocked.GetWindowRect ( rcLocked ) ;
		CDlgMonsterDetail::ScreenToClient ( rcLocked ) ;
		char szTip[256] = { 0 } ;
		strcpy ( szTip, GameDataSetQuery()->GetStr ( 160240 ) ) ;
		::ShowTipText ( szTip, m_Pnt.x + rcLocked.left + x, m_Pnt.y + rcLocked.top + y, 21, 0xFFFFFF, 0 ) ;
	}
	if ( m_ImgUnbind.IsWindowEnabled () && m_ImgUnbind.IsMouseFocus () )
	{
		CRect rcUnbind ;
		m_ImgUnbind.GetWindowRect ( rcUnbind ) ;
		CDlgMonsterDetail::ScreenToClient ( rcUnbind ) ;
		DWORD dwTime = pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData2C : 0 ;
		char szTip[256] = { 0 } ;
		sprintf ( szTip, GameDataSetQuery()->GetStr ( 160310 ), pItem->GetMonsterName (), dwTime / 1000000, dwTime % 1000000 / 10000, dwTime % 10000 / 100 ) ;
		::ShowTipText ( szTip, m_Pnt.x + rcUnbind.left + x, m_Pnt.y + rcUnbind.top + y, 21, 0xFFFFFF, 0 ) ;
	}
}

void CDlgMonsterDetail::SetMonsterInfo(int nListType)
{
	m_nListType = nListType ;
	m_PrgExp.EnableWindow ( true ) ;
	m_StaCommand.EnableWindow ( true ) ;
	m_StaRebirth.EnableWindow ( true ) ;
	m_StaInitMagicDef.EnableWindow ( true ) ;
	m_StaMagicDef.EnableWindow ( true ) ;
	m_StaInitMagicAtk.EnableWindow ( true ) ;
	m_StaMagicAtk.EnableWindow ( true ) ;
	m_StaLuck.EnableWindow ( true ) ;
	m_StaLevel.EnableWindow ( true ) ;
	m_StaIdent.EnableWindow ( true ) ;
	m_StaLife.EnableWindow ( true ) ;
	m_StaInitLife.EnableWindow ( true ) ;
	m_StaQuality.EnableWindow ( true ) ;
	m_StaAttack.EnableWindow ( true ) ;
	m_StaInitDef.EnableWindow ( true ) ;
	m_StaDefence.EnableWindow ( true ) ;
	m_StaInitAtk.EnableWindow ( true ) ;
	m_StaExp.EnableWindow ( true ) ;
	m_StaHeadBg.EnableWindow ( true ) ;
	m_StaName.EnableWindow ( true ) ;
	m_ImgType.EnableWindow ( true ) ;
	m_ImgMood.EnableWindow ( true ) ;
	m_setDesc.SetSize ( 0, -1 ) ;
	m_ImgLock.EnableWindow ( false ) ;
	m_BtnRegister.EnableWindow ( false ) ;
	m_ImgLocked.EnableWindow ( false ) ;
	m_ImgUnbind.EnableWindow ( false ) ;
	m_ImgSuspicious.EnableWindow ( false ) ;
	m_BtnRefine.EnableWindow ( false ) ;
	m_BtnRename.EnableWindow ( nListType == 0 ) ;
	m_BtnCollect.EnableWindow ( false ) ;
	CItem* pItem = g_objHero.GetListItem ( m_nMonster, nListType ) ;
	if ( pItem == NULL )
	{
		m_EffectRefine.Clear () ;
		return ;
	}
	if ( pItem->HasRank () )
	{
		m_ImgRebirthBg.InsertImage ( "PetDatum06" ) ;
		m_StaHeadBg.SetPictureID ( "SPetVrBg" ) ;
		m_StaCommand.SetFontColor ( 0 ) ;
		m_StaRebirth.SetFontColor ( 0 ) ;
		m_StaInitMagicDef.SetFontColor ( 0 ) ;
		m_StaMagicDef.SetFontColor ( 0 ) ;
		m_StaInitMagicAtk.SetFontColor ( 0 ) ;
		m_StaMagicAtk.SetFontColor ( 0 ) ;
		m_StaLuck.SetFontColor ( 0 ) ;
		m_StaLevel.SetFontColor ( 0 ) ;
		m_StaIdent.SetFontColor ( 0 ) ;
		m_StaLife.SetFontColor ( 0 ) ;
		m_StaInitLife.SetFontColor ( 0 ) ;
		m_StaQuality.SetFontColor ( 0 ) ;
		m_StaAttack.SetFontColor ( 0 ) ;
		m_StaInitDef.SetFontColor ( 0 ) ;
		m_StaDefence.SetFontColor ( 0 ) ;
		m_StaInitAtk.SetFontColor ( 0 ) ;
		m_StaExp.SetFontColor ( 0 ) ;
		m_StaDesc.SetFontColor ( 0 ) ;
	}
	else
	{
		m_ImgRebirthBg.InsertImage ( "PetDatum07" ) ;
		m_StaHeadBg.SetPictureID ( "PetVrBg" ) ;
		m_StaCommand.SetFontColor ( 0xff9600 ) ;
		m_StaRebirth.SetFontColor ( 0xff9600 ) ;
		m_StaInitMagicDef.SetFontColor ( 0xff9600 ) ;
		m_StaMagicDef.SetFontColor ( 0xff9600 ) ;
		m_StaInitMagicAtk.SetFontColor ( 0xff9600 ) ;
		m_StaMagicAtk.SetFontColor ( 0xff9600 ) ;
		m_StaLuck.SetFontColor ( 0xff9600 ) ;
		m_StaLevel.SetFontColor ( 0xff9600 ) ;
		m_StaIdent.SetFontColor ( 0xff9600 ) ;
		m_StaLife.SetFontColor ( 0xff9600 ) ;
		m_StaInitLife.SetFontColor ( 0xff9600 ) ;
		m_StaQuality.SetFontColor ( 0xff9600 ) ;
		m_StaAttack.SetFontColor ( 0xff9600 ) ;
		m_StaInitDef.SetFontColor ( 0xff9600 ) ;
		m_StaDefence.SetFontColor ( 0xff9600 ) ;
		m_StaInitAtk.SetFontColor ( 0xff9600 ) ;
		m_StaExp.SetFontColor ( 0xff9600 ) ;
		m_StaDesc.SetFontColor ( 0xff9600 ) ;
	}
	m_StaName.SetFontColor ( 0xff9600 ) ;
	if ( pItem->GetData278 () != 0 )
	{
		m_ImgCrown.EnableWindow ( true ) ;
		IRoleData* pRoleData = RoleDataQuery () ;
		DynaRankInfo* pInfo = pRoleData->GetDynaRankInfo ( pItem->GetData27C (), 0 ) ;
		if ( pInfo != NULL )
			m_ImgCrown.AddImageEffect ( pInfo->setStr[0].c_str (), true, true ) ;
	}
	else
	{
		m_ImgCrown.EnableWindow ( false ) ;
		m_ImgCrown.DelImageEffect ( "" ) ;
	}
	if ( pItem->GetData274 () == 0 )
	{
		m_StaRebirth.EnableWindow ( false ) ;
		m_ImgRebirthBg.EnableWindow ( false ) ;
	}
	else
	{
		m_StaRebirth.EnableWindow ( true ) ;
		m_ImgRebirthBg.EnableWindow ( true ) ;
	}
	if ( pItem->TestStatus ( 0x40 ) )
		m_ImgSuspicious.EnableWindow ( true ) ;
	m_ImgType.SetCurFrame ( pItem->GetGem1 () - 1 ) ;
	char szText[256] = "" ;
	m_StaName.SetWindowText ( pItem->GetMonsterName () ) ;
	DWORD dwIdent = pItem->GetData2AC () ;
	sprintf ( szText, "%d", dwIdent ) ;
	if ( dwIdent == 0 )
		sprintf ( szText, "%s", GameDataSetQuery()->GetStr ( 140028 ) ) ;
	m_StaIdent.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C4 () ) ;
	m_StaInitLife.SetWindowText ( szText ) ;
	sprintf ( szText, "%d/%d", pItem->GetData2B8 () / 100 % 100, pItem->GetData2B8 () % 100 ) ;
	m_StaInitAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d/%d", pItem->GetData2BC () / 100 % 100, pItem->GetData2BC () % 100 ) ;
	m_StaInitMagicAtk.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C0 () / 100 % 100 ) ;
	m_StaInitDef.SetWindowText ( szText ) ;
	sprintf ( szText, "%d", pItem->GetData2C0 () % 100 ) ;
	m_StaInitMagicDef.SetWindowText ( szText ) ;
	m_btDescribe = 0 ;
	int nLoyalty = pItem->GetAmount () ;
	m_ImgMood.InsertImage ( "Mood" ) ;
	int nFrame = 0 ;
	if ( nLoyalty < 50 )
		m_btDescribe = 1 ;
	else if ( nLoyalty < 80 )
	{
		m_btDescribe = 1 ;
		nFrame = 1 ;
	}
	else if ( nLoyalty < 100 )
	{
		m_btDescribe = 5 ;
		nFrame = 2 ;
	}
	else
	{
		m_btDescribe = 5 ;
		nFrame = 3 ;
		if ( nLoyalty >= 120 )
			nFrame = 4 ;
	}
	m_ImgMood.SetCurFrame ( nFrame ) ;
	if ( ( (CDlgMonster*)CDlgMonsterDetail::GetParent () )->CanEvolve ( m_nMonster ) )
		m_btDescribe = 3 ;
	char szType[64] ;
	sprintf ( szType, "%u", pItem->GetTypeID () ) ;
	int nLastDigit = atoi ( &szType[strlen ( szType ) - 1] ) ;
	if ( m_btDescribe == 3 && nLastDigit == 1 )
		m_btDescribe = 4 ;
	if ( pItem->IsMonsterDie () )
		m_btDescribe = 2 ;
	_itoa ( pItem->GetAmountLimit (), szText, 10 ) ;
	m_StaLevel.SetWindowText ( szText ) ;
	ItemTypeInfo infoType ;
	if ( CItem::s_ItemData.GetItemTypeInfo ( pItem->GetTypeID (), infoType ) )
	{
		if ( infoType.ucRequiredLevel == 0 )
			strcpy ( szText, GameDataSetQuery()->GetStr ( 10075 ) ) ;
		else
			_itoa ( infoType.ucRequiredLevel, szText, 31 ) ;
		m_StaCommand.SetWindowText ( szText ) ;
	}
	__int64 i64Next = g_objHero.GetNextLevelExp ( pItem->QueryEudemonInfo () ? pItem->QueryEudemonInfo ()->m_dwData31C : 1, pItem->GetAmountLimit () ) ;
	if ( i64Next == 0 )
		strcpy ( szText, GameDataSetQuery()->GetStr ( 100168 ) ) ;
	else
	{
		__int64 i64Exp = 0 ;
		if ( pItem->QueryEudemonInfo () )
			i64Exp = ( (__int64)pItem->QueryEudemonInfo ()->m_dwData34 << 32 ) | pItem->QueryEudemonInfo ()->m_dwData30 ;
		sprintf ( szText, "%0.2f%%", (double)Int64MulDiv ( i64Exp, i64Next, 100000 ) * 0.001 ) ;
		m_PrgExp.ResetValue ( 0, 100 ) ;
	}
	m_StaExp.SetWindowText ( szText ) ;
	sprintf ( szText, "%d/%d", pItem->GetWarGhostExp (), pItem->GetOriginalAmountLimit () ) ;
	m_StaLife.SetWindowText ( szText ) ;
	m_StaQuality.SetWindowText ( pItem->GetRankName () ) ;
	sprintf ( szText, "%d/%d", pItem->GetMinAttack (), pItem->GetMaxAttack () ) ;
	m_StaAttack.SetWindowText ( szText ) ;
	_itoa ( pItem->GetDefense (), szText, 10 ) ;
	m_StaDefence.SetWindowText ( szText ) ;
	sprintf ( szText, "%d/%d", pItem->GetMagicAttackModify (), pItem->GetMaxMagicAttack () ) ;
	m_StaMagicAtk.SetWindowText ( szText ) ;
	_itoa ( pItem->GetTypeMagicDefence (), szText, 10 ) ;
	m_StaMagicDef.SetWindowText ( szText ) ;
	_itoa ( pItem->GetTypeLuck (), szText, 10 ) ;
	m_StaLuck.SetWindowText ( szText ) ;
	int nRebirthAdd = pItem->QueryEudemonInfo () ? (int)pItem->QueryEudemonInfo ()->m_dwData14 : 0 ;
	if ( nRebirthAdd > 0 )
		sprintf ( szText, GameDataSetQuery()->GetStr ( 160729 ), pItem->GetData274 (), RoleDataQueryEx()->GetMergeInfo ( pItem->GetTypeID () ), nRebirthAdd ) ;
	else
		sprintf ( szText, "%u/%u", pItem->GetData274 (), RoleDataQueryEx()->GetMergeInfo ( pItem->GetTypeID () ) ) ;
	m_StaRebirth.SetWindowText ( szText ) ;
	CDlgMonsterDetail::SetRefineButton ( pItem ) ;
	char szDesc[255] = "" ;
	pItem->GetPetDescribe ( m_btDescribe, szDesc ) ;
	char szLine[255] = "" ;
	int nLen = 0 ;
	for ( int nPos = 0; ; nPos++ )
	{
		if ( szDesc[nPos] == '\\' && szDesc[nPos + 1] == 'b' )
		{
			szLine[nLen] = 0 ;
			m_setDesc.Add ( CString ( szLine ) ) ;
			nLen = 0 ;
			nPos++ ;
			continue ;
		}
		if ( szDesc[nPos] == 0 || nPos + 1 > 255 )
			break ;
		szLine[nLen++] = szDesc[nPos] ;
	}
	szLine[nLen] = 0 ;
	m_setDesc.Add ( CString ( szLine ) ) ;
	m_EffectRefine.Clear () ;
}

BOOL CDlgMonsterDetail::PreTranslateMessage(MSG* pMsg)
{
	switch ( pMsg->message )
	{
	case WM_LBUTTONDOWN:
		{
			CRect rect ;
			CPoint point ;
			m_BtnTurnL.GetWindowRect ( rect ) ;
			::GetCursorPos ( &point ) ;
			if ( rect.PtInRect ( point ) )
				m_nTurn = 1 ;
			else
			{
				m_BtnTurnR.GetWindowRect ( rect ) ;
				if ( rect.PtInRect ( point ) )
					m_nTurn = 2 ;
			}
			m_StaHeadBg.GetWindowRect ( rect ) ;
			if ( rect.PtInRect ( point ) )
			{
				CItem* pItem = g_objHero.GetListItem ( m_nMonster, m_nListType ) ;
				if ( pItem != NULL )
				{
					CWnd* pParent = CDlgMonsterDetail::GetParent () ;
					::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, DTL_MSG_SELECT, pItem->GetID () ) ;
				}
			}
			m_ImgLocked.GetWindowRect ( rect ) ;
			if ( m_ImgLocked.IsWindowEnabled () && rect.PtInRect ( point ) )
			{
				CItem* pItem = g_objHero.GetListItem ( m_nMonster, m_nListType ) ;
				if ( pItem != NULL )
				{
					CWnd* pParent = CDlgMonsterDetail::GetParent () ;
					::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, DTL_MSG_BOUND, pItem->GetID () ) ;
				}
			}
		}
		break ;
	case WM_LBUTTONUP:
		m_nTurn = 0 ;
		return CMyDialog::PreTranslateMessage(pMsg);
	}
	return CMyDialog::PreTranslateMessage(pMsg);
}

void CDlgMonsterDetail::OnBtnRename()
{
	::SendMessage ( CDlgMonsterDetail::GetParent ()->m_hWnd, WM_MY_MESSAGE + 1, 0, 0 ) ;
}

void CDlgMonsterDetail::OnBtnTurnR()
{
}

void CDlgMonsterDetail::OnBtnTurnL()
{
}

void CDlgMonsterDetail::OnImgCrown()
{
	CDlgMonster* pParent = (CDlgMonster*)CDlgMonsterDetail::GetParent () ;
	if ( pParent == NULL )
		return ;
	CItem* pMonster = g_objHero.GetListItem ( pParent->m_iCurMonster, m_nListType ) ;
	if ( pMonster == NULL )
		return ;
	g_objHero.SendAction2624 ( pMonster->GetID () ) ;
}

void CDlgMonsterDetail::OnBtnRegister()
{
	CDlgMonster* pParent = (CDlgMonster*)CDlgMonsterDetail::GetParent () ;
	if ( pParent == NULL )
		return ;
	pParent->RegisterMonster ( pParent->m_iCurMonster ) ;
}

void CDlgMonsterDetail::OnBtnRefine()
{
	if ( m_nListType != 0 )
		return ;
	CItem* pItem = g_objHero.GetListItem ( m_nMonster, 0 ) ;
	if ( pItem == NULL )
		return ;
	CWnd* pParent = CDlgMonsterDetail::GetParent () ;
	::PostMessage ( pParent->m_hWnd, WM_MY_MESSAGE, DTL_MSG_REFINE, pItem->GetID () ) ;
}

void CDlgMonsterDetail::ShowRefineTip(int x, int y, CItem* pItem, int nMode)
{
	if ( pItem == NULL )
		return ;
	int nHeight = 100 ;
	int nPosX = x ;
	switch ( nMode )
	{
	case 0:
		break ;
	case 1:
		nPosX -= 250 ;
		break ;
	}
	int nPosY = y ;
	int nLevel = pItem->Level0B4 ( pItem->GetData0B4 () ) ;
	std::string strText = "" ;
	if ( pItem->IsType9899 () )
		strText = GameDataSetQuery()->GetStr ( 127760 ) ;
	else
		strText = GameDataSetQuery()->GetStr ( 127759 ) ;
	std::vector<std::string> setLine ;
	::SplitText ( strText, setLine ) ;
	int nLines = 0 ;
	switch ( nLevel )
	{
	case 0:
		nLines = setLine.size () * 15 + 35 ;
		break ;
	case 1:
	case 2:
	case 3:
		nLines = setLine.size () * 15 + 65 ;
		break ;
	}
	if ( (int)pItem->GetData0B4 () >= 1000 || pItem->TestRankLevel () )
		nLines += 15 ;
	if ( nLines > 100 )
		nHeight = nLines ;
	if ( nMode == 0 )
	{
		if ( nPosX + 250 > CMyBitmap::GetScreenWidth () )
			nPosX = CMyBitmap::GetScreenWidth () - 250 ;
	}
	else if ( nMode == 1 )
	{
		if ( nPosX < 0 )
			nPosX = x ;
	}
	if ( nHeight + y > CMyBitmap::GetScreenHeight () )
		nPosY = CMyBitmap::GetScreenHeight () - nHeight ;
	IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE, 30*1000 ) ;
	if ( pAni != NULL )
	{
		CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
		if ( pFrame != NULL )
		{
			CRect rcSrc ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
			pAni->ShowEx ( 0, nPosX, nPosY, rcSrc, 250, nHeight ) ;
		}
	}
	char szEffect[256] = { 0 } ;
	pItem->GetPetLevelText ( 0x40, szEffect ) ;
	if ( !m_EffectRefine.TestEffect ( szEffect ) )
	{
		m_EffectRefine.Clear () ;
		m_EffectRefine.Add ( szEffect, 0, 0, 0, 0 ) ;
	}
	int nWorldX, nWorldY ;
	g_objGameMap.Screen2World ( nPosX + 10, nPosY + 10, nWorldX, nWorldY ) ;
	int nBgX, nBgY ;
	g_objGameMap.World2Bg ( nWorldX, nWorldY, nBgX, nBgY ) ;
	m_EffectRefine.Show ( nBgX, nBgY, NULL ) ;
	m_EffectRefine.Process () ;
	char szText[256] = { 0 } ;
	int nTextX = nPosX + 80 ;
	int nTextY = nPosY + 10 ;
	if ( nLevel == 0 )
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127786 ) ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, 0xff00, szText ) ;
		nTextY += 15 ;
	}
	else
	{
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127756 ), GameDataSetQuery()->GetStr ( 127750 + nLevel ) ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, 0xffffffff, szText ) ;
		nTextY += 15 ;
		sprintf ( szText, GameDataSetQuery()->GetStr ( 127757 ), pItem->GetData0B4 () ) ;
		CMyBitmap::ShowString ( nTextX, nTextY, 0xffffffff, szText ) ;
		nTextY += 15 ;
		int nRankLevel = pItem->GetRankLevel () ;
		if ( nRankLevel > 0 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127758 ), GameDataSetQuery()->GetStr ( 127750 + nRankLevel ) ) ;
			CMyBitmap::ShowString ( nTextX, nTextY, 0xffffffff, szText ) ;
			nTextY += 15 ;
		}
		if ( (int)pItem->GetData0B4 () >= 1000 )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127806 ) ) ;
			CMyBitmap::ShowString ( nTextX, nTextY, 0xff00, szText ) ;
			nTextY += 15 ;
		}
		else if ( pItem->TestRankLevel () )
		{
			sprintf ( szText, GameDataSetQuery()->GetStr ( 127805 ) ) ;
			CMyBitmap::ShowString ( nTextX, nTextY, 0xff00, szText ) ;
			nTextY += 15 ;
		}
	}
	for ( UINT i = 0; i < setLine.size (); i++ )
	{
		CMyBitmap::ShowString ( nTextX, nTextY, 0xffffffff, setLine[i].c_str () ) ;
		nTextY += 15 ;
	}
}

void CDlgMonsterDetail::SetRefineButton(CItem* pItem)
{
	if ( !m_bCreated )
		return ;
	if ( pItem == NULL )
		return ;
	if ( (int)pItem->GetData0B4 () > 0 || pItem->TestRankLevel () )
	{
		m_BtnRefine.EnableWindow ( true ) ;
		switch ( pItem->Level0B4 ( pItem->GetData0B4 () ) )
		{
		case 0:
			m_BtnRefine.ChangeImage ( ( char* )"PetNoBig16" ) ;
			break ;
		case 1:
			m_BtnRefine.ChangeImage ( ( char* )"PetInsideBig16" ) ;
			break ;
		case 2:
			m_BtnRefine.ChangeImage ( ( char* )"PetFormerBig16" ) ;
			break ;
		case 3:
			m_BtnRefine.ChangeImage ( ( char* )"PetGoldBig16" ) ;
			break ;
		}
	}
}
