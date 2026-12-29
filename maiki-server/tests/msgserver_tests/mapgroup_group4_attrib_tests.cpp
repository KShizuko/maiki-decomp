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
#include "MsgUserAttrib.h"
#include "MsgWeather.h"
#include "Weather.h"
#include "MsgEudemonAttrib.h"
#include "MsgMagicEffect.h"
#include "GameMap.h"
#include "Npc.h"
#include "MsgNpcInfo.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(offsetof(CMsgEudemonAttrib::MSG_Info, nQueryType) == 0 && offsetof(CMsgEudemonAttrib::MSG_Info, idEudemon) == 4
		&& offsetof(CMsgEudemonAttrib::MSG_Info, dwAttributeNum) == 8 && offsetof(CMsgEudemonAttrib::MSG_Info, setEudemonAttrib) == 0x0C
		&& sizeof(CMsgEudemonAttrib::MSG_Info) - sizeof(ST_EUDEMON_ATTRIB) == 0x0C && sizeof(ST_EUDEMON_ATTRIB) == 8, "");
static_assert(offsetof(CMsgMagicEffect::MSG_Info, idTarget) == 4 && offsetof(CMsgMagicEffect::MSG_Info, usPosX) == 4 && offsetof(CMsgMagicEffect::MSG_Info, usPosY) == 6
		&& offsetof(CMsgMagicEffect::MSG_Info, usType) == 8 && offsetof(CMsgMagicEffect::MSG_Info, usLevel) == 0x0A, "");
static_assert(offsetof(CMsgMagicEffect::MSG_Info, ucDir) == 0x0C && offsetof(CMsgMagicEffect::MSG_Info, ucEffectNum) == 0x0D && offsetof(CMsgMagicEffect::MSG_Info, usDmgStyle) == 0x0E
		&& offsetof(CMsgMagicEffect::MSG_Info, setEffectRole) == 0x10 && sizeof(CMsgMagicEffect::MSG_Info) == 0x18 && sizeof(EffectRoleStruct) == 8, "");
static_assert(offsetof(CMsgNpcInfo::MSG_Info, usCellX) + 4 == 8 && offsetof(CMsgNpcInfo::MSG_Info, usCellY) + 4 == 0x0A && offsetof(CMsgNpcInfo::MSG_Info, dwLook) + 4 == 0x0C
		&& offsetof(CMsgNpcInfo::MSG_Info, usType) + 4 == 0x10 && offsetof(CMsgNpcInfo::MSG_Info, usSort) + 4 == 0x12, "");
static_assert(offsetof(CMsgNpcInfo::MSG_Info, cLength) + 4 == 0x14 && offsetof(CMsgNpcInfo::MSG_Info, cFat) + 4 == 0x15 && offsetof(CMsgNpcInfo::MSG_Info, dwData) + 4 == 0x18 && offsetof(CMsgNpcInfo::MSG_Info, szBuf) + 4 == 0x1C
		&& sizeof(CMsgNpcInfo::MSG_Info) == 0x1C && 0x400 - sizeof(CMsgNpcInfo::MSG_Info) + 1 == 0x3E5, "");
static_assert(sizeof(CMsgEudemonAttrib) == 0x420 && sizeof(CMsgMagicEffect) == 0x420 && offsetof(CMsgMagicEffect, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgNpcInfo, m_pInfo) == 0x41C && offsetof(CMsgNpcInfo, m_StrPacker) == 0x420 && sizeof(CMsgNpcInfo) == 0x42C, "");
static_assert(sizeof(CMsgUserAttrib::MSG_Info) - sizeof(UserAttribStruct) == 8 && sizeof(CMsgWeather::MSG_Info) == 0x14, "");
#endif

static_assert(std::is_same<decltype(((CMsgNpcInfo*)0)->CreateA((CNpc*)0)), BOOL>::value && std::is_same<decltype(((CMsgNpcInfo*)0)->CreateB((CNpc*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgNpcInfo*)0)->Create(1, 122, 0, 0, 0, 0, 0, 0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgMagicEffect*)0)->CreateByDmg((IRole*)0, 0, 0, 0, 0, 0, 0)), bool>::value && std::is_same<decltype(((CMsgMagicEffect*)0)->AppendRole((IRole*)0, 0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgEudemonAttrib*)0)->Create((OBJID)1, 6, (DWORD)0, 1)), BOOL>::value && std::is_same<decltype(((CMsgEudemonAttrib*)0)->AppendExp(9, (I64)0)), BOOL>::value, "");
static_assert(EUDATTR_LIFE == 6 && EUDATTR_EXP == 9 && EUDATTR_CARDID == 22 && EUDATTR_EXP_HIGH == 55 && EUDATTR_LAST == 0x3B, "");
static_assert(WEATHER_ALL == 12 && MAX_WEATHER_INTENSITY == 1000 && MAX_WEATHER_DIR == 360, "");
static_assert(_MSG_USERATTRIB == 1017 && _MSG_WEATHER == 1016 && _MSG_EUDEMONATTRIB == 2037 && _MSG_MAGICEFFECT == 1105 && _MSG_NPCINFO == 2030, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupGroup4AttribTests)
{
public:
	TEST_METHOD(UserAttribCreateAndAppendBuildClientBytes)
	{
		CMsgUserAttrib msg;
		Assert::IsTrue(msg.Create(70001, _USERATTRIB_LIFE, (I64)345) == TRUE);
		Assert::AreEqual((OBJID)_MSG_USERATTRIB, msg.GetType());
		Assert::AreEqual(12 + 8, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)70001, WireDword(msg, 4));
		Assert::AreEqual((DWORD)1, WireDword(msg, 8));
		Assert::AreEqual((DWORD)_USERATTRIB_LIFE, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)345, WireDword(msg, 0x10));
		Assert::IsTrue(msg.Append(_USERATTRIB_MONEY, (I64)9000) == TRUE);
		Assert::AreEqual(12 + 16, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2, WireDword(msg, 8));
		Assert::AreEqual((DWORD)_USERATTRIB_MONEY, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)9000, WireDword(msg, 0x18));
	}

	TEST_METHOD(UserAttribExperienceSendsLowThenHigh)
	{
		CMsgUserAttrib msg;
		Assert::IsTrue(msg.Create(70001, _USERATTRIB_EXP, (I64)0x0000000300000011) == TRUE);
		Assert::AreEqual(12 + 16, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2, WireDword(msg, 8));
		Assert::AreEqual((DWORD)5, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0x11, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)47, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x18));
		Assert::IsTrue(msg.Append(_USERATTRIB_KEEPEFFECT, (I64)0x0000002000000001) == TRUE);
		Assert::AreEqual((DWORD)4, WireDword(msg, 8));
		Assert::AreEqual((DWORD)26, WireDword(msg, 0x1C));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x20));
		Assert::AreEqual((DWORD)36, WireDword(msg, 0x24));
		Assert::AreEqual((DWORD)0x20, WireDword(msg, 0x28));
	}

	TEST_METHOD(UserAttribStatusSendsTheNonZeroWords)
	{
		DWORD setStatus[4] = { 0, 0x80, 0x1234, 0x5678 };
		CMsgUserAttrib msg;
		Assert::IsTrue(msg.Create(70002, setStatus));
		Assert::AreEqual(12 + 24, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)70002, WireDword(msg, 4));
		Assert::AreEqual((DWORD)3, WireDword(msg, 8));
		Assert::AreEqual((DWORD)36, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0x80, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)70, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0x1234, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)71, WireDword(msg, 0x1C));
		Assert::AreEqual((DWORD)0x5678, WireDword(msg, 0x20));
		DWORD setNext[4] = { 7, 0, 0, 0 };
		Assert::IsTrue(msg.Append(setNext));
		Assert::AreEqual(12 + 32, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)4, WireDword(msg, 8));
		Assert::AreEqual((DWORD)26, WireDword(msg, 0x24));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x28));
		DWORD setNone[4] = { 0, 0, 0, 0 };
		Assert::IsTrue(msg.Append(setNone));
		Assert::AreEqual(12 + 40, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)5, WireDword(msg, 8));
		Assert::AreEqual((DWORD)26, WireDword(msg, 0x2C));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x30));
		CMsgUserAttrib msg2;
		Assert::IsTrue(msg2.Create(70003, setNone));
		Assert::AreEqual(12 + 8, msg2.GetSize() + 4);
		Assert::AreEqual((DWORD)1, WireDword(msg2, 8));
		Assert::AreEqual((DWORD)26, WireDword(msg2, 0x0C));
		Assert::AreEqual((DWORD)0, WireDword(msg2, 0x10));
	}

	TEST_METHOD(UserAttribParseChecksTheType)
	{
		CMsgUserAttrib src;
		Assert::IsTrue(src.Create(70001, _USERATTRIB_LIFE, (I64)1) == TRUE);
		CMsgUserAttrib dst;
		Assert::IsTrue(dst.Create(src.GetBuf(), src.GetSize()) == FALSE);
		Assert::IsTrue(dst.Create((char*)NULL, (DWORD)0) == FALSE);
	}

	TEST_METHOD(WeatherCreateBuilds2008Bytes)
	{
		CMsgWeather msg;
		Assert::IsTrue(msg.Create(WEATHER_FINE, 200, 359, 0x00FFEE01, (BYTE)0x7F) == TRUE);
		Assert::AreEqual((OBJID)_MSG_WEATHER, msg.GetType());
		Assert::AreEqual(24, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)WEATHER_FINE, WireDword(msg, 4));
		Assert::AreEqual((DWORD)200, WireDword(msg, 8));
		Assert::AreEqual((DWORD)359, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0x00FFEE01, WireDword(msg, 0x10));
		Assert::AreEqual((BYTE)0x7F, WireByte(msg, 0x14));
		Assert::IsTrue(msg.Create(11, 0, 0, 0) == TRUE);
		Assert::AreEqual((DWORD)11, WireDword(msg, 4));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x14));
	}

	TEST_METHOD(WeatherCreateFromTextBuilds2008Bytes)
	{
		CMsgWeather msg;
		Assert::IsTrue(msg.Create("a", (BYTE)5) == TRUE);
		Assert::AreEqual(24, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)10, WireDword(msg, 4));
		Assert::AreEqual((DWORD)0, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x10));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x14));
		Assert::IsTrue(msg.Create((const char*)NULL, (BYTE)5) == FALSE);
	}

	TEST_METHOD(EudemonAttribCreateWritesTheQueryType)
	{
		CMsgEudemonAttrib msg;
		Assert::IsTrue(msg.Create((OBJID)3000001, EUDATTR_LIFE, (DWORD)480, 7) == TRUE);
		Assert::AreEqual((OBJID)_MSG_EUDEMONATTRIB, msg.GetType());
		Assert::AreEqual(0x10 + 8, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)7, WireDword(msg, 4));
		Assert::AreEqual((DWORD)3000001, WireDword(msg, 8));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)EUDATTR_LIFE, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)480, WireDword(msg, 0x14));
		Assert::IsTrue(msg.Append(58, 12) == TRUE);
		Assert::AreEqual(0x10 + 16, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)58, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)12, WireDword(msg, 0x1C));
	}

	TEST_METHOD(EudemonAttribHeadAndExperience)
	{
		CMsgEudemonAttrib msg;
		Assert::IsTrue(msg.Create((OBJID)3000002, 10) == TRUE);
		Assert::AreEqual(0x10, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)10, WireDword(msg, 4));
		Assert::AreEqual((DWORD)3000002, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
		Assert::IsTrue(msg.AppendExp(EUDATTR_EXP, (I64)0x0000000500000007) == TRUE);
		Assert::AreEqual(0x10 + 16, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)9, WireDword(msg, 0x10));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)55, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)5, WireDword(msg, 0x1C));
	}
};
