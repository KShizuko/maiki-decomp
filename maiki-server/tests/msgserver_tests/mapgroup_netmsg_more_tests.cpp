#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <string>
#include "CppUnitTest.h"

#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static const OBJID s_setKept[] = {
	1004, 1006, 1008, 1009, 1010, 1012, 1014, 1015, 1016, 1017, 1019, 1021, 1022, 1023, 1025, 1026, 1028, 1030, 1031, 1032, 1033,
	1034, 1035, 1056, 1101, 1102, 1103, 1104, 1105, 1106, 1107, 1108, 1109, 1110, 1111, 1112, 1113, 1114, 1116, 1117, 1118, 1119,
	1123, 1124, 1136, 1137, 1139, 2030, 2031, 2032, 2033, 2035, 2036, 2037, 2038, 2039, 2041, 2042, 2043, 2045, 2046, 2049, 2051,
	2052, 2053, 2054, 2056, 3005, 3007, 20001, 20002,
	1036, 1037, 1040, 1041,
	1043, 1142, 2065,
};
static const OBJID s_setPlacementOnly[]	= { 2057, 2058, 2059, 2060, 2061, 2062 };
static const OBJID s_setNone[] = { 1005, 1024, 1027, 1044, 1045, 1046, 1121, 2048, 2064, 	1001, 1002, 1126, 2050, 2034, 2040, 1115, 1122, 1125, 1051, 1090 };

TEST_CLASS(MapGroupNetMsgMoreTests)
{
public:
	TEST_METHOD(HeapFactoryTypeSet)
	{
		char buf[4] = { 0 };
		for(int i = 0; i < sizeof(s_setKept)/sizeof(s_setKept[0]); i++)
		{
			CNetMsg* pMsg = CNetMsg::CreateMsg(s_setKept[i], buf, sizeof(buf));
			Assert::IsNotNull(pMsg, std::to_wstring(s_setKept[i]).c_str());
			delete pMsg;
		}
		CNetMsg* pBeauty = CNetMsg::CreateMsg(20003, buf, sizeof(buf));
		Assert::IsNotNull(pBeauty);
		delete pBeauty;
		for(int i = 0; i < sizeof(s_setPlacementOnly)/sizeof(s_setPlacementOnly[0]); i++)
			Assert::IsNull(CNetMsg::CreateMsg(s_setPlacementOnly[i], buf, sizeof(buf)), std::to_wstring(s_setPlacementOnly[i]).c_str());
		for(int i = 0; i < sizeof(s_setNone)/sizeof(s_setNone[0]); i++)
			Assert::IsNull(CNetMsg::CreateMsg(s_setNone[i], buf, sizeof(buf)), std::to_wstring(s_setNone[i]).c_str());
	}

	TEST_METHOD(PlacementFactoryTypeSet)
	{
		static char bufStack[0x1400];
		for(int i = 0; i < sizeof(s_setKept)/sizeof(s_setKept[0]); i++)
			Assert::IsTrue(CNetMsg::CreateMsg(bufStack, s_setKept[i]) == (CNetMsg*)bufStack, std::to_wstring(s_setKept[i]).c_str());
		for(int i = 0; i < sizeof(s_setPlacementOnly)/sizeof(s_setPlacementOnly[0]); i++)
			Assert::IsTrue(CNetMsg::CreateMsg(bufStack, s_setPlacementOnly[i]) == (CNetMsg*)bufStack);
		Assert::IsNull(CNetMsg::CreateMsg(bufStack, 20003));
		for(int i = 0; i < sizeof(s_setNone)/sizeof(s_setNone[0]); i++)
			Assert::IsNull(CNetMsg::CreateMsg(bufStack, s_setNone[i]), std::to_wstring(s_setNone[i]).c_str());
		Assert::IsNull(CNetMsg::CreateMsg(NULL, 1004));
	}

	TEST_METHOD(MakeClientAndNpcMsgSetTheSocket)
	{
		static char bufStack[0x1400];
		char body[0x20] = { 0 };
		CNetMsg* pMsg = CNetMsg::CreateMsg(bufStack, 20002);
		Assert::IsTrue(pMsg->MakeClientMsg(4, 7, 20002, body, sizeof(body), 0));
		Assert::IsFalse(pMsg->IsNpcMsg());
		Assert::AreEqual((SOCKET_ID)7, pMsg->GetSocketID());
		pMsg->~CNetMsg();
		pMsg = CNetMsg::CreateMsg(bufStack, 20002);
		Assert::IsTrue(pMsg->MakeNpcMsg(4, 9, 20002, body, sizeof(body), 0));
		Assert::IsTrue(pMsg->IsNpcMsg());
		Assert::AreEqual((OBJID)9, pMsg->GetNpcID());
		pMsg->~CNetMsg();
	}
};
