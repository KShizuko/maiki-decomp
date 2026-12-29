#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgWeaponSkill.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgWeaponSkillLayout : CMsgWeaponSkill { typedef CMsgWeaponSkill::MSG_Info INFO; using CMsgWeaponSkill::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgWeaponSkillLayout::INFO	WS;

static_assert(offsetof(WS, unType) == 0x00 && offsetof(WS, usLevel) == 0x04 && sizeof(((WS*)0)->usLevel) == 2, "");
static_assert(offsetof(WS, unExp) == 0x08 && sizeof(WS) == 0x0C, "");
static_assert(sizeof(CMsgWeaponSkill) == 0x420 && offsetof(CMsgWeaponSkillLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_WEAPONSKILL == 1025, "");

TEST_CLASS(MapGroupMsgWeaponSkillTests)
{
public:
	TEST_METHOD(WeaponSkillPointsAtTheBody)
	{
		CMsgWeaponSkillLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(WeaponSkillBuildsTypeLevelExp)
	{
		CMsgWeaponSkillLayout msg;
		Assert::IsTrue(msg.Create(0x01F4, 0x10007, 0x00ABCDEF) == TRUE);
		Assert::AreEqual((OBJID)_MSG_WEAPONSKILL, msg.GetType());
		Assert::AreEqual(0x0C, msg.GetSize());
		const unsigned char want[0x0C] = { 0xF4, 0x01, 0x00, 0x00,  0x07, 0x00,  0x00, 0x00,  0xEF, 0xCD, 0xAB, 0x00 };
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(WeaponSkillParsesOnlyItsType)
	{
		char buf[0x0C];
		memset(buf, 0, sizeof(buf));
		DWORD unType = 0x01F5;	memcpy(buf + 0, &unType, 4);
		CMsgWeaponSkillLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_WEAPONSKILL);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((unsigned int)0x01F5, msg.m_pInfo->unType);
		msg.SetType(_MSG_WEAPONSKILL + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
