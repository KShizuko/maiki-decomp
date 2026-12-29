#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <deque>
#include <list>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "AnnounceData.h"
#include "Announce.h"
#include "MessagePublish.h"
#include "AllMsg.h"
#include "MsgAnnounceList.h"
#include "MsgAnnounceInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
struct CAnnounceLayout : CAnnounce { using CAnnounce::m_setData; using CAnnounce::m_idProcess; typedef CAnnounce::ANNOUNCEDATA_SET SET; };
struct CMessagePublishLayout : CMessagePublish { using CMessagePublish::m_setMessage; using CMessagePublish::m_tBroadcast;
		using CMessagePublish::m_tPart3; using CMessagePublish::m_idProcess; typedef CMessagePublish::MESSAGE_SET SET; };
struct CMsgAnnounceListLayout : CMsgAnnounceList { typedef CMsgAnnounceList::MSG_Info INFO; using CMsgAnnounceList::m_pInfo; };
struct CMsgAnnounceInfoLayout : CMsgAnnounceInfo { typedef CMsgAnnounceInfo::MSG_Info INFO; using CMsgAnnounceInfo::m_pInfo; };
static_assert(offsetof(CAnnounceLayout, m_setData) == 4 && offsetof(CAnnounceLayout, m_idProcess) - sizeof(CAnnounceLayout::SET) == 0x2C - 0x28, "");
static_assert(offsetof(CMessagePublishLayout, m_setMessage) == 4
		&& offsetof(CMessagePublishLayout, m_tBroadcast) - sizeof(CMessagePublishLayout::SET) == 0x08 - 0x04
		&& offsetof(CMessagePublishLayout, m_tPart3) - sizeof(CMessagePublishLayout::SET) == 0x10 - 0x04
		&& offsetof(CMessagePublishLayout, m_idProcess) - sizeof(CMessagePublishLayout::SET) == 0x18 - 0x04, "");
static_assert(sizeof(CTimeOut) == 8 && sizeof(CMessageData) == 0x0C, "");
static_assert(offsetof(CMsgAnnounceListLayout::INFO, usType) == 0 && offsetof(CMsgAnnounceListLayout::INFO, usAmount) == 4
		&& offsetof(CMsgAnnounceListLayout::INFO, nIndex) == 4 && offsetof(CMsgAnnounceListLayout::INFO, setAnnounce) == 8
		&& sizeof(ST_ANNOUNCE_TITLE) == 0x24 && offsetof(ST_ANNOUNCE_TITLE, szName) == 4
		&& sizeof(CMsgAnnounceListLayout::INFO) == 0x2C && offsetof(CMsgAnnounceListLayout, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgAnnounceInfoLayout::INFO, usType) == 0 && offsetof(CMsgAnnounceInfoLayout::INFO, idAnnounce) == 4
		&& offsetof(CMsgAnnounceInfoLayout::INFO, user_id) == 8 && offsetof(CMsgAnnounceInfoLayout::INFO, level) == 0x0C
		&& offsetof(CMsgAnnounceInfoLayout::INFO, teacher_level) == 0x10 && offsetof(CMsgAnnounceInfoLayout::INFO, profession) == 0x14
		&& offsetof(CMsgAnnounceInfoLayout::INFO, szBuf) == 0x18 && sizeof(CMsgAnnounceInfoLayout::INFO) == 0x1C
		&& offsetof(CMsgAnnounceInfoLayout, m_pInfo) == 0x41C, "");
#endif

TEST_CLASS(MapGroupGroup3AnnounceTests)
{
public:
	TEST_METHOD(AnnounceMessagesHaveTheContractSizes)
	{
		Assert::AreEqual(20, _MAX_ANNOUNCE_PER_PAGE);
		Assert::AreEqual(0, (int)CHECK_BY_INDEX);
		Assert::AreEqual(2, (int)CHECK_BY_OWNER);
		Assert::AreEqual(3, (int)_ANNOUNCE_USER_INFO);
		Assert::AreEqual(4, (int)_ANNOUNCE_CANCEL);
		Assert::AreEqual(0x7F9, (int)_MSG_ANNOUNCE_LIST);
		Assert::AreEqual(0x7FA, (int)_MSG_ANNOUNCE_INFO);
		Assert::AreEqual(0xC4u, (unsigned)sizeof(ST_ANNOUNCE_DATA));
	}

	TEST_METHOD(MessagePublishConstants)
	{
		Assert::AreEqual(120, _MAX_MSG_DB_LEN);
		Assert::AreEqual(81, _MAX_MSG_SEND_LEN);
		Assert::AreEqual(2017, (int)_TXTATR_WORLD_AD);
		Assert::AreEqual((int)_TXTATR_NORMAL + 17, (int)_TXTATR_WORLD_AD);
		Assert::AreEqual(45, MESSAGE_INTERVAL_SECS);
		Assert::AreEqual(5, MESSAGE_MAX_PER_USER);
		Assert::AreEqual(15, MESSAGE_PROMOTE_TOP);
		Assert::AreEqual(10, MESSAGE_PER_PAGE);
		Assert::AreEqual(5, MESSAGE_PART0_LAST);
		Assert::AreEqual(4000, CONFIGTYPE_GM_MESSAGE);
		Assert::AreEqual(6, (int)MESSAGE_Words);
		Assert::AreEqual(3, (int)MESSAGE_UserName);
	}
};
