#if !defined(MK_EUDEMONPRIZEDATASET_H)
#define MK_EUDEMONPRIZEDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum EUDPRIZEDATA
{
	EUDPRIZEDATA_ID_=0,
	EUDPRIZEDATA_BONUS_TYPE,
	EUDPRIZEDATA_WINNER_ID,
	EUDPRIZEDATA_WINNER_STAR,
	EUDPRIZEDATA_PLAYER_ID,
	EUDPRIZEDATA_DATE,
	EUDPRIZEDATA_DESCRIPT,
	EUDPRIZEDATA_WINNER_TYPE,
	EUDPRIZEDATA_ACTION,
};
char	szEudPrizeTable[];
typedef	CGameData<EUDPRIZEDATA, szEudPrizeTable, szID>	CEudPrizeData;

class IDatabase;
class CEudemonPrizeSet
{
public:
	CEudemonPrizeSet()		{}
	~CEudemonPrizeSet();
	void	Release()		{ delete this; }

public:
	bool	Create		(IDatabase* pDb);
	CEudPrizeData*	QueryPrize	(OBJID idWinner)		{ return m_setPrize[idWinner]; }
	static int	GetPrizeAmount	(int nBonusType);

protected:
	typedef std::map<OBJID, CEudPrizeData*>	MAP_PRIZE;
	MAP_PRIZE	m_setPrize;
};

#endif
