#include "CombineRole.h"
#include "Eudemon.h"
#include "I_Role.h"

bool CCombineRole::Create(PROCESS_ID idProcess, IRole* pOwner)
{
	m_idProcess	= idProcess;
	m_pOwner	= pOwner;
	return true;
}

IRole* CCombineRole::GetMainRole()
{
	int nAmount = GetMemberAmount();
	if(nAmount > 0)
		return GetMemberByIndex(nAmount - 1);
	return NULL;
}
IRole* CCombineRole::GetMemberByIndex(int nIndex)
{
	CEudemon* pEudemon = m_setMember.GetObjByIndex(nIndex);
	return pEudemon ? pEudemon->QueryRole() : NULL;
}
IRole* CCombineRole::QueryMember(OBJID idRole)
{
	for(CAutoLinkSet<CEudemon>::Iterator it = m_setMember.NewEnum(); it.Next(); )	{	CEudemon* pEudemon = it;
		IF_OK(pEudemon)
		{
			if(pEudemon->GetID() == idRole)
				return pEudemon->QueryRole();
		}
	}
	return NULL;
}

bool CCombineRole::AddMember(IRole* pRole)
{
	CHECKF(pRole);
	CEudemon* pEudemon = NULL;
	if(!pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		return false;
	m_setMember.AddObj(pEudemon);
	pEudemon->m_bPart17 = true;
	return true;
}

void CCombineRole::DelMember(OBJID idRole)
{
	for(CAutoLinkSet<CEudemon>::Iterator it = m_setMember.NewEnum(); it.Next(); )	{	CEudemon* pEudemon = it;
		IF_OK(pEudemon)
		{
			if(pEudemon->GetID() == idRole)
			{
				pEudemon->m_bPart17 = false;
				break;
			}
		}
	}
	m_setMember.DelObj(idRole);
}
