#include "CppUnitTest.h"
#include "ItemPackage.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

namespace
{
    struct FakeItem : public IItem
    {
        OBJID m_id;
        int* m_pReleased;
        FakeItem(OBJID id, int* pReleased) : m_id(id), m_pReleased(pReleased) {}
        unsigned long Release() { ++*m_pReleased; return 0; }
        OBJID GetID() { return m_id; }
    };
}

TEST_CLASS(ClientItemPackage)
{
public:
    TEST_METHOD(AddRefusesNullTheSamePointerAndTheSameId)
    {
        int nReleased = 0;
        FakeItem a(7, &nReleased), b(7, &nReleased), c(9, &nReleased);
        CItemPackage pkg;
        Assert::IsFalse(pkg.AddItem(NULL));
        Assert::IsTrue(pkg.AddItem(&a));
        Assert::IsFalse(pkg.AddItem(&a));
        Assert::IsFalse(pkg.AddItem(&b));
        Assert::IsTrue(pkg.AddItem(&c));
        Assert::AreEqual(2ul, pkg.GetItemAmount());
        Assert::IsTrue(pkg.QueryItemByID(9) == &c);
        Assert::IsTrue(pkg.QueryItemByIndex(0) == &a);
        Assert::IsTrue(pkg.QueryItemByIndex(2) == NULL);
        pkg.Clear(false);
        Assert::AreEqual(0, nReleased);
    }

    TEST_METHOD(DeleteByIdReleasesOnlyWhenAsked)
    {
        int nReleased = 0;
        FakeItem a(1, &nReleased), b(2, &nReleased);
        CItemPackage pkg;
        pkg.AddItem(&a);
        pkg.AddItem(&b);
        Assert::IsFalse(pkg.DeleteItemByID(ID_NONE, true));
        Assert::IsTrue(pkg.DeleteItemByID(1, false));
        Assert::AreEqual(0, nReleased);
        Assert::IsTrue(pkg.DeleteItemByID(2, true));
        Assert::AreEqual(1, nReleased);
        Assert::AreEqual(0ul, pkg.GetItemAmount());
    }

    TEST_METHOD(UpdateReplacesTheSameIdAndReleasesTheOld)
    {
        int nReleased = 0;
        FakeItem a(5, &nReleased), b(5, &nReleased);
        CItemPackage pkg;
        pkg.AddItem(&a);
        Assert::IsFalse(pkg.UpdateItem(&a));
        Assert::IsTrue(pkg.UpdateItem(&b));
        Assert::AreEqual(1, nReleased);
        Assert::IsTrue(pkg.QueryItemByIndex(0) == &b);
        pkg.Clear(true);
        Assert::AreEqual(2, nReleased);
        Assert::AreEqual(0ul, pkg.GetItemAmount());
    }

    static bool IdBelow(IItem* p1, IItem* p2) { return p1->GetID() < p2->GetID(); }

    TEST_METHOD(SortOrdersByThePredicate)
    {
        int nReleased = 0;
        FakeItem a(30, &nReleased), b(10, &nReleased), c(20, &nReleased);
        CItemPackage pkg;
        pkg.AddItem(&a);
        pkg.AddItem(&b);
        pkg.AddItem(&c);
        IItemPackage* pIf = &pkg;
        pIf->Sort(IdBelow);
        Assert::IsTrue(pkg.QueryItemByIndex(0) == &b);
        Assert::IsTrue(pkg.QueryItemByIndex(1) == &c);
        Assert::IsTrue(pkg.QueryItemByIndex(2) == &a);
        pkg.Clear(false);
        Assert::AreEqual(0, nReleased);
    }
};
