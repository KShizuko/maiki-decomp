#include <math.h>
#include "DropRule_1.h"
#include "MapGroup.h"
#include "AINpc.h"
#include "User.h"
#include "GameMap.h"
#include "MapItem.h"
#include "MapManager.h"
#include "LotteryData.h"
#include "GameConfig.h"
#include "MyArray.h"

bool CDropRule_1::Create(PROCESS_ID idProcess, CMonster* pMonster)
{
	CHECKF(pMonster);

	m_idProcess	= idProcess;
	m_pMonster	= pMonster->QueryLink();
	return true;
}

bool CDropRule_1::Drop(IRole* pKiller)
{
	CHECKF(pKiller);
	CHECKF(m_pMonster);

	int nDropType = GetDropType(pKiller);
	if(nDropType == 0)
		return false;
	if(nDropType == 1)
	{
		for(int i = 0; i < 8; i++)
		{
			if(::RandGet(100) >= (int)(100.0 / pow(3.0, i)))
				return false;
			if(!DropEquipByWeight(pKiller))
				return false;
		}
		return true;
	}
	if(nDropType == 2)
		return DropSpecial(pKiller);

	return DropByType(pKiller, nDropType);
}

bool CDropRule_1::DropSpecial(IRole* pKiller)
{
	CHECKF(pKiller);
	CHECKF(m_pMonster);

	CMonsterTypeData* pType = MonsterType()->GetObj(m_pMonster->GetType());
	if(!pType)
		return false;
	CUser* pUser = pKiller->QueryOwnerUser();
	if(!pUser)
		return false;

	ItemInfoStruct	info = {0};
	if(!MakeLotteryItem(&info, pUser, pType->GetInt(NPCTYPEDATA(71)), 0))
		return false;

	return DropItem(&info, pKiller);
}

bool CDropRule_1::DropByType(IRole* pKiller, int nType)
{
	CHECKF(pKiller);
	CHECKF(m_pMonster);

	int nGroup = 0;
	switch(nType)
	{
	case 3:		nGroup	= 1;	break;
	case 4:		nGroup	= 30;	break;
	case 5:		nGroup	= 40;	break;
	case 6:		nGroup	= 50;	break;
	case 7:		nGroup	= 60;	break;
	case 8:		nGroup	= 70;	break;
	case 9:		nGroup	= 80;	break;
	case 10:	nGroup	= 10;	break;
	case 11:	nGroup	= 20;	break;
	case 12:	nGroup	= 90;	break;
	default:
		return false;
	}

	ItemInfoStruct	info = {0};
	if(nGroup > 0 && nGroup < 30 || nGroup >= 90 && nGroup <= 99)
	{
		int nSum = DropRuleDataSet()->SumChance(nGroup);
		CDropRuleData* pRule = DropRuleDataSet()->Pick(nGroup, ::RandGet(nSum));
		if(!pRule)
			return false;
		OBJID idItem = pRule->GetInt(DROPRULEDATA_ITEMTYPE_ID);
		if(idItem == ID_NONE)
			return false;
		CHECKF(ItemType()->GetInfo(idItem, &info));
	}
	else
	{
		int nSum = DropRuleDataSet()->SumChance(nGroup);
		CDropRuleData* pRule = DropRuleDataSet()->Pick(nGroup, ::RandGet(nSum));
		if(!pRule)
			return false;
		int nBase = pRule->GetInt(DROPRULEDATA_ITEMTYPE_ID) * 1000;
		if(nBase == 0)
			return false;
		MakeItem(&info, pRule, nType, nBase, m_pMonster->GetLev());
	}

	return DropItem(&info, pKiller);
}

bool CDropRule_1::DropEquipByWeight(IRole* pKiller)
{
	CHECKF(pKiller);
	CHECKF(m_pMonster);

	int nCount = m_setChance.size();
	if(nCount < 10)
		return false;
	int nSum = 0;
	for(int i = 0; i < nCount; i++)
		nSum += m_setChance[i];

	int nRand = ::RandGet(nSum);
	int nAcc = 0;
	for(int i = 0; i < nCount; i++)
	{
		nAcc += m_setChance[i];
		if(nRand < nAcc)
		{
			if(i == nCount - 1)
				return DropSpecial(pKiller);
			return DropByType(pKiller, i + 3);
		}
	}
	return false;
}

int CDropRule_1::GetDropType(IRole* pKiller)
{
	CHECKF(pKiller);
	CHECKF(m_pMonster);

	m_setChance.clear();
	CMonsterTypeData* pType = MonsterType()->GetObj(m_pMonster->GetType());
	if(!pType)
		return 0;

	int nMul = 1;
	if(CMonster::GetNameType(pKiller->GetLev(), m_pMonster->GetLev()) == NAME_GREEN && pType->GetInt(NPCTYPEDATA(72)) == 0)
		nMul = 4;
	int nRand = ::RandGet(nMul * 12000);

	CMyArray<int, 10>	setChance;
	setChance[0]	= 40;
	setChance[1]	= 28;
	setChance[2]	= 4;
	setChance[3]	= 16;
	setChance[4]	= 4;
	setChance[5]	= 16;
	setChance[6]	= 12;
	setChance[7]	= 15;
	setChance[8]	= 25;
	setChance[9]	= 10000;
	int nSum = 0;
	for(int i = 0; i < 10; i++)
	{
		nSum += setChance[i];
		m_setChance.push_back(setChance[i]);
	}

	int nExplode	= __max(0, ::MulDiv(nSum / 15, 100 + pType->GetInt(NPCTYPEDATA(69)), 100));
	int nSpecial	= __max(0, ::MulDiv(0, 100 + pType->GetInt(NPCTYPEDATA(70)), 100));
	int nFirst		= nExplode + nSpecial * 2;
	m_setChance.push_back(0);
	for(int k = 0; k < 9; k++)
		setChance[k]	= __max(0, ::MulDiv(setChance[k], 100 + pType->GetInt(NPCTYPEDATA(60 + k)), 100));

	int nTotal = 0;
	for(int i = 0; i < 10; i++)
		nTotal += setChance[i];
	int nEnd = __max(0, nTotal) + nFirst;

	if(nRand < nExplode)
		return 1;
	if(nRand < nFirst)
		return 2;
	if(nRand >= nEnd)
		return 0;

	int nAcc = nFirst;
	for(int i = 0; i < 10; i++)
	{
		nAcc += setChance[i];
		if(nRand < nAcc)
			return i + 3;
	}
	return 0;
}

bool CDropRule_1::DropItem(ItemInfoStruct* pInfo, IRole* pKiller)
{
	CHECKF(m_pMonster);
	if(!pInfo)
		return false;

	POINT	pos;
	pos.x	= m_pMonster->GetPosX();
	pos.y	= m_pMonster->GetPosY();
	if(!m_pMonster->GetMap()->FindDropItemCell(2, &pos))
		return true;

	CMapItem* pMapItem = CMapItem::CreateNew();
	if(!pMapItem)
		return true;

	OBJID idOwner = ID_NONE;
	if(pKiller && pKiller->QueryOwnerUser())
		idOwner	= pKiller->QueryOwnerUser()->GetID();
	pInfo->id	= ID_NONE;
	if(!pMapItem->Create(MapManager()->SpawnMapItemID(), m_pMonster->GetMap(), pos, pInfo, idOwner))
	{
		pMapItem->ReleaseByOwner();
		return true;
	}

	if(MapManager()->QueryMapItemSet()->AddObj(pMapItem))
	{
		m_pMonster->GetName();
		m_pMonster->GetType();
	}
	if(pMapItem->IsNonsuchItem() && pMapItem->GetInfo())
	{
		m_pMonster->GetName();
		m_pMonster->GetType();
	}
	return true;
}

int CDropRule_1::GetGradeByLev(int nType, int nLev)
{
	switch(nType)
	{
	case 4:
		{
			int	setLev[18] = { 14, 18, 21, 25, 31, 36, 41, 45, 51, 56, 60, 66, 71, 75, 81, 85, 90, 92 };
			int i;
			for(i = 0; i < 18; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 17)
				i = 17;
			return i;
		}
		break;
	case 5:
		{
			int	setLev[10] = { 25, 30, 40, 45, 50, 60, 65, 75, 80, 85 };
			int i;
			for(i = 0; i < 10; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 9)
				i = 9;
			return i;
		}
		break;
	case 6:
		{
			int	setLev[10] = { 15, 25, 35, 45, 55, 60, 70, 75, 85, 93 };
			int i;
			for(i = 0; i < 10; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 9)
				i = 9;
			return i;
		}
		break;
	case 7:
		{
			int	setLev[10] = { 25, 33, 39, 45, 54, 60, 69, 75, 85, 91 };
			int i;
			for(i = 0; i < 10; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 9)
				i = 9;
			return i;
		}
		break;
	case 8:
		{
			int	setLev[10] = { 28, 32, 43, 48, 53, 63, 68, 78, 83, 88 };
			int i;
			for(i = 0; i < 10; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 9)
				i = 9;
			return i;
		}
		break;
	case 9:
		{
			int	setLev[10] = { 27, 34, 42, 47, 57, 64, 72, 77, 85, 91 };
			int i;
			for(i = 0; i < 10; i++)
			{
				if(nLev < setLev[i])
					break;
			}
			if(i > 9)
				i = 9;
			return i;
		}
		break;
	}
	return 0;
}

int CDropRule_1::GetQuality(CDropRuleData* pRule)
{
	if(!pRule)
		return 0;

	int	setChance[5];
	for(int i = 0; i < 5; i++)
		setChance[i]	= pRule->GetInt(DROPRULEDATA(DROPRULEDATA_QUALITY0 + i));
	int nSum = 0;
	for(int i = 0; i < 5; i++)
		nSum += setChance[i];
	int nRand = ::RandGet(nSum);
	int nAcc = 0;
	for(int i = 0; i < 5; i++)
	{
		nAcc += setChance[i];
		if(nRand < nAcc)
			return i;
	}
	return 0;
}

int CDropRule_1::GetHoles(CDropRuleData* pRule, int nType)
{
	if(!pRule)
		return 0;

	int nNone = pRule->GetInt(DROPRULEDATA_GEM_NONE);
	if(::RandGet(nNone + pRule->GetInt(DROPRULEDATA_GEM)) < nNone)
		return 0;
	if(nType < 6 || nType > 9)
		return 0;
	return ::RandGet(100) == 1 ? 2 : 1;
}

int CDropRule_1::GetAdditionLev(CDropRuleData* pRule)
{
	if(!pRule)
		return 0;

	int nNone = pRule->GetInt(DROPRULEDATA_ADDITION_NONE);
	if(::RandGet(nNone + pRule->GetInt(DROPRULEDATA_ADDITION)) < nNone)
		return 0;
	int nLev = 1;
	while(::RandGet(4) == 1 && ++nLev < 12)
		;
	return nLev;
}

int CDropRule_1::GetEudemonAtk(CDropRuleData* pRule)
{
	if(!pRule)
		return 0;

	int nNone = pRule->GetInt(DROPRULEDATA_EUDEMON_ATK_NONE);
	if(::RandGet(nNone + pRule->GetInt(DROPRULEDATA_EUDEMON_ATK)) < nNone)
		return 0;
	int nRand = ::RandGet(10000);
	if(nRand < 1)
		return 8;
	if(nRand < 101)
		return 5;
	if(nRand < 3101)
		return 3;
	return 2;
}

bool CDropRule_1::IsIdentify(CDropRuleData* pRule)
{
	if(!pRule)
		return false;

	int nNone = pRule->GetInt(DROPRULEDATA_IDENTIFY_NONE);
	return ::RandGet(nNone + pRule->GetInt(DROPRULEDATA_IDENTIFY)) >= nNone;
}

int CDropRule_1::GetDuraPercent()
{
	return ::RandGet(40) + 30;
}

bool CDropRule_1::MakeItem(ItemInfoStruct* pInfo, CDropRuleData* pRule, int nType, int nBase, int nMonsterLev)
{
	if(!pRule || !nBase)
		return false;

	ItemInfoStruct&	info	= *pInfo;
	memset(pInfo, 0, sizeof(ItemInfoStruct));
	int nQuality	= GetQuality(pRule);
	int nAddition	= GetAdditionLev(pRule);
	int nHoles		= GetHoles(pRule, nType);
	int nSort		= CItem::GetItemSort(nBase);
	if(nSort != 4 && nSort != -1 && nHoles > 0)
	{
		nQuality	= 3;
		nAddition	= 12;
	}
	OBJID idItemType = nBase + nQuality + GetGradeByLev(nType, nMonsterLev) * 10;
	CHECKF(ItemType()->GetInfo(idItemType, &info));

	info.id			= ID_NONE;
	info.idOwner	= ID_NONE;
	info.idPlayer	= ID_NONE;
	info.idType		= idItemType;
	if(nHoles == 1)
		info.nGem1	= 255;
	else if(nHoles == 2)
	{
		info.nGem1	= 255;
		info.nGem2	= 255;
	}
	info.nMagic3	= nAddition;
	info.ucEudemonAttack1	= GetEudemonAtk(pRule);
	info.ucEudemonAttack2	= GetEudemonAtk(pRule);
	info.ucEudemonAttack3	= GetEudemonAtk(pRule);
	info.ucEudemonAttack4	= GetEudemonAtk(pRule);
	if(IsIdentify(pRule))
		info.nIdent	&= ~1;
	else
		info.nIdent	|= 1;
	info.nAmount	= (UINT)(GetDuraPercent() * info.nAmountLimit) / 100;
	return true;
}

bool CDropRule_1::MakeLotteryItem(ItemInfoStruct* pInfo, CUser* pUser, int nGroup, int nColor)
{
	if(!pUser)
		return false;
	if(!pUser->QueryUserData())
		return false;

	if(!ConfigSet()->BuildGroup(nGroup))
		return false;
	DWORD	setInfo[3];
	if(!ConfigSet()->GetGroupRange(nGroup, setInfo))
		return false;
	int nRank = ConfigSet()->RandGroupType(nGroup, ::RandGet(setInfo[2])) % 10;

	int nSum = LotteryDataSet()->SumChance(nGroup, nRank);
	if(nSum == 0)
		return false;
	CLotteryData* pData = LotteryDataSet()->Pick(nGroup, nRank, ::RandGet(nSum));
	if(!pData)
		return false;
	if(nColor > 0 && pData->GetInt(LOTTERYDATA_COLOR) != nColor)
	{
		pData = LotteryDataSet()->Pick(nGroup, nRank, ::RandGet(nSum));
		if(!pData)
			return false;
	}
	OBJID idItemType = pData->GetInt(LOTTERYDATA_PRIZE_ITEM);
	if(idItemType == ID_NONE)
		return false;

	ItemInfoStruct&	info	= *pInfo;
	CHECKF(ItemType()->GetInfo(idItemType, &info));

	info.nIdent	&= ~1;
	switch(pData->GetInt(LOTTERYDATA_HOLE_NUM))
	{
	case 1:
		info.nGem1	= 255;
		info.nGem2	= 0;
		break;
	case 2:
		info.nGem1	= 255;
		info.nGem2	= 255;
		break;
	case 0:
		info.nGem1	= 0;
		break;
	}
	int nAddition = pData->GetInt(LOTTERYDATA_ADDITION_LEV);
	if(nAddition > 0)
		info.nMagic3	= nAddition;
	DWORD dwWarGhostExp = pData->GetInt(LOTTERYDATA_WARGHOSTEXP);
	if(dwWarGhostExp != 0)
		info.dwWarGhostExp	= dwWarGhostExp;
	int nEarthAtk = pData->GetInt(LOTTERYDATA_EARTH_ATK);
	if(nEarthAtk)
		info.ucEudemonAttack1	= nEarthAtk;
	int nWaterAtk = pData->GetInt(LOTTERYDATA_WATER_ATK);
	if(nWaterAtk)
		info.ucEudemonAttack2	= nWaterAtk;
	int nFireAtk = pData->GetInt(LOTTERYDATA_FIRE_ATK);
	if(nFireAtk)
		info.ucEudemonAttack3	= nFireAtk;
	int nWindAtk = pData->GetInt(LOTTERYDATA_WIND_ATK);
	if(nWindAtk)
		info.ucEudemonAttack4	= nWindAtk;
	return true;
}
