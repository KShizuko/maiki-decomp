#include "stdafx.h"
#include "WMPPlayer4.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CWMPPlayer4) == sizeof(CWnd), "");
static_assert(std::is_base_of<CWnd, CWMPPlayer4>::value, "");
static_assert(std::is_polymorphic<CWMPPlayer4>::value, "");

struct WMPPlayer4Probe
{
    static CLSID const& Clsid(CWMPPlayer4& w) { return w.GetClsid(); }
};

TEST_CLASS(ClientWMPPlayer4Header)
{
public:
    TEST_METHOD(TheRuntimeClassIsRight)
    {
        CRuntimeClass* pClass = RUNTIME_CLASS(CWMPPlayer4);
        Assert::IsTrue(0 == strcmp(pClass->m_lpszClassName, "CWMPPlayer4"));
        Assert::IsTrue(pClass->m_nObjectSize == (int)sizeof(CWMPPlayer4));
        Assert::IsTrue(pClass->m_wSchema == 0xFFFF);
        Assert::IsTrue(pClass->m_pfnCreateObject != NULL);
        Assert::IsTrue(pClass->IsDerivedFrom(RUNTIME_CLASS(CWnd)));
    }

    TEST_METHOD(CreateObjectMakesAPlayer)
    {
        CObject* pObj = RUNTIME_CLASS(CWMPPlayer4)->CreateObject();
        Assert::IsTrue(pObj != NULL);
        Assert::IsTrue(pObj->IsKindOf(RUNTIME_CLASS(CWMPPlayer4)));
        delete pObj;
    }

    TEST_METHOD(TheClsidIsTheMediaPlayers)
    {
        CWMPPlayer4 w;
        const CLSID& c = WMPPlayer4Probe::Clsid(w);
        Assert::IsTrue(c.Data1 == 0x6BF52A52);
        Assert::IsTrue(c.Data2 == 0x394A);
        Assert::IsTrue(c.Data3 == 0x11D3);
        static const BYTE d4[8] = { 0xB1, 0x53, 0x00, 0xC0, 0x4F, 0x79, 0xFA, 0xA6 };
        Assert::IsTrue(0 == memcmp(c.Data4, d4, 8));
    }
};
