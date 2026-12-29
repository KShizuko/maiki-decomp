#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "SynManager.h"
#include "FamilyMgr.h"
#include "DynaSort.h"

void SaveAllInfo()
{
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
		pUser->SaveInfo();

	SynManager()->SaveAll();
	FamilyMgr()->SaveAll();
	DynaSortMgr()->SaveAll();
}
