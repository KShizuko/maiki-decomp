#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "CppUnitTest.h"
#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgMapItem.h"
#include "MsgPackage.h"
#include "MsgItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MapGroupMsgItem2MoreTests)
{
public:
	TEST_METHOD(PickBuilderGivesTwentyFourBytes)
	{
		CMsgMapItem msg;
		Assert::IsTrue(msg.Create(0x11223344, 100, 200, MSGMAPITEM_PICK) != FALSE);
		Assert::AreEqual(0x14, msg.GetSize());
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(0x44, (int)p[0]); Assert::AreEqual(100, (int)(p[8] | p[9] << 8)); Assert::AreEqual(200, (int)(p[0x0A] | p[0x0B] << 8)); Assert::AreEqual(3, (int)p[0x0C]);
		Assert::IsFalse(msg.Create(ID_NONE, 1, 1, MSGMAPITEM_PICK) != FALSE);
	}
	TEST_METHOD(SixArgumentBuilderPutsItsWordAtBody0E)
	{
		CMsgMapItem msg;
		Assert::IsTrue(msg.Create(7, MSGMAPITEM_CREATE, 1000, 3, 4, 0xBEEF) != FALSE);
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(0x14, msg.GetSize()); Assert::AreEqual(0xBEEF, (int)(p[0x0E] | p[0x0F] << 8)); Assert::AreEqual(1000, (int)(p[4] | p[5] << 8));
	}
	TEST_METHOD(PackageCheckoutIsTheClientsLayout)
	{
		CMsgPackage msg;
		Assert::IsTrue(msg.Create(MSGPACKAGE_CHECKOUT, 0x100, 0x200, MSGPACKAGE_TYPE_STORAGE, 0x300) != FALSE);
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(0x5C, msg.GetSize()); Assert::AreEqual(2, (int)p[4]); Assert::AreEqual(10, (int)p[5]); Assert::AreEqual(0x200, (int)(p[8] | p[9] << 8));
		for(int i = 0x0C; i < 0x5C; i++)
			Assert::AreEqual(0, (int)p[i]);
	}
	TEST_METHOD(TwoArgumentItemCreateDefaultsTheDataToFFh)
	{
		CMsgItem msg;
		Assert::IsTrue(msg.Create(0x1234, 26) != FALSE);
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(0x10, msg.GetSize());
		Assert::AreEqual(0xFFu, (unsigned)(p[4] | p[5] << 8 | p[6] << 16 | (unsigned)p[7] << 24));
		Assert::AreEqual(26, (int)(p[8] | p[9] << 8));
		Assert::AreEqual(0u, (unsigned)(p[0x0C] | p[0x0D] << 8 | p[0x0E] << 16 | (unsigned)p[0x0F] << 24));
	}
};
