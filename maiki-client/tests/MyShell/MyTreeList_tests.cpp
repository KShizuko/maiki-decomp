#include "stdafx.h"
#include "MyShell.h"
#include "MyTreeList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyList, CMyTreeList>::value, "");
static_assert(std::is_polymorphic<CMyTreeList>::value, "");
static_assert(std::is_base_of<TREELIST_ITEM, TREELIST_ROW>::value, "");
static_assert(std::is_same<decltype(&CMyTreeList::Init), BOOL (CMyTreeList::*)(int, int, char*, BOOL, CMySlider*)>::value, "");
static_assert(std::is_same<decltype(&CMyTreeList::ShowItem), void (CMyTreeList::*)(int, int, TREELIST_ITEM*, UINT)>::value, "");
static_assert(std::is_same<decltype(&CMyTreeList::AddItem), int (CMyTreeList::*)(const char*, DWORD, const char*, const char*, BYTE, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CMyTreeList::AddChild), int (CMyTreeList::*)(int, const char*, DWORD, const char*, const char*, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CMyTreeList::SetItemData), int (CMyTreeList::*)(int, int, DWORD)>::value, "");
static_assert(sizeof(DWORD) == 4 && sizeof(BYTE) == 1, "");

struct MyTreeListProbe
{
    static size_t Items() { return offsetof(CMyTreeList, m_vecItem); }
    static size_t Str590() { return offsetof(CMyTreeList, m_strUnknown590); }
    static size_t N5A0() { return offsetof(CMyTreeList, m_nUnknown5A0); }
    static size_t N5A4() { return offsetof(CMyTreeList, m_nUnknown5A4); }
    static size_t Font() { return offsetof(CMyTreeList, m_sizeFont); }
    static size_t Str5B0() { return offsetof(CMyTreeList, m_strUnknown5B0); }
    static size_t Slider() { return offsetof(CMyTreeList, m_pSliderEx); }
    static size_t Dw5C4() { return offsetof(CMyTreeList, m_dwUnknown5C4); }
};

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

TEST_CLASS(ClientMyTreeListHeader)
{
public:
    TEST_METHOD(TheMembersFollowCMyListInOrder)
    {
        const size_t v = sizeof(std::vector<TREELIST_ROW>);
        const size_t s = sizeof(std::string);
        const size_t items = RoundUp(sizeof(CMyList), __alignof(std::vector<TREELIST_ROW>));
        Assert::IsTrue(MyTreeListProbe::Items() == items);
        Assert::IsTrue(MyTreeListProbe::Str590() == items + v);
        Assert::IsTrue(MyTreeListProbe::N5A0() == items + v + s);
        Assert::IsTrue(MyTreeListProbe::N5A4() == items + v + s + 4);
        Assert::IsTrue(MyTreeListProbe::Font() == items + v + s + 8);
        const size_t s2 = RoundUp(items + v + s + 8 + sizeof(CMySize), __alignof(std::string));
        Assert::IsTrue(MyTreeListProbe::Str5B0() == s2);
        Assert::IsTrue(MyTreeListProbe::Slider() == s2 + s);
        Assert::IsTrue(MyTreeListProbe::Dw5C4() == s2 + s + 4);
        Assert::IsTrue(sizeof(CMyTreeList) == RoundUp(s2 + s + 8, __alignof(CMyTreeList)));
    }

    TEST_METHOD(TheRecordsKeepTheirOrder)
    {
        const size_t s = sizeof(std::string);
        Assert::IsTrue(offsetof(TREELIST_CELL, strText) == 0);
        Assert::IsTrue(offsetof(TREELIST_CELL, dwColor) == s);
        Assert::IsTrue(offsetof(TREELIST_ITEM, dwData) == 0);
        Assert::IsTrue(offsetof(TREELIST_ITEM, strOpenAni) == RoundUp(4, __alignof(std::string)));
        Assert::IsTrue(offsetof(TREELIST_ITEM, strBackAni) == offsetof(TREELIST_ITEM, strOpenAni) + s);
        Assert::IsTrue(offsetof(TREELIST_ITEM, vecCell) == offsetof(TREELIST_ITEM, strBackAni) + s);
        Assert::IsTrue(offsetof(TREELIST_ROW, btOpen) == sizeof(TREELIST_ITEM));
        Assert::IsTrue(offsetof(TREELIST_ROW, vecChild) == RoundUp(sizeof(TREELIST_ITEM) + 1, __alignof(std::vector<TREELIST_ITEM>)));
    }
};
