#include "stdafx.h"
#include "MyShell.h"
#include "MyGrid.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CRoleEffect) == 0x14, "");
static_assert(std::is_base_of<CButton, CMyGrid>::value, "");
static_assert(std::is_polymorphic<CMyGrid>::value, "");

struct MyGridProbe
{
    static size_t Par() { return offsetof(CMyGrid, m_GriPar); }
    static size_t Point() { return offsetof(CMyGrid, m_GriPar.m_Point); }
    static size_t Line() { return offsetof(CMyGrid, m_GriPar.m_btGridLine); }
    static size_t Row() { return offsetof(CMyGrid, m_GriPar.m_btGridRow); }
    static size_t SpaceX() { return offsetof(CMyGrid, m_GriPar.m_iGridSpacex); }
    static size_t SpaceY() { return offsetof(CMyGrid, m_GriPar.m_iGridSpacey); }
    static size_t Height() { return offsetof(CMyGrid, m_GriPar.m_btGridHeight); }
    static size_t Width() { return offsetof(CMyGrid, m_GriPar.m_btGridWidth); }
    static size_t MousePt() { return offsetof(CMyGrid, m_GriPar.m_PickUpMousePoint); }
    static size_t PickLandR() { return offsetof(CMyGrid, m_GriPar.m_PickUpIconLandR); }
    static size_t MouseMove() { return offsetof(CMyGrid, m_GriPar.m_bMouseMove); }
    static size_t MoveLandR() { return offsetof(CMyGrid, m_GriPar.m_MouseMoveIconLandR); }
    static size_t Owner() { return offsetof(CMyGrid, m_GriPar.m_btOwnerID); }
    static size_t Inset() { return offsetof(CMyGrid, m_GriPar.m_InsetLandR); }
    static size_t TypeID() { return offsetof(CMyGrid, m_GriPar.m_IconTypeID); }
    static size_t RealID() { return offsetof(CMyGrid, m_GriPar.m_IconRealID); }
    static size_t Able() { return offsetof(CMyGrid, m_GriPar.m_bGridAble); }
    static size_t Index() { return offsetof(CMyGrid, m_GriPar.m_IconIndex); }
    static size_t PickTypeID() { return offsetof(CMyGrid, m_GriPar.m_PickUpIconTypeID); }
    static size_t PickType() { return offsetof(CMyGrid, m_GriPar.m_btPickUpIconType); }
    static size_t PickIndex() { return offsetof(CMyGrid, m_GriPar.m_dwPickUpIconIndex); }
    static size_t PickRealID() { return offsetof(CMyGrid, m_GriPar.m_PickUpIconRealID); }
    static size_t PickAct() { return offsetof(CMyGrid, m_GriPar.m_btPickUpIconActType); }
    static size_t MoveIndex() { return offsetof(CMyGrid, m_GriPar.m_dwMouseMoveIconIndex); }
    static size_t MoveTypeID() { return offsetof(CMyGrid, m_GriPar.m_dwMouseMoveIconTypeID); }
    static size_t AbleNum() { return offsetof(CMyGrid, m_GriPar.m_nGridAbleNum); }
    static size_t Enable() { return offsetof(CMyGrid, m_GriPar.m_bEnable); }
    static size_t IconEnable() { return offsetof(CMyGrid, m_GriPar.m_bIconEnable); }
    static size_t IconColor() { return offsetof(CMyGrid, m_GriPar.m_dwIconColor); }
    static size_t PickEnable() { return offsetof(CMyGrid, m_GriPar.m_bPickEnable); }
    static size_t ClientRect() { return offsetof(CMyGrid, m_GriPar.m_ClientRect); }
    static size_t IconNum() { return offsetof(CMyGrid, m_GriPar.m_IconNum); }
    static size_t IconType() { return offsetof(CMyGrid, m_GriPar.m_btIconType); }
    static size_t QUseItem() { return offsetof(CMyGrid, m_GriPar.m_QUseItem); }
    static size_t Scale() { return offsetof(CMyGrid, m_GriPar.m_bScale); }
    static size_t ShowType() { return offsetof(CMyGrid, m_GriPar.m_nShowType); }
    static size_t Select() { return offsetof(CMyGrid, m_GriPar.m_bIconSelect); }
    static size_t Effect() { return offsetof(CMyGrid, m_GriPar.m_objEffect); }
    static size_t CoolEffect() { return offsetof(CMyGrid, m_GriPar.m_objCoolEffect); }
    static size_t CoolTime() { return offsetof(CMyGrid, m_GriPar.m_dwCoolTime); }
    static size_t CoolStart() { return offsetof(CMyGrid, m_GriPar.m_dwCoolStart); }
    static size_t DepotOffset() { return offsetof(CMyGrid, m_GriPar.m_DepotOffset); }
    static size_t MiniSize() { return offsetof(CMyGrid, m_GriPar.m_wMiniSize); }
    static size_t WndSize() { return offsetof(CMyGrid, m_GriPar.m_bWndSize); }
    static size_t QUseSize() { return sizeof(((CMyGrid*)0)->m_GriPar.m_QUseItem); }
    static size_t Frame() { return offsetof(CMyGrid, m_GriPar.m_btShowFrame); }
    static size_t Able3D() { return offsetof(CMyGrid, m_GriPar.m_nAble3D); }
    static size_t Able3E() { return offsetof(CMyGrid, m_GriPar.m_nAble3E); }
    static size_t Able50() { return offsetof(CMyGrid, m_GriPar.m_nAble50); }
    static size_t Show() { return offsetof(CMyGrid, m_GriPar.m_bShow); }
};

TEST_CLASS(ClientMyGridHeader)
{
public:
    TEST_METHOD(TheRecordSitsInPlace)
    {
        const size_t b = sizeof(CButton);
        Assert::IsTrue(MyGridProbe::Par() == b);
        Assert::IsTrue(MyGridProbe::Point() == b + 0x08);
        Assert::IsTrue(MyGridProbe::Line() == b + 0x10);
        Assert::IsTrue(MyGridProbe::Row() == b + 0x11);
        Assert::IsTrue(MyGridProbe::SpaceX() == b + 0x14);
        Assert::IsTrue(MyGridProbe::SpaceY() == b + 0x18);
        Assert::IsTrue(MyGridProbe::Height() == b + 0x1C);
        Assert::IsTrue(MyGridProbe::Width() == b + 0x1D);
        Assert::IsTrue(MyGridProbe::MousePt() == b + 0x20);
        Assert::IsTrue(MyGridProbe::PickLandR() == b + 0x28);
        Assert::IsTrue(MyGridProbe::MouseMove() == b + 0x30);
        Assert::IsTrue(MyGridProbe::MoveLandR() == b + 0x34);
        Assert::IsTrue(MyGridProbe::Owner() == b + 0x3C);
        Assert::IsTrue(MyGridProbe::Inset() == b + 0x40);
        Assert::IsTrue(MyGridProbe::TypeID() == b + 0x48);
        Assert::IsTrue(MyGridProbe::RealID() == b + 0x248);
        Assert::IsTrue(MyGridProbe::Able() == b + 0x448);
        Assert::IsTrue(MyGridProbe::Index() == b + 0x648);
        Assert::IsTrue(MyGridProbe::PickTypeID() == b + 0x848);
        Assert::IsTrue(MyGridProbe::PickType() == b + 0x84C);
        Assert::IsTrue(MyGridProbe::PickIndex() == b + 0x850);
        Assert::IsTrue(MyGridProbe::PickRealID() == b + 0x854);
        Assert::IsTrue(MyGridProbe::PickAct() == b + 0x858);
        Assert::IsTrue(MyGridProbe::MoveIndex() == b + 0x85C);
        Assert::IsTrue(MyGridProbe::MoveTypeID() == b + 0x860);
        Assert::IsTrue(MyGridProbe::AbleNum() == b + 0x864);
        Assert::IsTrue(MyGridProbe::Enable() == b + 0x868);
        Assert::IsTrue(MyGridProbe::IconEnable() == b + 0x86C);
        Assert::IsTrue(MyGridProbe::IconColor() == b + 0xA6C);
        Assert::IsTrue(MyGridProbe::PickEnable() == b + 0xC6C);
        Assert::IsTrue(MyGridProbe::ClientRect() == b + 0xC70);
        Assert::IsTrue(MyGridProbe::IconNum() == b + 0xC80);
        Assert::IsTrue(MyGridProbe::IconType() == b + 0xE80);
        Assert::IsTrue(MyGridProbe::QUseItem() == b + 0xF00);
        const size_t s = MyGridProbe::Scale();
        Assert::IsTrue(s == b + 0x32F0);
        Assert::IsTrue(MyGridProbe::QUseSize() == 10 * 0x398);
        Assert::IsTrue(s == MyGridProbe::QUseItem() + MyGridProbe::QUseSize());
        Assert::IsTrue(MyGridProbe::ShowType() == s + 0x04);
        Assert::IsTrue(MyGridProbe::Select() == s + 0x08);
        Assert::IsTrue(MyGridProbe::Effect() == s + 0x208);
        Assert::IsTrue(MyGridProbe::CoolEffect() == s + 0xC08);
        Assert::IsTrue(MyGridProbe::CoolTime() == s + 0x1608);
        Assert::IsTrue(MyGridProbe::CoolStart() == s + 0x1808);
        Assert::IsTrue(MyGridProbe::DepotOffset() == s + 0x1A08);
        Assert::IsTrue(MyGridProbe::MiniSize() == s + 0x1A10);
        Assert::IsTrue(MyGridProbe::WndSize() == s + 0x1A14);
        Assert::IsTrue(MyGridProbe::Frame() == s + 0x1A18);
        Assert::IsTrue(MyGridProbe::Able3D() == s + 0x1A1C);
        Assert::IsTrue(MyGridProbe::Able3E() == s + 0x1A20);
        Assert::IsTrue(MyGridProbe::Able50() == s + 0x1A24);
        Assert::IsTrue(MyGridProbe::Show() == s + 0x1A28);
        Assert::IsTrue(sizeof(CMyGrid) == (MyGridProbe::Show() + 4 + alignof(CMyGrid) - 1) / alignof(CMyGrid) * alignof(CMyGrid));
    }
};