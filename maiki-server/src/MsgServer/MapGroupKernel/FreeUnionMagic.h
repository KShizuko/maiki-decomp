#if !defined(FREEUNIONMAGIC_H)
#define FREEUNIONMAGIC_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "GameData.h"
#include "GameObjSet.h"
#include "GameObj.h"

enum FREEUNIONMAGICDATA {
	FREEUNIONMAGICDATA_ID_=0,
	FREEUNIONMAGICDATA_OWNERID=1,
	FREEUNIONMAGICDATA_MAGIC1,
	FREEUNIONMAGICDATA_MAGIC2,
	FREEUNIONMAGICDATA_MAGIC3,
	FREEUNIONMAGICDATA_MAGIC4,
};
char	szFreeUnionMagicTable[];
typedef	CGameData<FREEUNIONMAGICDATA, szFreeUnionMagicTable, szID>		CFreeUnionMagic;
typedef	IGameObjSet<CFreeUnionMagic>		IFreeUnionMagicSet;
class CFreeUnionMagicSet : public CGameObjSet<CFreeUnionMagic>
{
public:
	CFreeUnionMagicSet() : CGameObjSet<CFreeUnionMagic>(true) {}
	static CFreeUnionMagicSet*	CreateNew()	{ return new CFreeUnionMagicSet; }
};

#endif
