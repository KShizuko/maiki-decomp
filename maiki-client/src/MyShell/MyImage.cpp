#include "stdafx.h"
#include "MyShell.h"
#include "MyImage.h"
#include "MyShellDlg.h"
#include "Hero.h"
#include "3DGameMap.h"
#include "Shop.h"
#include "BitIdSet.h"
#include "GameDataSetProvisional.h"
#include "3DRoleData.h"
#include "BaseFunc.h"
#include "CastleManager.h"
#include "FeatureHub.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const int	IMG_MSGDLG_GOODS	= 0x0B ;
const int	IMG_MSGDLG_HIDE		= 0x0C ;
const int	IMG_MSGDLG_POINT	= 0x0D ;
const int	IMG_MSGDLG_IMAGE	= 0x0F ;
const int	IMG_MSGDLG_FACE		= 0x11 ;
const int	IMG_ICON_PICKUP		= 0x12 ;
const int	IMG_ICON_DROP		= 0x13 ;
const int	IMG_ICON_ID			= 0x18 ;
const int	IMG_ICON_PNT		= 0x19 ;
const int	IMG_SKILL_INFO		= 0x4C7 ;

const int	IMG_OWNER_MAGIC			= 0x1D ;
const int	IMG_OWNER_IMPROVE		= 0x1E ;
const int	IMG_OWNER_IDENTIFY		= 0x35 ;
const int	IMG_OWNER_MONSTERSKILL	= 0x42 ;
const int	IMG_OWNER_AUCTION		= 0x49 ;
const int	IMG_OWNER_ADDAUCITEM	= 0x4A ;
const int	IMG_OWNER_66			= 0x67 ;

const OBJID	IMG_EXPBALL_TYPE	= 500001 ;
const int	IMG_PETTYPE			= 107 ;

const int	IMG_OWNER_BOOTH			= 0x26 ;
const int	IMG_OWNER_BOOTH2		= 0xAD ;
const int	IMG_OWNER_BOOTHMANAGER	= 0x25 ;
const int	IMG_OWNER_HATCHERY		= 0x8E ;
const int	IMG_OWNER_SHOPTYPE		= 0x9C ;
const int	IMG_OWNER_SHOPTYPE2		= 0xDB ;
const int	IMG_OWNER_NOCLICK		= 0xA3 ;

class CMyShellDlg ;
extern CMyShellDlg* gpDlgShell ;

CMyImage::CMyImage()
{
	m_bImageLoad = false ;
	m_bMouseMove = false ;
	m_uFrame = 0 ;
	m_ShowRect.left = 0 ;
	m_ShowRect.top = 0  ;
	m_nImageTypeID = 0 ;
	m_dwImageID = 0 ;
	m_bImgZoom = false ;
	m_nCurMoney = 0 ;
	m_btMilNum = 0 ;
	m_btThoNum = 0 ;
	m_btHunNum = 0 ;
	m_btGoldStar = 0 ;
	m_btSillerStar = 0 ;
	m_btCopperStar = 0 ;
	m_nPosition = 0 ;
	m_nItemPos = -1 ;
	m_BkOffset.x = 0 ;
	m_BkOffset.y = 0 ;
	m_wMiniSize = 0x32 ;
	m_pszText = NULL ;
	m_dwCoolTime = 0 ;
	m_dwCoolStart = 0 ;
	m_objCoolEffect.Clear () ;
	m_nAlpha = 0xFF ;
	memset ( m_strBkID, 0, sizeof ( m_strBkID ) ) ;
	memset ( m_strAni, 0, sizeof ( m_strAni ) ) ;
}

CMyImage::~CMyImage()
{
	if ( m_pszText != NULL )
	{
		delete [] m_pszText ;
		m_pszText = NULL ;
	}
}


BEGIN_MESSAGE_MAP(CMyImage, CButton)
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOVE()
END_MESSAGE_MAP()

BOOL CMyImage::Init(int xPos, int yPos, char *ImageID, BYTE btItemType, int nItemPos, char *strBkID )
{
	g_objFontScale.Adjust ( this, GetDlgCtrlID () ) ;
	if ( ImageID != NULL && strlen ( ImageID ) != 0 )
		g_objFontScale.WriteAni ( this, GetDlgCtrlID (), ImageID ) ;
	CRect rect ;
	CMyImage::GetWindowRect ( rect ) ;
	m_IntPoint.x = rect.left - xPos ;
	m_IntPoint.y = rect.top - yPos ;
	m_nWidth = rect.Width() ;
	m_nHeight = rect.Height() ;
	m_btItemType = btItemType ;
	strcpy ( m_strBkID, strBkID ) ;
	strcpy ( m_strImageID, "" ) ;

	switch ( btItemType )
	{
	case NORMAL_IMAGE:
	case BG_IMAGE:
		strcpy ( m_strAni, g_strControlAni ) ;
		m_nItemPos = nItemPos ;
		break ;
	case ITEM_IMAGE:
	case NPCITEM_IMAGE:
	case EQUIPITEM_IMAGE:
	case ITEM15_IMAGE:
	case ITEM16_IMAGE:
	case ITEM17_IMAGE:
	case ITEM20_IMAGE:
	case ITEMICON24_IMAGE:
		m_nItemPos = nItemPos ;
		break ;
	case SKILL_IMAGE:
	case EFFECT_IMAGE:
		strcpy( m_strAni, g_strMagicAni ) ;
		m_nItemPos = nItemPos ;
		break ;
	case BOOTHITEM_IMAGE:
	case ITEMICON_IMAGE:
		strcpy(m_strAni, "ani/ItemMinIcon.Ani");
		break;
	case COMMON_IMAGE:
		strcpy(m_strAni, "ani/common.ani");
		break;
	case LIFESKILL_IMAGE:
		strcpy(m_strAni, "ani/LifeSkill.ani");
		break;
	default:
		break ;
	}

	if ( ImageID != NULL && strcmp ( ImageID, "NULL" ) != 0 )
	{
		m_bImageLoad = true ;
		CMySize Size = { 0, 0 } ;
		if ( m_btItemType != ITEM_IMAGE && m_btItemType != ITEM20_IMAGE && m_btItemType != EQUIPITEM_IMAGE && m_btItemType != NPCITEM_IMAGE
			 && m_btItemType != ITEM15_IMAGE && m_btItemType != ITEM16_IMAGE && m_btItemType != ITEM17_IMAGE )
		{
			strcpy ( m_strImageID, ImageID ) ;
			IAni* pSizeAni = GameDataSetQuery()->GetDataAni ( ( char * )m_strAni, ImageID, EXIGENCE_IMMEDIATE ) ;
			if ( pSizeAni != NULL )
				Size = pSizeAni->GetSize ( m_uFrame ) ;
			else
				return false;
			m_ShowRect.right = Size.iWidth ;
			m_ShowRect.bottom = Size.iHeight ;
		}
	}
	return true ;

}

BOOL CMyImage::InsertImage(char *ImageID, DWORD dwImageID, int nImageTypeID, BOOL bImgZoom, int nAlpha )
{
	m_nAlpha = nAlpha ;
	m_bImgZoom = bImgZoom ;
	m_nImageTypeID = nImageTypeID ;
	char szImageID[256] = "" ;
	m_bImageLoad = true ;
	m_dwImageID = dwImageID ;
	if ( ImageID != NULL )
		strncpy ( szImageID, ImageID, 255 ) ;
	strcpy ( m_strImageID, "" ) ;
	CMySize Size = { 0, 0 } ;

	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
		break ;
	case MEDAL_IMAGE:
		break ;
	case FACE_IMAGE:
		break ;
	case NPCITEM_IMAGE:
		break ;
	case EMBLEM_IMAGE:
		break ;
	case PETFACE_IMAGE:
		break;
	case SMALLPETFACE_IMAGE:
		break;
	case SHOPITEM_IMAGE:
	case ITEMICON_IMAGE:
	case EQUIPITEM_IMAGE:
	case ITEM15_IMAGE:
	case ITEM16_IMAGE:
	case ITEM17_IMAGE:
	case PETICON_IMAGE:
	case ITEM20_IMAGE:
	case ITEMICON24_IMAGE:
		break ;
	case EFFECT_IMAGE:
		this->AddImageEffect ( szImageID, true, false ) ;
		break ;
	default:
		{
			if ( strcmp ( szImageID, "NULL" ) == 0 )
				break ;
			strcpy ( m_strImageID, szImageID ) ;
			IAni* pSizeAni = GameDataSetQuery()->GetDataAni ( ( char * )m_strAni, szImageID, EXIGENCE_IMMEDIATE ) ;
			if ( pSizeAni != NULL )
				Size = pSizeAni->GetSize ( m_uFrame ) ;
			else
				return false ;
			m_ShowRect.right = Size.iWidth ;
			m_ShowRect.bottom = Size.iHeight ;
		}
		break ;
	}
	return true ;
}

void CMyImage::RemoveImage()
{
	m_bImageLoad = false ;
	m_dwImageID = 0 ;
	m_nImageTypeID = 0 ;
	m_objEffect.Clear () ;
}

void CMyImage::SetIntPoint(int x, int y)
{
	m_IntPoint.x = x ;
	m_IntPoint.y = y ;
}

CPoint& CMyImage::GetIntPoint()
{
	return m_IntPoint ;
}

BOOL CMyImage::TestImageEffect(const char* pszEffect)
{
	if ( pszEffect != NULL && strlen ( pszEffect ) != 0 )
		return m_objEffect.TestEffect ( pszEffect ) != 0 ;
	return false ;
}

BOOL CMyImage::AddImageEffect(const char* pszEffect, BOOL bEverPlay, bool bClear)
{
	if ( pszEffect != NULL && strlen ( pszEffect ) != 0 && !m_objEffect.TestEffect ( pszEffect ) )
	{
		if ( bClear )
			m_objEffect.Clear () ;
		m_objEffect.Add ( pszEffect, false, 0, 0, ( BYTE )bEverPlay != 0 ) ;
		return true ;
	}
	return false ;
}

void CMyImage::DelImageEffect(const char* pszEffect, int nEffect)
{
	if ( nEffect == 0 )
	{
		if ( strcmp ( pszEffect, "" ) != 0 )
			m_objEffect.DeleteByName ( pszEffect ) ;
		else
			m_objEffect.Clear () ;
	}
	else
	{
		if ( strcmp ( pszEffect, "" ) != 0 )
			m_objCoolEffect.DeleteByName ( pszEffect ) ;
		else
			m_objCoolEffect.Clear () ;
	}
}

BOOL CMyImage::MoveImage(int x, int y, int nWidth, int nHeight, BOOL bRepaint)
{
	CButton::MoveWindow ( x, y, nWidth, nHeight, bRepaint ) ;
	m_nHeight = nHeight ;
	m_nWidth = nWidth ;
	return true ;
}

BOOL CMyImage::AddCoolEffect(const char* pszEffect, BOOL bEverPlay, bool bClear)
{
	if ( pszEffect != NULL && strlen ( pszEffect ) != 0 )
	{
		m_objCoolEffect.Clear () ;
		m_objCoolEffect.Add ( pszEffect, false, 0, 0, ( BYTE )bEverPlay != 0 ) ;
		return true ;
	}
	return false ;
}

void CMyImage::SetShowRect(int nLeft, int nTop, int nRight, int nBottom, int nWidth, int nHeight)
{
	m_ShowRect.left = nLeft ;
	m_ShowRect.top = nTop ;
	m_ShowRect.right = nRight ;
	m_ShowRect.bottom = nBottom ;
	m_nWidth = nWidth ;
	m_nHeight = nHeight ;
}

void CMyImage::SetCoolDown(BOOL bCool, DWORD dwStart, DWORD dwTime)
{
	m_dwCoolTime = dwTime ;
	m_dwCoolStart = dwStart ;
	m_objCoolEffect.SetFrameInterval ( dwTime / 42, -1 ) ;
	m_objCoolEffect.SkipFrames ( ( int )( ( double )( TimeGet () - dwStart ) / ( int )dwTime * 42.0f ), -1 ) ;
	( void )bCool ;
}

void CMyImage::ShowImageEffect()
{
	CMyPos posWorld, posBg ;
	g_objGameMap.Screen2World ( m_Point.x, m_Point.y, posWorld.x, posWorld.y ) ;
	g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
	m_objEffect.Process () ;
	m_objEffect.Show ( posBg.x, posBg.y, NULL ) ;
	if ( m_dwCoolTime != 0 && TimeGet () >= m_dwCoolStart + m_dwCoolTime )
	{
		m_dwCoolTime = 0 ;
		m_objCoolEffect.Add ( "cooldowned", false, 0, 0, false ) ;
	}
	m_objCoolEffect.Process () ;
	m_objCoolEffect.Show ( posBg.x, posBg.y, NULL ) ;
}

void CMyImage::Show(int x, int y)
{
	char strFocus[256] ;
	if ( g_objFontScale.m_bDisplayTitle && this->GetSafeHwnd () != NULL && this->GetSafeHwnd () == g_objFontScale.m_hTitleWnd )
	{
		memset ( strFocus, 0, sizeof ( strFocus ) ) ;
		sprintf ( strFocus, "Image=[%s]", m_strBkID ) ;
		g_objFontScale.m_strDisplayTitle = "" ;
		char* pszTitle = strFocus ;
		if ( pszTitle != NULL )
			g_objFontScale.m_strDisplayTitle = pszTitle ;
	}
	m_Point = CPoint ( x + m_IntPoint.x, y + m_IntPoint.y ) ;

	if ( strcmp ( m_strBkID, "NULL" ) != 0 )
		this->ShowBk ( m_strBkID ) ;

	if ( m_bMouseMove && m_btItemType == ITEM_IMAGE )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "Image2", EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			RECT rect = { 0,
					      0,
						 32,
						 32 } ;
			ShowAni->ShowEx( 0,
							m_Point.x,
							m_Point.y,
							&rect,
							m_nWidth,
							m_nHeight ) ;
			if (!m_bImageLoad && m_nPosition !=0
				&& m_nPosition != IMG_OWNER_IMPROVE
				&& m_nPosition != IMG_OWNER_IDENTIFY
				&& m_nPosition != IMG_OWNER_ADDAUCITEM
				&& m_nPosition != IMG_OWNER_AUCTION
				&& m_nPosition != IMG_OWNER_66
				&& m_btItemType == ITEM_IMAGE)
			{
				CMySize FontSize;
				CMyBitmap::GetFontSize(FontSize);

				IAni* pBack = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "DialogNorMsg", EXIGENCE_IMMEDIATE ) ;
				if ( pBack != NULL )
				{
					CMyBitmap* pFrame = pBack->GetFrame ( 0 ) ;
					if ( pFrame != NULL )
					{
						CRect rectBack ( 0, 0, pFrame->GetWidth (), pFrame->GetHeight () ) ;
						pBack->ShowEx ( 0, m_Point.x - 5 - FontSize.iWidth + 10, m_Point.y - FontSize.iHeight - 17,
										&rectBack,
										strlen(GameDataSetQuery()->GetStr( 10530 + m_nPosition ))*FontSize.iWidth + 10,
										13 + 10 ) ;
					}
				}
				else
				{
					RoleDataQuery()->ShowInfoBack(m_Point.x - 5 - FontSize.iWidth + 10,	m_Point.y - FontSize.iHeight - 17,
						strlen(GameDataSetQuery()->GetStr( 10530 + m_nPosition ))*FontSize.iWidth + 10,
						13 + 10) ;
				}

				CMyBitmap::ShowString( m_Point.x - FontSize.iWidth + 10,
							   m_Point.y - FontSize.iHeight - 12,
							   0xffffff,
							   GameDataSetQuery()->GetStr( 10530 + m_nPosition ) ) ;
			}
		}
	}
	if ( m_btItemType == PETICON_IMAGE && m_nPosition == IMG_OWNER_HATCHERY && !CButton::IsWindowEnabled () )
	{
		IAni* pRim = GameDataSetQuery()->GetDataAni ( ( char * )g_strControlAni, "hatcheryrim04", EXIGENCE_IMMEDIATE ) ;
		if ( pRim != NULL )
			pRim->Show ( 0, m_Point.x, m_Point.y ) ;
	}
	if ( m_bImageLoad )
	{
		if ( m_btItemType == BOOTHITEM_IMAGE )
		{
			CItem* pBoothItem = NULL ;
			BOOL bBooth = true ;
			if ( m_nPosition == IMG_OWNER_BOOTH )
				pBoothItem = g_objHero.m_objBooth.GetItem ( m_dwImageID ) ;
			else if ( m_nPosition == IMG_OWNER_BOOTH2 )
				pBoothItem = g_objHero.m_objBooth2.GetItem ( m_dwImageID ) ;
			else if ( m_nPosition == IMG_OWNER_BOOTHMANAGER )
				pBoothItem = g_objHero.m_objBoothManager.GetItem ( m_dwImageID ) ;
			else
				bBooth = false ;
			if ( bBooth && pBoothItem != NULL && !pBoothItem->TestStatus ( _ITEM_STATUS_NOT_IDENT ) )
				ShowItemEffect();
		}
		else
			ShowItemEffect();
		switch ( m_btItemType )
		{
		case ITEM_IMAGE:
		case ITEM15_IMAGE:
		case ITEM16_IMAGE:
		case ITEM17_IMAGE:
			{
				CItem *pItem = g_objHero.GetItem( m_dwImageID, false ) ;
				if ( pItem != NULL )
				{
					BOOL bScale = true ;
					if ( m_bImgZoom )
					{
						bScale = false ;
					}
					if ( m_bMouseMove )
					{
						pItem->ShowMiniItem( m_Point.x ,
											 m_Point.y,bScale);
					}
					else
					{
						pItem->ShowMiniItem( m_Point.x,
											 m_Point.y,bScale);
					}
				}
			}
			break ;
		case ITEM26_IMAGE:
			{
				CItem *pItem = g_objHero.GetItem( m_dwImageID, false ) ;
				if ( pItem != NULL )
					pItem->ShowMiniItem( m_Point.x, m_Point.y, m_bImgZoom, -1, m_wMiniSize ) ;
			}
			break ;
		case SHOPITEM_IMAGE:
			{
				CItem *pItem = NULL ;
				if ( m_nPosition == IMG_OWNER_SHOPTYPE || m_nPosition == IMG_OWNER_SHOPTYPE2 )
					pItem = g_objShop.GetItemByTypeID( m_nImageTypeID ) ;
				else
					pItem = g_objShop.GetItem( m_dwImageID ) ;
				if ( pItem != NULL )
				{
					BOOL bScale = true ;
					if ( m_bImgZoom )
						bScale = false ;
					pItem->ShowMiniItem( m_Point.x, m_Point.y, bScale, m_wMiniSize ) ;
				}
			}
			break ;
		case ITEM20_IMAGE:
			{
				CRect rect ;
				CMyImage::GetWindowRect ( rect ) ;
				CItem *pItem = g_objHero.GetItem( m_dwImageID, false ) ;
				if ( pItem != NULL )
					pItem->ShowMiniItem( m_Point.x, m_Point.y, false, rect.Width () ) ;
			}
			break ;
		case ITEM25_IMAGE:
			{
				CItem* pItem = FeatureHubQuery()->GetItem2C4 ( m_dwImageID ) ;
				if ( pItem != NULL )
					pItem->ShowMiniItem( m_Point.x, m_Point.y, m_bImgZoom, -1, m_wMiniSize ) ;
			}
			break ;
		case ICON23_IMAGE:
			{
				IAni* pAni = CastleManagerQuery()->GetIcon ( m_dwImageID ) ;
				if ( pAni == NULL )
					break ;
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				pBmp->ShowEx ( m_Point.x, m_Point.y, NULL, 32, 32, m_nImageTypeID, 0, 0 ) ;
				pBmp->SetColor ( 0xFF, 0xFF, 0xFF, 0xFF ) ;
			}
			break ;
		case ITEMICON24_IMAGE:
			{
				char strName[256] = "" ;
				sprintf ( strName, "%u", m_nImageTypeID ) ;
				IAni* pAni = RoleDataQuery()->GetItemMinIcon ( m_nImageTypeID, EXIGENCE_NORMAL ) ;
				if ( pAni == NULL )
					return ;
				CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
				if ( pBmp == NULL )
					return ;
				pBmp->ShowEx ( m_Point.x, m_Point.y, NULL, m_nWidth, m_nHeight ) ;
			}
			break ;
		case NPCITEM_IMAGE:
		case EQUIPITEM_IMAGE:
			{
				CItem *pItem = NULL ;
				if ( m_btItemType == EQUIPITEM_IMAGE )
					pItem = g_objHero.GetItem( m_dwImageID, false ) ;
				else if ( m_btItemType == NPCITEM_IMAGE )
					pItem = g_objHero.m_objPlayerDummy.GetEquipment( m_nPosition ) ;
				CRect rect ;
				CMyImage::GetWindowRect ( rect ) ;
				if ( pItem != NULL )
				{
					if ( pItem->IsExpball () )
						pItem->ShowExpBall ( m_Point.x, m_Point.y, rect.Width (), rect.Width () ) ;
					else if ( pItem->IsPlantEudSminar () )
						pItem->ShowSeminar ( m_Point.x, m_Point.y, rect.Width (), rect.Width () ) ;
					else
						pItem->ShowMiniItem( m_Point.x, m_Point.y, false, rect.Width () ) ;
				}
			}
			break ;
		case PETFACE_IMAGE:
			{
				IAni *pAni = RoleDataQuery()->GetPetFaceIcon(m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					RECT rect = { 0, 0, 128, 128 } ;
					if ( m_bImgZoom )
					{
						pAni->ShowEx( 0,
							m_Point.x,
							m_Point.y,
							&rect,
							m_nWidth,m_nHeight) ;
						this->ShowImageEffect () ;
					}
					else
					{
						pAni->ShowEx( 1,
							m_Point.x,
							m_Point.y,
							&rect,
							m_nWidth,m_nHeight) ;
						this->ShowImageEffect () ;
					}
				}
			}
			break;
		case SMALLPETFACE_IMAGE:
			{
				IAni *pAni = RoleDataQuery()->GetPetFaceIcon(m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					RECT rect = { 0, 0, 64, 64 } ;
					switch ( m_bImgZoom )
					{
					case 0:
						pAni->ShowEx( 3, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
						break ;
					case 1:
						pAni->ShowEx( 2, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
						break ;
					case 2:
						pAni->ShowEx( 4, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
						break ;
					case 3:
						pAni->ShowEx( 5, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
						break ;
					}
				}
			}
			break;
		case FACE_IMAGE:
			{
				IAni *pAni = RoleDataQuery()->GetPlayerFaceIcon( m_dwImageID, m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					switch ( m_bImgZoom )
					{
					case 0:
						pAni->Show( 1,
									m_Point.x,
									m_Point.y ) ;
						break ;
					case 1:
						{
							RECT rect = { 0, 0, 128, 128 } ;
							pAni->ShowEx( 0,
										m_Point.x,
										m_Point.y,
										&rect,
										m_nWidth,m_nHeight) ;
						}
						break ;
					case 2:
						pAni->Show( 2,
									m_Point.x,
									m_Point.y ) ;
						break ;
					case 3:
						{
							RECT rect = { 0, 0, 64, 64 } ;
							pAni->ShowEx( 2,
										m_Point.x,
										m_Point.y,
										&rect,
										m_nWidth,m_nHeight) ;
						}
						break ;
					}
				}
			}
			break ;
		case EMBLEM_IMAGE:
			{
				IAni *pAni = RoleDataQuery()->GetEmblemIcon( m_dwImageID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
					pAni->Show( 0,
							m_Point.x,
							m_Point.y ) ;
			}
			break ;
		case MEDAL_IMAGE:
			{
				IAni *pAni = RoleDataQuery()->GetMedalIcon( m_dwImageID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					if ( m_bImgZoom )
					{
						pAni->Show( 0,
									m_Point.x,
									m_Point.y ) ;
					}
					else
					{
						pAni->Show( 1,
									m_Point.x,
									m_Point.y ) ;
					}
				}
			}
			break ;
		case SKILL_IMAGE:
		case LIFESKILL_IMAGE:
			{
				IAni* ShowAni ;
				if ( m_btItemType == SKILL_IMAGE )
					ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
																  m_strImageID,
																  EXIGENCE_IMMEDIATE ) ;
				else
				{
					char strName[32] ;
					sprintf ( strName, "%d", m_nImageTypeID ) ;
					ShowAni = RoleDataQuery()->GetLifeSkillIcon ( strName, EXIGENCE_NORMAL ) ;
				}
				if ( ShowAni != NULL )
				{
					if ( !m_bImgZoom )
					{
						ShowAni->Show ( m_uFrame,
										m_Point.x,
										m_Point.y ) ;
					}
					else
					{
						RECT rect = { 0, 0, 50, 50 } ;
						ShowAni->ShowEx( m_uFrame,
									     m_Point.x,
										 m_Point.y,
										 &rect,
										 32,
										 32 ) ;
					}
					if (!m_nImageTypeID
						|| ( ( m_nItemPos == IMG_OWNER_MAGIC || m_nItemPos == IMG_OWNER_MONSTERSKILL ) && m_dwImageID != 0 ) )
					{
						CMyBitmap::ShowBlock(m_Point.x,m_Point.y,m_Point.x+38,m_Point.y+38,0xac000000);
					}
					this->ShowImageEffect () ;
				}
			}
			break ;
		case BOOTHITEM_IMAGE:
			{
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
					m_strImageID,
					EXIGENCE_IMMEDIATE ) ;

				if ( ShowAni != NULL )
				{
					CItem* pItem = NULL ;
					if ( m_nPosition == IMG_OWNER_BOOTH )
						pItem = g_objHero.m_objBooth.GetItem ( m_dwImageID ) ;
					else if ( m_nPosition == IMG_OWNER_BOOTH2 )
						pItem = g_objHero.m_objBooth2.GetItem ( m_dwImageID ) ;
					else if ( m_nPosition == IMG_OWNER_BOOTHMANAGER )
						pItem = g_objHero.m_objBoothManager.GetItem ( m_dwImageID ) ;
					if ( pItem != NULL && pItem->IsExpball () )
					{
						if ( !m_bImgZoom )
							pItem->ShowExpBall ( m_Point.x, m_Point.y, 0, 0 ) ;
						else
							pItem->ShowExpBall ( m_Point.x, m_Point.y, m_nWidth, m_nWidth ) ;
					}
					else if ( pItem != NULL && pItem->IsPlantEudSminar () )
					{
						if ( !m_bImgZoom )
							pItem->ShowSeminar ( m_Point.x, m_Point.y, 0, 0 ) ;
						else
							pItem->ShowSeminar ( m_Point.x, m_Point.y, m_nWidth, m_nWidth ) ;
					}
					else
					{
						if (!m_bImgZoom )
							ShowAni->Show ( m_uFrame,
							m_Point.x,
							m_Point.y ) ;
						else
							ShowAni->ShowEx ( m_uFrame,
							m_Point.x,
							m_Point.y,
							m_ShowRect,
							m_nWidth,
							m_nHeight ) ;
					}
				}
			}
			break;
		case ITEMICON_IMAGE:
			{
				IAni* pAni = RoleDataQuery()->GetItemMinIcon ( m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
				if ( pAni != NULL )
				{
					CMyBitmap* pFrame = pAni->GetFrame ( 0 ) ;
					if ( pFrame == NULL )
						return ;
					int nFrameWidth, nFrameHeight ;
					pFrame->GetSize ( nFrameWidth, nFrameHeight ) ;
					RECT rect = { 0, 0, nFrameWidth, nFrameHeight } ;
					pAni->ShowEx ( 0, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
				}
			}
			break ;
		case PETICON_IMAGE:
			{
				if ( ( m_nImageTypeID % 10000000 ) / 10000 == IMG_PETTYPE )
				{
					IAni *pAni = RoleDataQuery()->GetPetFaceIcon( m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
					{
						RECT rect = { 0, 0, 128, 128 } ;
						if ( m_bImgZoom )
							pAni->ShowEx( 0, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
						else
							pAni->ShowEx( 1, m_Point.x, m_Point.y, &rect, m_nWidth, m_nHeight ) ;
					}
				}
				else
				{
					char strName[256] = "" ;
					sprintf ( strName, "%u", m_nImageTypeID ) ;
					IAni* pAni = RoleDataQuery()->GetItemMinIcon ( m_nImageTypeID, EXIGENCE_NORMAL ) ;
					if ( pAni == NULL )
						return ;
					CMyBitmap* pBmp = pAni->GetFrame ( 0 ) ;
					if ( pBmp == NULL )
						return ;
					pBmp->ShowEx ( m_Point.x, m_Point.y, NULL, m_nWidth, m_nHeight ) ;
				}
				this->ShowImageEffect () ;
			}
			break ;
		case EFFECT_IMAGE:
			this->ShowImageEffect () ;
			break ;
		case BOOK_IMAGE:
			{
				if ( !m_bImgZoom )
				{
					IAni* pAni = g_objBitIdSet.GetIcon ( m_nImageTypeID, EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
						pAni->Show ( 0, m_Point.x, m_Point.y ) ;
				}
				else
				{
					IAni* pAni = GameDataSetQuery()->GetDataAni ( ( char * ) g_strControlAni, "BookDefault", EXIGENCE_IMMEDIATE ) ;
					if ( pAni != NULL )
						pAni->Show ( m_nImageTypeID, m_Point.x, m_Point.y ) ;
				}
			}
			break ;
		default:
			{
				IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
														  m_strImageID,
														  EXIGENCE_IMMEDIATE ) ;

				if ( ShowAni != NULL )
				{
					if ( m_btItemType == BG_IMAGE || m_btItemType == COMMON_IMAGE )
						ShowAni->Show ( m_uFrame,
										m_Point.x,
										m_Point.y ) ;
					else
						ShowAni->ShowEx ( m_uFrame,
										  m_Point.x,
										  m_Point.y,
										  m_ShowRect,
										  m_nWidth,
										  m_nHeight,
										  m_nAlpha ) ;
				}
			}
			break ;
		}
	}

	if ( m_btItemType == FACE_IMAGE || m_btItemType == BG_IMAGE || m_btItemType == PETFACE_IMAGE || m_btItemType == BOOTHITEM_IMAGE )
		this->ShowImageEffect () ;
	this->MouseMoveText () ;

	if ( m_btItemType == EQUIPITEM_IMAGE || m_btItemType == BOOTHITEM_IMAGE || m_btItemType == NPCITEM_IMAGE )
	{
		if ( m_btItemType == EQUIPITEM_IMAGE || m_btItemType == NPCITEM_IMAGE )
		{
			switch ( m_nPosition )
			{
			case 1:
			case 2:
			case 3:
			case 4:
			case 7:
			case 8:
				strcpy ( strFocus, "MouseFocus04" ) ;
				if ( m_bMouseMove )
					this->AddImageEffect ( strFocus, true, false ) ;
				else
					this->DelImageEffect ( strFocus, 0 ) ;
				break ;
			case 9:
			case 12:
				strcpy ( strFocus, "MouseFocus05" ) ;
				if ( m_bMouseMove )
					this->AddImageEffect ( strFocus, true, false ) ;
				else
					this->DelImageEffect ( strFocus, 0 ) ;
				break ;
			default:
				break ;
			}
		}
		else if ( m_btItemType == BOOTHITEM_IMAGE )
		{
			strcpy ( strFocus, "MouseFocus08" ) ;
			if ( m_bMouseMove )
			{
				if ( m_dwImageID != 0 )
					this->AddImageEffect ( strFocus, true, false ) ;
			}
			else
				this->DelImageEffect ( strFocus, 0 ) ;
		}
		if ( m_objEffect.TestEffect ( strFocus ) )
		{
			CMyPos posWorld, posBg ;
			g_objGameMap.Screen2World ( m_Point.x, m_Point.y, posWorld.x, posWorld.y ) ;
			g_objGameMap.World2Bg ( posWorld.x, posWorld.y, posBg.x, posBg.y ) ;
			m_objEffect.Process () ;
			m_objEffect.Show ( posBg.x, posBg.y, strFocus ) ;
		}
	}
}


void CMyImage::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
}

BOOL CMyImage::GetImageLoadState()
{
	return m_bImageLoad ;
}

void CMyImage::OnMouseMove(UINT nFlags, CPoint point)
{
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
	case EQUIPITEM_IMAGE:
	case ITEM20_IMAGE:
	case PETFACE_IMAGE:
	case ITEMICON24_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				if (m_bImgZoom)
					lParam = MAKELONG( m_Point.x + m_nWidth - 32, m_Point.y + m_nHeight - 32) ;
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_IMAGE, m_nPosition ) ;
			}
		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case NPCITEM_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				if (m_bImgZoom)
					lParam = MAKELONG( m_Point.x + m_nWidth - 32, m_Point.y + m_nHeight - 32) ;

				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_IMAGE, m_nPosition ) ;
			}
		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case NORMAL_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	case SKILL_IMAGE:
	case EFFECT_IMAGE:
	case LIFESKILL_IMAGE:
		if ( m_bImageLoad )
		{
			m_bMouseMove = true ;
			DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_IMAGE, m_dwImageID ) ;
			if ( !g_bPickUp && ( m_nItemPos == IMG_OWNER_MAGIC || m_nItemPos == IMG_OWNER_MONSTERSKILL ) )
				CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_SKILL_INFO, m_nImageTypeID ) ;
		}
		break ;
	case FACE_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			if ( m_nPosition != 0 )
			{
				DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
				CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_FACE, m_nPosition ) ;
			}
		}
		break ;
	case BOOTHITEM_IMAGE:
	case ITEM25_IMAGE:
	case ITEM26_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;

			DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
			if (m_bImgZoom)
					lParam = MAKELONG( m_Point.x + m_nWidth - 32, m_Point.y + m_nHeight - 32) ;

			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_GOODS, m_nPosition ) ;

		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break;
	case PETICON_IMAGE:
		if ( m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
			DWORD lParam = MAKELONG( m_Point.x, m_Point.y ) ;
			if (m_bImgZoom)
				lParam = MAKELONG( m_Point.x + m_nWidth - 32, m_Point.y + m_nHeight - 32) ;
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_GOODS, m_dwImageID ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_POINT, lParam ) ;
			CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_GOODS, m_nPosition ) ;
		}
		else if ( !m_bImageLoad && !m_bMouseMove )
		{
			m_bMouseMove = true ;
		}
		break ;
	default:
		break ;
	}
	CButton::OnMouseMove( nFlags, point ) ;
}

void CMyImage::MouseMoveText()
{
	if ( this->GetSafeHwnd () == NULL || CMyImage::GetParent () == NULL )
		return ;
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyImage::GetWindowRect ( rect ) ;
	if ( m_bMouseMove )
	{
		if ( !rect.PtInRect ( MousePoint ) )
		{
			m_bMouseMove = false ;
			if (m_btItemType)
			{
				if (m_btItemType == EFFECT_IMAGE || m_btItemType == NPCITEM_IMAGE || m_btItemType == SKILL_IMAGE
					|| m_btItemType == LIFESKILL_IMAGE || m_btItemType == BOOTHITEM_IMAGE || m_btItemType == PETICON_IMAGE)
				{
					if ( CMyImage::GetParent()->GetParent() != NULL )
						CMyImage::GetParent()->GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_HIDE ) ;
				}
				else
					CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, IMG_MSGDLG_HIDE ) ;
			}
		}
	}
}

void CMyImage::ShowFocus()
{
	if ( !m_bImageLoad )
		return ;

	if (m_btItemType == FACE_IMAGE)
	{
		IAni* ShowAni ;
		if ( m_bImgZoom == 2 )
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char* )g_strControlAni,
				"TeamRoleInfoMask",
				EXIGENCE_IMMEDIATE ) ;
		else
			ShowAni = GameDataSetQuery()->GetDataAni ( ( char* )g_strControlAni,
				"Image4",
				EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
		{
			ShowAni->Show ( 0,
			m_Point.x,
			m_Point.y);
		}
	}
	else
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char* )g_strControlAni,
													  "Image2",
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->ShowEx ( 0,
							  m_Point.x,
							  m_Point.y,
							  CRect ( 0, 0, 100, 100 ),
							  m_nWidth,
							  m_nHeight ) ;
	}
}

void CMyImage::SetBkOffset(int x, int y)
{
	m_BkOffset.x = x ;
	m_BkOffset.y = y ;
}

BOOL CMyImage::IsMouseFocus()
{
	POINT MousePoint ;
	GetCursorPos ( &MousePoint ) ;
	CRect rect ;
	CMyImage::GetWindowRect ( rect ) ;
	if ( !rect.PtInRect ( MousePoint ) )
		return false;
	return true;
}

void CMyImage::ShowBk(const char *strBkID)
{
	if ( strBkID != NULL )
	{
		IAni* ShowAni = GameDataSetQuery()->GetDataAni ( ( char* )g_strControlAni,
													  strBkID,
													  EXIGENCE_IMMEDIATE ) ;
		if ( ShowAni != NULL )
			ShowAni->Show ( 0,
							m_Point.x - m_BkOffset.x,
							m_Point.y - m_BkOffset.y ) ;
	}
}

void CMyImage::OnItemLButtonDown()
{
	if ( g_bPickUp )
	{
		if ( m_bImageLoad )
		{
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_RBUTTONDBLCLK, m_nPosition ) ;
		}
		else
		{
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_LBUTTONDOWN, m_nPosition ) ;
		}
	}
	else
	{
		if ( m_bImageLoad && m_nPosition != 0 && m_nPosition != IMG_OWNER_SHOPTYPE && m_nPosition != IMG_OWNER_NOCLICK )
		{
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_LBUTTONDBLCLK, m_nPosition ) ;
			if(!gpDlgShell||(!gpDlgShell->m_bIconFix && gpDlgShell->m_uCmd != 0x21 && gpDlgShell->m_uCmd != 0x22))
		    	m_bImageLoad = false ;
		}
	}
}

void CMyImage::OnLButtonDown(UINT nFlags, CPoint point)
{
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
	case EQUIPITEM_IMAGE:
	case ITEM20_IMAGE:
		this->OnItemLButtonDown () ;
		break ;
	case FACE_IMAGE:
		break;
	case SKILL_IMAGE:
	case LIFESKILL_IMAGE:
		if ( m_bImageLoad )
		{
			if ( !( ( m_nItemPos == IMG_OWNER_MAGIC || m_nItemPos == IMG_OWNER_MONSTERSKILL ) && m_dwImageID != 0 ) )
			{
				LPARAM lParam ;
				CPoint MousePnt ;
				CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, IMG_ICON_ID, m_nImageTypeID ) ;
				GetCursorPos ( &MousePnt ) ;
				lParam = MAKELONG ( MousePnt.x, MousePnt.y ) ;
				CMyImage::GetParent ()->PostMessage ( WM_MY_MESSAGE, IMG_SKILL_INFO, m_nImageTypeID ) ;
				CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, IMG_ICON_PNT, lParam ) ;
				CMyImage::GetParent ()->GetParent ()->PostMessage ( WM_MY_MESSAGE, IMG_ICON_PICKUP, m_nItemPos ) ;
			}
		}
		break ;
	default:
		break ;
	}
	CButton::OnLButtonDown(nFlags, point);
}

void CMyImage::OnRButtonDown(UINT nFlags, CPoint point)
{
	switch ( m_btItemType )
	{
	case ITEM_IMAGE:
	case EQUIPITEM_IMAGE:
	case ITEM20_IMAGE:
		if ( m_nPosition != 0 && m_bImageLoad )
			CMyImage::GetParent()->PostMessage( WM_MY_MESSAGE, WM_RBUTTONDOWN, m_nPosition ) ;
		else
		{
			LPARAM lParam;
			lParam = MAKELONG( point.x, point.y );
			CMyImage::PostMessage(WM_LBUTTONDBLCLK, nFlags, lParam);
		}
		break ;
	case PETFACE_IMAGE:
		if (m_bImageLoad)
		{
			LPARAM lParam;
			lParam = MAKELONG( point.x, point.y );
			CMyImage::GetParent()->PostMessage( WM_RBUTTONDOWN, nFlags, m_nPosition ) ;
		}
		break;
	default:
		break ;
	}
}

void CMyImage::OnLButtonUp(UINT nFlags, CPoint point)
{
	CButton::OnLButtonUp(nFlags, point);
}

void CMyImage::OnMove(int x, int y)
{
	CButton::OnMove ( x, y ) ;
	m_IntPoint.x = x ;
	m_IntPoint.y = y ;
}

LRESULT CMyImage::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
	switch ( message )
	{
	case WM_ERASEBKGND:
		return 1 ;
	case WM_DRAWITEM:
	case WM_NCPAINT:
		return 0 ;
	case WM_PAINT:
		{
			PAINTSTRUCT ps ;
			::BeginPaint ( m_hWnd, &ps ) ;
			::EndPaint ( m_hWnd, &ps ) ;
		}
		return 0 ;
	}
	return CButton::WindowProc ( message, wParam, lParam ) ;
}

void CMyImage::SetCurFrame(UINT uFrame)
{
	m_uFrame = uFrame ;
}

UINT CMyImage::GetCurFrame()
{
	return m_uFrame ;
}

void CMyImage::ShowMoney(int x, int y)
{
	if ( m_bMouseMove )
		this->MouseMoveText () ;

	m_Point = CPoint ( x + m_IntPoint.x, y + m_IntPoint.y ) ;
	int nLine = 0 ;
	int nRow = 0 ;
	if ( m_btMilNum > 0 )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
													  "BetJetton03",
													  EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni )
		{
			for ( int i = 0; i < m_btMilNum; i++ )
			{
				pShowAni->Show ( 0,
								 m_Point.x + nRow * 16,
								 m_Point.y + nLine * 8) ;
				nLine++ ;
				if ( nLine * 8 + 16 > m_nHeight )
					break ;
			}
			nRow++ ;
		}
	}

	nLine = 0 ;
	if ( m_btThoNum > 0 )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
													  "BetJetton02",
													  EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni )
		{
			for ( int i = 0; i < m_btThoNum; i++ )
			{
				pShowAni->Show ( 0,
								 m_Point.x + nRow * 16,
								 m_Point.y + nLine * 8) ;
				nLine++ ;
				if ( nLine * 8 + 16 > m_nHeight )
					break ;
			}
			nRow++ ;
		}
	}

	nLine = 0 ;
	if ( m_btHunNum > 0 )
	{
		IAni* pShowAni = GameDataSetQuery()->GetDataAni ( ( char * ) m_strAni,
													  "BetJetton01",
													  EXIGENCE_IMMEDIATE ) ;
		if ( pShowAni )
		{
			for ( int i = 0; i < m_btHunNum; i++ )
			{
				pShowAni->Show ( 0,
								 m_Point.x + nRow * 16,
								 m_Point.y + nLine * 8) ;
				nLine++ ;
				if ( nLine * 8 + 16 > m_nHeight )
					break ;
			}
			nRow++ ;
		}
	}
}

void CMyImage::SetMoney ( int nMoney )
{
	if ( m_nCurMoney != nMoney )
	{
		m_nCurMoney = nMoney ;
		m_btMilNum = nMoney / 10000 ;
		nMoney -= 10000 * m_btMilNum ;
		m_btThoNum = nMoney / 1000 ;
		nMoney -= 1000 * m_btThoNum ;
		m_btHunNum = nMoney / 100 ;
	}
}

void CMyImage::SetItemPos(int nPos)
{
	if ( m_btItemType == ITEM_IMAGE || m_btItemType == ITEM20_IMAGE || m_btItemType == EQUIPITEM_IMAGE || m_btItemType == ITEM15_IMAGE
		 || m_btItemType == ITEM16_IMAGE || m_btItemType == ITEM17_IMAGE || m_btItemType == FACE_IMAGE || m_btItemType == NPCITEM_IMAGE
		 || m_btItemType == BOOTHITEM_IMAGE || m_btItemType == SKILL_IMAGE || m_btItemType == LIFESKILL_IMAGE
		 || m_btItemType == PETICON_IMAGE || m_btItemType == SHOPITEM_IMAGE || m_btItemType == ITEM25_IMAGE || m_btItemType == ITEM26_IMAGE
		 || m_btItemType == ITEMICON24_IMAGE || m_btItemType == PETFACE_IMAGE )
		m_nPosition = nPos ;
}

void CMyImage::ChangeImageType(int nType)
{
	m_btItemType = nType;
	switch ( m_btItemType )
	{
	case NORMAL_IMAGE:
		strcpy ( m_strAni, g_strControlAni ) ;
		break ;
	case ITEM_IMAGE:
		break ;
	case BG_IMAGE:
		strcpy ( m_strAni, g_strControlAni ) ;
		break ;
	case SKILL_IMAGE:
	case EFFECT_IMAGE:
		strcpy( m_strAni, g_strMagicAni ) ;
		break ;
	case LIFESKILL_IMAGE:
		strcpy( m_strAni, "ani/LifeSkill.ani" ) ;
		break ;
	case NPCITEM_IMAGE:
		break ;
	default:
		break ;
	}
}

void CMyImage::ShowItemEffect()
{
	ItemEffectInfo* pInfo = RoleDataQuery()->GetItemEffectInfo(m_nImageTypeID);
	if(pInfo && _stricmp(pInfo->strEffect2.c_str(), "NULL") != 0)
	{
		if(!m_objEffect.TestEffect((char*)pInfo->strEffect2.c_str()))
		{
			m_objEffect.Clear();
			if(::RandGet(5) == 1)
			{
				m_objEffect.Add((char*)pInfo->strEffect2.c_str());
				m_objEffect.EverPlay();
			}
		}

		CMyPos pPosWorld,pPosBg;
		g_objGameMap.Screen2World(m_Point.x,
			m_Point.y, pPosWorld.x, pPosWorld.y);
		g_objGameMap.World2Bg(pPosWorld.x, pPosWorld.y, pPosBg.x, pPosBg.y );

		m_objEffect.Process();
		m_objEffect.Show(pPosBg.x, pPosBg.y, pInfo->strEffect2.c_str());
	}
}

void CMyImage::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	CButton::OnLButtonDblClk(nFlags, point);
}
