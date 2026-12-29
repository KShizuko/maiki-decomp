#include "stdafx.h"
#include "FlashStandIn.h"
#include "RoleRegistScreen.h"
#include "LoginScreen.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

IFlashScreen* CreateFlashScreen ( CFlashStandIn* pStandIn, int nKind )
{
	if ( pStandIn == NULL || pStandIn->GetOwner () == NULL )
		return NULL ;
	switch ( nKind )
	{
	case FLASHSCREEN_ROLEREGIST:
		{
			CRoleRegistScreen* pScreen = new CRoleRegistScreen ( pStandIn ) ;
			if ( !pScreen->Create ( pStandIn->GetOwner (), pStandIn->GetDlgCtrlID (), pStandIn->GetRect () ) )
			{
				pScreen->Release () ;
				return NULL ;
			}
			return pScreen ;
		}
	case FLASHSCREEN_LOGIN:
		{
			CLoginScreen* pScreen = new CLoginScreen ( pStandIn ) ;
			if ( !pScreen->Create ( pStandIn->GetOwner (), pStandIn->GetDlgCtrlID (), pStandIn->GetRect () ) )
			{
				pScreen->Release () ;
				return NULL ;
			}
			return pScreen ;
		}
	default:
		return NULL ;
	}
}
