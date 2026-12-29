#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define MAPGROUP_KERNEL
#include "AllMsg.h"
#include "MapGroup.h"
#include "EudTrainDmgDataSet.h"
#include "EmoneyTrace.h"
#include "protocol.h"
#include "ClusterMsg.h"
#include "I_MessagePort.h"
static_assert(TGDATA_EUDEMON_TYPE == 1 && BPDATA_ITEMTYPE_ID == 1 && EUDEXCHGDATA_ITEMTYPE_ID == 1 && CRULE_MonsterId == 1 && EUDTRAINDMG_DeltaLevel == 1, "");
static_assert(EUDEXCHGDATA_ID_ == 0 && CRULE_Id == 0 && EUDTRAINDMG_Id == 0, "");
static_assert(EUDEXCHGDATA_COST == 2 && BPDATA_BONUS_POINTS == 2, "");
static_assert(EUDGRADEDATA_REBORN_LIMIT == 0x31 && EUDGRADEDATA_LIFE_GROW_B == 5 && EUDGRADEDATA_PHY_MAX_GROW_B == 0x11 && EUDGRADEDATA_MGC_DEF_GROW_B == 0x29, "");
static_assert(EUDRBNTYPEDATA_LIFE == 1 && EUDRBNTYPEDATA_MGC_DEF == 5, "");
static_assert(TGDATA_HATCH_RATE == 2 && TGDATA_HATCH_TALENT1 == 3 && TGDATA_RANK1_RATE == 9 && TGDATA_OPENTALENT1_RATE == 30, "");
static_assert(TALENTTYPEDATA_RANK == 41 && TALENTTYPEDATA_NEED_DAMAGETYPE == 42 && TALENTTYPEDATA_NEED_EUDEMONTYPE3 == 45, "");
static_assert(GENDATA_MAPID == 1 && GENDATA_BOUND_CY == 5, "");
static_assert(offsetof(ST_USERCHANGEMAPGORUP, info) == 8 && sizeof(ST_USERCHANGEMAPGORUP) == 0x268, "");
static_assert(sizeof(g_timerTrigger) == 0x0C, "");
static_assert(sizeof(CStatis) == 0x0C, "");
static_assert(offsetof(CStatis, m_dwPart2) == 4 && offsetof(CStatis, m_dwPart11) == 8, "");
static_assert(sizeof(ST_USERCHANGEMAPGORUP) == 0x268 && offsetof(ST_USERCHANGEMAPGORUP, info) == 8, "");
static_assert(sizeof(UserInfoStruct) == 0x260, "");
static_assert(sizeof(CLOSEKERNEL_PACKET0) == 0x48, "");
static_assert(sizeof(ClusterMsg_t) == 0x10, "");
static_assert(sizeof(MESSAGESTR) == 0x418, "");
static_assert(sizeof(CreateSyndicateInfo) == 0x14C, "");
static_assert(offsetof(SynFuncInfo0, nSize) == 0x0C && offsetof(REMOTE_CALL0, nSize) == 4, "");
static_assert(offsetof(TRANSMSG_PACKET0, buf) == 0x14 && offsetof(USERNAMEMSG_PACKET0, szName) == 0x0C && offsetof(USERNAMEMSG_PACKET0, buf) == 0x1C && offsetof(USERIDMSG_PACKET0, buf) == 0x10, "");
static_assert(offsetof(CLIENTMSG_PACKET0, nSize) == 0x0C && offsetof(CLIENTMSG_PACKET0, buf) == 0x10, "");
static_assert(offsetof(CHANGEMAPGORUP_INFO0, info) == 8 && sizeof(ST_CHANGETEAM) == 0x10 && sizeof(ST_CHANGEMAPGROUP) == 0x10 && sizeof(CHANGE_USERDATA) == 8, "");
static_assert(sizeof(CAutoLink<CUser>) == 0x0C, "");
static_assert(DB_USERCREATED == 0xC41A && WORLD_LOGINBAN == 0x4E2E && WORLD_LEVELUP == 0x4E26 && WORLD_QUERYFEE == 0x4E27 && KERNEL_CLOSEKERNEL == 0x3EB && SOCKET_SENDCLIENTMSG_LIST == 0x753D && SOCKET_SENDALLCLIENTMSG == 0x753E, "");
static_assert(VARTYPE_INT == 0xEA67 && TIME_MINUTE == 2, "");
static_assert(sizeof(CMapGroup::CheckTime(0, NULL)) == sizeof(int), "");
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(actionIncRebuildTimesByEMoney == 327, "");
static_assert(EUDEMONDATA_REBORN_DAY == 0x2E && EUDEMONDATA_REBORN_TIMES == 0x1C && EUDEMONDATA_STAR_LEV == 0x0C && EUDEMONDATA_ITEM_TYPE == 0x28, "");
static_assert(EUDATTRI_QUERY_SELF == 1, "");
static_assert(sizeof(CUser::PAY_INFO) == 0x2C && offsetof(CUser::PAY_INFO, idUser) == 0x0C && offsetof(CUser::PAY_INFO, idData) == 0x10 && offsetof(CUser::PAY_INFO, nCost) == 0x14 && offsetof(CUser::PAY_INFO, nPart15) == 0x18 && offsetof(CUser::PAY_INFO, nPart16) == 0x1C, "");
static_assert(sizeof(EUDGROW_INFO) == 0x14 && offsetof(EUDGROW_INFO, dwType) == 4 && offsetof(EUDGROW_INFO, nOldValue) == 8 && offsetof(EUDGROW_INFO, nNewValue) == 0x0C, "");

TEST_CLASS(KeyDataSetTests)
{
public:
	TEST_METHOD(AMissingKeyGivesNullAndAnEntry)
	{
		CTalentGainSet set;
		Assert::IsTrue(set.GetObj(1001) == NULL);
		Assert::IsTrue(set.GetObj(1001) == NULL);
	}
	TEST_METHOD(KeysCompareUnsigned)
	{
		CBonusPointTypeSet set;
		Assert::IsTrue(set.GetObj(0xFFFFFFFF) == NULL);
		Assert::IsTrue(set.GetObj(1) == NULL);
	}
};
