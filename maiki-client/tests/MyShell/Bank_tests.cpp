#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Bank.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct BankProbe : CBank
{
    static size_t Id() { return offsetof(BankProbe, m_idBank); }
    static size_t Money() { return offsetof(BankProbe, m_i64Money); }
};

static_assert(sizeof(CBank) == 0x18, "");
static_assert(std::has_virtual_destructor<CBank>::value, "");

TEST_CLASS(ClientBankHeader)
{
public:
    TEST_METHOD(IdThenMoney)
    {
        Assert::IsTrue(BankProbe::Id() == 0x8);
        Assert::IsTrue(BankProbe::Money() == 0x10);
    }
};

TEST_CLASS(ClientBankBodies)
{
public:
    TEST_METHOD(ConstructedBankIsClosed)
    {
        CBank bank;
        Assert::AreEqual((OBJID) ID_NONE, bank.GetId());
        Assert::IsTrue(bank.GetMoney() == 0);
        bank.Open(17);
        bank.SetMoney(250);
        Assert::AreEqual((OBJID) 17, bank.GetId());
        Assert::IsTrue(bank.GetMoney() == 250);
        bank.Close();
        Assert::AreEqual((OBJID) ID_NONE, bank.GetId());
        Assert::IsTrue(bank.GetMoney() == 0);
    }
};
