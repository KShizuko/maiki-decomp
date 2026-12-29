#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "AoxPuzzle.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct AoxPuzzleProbe
{
    static size_t BlockSize() { return offsetof(CAoxPuzzle, m_nBlockSize); }
    static size_t Cols() { return offsetof(CAoxPuzzle, m_nCols); }
    static size_t Rows() { return offsetof(CAoxPuzzle, m_nRows); }
    static size_t Version() { return offsetof(CAoxPuzzle, m_nVersion); }
    static size_t Triangle() { return offsetof(CAoxPuzzle, m_pPuzzleTriangle); }
    static size_t Block() { return offsetof(CAoxPuzzle, m_pBlock); }
    static size_t Blocks() { return offsetof(CAoxPuzzle, m_vSetPuzzleUnitData); }
    static size_t Vertices() { return offsetof(CAoxPuzzle, m_mapVertex); }
    static size_t Materials() { return offsetof(CAoxPuzzle, m_setMaterial); }
    static size_t Shapes() { return offsetof(CAoxPuzzle, m_setShape); }
    static size_t Reserved() { return offsetof(CAoxPuzzle, m_mapReserved); }
    static size_t Alpha() { return offsetof(CAoxPuzzle, m_abyAlpha); }
    static size_t AlphaLast() { return offsetof(CAoxPuzzle, m_abyAlphaLast); }
    static size_t Targets() { return offsetof(CAoxPuzzle, m_mapTarget); }
    static_assert(std::is_same<decltype(&CAoxPuzzle::Create), void (CAoxPuzzle::*)(int, int)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::LoadMaterial), bool (CAoxPuzzle::*)(FILE*)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::LoadShape), bool (CAoxPuzzle::*)(FILE*)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::GetAni), IAni* (CAoxPuzzle::*)(WORD)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::IsGround), bool (CAoxPuzzle::*)(WORD)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::GetBlockByIndex), TqLayer* (CAoxPuzzle::*)(int, int)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::GetShape), bool (CAoxPuzzle::*)(WORD, TqMaterial&)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::GetVertex), void (CAoxPuzzle::*)(int, int, TqVertex&)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::IsFullVertex), bool (CAoxPuzzle::*)(int, int)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::ShowVertexShape), void (CAoxPuzzle::*)(int, int, int, int, int, int)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::RenderBlock), void (CAoxPuzzle::*)(ITargetBmp*, int, int)>::value, "");
    static_assert(std::is_same<decltype(&CAoxPuzzle::RoundDouble), int (*)(double)>::value, "");
};

static_assert(sizeof(TqLayer) == 0x14, "");
static_assert(offsetof(TqLayer, wMaterial) == 0 && offsetof(TqLayer, dwAlphaMask) == 4 && offsetof(TqLayer, nReserved) == 8, "");
static_assert(offsetof(TqLayer, byReserved) == 0xC && offsetof(TqLayer, bHead) == 0xD && offsetof(TqLayer, pNext) == 0x10, "");
static_assert(sizeof(TqVertex) == 4, "");
static_assert(offsetof(TqMaterial, strFile) == sizeof(string) && offsetof(TqMaterial, strTitle) == 2 * sizeof(string), "");
static_assert(offsetof(TqMaterial, dwSrcBlend) == 3 * sizeof(string) && offsetof(TqMaterial, nReserved) == 3 * sizeof(string) + 0x10, "");
static_assert(sizeof(TqMaterial) == 3 * sizeof(string) + 0x14, "");
static_assert(std::is_polymorphic<CAoxPuzzle>::value && std::has_virtual_destructor<CAoxPuzzle>::value, "");
static_assert(std::is_same<decltype(&CAoxPuzzle::Load), bool (CAoxPuzzle::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CAoxPuzzle::Show), void (CAoxPuzzle::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CAoxPuzzle::PreLoad), void (CAoxPuzzle::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CAoxPuzzle::Process), void (CAoxPuzzle::*)()>::value, "");
static_assert(std::is_same<decltype(&CAoxPuzzle::GetWidth), int (CAoxPuzzle::*)()>::value, "");

TEST_CLASS(ClientAoxPuzzleHeader)
{
public:
    TEST_METHOD(TheNumbersAndThePrimitivesLeadTheObject)
    {
        Assert::IsTrue(AoxPuzzleProbe::BlockSize() == 0x4);
        Assert::IsTrue(AoxPuzzleProbe::Cols() == 0x8);
        Assert::IsTrue(AoxPuzzleProbe::Rows() == 0xC);
        Assert::IsTrue(AoxPuzzleProbe::Version() == 0x10);
        Assert::IsTrue(AoxPuzzleProbe::Triangle() == 0x14);
        Assert::IsTrue(AoxPuzzleProbe::Block() == 0x18);
        Assert::IsTrue(AoxPuzzleProbe::Blocks() == 0x1C);
    }
    TEST_METHOD(TheContainersFollowInOrder)
    {
        Assert::IsTrue(AoxPuzzleProbe::Vertices() == 0x1C + sizeof(vector<TqLayer*>));
        Assert::IsTrue(AoxPuzzleProbe::Materials() == AoxPuzzleProbe::Vertices() + sizeof(map<DWORD, TqVertex>));
        Assert::IsTrue(AoxPuzzleProbe::Shapes() == AoxPuzzleProbe::Materials() + sizeof(vector<TqMaterial*>));
        Assert::IsTrue(AoxPuzzleProbe::Reserved() == AoxPuzzleProbe::Shapes() + sizeof(vector<TqMaterial*>));
        Assert::IsTrue(AoxPuzzleProbe::Alpha() == AoxPuzzleProbe::Reserved() + sizeof(map<DWORD, DWORD>));
        Assert::IsTrue(AoxPuzzleProbe::AlphaLast() == AoxPuzzleProbe::Alpha() + 25);
        Assert::IsTrue(AoxPuzzleProbe::Targets() == ((AoxPuzzleProbe::AlphaLast() + 25 + 3) & ~3u));
        Assert::IsTrue(sizeof(CAoxPuzzle) == AoxPuzzleProbe::Targets() + sizeof(map<__int64, ITargetBmp*>));
    }
    TEST_METHOD(TheVertexRecordStartsEmpty)
    {
        TqVertex info;
        Assert::IsTrue(info.byMaterial == 0xFF);
    }
    TEST_METHOD(TheLayerChainEndsAtItsLast)
    {
        TqLayer a, b, c;
        Assert::IsTrue(a.wMaterial == 0xFFFF && a.nReserved == -1 && a.pNext == NULL && a.bHead == 0);
        a.pNext = &b;
        b.pNext = &c;
        Assert::IsTrue(a.GetLast() == &c);
        Assert::IsTrue(c.GetLast() == &c);
    }
};
