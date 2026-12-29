#include "stdafx.h"
#include "MyShell.h"
#include "DlgToDoList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgToDoList>::value, "");
static_assert(std::is_polymorphic<CDlgToDoList>::value, "");
static_assert(std::is_same<decltype(&CDlgToDoList::Show), BOOL (CDlgToDoList::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgToDoListProbe
{
    static_assert(CDlgToDoList::IDD == 623, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgToDoList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelpPage), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelp5), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelp4), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelp3), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelp2), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaHelp1), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_ImgAdvertisement), CMyImage)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnHelpPrev), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnHelpNext), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnLink4), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnLink3), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnLink2), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnLink1), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction9), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction8), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction7), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction6), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction5), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction4), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction3), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction2), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction10), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnAction1), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnData35EC), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_StaData3890), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaData39E0), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnWeb), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_GriItem2), CMyGrid)
        MK_NEXT(offsetof(CDlgToDoList, m_GriItem1), CMyGrid)
        MK_NEXT(offsetof(CDlgToDoList, m_StaDataD83C), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaDataD98C), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem9), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem8), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem7), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem6), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem5), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem4), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem3), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem2), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem10), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_StaItem1), CMyStatic)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck9), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck8), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck7), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck6), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck5), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck4), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck3), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck2), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck10), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_BtnCheck1), CMyButton)
        MK_NEXT(offsetof(CDlgToDoList, m_pGrid), CMyGrid*[2])
        MK_NEXT(offsetof(CDlgToDoList, m_nPage), int)
        MK_NEXT(offsetof(CDlgToDoList, m_nHelpPage), int)
        MK_NEXT(offsetof(CDlgToDoList, m_nHelpPageAmount), int)
        MK_NEXT(offsetof(CDlgToDoList, m_dwColorDone), DWORD)
        MK_NEXT(offsetof(CDlgToDoList, m_dwColorOpen), DWORD)
        MK_NEXT(offsetof(CDlgToDoList, m_dwColorShut), DWORD)
        MK_NEXT(offsetof(CDlgToDoList, m_pBtnCheck), CMyButton*[10])
        MK_NEXT(offsetof(CDlgToDoList, m_pStaItem), CMyStatic*[10])
        MK_NEXT(offsetof(CDlgToDoList, m_pStaData10D64), CMyStatic*[2])
        MK_NEXT(offsetof(CDlgToDoList, m_pStaHelp), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgToDoList, m_pBtnLink), CMyButton*[4])
        MK_NEXT(offsetof(CDlgToDoList, m_Browser), CWebBrowser)
        MK_NEXT(offsetof(CDlgToDoList, m_dwData10DD0), DWORD[4])
        MK_NEXT(offsetof(CDlgToDoList, m_pBtnAction), CMyButton*[10])
        MK_NEXT(offsetof(CDlgToDoList, m_strAutoRun), std::string)
    }
};

TEST_CLASS(ClientDlgToDoListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgToDoListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgToDoList) == RoundUp(o, __alignof(CDlgToDoList)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgToDoList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgToDoList, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgToDoList, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgToDoList, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
