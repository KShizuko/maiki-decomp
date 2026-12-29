#include "stdafx.h"
#include "MyShell.h"
#include "DlgMsg.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMsg>::value, "");
static_assert(std::is_polymorphic<CDlgMsg>::value, "");
static_assert(std::is_same<decltype(&CDlgMsg::Show), BOOL (CDlgMsg::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMsgProbe
{
    static_assert(CDlgMsg::IDD == 280, "");
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMsg, m_btCurChannel), BYTE)
        MK_NEXT(offsetof(CDlgMsg, m_nHeight), int)
        MK_NEXT(offsetof(CDlgMsg, m_nWidth), int)
        MK_NEXT(offsetof(CDlgMsg, m_btCurShowLine), BYTE)
        MK_NEXT(offsetof(CDlgMsg, m_btCurPage), BYTE)
        MK_NEXT(offsetof(CDlgMsg, m_bLBtnDown), BOOL)
        MK_NEXT(offsetof(CDlgMsg, m_MousePnt), CPoint)
        Assert::IsTrue(offsetof(CDlgMsg, m_szCurName) == o && sizeof(((CDlgMsg*)0)->m_szCurName) == 16);
        o += 16;
        MK_NEXT(offsetof(CDlgMsg, m_btCurRow), BYTE)
        MK_NEXT(offsetof(CDlgMsg, m_dwFlashTime), DWORD)
        Assert::IsTrue(offsetof(CDlgMsg, m_bNewWhisper) == o && sizeof(((CDlgMsg*)0)->m_bNewWhisper) == 7);
        o += 7;
        Assert::IsTrue(offsetof(CDlgMsg, m_btDataB7) == o && sizeof(((CDlgMsg*)0)->m_btDataB7) == 9);
        o += 9;
        Assert::IsTrue(o - sizeof(CMyDialog) == 0x124 - 0xE0);
        MK_NEXT(offsetof(CDlgMsg, m_BtnAddContact), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgMsg, m_ChkCur), CMyCheck)
        MK_NEXT(offsetof(CDlgMsg, m_ChkFriend), CMyCheck)
        MK_NEXT(offsetof(CDlgMsg, m_ChkNear), CMyCheck)
        MK_NEXT(offsetof(CDlgMsg, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName7), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName6), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName5), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName4), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName3), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName2), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnName1), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnDel), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnAdd), CMyButton)
        MK_NEXT(offsetof(CDlgMsg, m_BtnContacts), CMyButton)
        Assert::IsTrue(sizeof(CDlgMsg) == RoundUp(o, __alignof(CDlgMsg)));
    }
};

TEST_CLASS(ClientDlgMsgHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgMsgProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMsg, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMsg, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
