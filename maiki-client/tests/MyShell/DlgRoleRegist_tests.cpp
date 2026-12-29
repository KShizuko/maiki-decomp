#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleRegist.h"
#include "BaseFunc.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <string>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgRoleRegist>::value, "");
static_assert(std::is_polymorphic<CDlgRoleRegist>::value, "");
static_assert(CDlgRoleRegist::IDD == 409, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

struct DlgRoleRegistProbe
{
    static size_t Name() { return offsetof(CDlgRoleRegist, m_szName); }
    static size_t Look() { return offsetof(CDlgRoleRegist, m_dwLook); }
    static size_t RoleType() { return offsetof(CDlgRoleRegist, m_nRoleType); }
    static size_t Account() { return offsetof(CDlgRoleRegist, m_szAccount); }
    static size_t Password() { return offsetof(CDlgRoleRegist, m_szPassword); }
    static size_t Flash() { return offsetof(CDlgRoleRegist, m_pFlash); }
    static size_t NameSize() { return sizeof(((CDlgRoleRegist*)0)->m_szName); }
    static size_t AccountSize() { return sizeof(((CDlgRoleRegist*)0)->m_szAccount); }
    static size_t PasswordSize() { return sizeof(((CDlgRoleRegist*)0)->m_szPassword); }
};

struct WORDBYTES { unsigned char bytes[8]; size_t len; };
static const WORDBYTES s_setWord[24] =
{
    { { 0xB4, 0xFA, 0xC1, 0xB7, 0x00 }, 5 },
    { { 0xCD, 0xE2, 0xB9, 0xD2, 0x00 }, 5 },
    { { 0xD6, 0xD0, 0xBD, 0xB1, 0x00 }, 5 },
    { { 0xB9, 0xDC, 0xC0, 0xED, 0x00 }, 5 },
    { { 0xBF, 0xCD, 0xB7, 0xFE, 0x00 }, 5 },
    { { 0x47, 0x4D, 0x00 }, 3 },
    { { 0x47, 0x6D, 0x00 }, 3 },
    { { 0x67, 0x6D, 0x00 }, 3 },
    { { 0x67, 0x4D, 0x00 }, 3 },
    { { 0xC1, 0xEC, 0xBD, 0xB1, 0x00 }, 5 },
    { { 0xB0, 0xD6, 0x00 }, 3 },
    { { 0xD2, 0xAF, 0x00 }, 3 },
    { { 0xC2, 0xE8, 0x00 }, 3 },
    { { 0xB5, 0xF9, 0x00 }, 3 },
    { { 0xC0, 0xCF, 0xD7, 0xD3, 0x00 }, 5 },
    { { 0xB5, 0xCB, 0xD0, 0xA1, 0xC6, 0xBD, 0x00 }, 7 },
    { { 0xD4, 0xF3, 0xB6, 0xAB, 0x00 }, 5 },
    { { 0xD4, 0xF3, 0xC3, 0xF1, 0x00 }, 5 },
    { { 0xB9, 0xB2, 0xB2, 0xFA, 0x00 }, 5 },
    { { 0xBD, 0xF5, 0xCC, 0xCE, 0x00 }, 5 },
    { { 0xB7, 0xA8, 0xC2, 0xD6, 0x00 }, 5 },
    { { 0xCF, 0xB5, 0xCD, 0xB3, 0x00 }, 5 },
    { { 0xCC, 0xA8, 0xCD, 0xE5, 0x00 }, 5 },
    { { 0xCC, 0xA8, 0xB6, 0xC0, 0x00 }, 5 },
};

TEST_CLASS(ClientDlgRoleRegistHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = DlgRoleRegistProbe::Name();
        Assert::IsTrue(b == sizeof(CMyDialog));
        Assert::IsTrue(DlgRoleRegistProbe::NameSize() == 128);
        Assert::IsTrue(DlgRoleRegistProbe::Look() == b + 0x80);
        Assert::IsTrue(DlgRoleRegistProbe::RoleType() == b + 0x84);
        Assert::IsTrue(DlgRoleRegistProbe::Account() == b + 0x88);
        Assert::IsTrue(DlgRoleRegistProbe::AccountSize() == 128);
        Assert::IsTrue(DlgRoleRegistProbe::Password() == b + 0x108);
        Assert::IsTrue(DlgRoleRegistProbe::PasswordSize() == 256);
        Assert::IsTrue(DlgRoleRegistProbe::Flash() == b + 0x208);
        Assert::IsTrue(sizeof(CDlgRoleRegist) == RoundUp(b + 0x20C, __alignof(CDlgRoleRegist)));
    }
};

TEST_CLASS(ClientDlgRoleRegistName)
{
public:
    TEST_METHOD(EveryWordIsRefused)
    {
        for (int i = 0; i < 24; i++)
        {
            const char* pszWord = (const char*)s_setWord[i].bytes;
            Assert::AreEqual(s_setWord[i].len, strlen(pszWord) + 1);
            Assert::IsFalse(::CheckName(pszWord) != FALSE);
            std::string strName = std::string("ab") + pszWord + "cd";
            Assert::IsFalse(::CheckName(strName.c_str()) != FALSE);
            strName = std::string(pszWord) + pszWord;
            Assert::IsFalse(::CheckName(strName.c_str()) != FALSE);
        }
        Assert::IsFalse(::CheckName("xGMx") != FALSE);
        Assert::IsFalse(::CheckName("xgMx") != FALSE);
    }
};

TEST_CLASS(ClientDlgRoleRegistProfession)
{
public:
    TEST_METHOD(TheTableGivesTheClassesProfession)
    {
        const USHORT setWant[7] = { 0, 10, 10, 20, 20, 30, 30 };
        for (int n = 1; n <= 6; n++)
        {
            USHORT usProfession = 0xFFFF;
            Assert::IsTrue(CDlgRoleRegist::GetRoleProfession(n, usProfession) != FALSE);
            Assert::AreEqual((int)setWant[n], (int)usProfession);
        }
        const int setBad[4] = { 0, 7, -1, 0x7FFFFFFF };
        for (int k = 0; k < 4; k++)
        {
            USHORT usProfession = 0xFFFF;
            Assert::IsFalse(CDlgRoleRegist::GetRoleProfession(setBad[k], usProfession) != FALSE);
            Assert::AreEqual(0xFFFF, (int)usProfession);
        }
    }
};
