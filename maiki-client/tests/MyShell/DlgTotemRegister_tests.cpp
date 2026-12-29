#include "stdafx.h"
#include "MyShell.h"
#include "DlgTotemRegister.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTotemRegister>::value, "");
static_assert(std::is_polymorphic<CDlgTotemRegister>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::Show), BOOL (CDlgTotemRegister::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::Open), void (CDlgTotemRegister::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::Reset), void (CDlgTotemRegister::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::SetMode), void (CDlgTotemRegister::*)(BYTE)>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::PutForward), void (CDlgTotemRegister::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemRegister::SetIconID), void (CDlgTotemRegister::*)(OBJID)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTotemRegisterProbe
{
    static_assert(CDlgTotemRegister::IDD == 486, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTotemRegister, m_idIcon), OBJID)
        MK_NEXT(offsetof(CDlgTotemRegister, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgTotemRegister, m_ucMode), BYTE)
        MK_NEXT(offsetof(CDlgTotemRegister, m_nRoleX), int)
        MK_NEXT(offsetof(CDlgTotemRegister, m_nRoleY), int)
        MK_NEXT(offsetof(CDlgTotemRegister, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnSecret), CMyButton)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaErase), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaPetName), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaRefused), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaRegistered), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaTotemType), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaStar), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaChoose), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnCancel2), CMyButton)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemRegister, m_ImgPet), CMyImage)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgTotemRegister, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgTotemRegisterHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTotemRegisterProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTotemRegister) == RoundUp(o, __alignof(CDlgTotemRegister)));
    }
    TEST_METHOD(TheDrawnPointShownCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTotemRegister, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTotemRegister, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTotemRegister, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgTotemRegister, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
        Assert::IsTrue(offsetof(CDlgTotemRegister, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
