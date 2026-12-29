#if !defined(MK_DROPRULE_1_H__INCLUDED_)
#define MK_DROPRULE_1_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "AutoLink.h"
#include "ItemType.h"
#include "DropRuleData.h"
#include <vector>

class CMonster;
class CUser;
class IRole;

class CDropRule_1
{
public:
	CDropRule_1()						{ m_idProcess = ID_NONE; m_setChance.clear(); }
	virtual ~CDropRule_1()				{}
	virtual void	Release()		{ delete this; }

public:
	bool	Create			(PROCESS_ID idProcess, CMonster* pMonster);
	bool	Drop			(IRole* pKiller);

protected:
	bool	DropSpecial			(IRole* pKiller);
	bool	DropByType			(IRole* pKiller, int nType);
	bool	DropEquipByWeight	(IRole* pKiller);
	int		GetDropType			(IRole* pKiller);
	bool	DropItem			(ItemInfoStruct* pInfo, IRole* pKiller);
	int		GetGradeByLev		(int nType, int nLev);
	int		GetQuality			(CDropRuleData* pRule);
	int		GetHoles			(CDropRuleData* pRule, int nType);
	int		GetAdditionLev		(CDropRuleData* pRule);
	int		GetEudemonAtk		(CDropRuleData* pRule);
	bool	IsIdentify			(CDropRuleData* pRule);
	int		GetDuraPercent		();
	bool	MakeItem			(ItemInfoStruct* pInfo, CDropRuleData* pRule, int nType, int nBase, int nMonsterLev);
	bool	MakeLotteryItem		(ItemInfoStruct* pInfo, CUser* pUser, int nGroup, int nColor);

protected:
	CAutoLink<CMonster>		m_pMonster;
	PROCESS_ID				m_idProcess;
	std::vector<int>		m_setChance;
};

#endif
