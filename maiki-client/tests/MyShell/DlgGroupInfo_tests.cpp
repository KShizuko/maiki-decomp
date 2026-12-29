#include "stdafx.h"
#include "MyShell.h"
#include "DlgGroupInfo.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgGroupInfo>::value, "");
static_assert(std::is_same<decltype(&CDlgGroupInfo::Show), BOOL (CDlgGroupInfo::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgGroupInfo>::value, "");
static_assert(CDlgGroupInfo::IDD == 390, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);
#define MK_P(m) offsetof(CDlgGroupInfo, m)

struct DlgGroupInfoProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(MK_P(m_idMember), OBJID[5])
        MK_NEXT(MK_P(m_btMenuIndex), BYTE)
        MK_NEXT(MK_P(m_dwCreateTime), DWORD)
        MK_NEXT(MK_P(m_idSearchLeader), OBJID)
        MK_NEXT(MK_P(m_MenuGroup), CMenuGroup)
        MK_NEXT(MK_P(m_MenuGroupInfo), CMenuGroupInfo)
        MK_NEXT(MK_P(m_dwData1C14), DWORD[8])
        MK_NEXT(MK_P(m_nMenuWidth), int)
        MK_NEXT(MK_P(m_nMenuHeight), int)
        MK_NEXT(MK_P(m_strTalkName), std::string)
        MK_NEXT(MK_P(m_pStaMember), CMyStatic*[5])
        MK_NEXT(MK_P(m_nViewMode), int)
        MK_NEXT(MK_P(m_dwViewTime), DWORD)
        MK_NEXT(MK_P(m_BtnReturn), CMyButton)
        MK_NEXT(MK_P(m_BtnJoin), CMyButton)
        MK_NEXT(MK_P(m_BtnLeader), CMyButton)
        MK_NEXT(MK_P(m_Sta2024), CMyStatic)  MK_NEXT(MK_P(m_Sta1395), CMyStatic)  MK_NEXT(MK_P(m_Sta1965), CMyStatic)
        MK_NEXT(MK_P(m_Sta1392), CMyStatic)  MK_NEXT(MK_P(m_Sta1390), CMyStatic)  MK_NEXT(MK_P(m_StaTitle), CMyStatic)
        MK_NEXT(MK_P(m_Sta1393), CMyStatic)  MK_NEXT(MK_P(m_Sta1708), CMyStatic)  MK_NEXT(MK_P(m_Sta1389), CMyStatic)
        MK_NEXT(MK_P(m_Sta1716), CMyStatic)  MK_NEXT(MK_P(m_Sta1715), CMyStatic)  MK_NEXT(MK_P(m_Sta1714), CMyStatic)
        MK_NEXT(MK_P(m_Sta1713), CMyStatic)  MK_NEXT(MK_P(m_Sta1964), CMyStatic)  MK_NEXT(MK_P(m_Sta1399), CMyStatic)
        MK_NEXT(MK_P(m_Sta1397), CMyStatic)  MK_NEXT(MK_P(m_Sta1398), CMyStatic)  MK_NEXT(MK_P(m_Sta1396), CMyStatic)
        MK_NEXT(MK_P(m_Sta1711), CMyStatic)  MK_NEXT(MK_P(m_Sta1712), CMyStatic)  MK_NEXT(MK_P(m_Sta1391), CMyStatic)
        MK_NEXT(MK_P(m_Sta1709), CMyStatic)  MK_NEXT(MK_P(m_Sta1710), CMyStatic)  MK_NEXT(MK_P(m_Sta1394), CMyStatic)
        MK_NEXT(MK_P(m_ImgFace), CMyImage)
        MK_NEXT(MK_P(m_ImgNobility), CMyImage)
        MK_NEXT(MK_P(m_BtnXp), CMyButton)
        MK_NEXT(MK_P(m_ChkForbid), CMyCheck)
        MK_NEXT(MK_P(m_ChkAutoInvite), CMyCheck)
        MK_NEXT(MK_P(m_BtnMember4), CMyButton)  MK_NEXT(MK_P(m_BtnMember3), CMyButton)  MK_NEXT(MK_P(m_BtnMember2), CMyButton)
        MK_NEXT(MK_P(m_BtnMember1), CMyButton)  MK_NEXT(MK_P(m_BtnHelp), CMyButton)     MK_NEXT(MK_P(m_BtnAllot), CMyButton)
        MK_NEXT(MK_P(m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgGroupInfoHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgGroupInfoProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgGroupInfo) == RoundUp(o, __alignof(CDlgGroupInfo)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgGroupInfo, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgGroupInfo, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
