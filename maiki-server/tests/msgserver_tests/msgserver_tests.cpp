#include "StdAfx.h"
#include "CppUnitTest.h"
#include "define.h"
#include "networkdef.h"
#include "protocol.h"
#include "I_Shell.h"
#include "INetMsgProxy.h"
#include "I_RoleDef.h"
#include "P_ServerManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(MsgServerHeaderTests)
{
public:
	TEST_METHOD(PacketsRoundTrip)
	{
		char buf[MAX_PACKETSIZE];
		const char body[] = "abcd";
		Assert::AreEqual(8, UnitePacket(buf, sizeof(buf), _MSG_WALKEX, body, 4));
		OBJID idPacket = 0;
		char* pMsg = NULL;
		int nMsgSize = 0;
		Assert::AreEqual(8, SplitPacket(buf, 8, &idPacket, &pMsg, &nMsgSize));
		Assert::AreEqual((OBJID)3005, idPacket);
		Assert::AreEqual(4, nMsgSize);
		Assert::IsTrue(pMsg == buf + 4);
		Assert::AreEqual(0, UnitePacket(buf, sizeof(buf), _MSG_TALK, body, MAX_PACKETSIZE - 3));
		*(unsigned short*)buf = MAX_PACKETSIZE + 1;
		Assert::AreEqual(0, SplitPacket(buf, MAX_PACKETSIZE + 8, &idPacket, &pMsg, &nMsgSize));
	}

	TEST_METHOD(NpcPacketsRoundTrip)
	{
		char buf[MAX_PACKETSIZE];
		const char body[] = "abcd";
		Assert::AreEqual(12, UniteNpcPacket(buf, sizeof(buf), _MSG_AINPCINFO, body, 4, 400123));
		OBJID idPacket = 0, idNpc = 0;
		char* pMsg = NULL;
		int nMsgSize = 0;
		Assert::AreEqual(12, SplitNpcPacket(buf, 12, &idPacket, &pMsg, &nMsgSize, &idNpc));
		Assert::AreEqual((OBJID)20001, idPacket);
		Assert::AreEqual((OBJID)400123, idNpc);
		Assert::AreEqual(4, nMsgSize);
	}

	TEST_METHOD(SocketIdIsSignedShort)
	{
		SOCKET_ID idSocket = SOCKET_NONE;
		Assert::IsTrue(idSocket == SOCKET_NONE);
		Assert::AreEqual((unsigned short)0xFFFF, *(unsigned short*)&idSocket);
		Assert::IsTrue(idSocket < 0);
	}

	static float RadianRounded(float x, float y)
	{
		const float PI = static_cast<float>(3.1415926535);
		float fDistance = sqrt(x*x + y*y), fQuotient = x / fDistance, fRadian = asin(fQuotient);
		return y > 0 ? (PI/2 - fRadian) : (fRadian + PI*3/2);
	}
	TEST_METHOD(FanEdgeAsTheX87)
	{
		struct { float ax, ay, bx, by; int nAngle; bool bIn; } a[] =
			{ { -12, 0, -8, -8, 90, true }, { -12, 0, 0, -12, 180, true }, { -12, 0, 1, 1, 270, false },
			  { -8, -6, -7, 1, 90, true }, { -6, -2, -3, -6, 90, false }, { -8, -8, 1, -1, 180, false }, { -8, -7, 7, -8, 180, true },
			  { -8, -4, 1, 3, 270, false }, { 1, 1, -8, 0, 270, true } };
		const float PI = static_cast<float>(3.1415926535);
		for(int i = 0; i < 9; i++)
		{
			float fHalf = a[i].nAngle * (PI / 360), fDir = GetRadian(0, 0, a[i].ax, a[i].ay);
			double fDelta = fabs(fDir - GetRadianD(0, 0, a[i].bx, a[i].by));
			Assert::AreEqual(a[i].bIn, fDelta <= fHalf || fDelta >= (double)(2*PI) - fHalf);
			float fRounded = fabs(RadianRounded(a[i].ax, a[i].ay) - RadianRounded(a[i].bx, a[i].by));
			double fStored = fabs((double)fDir - GetRadian(0, 0, a[i].bx, a[i].by));
			if(i >= 3)	fRounded = (float)fStored;
			Assert::AreNotEqual(a[i].bIn, i < 3 ? (fRounded <= fHalf || fRounded >= 2*PI - fHalf) : (fStored <= fHalf || fStored >= 2*PI - fHalf));
		}
	}
	TEST_METHOD(GetRadianQuadrants)
	{
		Assert::AreEqual(1.5707964f, GetRadian(0, 0, 0, 5), 1e-6f);
		Assert::AreEqual(4.712389f + 1.5707964f, GetRadian(0, 0, 5, 0), 1e-5f);
	}
};
