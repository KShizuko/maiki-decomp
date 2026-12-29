#include "2DMapRegion.h"
#include "3DGameMap.h"
#include <new>

C2DMapRegion::C2DMapRegion()
{
	ZeroMemory(&m_InfoRegion, sizeof(RegionInfo));
}

C2DMapRegion::~C2DMapRegion()
{
	
}

C2DMapRegion* C2DMapRegion::CreateNew(RegionInfo* pInfo)
{
	C2DMapRegion* pRegion = new (std::nothrow) C2DMapRegion;
	MYASSERT(pRegion);
	RegionInfo* pMyInfo = pRegion->GetInfo();
	memcpy(pMyInfo,  pInfo, sizeof(RegionInfo));
	pMyInfo->m_dwAccessTime = ::TimeGet();
	pMyInfo->m_bAccess = false;
	return pRegion;
}
