#include <windows.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <map>
#include "I_mydb.h"
#include "AutoPtr.h"
typedef	unsigned long	OBJID;
const OBJID	ID_NONE = 0;

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "GameData.h"
#include "GameDbCode/GameRecord.h"
#include "GameDbCode/GameDatabase.h"
#include "MemDb/MD_Server.h"
#undef	private
#undef	protected
#include "DbCommon/DbCommon.h"
#include "GameDbCode/Svar.h"
#include "GameDbCode/DbFieldDef.h"
#include "GameDbCode/DbRecord.h"
#include "MemDb/MD_Lock.h"
#include "MemDb/MD_Table.h"
char	szLayoutTable[] = "t";
char	szLayoutKey[] = "k";
typedef	CGameData<int, szLayoutTable, szLayoutKey>	CLayoutGameData;

static_assert(sizeof(IDatabase) == 0x04, "");
static_assert(sizeof(IRecord) == 0x04, "");
static_assert(sizeof(IRecordset) == 0x04, "");
static_assert(offsetof(CLayoutGameData, m_pRecord) == 0x04, "");
static_assert(offsetof(CLayoutGameData, m_idKey) == 0x08, "");
static_assert(sizeof(CLayoutGameData) == 0x0C, "");
static_assert(sizeof(SOLID_BLOCK) == 0x0C, "");
static_assert(offsetof(SOLID_BLOCK, nFree) == 0x04, "");
static_assert(offsetof(SOLID_BLOCK, nUsed) == 0x08, "");
static_assert(sizeof(SVAR) == 0x10, "");
static_assert(offsetof(SVAR, szValue) == 0x04, "");
static_assert(offsetof(SVAR, pNext) == 0x08, "");
static_assert(offsetof(SVAR, pHashNext) == 0x0C, "");
static_assert(sizeof(DbField) == 0x18, "");
static_assert(offsetof(DbField, unk04) == 0x04, "");
static_assert(offsetof(DbField, offset) == 0x08, "");
static_assert(offsetof(DbField, length) == 0x0C, "");
static_assert(offsetof(DbField, type) == 0x10, "");
static_assert(offsetof(DbField, flags) == 0x14, "");
static_assert(offsetof(DbFieldDef, numFields) == 0x04, "");
static_assert(offsetof(DbFieldDef, field) == 0x08, "");
static_assert(sizeof(DbRecord) == 0x20, "");
static_assert(offsetof(DbRecord, fieldDef) == 0x04, "");
static_assert(offsetof(DbRecord, bOwnDef) == 0x08, "");
static_assert(offsetof(DbRecord, numFields) == 0x0C, "");
static_assert(offsetof(DbRecord, keyIndex) == 0x10, "");
static_assert(offsetof(DbRecord, data) == 0x14, "");
static_assert(offsetof(DbRecord, recLength) == 0x18, "");
static_assert(offsetof(DbRecord, updateFlags) == 0x1C, "");
static_assert(sizeof(CGameRecord) == 0x0C, "");
static_assert(offsetof(CGameRecord, m_pRec) == 0x04, "");
static_assert(offsetof(CGameRecord, m_pDb) == 0x08, "");
static_assert(sizeof(CGameConstRecord) == 0x08, "");
static_assert(offsetof(CGameConstRecord, m_pRec) == 0x04, "");
static_assert(sizeof(CGameRecordset) == 0x1C, "");
static_assert(offsetof(CGameRecordset, m_setRec) == 0x04, "");
static_assert(offsetof(CGameRecordset, m_pCursor) == 0x10, "");
static_assert(offsetof(CGameRecordset, m_iter) == 0x14, "");
static_assert(offsetof(CGameRecordset, m_pDb) == 0x18, "");
static_assert(sizeof(DbStatis) == 0x30, "");
static_assert(offsetof(DbStatis, dwSelect) == 0x20, "");
static_assert(offsetof(DbStatis, dwUpdate) == 0x24, "");
static_assert(offsetof(DbStatis, dwDelete) == 0x28, "");
static_assert(offsetof(DbStatis, dwInsert) == 0x2C, "");
static_assert(offsetof(CGameDatabase, m_mapStatis) == 0x04, "");
static_assert(offsetof(DB_INFO, szUser) == 0x20, "");
static_assert(offsetof(DB_INFO, szPassword) == 0x40, "");
static_assert(offsetof(DB_INFO, szDB) == 0x60, "");
static_assert(offsetof(DB_INFO, bInit) == 0x80, "");
static_assert(offsetof(CMD_Server, m_setTable) == 0x04, "");
static_assert(offsetof(CMD_Server, m_mapRecset) == 0x10, "");
static_assert(offsetof(CMemDb, m_pDb) == 0x04, "");
static_assert(offsetof(CMemDb, m_pServer) == 0x08, "");
static_assert(sizeof(CMemDb) == 0x0C, "");
static_assert(sizeof(LOCK) == 0x04, "");
static_assert(offsetof(RECSET, recs) == 0x04, "");
#endif
