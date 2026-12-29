#include "LevExp.h"
#include "MapGroup.h"

char	szLevExpTable[] = "cq_levexp";
CLevExpSet::~CLevExpSet()
{
	for(MAP_LEVEXP::iterator it = m_setLevExp.begin(); it != m_setLevExp.end(); it++)
		if(it->second) it->second->Release();
}

bool CLevExpSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_levexp");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			int nType	= pRes->GetInt(LEVEXPDATA_TYPE);
			int nLevel	= pRes->GetInt(LEVEXPDATA_LEVEL);
			CHECKF(nType < 0xffff && nLevel < 0xffff);

			DWORD idKey = (nType << 16) | nLevel;
			CLevExpData* pData = CLevExpData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setLevExp[idKey] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CLevExpData* CLevExpSet::QueryLevExp(OBJID idType, int nLevel)
{
	CHECKF(idType < 0xffff && nLevel < 0xffff);

	DWORD idKey = (idType << 16) | nLevel;
	return m_setLevExp[idKey];
}

__int64 CLevExpSet::AdjustExp(IRole* pTarget, __int64 i64Exp, int nType, int nPercent)
{
	CHECKF(pTarget && nType < OVERADJUST_LAST);

	CUser* pUser = pTarget->QueryOwnerUser();
	CHECKF(pUser);

	if(nType == OVERADJUST_AUTO)
	{
		nType = OVERADJUST_ATK;
		if(pUser->QueryStatus(STATUS_XPFULL))
			nType = pUser->GetTeam() ? OVERADJUST_XPTEAM : OVERADJUST_XP;
	}

	CLevExpData* pLevExp = QueryLevExp(pTarget->GetEudemonQueryA(), pTarget->GetLev());
	if(!pLevExp)
	{
		if(pTarget->GetLev() < 200)
			::DataLogSave("Level experience: type[%u] level[%u] not found.", pTarget->GetEudemonQueryA(), pTarget->GetLev());
		return 0;
	}

	__int64	i64MaxExp	= 0;
	int		nOverAdj	= 0;
	switch(nType)
	{
	case OVERADJUST_ATK:
		i64MaxExp	= (__int64)pLevExp->GetInt(LEVEXPDATA_PERATK) * nPercent / 100;
		nOverAdj	= pLevExp->GetInt(LEVEXPDATA_OVERADJATK);
		break;
	case OVERADJUST_XP:
		i64MaxExp	= (__int64)pLevExp->GetInt(LEVEXPDATA_PERXP) * nPercent / 100;
		nOverAdj	= pLevExp->GetInt(LEVEXPDATA_OVERADJXP);
		break;
	case OVERADJUST_XPTEAM:
		i64MaxExp	= (__int64)pLevExp->GetInt(LEVEXPDATA_PERXPTEAM) * nPercent / 100;
		nOverAdj	= pLevExp->GetInt(LEVEXPDATA_OVERADJXPTEAM);
		break;
	case OVERADJUST_KILLBONUS:
		i64MaxExp	= (__int64)pLevExp->GetInt(LEVEXPDATA_PERKILLBONUS) * nPercent / 100;
		nOverAdj	= pLevExp->GetInt(LEVEXPDATA_OVERADJKILLBONUS);
		break;
	default:
		ASSERT(!"OverAdjust");
	}

	CHECKF(i64MaxExp > 0 && nOverAdj >= 0);

	if(i64Exp > i64MaxExp)
		return (i64Exp - i64MaxExp) * nOverAdj / 100 + i64MaxExp;

	return i64Exp;
}
