#include "CppUnitTest.h"
#include <cstring>
#include <cstdio>
#include "StackWalk.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static void StackWalkMarker() {}

TEST_CLASS(ClientStackWalk)
{
public:
    TEST_METHOD(ModuleByAddressNamesTheModuleAndItsBase)
    {
        char szModule[MAX_PATH];
        DWORD dwBase = 0;
        Assert::IsTrue(GetModuleByAddress((DWORD) &StackWalkMarker, szModule, &dwBase) != FALSE);
        HMODULE hSelf = NULL;
        ::GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            (LPCSTR) &StackWalkMarker, &hSelf);
        Assert::IsTrue(dwBase == (DWORD) hSelf);
        Assert::IsTrue(strlen(szModule) > 0);
    }

    TEST_METHOD(ModuleByAddressAnswersFalseAndAnEmptyNameOutsideAnyModule)
    {
        char szModule[MAX_PATH] = "x";
        DWORD dwBase = 0x12345678;
        Assert::IsTrue(GetModuleByAddress(0x10, szModule, &dwBase) == FALSE);
        Assert::IsTrue(szModule[0] == 0);
        Assert::IsTrue(dwBase == 0x12345678);
    }

    TEST_METHOD(WalksTheChainFromTheExceptionsContext)
    {
        DWORD frame[2] = { 0, (DWORD) &StackWalkMarker };
        CONTEXT ctx;
        memset(&ctx, 0, sizeof(ctx));
        ctx.Ebp = (DWORD) frame;
        EXCEPTION_RECORD rec;
        memset(&rec, 0, sizeof(rec));
        rec.ExceptionAddress = (PVOID) &StackWalkMarker;
        EXCEPTION_POINTERS info = { &rec, &ctx };

        char szBuf[1024];
        memset(szBuf, 'x', sizeof(szBuf));
        DWORD dwAnswer = GetCallStack(10, szBuf, &info);
        Assert::IsTrue(dwAnswer == (DWORD) szBuf);

        char szModule[MAX_PATH];
        DWORD dwBase = 0;
        GetModuleByAddress((DWORD) &StackWalkMarker, szModule, &dwBase);
        char szExpected[1024];
        sprintf(szExpected, "(%s %p:0) (%p:1) ", szModule, (void*) ((DWORD) &StackWalkMarker - dwBase),
            (void*) ((DWORD) &StackWalkMarker - dwBase));
        Assert::AreEqual(szExpected, szBuf);
    }

    TEST_METHOD(AnUnreadableFirstFrameAnswersZeroAndAnEmptyText)
    {
        CONTEXT ctx;
        memset(&ctx, 0, sizeof(ctx));
        EXCEPTION_RECORD rec;
        memset(&rec, 0, sizeof(rec));
        rec.ExceptionAddress = (PVOID) 0x10;
        EXCEPTION_POINTERS info = { &rec, &ctx };
        char szBuf[64] = "x";
        Assert::IsTrue(GetCallStack(10, szBuf, &info) == 0);
        Assert::IsTrue(szBuf[0] == 0);
        Assert::IsTrue(GetCallStack(-1, szBuf, &info) == 0);
    }

    TEST_METHOD(DepthZeroWithNoBufferAnswersTheFirstReturnAddress)
    {
        CONTEXT ctx;
        memset(&ctx, 0, sizeof(ctx));
        EXCEPTION_RECORD rec;
        memset(&rec, 0, sizeof(rec));
        rec.ExceptionAddress = (PVOID) &StackWalkMarker;
        EXCEPTION_POINTERS info = { &rec, &ctx };
        Assert::IsTrue(GetCallStack(0, NULL, &info) == (DWORD) &StackWalkMarker);
    }
};
