#include "windows.h"
#include "define.h"
#include "Global.h"
#include "NpcWorld.h"
#include "I_mydb.h"

char				szTrackTable[]		= _TBL_TRACK;
IMagicTrackSet*		g_setMagicTrack		= NULL;
IMagicTypeSet*		g_setMagicType		= NULL;

bool CGlobal::Create()
{
	char szSQL[1024] = "";

	sprintf(szSQL, "SELECT * FROM %s", _TBL_TRACK);
	g_setMagicTrack	= CMagicTrackSet::CreateNew(true);
	IF_NOT(g_setMagicTrack && g_setMagicTrack->Create(szSQL, Database()))
		return false;

	sprintf(szSQL, "SELECT * FROM %s", _TBL_MAGICTYPE);
	g_setMagicType	= CMagicTypeSet::CreateNew(true);
	IF_NOT_(g_setMagicType && g_setMagicType->Create(szSQL, Database()))
		return false;

	return true;
}

void CGlobal::Release()
{
	SAFE_RELEASE(g_setMagicTrack);
	SAFE_RELEASE(g_setMagicType);
}