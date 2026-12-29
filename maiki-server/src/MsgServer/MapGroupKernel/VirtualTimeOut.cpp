#include "VirtualTime.h"
#include "MapGroup.h"

CVirtualTimeOut::CVirtualTimeOut(int nIntervalSecs)
{
	m_nInterval		= nIntervalSecs;
	m_tUpdateTime	= 0;
}

CVirtualTimeOut::~CVirtualTimeOut()
{
}

void CVirtualTimeOut::Update()
{
	m_tUpdateTime = VirtualTime()->GetTime();
}

bool CVirtualTimeOut::IsTimeOut()
{
	return VirtualTime()->GetTime() >= m_tUpdateTime + m_nInterval;
}

int CVirtualTimeOut::GetRemain()
{
	return m_tUpdateTime ? __min(__max(m_nInterval - (VirtualTime()->GetTime() - m_tUpdateTime), (DWORD)0), (DWORD)m_nInterval) : 0;
}
