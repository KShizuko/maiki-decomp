#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <list>
#include <map>
#include <string>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "define.h"
#include "I_mydb.h"
#include "MultiObjSet.h"
#include "SingleMap64.h"
#include "EventPack.h"
#include "GameBlock.h"
#include "RoleManager.h"
#include "MagicType.h"
#include "MagicData.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

#ifdef	NDEBUG
static_assert(sizeof(CGameBlock) == 0x0C && offsetof(CGameBlock, m_pSet) == 4 && offsetof(CGameBlock, m_bDormancy) == 8, "");
static_assert(sizeof(CMultiObjSet<IMapThing>) == 0x14 && offsetof(CMultiObjSet<IMapThing>, m_bOwner) == 0x10, "");
class CMkSyntheticData
{
public:
	static CMkSyntheticData*	CreateNew()					{ return NULL; }
	bool	Create(IRecordset* pRes)						{ return false; }
	int		GetInt(int idx)									{ return 0; }
	void	ReleaseByOwner()								{}
};
typedef	CSingleMap64<CMkSyntheticData, int, 1, 2>	CMkSingleMap64;
static_assert(offsetof(CMkSingleMap64, m_bOwner) == 4 && offsetof(CMkSingleMap64, m_map) == 8, "");
static_assert(offsetof(CRoleManager, m_setRole) == 0x04, "");
static_assert(sizeof(ST_TRACK) == 0x10, "");
static_assert(sizeof(CMagicTypeData) == 0x20 && offsetof(CMagicTypeData, m_pData) == 4 && offsetof(CMagicTypeData, m_setTrackS) == 8 && offsetof(CMagicTypeData, m_setTrackT) == 0x14, "");
static_assert(MAGICTYPEDATA_TYPE == 1 && MAGICTYPEDATA_NAME == 3 && MAGICTYPEDATA_AUTO_LEARN_PROB == 42, "");
static_assert(sizeof(IMagicData) == 0x10 && offsetof(IMagicData, m_pType) == 4 && offsetof(IMagicData, m_tDelay) == 8, "");
static_assert(MAGICDATA_OWNERID == 1 && MAGICDATA_OLD_LEVEL == 6 && MAGICTYPEDATA_OFFSET == 100, "");
#endif
