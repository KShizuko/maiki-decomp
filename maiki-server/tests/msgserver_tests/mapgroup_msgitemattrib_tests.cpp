#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "AllMsg.h"
#include "MsgItemAttrib.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgItemAttribLayout : CMsgItemAttrib { typedef CMsgItemAttrib::MSG_Info INFO; using CMsgItemAttrib::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgItemAttribLayout::INFO	IA;

static_assert(offsetof(IA, idItem) == 0x00 && offsetof(IA, dwAttributeNum) == 0x04 && offsetof(IA, setItemAttrib) == 0x08, "");
static_assert(sizeof(ST_ITEMATTRIB) == 8 && offsetof(ST_ITEMATTRIB, ucAttributeType) == 0 && offsetof(ST_ITEMATTRIB, dwAttributeData) == 4, "");
static_assert(sizeof(CMsgItemAttrib) == 0x420 && offsetof(CMsgItemAttribLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_ITEMATTRIB == 0x7FD, "");
static_assert(_ITEMATTRIB_AMOUNT == 0 && _ITEMATTRIB_FIDELITY == 0 && _ITEMATTRIB_AMOUNT_LIMIT == 1 && _ITEMATTRIB_EUDEMON_LEVEL == 1
		&& _ITEMATTRIB_WARGHOSTEXP == 2 && _ITEMATTRIB_EUDEMON_LIFE == 2 && _ITEMATTRIB_GEMTYPE == 3 && _ITEMATTRIB_EUDEMON_EXP == 3
		&& _ITEMATTRIB_NONE == -1, "");

TEST_CLASS(MapGroupMsgItemAttribTests)
{
public:
	TEST_METHOD(ItemAttribPointsAtTheBody)
	{
		CMsgItemAttribLayout msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(ItemAttribParsesOnlyItsType)
	{
		unsigned char buf[0x18] = { 0x39,0x30,0,0,  2,0,0,0,  0,0,0,0, 0x64,0,0,0,  3,0,0,0, 0xE8,0x03,0,0 };
		CMsgItemAttribLayout msg;
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_ITEMATTRIB);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)12345, msg.m_pInfo->idItem);
		Assert::AreEqual((DWORD)2, msg.m_pInfo->dwAttributeNum);
		Assert::AreEqual((DWORD)_ITEMATTRIB_FIDELITY, msg.m_pInfo->setItemAttrib[0].ucAttributeType);
		Assert::AreEqual((DWORD)100, msg.m_pInfo->setItemAttrib[0].dwAttributeData);
		Assert::AreEqual((DWORD)_ITEMATTRIB_EUDEMON_EXP, msg.m_pInfo->setItemAttrib[1].ucAttributeType);
		Assert::AreEqual((DWORD)1000, msg.m_pInfo->setItemAttrib[1].dwAttributeData);
		msg.SetType(_MSG_ITEMATTRIB + 1);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == FALSE);
	}
};
