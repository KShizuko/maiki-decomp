#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "Agent.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CAgent) == sizeof(CUser), "");
static_assert(_MAX_USERITEMSIZE == 40 && SOCKET_NONE == -1, "");

TEST_CLASS(MapGroupAgentTests)
{
public:
	TEST_METHOD(AgentLayoutIsCUsers)
	{
		Assert::AreEqual(sizeof(CUser), sizeof(CAgent));
	}
};
