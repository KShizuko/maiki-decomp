#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Hero.h"
#include "ContactPerson.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(std::is_same<DEQUE_CONTACT::value_type, CContactPerson*>::value, "");
static_assert(std::is_same<decltype(&CHero::AddContact), bool (CHero::*)(CContactPerson*)>::value, "");
static_assert(std::is_same<decltype(&CHero::ClearContactList), void (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContactAmount), int (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContact), CContactPerson* (CHero::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContactByIndex), CContactPerson* (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContactByName), CContactPerson* (CHero::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContactLimit), int (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::IsContactFull), bool (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::ApplyContact), bool (CHero::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CHero::AcceptContact), bool (CHero::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CHero::RefuseContact), bool (CHero::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CHero::DelContact), bool (CHero::*)(OBJID, bool)>::value, "");
static_assert(std::is_same<decltype(&CHero::ProcessContact), void (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::QueryContact), void (CHero::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CHero::SetContactQueryReturn), void (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::GetContactApplyName), const char* (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::SetContactApplyName), void (CHero::*)(const char*)>::value, "");

TEST_CLASS(ClientHeroContactPersonHeader)
{
public:
    TEST_METHOD(ElementIsTheContactPointer)
    {
        DEQUE_CONTACT setContact;
        setContact.push_back(NULL);
        Assert::IsTrue(setContact.size() == 1 && setContact[0] == NULL);
    }
};
