#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcFace.h"
#include "Role.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNpcFace>::value, "");
static_assert(std::is_polymorphic<CDlgNpcFace>::value, "");
static_assert(std::is_same<decltype(&CDlgNpcFace::Show), BOOL (CDlgNpcFace::*)()>::value, "");
static_assert(CDlgNpcFace::IDD == 212, "");
static_assert(IDC_NPCFACE_IMA1 == 1213 && IDC_NPCFACE_IMA4 == 1209 && IDC_NPCFACE_IMA5 == 1211 && IDC_NPCFACE_IMA6 == 1212, "");
static_assert(IDC_NPCFACE_BTN_UP == 1215 && IDC_NPCFACE_BTN_AGREE == 1214 && IDC_NPCFACE_BTN_CLOSE == 1210, "");
static_assert(SEX_NONE == 0 && SEX_MALE == 1 && SEX_FEMALE == 2, "");
static_assert(SHOPITEM_IMAGE == 11, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNpcFaceProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNpcFace, m_nMaleFaceAmount), int)
        MK_NEXT(offsetof(CDlgNpcFace, m_nFemaleFaceAmount), int)
        MK_NEXT(offsetof(CDlgNpcFace, m_nCurrentAmount), int)
        MK_NEXT(offsetof(CDlgNpcFace, m_uFocusImage), int)
        MK_NEXT(offsetof(CDlgNpcFace, m_idShopNpc), OBJID)
        MK_NEXT(offsetof(CDlgNpcFace, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcFace, m_StaPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcFace, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceBtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceBtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma6), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma5), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma4), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma3), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma2), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceIma1), CMyImage)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceBtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNpcFace, m_NpcFaceBtnAgree), CMyButton)
        Assert::IsTrue(sizeof(CDlgNpcFace) == RoundUp(o, __alignof(CDlgNpcFace)));
    }
};

TEST_CLASS(ClientDlgNpcFaceHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNpcFaceProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNpcFace, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNpcFace, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
