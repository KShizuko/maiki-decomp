#include "windows.h"
#include "common.h"
#include "AttribSynchroObj.h"
void CAttribSynchroObj::Add(int nAttrib)			{ m_setAttrib.push_back(nAttrib); }
int CAttribSynchroObj::Get(int nIndex)
{
	int nAmount = m_setAttrib.size();
	CHECKF(nIndex >= 0 && nIndex < nAmount);
	return m_setAttrib[nIndex];
}
