#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "AllMsg.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "PoliceWanted.h"
#include "GameMap.h"
namespace { struct UmNameHashTypes : CUserManager { typedef USERNAME_SET Set; }; }
static_assert(NAMEACT_ZERO_BROADCAST == 116, "");
static_assert(_USERATTRIB_MAXLIFEPERCENT == 40, "");
static_assert(_USERATTRIB_MAXMANA == 3, "");
static_assert(PKVALUE_BADGUY == 1000, "");
static_assert(MAP_PRISON == 60000, "");
static_assert(_FRIEND_OFFLINE == 13, "");
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(UserManagerNameHashTests)
{
public:
	TEST_METHOD(FindsByTextNotPointer)
	{
		UmNameHashTypes::Set set; char a[16] = "Alice"; char b[16] = "Alice";
		set[a] = 1001;
		UmNameHashTypes::Set::iterator it = set.find(b);
		Assert::IsTrue(it != set.end());
		Assert::IsTrue(it->first == a);
		Assert::AreEqual(1001u, (unsigned int)it->second);
	}
	TEST_METHOD(ReinsertKeepsFirstKeyTakesNewId)
	{
		UmNameHashTypes::Set set; char a[16] = "Alice"; char b[16] = "Alice";
		set[a] = 1001; set[b] = 1002;
		Assert::AreEqual((size_t)1, set.size());
		Assert::IsTrue(set.find(a)->first == a);
		Assert::AreEqual(1002u, (unsigned int)set.find(a)->second);
	}
	TEST_METHOD(MissFindsNothing)
	{
		UmNameHashTypes::Set set; char a[16] = "Alice"; char c[16] = "Bob";
		set[a] = 1001;
		Assert::IsTrue(set.find(c) == set.end());
	}
	TEST_METHOD(EraseByTextAndEraseAbsent)
	{
		UmNameHashTypes::Set set; char a[16] = "Alice"; char b[16] = "Alice"; char c[16] = "Bob";
		set[a] = 1001;
		set.erase(c);
		Assert::AreEqual((size_t)1, set.size());
		set.erase(b);
		Assert::IsTrue(set.empty());
		Assert::IsTrue(set.find(a) == set.end());
	}
};
