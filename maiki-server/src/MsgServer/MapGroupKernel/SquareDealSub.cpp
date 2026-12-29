#include "windows.h"
#include "define.h"
#include "SquareDealSub.h"
#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"

CSquareDealSub::CSquareDealSub()
{
}
CSquareDealSub::~CSquareDealSub()
{
}
bool CSquareDealSub::Create()
{
	return true;
}

void CSquareDealSub::StopTrade(CUser* pUser)
{
	CHECK(pUser);
	OBJID idTarget = pUser->GetSubTradeTargetID();
	if(!idTarget)
		return;

	pUser->SetSubTradeTarget(ID_NONE);

	CUser* pTarget = UserManager()->GetUser(idTarget);
	if(pTarget)
	{
		pTarget->SetSubTradeTarget(ID_NONE);
	}
}
