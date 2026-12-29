#include "stdafx.h"
#include "MyShell.h"
#include "DlgEmbed.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEmbed>::value, "");
static_assert(std::is_polymorphic<CDlgEmbed>::value, "");
static_assert(ITEM_IMAGE == 1, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEmbedProbe
{
    static int Idd() { return CDlgEmbed::IDD; }
    static size_t RealIcon() { return offsetof(CDlgEmbed, m_nRealIcon); }
    static size_t GoodID() { return offsetof(CDlgEmbed, m_GoodID); }
    static size_t Gem1ID() { return offsetof(CDlgEmbed, m_Gem1ID); }
    static size_t MonsterID() { return offsetof(CDlgEmbed, m_MonsterID); }
    static size_t Monster() { return offsetof(CDlgEmbed, m_EmbedImaMonster); }
    static size_t Cancel() { return offsetof(CDlgEmbed, m_EmbedBtnCancel); }
    static size_t Close() { return offsetof(CDlgEmbed, m_EmbedBtnClose); }
    static size_t Good() { return offsetof(CDlgEmbed, m_EmbedImaGood); }
    static size_t Gem1() { return offsetof(CDlgEmbed, m_EmbedImaGem1); }
    static size_t Embed() { return offsetof(CDlgEmbed, m_EmbedBtnEmbed); }
};

TEST_CLASS(ClientDlgEmbedHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgEmbedProbe::Idd() == 229);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgEmbedProbe::RealIcon(), int)
        MK_NEXT(DlgEmbedProbe::GoodID(), OBJID)
        MK_NEXT(DlgEmbedProbe::Gem1ID(), OBJID)
        MK_NEXT(DlgEmbedProbe::MonsterID(), OBJID)
        MK_NEXT(DlgEmbedProbe::Monster(), CMyImage)
        MK_NEXT(DlgEmbedProbe::Cancel(), CMyButton)
        MK_NEXT(DlgEmbedProbe::Close(), CMyButton)
        MK_NEXT(DlgEmbedProbe::Good(), CMyImage)
        MK_NEXT(DlgEmbedProbe::Gem1(), CMyImage)
        MK_NEXT(DlgEmbedProbe::Embed(), CMyButton)
        Assert::IsTrue(sizeof(CDlgEmbed) == RoundUp(o, __alignof(CDlgEmbed)));
    }
};
