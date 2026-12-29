#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgBoothBusInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(_MSG_BOOTHBUSINFO == 1129, "");
static_assert(std::is_same<decltype(((CMsgBoothBusInfo*)0)->Create((CNpc*)0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgBoothBusInfo*)0)->Create((char*)0, (DWORD)0)), BOOL>::value, "");

#ifdef	NDEBUG
struct CMsgBoothBusInfoLayout : CMsgBoothBusInfo { typedef CMsgBoothBusInfo::MSG_Info INFO; using CMsgBoothBusInfo::m_pInfo; };
typedef CMsgBoothBusInfoLayout::INFO BOOTHBUS_INFO;
static_assert(offsetof(BOOTHBUS_INFO, dwIncome) + 4 == 0x04 && offsetof(BOOTHBUS_INFO, dwInitialPrice) + 4 == 0x08
		&& offsetof(BOOTHBUS_INFO, i64Value) + 4 == 0x0C && offsetof(BOOTHBUS_INFO, i64Price) + 4 == 0x14, "");
static_assert(offsetof(BOOTHBUS_INFO, idOwner) + 4 == 0x1C && offsetof(BOOTHBUS_INFO, usOwnerType) + 4 == 0x20
		&& sizeof(((BOOTHBUS_INFO*)0)->usOwnerType) == 2 && offsetof(BOOTHBUS_INFO, usData0) + 4 == 0x22
		&& sizeof(((BOOTHBUS_INFO*)0)->usData0) == 2 && offsetof(BOOTHBUS_INFO, szBuf) + 4 == 0x24, "");
static_assert(offsetof(CMsgBoothBusInfoLayout, m_pInfo) == 0x41C && sizeof(CMsgBoothBusInfo) == 0x42C, "");
#endif
