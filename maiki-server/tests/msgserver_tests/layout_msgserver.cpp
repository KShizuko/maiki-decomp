#include <windows.h>
#include <stddef.h>
#include <time.h>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "typedef.h"
#include "define.h"
#include "networkdef.h"
#include "protocol.h"
#include "I_Shell.h"
#include "INetMsgProxy.h"
#undef	private
#undef	protected

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(time_t) == 4, "");

static_assert(sizeof(SOCKET_ID) == 2 && (SOCKET_ID)-1 < 0, "");

static_assert(offsetof(STAT_STRUCT, nMaxSocketMS) == 0x28 && offsetof(STAT_STRUCT, nMaxPlayers) == 0x90, "");
static_assert(offsetof(STAT_STRUCT, nLoginPlayers) == 0x98 && offsetof(STAT_STRUCT, nLogoutPlayers) == 0x9C, "");
static_assert(offsetof(STAT_STRUCT, nSocketBytes) == 0xA0 && offsetof(STAT_STRUCT, nPacketID) == 0xB0 && offsetof(STAT_STRUCT, setDebug) == 0xB4, "");
static_assert(sizeof(STAT_STRUCT) == 200, "");
static_assert(STAT_MAX_MAPGROUP == 5, "");

static_assert(offsetof(ST_CONFIG, MAPGROUP_SIZE) == 0 && sizeof(ST_CONFIG) == 0x120, "");

static_assert(offsetof(CLIENTMSG_PACKET0, idSocket) == 0x00 && offsetof(CLIENTMSG_PACKET0, idPacket) == 0x04, "");
static_assert(offsetof(CLIENTMSG_PACKET0, dwPeerIP) == 0x08 && offsetof(CLIENTMSG_PACKET0, nSize) == 0x0C && offsetof(CLIENTMSG_PACKET0, buf) == 0x10, "");
static_assert(offsetof(NPCMSG_PACKET0, idNpc) == 0x00 && offsetof(NPCMSG_PACKET0, idPacket) == 0x04 && offsetof(NPCMSG_PACKET0, nSize) == 0x08 && offsetof(NPCMSG_PACKET0, buf) == 0x0C, "");
static_assert(offsetof(SENDCLIENTMSG_PACKET0, idPacket) == 0x04 && offsetof(SENDCLIENTMSG_PACKET0, nSize) == 0x08 && offsetof(SENDCLIENTMSG_PACKET0, buf) == 0x0C, "");
static_assert(offsetof(SENDNPCMSG_PACKET0, idPacket) == 0x04 && offsetof(SENDNPCMSG_PACKET0, nSize) == 0x08 && offsetof(SENDNPCMSG_PACKET0, buf) == 0x0C, "");
static_assert(offsetof(TRANSMSG_PACKET0, idNpc) == 0x04 && offsetof(TRANSMSG_PACKET0, idPacket) == 0x08 && offsetof(TRANSMSG_PACKET0, nSize) == 0x0C, "");
static_assert(offsetof(TRANSMSG_PACKET0, nTrans) == 0x10 && offsetof(TRANSMSG_PACKET0, buf) == 0x14, "");
static_assert(offsetof(CHANGE_USERDATA, nData) == 0x04 && sizeof(CHANGE_USERDATA) == 8, "");
static_assert(offsetof(ST_LOGIN, idUser) == 0x04 && sizeof(ST_LOGIN) == 8, "");
static_assert(offsetof(CProtocolMsgStruct, idPacket) == 0x02 && offsetof(CProtocolMsgStruct, pMsg) == 0x04 && PROTOCOL_MSG_HEADSIZE == 4, "");
static_assert(offsetof(CProtocolNpcMsgStruct, idNpc) == 0x04 && offsetof(CProtocolNpcMsgStruct, pMsg) == 0x08 && PROTOCOL_NPCMSG_HEADSIZE == 8, "");

static_assert(MSGPORT_SHELL == 0 && MSGPORT_DBSERVICE == 1 && MSGPORT_SOCKET == 2 && MSGPORT_WORLD == 3 && MSGPORT_MAPGROUP_FIRST == 4, "");
static_assert(MAX_PACKETSIZE == 0x400 && MAX_MESSAGESIZE == 0x418 && SHELL_MESSAGESIZE == 0x1018, "");
static_assert(SOCKET_SENDBUFSIZE == 0x20000 && SOCKET_NPCBUFSIZE == 0x40000 && SOCKET_ACCOUNTBUFSIZE == 0x8000, "");
static_assert(OBJ_USER == 0x100001 && OBJ_MONSTER == 0x100002 && OBJ_ITEM == 0x100004 && OBJ_MAP == 0x100008 && OBJ_FRIEND == 0x100010, "");
static_assert(OBJ_NPC == 0x100040 && OBJ_MAPITEM == 0x100080 && OBJ_SYN == 0x100100 && OBJ_BOOTH == 0x100200 && OBJ_TRAP == 0x100400 && OBJ_TUTOR == 0x100800, "");
static_assert(NPCSERVER_VERSION == 0x3ADE68B1 && NPCSERVER_VERSION_RELOGIN == 0x3ADE68B2, "");
static_assert(_MSG_RESUMEPLAYER == 1053, "");

static_assert(sizeof(ISocketKernel) == 4 && sizeof(IWorld) == 4 && sizeof(IMapGroup) == 4 && sizeof(IDBService) == 4, "");
static_assert(sizeof(INetMsgProxy) == 4 && sizeof(ISocket) == 4, "");
static_assert(offsetof(CreateSyndicateInfo, szLeaderTitle) == 0x114 && offsetof(CreateSyndicateInfo, nMemberTitle) == 0x124 && offsetof(CreateSyndicateInfo, idLeader) == 0x128 && offsetof(CreateSyndicateInfo, szLeader) == 0x12C, "");
static_assert(offsetof(CreateSyndicateInfo, nMoney) == 0x13C && offsetof(CreateSyndicateInfo, idFealty) == 0x140 && offsetof(CreateSyndicateInfo, nMantle) == 0x144 && sizeof(CreateSyndicateInfo) == 0x14C, "");
#endif
