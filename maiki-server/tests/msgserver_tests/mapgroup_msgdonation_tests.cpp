#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgDonationSortList.h"
#include "DonationDynaSortMgr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgDonationSortListLayout : CMsgDonationSortList { typedef CMsgDonationSortList::MSG_Info INFO; using CMsgDonationSortList::m_pInfo; };

typedef CMsgDonationSortListLayout::INFO	D1;
static_assert(offsetof(D1, usAction) == 0x00 && offsetof(D1, dwData) == 0x02 && offsetof(D1, dwPgAmount) == 0x06 && offsetof(D1, usPart63) == 0x0A
		&& offsetof(D1, sAmount) == 0x0C && offsetof(D1, setMember) == 0x0E && offsetof(D1, dwMember) == 0x02, "");
static_assert(sizeof(((D1*)0)->setMember[0]) == 0x28 && sizeof(((D1*)0)->dwMember) == 0x28 && sizeof(DONATION_MEMBER) == 0x28, "");
static_assert(sizeof(D1) == 0x36, "");
static_assert(sizeof(D1) - sizeof(((D1*)0)->setMember) == 0x0E, "");
static_assert(sizeof(CMsgDonationSortList) == 0x420 && offsetof(CMsgDonationSortListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_DONATIONSORTLIST == 2060 && DONATIONSORTLIST_MEMBER == 1 && DONATIONSORTLIST_PAGE == 2, "");
static_assert(0x0E + 10 * 0x28 <= _MAX_MSGSIZE && _MAX_MSGSIZE == 0x400, "");

TEST_CLASS(MapGroupMsgDonationTests)
{
public:
	TEST_METHOD(RecordLandsWhereClientReadsIt)
	{
		D1 body;
		memset(&body, 0, sizeof(body));
		DONATION_MEMBER info;
		memset(&info, 0, sizeof(info));
		info.infoDonation.idUser	= 0x11223344;
		strcpy(info.infoDonation.szName, "Tester");
		info.infoDonation.i64Value	= 0x0000000155667788LL;
		info.usNobility				= 3;
		info.nRank					= 7;
		memcpy(body.setMember[0], &info, sizeof(info));
		const char* p = (const char*)&body;
		DWORD d; WORD w;
		memcpy(&d, p + 0x12 - 4, 4);		Assert::AreEqual((DWORD)0x11223344, d);
		Assert::AreEqual(0, strcmp(p + 0x16 - 4, "Tester"));
		memcpy(&d, p + 0x2A - 4, 4);		Assert::AreEqual((DWORD)0x55667788, d);
		memcpy(&d, p + 0x2E - 4, 4);		Assert::AreEqual((DWORD)0x00000001, d);
		memcpy(&w, p + 0x32 - 4, 2);		Assert::AreEqual((WORD)3, w);
		memcpy(&d, p + 0x36 - 4, 4);		Assert::AreEqual((DWORD)7, d);
	}
};
