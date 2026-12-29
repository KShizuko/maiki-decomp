#include "stdafx.h"
#include "MyShell.h"
#include "DlgGroup.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgGroup>::value, "");
static_assert(std::is_same<decltype(&CDlgGroup::Show), BOOL (CDlgGroup::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgGroup>::value, "");
static_assert(CDlgGroup::IDD == 141, "");
static_assert(CMenuGroupInfo::IDD == 391, "");
static_assert(TEAM_MODE_NONE == 0 && TEAM_MODE_LEADER == 1 && TEAM_MODE_MEMBER == 2, "");
static_assert(FACE_IMAGE == 3 && BG_IMAGE == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgGroupProbe
{
    static size_t FrameStep() { return offsetof(CDlgGroup, m_fFrameStep); }
    static size_t LastShowTime() { return offsetof(CDlgGroup, m_dwLastShowTime); }
    static size_t PntX() { return offsetof(CDlgGroup, m_nPntX); }
    static size_t PlayerID() { return offsetof(CDlgGroup, m_PlayerID); }
    static size_t PlayerIDSize() { return sizeof(((CDlgGroup*)0)->m_PlayerID); }
    static size_t FocusPlayer() { return offsetof(CDlgGroup, m_uFocusPlayer); }
    static size_t MenuIndex() { return offsetof(CDlgGroup, m_btMenuIndex); }
    static size_t ImgBack() { return offsetof(CDlgGroup, m_pImgBack); }
    static size_t ImgFace() { return offsetof(CDlgGroup, m_pImgFace); }
    static size_t ImgDock() { return offsetof(CDlgGroup, m_pImgDock); }
    static size_t PrgHp() { return offsetof(CDlgGroup, m_pPrgHp); }
    static size_t ImgNobility() { return offsetof(CDlgGroup, m_pImgNobility); }
    static size_t StrNobility() { return offsetof(CDlgGroup, m_strNobility); }
    static size_t SearchTime() { return offsetof(CDlgGroup, m_dwSearchTime); }
    static size_t FocusTime() { return offsetof(CDlgGroup, m_dwFocusTime); }
};

TEST_CLASS(ClientDlgGroupHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        const size_t b = sizeof(CMyDialog);
        size_t o = b;
        MK_NEXT(offsetof(CDlgGroup, m_uTeamMode), UINT)
        MK_NEXT(offsetof(CDlgGroup, m_btOwnerPos), BYTE)
        MK_NEXT(offsetof(CDlgGroup, m_ImgRect), CRect[4])
        MK_NEXT(offsetof(CDlgGroup, m_nSearchMode), int)
        MK_NEXT(offsetof(CDlgGroup, m_bHideMembers), BOOL)
        MK_NEXT(offsetof(CDlgGroup, m_setData), std::vector<DWORD>)
        MK_NEXT(offsetof(CDlgGroup, m_btShowType), BYTE)
        MK_NEXT(offsetof(CDlgGroup, m_MenuGroupInfo), CMenuGroupInfo)
        MK_NEXT(offsetof(CDlgGroup, m_dwData0F40), DWORD[8])
        MK_NEXT(DlgGroupProbe::FrameStep(), float)
        MK_NEXT(DlgGroupProbe::LastShowTime(), DWORD)
        Assert::IsTrue(DlgGroupProbe::PlayerIDSize() == 5 * sizeof(OBJID));
        MK_NEXT(DlgGroupProbe::PlayerID(), OBJID[5])
        MK_NEXT(DlgGroupProbe::FocusPlayer(), UINT)
        MK_NEXT(DlgGroupProbe::MenuIndex(), BYTE)
        MK_NEXT(DlgGroupProbe::PntX(), int)
        MK_NEXT(DlgGroupProbe::ImgBack(), CMyImage*[4])
        MK_NEXT(DlgGroupProbe::ImgFace(), CMyImage*[4])
        MK_NEXT(DlgGroupProbe::ImgDock(), CMyImage*[4])
        MK_NEXT(DlgGroupProbe::PrgHp(), CMyProgress*[4])
        MK_NEXT(DlgGroupProbe::ImgNobility(), CMyImage*[4])
        MK_NEXT(DlgGroupProbe::StrNobility(), std::string[4])
        MK_NEXT(DlgGroupProbe::SearchTime(), DWORD)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtnSearch), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_Img3069), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img3068), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img3067), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img3066), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1098), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1097), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1096), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1095), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1090), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1094), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1924), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1923), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1922), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_Img1921), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_PrgHp4), CMyProgress)
        MK_NEXT(offsetof(CDlgGroup, m_PrgHp3), CMyProgress)
        MK_NEXT(offsetof(CDlgGroup, m_PrgHp2), CMyProgress)
        MK_NEXT(offsetof(CDlgGroup, m_PrgHp1), CMyProgress)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtn5), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtn3), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_GroupImg1), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_GroupImg2), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_GroupImg3), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_GroupImg4), CMyImage)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtn1), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtn2), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_GroupBtn4), CMyButton)
        MK_NEXT(offsetof(CDlgGroup, m_GroupUnlayBtn), CMyButton)
        MK_NEXT(DlgGroupProbe::FocusTime(), DWORD)
        Assert::IsTrue(sizeof(CDlgGroup) == RoundUp(o, __alignof(CDlgGroup)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgGroup, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgGroup, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
