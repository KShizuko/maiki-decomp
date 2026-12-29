#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "AStar.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(AStarNode) == 0x48, "");
static_assert(offsetof(AStarNode, nG) == 0x08 && offsetof(AStarNode, nH) == 0x0C && offsetof(AStarNode, nF) == 0x10, "");
static_assert(offsetof(AStarNode, nStep) == 0x14 && offsetof(AStarNode, nDir) == 0x18 && offsetof(AStarNode, nChildAmount) == 0x1C, "");
static_assert(offsetof(AStarNode, nKey) == 0x20 && offsetof(AStarNode, pParent) == 0x24 && offsetof(AStarNode, pChild) == 0x28, "");
static_assert(std::is_same<decltype(&CAStar::FindPath), bool (CAStar::*)(CMyPos, CMyPos, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CAStar::SetMapSize), void (CAStar::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CAStar::GetNodeByIndex), AStarNode* (CAStar::*)(int)>::value, "");
static_assert(std::is_same<ASTAR_CHECKFUN, BOOL (*)(CMyPos&, CMyPos&)>::value, "");

TEST_CLASS(ClientAStarHeader)
{
public:
    TEST_METHOD(NodeKeyPacksXAboveY)
    {
        AStarNode node = {};
        node.nX = 0x12;
        node.nY = 0x34;
        node.nKey = (node.nX << 16) | node.nY;
        Assert::AreEqual(0x120034, node.nKey);
        Assert::IsNull(node.pParent);
        Assert::AreEqual(0, node.nChildAmount);
    }
};
