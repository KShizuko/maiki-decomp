#include "stdafx.h"
#include "MyShell.h"
#include "DlgGemInlay.h"
#include "ItemData.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgGemInlay>::value, "");
static_assert(std::is_polymorphic<CDlgGemInlay>::value, "");
static_assert(offsetof(ItemTypeInfo, ucGem1) + 0x0C == 0x247 && offsetof(ItemTypeInfo, ucGem2) + 0x0C == 0x248, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgGemInlayProbe
{
    static int Idd() { return CDlgGemInlay::IDD; }
    static size_t BackoutType() { return offsetof(CDlgGemInlay, m_nBackoutType); }
    static size_t Item() { return offsetof(CDlgGemInlay, m_idItem); }
    static size_t IdGem1() { return offsetof(CDlgGemInlay, m_idGem1); }
    static size_t WGem1() { return offsetof(CDlgGemInlay, m_wGem1); }
    static size_t IdGem2() { return offsetof(CDlgGemInlay, m_idGem2); }
    static size_t WGem2() { return offsetof(CDlgGemInlay, m_wGem2); }
};

TEST_CLASS(ClientDlgGemInlayHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCodeReadsThem)
    {
        Assert::IsTrue(DlgGemInlayProbe::Idd() == 375);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgGemInlay, m_idPickUpItem), OBJID)
        MK_NEXT(DlgGemInlayProbe::BackoutType(), int)
        MK_NEXT(DlgGemInlayProbe::Item(), OBJID)
        MK_NEXT(DlgGemInlayProbe::IdGem1(), OBJID)
        MK_NEXT(DlgGemInlayProbe::WGem1(), WORD)
        MK_NEXT(DlgGemInlayProbe::IdGem2(), OBJID)
        MK_NEXT(DlgGemInlayProbe::WGem2(), WORD)
        MK_NEXT(offsetof(CDlgGemInlay, m_Sta1460), CMyStatic)
        MK_NEXT(offsetof(CDlgGemInlay, m_Sta1459), CMyStatic)
        MK_NEXT(offsetof(CDlgGemInlay, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgGemInlay, m_ImgGemBk2), CMyImage)
        MK_NEXT(offsetof(CDlgGemInlay, m_ImgGemBk1), CMyImage)
        MK_NEXT(offsetof(CDlgGemInlay, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgGemInlay, m_ImgGem2), CMyImage)
        MK_NEXT(offsetof(CDlgGemInlay, m_ImgGem1), CMyImage)
        MK_NEXT(offsetof(CDlgGemInlay, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgGemInlay, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgGemInlay, m_BtnBackout), CMyButton)
        MK_NEXT(offsetof(CDlgGemInlay, m_BtnEnchase), CMyButton)
        MK_NEXT(offsetof(CDlgGemInlay, m_BtnHelp), CMyButton)
        Assert::IsTrue(sizeof(CDlgGemInlay) == RoundUp(o, __alignof(CDlgGemInlay)));
    }
};
