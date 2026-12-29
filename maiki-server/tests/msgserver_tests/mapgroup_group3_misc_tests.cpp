#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <deque>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "EventPack.h"
#include "GameBlock.h"
#include "AttribSynchroObj.h"
#include "ClusterMsg.h"
#include "GameTick.h"
#include "MsgWeather.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMiscFakeIntraMsg : public IIntraMsg
{
	CMiscFakeIntraMsg() : m_pInfo(NULL), m_nCalls(0)		{}
	virtual bool	SendClientMsgList	(void* pInfo)		{ m_pInfo = pInfo; m_nCalls++; return true; }
	void*	m_pInfo;
	int		m_nCalls;
};
extern IIntraMsg*	g_pMapGroupMsg;

struct CClusterMsgLayout : CClusterMsg
{
	using CClusterMsg::m_pMsg; using CClusterMsg::m_pSocket; using CClusterMsg::m_buffer;
	void	Prime(OBJID idType, int nSize)		{ m_pMsg->type = idType; m_pMsg->msgSize = nSize; m_pSocket = (SOCKET_ID*)(m_pMsg->body + nSize); }
};
struct CGameTickLayout : CGameTick
{
	using CGameTick::m_pUser; using CGameTick::m_dwPart2; using CGameTick::m_setTick; using CGameTick::m_dwLastSend; using CGameTick::m_dwLastStamp; using CGameTick::m_nPunish;
};

static_assert(std::is_same<decltype(((CMsgWeather*)0)->Create(1, 0, 0, 0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgWeather*)0)->Create((char*)0, (DWORD)0)), BOOL>::value, "");

#ifdef	NDEBUG
static_assert(sizeof(ClusterMsg_t) == 0x10 && offsetof(ClusterMsg_t, numSockets) == 4 && offsetof(ClusterMsg_t, msgSize) == 8 && offsetof(ClusterMsg_t, body) == 0x0C, "");
static_assert(sizeof(CClusterMsg) == 0x1008 && offsetof(CClusterMsgLayout, m_pMsg) == 0 && offsetof(CClusterMsgLayout, m_pSocket) == 4 && offsetof(CClusterMsgLayout, m_buffer) == 8, "");
static_assert(sizeof(SOCKET_ID) == 2, "");
static_assert(sizeof(CAttribSynchroObj) == 0x0C, "");
static_assert(offsetof(CGameTickLayout, m_pUser) == 0 && offsetof(CGameTickLayout, m_dwPart2) == 4 && offsetof(CGameTickLayout, m_setTick) == 8, "");
static_assert(offsetof(CGameTickLayout, m_dwLastSend) - sizeof(std::deque<DWORD>) == 0x30 - 0x28 && offsetof(CGameTickLayout, m_dwLastStamp) - sizeof(std::deque<DWORD>) == 0x34 - 0x28
		&& offsetof(CGameTickLayout, m_nPunish) - sizeof(std::deque<DWORD>) == 0x38 - 0x28, "");
static_assert(sizeof(CEventPack) == 0x414 && EVENTPACK_SIZE == 0x408, "");
#endif

TEST_CLASS(MapGroupGroup3MiscTests)
{
public:
	TEST_METHOD(EventPackRebuildsItsHeadFromTheBuffer)
	{
		CEventPack pack(1234, 0x01020304, 77);
		Assert::AreEqual(1234, pack.GetEventType());
		Assert::AreEqual((ULONG)0x01020304, pack.GetObjID());
		Assert::AreEqual(77, pack.GetAction());
		Assert::AreEqual(8, pack.GetSize());
		CEventPack copy(pack.GetBuf(), pack.GetSize());
		Assert::AreEqual(1234, copy.GetEventType());
		Assert::AreEqual((ULONG)0x01020304, copy.GetObjID());
		Assert::AreEqual(77, copy.GetAction());
		Assert::AreEqual(8, copy.GetSize());
	}

	TEST_METHOD(GameBlockMakesItsSetOnce)
	{
		CGameBlock* pBlock = CGameBlock::CreateNew();
		Assert::IsNull(pBlock->QuerySet());
		Assert::IsTrue(pBlock->Create());
		IThingSet* pSet = pBlock->QuerySet();
		Assert::IsNotNull(pSet);
		Assert::IsTrue(pBlock->IsDormancy());
		Assert::AreEqual(0, pSet->GetAmount());
		pBlock->SetDormancy(false);
		Assert::IsTrue(pBlock->Create());
		Assert::IsTrue(pSet == pBlock->QuerySet());
		Assert::IsFalse(pBlock->IsDormancy());
		pBlock->Release();
	}

	TEST_METHOD(AttribSynchroObjKeepsTheOrderAdded)
	{
		CAttribSynchroObj obj;
		Assert::AreEqual(0, obj.GetAmount());
		obj.Add(5);
		obj.Add(0x40);
		obj.Add(5);
		Assert::AreEqual(3, obj.GetAmount());
		Assert::AreEqual(5, obj.Get(0));
		Assert::AreEqual(0x40, obj.Get(1));
		Assert::AreEqual(5, obj.Get(2));
	}

	TEST_METHOD(ClusterMsgListsItsSocketsAfterTheBody)
	{
		CMiscFakeIntraMsg fake;
		g_pMapGroupMsg = &fake;
		CClusterMsgLayout msg;
		Assert::IsTrue(msg.m_pMsg == (ClusterMsg_t*)msg.m_buffer);
		Assert::AreEqual(0, msg.m_pMsg->numSockets);
		msg.Prime(1004, 10);
		msg.Send();
		Assert::AreEqual(0, fake.m_nCalls);
		Assert::IsTrue(msg.AddSocket(3));
		Assert::IsTrue(msg.AddSocket(-2));
		Assert::AreEqual(2, msg.m_pMsg->numSockets);
		const SOCKET_ID* pList = (const SOCKET_ID*)(msg.m_buffer + 0x0C + 10);
		Assert::AreEqual((int)3, (int)pList[0]);
		Assert::AreEqual((int)-2, (int)pList[1]);
		msg.Send();
		Assert::AreEqual(1, fake.m_nCalls);
		Assert::IsTrue(fake.m_pInfo == (void*)&msg);
		Assert::IsTrue(*(ClusterMsg_t**)fake.m_pInfo == msg.m_pMsg);
		g_pMapGroupMsg = NULL;
	}
};
