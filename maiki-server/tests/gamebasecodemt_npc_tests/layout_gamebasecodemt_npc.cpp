#include <windows.h>
#include <stddef.h>
#include <string>
#include <vector>
#include <map>
#include "I_mydb.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "GameDbCode/GameRecord.h"
#undef	private
#undef	protected

static_assert(offsetof(CGameRecord, m_pRec) == 0x04, "");
static_assert(offsetof(CGameRecord, m_pDb) == 0x08, "");
static_assert(offsetof(CGameRecord, m_bSendOnUpdate) == 0x0C, "");
static_assert(sizeof(CGameRecord) == 0x10, "");
#endif
