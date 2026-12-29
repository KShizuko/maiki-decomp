#include "AiWander.h"
#include "BaseFunc.h"
#include "Npc.h"
#include "RoleMove.h"

bool CAiWander::Create(CNpc* pOwner, void* pInfo)
{
	m_pOwner	= pOwner;
	m_tLife.Startup(200);
	m_tStep.Startup(2);
	m_nUnknown1C	= ::RandGet(6);
	m_nUnknown20	= ::RandGet(6);
	return true;
}

int CAiWander::OnTimer()
{
	if(!m_pOwner->IsAlive())
		return 1;

	if(m_tLife.IsActive() && m_tLife.IsTimeOut())
	{
		m_tLife.Clear();
		return 1;
	}

	if(!m_pOwner->QueryMove()->IsMoving())
	{
		int x = m_pOwner->GetPosX();
		int y = m_pOwner->GetPosY();
		int nOffsetX = ::RandGet(12);
		m_pOwner->QueryMove()->RunTo(x + nOffsetX, y + ::RandGet(11));
	}
	return 0;
}
