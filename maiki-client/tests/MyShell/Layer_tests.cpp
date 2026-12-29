#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Layer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CLayer) == 9, "");
static_assert(offsetof(CLayer, usTerrain) == 4 && offsetof(CLayer, usMask) == 6 && offsetof(CLayer, sAltitude) == 7, "");
static_assert(sizeof(CLayer::usMask) == 1 && sizeof(CLayer::sAltitude) == 2, "");
static_assert(std::is_polymorphic<CLayer>::value, "");
static_assert(std::is_same<decltype(&CLayer::s_hHeap), HANDLE*>::value && std::is_same<decltype(&CLayer::s_uNumAllocsInHeap), UINT*>::value, "");

TEST_CLASS(ClientLayerHeader)
{
public:
    TEST_METHOD(LayerIsPackedNineBytes)
    {
        Assert::IsTrue(sizeof(CLayer) == 9 && offsetof(CLayer, sAltitude) == 7);
    }
};

TEST_CLASS(ClientLayerBodies)
{
public:
    TEST_METHOD(NewCreatesTheHeapAndDeleteDestroysItAtZero)
    {
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
        CLayer* a = new CLayer;
        Assert::IsTrue(a != NULL && CLayer::s_hHeap != NULL && CLayer::s_uNumAllocsInHeap == 1);
        CLayer* b = new CLayer;
        Assert::IsTrue(b != NULL && CLayer::s_uNumAllocsInHeap == 2);
        delete a;
        Assert::IsTrue(CLayer::s_hHeap != NULL && CLayer::s_uNumAllocsInHeap == 1);
        delete b;
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
        CLayer::operator delete(NULL);
        Assert::IsTrue(CLayer::s_hHeap == NULL && CLayer::s_uNumAllocsInHeap == 0);
    }
    TEST_METHOD(CtorZeroesTheThreeFields)
    {
        CLayer* p = new CLayer;
        Assert::IsTrue(p->usTerrain == 0 && p->usMask == 0 && p->sAltitude == 0);
        p->usTerrain = 7; p->usMask = 3; p->sAltitude = -5;
        delete p;
        Assert::IsTrue(CLayer::s_hHeap == NULL);
    }
};
