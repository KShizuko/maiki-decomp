#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#define	MAPGROUP_KERNEL
#include "protocol.h"
#include "MapGroup.h"
#include "User.h"
#include "Team.h"
#include "Npc.h"
#include "NetMsg.h"
#include "MsgSyndicate.h"
#include "Analyst.h"
#include "I_MessagePort.h"
#include "DeadLoop.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(KERNEL_CLIENTMSG == 1001 && KERNEL_NPCMSG == 1002 && KERNEL_CLOSEKERNEL == 1003, "");
static_assert(KERNEL_CREATESYNDICATE == 1010 && KERNEL_DESTROYSYNDICATE == 1011 && KERNEL_CHANGESYNDICATE == 1012 &&
		KERNEL_COMBINESYNDICATE == 1013 && KERNEL_SUPERMANLIST == 1014, "");
static_assert(KERNEL_BASE + 16 == 0x3F8, "");
static_assert(MAPGROUP_LOGIN == 10001 && MAPGROUP_BROADCASTMSG == 10002 && MAPGROUP_SOCKETUSERINFO == 10003 && MAPGROUP_SENDOBJINFO == 10004, "");
static_assert(MAPGROUP_TRANSMITMSG == 10005 && MAPGROUP_CHANGEMAPGROUP == 10010 && MAPGROUP_CREATENEWNPC == 10011 &&
		MAPGROUP_CHANGETEAM == 10012 && MAPGROUP_REMOTECALL == 10013 && MAPGROUP_CHANGENPC == 10014 && MAPGROUP_DELTRANSNPC == 10015 &&
		MAPGROUP_DELALLMONSTER == 10016 && MAPGROUP_SETMAPSYNID == 10017 && MAPGROUP_LOADALLPET == 10018 && MAPGROUP_RPC == 10019 &&
		MAPGROUP_TRANSMITMSG_FORCHATROOM == 10020, "");
static_assert(MAPGROUP_FEECMD100 == 10021 && MAPGROUP_FEECMD101 == 10023 && MAPGROUP_FEECMD104 == 10024 && MAPGROUP_CLOSELOGIC == 10026, "");
static_assert(MAPGROUP_FEECMD111 == 10027 && MAPGROUP_FEECMD111 - 10005 > 0x15, "");

static_assert(CHANGETEAM_ADD == 1 && CHANGETEAM_FLY == 5 && CHANGETEAM_CHGLEADER == 6 && CHANGETEAM_PROMOTELEADER == 7, "");

static_assert(MSGPORT_SOCKET == 2 && MSGPORT_WORLD == 3 && MSGPORT_MAPGROUP_FIRST == 4, "");
static_assert(SOCKET_SETPROCESSID == 0x7532 && SOCKET_SENDCLIENTMSG == 0x7533 && SOCKET_SENDNPCMSG == 0x7534 &&
		SOCKET_SETNPCPROCESSID == 0x7536 && SOCKET_BREAKCONNECT == 0x7538, "");
static_assert(WORLD_SETPROCESSID == 0x4E22 && WORLD_SENDTIME == 0x4E28 && WORLD_LOGINRECORD == 0x4E2D, "");
static_assert(VARTYPE_INT == 0xEA67 && VARTYPE_ULONG == 0xEA66, "");
static_assert(sizeof(CHANGE_USERDATA) == 8 && sizeof(CHANGE_NPCPROCESSID) == 8, "");
static_assert(offsetof(CHANGE_NPCPROCESSID, idProcess) == 4, "");
static_assert(sizeof(CLOSEKERNEL_PACKET0) == 0x48 && offsetof(CLOSEKERNEL_PACKET0, nReason) == 4 && offsetof(CLOSEKERNEL_PACKET0, szText) == 8, "");
static_assert(offsetof(CLOSESOCKET_PACKET0, nType) == 4 && offsetof(CLOSESOCKET_PACKET0, szDesc) == 8, "");
static_assert(offsetof(SENDCLIENTMSG_PACKET0, buf) == 0x0C && offsetof(SENDNPCMSG_PACKET0, buf) == 0x0C, "");
static_assert(MAX_MESSAGESIZE == 0x418, "");
static_assert(offsetof(CLIENTMSG_PACKET0, idPacket) == 4 && offsetof(CLIENTMSG_PACKET0, nSize) == 0x0C && offsetof(CLIENTMSG_PACKET0, buf) == 0x10, "");
static_assert(offsetof(NPCMSG_PACKET0, nSize) == 8 && offsetof(NPCMSG_PACKET0, buf) == 0x0C, "");
static_assert(offsetof(TRANSMSG_PACKET0, idNpc) == 4 && offsetof(TRANSMSG_PACKET0, nTrans) == 0x10 && offsetof(TRANSMSG_PACKET0, buf) == 0x14, "");
static_assert(offsetof(ST_DB_LOGINUSER, idUser) == 4 && offsetof(ST_DB_LOGINUSER, idAccount) == 8, "");
static_assert(offsetof(ST_USERCHANGEMAPGORUP, info) == 8, "");
static_assert(offsetof(ST_CREATENEWNPC, usAction) == 0x18, "");
static_assert(offsetof(ST_CHANGETEAM, idTeam) == 4 && offsetof(ST_CHANGETEAM, idUser) == 8 && offsetof(ST_CHANGETEAM, nData) == 0x0C, "");

static_assert(NPCDATA_LOOKFACE == 5 && NPCDATA_DATASTR == 0x18 && NPCDATA_DATA0 == 0x14 && MAX_NPCDATA == 4 && _MAX_NAMESIZE == 0x10, "");
static_assert(OBJ_NPC == 0x100040 && OBJ_MAP == 0x100008, "");

static_assert(SET_WHITE_SYN == 0x11 && SET_BLACK_SYN == 0x12, "");
static_assert(ANALYST_MAPGROUP_ONTIMER == 7, "");

TEST_CLASS(MapGroupKernelTests)
{
public:
	TEST_METHOD(AutoPopPushesAndPops)
	{
		DEADLOOP	stack;
		{
			AUTO_POP	xAutoPop(stack, "SYNTHETIC: outer");
			Assert::AreEqual(1, stack.size());
			{
				AUTO_POP	xInner(stack, "SYNTHETIC: inner");
				Assert::AreEqual(2, stack.size());
			}
			Assert::AreEqual(1, stack.size());
		}
		Assert::AreEqual(0, stack.size());
	}
};
