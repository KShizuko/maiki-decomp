#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgAiNpcInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgMonsterInfoLayout : CMsgMonsterInfo { typedef CMsgMonsterInfo::MSG_Info INFO; using CMsgMonsterInfo::m_pInfo; };
typedef CMsgMonsterInfoLayout::INFO	MI;

static_assert(offsetof(MI, id) == 0x00 && offsetof(MI, idMap) == 0x04 && offsetof(MI, idGen) == 0x08 && offsetof(MI, idOwner) == 0x0C && offsetof(MI, nData) == 0x10, "");
static_assert(offsetof(MI, usPosX) == 0x14 && offsetof(MI, usPosY) == 0x16 && offsetof(MI, usAction) == 0x18 && offsetof(MI, usType) == 0x1A, "");
static_assert(offsetof(MI, ucOwnerType) == 0x1C && sizeof(((MI*)0)->ucOwnerType) == 2 && offsetof(MI, ucUnknown1E) == 0x1E && offsetof(MI, ucAiType) == 0x1F, "");
static_assert(offsetof(MI, setInfo) == 0x20 && sizeof(GEN_INFO) == 8 && sizeof(MI) == 0x28, "");
static_assert(sizeof(CMsgMonsterInfo) == 0x420 && offsetof(CMsgMonsterInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_AINPCINFO == 20001 && MSGAINPCINFO_CREATENEW == 1 && MSGAINPCINFO_CREATEMORE == 2, "");
static_assert(sizeof(ST_CREATENEWNPC) == 0x20, "");

namespace
{
	struct CREATEMORE_SRC { ST_CREATENEWNPC info; GEN_INFO setInfo[0x80]; };

	void FillInfo(ST_CREATENEWNPC& info, USHORT usAction, int nData)
	{
		memset(&info, 0, sizeof(info));
		info.id = 0x11; info.idMap = 0x22; info.idData = 0x33; info.idOwner = 0x44; info.nData = nData;
		info.usPosX = 0x55; info.usPosY = 0x66; info.usAction = usAction; info.usType = 0x77;
		info.ucOwnerType = 0x88; info.ucUnknown1D = 1; info.ucUnknown1E = 0x99;
	}
}

TEST_CLASS(MapGroupMsgAiNpcInfoTests)
{
public:
	TEST_METHOD(MonsterInfoBuildsCreateNew)
	{
		ST_CREATENEWNPC info;
		FillInfo(info, MSGAINPCINFO_CREATENEW, 5);
		CMsgMonsterInfoLayout msg;
		Assert::IsTrue(msg.Create(&info) == TRUE);
		Assert::AreEqual((OBJID)20001, msg.GetType());
		Assert::AreEqual(0x28, msg.GetSize());
		MI* p = msg.m_pInfo;
		Assert::AreEqual((OBJID)0x11, p->id);		Assert::AreEqual((OBJID)0x22, p->idMap);
		Assert::AreEqual((OBJID)0x33, p->idGen);	Assert::AreEqual((OBJID)0x44, p->idOwner);
		Assert::AreEqual(5, p->nData);
		Assert::AreEqual((unsigned short)0x88, p->ucOwnerType);
		Assert::AreEqual((UCHAR)1, p->ucUnknown1E);	Assert::AreEqual((UCHAR)0x99, p->ucAiType);
	}

	TEST_METHOD(MonsterInfoBuildsCreateMore)
	{
		CREATEMORE_SRC src;
		FillInfo(src.info, MSGAINPCINFO_CREATEMORE, 2);
		src.setInfo[0].id = 0x1001; src.setInfo[0].usPosX = 1; src.setInfo[0].usPosY = 2;
		src.setInfo[1].id = 0x1002; src.setInfo[1].usPosX = 3; src.setInfo[1].usPosY = 4;
		CMsgMonsterInfoLayout msg;
		Assert::IsTrue(msg.Create(&src.info) == TRUE);
		Assert::AreEqual((OBJID)0x1002, msg.m_pInfo->setInfo[1].id);
		Assert::AreEqual((USHORT)4, msg.m_pInfo->setInfo[1].usPosY);
	}

	TEST_METHOD(MonsterInfoRefusesAnOversizedCreateMore)
	{
		CREATEMORE_SRC src;
		FillInfo(src.info, MSGAINPCINFO_CREATEMORE, 0x7A);
		CMsgMonsterInfoLayout msg;
		Assert::IsTrue(msg.Create(&src.info) == TRUE);
		src.info.nData = 0x7B;
		Assert::IsTrue(msg.Create(&src.info) == FALSE);
	}

	TEST_METHOD(MonsterInfoProcessRefusesAClientsMessage)
	{
		ST_CREATENEWNPC info;
		FillInfo(info, MSGAINPCINFO_CREATENEW, 0);
		CMsgMonsterInfoLayout msg;
		Assert::IsTrue(msg.Create(&info) == TRUE);
		msg.AppendInfo(0, 5, 0);
		Assert::IsFalse(msg.IsNpcMsg());
		msg.Process(NULL);
	}
};
