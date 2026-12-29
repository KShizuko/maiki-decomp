#include "CppUnitTest.h"
#include <windows.h>
#include <type_traits>
#include "roleview_fakes.h"
#include "TerrainNpcView.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(IRoleView) == 4, "");
static_assert(std::is_same<decltype(&RoleViewCreate), IRoleView* (*)(int)>::value, "");
static_assert(_ROLE_VIEW_TERRAIN == 9 && _ROLE_VIEW_NPCX == 10 && _ROLE_VIEW_TERRAIN2 == 11 && _VAR_BLEND == 36, "");

TEST_CLASS(RoleViewFactory)
{
public:
    TEST_METHOD(TheRefusals)
    {
        Assert::IsNull(RoleViewCreate(_ROLE_VIEW_NONE));
        Assert::IsNull(RoleViewCreate(_ROLE_VIEW_MAPMAGICOBJ));
        Assert::IsNull(RoleViewCreate(12));
        Assert::IsNull(RoleViewCreate(-1));
    }

    TEST_METHOD(TheEleventhTypeIsATerrainNpc)
    {
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TERRAIN2);
        Assert::IsNotNull(pView);
        Assert::IsTrue(dynamic_cast<CTerrainNpcView*>(pView) != NULL);
        Assert::IsFalse(pView->PrepareAction(100) != 0);
        pView->Release();
    }

    TEST_METHOD(TheDllExportsTheFactory)
    {
        HMODULE hThis = NULL;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR) &Fakes::Reset, &hThis);
        char szPath[MAX_PATH];
        GetModuleFileNameA(hThis, szPath, MAX_PATH);
        strcpy_s(strrchr(szPath, '\\') + 1, MAX_PATH - (strrchr(szPath, '\\') + 1 - szPath), "RoleView.dll");
        HMODULE h = LoadLibraryA(szPath);
        Assert::IsNotNull(h);
        Assert::IsNotNull((void*) GetProcAddress(h, "RoleViewCreate"));
    }
};
