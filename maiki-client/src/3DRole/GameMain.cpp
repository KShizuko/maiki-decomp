#include "Entrance.h"
#include "basefunc.h"
#include "3dgamemap.h"
#include "role.h"
#include "gameplayerset.h"
#include "hero.h"
#include "allmsg.h"
#include "gamemsg.h"
#include "3DRoleEx.h"
#include "GameDataSet.h"
#include "Rc5_321216.h"
#include <new>

#define	REPLAY_OK_STR		"ANSWER_OK"

HWND	g_hMyWnd	=NULL;

#include "GameLogin.h"

void GameScreenMsg(const char* pszMsg, BOOL bFlip)
{
	if (!pszMsg)
		return;

	int nScrWidth=0, nScrHeight=0;
	CMyBitmap::GetScreenSize(nScrWidth, nScrHeight);

	int nFontWidth=0, nFontHeight=0;
	nFontHeight	=CMyBitmap::GetFontSize();
	nFontWidth	=nFontHeight/2;

	CMyBitmap::Begin3D ();
	CMyBitmap::ClearBuffer ( true, true, D3DCOLOR_XRGB ( 0, 0, 0 ) );

	int nShowX	=(nScrWidth-strlen(pszMsg)*nFontWidth)/2;
	int nShowY	=(nScrHeight-nFontHeight)/2;

	CMyBitmap::ShowString(nShowX, nShowY, 0x00ffffff, pszMsg);

	if (bFlip)
	{
		CMyBitmap::End3D ();
		CMyBitmap::Flip ( NULL, NULL, NULL );
	}
}

BOOL GameInit(HWND hWnd)
{
	g_hMyWnd	=hWnd;

	switch (CMyBitmap::Init3DEx ( hWnd, _SCR_WIDTH, _SCR_HEIGHT, 1, 1 ))
	{
	case 0:
		::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 110084 ),
			GameDataSetQuery()->GetStr ( 110089 ), MB_ICONHAND ) ;
		return false;
	case -1:
		::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 110085 ),
			GameDataSetQuery()->GetStr ( 110089 ), MB_ICONHAND ) ;
		return false;
	case -2:
		::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 110086 ),
			GameDataSetQuery()->GetStr ( 110089 ), MB_ICONHAND ) ;
		return false;
	case -3:
		::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 110087 ),
			GameDataSetQuery()->GetStr ( 110089 ), MB_ICONHAND ) ;
		break;
	case 1:
		break;
	default:
		::MessageBox ( NULL, GameDataSetQuery()->GetStr ( 110088 ),
			GameDataSetQuery()->GetStr ( 110089 ), MB_ICONHAND ) ;
		return false;
	}

	LoadAdjustConfig();
	MYASSERT (CMyBitmap::GameFontCreate());

	g_objHero.Create(2);

#ifdef _NETWORK_DISABLE
	MYASSERT (g_objGameMap.LoadDataMap ("map/map/desert.DMap"));
	g_objGameMap.m_idDoc = 1000;

	g_objHero.SetPos(501, 645);
	g_objGameMap.AddInteractiveObj(&g_objHero);
#endif

	g_objGameMsg.SetShowLines(6);
	return true;
}
