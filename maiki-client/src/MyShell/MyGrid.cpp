#include "stdafx.h"
#include "MyShell.h"
#include "MyGrid.h"

#include "Hero.h"
#include "FeatureHub.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "BaseFunc.h"
#include "MyShellDlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
const int CHAR_WIDTH = 6 ;

const int	GRD_MSGDLG_GOODS	= 0x0B ;
const int	GRD_MSGDLG_HIDE		= 0x0C ;
const int	GRD_MSGDLG_POINT	= 0x0D ;
const int	GRD_MSGDLG_IMAGE	= 0x0F ;
const int	GRD_ICON_PICKUP		= 0x12 ;
const int	GRD_ICON_DROP		= 0x13 ;
const int	GRD_ICON_TRADE		= 0x14 ;
const int	GRD_ICON_USE		= 0x15 ;
const int	GRD_ICON_BUY		= 0x16 ;
const int	GRD_ICON_QUSE		= 0x17 ;
const int	GRD_ICON_ID			= 0x18 ;
const int	GRD_ICON_PNT		= 0x19 ;
const int	GRD_ITEM_INFO		= 0x110 ;
const int	GRD_ITEM_SELECT		= 0x111 ;
const int	GRD_ITEM_TYPE		= 0x112 ;
const int	GRD_ICON_SHOPBUY	= 0x1C4 ;
const int	GRD_ITEM_SHIFT		= 0x29C ;
const int	GRD_SHELL_ICONFIX	= 0x2AD ;

const BYTE	GRD_OWNER_MAIN			= 0x03 ;
const BYTE	GRD_OWNER_TASKGET		= 0x08 ;
const BYTE	GRD_OWNER_NPCBUY		= 0x14 ;
const BYTE	GRD_OWNER_MPCGOODS		= 0x15 ;
const BYTE	GRD_OWNER_TRADENPC		= 0x17 ;
const BYTE	GRD_OWNER_TRADEMPC		= 0x18 ;
const BYTE	GRD_OWNER_DEPOT			= 0x19 ;
const BYTE	GRD_OWNER_ACT			= 0x1C ;
const BYTE	GRD_OWNER_XP			= 0x2F ;
const BYTE	GRD_OWNER_ALL			= 0x3A ;
const BYTE	GRD_OWNER_MONSTEREGG	= 0x3B ;
const BYTE	GRD_OWNER_MONSTERSKILL	= 0x42 ;
const BYTE	GRD_OWNER_3D			= 0x3E ;
const BYTE	GRD_OWNER_3E			= 0x3F ;
const BYTE	GRD_OWNER_42			= 0x43 ;
const BYTE	GRD_OWNER_43			= 0x44 ;
const BYTE	GRD_OWNER_47			= 0x48 ;
const BYTE	GRD_OWNER_4C			= 0x4D ;
const BYTE	GRD_OWNER_4F			= 0x50 ;
const BYTE	GRD_OWNER_50			= 0x51 ;
const BYTE	GRD_OWNER_51			= 0x52 ;
const BYTE	GRD_OWNER_69			= 0x6A ;
const BYTE	GRD_OWNER_80			= 0x80 ;
const BYTE	GRD_OWNER_89			= 0x89 ;
const BYTE	GRD_OWNER_8A			= 0x8A ;
const BYTE	GRD_OWNER_8B			= 0x8B ;
const BYTE	GRD_OWNER_8C			= 0x8C ;
const BYTE	GRD_OWNER_ED			= 0xED ;
const BYTE	GRD_OWNER_EE			= 0xEE ;
const BYTE	GRD_OWNER_EF			= 0xEF ;
const BYTE	GRD_OWNER_SHOPTYPE		= 0x9C ;
const BYTE	GRD_OWNER_D3			= 0xD3 ;

const OBJID	GRD_EXPBALL_TYPE	= 500001 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

CMyGrid::CMyGrid()
{
	m_GriPar.m_IntPoint = CPoint ( 0, 0 ) ;
	m_GriPar.m_Point = CPoint ( 0, 0 ) ;
	m_GriPar.m_btGridLine = 0 ;
	m_GriPar.m_btGridRow = 0 ;
	m_GriPar.m_iGridSpacex = 0 ;
	m_GriPar.m_iGridSpacey = 0 ;
	m_GriPar.m_btGridHeight = 0 ;
	m_GriPar.m_btGridWidth = 0 ;
	m_GriPar.m_PickUpMousePoint.x = 0 ;
	m_GriPar.m_PickUpMousePoint.y = 0 ;
	m_GriPar.m_PickUpIconLandR = CPoint ( 0, 0 ) ;
	m_GriPar.m_bMouseMove = false ;
	m_GriPar.m_MouseMoveIconLandR = CPoint ( 0, 0 ) ;
	m_GriPar.m_btOwnerID = 0 ;
	m_GriPar.m_InsetLandR = CPoint ( 0, 0 ) ;
	m_GriPar.m_PickUpIconTypeID = 0 ;
	m_GriPar.m_btPickUpIconType = 0 ;
	m_GriPar.m_dwPickUpIconIndex = 0 ;
	m_GriPar.m_PickUpIconRealID = 0 ;
	m_GriPar.m_btPickUpIconActType = 0 ;
	m_GriPar.m_dwMouseMoveIconIndex = 0 ;
	m_GriPar.m_dwMouseMoveIconTypeID = 0 ;
	m_GriPar.m_nGridAbleNum = 0 ;
	m_GriPar.m_bEnable = false ;
	m_GriPar.m_bPickEnable = false ;
	m_GriPar.m_ClientRect = CRect ( 0, 0, 0, 0 ) ;
	this->ClearCoolDown () ;
	m_GriPar.m_DepotOffset = CPoint ( 0, 0 ) ;
	m_GriPar.m_bScale = false ;
	m_GriPar.m_nShowType = 0 ;
	m_GriPar.m_bShow = true ;
	m_GriPar.m_nAble50 = 0 ;
	m_GriPar.m_btShowFrame = 0 ;
	m_GriPar.m_nAble3D = 0 ;
	m_GriPar.m_nAble3E = 0 ;
	m_GriPar.m_bWndSize = false ;
}

CMyGrid::~CMyGrid()
{
}


BEGIN_MESSAGE_MAP(CMyGrid, CButton)
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_MOVE()
END_MESSAGE_MAP()

void CMyGrid::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BOOL CMyGrid::Init(int xPos, int yPos, BYTE btLine, BYTE btRow, BYTE btOwnerID)
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;

	CRect rect ;
	CMyGrid::GetWindowRect ( rect ) ;
	m_GriPar.m_IntPoint.x = rect.left - xPos ;
	m_GriPar.m_IntPoint.y = rect.top - yPos ;
	m_GriPar.m_ClientRect.right = ( rect.right - rect.left ) ;
	m_GriPar.m_ClientRect.bottom = ( rect.bottom - rect.top ) ;

	m_GriPar.m_iGridSpacex = 1;
	m_GriPar.m_iGridSpacey = 1;
	m_GriPar.m_btGridLine = btLine ;
	m_GriPar.m_btGridRow = btRow ;
	m_GriPar.m_btOwnerID = btOwnerID ;
	m_GriPar.m_wMiniSize = 0x32 ;
	m_GriPar.m_btGridWidth = ( rect.Width () - (btRow - 1) *m_GriPar.m_iGridSpacex) / btRow ;
	m_GriPar.m_btGridHeight = ( rect.Height () - (btLine - 1)*m_GriPar.m_iGridSpacey ) / btLine ;

	for ( int i = 0; i < 128; i++ )
	{
		m_GriPar.m_bIconSelect[i] = false ;
		m_GriPar.m_bGridAble[i] = false ;
		m_GriPar.m_IconIndex[i] = 0;
		m_GriPar.m_IconTypeID[i]= 0;
		m_GriPar.m_IconRealID[i] = 0;
		m_GriPar.m_bIconEnable[i] = true ;
		m_GriPar.m_dwIconColor[i] = 0xca000000 ;
		m_GriPar.m_IconNum[i] = 0 ;
		m_GriPar.m_btIconType[i] = 0 ;
		m_GriPar.m_dwCoolTime[i] = 0 ;
		m_GriPar.m_dwCoolStart[i] = 0 ;
		m_GriPar.m_objCoolEffect[i].Clear () ;
	}

	m_GriPar.m_dwMouseMoveIconTypeID = 0 ;
	m_GriPar.m_bEnable = true;
	m_GriPar.m_bPickEnable = true;
	m_GriPar.m_bScale = true;
	m_GriPar.m_MouseMoveIconLandR = CPoint ( 0, 0 ) ;
	return true ;
}

void CMyGrid::ClearCoolDown()
{
	for ( int i = 0; i < 128; i++ )
	{
		m_GriPar.m_dwCoolTime[i] = 0 ;
		m_GriPar.m_dwCoolStart[i] = 0 ;
		m_GriPar.m_objCoolEffect[i].Clear () ;
	}
}

void CMyGrid::Show(int x, int y)
{
	if ( !m_GriPar.m_bShow )
		return ;
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		char strTitle[256] ;
		memset ( strTitle, 0, sizeof ( strTitle ) ) ;
		strcpy ( strTitle, "Grid=[NULL]" ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = strTitle ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_GriPar.m_Point = CPoint ( m_GriPar.m_IntPoint.x + x, m_GriPar.m_IntPoint.y + y ) ;
	int index ;
	int nRowLeft ;
	int nLineLeft ;

	for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
		for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
		{

			index = ( i - 1 ) * m_GriPar.m_btGridRow + j ;
			nRowLeft = ( j - 1 ) * ( m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex ) ;
			nLineLeft = ( i - 1 ) * ( m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey ) ;

			if ( m_GriPar.m_nShowType == 1 || m_GriPar.m_nShowType == 3 )
			{
				CString strBack = "PublicSash32" ;
				if ( m_GriPar.m_nShowType == 3 )
					strBack = "PublicSash32-vip" ;
				IAni* pBackAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, ( LPCSTR )strBack, EXIGENCE_IMMEDIATE ) ;
				if ( pBackAni != NULL && ( m_GriPar.m_btOwnerID != GRD_OWNER_69 || GetGridAble ( CPoint ( j, i ) ) ) )
					pBackAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
			}
			else if ( m_GriPar.m_nShowType == 2 )
			{
				IAni* pBackAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSash50", EXIGENCE_IMMEDIATE ) ;
				if ( pBackAni != NULL )
					pBackAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
			}
			else if ( m_GriPar.m_nShowType == 4 )
			{
				IAni* pBackAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PublicSash50-vip", EXIGENCE_IMMEDIATE ) ;
				if ( pBackAni != NULL )
					pBackAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
			}
			if ( index > m_GriPar.m_nAble3D && m_GriPar.m_btOwnerID == GRD_OWNER_3D )
			{
				IAni* pGloomAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetGloom", EXIGENCE_IMMEDIATE ) ;
				if ( pGloomAni != NULL )
					pGloomAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
				continue ;
			}
			if ( index > m_GriPar.m_nAble50 && m_GriPar.m_btOwnerID == GRD_OWNER_50 )
			{
				CMyBitmap::ShowBlock ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft,
									   m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth,
									   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight, 0x5fffffff ) ;
				continue ;
			}
			if ( ( index > m_GriPar.m_nAble3E && m_GriPar.m_btOwnerID == GRD_OWNER_3E )
				 || ( index > m_GriPar.m_nAble3E && m_GriPar.m_btOwnerID == GRD_OWNER_80 ) )
			{
				IAni* pGloomAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "PetGloom", EXIGENCE_IMMEDIATE ) ;
				if ( pGloomAni != NULL )
					pGloomAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
				continue ;
			}

			if ( m_GriPar.m_bMouseMove && m_GriPar.m_MouseMoveIconLandR.x == j && m_GriPar.m_MouseMoveIconLandR.y == i )
			{
				BYTE btOwner = m_GriPar.m_btOwnerID ;
				if ( btOwner != GRD_OWNER_MAIN && btOwner != GRD_OWNER_51 && btOwner != GRD_OWNER_NPCBUY && btOwner != GRD_OWNER_89
					 && btOwner != GRD_OWNER_8A && btOwner != GRD_OWNER_8B && btOwner != GRD_OWNER_8C && btOwner != GRD_OWNER_MPCGOODS
					 && btOwner != GRD_OWNER_DEPOT && btOwner != GRD_OWNER_3E && btOwner != GRD_OWNER_80 && btOwner != GRD_OWNER_69
					 && btOwner != GRD_OWNER_MONSTEREGG && btOwner != GRD_OWNER_3D && btOwner != GRD_OWNER_SHOPTYPE )
				{
					IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Image2", EXIGENCE_IMMEDIATE ) ;
					if ( ShowAni != NULL )
					{
						RECT rect = { 0, 0, 32, 32 } ;
						ShowAni->ShowEx( 0,
							m_GriPar.m_Point.x + nRowLeft,
							m_GriPar.m_Point.y + nLineLeft,
							&rect,
							m_GriPar.m_btGridWidth,
							m_GriPar.m_btGridHeight ) ;

					}
				}
				if (!GetGridAble(CPoint(j,i)))
				{
					char strInfo[256]="";
					int  nPosY = 0;
					switch(m_GriPar.m_btOwnerID)
					{
					case GRD_OWNER_MONSTEREGG:
						nPosY = -12;
						break;
					case GRD_OWNER_MONSTERSKILL:
						sprintf(strInfo,GameDataSetQuery()->GetStr(10312));
						break;
					default:
						break;
					}
					CMySize FontSize;
					CMyBitmap::GetFontSize(FontSize);


					if (strlen(strInfo) > 0)
					{
						IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
						if ( pBack != NULL )
						{
							CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
							if ( pFrame != NULL )
							{
								CRect rect ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
								pBack->ShowEx ( 0, m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - strlen(strInfo)*CHAR_WIDTH - 5,
												m_GriPar.m_Point.y + nLineLeft + nPosY - 1 - 15,
												&rect,
												strlen(strInfo)*CHAR_WIDTH + 10,
												FontSize.iHeight + 1 + 10, 0, 0 ) ;
							}
						}
						else
						{
							RoleDataQuery()->ShowInfoBack( m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - strlen(strInfo)*CHAR_WIDTH - 5,
							m_GriPar.m_Point.y + nLineLeft + nPosY -1 - 15,
							strlen(strInfo)*CHAR_WIDTH + 10,
							FontSize.iHeight + 1 + 10) ;
						}

						CMyBitmap::ShowString(m_GriPar.m_Point.x + m_GriPar.m_btGridWidth - strlen(strInfo)*CHAR_WIDTH + nRowLeft,
							m_GriPar.m_Point.y + nLineLeft + nPosY - 10,
						0xffffff,strInfo);
					}
				}
			}

			if ( GetGridAble ( CPoint ( j, i ) ) )
			{
				{
					ItemEffectInfo* pInfo = RoleDataQuery()->GetItemEffectInfo(m_GriPar.m_IconTypeID[index - 1]);
					CMyPos pPosWorld,pPosBg;
					g_objGameMap.Screen2World(m_GriPar.m_Point.x + nRowLeft,
										m_GriPar.m_Point.y + nLineLeft, pPosWorld.x, pPosWorld.y);
					g_objGameMap.World2Bg(pPosWorld.x, pPosWorld.y, pPosBg.x, pPosBg.y );
					int nRand = ::RandGet(30) ;
					if(pInfo)
					{
						if(_stricmp(pInfo->strEffect2.c_str(), "NULL") != 0)
						{
							if(!m_GriPar.m_objEffect[index - 1].TestEffect((char*)pInfo->strEffect2.c_str()) && nRand == 1)
							{
								m_GriPar.m_objEffect[index - 1].Add((char*)pInfo->strEffect2.c_str());
								m_GriPar.m_objEffect[index - 1].EverPlay();
							}

							m_GriPar.m_objEffect[index - 1].Process();
							m_GriPar.m_objEffect[index - 1].Show(pPosBg.x, pPosBg.y, pInfo->strEffect2.c_str());
						}
						if(_stricmp(pInfo->strEffect3.c_str(), "NULL") != 0)
						{
							if(!m_GriPar.m_objEffect[index - 1].TestEffect((char*)pInfo->strEffect3.c_str()) && nRand == 1)
							{
								m_GriPar.m_objEffect[index - 1].Add((char*)pInfo->strEffect3.c_str());
								m_GriPar.m_objEffect[index - 1].EverPlay();
							}
							m_GriPar.m_objEffect[index - 1].Show(pPosBg.x, pPosBg.y, pInfo->strEffect3.c_str());
						}
					}
				}
				switch ( m_GriPar.m_btIconType[index - 1] )
				{
				case ICON_TYPE_TASKITEM:
					if(m_GriPar.m_IconTypeID[index-1])
					{
						ShowTypeItem(m_GriPar.m_IconTypeID[index-1],
							m_GriPar.m_Point.x + nRowLeft,
							m_GriPar.m_Point.y + nLineLeft );
					}
					break;
				case ICON_TYPE_ITEM:
					{
						CItem* pItem = g_objHero.GetItem ( m_GriPar.m_IconRealID[index - 1] ) ;
						if ( pItem != NULL )
						{
							if ( pItem->IsExpball () )
							{
								pItem->ShowExpBall ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
								break ;
							}
							if ( pItem->IsPlantEudSminar () )
							{
								pItem->ShowSeminar ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
								break ;
							}
							pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft,
													 m_GriPar.m_Point.y + nLineLeft ,m_GriPar.m_bScale, -1, m_GriPar.m_wMiniSize ) ;

							if (( pItem->GetTypeID() == _ARROW || pItem->GetTypeID() == _DART || pItem->GetSort() == ITEMSORT_EXPEND
								  || ( pItem->GetSort() == 13 && pItem->GetSubType() / 10000 == 1 ) )
								&& pItem->GetPackageType() != PACKAGE_EGG
								&& pItem->GetAmount() > 1 && pItem->GetAmountLimit() > 1 )
							{
								char strNum[32] ;
								itoa( pItem->GetAmount(), strNum, 10 ) ;
								CMyBitmap::ShowString( m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - CHAR_WIDTH * strlen( strNum ),
													   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight - 11,
													   0xffffffff,
													   strNum ) ;
							}
						}
					}
					break ;
				case ICON_TYPE_QUSE:
					{
						int nAmount = g_objHero.GetItemAmount();
						for(int k = 0; k < nAmount; k ++)
						{
							CItem* pMyItem = g_objHero.GetItemByIndex(k);
							if(pMyItem && pMyItem->GetTypeID() == m_GriPar.m_IconTypeID[index - 1])
							{
								pMyItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft  ,
													   m_GriPar.m_Point.y + nLineLeft );
								char strNum[8] ;
								itoa( m_GriPar.m_IconNum[index - 1], strNum, 10 ) ;
								CMyBitmap::ShowString( m_GriPar.m_Point.x + nRowLeft,
													   m_GriPar.m_Point.y + nLineLeft,
													   0xffffffff,
													   strNum ) ;
								break;
							}
						}
					}
					break;
				case ICON_TYPE_SKILL:
					{
						char strName[32] ;
						sprintf( strName, "MagicSkillType%d", m_GriPar.m_IconTypeID[index - 1] ) ;
						IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strMagicAni,
																	  strName,
																	  EXIGENCE_IMMEDIATE ) ;
						RECT rect = { 0, 0, 50, 50 } ;
						if ( ShowAni != NULL )
						{
							ShowAni->ShowEx( 0,
											 m_GriPar.m_Point.x + nRowLeft ,
										     m_GriPar.m_Point.y + nLineLeft ,
											 &rect,
											 42,
											 42 ) ;
						}
						if ( !m_GriPar.m_bIconEnable[index - 1] )
							CMyBitmap::ShowBlock ( m_GriPar.m_Point.x + nRowLeft + 1, m_GriPar.m_Point.y + nLineLeft + 1,
												   m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - 1,
												   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight - 1, 0xac000000 ) ;
						CMyPos posWorld, posBg ;
						g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, posWorld.x, posWorld.y ) ;
						g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
						m_GriPar.m_objEffect[index - 1].Process () ;
						m_GriPar.m_objEffect[index - 1].Show ( posBg.x, posBg.y, NULL ) ;
					}
					break ;
				case ICON_TYPE_LIFESKILL:
					{
						char strName[32] ;
						sprintf( strName, "%d", m_GriPar.m_IconTypeID[index - 1] ) ;
						IAni* ShowAni = RoleDataQuery()->GetLifeSkillIcon ( strName, EXIGENCE_NORMAL ) ;
						RECT rect = { 0, 0, 50, 50 } ;
						if ( ShowAni != NULL )
						{
							ShowAni->ShowEx( 0,
											 m_GriPar.m_Point.x + nRowLeft ,
										     m_GriPar.m_Point.y + nLineLeft ,
											 &rect,
											 42,
											 42 ) ;
						}
						if ( !m_GriPar.m_bIconEnable[index - 1] )
							CMyBitmap::ShowBlock ( m_GriPar.m_Point.x + nRowLeft + 1, m_GriPar.m_Point.y + nLineLeft + 1,
												   m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - 1,
												   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight - 1, 0xac000000 ) ;
						CMyPos posWorld, posBg ;
						g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, posWorld.x, posWorld.y ) ;
						g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
						m_GriPar.m_objEffect[index - 1].Process () ;
						m_GriPar.m_objEffect[index - 1].Show ( posBg.x, posBg.y, NULL ) ;
					}
					break ;
				case ICON_TYPE_SHOP:
					{
						CItem *pItem = g_objShop.GetItemByTypeID( m_GriPar.m_IconTypeID[index - 1] ) ;
						if ( pItem != NULL )
						{
							if ( m_GriPar.m_bWndSize )
							{
								CRect rectWnd ;
								::GetWindowRect ( m_hWnd, rectWnd ) ;
								pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, false,
													 rectWnd.right - rectWnd.left ) ;
							}
							else
							{
								pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, m_GriPar.m_bScale,
													 m_GriPar.m_btOwnerID == GRD_OWNER_SHOPTYPE ? m_GriPar.m_btGridWidth : -1 ) ;
							}
							if (( pItem->GetTypeID() == _ARROW || pItem->GetTypeID() == _DART || pItem->GetSort() == ITEMSORT_EXPEND
								  || ( pItem->GetSort() == 13 && pItem->GetSubType() / 10000 == 1 ) )
								&& pItem->GetPackageType() != PACKAGE_EGG
								&& pItem->GetAmount() > 1 && pItem->GetAmountLimit() > 1 )
							{
								char strNum[32] ;
								itoa( pItem->GetAmount(), strNum, 10 ) ;
								CMyBitmap::ShowString( m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - CHAR_WIDTH * strlen( strNum ),
													   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight - 11,
													   0xffffffff,
													   strNum ) ;
							}
							CMyPos posWorld, posBg ;
							g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, posWorld.x, posWorld.y ) ;
							g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
							m_GriPar.m_objEffect[index - 1].Process () ;
							m_GriPar.m_objEffect[index - 1].Show ( posBg.x, posBg.y, NULL ) ;
						}
					}
					break ;
				case ICON_TYPE_DEPOT:
					{
						CItem *pItem = g_objHero.GetPackageItemByIndex( m_GriPar.m_IconIndex[index - 1] ) ;
						if ( pItem == NULL )
							pItem = g_objHero.GetItem(m_GriPar.m_IconRealID[index - 1]);
						if ( pItem != NULL )
						{
							if ( pItem->IsExpball () )
								pItem->ShowExpBall ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
							else if ( pItem->IsPlantEudSminar () )
								pItem->ShowSeminar ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
							else
								pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_DepotOffset.x,
													 m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_DepotOffset.y, m_GriPar.m_bScale, -1 ) ;
						}
					}
					break ;
				case ICON_TYPE_TRADE:
					{
						CItem *pItem = NULL ;
						if ( m_GriPar.m_btOwnerID == GRD_OWNER_TRADEMPC )
						{
							pItem = g_objHero.GetHeroTradeItemByIndex( m_GriPar.m_IconIndex[index - 1] ) ;
						}
						else if ( m_GriPar.m_btOwnerID == GRD_OWNER_TRADENPC )
						{
							pItem = g_objHero.GetPlayerTradeItemByIndex( m_GriPar.m_IconIndex[index - 1] ) ;
						}

						if ( pItem != NULL )
						{
							if ( pItem->IsExpball () )
								pItem->ShowExpBall ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
							else if ( pItem->IsPlantEudSminar () )
								pItem->ShowSeminar ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 32, 32 ) ;
							else
								pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft ,
														 m_GriPar.m_Point.y + nLineLeft ,m_GriPar.m_bScale, -1 ) ;
						}
					}
					break ;
				case ICON_TYPE_PACKAGE2:
					{
						CItem *pItem = g_objHero.GetPackage2ItemByIndex( m_GriPar.m_IconIndex[index - 1] ) ;
						if ( pItem != NULL )
						{
							pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, m_GriPar.m_bScale, -1 ) ;
						}
						else
						{
							pItem = g_objHero.GetItem(m_GriPar.m_IconRealID[index - 1]);
							if ( pItem != NULL )
								pItem->ShowMiniItem( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, m_GriPar.m_bScale, -1 ) ;
						}
					}
					break ;
				case ICON_TYPE_PETTANTLE:
					{
						IAni* pIconAni = RoleDataQuery()->GetPetTantleIcon ( m_GriPar.m_IconTypeID[index - 1], EXIGENCE_NORMAL ) ;
						if ( pIconAni != NULL )
							pIconAni->Show ( 0, m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, 0, 0 ) ;
						if ( !m_GriPar.m_bIconEnable[index - 1] )
							CMyBitmap::ShowBlock ( m_GriPar.m_Point.x + nRowLeft + 1, m_GriPar.m_Point.y + nLineLeft + 1,
												   m_GriPar.m_Point.x + nRowLeft + m_GriPar.m_btGridWidth - 1,
												   m_GriPar.m_Point.y + nLineLeft + m_GriPar.m_btGridHeight - 1, m_GriPar.m_dwIconColor[index - 1] ) ;
						CMyPos posWorld, posBg ;
						g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nRowLeft, m_GriPar.m_Point.y + nLineLeft, posWorld.x, posWorld.y ) ;
						g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
						m_GriPar.m_objEffect[index - 1].Process () ;
						m_GriPar.m_objEffect[index - 1].Show ( posBg.x, posBg.y, NULL ) ;
					}
					break ;
				case ICON_TYPE_SEIZED2:
				case ICON_TYPE_SEIZED1:
				case ICON_TYPE_SEIZED4:
				case ICON_TYPE_SEIZED3:
					{
						int nList = 3 ;
						switch ( m_GriPar.m_btIconType[index - 1] )
						{
						case ICON_TYPE_SEIZED2:	nList = 2 ;	break ;
						case ICON_TYPE_SEIZED1:	nList = 1 ;	break ;
						case ICON_TYPE_SEIZED4:	nList = 4 ;	break ;
						}
						FEATUREHUB_SEIZED* pRec = FeatureHubQuery()->GetSeized ( nList, (short)m_GriPar.m_IconIndex[index - 1] ) ;
						CRect rcGrid ;
						::GetWindowRect ( m_hWnd, &rcGrid ) ;
						if ( !pRec )
							break ;
						int nX = m_GriPar.m_Point.x + nRowLeft ;
						int nY = m_GriPar.m_Point.y + nLineLeft ;
						if ( pRec->nData28 == 0 )
						{
							if ( pRec->pItem )
								pRec->pItem->ShowMiniItem ( nX, nY, true, -1, 50 ) ;
						}
						else if ( pRec->nData28 == 1 )
							CItem::ShowControlAni ( nX, nY, "PK_CurrencyIco", true, -1, 50 ) ;
						else if ( pRec->nData28 == 2 )
							CItem::ShowControlAni ( nX, nY, "PK_RansomIco", true, -1, 50 ) ;
						CMyPos posWorld, posBg ;
						g_objGameMap.Screen2World ( nX, nY, posWorld.x, posWorld.y ) ;
						g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
						m_GriPar.m_objEffect[index - 1].Process () ;
						m_GriPar.m_objEffect[index - 1].Show ( posBg.x, posBg.y, NULL ) ;
					}
					break ;
				default:
					break ;
				}
			}
		}
	if ( m_GriPar.m_btShowFrame )
		CMyBitmap::ShowBlock ( m_GriPar.m_Point.x - 2, m_GriPar.m_Point.y - 2,
							   m_GriPar.m_Point.x + m_GriPar.m_ClientRect.right, m_GriPar.m_Point.y + m_GriPar.m_ClientRect.bottom, 0x5ff0f000 ) ;
	if ( m_GriPar.m_bMouseMove )
		MouseMoveTest ( ) ;

	if ( m_GriPar.m_btOwnerID == GRD_OWNER_51 )
	{
		for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
			for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
			{
				if ( GetGridAble ( CPoint ( j, i ) ) )
				{
					int nCell = ( i - 1 ) * m_GriPar.m_btGridRow + j ;
					if ( index < 1 || index > 128 )
						return ;
					int nCoolLeft = ( m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex ) * ( j - 1 ) ;
					int nCoolTop = ( m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey ) * ( i - 1 ) ;
					if ( m_GriPar.m_dwCoolTime[nCell - 1] != 0
						 && TimeGet () >= m_GriPar.m_dwCoolStart[nCell - 1] + m_GriPar.m_dwCoolTime[nCell - 1] )
					{
						m_GriPar.m_objCoolEffect[nCell - 1].Add ( "cooldowned" ) ;
						m_GriPar.m_dwCoolTime[nCell - 1] = 0 ;
					}
					CMyPos posWorld, posBg ;
					g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nCoolLeft, m_GriPar.m_Point.y + nCoolTop, posWorld.x, posWorld.y ) ;
					g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
					m_GriPar.m_objCoolEffect[nCell - 1].Process () ;
					m_GriPar.m_objCoolEffect[nCell - 1].Show ( posBg.x, posBg.y, NULL ) ;
				}
			}
	}

	BYTE btOwner = m_GriPar.m_btOwnerID ;
	if ( btOwner != GRD_OWNER_MAIN && btOwner != GRD_OWNER_51 && btOwner != GRD_OWNER_NPCBUY && btOwner != GRD_OWNER_89
		 && btOwner != GRD_OWNER_8A && btOwner != GRD_OWNER_8B && btOwner != GRD_OWNER_8C && btOwner != GRD_OWNER_MPCGOODS
		 && btOwner != GRD_OWNER_DEPOT && btOwner != GRD_OWNER_3E && btOwner != GRD_OWNER_80 && btOwner != GRD_OWNER_SHOPTYPE )
		return ;
	int nFocus = ( m_GriPar.m_MouseMoveIconLandR.y - 1 ) * m_GriPar.m_btGridRow + m_GriPar.m_MouseMoveIconLandR.x ;
	if ( nFocus < 1 || nFocus > 128 )
		return ;
	int nFocusLeft = ( m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex ) * ( m_GriPar.m_MouseMoveIconLandR.x - 1 ) ;
	int nFocusTop = ( m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey ) * ( m_GriPar.m_MouseMoveIconLandR.y - 1 ) ;
	char szFocus[30] = "" ;
	switch ( btOwner )
	{
	case GRD_OWNER_MAIN:
	case GRD_OWNER_51:
		strcpy ( szFocus, "MouseFocus03" ) ;
		break ;
	case GRD_OWNER_NPCBUY:
	case GRD_OWNER_89:
		strcpy ( szFocus, "MouseFocus02" ) ;
		break ;
	case GRD_OWNER_MPCGOODS:
		strcpy ( szFocus, "MouseFocus01" ) ;
		break ;
	case GRD_OWNER_DEPOT:
		strcpy ( szFocus, "MouseFocus07" ) ;
		break ;
	case GRD_OWNER_3E:
	case GRD_OWNER_80:
		strcpy ( szFocus, "MouseFocus06" ) ;
		break ;
	default:
		break ;
	}
	for ( int k = 0; k < 128; k++ )
	{
		if ( nFocus - 1 != k || !m_GriPar.m_bMouseMove )
			m_GriPar.m_objEffect[k].DeleteByName ( szFocus ) ;
	}
	if ( m_GriPar.m_bMouseMove )
	{
		if ( !m_GriPar.m_objEffect[nFocus - 1].TestEffect ( szFocus ) )
			m_GriPar.m_objEffect[nFocus - 1].Add ( szFocus ) ;
		CMyPos posWorld, posBg ;
		g_objGameMap.Screen2World ( m_GriPar.m_Point.x + nFocusLeft, m_GriPar.m_Point.y + nFocusTop, posWorld.x, posWorld.y ) ;
		g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
		m_GriPar.m_objEffect[nFocus - 1].Process () ;
		m_GriPar.m_objEffect[nFocus - 1].Show ( posBg.x, posBg.y, szFocus ) ;
	}
}

CPoint CMyGrid::GetLineAndRow(CPoint MousePoint)
{
	if ( MousePoint.x == -1000 )
		return CPoint ( m_GriPar.m_btGridLine, m_GriPar.m_btGridRow ) ;
	CPoint LandR ;
	for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
	{
		if ( MousePoint.y > i * m_GriPar.m_btGridHeight + (i - 1)*m_GriPar.m_iGridSpacey )
			continue ;
		else
		{
			LandR.y = i ;
			for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
			{
				if ( MousePoint.x > j * m_GriPar.m_btGridWidth +( j -1)*m_GriPar.m_iGridSpacex)
					continue ;
				else
					LandR.x = j ;
				return LandR ;
			}
		}
	}
	return LandR ;
}

void CMyGrid::OnLButtonDown(UINT nFlags, CPoint point)
{
	if ( !m_GriPar.m_bEnable )
		return ;
	if ( m_GriPar.m_btOwnerID == GRD_OWNER_SHOPTYPE )
		return ;
	if ( m_GriPar.m_btOwnerID == GRD_OWNER_EE || m_GriPar.m_btOwnerID == GRD_OWNER_EF || m_GriPar.m_btOwnerID == GRD_OWNER_ED )
		return ;
	CPoint LandR ;
	LandR = GetLineAndRow ( point ) ;
	BOOL IsAvailab = GetGridAble ( LandR ) ;
	if ( IsAvailab )
	{
		if ( m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM && m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS )
		{
			UINT nShellMode = gpDlgShell->m_uCmd ;
			if ( nShellMode == 0x21 || nShellMode == 0x22 )
			{
				::PostMessage ( gpDlgShell->m_hWnd, WM_MY_MESSAGE, GRD_SHELL_ICONFIX, 0 ) ;
				return ;
			}
		}
		if ( m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_SKILL && m_GriPar.m_btOwnerID == GRD_OWNER_50 )
		{
			m_GriPar.m_btPickUpIconType = m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] ;
			m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP, m_GriPar.m_btOwnerID ) ;
			return ;
		}
		if ( m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_PETTANTLE
			 && ( m_GriPar.m_btOwnerID == GRD_OWNER_4F || m_GriPar.m_btOwnerID == GRD_OWNER_3E
				  || m_GriPar.m_btOwnerID == GRD_OWNER_80
				  || m_GriPar.m_btOwnerID == GRD_OWNER_69 || m_GriPar.m_btOwnerID == GRD_OWNER_51 ) )
		{
			if ( g_bPickUp )
			{
				if ( m_GriPar.m_btOwnerID != GRD_OWNER_51 )
					return ;
				m_GriPar.m_InsetLandR = LandR ;
				CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_DROP, m_GriPar.m_btOwnerID ) ;
				return ;
			}
			if ( m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] == 0xff )
				return ;
			m_GriPar.m_btPickUpIconType = m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] ;
			m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ;
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP, m_GriPar.m_btOwnerID ) ;
			return ;
		}
		if ( m_GriPar.m_bPickEnable )
		{
			if ( ( ::GetKeyState ( VK_SHIFT ) & 0xff80 ) != 0 && m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM
				 && m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS )
			{
				CItem* pItem = g_objHero.GetItemByIndex ( GetMouseMoveIndex (), PACKAGE_BAG ) ;
				if ( pItem != NULL )
				{
					CWnd* pWnd = CMyGrid::GetParent ()->GetParent () ;
					pWnd->PostMessage ( WM_MY_MESSAGE, GRD_ITEM_SHIFT, pItem->GetID () ) ;
					return ;
				}
			}
			if ( g_bPickUp )
			{
				if ( m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM ||
						m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_SHOP ||
							m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_DEPOT ||
								m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_PACKAGE2 ||
									m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_QUSE )
				{
					if (m_GriPar.m_btOwnerID == GRD_OWNER_42 && m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM)
						return;
					{
						m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID[GetGridIndex ( LandR ) - 1] ;
						m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex[GetGridIndex ( LandR ) - 1] ;
						m_GriPar.m_btPickUpIconType = m_GriPar.m_btIconType[GetGridIndex ( LandR )- 1] ;
						m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
						m_GriPar.m_InsetLandR = LandR ;
						GetCursorPos( &m_GriPar.m_PickUpMousePoint ) ;
						CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_TRADE,  m_GriPar.m_btOwnerID) ;
					}
				}
				else
				{
					m_GriPar.m_InsetLandR = LandR ;
					CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_DROP,  m_GriPar.m_btOwnerID) ;
				}
			}
			else
			{
				if ( m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM ||
						m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_SHOP ||
							m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_DEPOT ||
								m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_PACKAGE2 ||
									m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_QUSE )
				{
					if (m_GriPar.m_btOwnerID == GRD_OWNER_TASKGET)
						return;
					if (m_GriPar.m_btOwnerID == GRD_OWNER_D3)
						return;
					if (m_GriPar.m_btOwnerID == GRD_OWNER_42 && m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] == ICON_TYPE_ITEM)
						return;
					RemoveIcon ( LandR.y, LandR.x ) ;
					m_GriPar.m_PickUpIconLandR = LandR ;
					m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID[GetGridIndex ( LandR ) - 1] ;
					m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex[GetGridIndex ( LandR ) - 1] ;
					m_GriPar.m_btPickUpIconType = m_GriPar.m_btIconType[GetGridIndex ( LandR ) - 1] ;
					m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
					GetCursorPos( &m_GriPar.m_PickUpMousePoint ) ;
					CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP,  m_GriPar.m_btOwnerID) ;
				}
				else
				{
					LPARAM lParam ;
					CPoint MousePnt ;
					m_GriPar.m_btPickUpIconType = m_GriPar.m_btIconType [GetGridIndex ( LandR ) - 1] ;
					m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
					if ( m_GriPar.m_btOwnerID == GRD_OWNER_4C || m_GriPar.m_btOwnerID == GRD_OWNER_51 )
						m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ;
					else
						CMyGrid::SetGridAble ( LandR, false ) ;
					CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_ID, m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ) ;
					GetCursorPos ( &MousePnt ) ;
					lParam = MAKELONG ( MousePnt.x, MousePnt.y ) ;
					CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PNT, lParam ) ;
					if ( m_GriPar.m_btPickUpIconType == ICON_TYPE_ACTION )
						CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP, GRD_OWNER_ACT ) ;
					else if ( m_GriPar.m_btPickUpIconType == ICON_TYPE_SKILL || m_GriPar.m_btPickUpIconType == ICON_TYPE_LIFESKILL )
					{
						if ( ( m_GriPar.m_btOwnerID == GRD_OWNER_4C && GetGridIndex ( LandR ) % 5 == 1 ) || m_GriPar.m_btOwnerID == GRD_OWNER_51 )
							CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP,  m_GriPar.m_btOwnerID) ;
					}
					else if ( m_GriPar.m_btPickUpIconType == ICON_TYPE_XP )
						CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_PICKUP, GRD_OWNER_XP ) ;
				}
			}
		}
	}
	else
	{
		if ( g_bPickUp )
		{
			m_GriPar.m_InsetLandR = LandR ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_DROP,  m_GriPar.m_btOwnerID) ;
		}
		else
		{
		}
	}
	if ( g_bPickUp )
	{
		if ( gpDlgShell != NULL && gpDlgShell->m_IconRealID != 0 && m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS )
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ITEM_INFO, gpDlgShell->m_IconRealID ) ;
	}
	else if ( m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS || m_GriPar.m_btOwnerID == GRD_OWNER_MONSTEREGG )
	{
		OBJID idItem = 0 ;
		if ( IsAvailab )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( GetMouseMoveIndex (), PACKAGE_BAG ) ;
			if ( pItem != NULL )
				idItem = pItem->GetID () ;
		}
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ITEM_SELECT, idItem ) ;
	}
	CButton::OnLButtonDown(nFlags, point);
}

void CMyGrid::OnRButtonDown(UINT nFlags, CPoint point)
{
	if ( !m_GriPar.m_bEnable )
		return ;
	CPoint LandR ;
	LandR = GetLineAndRow ( point ) ;
	GetCursorPos( &m_GriPar.m_PickUpMousePoint ) ;
	BOOL IsAvailab = GetGridAble ( LandR ) ;
	if (g_bPickUp)
		CMyGrid::GetParent()->GetParent()->PostMessage(WM_MY_MESSAGE,GRD_ICON_DROP,GRD_OWNER_ALL);
	if ( IsAvailab )
	{
		int nPosX = m_GriPar.m_Point.x + (m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex) * ( LandR.x - 1 ) ;
		int nPosY = m_GriPar.m_Point.y + (m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey) * ( LandR.y - 1 ) ;
		LPARAM Point = MAKELONG( nPosX, nPosY ) ;
		if (m_GriPar.m_bScale == false)
			Point = MAKELONG( nPosX + 32, nPosY + 32) ;
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_POINT, Point ) ;
		if ( m_GriPar.m_btOwnerID == GRD_OWNER_51 || m_GriPar.m_btOwnerID == GRD_OWNER_MAIN )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = (GetGridIndex( LandR )-1) | m_GriPar.m_IconTypeID [GetGridIndex (LandR) - 1] <<8 ;
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_QUSE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = MAKELONG(m_GriPar.m_dwPickUpIconIndex,m_GriPar.m_btOwnerID);
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_USE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_NPCBUY )
		{
			m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ;
			m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_BUY, m_GriPar.m_PickUpIconTypeID ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_89 || m_GriPar.m_btOwnerID == GRD_OWNER_8A || m_GriPar.m_btOwnerID == GRD_OWNER_8B
				  || m_GriPar.m_btOwnerID == GRD_OWNER_8C || m_GriPar.m_btOwnerID == GRD_OWNER_SHOPTYPE )
		{
			m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1] ;
			m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
			if ( m_GriPar.m_btOwnerID == GRD_OWNER_SHOPTYPE )
				CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_SHOPBUY, m_GriPar.m_PickUpIconTypeID ) ;
			else
				CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_BUY, m_GriPar.m_PickUpIconTypeID ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_43 )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = MAKELONG(m_GriPar.m_dwPickUpIconIndex,m_GriPar.m_btOwnerID);
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_USE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_42 )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = MAKELONG(m_GriPar.m_dwPickUpIconIndex,m_GriPar.m_btOwnerID);
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_USE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_47 )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = MAKELONG(m_GriPar.m_dwPickUpIconIndex,m_GriPar.m_btOwnerID);
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_USE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_DEPOT )
		{
			m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1] ;
			LPARAM lParam = MAKELONG(m_GriPar.m_dwPickUpIconIndex,m_GriPar.m_btOwnerID);
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_USE, lParam ) ;
		}
		else if ( m_GriPar.m_btOwnerID == GRD_OWNER_EF )
		{
			if ( g_objHero.GetPackageLimit ( PACKAGE_BAG ) - g_objHero.GetItemAmount ( PACKAGE_BAG ) < 1 )
				PostCmd ( 0x4AD, 190030 ) ;
			else
			{
				FEATUREHUB_SEIZED* pRec = FeatureHubQuery()->GetSeized ( 1, (short)m_GriPar.m_IconIndex[GetGridIndex ( LandR ) - 1] ) ;
				if ( pRec )
					FeatureHubQuery()->SendSeizedOp ( 1, pRec->dwData2C ) ;
			}
		}
	}
	if ( m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS )
	{
		CItem* pItem = g_objHero.GetItemByIndex ( GetMouseMoveIndex (), PACKAGE_BAG ) ;
		if ( pItem != NULL )
			CMyGrid::GetParent()->GetParent()->PostMessage ( WM_MY_MESSAGE, GRD_ITEM_TYPE, pItem->GetTypeID () ) ;
	}
	CButton::OnRButtonDown(nFlags, point);
}

BOOL CMyGrid::GetGridAble(CPoint lrPoint)
{
	int Index = ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x;
	if ( Index < 0 || Index > m_GriPar.m_btGridLine * m_GriPar.m_btGridRow )
		return false;
	else
		return m_GriPar.m_bGridAble[Index - 1];
}

void CMyGrid::AddIconEffect(int nLine, int nRow, const char* pszEffect)
{
	if ( strcmp ( pszEffect, "" ) != 0 )
	{
		if ( !m_GriPar.m_objEffect[nLine * nRow - 1].TestEffect ( pszEffect ) )
		{
			m_GriPar.m_objEffect[nLine * nRow - 1].Clear () ;
			m_GriPar.m_objEffect[nLine * nRow - 1].Add ( pszEffect ) ;
		}
	}
}

void CMyGrid::DelIconEffect(int nLine, int nRow, const char* pszEffect, BOOL bCool)
{
	if ( !bCool )
	{
		int nIndex = nLine * nRow - 1 ;
		if ( nIndex < 0 )
			return ;
		if ( strcmp ( pszEffect, "" ) != 0 )
			m_GriPar.m_objEffect[nIndex].DeleteByName ( pszEffect ) ;
		else
			m_GriPar.m_objEffect[nIndex].Clear () ;
	}
	else
	{
		int nIndex = nLine * nRow - 1 ;
		if ( nIndex < 0 )
			return ;
		if ( strcmp ( pszEffect, "" ) != 0 )
			m_GriPar.m_objCoolEffect[nIndex].DeleteByName ( pszEffect ) ;
		else
			m_GriPar.m_objCoolEffect[nIndex].Clear () ;
	}
}

void CMyGrid::SetCoolDown(int nLine, int nRow, BOOL bCool, DWORD dwStart, DWORD dwTime)
{
	int nIndex = nLine * nRow - 1 ;
	m_GriPar.m_dwCoolTime[nIndex] = dwTime ;
	m_GriPar.m_dwCoolStart[nIndex] = dwStart ;
	m_GriPar.m_objCoolEffect[nIndex].SetFrameInterval ( dwTime / 42, -1 ) ;
	m_GriPar.m_objCoolEffect[nIndex].SkipFrames ( ( int )( ( double )( TimeGet () - dwStart ) / ( int )dwTime * 42.0f ), -1 ) ;
	( void )bCool ;
}

void CMyGrid::AddCoolEffect(int nLine, int nRow, const char* pszEffect)
{
	if ( strcmp ( pszEffect, "" ) != 0 )
	{
		m_GriPar.m_objCoolEffect[nLine * nRow - 1].Clear () ;
		m_GriPar.m_objCoolEffect[nLine * nRow - 1].Add ( pszEffect ) ;
	}
}

void CMyGrid::AddIconEffectByIndex(int nIndex, const char* pszEffect)
{
	if ( strcmp ( pszEffect, "" ) != 0 )
	{
		if ( !m_GriPar.m_objEffect[nIndex].TestEffect ( pszEffect ) )
		{
			m_GriPar.m_objEffect[nIndex].Clear () ;
			m_GriPar.m_objEffect[nIndex].Add ( pszEffect ) ;
		}
	}
}

int CMyGrid::InsertIcon(int nLine, int nRow, OBJID ItemTypeID, DWORD dwItemIndex, BYTE btItemType, BOOL bAuto)
{
	CPoint lrPoint ;
	lrPoint.x = nRow ;
	lrPoint.y = nLine ;
	if ( ! (nLine <= m_GriPar.m_btGridLine && nRow <= m_GriPar.m_btGridRow ) )
		return -1 ;
	if ( bAuto )
	{
		if ( !GetGridAble ( lrPoint ) )
		{
			if ( LoadIcon( lrPoint, ItemTypeID, dwItemIndex, btItemType) )
			{
				m_GriPar.m_nGridAbleNum++ ;
				return ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x - 1;
			}
		}
		else
		{
			for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
				for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
				{
					if ( !GetGridAble ( CPoint ( j, i ) ) )
					{
						if ( LoadIcon ( CPoint ( j, i ), ItemTypeID, dwItemIndex, btItemType ) )
						{
							m_GriPar.m_nGridAbleNum++ ;
							return ( i - 1 ) * m_GriPar.m_btGridRow + j - 1; ;
						}
					}
				}
		}
	}
	else
	{
		if ( LoadIcon( lrPoint, ItemTypeID, dwItemIndex, btItemType ) )
		{
			m_GriPar.m_nGridAbleNum++ ;
			return ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x - 1;
		}
	}
	return -1 ;
}

void CMyGrid::SetGridAble(CPoint lrPoint, BOOL bAble)
{
	int Index = ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x ;
	m_GriPar.m_bGridAble[Index - 1] = bAble ;
}

BOOL CMyGrid::LoadIcon(CPoint lrPoint, OBJID ItemTypeID, DWORD dwItemIndex, BYTE btItemType)
{
	int Index = ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x ;
	if ( Index - 1 >= 128 || Index - 1 < 0 )
		return false ;
	SetGridAble ( lrPoint, true ) ;
	m_GriPar.m_IconTypeID [Index-1] = ItemTypeID ;
	m_GriPar.m_IconIndex[Index-1] = dwItemIndex ;
	m_GriPar.m_btIconType[Index-1] = btItemType ;
	if ( btItemType == ICON_TYPE_QUSE )
	{
		m_GriPar.m_QUseItem[Index-1].Create( Index, ItemTypeID ) ;
	}
	return true ;
}

int CMyGrid::GetGridIndex(CPoint lrPoint)
{
	return ( lrPoint.y - 1 ) * m_GriPar.m_btGridRow + lrPoint.x ;
}

OBJID CMyGrid::GetPickUpTypeID ( )
{
	return m_GriPar.m_PickUpIconTypeID ;
}

int CMyGrid::GetPickUpIndex()
{
	return m_GriPar.m_dwPickUpIconIndex ;
}

DWORD CMyGrid::GetMouseMoveIndex()
{
	return m_GriPar.m_dwMouseMoveIconIndex ;
}

DWORD CMyGrid::GetMouseMoveTypeID()
{
	return m_GriPar.m_dwMouseMoveIconTypeID ;
}

CPoint CMyGrid::GetPickUpMousePnt()
{
	return m_GriPar.m_PickUpMousePoint ;
}

void CMyGrid::OnMouseMove(UINT nFlags, CPoint point)
{
	if ( !m_GriPar.m_ClientRect.PtInRect ( point ) )
		return  ;
	CPoint LandR ;
	LandR = GetLineAndRow ( point ) ;
	BOOL IsAvailab = GetGridAble ( LandR ) ;
	CPoint OldLandR = m_GriPar.m_MouseMoveIconLandR ;
	if ( IsAvailab )
	{
		if ( m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_ACTION )
			return ;
		if ( !m_GriPar.m_bMouseMove )
		{
			m_GriPar.m_bMouseMove = true ;
			m_GriPar.m_MouseMoveIconLandR = LandR ;
			int nPosX = m_GriPar.m_Point.x + (m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex) * ( LandR.x - 1 ) ;
			int nPosY = m_GriPar.m_Point.y + (m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey) * ( LandR.y - 1 ) ;
			m_GriPar.m_dwMouseMoveIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1 ];
			m_GriPar.m_dwMouseMoveIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1 ];
			m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
			LPARAM lParam = MAKELONG( nPosX, nPosY ) ;
			if (m_GriPar.m_bScale == false)
				lParam = MAKELONG( nPosX + 32, nPosY + 32 );
			if ( ( m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_SKILL ||
					m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_XP ) && m_GriPar.m_btOwnerID != GRD_OWNER_4C )
			{
				CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_POINT, lParam ) ;
				CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_IMAGE, m_GriPar.m_dwMouseMoveIconTypeID ) ;
				return ;
			}
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_POINT, lParam ) ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_GOODS, m_GriPar.m_btOwnerID ) ;
		}
		else if ( m_GriPar.m_bMouseMove && m_GriPar.m_MouseMoveIconLandR != LandR )
		{
			m_GriPar.m_bMouseMove = true ;
			m_GriPar.m_MouseMoveIconLandR = LandR ;
			int nPosX = m_GriPar.m_Point.x + (m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex) * ( LandR.x - 1 ) ;
			int nPosY = m_GriPar.m_Point.y + (m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey) * ( LandR.y - 1 ) ;
			m_GriPar.m_dwMouseMoveIconIndex = m_GriPar.m_IconIndex [GetGridIndex ( LandR ) - 1 ];
			m_GriPar.m_dwMouseMoveIconTypeID = m_GriPar.m_IconTypeID [GetGridIndex ( LandR ) - 1 ];
			m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID[GetGridIndex ( LandR )- 1] ;
			if ( m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_QUSE )
			{
				nPosX = m_GriPar.m_Point.x + (m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex)* ( LandR.x - 1 );
				nPosY = m_GriPar.m_Point.y + (m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey)* ( LandR.y - 1 );
			}
			LPARAM lParam = MAKELONG( nPosX, nPosY ) ;
			if (m_GriPar.m_bScale == false)
				lParam = MAKELONG( nPosX + 32, nPosY + 32 );
			if ( ( m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_SKILL ||
					m_GriPar.m_btIconType [ GetGridIndex ( LandR ) - 1 ] == ICON_TYPE_XP ) && m_GriPar.m_btOwnerID != GRD_OWNER_4C )
			{
				CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_POINT, lParam ) ;
				CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_IMAGE, m_GriPar.m_dwMouseMoveIconTypeID ) ;
				return ;
			}
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_POINT, lParam ) ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_GOODS, m_GriPar.m_btOwnerID ) ;
		}
	}
	else
	{
		if ( m_GriPar.m_bMouseMove && !CMyGrid::IsWindowVisible() )
		{
			m_GriPar.m_bMouseMove = false ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_HIDE ) ;
		}
		else if ( m_GriPar.m_bMouseMove && m_GriPar.m_MouseMoveIconLandR != LandR )
		{
			m_GriPar.m_MouseMoveIconLandR = LandR ;
			CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_HIDE ) ;
		}
		else if ( !m_GriPar.m_bMouseMove && CMyGrid::IsWindowVisible() )
		{
			m_GriPar.m_bMouseMove = true ;
			m_GriPar.m_MouseMoveIconLandR = LandR ;
		}
	}
	if ( LandR != OldLandR && !g_bPickUp && LandR.x >= 0 && LandR.y >= 0
		 && ( m_GriPar.m_btOwnerID == GRD_OWNER_MPCGOODS || m_GriPar.m_btOwnerID == GRD_OWNER_MONSTEREGG ) )
	{
		OBJID idItem = 0 ;
		if ( IsAvailab )
		{
			CItem* pItem = g_objHero.GetItemByIndex ( GetMouseMoveIndex (), PACKAGE_BAG ) ;
			if ( pItem != NULL )
				idItem = pItem->GetID () ;
		}
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ITEM_INFO, idItem ) ;
	}
	CButton::OnMouseMove(nFlags, point);
}

void CMyGrid::MouseMoveTest()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyGrid::GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
	{
		m_GriPar.m_bMouseMove = false ;
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_MSGDLG_HIDE ) ;
		if ( m_GriPar.m_btOwnerID == GRD_OWNER_4C )
			m_GriPar.m_dwMouseMoveIconIndex = 0 ;
	}
}

CPoint CMyGrid::GetInsertLandR()
{
	return m_GriPar.m_InsetLandR ;
}

int CMyGrid::ChangeIcon(CPoint IconLandR, OBJID ItemTypeID, OBJID ItemRealID, DWORD dwItemIndex, BYTE btItemType)
{
	int nIndex = ( IconLandR.y - 1 ) * m_GriPar.m_btGridRow + IconLandR.x ;
	m_GriPar.m_PickUpIconTypeID = m_GriPar.m_IconTypeID [nIndex - 1] ;
	m_GriPar.m_dwPickUpIconIndex = m_GriPar.m_IconIndex [nIndex - 1] ;
	m_GriPar.m_PickUpIconRealID = m_GriPar.m_IconRealID [nIndex - 1] ;
	m_GriPar.m_IconTypeID [nIndex-1] = ItemTypeID ;
	m_GriPar.m_IconRealID [nIndex-1] = ItemRealID ;
	m_GriPar.m_IconIndex[nIndex-1] = dwItemIndex ;
	m_GriPar.m_btIconType[nIndex-1] = btItemType ;
	return nIndex - 1 ;
}

void CMyGrid::RemoveIcon(int nLine, int nRow, BOOL bAll)
{
	if ( bAll )
	{
		m_GriPar.m_nGridAbleNum = 0;
		for ( int i = 0; i < 128; i++ )
		{
			m_GriPar.m_IconIndex[i] = 0;
			m_GriPar.m_IconTypeID[i]= 0;
			m_GriPar.m_IconRealID[i] = 0;
			m_GriPar.m_bGridAble[i] = false ;
			m_GriPar.m_objEffect[i].Clear () ;
		}
		return ;
	}
	else
	{
		int nIndex = ( nLine - 1 ) * m_GriPar.m_btGridRow + nRow - 1 ;
		if ( nIndex < 0 )
			return ;
		if ( m_GriPar.m_btOwnerID == GRD_OWNER_51 )
		{
			m_GriPar.m_IconIndex[nIndex] = 0 ;
			m_GriPar.m_IconTypeID[nIndex] = 0 ;
		}
		m_GriPar.m_objEffect[nIndex].Clear () ;
		SetGridAble( CPoint ( nRow, nLine ), false ) ;
		m_GriPar.m_nGridAbleNum-- ;
	}
}

void CMyGrid::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CButton::OnLButtonDblClk(nFlags, point);
}

void CMyGrid::ReSumePickUp()
{
	LoadIcon( m_GriPar.m_PickUpIconLandR, m_GriPar.m_PickUpIconTypeID, m_GriPar.m_dwPickUpIconIndex, m_GriPar.m_btPickUpIconType ) ;
}

void CMyGrid::SetIconColor(int nIndex, DWORD dwColor)
{
	m_GriPar.m_dwIconColor[nIndex] = dwColor ;
}

void CMyGrid::SetEnable(BOOL bEnable, int nIndex)
{
	if ( nIndex >= 0 )
		m_GriPar.m_bIconEnable[nIndex] = bEnable ;
	else
		m_GriPar.m_bEnable = bEnable ;
}

void CMyGrid::SetPickEnable(BOOL bEnable)
{
	m_GriPar.m_bPickEnable = bEnable ;
}

int CMyGrid::GetIconTypeID(int nIndex)
{
	return m_GriPar.m_IconTypeID [nIndex] ;
}

void CMyGrid::SetIconNum(int nIndex, int nNum)
{
	m_GriPar.m_IconNum[nIndex] = nNum ;
}

void CMyGrid::OnLButtonUp(UINT nFlags, CPoint point)
{
	if ( m_GriPar.m_btPickUpIconType == ICON_TYPE_ACTION )
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_DROP, GRD_OWNER_ACT ) ;
	else if ( m_GriPar.m_btPickUpIconType == ICON_TYPE_XP )
		CMyGrid::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, GRD_ICON_DROP, GRD_OWNER_XP ) ;
	CButton::OnLButtonUp(nFlags, point);
}

BYTE CMyGrid::GetPickUpType()
{
	return m_GriPar.m_btPickUpIconType ;
}

BYTE CMyGrid::GetIconType(int nIndex)
{
	return m_GriPar.m_btIconType [nIndex] ;
}

void CMyGrid::SetIconRealID(int nIndex, OBJID rID)
{
	if ( nIndex >= 0 && nIndex < 128 )
		m_GriPar.m_IconRealID [nIndex] = rID ;
}

int CMyGrid::GetPickUpRealID()
{
	return m_GriPar.m_PickUpIconRealID ;
}

int CMyGrid::GetIconRealID(int nIndex)
{
	return m_GriPar.m_IconRealID[nIndex] ;
}

void CMyGrid::ReSetGridSpace(int x, int y)
{
	CRect rect ;
	CMyGrid::GetWindowRect ( rect ) ;
	m_GriPar.m_iGridSpacex = x;
	m_GriPar.m_iGridSpacey = y;
	m_GriPar.m_btGridWidth = ( rect.Width () - (m_GriPar.m_btGridRow - 1) *m_GriPar.m_iGridSpacex) / m_GriPar.m_btGridRow  ;
	m_GriPar.m_btGridHeight = ( rect.Height () - (m_GriPar.m_btGridLine - 1)*m_GriPar.m_iGridSpacey ) / m_GriPar.m_btGridLine ;
}

BOOL CMyGrid::GetGridAbleByIndex(int nIndex)
{
	if ( nIndex < 0 || nIndex >= m_GriPar.m_btGridLine * m_GriPar.m_btGridRow )
		return false;
	else
		return m_GriPar.m_bGridAble[nIndex];
}

void CMyGrid::ShowTypeItem(OBJID idType,int nX,int nY)
{
	if ( idType == 0 )
		return ;
	char szAni[256] = "";
	sprintf(szAni, "Item%u", idType);
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/ItemMinIcon.Ani", szAni);
	if (!pAni)
		return;
	CMyBitmap* pBmp = pAni->GetFrame(0);
	if(!pBmp)
		return;
	CMySize sizeBmp;
	pBmp->GetSize(sizeBmp.iWidth, sizeBmp.iHeight);
	pBmp->ShowEx(nX, nY , NULL, sizeBmp.iWidth/2, sizeBmp.iHeight/2);
}

CPoint	CMyGrid::GetGridPnt(int Line,int Row)
{
	CPoint Pnt;
	Pnt.x = m_GriPar.m_Point.x + (m_GriPar.m_btGridWidth + m_GriPar.m_iGridSpacex) * ( Row - 1 ) ;
	Pnt.y = m_GriPar.m_Point.y + (m_GriPar.m_btGridHeight + m_GriPar.m_iGridSpacey) * ( Line - 1 ) ;
	return Pnt;
}

LRESULT CMyGrid::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ENABLE:
		m_GriPar.m_bShow = ( BOOL ) wParam ;
		break ;
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	default:
		break ;
	}
	return CButton::WindowProc(message, wParam, lParam);
}

void CMyGrid::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_GriPar.m_IntPoint.x = x ;
	m_GriPar.m_IntPoint.y = y ;
}

void CMyGrid::SetIconSelect(OBJID idType, BOOL bSelect)
{
	for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
		for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
		{
			int nIndex = ( i - 1 ) * m_GriPar.m_btGridRow + j ;
			if ( m_GriPar.m_IconTypeID[nIndex - 1] != idType )
				continue ;
			if ( bSelect )
			{
				if ( !m_GriPar.m_objEffect[nIndex - 1].TestEffect ( "GridSelect" ) )
					m_GriPar.m_objEffect[nIndex - 1].Add ( "GridSelect", false, 0, 0, true ) ;
			}
			else
				m_GriPar.m_objEffect[nIndex - 1].Clear () ;
			m_GriPar.m_bIconSelect[nIndex - 1] = bSelect ;
		}
}

void CMyGrid::ClearIconSelect()
{
	for ( int i = 1; i <= m_GriPar.m_btGridLine; i++ )
		for ( int j = 1; j <= m_GriPar.m_btGridRow; j++ )
			m_GriPar.m_bIconSelect[( i - 1 ) * m_GriPar.m_btGridRow + j - 1] = false ;
}
