#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"
#include "EquipMentForgeTestInfo.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "StatusMore.h"
#include "StatusOnce.h"
#include "Magic.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(StatusInfoStruct) == 0x18, "");
static_assert(offsetof(StatusInfoStruct, nStatus) == 0x00 && offsetof(StatusInfoStruct, nPower) == 0x04 && offsetof(StatusInfoStruct, nSecs) == 0x08
		&& offsetof(StatusInfoStruct, nTimes) == 0x0C && offsetof(StatusInfoStruct, dwData0) == 0x10 && offsetof(StatusInfoStruct, dwData1) == 0x14, "");
static_assert(STATUS_FLASH_REMAIN_MS == 5000, "");
static_assert(MAGICTYPE_POISON == 0x5DD && MAGICTYPE_HEAL == 0x5DE && MAGICTYPE_DETACH_BADLY_STATUS == 0x5DF, "");

#ifdef	NDEBUG
static_assert(sizeof(CStatusMore) == 0x28, "");
static_assert(offsetof(CStatusMore, m_pOwner) == 0x04 && offsetof(CStatusMore, m_nData) == 0x08 && offsetof(CStatusMore, m_nStatus) == 0x0C
		&& offsetof(CStatusMore, m_dwData0) == 0x10 && offsetof(CStatusMore, m_dwData1) == 0x14, "");
static_assert(offsetof(CStatusMore, m_tKeep) == 0x18 && offsetof(CStatusMore, m_nTimes) == 0x20 && offsetof(CStatusMore, m_bFlash) == 0x24, "");
static_assert(sizeof(CStatusOnce) == 0x2C, "");
static_assert(offsetof(CStatusOnce, m_pOwner) == 0x04 && offsetof(CStatusOnce, m_nData) == 0x08 && offsetof(CStatusOnce, m_nStatus) == 0x0C
		&& offsetof(CStatusOnce, m_dwData0) == 0x10 && offsetof(CStatusOnce, m_dwData1) == 0x14, "");
static_assert(offsetof(CStatusOnce, m_tKeep) == 0x18 && offsetof(CStatusOnce, m_bFlash) == 0x20 && offsetof(CStatusOnce, m_tInterval) == 0x24, "");
#endif

static_assert(sizeof(CEquipMentForgeTestInfo) == 4, "");

namespace
{
	class CForgeProbe : public CEquipMentForgeTestInfo
	{
	public:
		static bool	IsOpen()	{ return s_bOpen; }
	};

	class CStatusProbe : public IStatus
	{
	public:
		virtual void	ProbeNext()		= 0;
	};

	template<class F> int SlotOf(F f)
	{
		const unsigned char* p = *(const unsigned char**)&f;
		while (p[0] == 0xE9)
			p = p + 5 + *(const int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0xA0)
			return *(const int*)(p + 4) / 4;
		return -1;
	}
}

TEST_CLASS(StatusTests)
{
public:
	TEST_METHOD(ForgeTesterOpenClose)
	{
		CEquipMentForgeTestInfo	info;
		info.Open();
		Assert::IsTrue(CForgeProbe::IsOpen());
		info.Close();
		Assert::IsFalse(CForgeProbe::IsOpen());
	}

#ifdef	NDEBUG
	TEST_METHOD(IStatusSlots)
	{
		Assert::AreEqual(0, SlotOf(&IStatus::GetID));
		Assert::AreEqual(1, SlotOf(&IStatus::ReleaseByOwner));
		Assert::AreEqual(2, SlotOf(&IStatus::IsValid));
		Assert::AreEqual(3, SlotOf(&IStatus::GetPower));
		Assert::AreEqual(4, SlotOf(&IStatus::GetPart3));
		Assert::AreEqual(5, SlotOf(&IStatus::GetPart4));
		Assert::AreEqual(6, SlotOf(&IStatus::GetInfo));
		Assert::AreEqual(7, SlotOf(&IStatus::OnTimer));
		Assert::AreEqual(8, SlotOf(&IStatus::ChangeData));
		Assert::AreEqual(9, SlotOf(&IStatus::IncTime));
		Assert::AreEqual(10, SlotOf(&IStatus::ToFlash));
		Assert::AreEqual(12, SlotOf(&CStatusProbe::ProbeNext));
	}
#endif
};
