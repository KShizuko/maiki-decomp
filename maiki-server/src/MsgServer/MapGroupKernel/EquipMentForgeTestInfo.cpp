#include "windows.h"
#include "EquipMentForgeTestInfo.h"

CMyCriticalSection	CEquipMentForgeTestInfo::s_xLock;
bool				CEquipMentForgeTestInfo::s_bOpen	= false;

CEquipMentForgeTestInfo::CEquipMentForgeTestInfo()
{
}

CEquipMentForgeTestInfo::~CEquipMentForgeTestInfo()
{
}

void CEquipMentForgeTestInfo::Open()
{
	s_xLock.Lock();
	s_bOpen	= true;
	s_xLock.Unlock();
}

void CEquipMentForgeTestInfo::Close()
{
	s_xLock.Lock();
	s_bOpen	= false;
	s_xLock.Unlock();
}
