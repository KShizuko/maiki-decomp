#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ContactPerson.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct ContactPersonProbe
{
    static size_t Id()       { return offsetof(CContactPerson, m_idContact); }
    static size_t Name()     { return offsetof(CContactPerson, m_szName); }
    static size_t Online()   { return offsetof(CContactPerson, m_ucOnline); }
    static size_t Face()     { return offsetof(CContactPerson, m_dwFace); }
    static size_t Look()     { return offsetof(CContactPerson, m_dwLook); }
    static size_t Level()    { return offsetof(CContactPerson, m_dwLevel); }
    static size_t Data28()   { return offsetof(CContactPerson, m_dwData28); }
    static size_t Prof()     { return offsetof(CContactPerson, m_dwProfessional); }
    static size_t PK()       { return offsetof(CContactPerson, m_nPK); }
    static size_t Syn()      { return offsetof(CContactPerson, m_idSyndicate); }
    static size_t Rank()     { return offsetof(CContactPerson, m_usRank); }
    static size_t Mate()     { return offsetof(CContactPerson, m_szMate); }
    static size_t Nobility() { return offsetof(CContactPerson, m_ucNobilityRank); }
    static size_t Data4C()   { return offsetof(CContactPerson, m_dwData4C); }
    static size_t Data50()   { return offsetof(CContactPerson, m_ucData50); }
};

static_assert(sizeof(CContactPerson) == 0x54, "");
static_assert(std::has_virtual_destructor<CContactPerson>::value, "");
static_assert(std::is_same<decltype(&CContactPerson::CreateNew), CContactPerson* (*)(OBJID, char*, UCHAR)>::value, "");

TEST_CLASS(ClientContactPersonHeader)
{
public:
    TEST_METHOD(MemberOffsetsMatchTheStores)
    {
        Assert::IsTrue(ContactPersonProbe::Id() == 0x4 && ContactPersonProbe::Name() == 0x8 && ContactPersonProbe::Online() == 0x18);
        Assert::IsTrue(ContactPersonProbe::Face() == 0x1C && ContactPersonProbe::Look() == 0x20 && ContactPersonProbe::Level() == 0x24);
        Assert::IsTrue(ContactPersonProbe::Data28() == 0x28 && ContactPersonProbe::Prof() == 0x2C && ContactPersonProbe::PK() == 0x30);
        Assert::IsTrue(ContactPersonProbe::Syn() == 0x34 && ContactPersonProbe::Rank() == 0x38 && ContactPersonProbe::Mate() == 0x3A);
        Assert::IsTrue(ContactPersonProbe::Nobility() == 0x4A && ContactPersonProbe::Data4C() == 0x4C && ContactPersonProbe::Data50() == 0x50);
    }
};
