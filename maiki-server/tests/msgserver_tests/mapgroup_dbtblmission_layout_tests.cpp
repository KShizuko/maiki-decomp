#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <map>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "DBTblMission.h"
#include "DBTblMissionData.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(CDBTblMissionData) == 8, "");
static_assert(offsetof(CDBTblMissionData, m_pData) == 0x04, "");
static_assert(offsetof(CDBTblMission, m_map) == 0x04, "");
#endif

namespace
{
#ifdef	NDEBUG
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
#endif
}

TEST_CLASS(DBTblMissionLayoutTests)
{
public:
#ifdef	NDEBUG
	TEST_METHOD(RowSlotsInTheImagesOrder)
	{
		Assert::AreEqual(1, SlotOf(static_cast<bool (CDBTblMissionData::*)(IRecordset*)>(&CDBTblMissionData::Create)));
		Assert::AreEqual(2, SlotOf(static_cast<bool (CDBTblMissionData::*)(MISSION_INFO*, IDatabase*)>(&CDBTblMissionData::Create)));
		Assert::AreEqual(3, SlotOf(&CDBTblMissionData::DoFieldExchange));
		Assert::AreEqual(4, SlotOf(&CDBTblMissionData::DoDataExchange));
	}

	TEST_METHOD(TableSlotsInTheImagesOrder)
	{
		Assert::AreEqual(0, SlotOf(&CDBTblMission::OnAddData));
		Assert::AreEqual(1, SlotOf(&CDBTblMission::OnDelData));
		Assert::AreEqual(3, SlotOf(&CDBTblMission::GetDatabase));
		Assert::AreEqual(4, SlotOf(static_cast<bool (CDBTbl<CDBTblMissionData>::*)(PROCESS_ID, LPCTSTR)>(&CDBTbl<CDBTblMissionData>::Create)));
	}
#endif
};
