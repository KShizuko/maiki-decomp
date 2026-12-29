#include "stdafx.h"
#include "MyShell.h"
#include "DlgSynAppoint.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSynAppoint>::value, "");
static_assert(std::is_polymorphic<CDlgSynAppoint>::value, "");
static_assert(std::is_same<decltype(&CDlgSynAppoint::Show), BOOL (CDlgSynAppoint::*)()>::value, "");
static_assert(SYNAPPOINT_ROW_AMOUNT == 6 && SYNAPPOINT_FULL_AMOUNT == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSynAppointProbe
{
    static_assert(CDlgSynAppoint::IDD == 499, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount5), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount4), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount3), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower5), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower4), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower3), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaPower0), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaAmount0), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnDetail0), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ImgFull5), CMyImage)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank5), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank5), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc5), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnData2B1C), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ImgFull4), CMyImage)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ImgFull3), CMyImage)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ImgFull2), CMyImage)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ImgFull1), CMyImage)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc0), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank0), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaMember), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank4), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc4), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc3), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc2), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_StaDesc1), CMyStatic)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank1), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank0), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank3), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank4), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_ChkRank2), CMyCheck)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgSynAppoint, m_BtnCancel), CMyButton)
    }
    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSynAppoint, m_wRank), WORD)
        MK_NEXT(offsetof(CDlgSynAppoint, m_pChkRank), CMyCheck*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pImgFull), CMyImage*[SYNAPPOINT_FULL_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_dwData4DB8), DWORD)
        MK_NEXT(offsetof(CDlgSynAppoint, m_idMember), OBJID)
        MK_NEXT(offsetof(CDlgSynAppoint, m_nRank), int[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pStaRank), CMyStatic*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pStaPower), CMyStatic*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pStaDesc), CMyStatic*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pStaAmount), CMyStatic*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_pBtnDetail), CMyButton*[SYNAPPOINT_ROW_AMOUNT])
        MK_NEXT(offsetof(CDlgSynAppoint, m_szDesc), char[SYNAPPOINT_ROW_AMOUNT][256])
        MK_NEXT(offsetof(CDlgSynAppoint, m_szPower), char[SYNAPPOINT_ROW_AMOUNT][256])
        MK_NEXT(offsetof(CDlgSynAppoint, m_szTip), char[SYNAPPOINT_ROW_AMOUNT][256])
    }
    static size_t TextTableSize() { return sizeof(((CDlgSynAppoint*)0)->m_szDesc); }
};

TEST_CLASS(ClientDlgSynAppointHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgSynAppointProbe::CheckWidgets(o);
        DlgSynAppointProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgSynAppoint) == RoundUp(o, __alignof(CDlgSynAppoint)));
    }
    TEST_METHOD(TheTextTablesAreWhatResetMemberZeroes)
    {
        Assert::IsTrue(DlgSynAppointProbe::TextTableSize() == 0x180 * 4);
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSynAppoint, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSynAppoint, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgSynAppoint, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
