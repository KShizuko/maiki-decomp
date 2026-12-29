#include "stdafx.h"
#include "MyShell.h"
#include "MyImage.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CMyImage) == (sizeof(CButton) + 0x15C + alignof(CMyImage) - 1) / alignof(CMyImage) * alignof(CMyImage), "");
static_assert(sizeof(CRoleEffect) == 0x14, "");
static_assert(std::is_base_of<CButton, CMyImage>::value, "");
static_assert(std::is_polymorphic<CMyImage>::value, "");

struct MyImageProbe
{
    static size_t MouseMove() { return offsetof(CMyImage, m_bMouseMove); }
    static size_t IntPoint() { return offsetof(CMyImage, m_IntPoint); }
    static size_t Point() { return offsetof(CMyImage, m_Point); }
    static size_t Load() { return offsetof(CMyImage, m_bImageLoad); }
    static size_t Frame() { return offsetof(CMyImage, m_uFrame); }
    static size_t Id() { return offsetof(CMyImage, m_strImageID); }
    static size_t BkId() { return offsetof(CMyImage, m_strBkID); }
    static size_t BkOffset() { return offsetof(CMyImage, m_BkOffset); }
    static size_t DwId() { return offsetof(CMyImage, m_dwImageID); }
    static size_t Width() { return offsetof(CMyImage, m_nWidth); }
    static size_t Height() { return offsetof(CMyImage, m_nHeight); }
    static size_t Rect() { return offsetof(CMyImage, m_ShowRect); }
    static size_t Type() { return offsetof(CMyImage, m_btItemType); }
    static size_t Ani() { return offsetof(CMyImage, m_strAni); }
    static size_t ItemPos() { return offsetof(CMyImage, m_nItemPos); }
    static size_t TypeID() { return offsetof(CMyImage, m_nImageTypeID); }
    static size_t Zoom() { return offsetof(CMyImage, m_bImgZoom); }
    static size_t Money() { return offsetof(CMyImage, m_nCurMoney); }
    static size_t Mil() { return offsetof(CMyImage, m_btMilNum); }
    static size_t Tho() { return offsetof(CMyImage, m_btThoNum); }
    static size_t Hun() { return offsetof(CMyImage, m_btHunNum); }
    static size_t Gold() { return offsetof(CMyImage, m_btGoldStar); }
    static size_t Siller() { return offsetof(CMyImage, m_btSillerStar); }
    static size_t Copper() { return offsetof(CMyImage, m_btCopperStar); }
    static size_t CoolTime() { return offsetof(CMyImage, m_dwCoolTime); }
    static size_t CoolStart() { return offsetof(CMyImage, m_dwCoolStart); }
    static size_t MiniSize() { return offsetof(CMyImage, m_wMiniSize); }
    static size_t Alpha() { return offsetof(CMyImage, m_nAlpha); }
    static size_t Position() { return offsetof(CMyImage, m_nPosition); }
    static size_t Effect() { return offsetof(CMyImage, m_objEffect); }
    static size_t CoolEffect() { return offsetof(CMyImage, m_objCoolEffect); }
    static size_t Text() { return offsetof(CMyImage, m_pszText); }
    static size_t AniSize() { return sizeof(((CMyImage*)0)->m_strAni); }
};

TEST_CLASS(ClientMyImageHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(MyImageProbe::MouseMove() == b + 0x00);
        Assert::IsTrue(MyImageProbe::IntPoint() == b + 0x04);
        Assert::IsTrue(MyImageProbe::Point() == b + 0x0C);
        Assert::IsTrue(MyImageProbe::Load() == b + 0x14);
        Assert::IsTrue(MyImageProbe::Frame() == b + 0x18);
        Assert::IsTrue(MyImageProbe::Id() == b + 0x1C);
        Assert::IsTrue(MyImageProbe::BkId() == b + 0x5C);
        Assert::IsTrue(MyImageProbe::BkOffset() == b + 0x9C);
        Assert::IsTrue(MyImageProbe::DwId() == b + 0xA4);
        Assert::IsTrue(MyImageProbe::Width() == b + 0xA8);
        Assert::IsTrue(MyImageProbe::Height() == b + 0xAC);
        Assert::IsTrue(MyImageProbe::Rect() == b + 0xB0);
        Assert::IsTrue(MyImageProbe::Type() == b + 0xC0);
        Assert::IsTrue(MyImageProbe::Ani() == b + 0xC4);
        Assert::IsTrue(MyImageProbe::AniSize() == 0x40);
        Assert::IsTrue(MyImageProbe::ItemPos() == b + 0x104);
        Assert::IsTrue(MyImageProbe::TypeID() == b + 0x108);
        Assert::IsTrue(MyImageProbe::Zoom() == b + 0x10C);
        Assert::IsTrue(MyImageProbe::Money() == b + 0x110);
        Assert::IsTrue(MyImageProbe::Mil() == b + 0x114);
        Assert::IsTrue(MyImageProbe::Tho() == b + 0x115);
        Assert::IsTrue(MyImageProbe::Hun() == b + 0x116);
        Assert::IsTrue(MyImageProbe::Gold() == b + 0x117);
        Assert::IsTrue(MyImageProbe::Siller() == b + 0x118);
        Assert::IsTrue(MyImageProbe::Copper() == b + 0x119);
        Assert::IsTrue(MyImageProbe::Position() == b + 0x12C);
        Assert::IsTrue(MyImageProbe::Effect() == b + 0x130);
        Assert::IsTrue(MyImageProbe::CoolEffect() == b + 0x144);
        Assert::IsTrue(MyImageProbe::Text() == b + 0x158);
    }

    TEST_METHOD(TheNewMembersSitBeforeThePosition)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(MyImageProbe::CoolTime() == b + 0x11C);
        Assert::IsTrue(MyImageProbe::CoolStart() == b + 0x120);
        Assert::IsTrue(MyImageProbe::MiniSize() == b + 0x124);
        Assert::IsTrue(MyImageProbe::Alpha() == b + 0x128);
    }
};
