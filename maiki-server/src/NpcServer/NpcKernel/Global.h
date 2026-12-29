#if !defined(NPC_GLOBAL_H)
#define NPC_GLOBAL_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameData.h"
#include "T_SingleMap2.h"
#include "MagicType.h"

enum MAGICTRACKDATA{
	MAGICTRACKDATA_ID_	=0,
	MAGICTRACKDATA_ID_NEXT,
	MAGICTRACKDATA_DIR,
	MAGICTRACKDATA_STEP,
	MAGICTRACKDATA_ALT,
	MAGICTRACKDATA_ACTION,
	MAGICTRACKDATA_POWER,
	MAGICTRACKDATA_APPLY_MS,
};

char	szTrackTable[];
typedef CGameData<MAGICTRACKDATA, szTrackTable, szID>		CMagicTrackData;
typedef ISingleMap2<CMagicTrackData>	IMagicTrackSet;
typedef CSingleMap2<CMagicTrackData>	CMagicTrackSet;

inline IMagicTrackSet*	MagicTrackSet()			{ extern IMagicTrackSet* g_setMagicTrack; CHECKF(g_setMagicTrack); return g_setMagicTrack; }
inline IMagicTypeSet*	MagicTypeSet()			{ extern IMagicTypeSet* g_setMagicType; CHECKF(g_setMagicType); return g_setMagicType; }

inline CMagicTypeData*	QueryMagicType(OBJID idType)
{
	for(int i = 0; i < MagicTypeSet()->GetAmount(); i++)
	{
		CMagicTypeData* pType = MagicTypeSet()->GetObjByIndex(i);
		if(pType && pType->GetInt(MAGICTYPEDATA_ID_) == idType)
			return pType;
	}
	return NULL;
}

class CGlobal
{
public:
	virtual void	Release();
	virtual ~CGlobal()						{}
	bool			Create();
};

#endif