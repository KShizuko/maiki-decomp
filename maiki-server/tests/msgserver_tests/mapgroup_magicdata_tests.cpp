#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "MagicData.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(ST_MAGIC_DATA) == 0x14 && offsetof(ST_MAGIC_DATA, idMagic) == 0 && offsetof(ST_MAGIC_DATA, idOwner) == 4
	&& offsetof(ST_MAGIC_DATA, usType) == 8 && offsetof(ST_MAGIC_DATA, usLevel) == 0x0A && offsetof(ST_MAGIC_DATA, dwExp) == 0x0C
	&& offsetof(ST_MAGIC_DATA, ucUnlearn) == 0x10 && offsetof(ST_MAGIC_DATA, usOldLevel) == 0x12, "");
static_assert(sizeof(IMagicData) == 0x10 && sizeof(CMagicTempData) == 0x24, "");
#ifdef	NDEBUG
static_assert(offsetof(CMagicTempData, m_pType) == 4 && offsetof(CMagicTempData, m_tDelay) == 8 && offsetof(CMagicTempData, m_data) == 0x10, "");
#endif
static_assert(MAGICTYPEDATA_OFFSET == 100 && MAGICDATA_APPLY_MS == 139 && MAGICDATA_TYPE == 2 && MAGICDATA_LEVEL == 3 && MAGICDATA_OLD_LEVEL == 6, "");

namespace
{
	class CSynRecord : public IRecordset
	{
	public:
		CSynRecord()								{ memset(m_n, 0, sizeof(m_n)); }
		IRecord*	CreateNewRecord(DWORD)			{ return new CSynRecord(*this); }
		void		Release()						{ delete this; }
		UINT		LoadUInt(LPCTSTR)				{ return m_n[0]; }
		int			GetInt(int nIdx)				{ return m_n[nIdx]; }
		int			m_n[64];
	};

	class CTestMagicTemp : public CMagicTempData
	{
	public:
		CTestMagicTemp()							{}
		~CTestMagicTemp()							{}
		void	SetType(CMagicTypeData* pType)		{ m_pType = pType; }
		int		GetDelayInterval()					{ return m_tDelay.GetInterval(); }
	};

	CMagicTypeData*	CreateType(int nDelay, int nApplyMS)
	{
		CSynRecord rec;
		rec.m_n[MAGICTYPEDATA_ID_] = 4001; rec.m_n[MAGICTYPEDATA_DELAY] = nDelay; rec.m_n[MAGICTYPEDATA_APPLY_MS] = nApplyMS;
		rec.m_n[MAGICTYPEDATA_POWER] = 1234;
		CMagicTypeData* pType = CMagicTypeData::CreateNew();
		Assert::IsTrue(pType->Create(&rec));
		return pType;
	}

	ST_MAGIC_DATA	MakeData()
	{
		ST_MAGIC_DATA data;
		memset(&data, 0, sizeof(data));
		data.idMagic = 70001; data.idOwner = 1000010; data.usType = 1100; data.usLevel = 3; data.dwExp = 0x12345678;
		data.ucUnlearn = 1; data.usOldLevel = 2;
		return data;
	}
}

TEST_CLASS(BasicMagicDataTests)
{
public:
	TEST_METHOD(CreateRefusesAZeroIdAndLeavesTheCallersData)
	{
		IMagicData* pData = CMagicTempData::CreateNew();
		ST_MAGIC_DATA data = MakeData();
		data.idMagic = ID_NONE;
		Assert::IsFalse(pData->Create(&data));
		Assert::AreEqual((OBJID)ID_NONE, pData->GetID());
		Assert::AreEqual((OBJID)1000010, data.idOwner);
		Assert::AreEqual(0, pData->GetInt(MAGICDATA_OWNERID));
		data.idMagic = 70002;
		Assert::IsTrue(pData->Create(&data));
		Assert::AreEqual((OBJID)70002, data.idMagic);
		Assert::AreEqual((OBJID)70002, pData->GetID());
		pData->ReleaseByOwner();
	}

	TEST_METHOD(GetIntReadsTheSevenMembers)
	{
		IMagicData* pData = CMagicTempData::CreateNew();
		ST_MAGIC_DATA data = MakeData();
		data.usType = 0xFFFE;
		Assert::IsTrue(pData->Create(&data));
		Assert::AreEqual(70001, pData->GetInt(MAGICDATA_ID_));
		Assert::AreEqual(1000010, pData->GetInt(MAGICDATA_OWNERID));
		Assert::AreEqual(0xFFFE, pData->GetInt(MAGICDATA_TYPE));
		Assert::AreEqual(3, pData->GetInt(MAGICDATA_LEVEL));
		Assert::AreEqual(0x12345678, pData->GetInt(MAGICDATA_EXP));
		Assert::AreEqual(1, pData->GetInt(MAGICDATA_UNLEARN));
		Assert::AreEqual(2, pData->GetInt(MAGICDATA_OLD_LEVEL));
		pData->ReleaseByOwner();
	}

	TEST_METHOD(SetIntStoresTheMembersWidths)
	{
		IMagicData* pData = CMagicTempData::CreateNew();
		ST_MAGIC_DATA data = MakeData();
		Assert::IsTrue(pData->Create(&data));
		pData->SetInt(MAGICDATA_ID_, 80001);
		pData->SetInt(MAGICDATA_OWNERID, 2000020);
		pData->SetInt(MAGICDATA_TYPE, 0x12345);
		pData->SetInt(MAGICDATA_EXP, -1);
		pData->SetInt(MAGICDATA_UNLEARN, 0x1FF);
		pData->SetInt(MAGICDATA_OLD_LEVEL, 0x10007);
		Assert::AreEqual(80001, pData->GetInt(MAGICDATA_ID_));
		Assert::AreEqual(2000020, pData->GetInt(MAGICDATA_OWNERID));
		Assert::AreEqual(0x2345, pData->GetInt(MAGICDATA_TYPE));
		Assert::AreEqual(-1, pData->GetInt(MAGICDATA_EXP));
		Assert::AreEqual(0xFF, pData->GetInt(MAGICDATA_UNLEARN));
		Assert::AreEqual(7, pData->GetInt(MAGICDATA_OLD_LEVEL));
		Assert::AreEqual(3, pData->GetInt(MAGICDATA_LEVEL));
		pData->ReleaseByOwner();
	}

	TEST_METHOD(RecordSlotsAreConstants)
	{
		IMagicData* pData = CMagicTempData::CreateNew();
		ST_MAGIC_DATA data = MakeData();
		Assert::IsTrue(pData->Create(&data));
		Assert::AreEqual((OBJID)70001, pData->GetID());
		Assert::IsFalse(pData->Update());
		Assert::AreEqual((OBJID)70001, pData->InsertRecord());
		Assert::IsTrue(pData->DeleteRecord());
		pData->ClearUpdateFlags();
		pData->ReleaseByOwner();
	}

	TEST_METHOD(TypeColumnsForwardIdxLess100)
	{
		CMagicTypeData* pType = CreateType(700, 2500);
		CTestMagicTemp magic;
		magic.SetType(pType);
		Assert::AreEqual(1234, magic.GetInt(MAGICDATA_POWER));
		Assert::AreEqual(700, magic.GetInt(MAGICDATA_DELAY));
		Assert::AreEqual(4001, magic.GetInt(MAGICTYPEDATA_OFFSET));
		pType->Release();
	}

	TEST_METHOD(ApplyMsWithoutTracksIsTheColumnAndLockSecsDivides)
	{
		CMagicTypeData* pType = CreateType(700, 2500);
		CTestMagicTemp magic;
		magic.SetType(pType);
		Assert::AreEqual(2500, magic.GetApplyMS());
		Assert::AreEqual(3, magic.GetLockSecs());
		pType->Release();
		pType = CreateType(700, 999);
		magic.SetType(pType);
		Assert::AreEqual(1, magic.GetLockSecs());
		pType->Release();
		pType = CreateType(700, 1000);
		magic.SetType(pType);
		Assert::AreEqual(2, magic.GetLockSecs());
		pType->Release();
		pType = CreateType(700, -1500);
		magic.SetType(pType);
		Assert::AreEqual(0, magic.GetLockSecs());
		pType->Release();
	}

	TEST_METHOD(SetDelayAddsItsArgumentToTheTypesDelay)
	{
		CMagicTypeData* pType = CreateType(700, 0);
		CTestMagicTemp magic;
		magic.SetType(pType);
		magic.SetDelay(0);
		Assert::AreEqual(700, magic.GetDelayInterval());
		magic.SetDelay(250);
		Assert::AreEqual(950, magic.GetDelayInterval());
		magic.SetDelay(-700);
		Assert::AreEqual(0, magic.GetDelayInterval());
		pType->Release();
	}
};
