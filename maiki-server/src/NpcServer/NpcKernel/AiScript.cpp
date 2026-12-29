#include "AiScript.h"
#include "AiAction\AiWander.h"
#include "AiAction\AiBeast.h"

CAiScript::CAiScript()
{
	m_pOwner		= NULL;
	m_pCurrAction	= NULL;
	m_pAction		= NULL;
}
CAiScript::~CAiScript()
{
	SAFE_RELEASE(m_pAction);
}

bool CAiScript::Create(CNpc* pOwner, int nType, void* pInfo)
{
	m_pOwner	= pOwner;

	switch(nType)
	{
	case 1:
		{
			m_pAction	= CAiWander::CreateNew();

			IF_OK(m_pAction && m_pAction->Create(pOwner, pInfo))
			{
				m_pCurrAction	= m_pAction;
				return true;
			}
		}
		break;
	case 2:
		{
			m_pAction	= CAiBeast::CreateNew();
			IF_OK(m_pAction && m_pAction->Create(pOwner, pInfo))
			{
				m_pCurrAction	= m_pAction;
				return true;
			}
		}
		break;
	}
	return false;
}

void CAiScript::OnTimer()
{
	if(m_pCurrAction && m_pCurrAction->OnTimer() == 1)
		m_pCurrAction	= NULL;
}

void CAiScript::Release()
{
	delete this;
}

void CAiScript::BeAttack(IRole* pRole)
{
	if(m_pCurrAction)
		m_pCurrAction->BeAttack(pRole);
}
