#include <windows.h>
#include "CppUnitTest.h"
#include "IDataThread.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(IDataThread) == 4, "");
static_assert(sizeof(IDataThreadObj) == 4, "");

namespace
{
	class CTestObj : public IDataThreadObj
	{
	public:
		explicit CTestObj(int nMode) : m_nMode(nMode), m_nLoads(0), m_nReleases(0), m_dwLoadThread(0) {}
		virtual __int64 GetID() { return 0x123456789LL; }
		virtual void Load() { m_dwLoadThread = ::GetCurrentThreadId(); ::InterlockedIncrement(&m_nLoads); }
		virtual int GetLoadMode() { return m_nMode; }
		virtual void Release() { ::InterlockedIncrement(&m_nReleases); }

		int m_nMode;
		volatile LONG m_nLoads;
		volatile LONG m_nReleases;
		volatile DWORD m_dwLoadThread;
	};

	IDataThreadObj* WaitLoaded(IDataThread* pThread)
	{
		for (int i = 0; i < 500; i++)
		{
			pThread->Process();
			IDataThreadObj* pObj = pThread->GetLoaded();
			if (pObj)
				return pObj;
			::Sleep(10);
		}
		return NULL;
	}
}

TEST_CLASS(DataThreadTests)
{
public:
	TEST_METHOD(CreatesAnIdleLoader)
	{
		IDataThread* pThread = DataThreadCreateNew();
		Assert::IsNotNull(pThread);
		Assert::AreEqual(TRUE, pThread->IsIdle());
		Assert::AreEqual(FALSE, pThread->Process());
		Assert::IsNull(pThread->GetLoaded());
		pThread->SetPriority(THREAD_PRIORITY_NORMAL);
		Assert::AreEqual(0, pThread->Release());
	}

	TEST_METHOD(LoadsAtOnceWhenTheObjectAsks)
	{
		IDataThread* pThread = DataThreadCreateNew();
		CTestObj obj(DATATHREAD_LOADMODE_ATONCE);
		Assert::IsTrue(pThread->AddRequest(&obj) == &obj);
		Assert::AreEqual(1L, (LONG)obj.m_nLoads);
		Assert::AreEqual(::GetCurrentThreadId(), (DWORD)obj.m_dwLoadThread);
		Assert::AreEqual(FALSE, pThread->Process());
		Assert::IsNull(pThread->GetLoaded());
		Assert::AreEqual(0L, (LONG)obj.m_nReleases);
		pThread->Release();
	}

	TEST_METHOD(LoadsAtOnceWhenSwitchedOn)
	{
		IDataThread* pThread = DataThreadCreateNew();
		pThread->SetLoadAtOnce(true);
		CTestObj obj(0);
		Assert::IsTrue(pThread->AddRequest(&obj) == &obj);
		Assert::AreEqual(1L, (LONG)obj.m_nLoads);
		Assert::AreEqual(::GetCurrentThreadId(), (DWORD)obj.m_dwLoadThread);
		pThread->SetLoadAtOnce(false);
		CTestObj obj2(2);
		Assert::IsNull(pThread->AddRequest(&obj2));
		Assert::AreEqual(0L, (LONG)obj2.m_nLoads);
		Assert::IsTrue(WaitLoaded(pThread) == &obj2);
		pThread->Release();
	}

	TEST_METHOD(QueuedObjectsLoadOnTheThreadInOrder)
	{
		IDataThread* pThread = DataThreadCreateNew();
		CTestObj a(0), b(0), c(0);
		Assert::IsNull(pThread->AddRequest(&a));
		Assert::IsNull(pThread->AddRequest(&b));
		Assert::IsNull(pThread->AddRequest(&c));
		Assert::AreEqual(0L, (LONG)a.m_nLoads);
		Assert::IsNull(pThread->GetLoaded());

		IDataThreadObj* p1 = WaitLoaded(pThread);
		IDataThreadObj* p2 = WaitLoaded(pThread);
		IDataThreadObj* p3 = WaitLoaded(pThread);
		Assert::IsTrue(p1 == &a);
		Assert::IsTrue(p2 == &b);
		Assert::IsTrue(p3 == &c);
		Assert::AreEqual(1L, (LONG)a.m_nLoads);
		Assert::AreEqual(1L, (LONG)b.m_nLoads);
		Assert::AreEqual(1L, (LONG)c.m_nLoads);
		Assert::AreNotEqual(::GetCurrentThreadId(), (DWORD)a.m_dwLoadThread);
		Assert::IsNull(pThread->GetLoaded());
		Assert::AreEqual(FALSE, pThread->Process());
		Assert::AreEqual(TRUE, pThread->IsIdle());
		Assert::AreEqual(0L, (LONG)a.m_nReleases);
		pThread->Release();
	}
};
