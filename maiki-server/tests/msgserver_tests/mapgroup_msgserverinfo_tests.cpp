#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include <stdlib.h>
#include <time.h>
#include "NetMsg.h"
#include "MsgServerInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgServerInfoRun : CMsgServerInfo { typedef CMsgServerInfo::MSG_Info INFO; using CMsgServerInfo::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgServerInfoRun::INFO	SI;

static_assert(offsetof(SI, usAction) == 0x00 && sizeof(((SI*)0)->usAction) == 2, "");
static_assert(offsetof(SI, dwServerTime) == 0x04 && offsetof(SI, dwTimeZone) == 0x08 && sizeof(SI) == 0x0C, "");
static_assert(sizeof(CMsgServerInfo) == 0x420 && offsetof(CMsgServerInfoRun, m_pInfo) == 0x41C, "");
static_assert(_MSG_SERVERINFO == 1123 && _SERVERINFO_TIME == 0, "");

TEST_CLASS(MapGroupMsgServerInfoTests)
{
public:
	TEST_METHOD(ServerInfoPointsAtTheBody)
	{
		CMsgServerInfoRun msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(ServerInfoParsesOnlyItsType)
	{
		char buf[0x0C];
		memset(buf, 0, sizeof(buf));
		CMsgServerInfoRun msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_SERVERINFO);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((int)_SERVERINFO_TIME, (int)msg.m_pInfo->usAction);
		msg.SetType(_MSG_SERVERINFO + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}

	TEST_METHOD(ServerInfoZoneWinterAndSummer)
	{
		char* pszOld = NULL; size_t nLen = 0;
		_dupenv_s(&pszOld, &nLen, "TZ");
		_putenv_s("TZ", "PST8PDT");	_tzset();
		Assert::AreEqual(28800L, CMsgServerInfo::GetZoneSecs((time_t)1800000000));
		Assert::AreEqual(25200L, CMsgServerInfo::GetZoneSecs((time_t)1815000000));
		_putenv_s("TZ", "CST-8");	_tzset();
		Assert::AreEqual(-28800L, CMsgServerInfo::GetZoneSecs((time_t)1800000000));
		Assert::AreEqual(-28800L, CMsgServerInfo::GetZoneSecs((time_t)1815000000));
		_putenv_s("TZ", pszOld ? pszOld : "");	_tzset();
		free(pszOld);
	}
};
