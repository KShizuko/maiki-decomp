#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgContactPerson.h"
#include "MsgContactInfo.h"
#include "MsgOfficialEud.h"
#include "MsgQueryInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgContactPersonLayout : CMsgContactPerson { typedef CMsgContactPerson::MSG_Info INFO; using CMsgContactPerson::m_pInfo; using CMsgContactPerson::m_StrPacker; };
struct CMsgContactInfoLayout : CMsgContactInfo { typedef CMsgContactInfo::MSG_Info INFO; using CMsgContactInfo::m_pInfo; };
struct CMsgOfficialEudLayout : CMsgOfficialEud { typedef CMsgOfficialEud::MSG_Info INFO; using CMsgOfficialEud::m_pInfo; };
struct CMsgQueryInfoLayout : CMsgQueryInfo { typedef CMsgQueryInfo::MSG_Info INFO; using CMsgQueryInfo::m_pInfo; using CMsgQueryInfo::m_StrPacker; };

typedef CMsgContactPersonLayout::INFO	S1;
static_assert(offsetof(S1, id) == 0x00 && offsetof(S1, usType) == 0x04 && offsetof(S1, szBuf) == 0x06 && sizeof(S1) == 8, "");
static_assert(offsetof(CMsgContactPersonLayout, m_pInfo) == 0x41C && offsetof(CMsgContactPersonLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(S1) + 1 == 0x3F9, "");
static_assert(sizeof(S1) - 1 == 7, "");
static_assert(MSGCONTACTPERSON_APPLY == 1 && MSGCONTACTPERSON_AGREE == 2 && MSGCONTACTPERSON_ADDSUCC == 3 && MSGCONTACTPERSON_REFUSE == 4
		&& MSGCONTACTPERSON_QUERYINFO == 5 && MSGCONTACTPERSON_DEL == 6, "");
typedef CMsgContactInfoLayout::INFO	S2;
static_assert(offsetof(S2, idUser) == 0x00 && offsetof(S2, dwLookFace) == 0x04 && offsetof(S2, ucLev) == 0x08 && offsetof(S2, ucProfession) == 0x09
		&& offsetof(S2, usPk) == 0x0A && offsetof(S2, idSyn) == 0x0C && offsetof(S2, ucNobilityRank) == 0x10 && offsetof(S2, ucMemberTitle) == 0x11
		&& offsetof(S2, usSynRankShow) == 0x12 && offsetof(S2, szMate) == 0x14 && sizeof(S2) == 0x24, "");
static_assert(sizeof(CMsgContactInfo) == 0x420 && offsetof(CMsgContactInfoLayout, m_pInfo) == 0x41C, "");
typedef CMsgOfficialEudLayout::INFO	S3;
static_assert(offsetof(S3, dwData) == 0x00 && offsetof(S3, usType) == 0x04 && offsetof(S3, usAmount) == 0x06 && offsetof(S3, setInfo) == 0x08
		&& sizeof(S3) == 0x34, "");
static_assert(offsetof(MSG_PACKAGE_EUD_INFO, id) == 0x00 && offsetof(MSG_PACKAGE_EUD_INFO, dwPart43) == 0x04 && offsetof(MSG_PACKAGE_EUD_INFO, idOwner) == 0x08
		&& offsetof(MSG_PACKAGE_EUD_INFO, dwOfficialType) == 0x0C && offsetof(MSG_PACKAGE_EUD_INFO, nStar) == 0x10 && offsetof(MSG_PACKAGE_EUD_INFO, nSort) == 0x14
		&& offsetof(MSG_PACKAGE_EUD_INFO, ucLevel) == 0x18 && offsetof(MSG_PACKAGE_EUD_INFO, ucShowStar) == 0x19 && offsetof(MSG_PACKAGE_EUD_INFO, szName) == 0x1A
		&& sizeof(MSG_PACKAGE_EUD_INFO) == 0x2C, "");
static_assert(sizeof(CMsgOfficialEud) == 0x420 && offsetof(CMsgOfficialEudLayout, m_pInfo) == 0x41C, "");
static_assert(MSG_OFFICIALEUD_QUERY_EUD_LIST == 1 && MSG_OFFICIALEUD_APPOINT == 2 && MSG_OFFICIALEUD_DISMISS == 3 && MSG_OFFICIALEUD_QUERY_OFFICIAL_LIST == 4
		&& MSG_OFFICIALEUD_DEL_FROM_EUDLIST == 5 && MSG_OFFICIALEUD_DEL_FROM_OFFICIALLIST == 6 && MSG_OFFICIALEUD_CHANGE_PACKAGE == 7
		&& MSG_OFFICIALEUD_DELOFFICIAL_BYMETE == 8, "");
typedef CMsgQueryInfoLayout::INFO	S4;
static_assert(offsetof(S4, dwData) == 0x00 && offsetof(S4, idTarget) == 0x04 && offsetof(S4, ucKind) == 0x08 && offsetof(S4, usQueryType) == 0x0A
		&& offsetof(S4, szBuf) == 0x0C && sizeof(S4) == 0x10, "");
static_assert(offsetof(CMsgQueryInfoLayout, m_pInfo) == 0x41C && offsetof(CMsgQueryInfoLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(S4) + 1 == 0x3F1, "");
static_assert(sizeof(S4) - 1 == 0x0F, "");
static_assert(MSGQUERYINFO_EUDEMON == 1 && MSGQUERYINFO_ITEM == 2, "");

static_assert(_MSG_CONTACTPERSON == 1036 && _MSG_CONTACTINFO == 1037 && _MSG_OFFICIALEUD == 1040 && _MSG_QUERYINFO == 1041, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsg1036Tests)
{
public:
	TEST_METHOD(ContactInfoBuildsTheRecord)
	{
		CMsgContactInfo msg;
		Assert::IsTrue(msg.Create(0x11223344, 2310003, 120, 25, (USHORT)-5, 0x5566, 3, 7, 0x0102, "mate"));
		Assert::AreEqual((OBJID)1037, msg.GetType());
		Assert::AreEqual(0x28, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)2310003, WireDword(msg, 0x08));
		Assert::AreEqual((BYTE)120, WireByte(msg, 0x0C));
		Assert::AreEqual((BYTE)25, WireByte(msg, 0x0D));
		Assert::AreEqual((WORD)0xFFFB, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)0x5566, WireDword(msg, 0x10));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x14));
		Assert::AreEqual((BYTE)7, WireByte(msg, 0x15));
		Assert::AreEqual((WORD)0x0102, WireWord(msg, 0x16));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x14, "mate"));
	}

	TEST_METHOD(ContactInfoRefusesNoUser)
	{
		CMsgContactInfo msg;
		Assert::IsFalse(msg.Create(0, 1, 2, 3, 4, 5, 6, 7, 8, "x"));
		Assert::AreEqual((OBJID)1037, msg.GetType());
		Assert::AreEqual(0x24, msg.GetSize());
		Assert::IsTrue(msg.Create(9, 1, 2, 3, 4, 5, 6, 7, 8, NULL));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x18));
	}
};
