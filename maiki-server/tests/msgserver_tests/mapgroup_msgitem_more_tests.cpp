#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#include "AllMsg.h"
#include "MsgDataArray.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MsgDataArrayTests)
{
public:
	TEST_METHOD(LongBuilderWritesActionCountAndDwords)
	{
		CMsgDataArray msg;
		long setData[3] = { 1001, 2, 0x12345678 };
		Assert::IsTrue(msg.Create(_DATAARRAY_TEAM_XP_SHARE_DEF, 3, setData) != FALSE);
		Assert::AreEqual(2036, (int)msg.GetType());
		Assert::AreEqual(4 + 3 * 4, msg.GetSize());
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(200, (int)p[0]);
		Assert::AreEqual(3, (int)p[1]);
		Assert::AreEqual(0, memcmp(p + 4, setData, sizeof(setData)));
	}
	TEST_METHOD(UnsignedLongBuilderMatchesTheLongOne)
	{
		CMsgDataArray msg;
		unsigned long setData[1] = { 0xCAFEF00D };
		Assert::IsTrue(msg.Create(_DATAARRAY_REMOVE_EUDGHOSTCONTRACT, 1, setData));
		Assert::AreEqual(8, msg.GetSize());
		const unsigned char* p = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual(206, (int)p[0]);
		Assert::AreEqual(1, (int)p[1]);
		Assert::AreEqual(0xCAFEF00Dul, *(const unsigned long*)(p + 4));
	}
	TEST_METHOD(WordAndByteBuildersSizeByTheirWidth)
	{
		CMsgDataArray msg;
		unsigned short setWord[5] = { 1, 2, 3, 4, 5 };
		Assert::IsTrue(msg.Create(_DATAARRAY_SUPERIOR_SORT, 5, setWord) != FALSE);
		Assert::AreEqual(4 + 5 * 2, msg.GetSize());
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 4, setWord, sizeof(setWord)));
		char setChar[3] = { 7, 8, 9 };
		Assert::IsTrue(msg.Create(_DATAARRAY_ACTION_MEDAL, 3, setChar) != FALSE);
		Assert::AreEqual(4 + 3, msg.GetSize());
		Assert::AreEqual(0, (int)(unsigned char)msg.GetBuf()[0]);
		Assert::AreEqual(3, (int)(unsigned char)msg.GetBuf()[1]);
	}
	TEST_METHOD(EightByteBuilderCopiesWholeElements)
	{
		CMsgDataArray msg;
		unsigned __int64 setData[2] = { 0x0000000500000006ui64, 0xFFFFFFFF00000001ui64 };
		Assert::IsTrue(msg.Create(_DATAARRAY_PROVINCE_INFO, 2, setData) != FALSE);
		Assert::AreEqual(4 + 2 * 8, msg.GetSize());
		const unsigned long* d = (const unsigned long*)(msg.GetBuf() + 4);
		Assert::AreEqual(6ul, d[0]);
		Assert::AreEqual(5ul, d[1]);
		Assert::AreEqual(1ul, d[2]);
		Assert::AreEqual(0xFFFFFFFFul, d[3]);
	}
	TEST_METHOD(HeadThenAppendGrows)
	{
		CMsgDataArray msg;
		Assert::IsTrue(msg.CreateHead(_DATAARRAY_EQUIPMENT_UNLOCK_END) != FALSE);
		Assert::AreEqual(4, msg.GetSize());
		Assert::AreEqual(0, (int)(unsigned char)msg.GetBuf()[1]);
		long a[2] = { 11, 12 }, b[1] = { 13 };
		Assert::IsTrue(msg.AppendData(2, a));
		Assert::IsTrue(msg.AppendData(1, b));
		Assert::AreEqual(4 + 3 * 4, msg.GetSize());
		Assert::AreEqual(3, (int)(unsigned char)msg.GetBuf()[1]);
		const long* d = (const long*)(msg.GetBuf() + 4);
		Assert::AreEqual(11L, d[0]);
		Assert::AreEqual(12L, d[1]);
		Assert::AreEqual(13L, d[2]);
	}
};
