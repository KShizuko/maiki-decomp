#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTalk.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgTalkLayout : CMsgTalk { const char* Info() const { return *(char* const*)((const char*)this + 0x41C); } };

static_assert(sizeof(CMsgTalk) == 0x42C, "");
static_assert(_MSG_TALK == 1004 && _TXTATR_NORMAL == 2000 && _TXTATR_PRIVATE == 2001 && _TXTATR_TALK == 2007 && _TXTATR_FAMILY_ANNOUNCE == 2130, "");

namespace
{
	DWORD	ReadDword(const char* p)	{ DWORD d; memcpy(&d, p, 4); return d; }
	WORD	ReadWord(const char* p)		{ WORD w; memcpy(&w, p, 2); return w; }
	int		PackString(const char* pPack, int nIndex, char* pOut)
	{
		int nAmount = (BYTE)pPack[0];
		const char* p = pPack + 1;
		for(int i = 0; i < nAmount; i++)
		{
			int nLen = (BYTE)*p++;
			if(i == nIndex) { memcpy(pOut, p, nLen); pOut[nLen] = 0; return nLen; }
			p += nLen;
		}
		return -1;
	}
}

TEST_CLASS(MapGroupMsgTalkTests)
{
public:
	TEST_METHOD(TalkPointsAtTheBody)
	{
		CMsgTalkLayout msg;
		Assert::IsTrue((const void*)msg.Info() == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(TalkBuildsTwoThousandEightsBody)
	{
		CMsgTalkLayout msg;
		Assert::IsTrue(msg.Create("Speaker", "Hearer", "words here", "emo", 0x00ABCDEF, 2001, 0, 0x12345678) == TRUE);
		const char* pBody = msg.Info();
		Assert::AreEqual((DWORD)0x00ABCDEF, ReadDword(pBody + 0x00));
		Assert::AreEqual((WORD)2001, ReadWord(pBody + 0x04));
		Assert::AreEqual((WORD)0, ReadWord(pBody + 0x06));
		Assert::AreEqual((DWORD)0xFFFFFFFF, ReadDword(pBody + 0x0C));
		Assert::AreEqual((DWORD)0x12345678, ReadDword(pBody + 0x10));
		Assert::AreEqual(4, (int)(BYTE)pBody[0x14]);
		char sz[256];
		Assert::AreEqual(7, PackString(pBody + 0x14, 0, sz));	Assert::AreEqual("Speaker", sz);
		Assert::AreEqual(6, PackString(pBody + 0x14, 1, sz));	Assert::AreEqual("Hearer", sz);
		Assert::AreEqual(3, PackString(pBody + 0x14, 2, sz));	Assert::AreEqual("emo", sz);
		Assert::AreEqual(10, PackString(pBody + 0x14, 3, sz));	Assert::AreEqual("words here", sz);
		int nPack = 1 + (1 + 7) + (1 + 6) + (1 + 3) + (1 + 10);
		Assert::AreEqual(0x17 + nPack, msg.GetSize());
		Assert::AreEqual((OBJID)_MSG_TALK, msg.GetType());
	}

	TEST_METHOD(TalkShortFormPushesTheDefaults)
	{
		CMsgTalkLayout msg;
		Assert::IsTrue(msg.Create("abcdefg") == TRUE);
		const char* pBody = msg.Info();
		Assert::AreEqual((DWORD)0xFFFFFF, ReadDword(pBody + 0x00));
		Assert::AreEqual((WORD)_TXTATR_NORMAL, ReadWord(pBody + 0x04));
		Assert::AreEqual((DWORD)0, ReadDword(pBody + 0x10));
		char sz[256];
		PackString(pBody + 0x14, 0, sz);	Assert::AreEqual(SYSTEM_NAME, sz);
		PackString(pBody + 0x14, 1, sz);	Assert::AreEqual(ALLUSERS_NAME, sz);
		Assert::AreEqual(0, PackString(pBody + 0x14, 2, sz));
	}

	TEST_METHOD(TalkBuilderBounds)
	{
		char sz15[16], sz16[17], sz255[256], sz256[257];
		memset(sz15, 'a', 15); sz15[15] = 0;
		memset(sz16, 'a', 16); sz16[16] = 0;
		memset(sz255, 'w', 255); sz255[255] = 0;
		memset(sz256, 'w', 256); sz256[256] = 0;
		CMsgTalk msg;
		Assert::IsTrue(msg.Create(sz15, sz15, sz255, sz15) == TRUE);
		Assert::IsTrue(msg.Create(sz16, "h", "w") == FALSE);
		Assert::IsTrue(msg.Create("s", sz16, "w") == FALSE);
		Assert::IsTrue(msg.Create("s", "h", sz256) == FALSE);
		Assert::IsTrue(msg.Create("s", "h", "w", sz16) == FALSE);
		Assert::IsTrue(msg.Create((LPCTSTR)NULL, "h", "w") == FALSE);
		Assert::IsTrue(msg.Create("s", (LPCTSTR)NULL, "w") == FALSE);
		Assert::IsTrue(msg.Create("s", "h", (LPCTSTR)NULL) == FALSE);
		Assert::IsTrue(msg.Create("s", "h", "w", (LPCTSTR)NULL) == TRUE);
	}

	TEST_METHOD(TalkParsesTheBytesTheClientSends)
	{
		char buf[0x40];
		memset(buf, 0, sizeof(buf));
		DWORD dwColor = 0xFFFFFF;	memcpy(buf + 0, &dwColor, 4);
		WORD usAttr = 2007;			memcpy(buf + 4, &usAttr, 2);
		const char pack[] = { 4, 2, 'P', 'C', 3, 'A', 'l', 'l', 0, 2, '/', 'x' };
		memcpy(buf + 0x14, pack, sizeof(pack));
		CMsgTalkLayout msg;
		Assert::IsTrue(msg.Create((char*)NULL, sizeof(buf)) == FALSE);
		Assert::IsTrue(msg.Create(buf, 0x14 + sizeof(pack)) == TRUE);
		Assert::AreEqual((WORD)2007, ReadWord(msg.Info() + 4));
		Assert::AreEqual((DWORD)0, ReadDword(msg.Info() + 0x0C));
		Assert::AreEqual(0, memcmp(msg.Info() + 0x14, pack, sizeof(pack)));
	}
};
