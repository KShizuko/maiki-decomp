#include "RoleInfoManager.h"
#include "BaseFunc.h"

bool CRoleInfoManager::Find(OBJID idRole)
{
	return m_setRoleInfo.find(idRole) != m_setRoleInfo.end();
}

void CRoleInfoManager::Insert(OBJID idRole)
{
	m_setRoleInfo.insert(std::map<OBJID, DWORD>::value_type(idRole, ::TimeGet(TIME_SECOND)));
}

void CRoleInfoManager::Erase(OBJID idRole)
{
	m_setRoleInfo.erase(idRole);
}
