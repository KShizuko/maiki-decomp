#include <windows.h>
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <map>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "define.h"
#include "protocol.h"
#include "I_Shell.h"
#include "DBThread.h"
#include "MapGroupThread.h"
#include "WorldThread.h"
#include "SocketThread.h"
#include "DbKernel/DbKernel.h"
#include "ServerSetting.h"
#undef	private
#undef	protected

static_assert(offsetof(CDBThread, m_tNextClock) == 0x0C && offsetof(CDBThread, m_pDbKernel) == 0x10 && offsetof(CDBThread, m_pMsgPort) == 0x14, "");
static_assert(offsetof(CDBThread, m_hMutexThread) == 0x18 && sizeof(CDBThread) == 0x1C, "");
static_assert(offsetof(CMapGroupThread, m_tNextClock) == 0x0C && offsetof(CMapGroupThread, m_pMapGroup) == 0x10 && offsetof(CMapGroupThread, m_pMsgPort) == 0x14, "");
static_assert(offsetof(CMapGroupThread, m_hMutexThread) == 0x18 && sizeof(CMapGroupThread) == 0x1C, "");
static_assert(offsetof(CWorldThread, m_tNextClock) == 0x0C && offsetof(CWorldThread, m_pWorld) == 0x10 && offsetof(CWorldThread, m_pMsgPort) == 0x14, "");
static_assert(offsetof(CWorldThread, m_hMutexThread) == 0x18 && sizeof(CWorldThread) == 0x1C, "");
static_assert(offsetof(CSocketThread, m_tProcessSocket) == 0x0C && offsetof(CSocketThread, m_tPipeFull) == 0x14 && offsetof(CSocketThread, m_tNextClock) == 0x1C, "");
static_assert(offsetof(CSocketThread, m_pServerSocket) == 0x20 && offsetof(CSocketThread, m_pMsgPort) == 0x24 && offsetof(CSocketThread, m_tAccept) == 0x28, "");
static_assert(offsetof(CSocketThread, m_tReadIni) == 0x30 && offsetof(CSocketThread, m_nAcceptMS) == 0x38 && offsetof(CSocketThread, m_tNextSocket) == 0x3C, "");
static_assert(offsetof(CSocketThread, m_hMutexThread) == 0x40 && sizeof(CSocketThread) == 0x44, "");
static_assert(sizeof(CTimeOutMS) == 8 && sizeof(CTimeOut) == 8, "");

static_assert(offsetof(USERINFO, idUser) == 0x00 && offsetof(USERINFO, tCreate) == 0x04 && offsetof(USERINFO, setKey) == 0x08 && sizeof(USERINFO) == 0x14, "");
static_assert(offsetof(CDBKernel, m_setInfo) == 0x04, "");
const size_t	DBKERNEL_MAP_DELTA	= 0x0C - sizeof(CDBKernel::INFO_SET);
static_assert(offsetof(CDBKernel, m_nTimeoutRelease) + DBKERNEL_MAP_DELTA == 0x10 && offsetof(CDBKernel, m_idProcess) + DBKERNEL_MAP_DELTA == 0x14, "");
static_assert(offsetof(CDBKernel, m_pMsgPort) + DBKERNEL_MAP_DELTA == 0x18 && offsetof(CDBKernel, m_pDb) + DBKERNEL_MAP_DELTA == 0x1C && sizeof(CDBKernel) + DBKERNEL_MAP_DELTA == 0x20, "");

static_assert(offsetof(SERVER_SETTING, szAccountIP) == 0x00 && offsetof(SERVER_SETTING, szServerName) == 0x10 && offsetof(SERVER_SETTING, szLoginName) == 0x20, "");
static_assert(offsetof(SERVER_SETTING, szPassword) == 0x30 && offsetof(SERVER_SETTING, nAccountPort) == 0x40 && offsetof(SERVER_SETTING, szDbServer) == 0x44, "");
static_assert(offsetof(SERVER_SETTING, szDbUser) == 0x54 && offsetof(SERVER_SETTING, szDbPassword) == 0x74 && offsetof(SERVER_SETTING, szDbName) == 0x94, "");
static_assert(offsetof(SERVER_SETTING, setMaxPlayer) == 0xA4 && offsetof(SERVER_SETTING, nListenPort) == 0xC0 && offsetof(SERVER_SETTING, bShellDat) == 0xC4, "");
static_assert(sizeof(SERVER_SETTING) == 0xC8 && SETTING_SERVERNAME == 0x10, "");
#endif
