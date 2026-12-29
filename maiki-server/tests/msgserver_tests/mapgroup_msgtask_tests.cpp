#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "MsgDialog.h"
#include "MsgPlayerTask.h"
#include "MsgTaskLog.h"
#include "MsgUserInfo.h"
#include "MsgPlayer.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(offsetof(CMsgDialog::MSG_Info, usPosX) == 0 && offsetof(CMsgDialog::MSG_Info, usPosY) == 2 && offsetof(CMsgDialog::MSG_Info, idTask) == 0
		&& offsetof(CMsgDialog::MSG_Info, usData) == 4 && offsetof(CMsgDialog::MSG_Info, idxTask) == 6 && offsetof(CMsgDialog::MSG_Info, ucAction) == 7
		&& offsetof(CMsgDialog::MSG_Info, szBuf) == 8 && sizeof(CMsgDialog::MSG_Info) == 0x0C, "");
static_assert(offsetof(CMsgDialog, m_pInfo) == 0x41C && offsetof(CMsgDialog, m_StrPacker) == 0x420 && sizeof(CMsgDialog) == 0x42C, "");
static_assert(sizeof(ST_PLAYERTASK_ITEM) == 8 && offsetof(ST_PLAYERTASK_ITEM, idItem) == 0 && offsetof(ST_PLAYERTASK_ITEM, idItemType) == 0
		&& offsetof(ST_PLAYERTASK_ITEM, usDurability) == 4 && offsetof(ST_PLAYERTASK_ITEM, ucAddition) == 6 && offsetof(ST_PLAYERTASK_ITEM, ucDegree) == 7, "");
static_assert(offsetof(CMsgPlayerTask::MSG_Info, dwMoney) == 0 && offsetof(CMsgPlayerTask::MSG_Info, idTask) == 4 && offsetof(CMsgPlayerTask::MSG_Info, dwDurability) == 8
		&& offsetof(CMsgPlayerTask::MSG_Info, ucAddition) == 0x0C && offsetof(CMsgPlayerTask::MSG_Info, ucDegree) == 0x0D && offsetof(CMsgPlayerTask::MSG_Info, ucType) == 0x0E
		&& offsetof(CMsgPlayerTask::MSG_Info, ucRankReq) == 0x0F, "");
static_assert(offsetof(CMsgPlayerTask::MSG_Info, infoItem) == 0x10 && offsetof(CMsgPlayerTask::MSG_Info, szBuf) == 0x38 && sizeof(CMsgPlayerTask::MSG_Info) == 0x3C, "");
static_assert(offsetof(CMsgPlayerTask, m_pInfo) == 0x41C && offsetof(CMsgPlayerTask, m_StrPacker) == 0x420 && sizeof(CMsgPlayerTask) == 0x42C, "");
static_assert(offsetof(CMsgTaskLog::MSG_Info, usAction) == 0 && offsetof(CMsgTaskLog::MSG_Info, setData) == 2, "");
static_assert(offsetof(CMsgTaskLog, m_pInfo) == 0x41C && sizeof(CMsgTaskLog) == 0x420, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, dwEmoney) == 0x10 && offsetof(CMsgUserInfo::MSG_Info, dwBonusPoint) == 0x54
		&& offsetof(CMsgUserInfo::MSG_Info, ucEudBroodPackSize) == 0x58, "");
#endif

static_assert(MSGDIALOG_PIC == 4 && MSGDIALOG_LISTLINE == 5 && MSGDIALOG_PWD_EDIT == 6 && MSGDIALOG_DIGITAL_EDIT == 7 && MSGDIALOG_CREATE == 100
		&& MSGDIALOG_ANSWER == 101 && MSGDIALOG_TASKID == 102 && MSGDIALOG_PROMPT_TEXT == 200 && MSGDIALOG_PROMPT_CREATE == 201, "");
static_assert(CMsgTaskLog::ACTION_MIN == 0 && CMsgTaskLog::ACTION_TASK_GOING_ON_QUERY_RESPONSE == 2 && CMsgTaskLog::ACTION_TASK_COMPLETE_DETAIL_QUERY_RESPONSE == 6
		&& CMsgTaskLog::ACTION_TASK_GIVE_UP_REQUEST_RESPONSE == 8 && CMsgTaskLog::ACTION_TASK_DONE_NOTIFY == 10 && CMsgTaskLog::ACTION_TASK_PHASE_CHANGE_NOTIFY == 11
		&& CMsgTaskLog::ACTION_MAX == 12, "");
static_assert(_MSG_TASKLOG == 2046 && _MSG_DIALOG == 2032 && _MSG_PLAYERTASK == 2039 && _MAX_PRIZE == 5, "");
static_assert(std::is_same<decltype(((CMsgDialog*)0)->Create((int)MSGDIALOG_CREATE, 0, 0)), BOOL>::value, "");

TEST_CLASS(MapGroupMsgTaskTests)
{
public:
	TEST_METHOD(TaskLogConstructorSetsTheType)
	{
		CMsgTaskLog msg;
		Assert::AreEqual((OBJID)2046, msg.GetType());
		Assert::AreEqual(0, msg.GetSize());
	}
#ifdef	NDEBUG
	TEST_METHOD(PlayerSynRankWordPacksRankAndFlag)
	{
		CMsgPlayer::MSG_Info info;
		memset(&info, 0, sizeof(info));
		info.usSynRank			= 990;
		Assert::AreEqual((int)990, (int)info.usSynRankFlag);
		info.usSynMapOccupier	= 1;
		Assert::AreEqual((int)(0x8000 | 990), (int)info.usSynRankFlag);
		info.usSynRank			= (USHORT)0x18000;
		Assert::AreEqual((int)0x8000, (int)info.usSynRankFlag);
	}
#endif
};
