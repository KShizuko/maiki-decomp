#include "AINpc.h"
#include <list>
#include <new>

typedef	std::list<CMonster*>	MONSTER_POOL;
MONSTER_POOL	g_setMonsterPool;

CMonster* CMonster::CreateNew()
{
	if(g_setMonsterPool.empty())
		return new CMonster;

	CMonster* pMonster = g_setMonsterPool.front();
	g_setMonsterPool.pop_front();
#pragma push_macro("new")
#undef new
	return ::new(pMonster) CMonster;
#pragma pop_macro("new")
}

void CMonster::PoolGiveBack(CMonster* pMonster)
{
	g_setMonsterPool.push_front(pMonster);
}

void CMonster::PoolDestroy()
{
	for(MONSTER_POOL::iterator it = g_setMonsterPool.begin(); it != g_setMonsterPool.end(); it++)
#ifdef _DEBUG
		::operator delete(*it);
#else
		CMonster::operator delete(*it);
#endif
	g_setMonsterPool.clear();
}
