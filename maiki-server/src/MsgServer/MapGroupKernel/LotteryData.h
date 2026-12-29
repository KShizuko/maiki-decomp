#if !defined(MK_LOTTERYDATA_H)
#define MK_LOTTERYDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum LOTTERYDATA
{
	LOTTERYDATA_ID_=0,
	LOTTERYDATA_TYPE,
	LOTTERYDATA_RANK,
	LOTTERYDATA_CHANCE,
	LOTTERYDATA_PRIZE_NAME,
	LOTTERYDATA_PRIZE_ITEM,
	LOTTERYDATA_COLOR,
	LOTTERYDATA_HOLE_NUM,
	LOTTERYDATA_ADDITION_LEV,
	LOTTERYDATA_WARGHOSTEXP,
	LOTTERYDATA_FIRE_ATK,
	LOTTERYDATA_WIND_ATK,
	LOTTERYDATA_WATER_ATK,
	LOTTERYDATA_EARTH_ATK,
};
char	szLotteryTable[];
typedef	CGameData<LOTTERYDATA, szLotteryTable, szID>	CLotteryData;

class IDatabase;
class CLotteryDataSet
{
public:
	CLotteryDataSet();
	virtual ~CLotteryDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	int		SumChance	(int nType, int nRank);
	CLotteryData*	Pick	(int nType, int nRank, int nRand);

protected:
	typedef std::map<OBJID, CLotteryData*>	MAP_DATA;
	MAP_DATA	m_map;
};

#endif
