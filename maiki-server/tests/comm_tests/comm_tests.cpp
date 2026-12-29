#include "MessagePort.h"
#include "CppUnitTest.h"
#include <string.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

unsigned int	g_nClientMsgType = 0;
unsigned int	g_nKernelMsgType = 0;

TEST_CLASS(MessagePortTests)
{
public:
	TEST_METHOD_INITIALIZE(Open)		{ Assert::IsTrue(CMessagePort::InitPortSet(3)); }
	TEST_METHOD_CLEANUP(Close)			{ CMessagePort::ClearPortSet(); }

	TEST_METHOD(SendThenRecv)
	{
		IMessagePort* p0 = CMessagePort::GetInterface(0);
		IMessagePort* p2 = CMessagePort::GetInterface(2);
		Assert::IsTrue(p0->Open());
		Assert::IsTrue(p2->Open());
		int n = 12345;
		Assert::IsTrue(p0->Send(2, 7, VARTYPE_INT, &n));
		Assert::IsTrue(p2->WaitMsg(0));
		int nOut = 0;
		CMessageStatus cStatus;
		Assert::IsTrue(p2->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &nOut, &cStatus));
		Assert::AreEqual(12345, nOut);
		Assert::AreEqual(0, cStatus.m_nPortFrom);
		Assert::AreEqual(7, cStatus.m_nPacket);
		Assert::IsFalse(p2->Recv(PORT_ANY, PACKET_ANY, VARTYPE_INT, &nOut, &cStatus));
	}

	TEST_METHOD(SendTwoBuffersAsOne)
	{
		IMessagePort* p1 = CMessagePort::GetInterface(1);
		IMessagePort* p2 = CMessagePort::GetInterface(2);
		p1->Open(); p2->Open();
		Assert::IsTrue(p1->Send(2, 9, "ab", 2, "cd", 3));
		char buf[16] = { 0 };
		CMessageStatus cStatus;
		Assert::IsTrue(p2->Recv(1, 9, STRUCT_TYPE(buf), buf, &cStatus));
		Assert::AreEqual("abcd", buf);
		Assert::AreEqual(5, (int)cStatus.m_nVarType);
	}

	TEST_METHOD(RecvMatchesPortAndPacket)
	{
		IMessagePort* p0 = CMessagePort::GetInterface(0);
		IMessagePort* p1 = CMessagePort::GetInterface(1);
		IMessagePort* p2 = CMessagePort::GetInterface(2);
		p0->Open(); p1->Open(); p2->Open();
		int a = 1, b = 2;
		p0->Send(2, 5, VARTYPE_INT, &a);
		p1->Send(2, 6, VARTYPE_INT, &b);
		int nOut = 0;
		Assert::IsTrue(p2->Recv(1, PACKET_ANY, VARTYPE_INT, &nOut, NULL));
		Assert::AreEqual(2, nOut);
		Assert::IsTrue(p2->Recv(PORT_ANY, 5, VARTYPE_INT, &nOut, NULL));
		Assert::AreEqual(1, nOut);
		Assert::AreEqual(0, CMessagePort::GetQueueSize(2));
	}

	TEST_METHOD(ClosedPortAndInvalidPort)
	{
		IMessagePort* p0 = CMessagePort::GetInterface(0);
		int n = 3;
		Assert::IsFalse(p0->Send(1, 1, VARTYPE_INT, &n));
		p0->Open();
		Assert::IsTrue(p0->Send(INVALID_PORT, 1, VARTYPE_INT, &n));
		Assert::IsTrue(p0->Close());
		Assert::IsFalse(p0->IsOpen());
	}
};

#include "InternetPort.h"
#pragma comment(lib, "ws2_32.lib")

struct CTestInternetPort : public CInternetPort
{
	CTestInternetPort() : CInternetPort(0)		{ m_nState = STATE_OK; m_nPortSize = 2; }
	bool	Push(int nPort, int nPacket, VAR_TYPE nVarType, const void* buf)		{ return PushMsg(nPort, nPacket, nVarType, buf); }
	bool	Pop(int* pPort, int* pPacket, VAR_TYPE* pVarType, void* buf)			{ return PopMsg(pPort, pPacket, pVarType, buf); }
	static int	SizeOf(int type)												{ return SIZE_OF_TYPE(type); }
};

TEST_CLASS(InternetPortTests)
{
public:
	TEST_METHOD(SizeOfType)
	{
		Assert::AreEqual(37, CTestInternetPort::SizeOf(37));
		Assert::AreEqual(1, CTestInternetPort::SizeOf(VARTYPE_CHAR));
		Assert::AreEqual(2, CTestInternetPort::SizeOf(VARTYPE_USHORT));
		Assert::AreEqual(4, CTestInternetPort::SizeOf(VARTYPE_UINT));
		Assert::AreEqual(8, CTestInternetPort::SizeOf(VARTYPE_DOUBLE));
	}

	TEST_METHOD(PushThenPopKeepsTheData)
	{
		CTestInternetPort port;
		char bufIn[1000], bufOut[1000];
		for(int i = 0; i < 1000; i++)
			bufIn[i] = (char)(i * 7);
		Assert::IsTrue(port.Push(1, 5, STRUCT_TYPE(bufIn), bufIn));
		int nPort = PORT_ANY, nPacket = PACKET_ANY;
		VAR_TYPE nVarType;
		Assert::IsTrue(port.Pop(&nPort, &nPacket, &nVarType, bufOut));
		Assert::AreEqual(1, nPort);
		Assert::AreEqual(5, nPacket);
		Assert::AreEqual(0, memcmp(bufIn, bufOut, 1000));
	}
};
