#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "Magic.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern DWORD	Prof2Mask(int nProf);

static_assert(sizeof(ST_MAGIC_DATA) == 0x14 && offsetof(ST_MAGIC_DATA, idOwner) == 4 && offsetof(ST_MAGIC_DATA, usType) == 8 && offsetof(ST_MAGIC_DATA, usLevel) == 0x0A && offsetof(ST_MAGIC_DATA, dwExp) == 0x0C, "");
#ifdef	NDEBUG
static_assert(sizeof(CMagicTempData) == 0x24 && offsetof(CMagicTempData, m_data) == 0x10, "");
#endif
static_assert(sizeof(EudemonPos_ST) == 8, "");
static_assert(MAGICDATA_GROUP_TYPE == 143 && MAGICDATA_GROUP_MEMBER1_POS == 144 && MAGICDATA_MAGIC1 == 147 && MAGICDATA_ATTACK_COMBINE == 151 && MAGICDATA_FLAG == 152 && MAGICDATA_USE_SOUL == 153 && MAGICDATA_NEED_UPLEVTIME == 154, "");

class CLocalMagicTest : public CMagic
{
public:
	static POINT	Decode(DWORD dwInfo)	{ return CMagic::DecodeUnionPos(dwInfo); }
	static bool	Prof(CMagic* pMagic, DWORD dwProf, DWORD dwNeed)	{ bool (CMagic::*pf)(DWORD, DWORD) = &CLocalMagicTest::CheckProfession; return (pMagic->*pf)(dwProf, dwNeed); }
};

static IRole* const	SYNTHETIC_OWNER	= (IRole*)0x1000;

TEST_CLASS(CoreMagicTests)
{
public:
	TEST_METHOD(Prof2MaskIsTheTableIndexBit)
	{
		Assert::AreEqual((DWORD)0x01, Prof2Mask(10));
		Assert::AreEqual((DWORD)0x02, Prof2Mask(11));
		Assert::AreEqual((DWORD)0x04, Prof2Mask(20));
		Assert::AreEqual((DWORD)0x08, Prof2Mask(21));
		Assert::AreEqual((DWORD)0x10, Prof2Mask(30));
		Assert::AreEqual((DWORD)0x20, Prof2Mask(31));
		Assert::AreEqual((DWORD)0, Prof2Mask(12));
		Assert::AreEqual((DWORD)0, Prof2Mask(0));
		Assert::AreEqual((DWORD)0, Prof2Mask(123));
	}

	TEST_METHOD(CheckProfessionUsersAndEudemons)
	{
		CMagic* pMagic = CMagic::CreateNew(4, SYNTHETIC_OWNER);
		Assert::IsNotNull(pMagic);
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 10, 0));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 20, 0x04));
		Assert::IsFalse(CLocalMagicTest::Prof(pMagic, 20, 0x01));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 31, 0x20 | 0x01));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 100, 0x40));
		Assert::IsFalse(CLocalMagicTest::Prof(pMagic, 200, 0x40));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 120, 0x40 | 0x8000));
		Assert::IsFalse(CLocalMagicTest::Prof(pMagic, 110, 0x40 | 0x8000));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 123, 0x40 | 0x8000 | 0x40000));
		Assert::IsFalse(CLocalMagicTest::Prof(pMagic, 124, 0x40 | 0x8000 | 0x40000));
		Assert::IsTrue(CLocalMagicTest::Prof(pMagic, 5, 0));
		pMagic->ReleaseByOwner();
	}

	TEST_METHOD(DecodeUnionPosDigits)
	{
		POINT pos = CLocalMagicTest::Decode(103005);
		Assert::AreEqual(-3L, pos.x);
		Assert::AreEqual(5L, pos.y);
		pos = CLocalMagicTest::Decode(2108);
		Assert::AreEqual(2L, pos.x);
		Assert::AreEqual(-8L, pos.y);
		pos = CLocalMagicTest::Decode(0);
		Assert::AreEqual(0L, pos.x);
		Assert::AreEqual(0L, pos.y);
		pos = CLocalMagicTest::Decode(99999);
		Assert::AreEqual(99L, pos.x);
		Assert::AreEqual(-99L, pos.y);
	}

	TEST_METHOD(MagicKindMaskByXpAndTrack)
	{
		CMagic* pMagic = CMagic::CreateNew(4, SYNTHETIC_OWNER);
		Assert::AreEqual(2, pMagic->GetMagicKindMask(1, 0));
		Assert::AreEqual(4, pMagic->GetMagicKindMask(1, 7));
		Assert::AreEqual(0, pMagic->GetMagicKindMask(1, -1));
		Assert::AreEqual(8, pMagic->GetMagicKindMask(0, 0));
		Assert::AreEqual(16, pMagic->GetMagicKindMask(0, 3));
		Assert::AreEqual(0, pMagic->GetMagicKindMask(0, -2));
		Assert::AreEqual(0, pMagic->GetMagicKindMask(2, 0));
		Assert::AreEqual(0, pMagic->GetLevDiffPercent(NULL, NULL));
		pMagic->ReleaseByOwner();
	}
};
