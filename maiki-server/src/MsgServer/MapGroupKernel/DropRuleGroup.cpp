#include "common.h"
#include "basefunc.h"

#include "DropRuleGroup.h"

char	szDropItemRuleTable[]	= _TBL_DROPITEMRULE;
MYHEAP_IMPLEMENTATION(CDropRuleGroup,s_heap)

const int _DROP_CHANCE_PRECISION	= 10000000;

CDropRuleGroup::CDropRuleGroup()
{
	m_idRuleGroup	= ID_NONE;
	m_setRule		= NULL;
}

CDropRuleGroup::~CDropRuleGroup()
{
	Destroy();
}

bool	CDropRuleGroup::Create(OBJID	idRuleGroup, IDatabase*	pDb)
{
	CHECKF(pDb);

	m_idRuleGroup	= idRuleGroup;
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s where group_id=%u order by ruleid", _TBL_DROPITEMRULE, idRuleGroup);
	m_setRule	= CSingleObjSet2<CDropItemRuleData>::CreateNew(true);

	CHECKF(m_setRule);
	m_setRule->Create(szSQL, pDb);
	return true;
}
void	CDropRuleGroup::Destroy()
{
	SAFE_RELEASE (m_setRule);
}

bool	CDropRuleGroup::LoadInfo(IRecordset*	pRes)
{
	CHECKF(pRes);
	return true;
}
OBJID	CDropRuleGroup::GetDropItem(int nPercent)
{
	vector<int>	setSegment;
	int	nTotal = 0;
	for (int i = 0; i < m_setRule->GetAmount(); i++)
	{
		CDropItemRuleData*	pData = m_setRule->GetObjByIndex(i);
		IF_OK (pData)
		{
			nTotal	+= ::MulDiv(pData->GetInt(DROPITEMRULEDATA_CHANCE), nPercent, 100);
			setSegment.push_back(nTotal);
		}
	}

	CHECKF (setSegment.size() == m_setRule->GetAmount());
	if (setSegment.empty())	return ID_NONE;
	int	nRand	= ::RandGet(_DROP_CHANCE_PRECISION, false);
	int	nLast	= 0;
	UINT	j;
	for (j = 0; j < setSegment.size(); j++)
	{
		if (nLast <= nRand && nRand < setSegment[j])
			break;
		nLast	= setSegment[j];
	}
	if (j >= setSegment.size())
		return ID_NONE;
	OBJID	idItem	= ID_NONE;
	vector<OBJID>	setItem;
	CDropItemRuleData*	pData = m_setRule->GetObjByIndex(j);
	IF_OK (pData)
	{
		for (int k = 0; k < _MAX_DROPRULE_ITEM; k++)
		{
			OBJID	id	= pData->GetInt((DROPITEMRULEDATA)(DROPITEMRULEDATA_ITEM0 + k));
			if (id != ID_NONE)
				setItem.push_back(id);
		}
		if (!setItem.empty())
			idItem	= setItem[::RandGet(setItem.size(), false)];
	}
	return idItem;
}
