#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <vector>
#include "CppUnitTest.h"

#include "CastleBuild.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	struct CBuildFakeRecord : public IRecord
	{
		CBuildFakeRecord(const int* pCol) : m_nUpdate(0)	{ memcpy(m_n, pCol, sizeof(m_n)); }
		virtual IRecord*	CreateNewRecord(DWORD idNewKey)			{ return NULL; }
		virtual void		Release()								{ delete this; }
		virtual UINT		LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_n[0] : 0; }
		virtual int			GetInt(int nIdx)						{ return m_n[nIdx]; }
		virtual void		SetInt(int nIdx, int nData)				{ m_n[nIdx] = nData; }
		virtual bool		UpdateRecord(bool bFlag)				{ m_nUpdate++; return true; }
		int		m_n[24];
		int		m_nUpdate;
	};
	struct CBuildFakeRecordset : public IRecordset
	{
		CBuildFakeRecordset(const int* pCol) : m_pCol(pCol), m_pLast(NULL)	{}
		virtual IRecord*	CreateNewRecord(DWORD idNewKey)			{ m_pLast = new CBuildFakeRecord(m_pCol); return m_pLast; }
		virtual void		Release()								{}
		virtual UINT		RecordCount()							{ return 1; }
		virtual bool		MoveNext()								{ return false; }
		const int*			m_pCol;
		CBuildFakeRecord*	m_pLast;
	};
}

TEST_CLASS(CastleBuildTests)
{
public:
	TEST_METHOD(GetBuildTypesReadsEveryDigitFromTheUnits)
	{
		int col[24] = { 1, 1, 221112112, 111111112 };
		CBuildFakeRecordset res(col);
		CCastleBuild* pBuild = new CCastleBuild;
		Assert::IsTrue(pBuild->CreateByRes(&res));
		std::vector<OBJID> set;
		pBuild->GetBuildTypes(&set);
		const OBJID expect[] = { 110012, 110021, 110031, 110042, 110051, 110061, 110071, 110082, 110092,
								 110112, 110121, 110131, 110141, 110151, 110161, 110171, 110181, 110191 };
		Assert::AreEqual((size_t)18, set.size());
		for(int i = 0; i < 18; i++)
			Assert::AreEqual((unsigned long)expect[i], (unsigned long)set[i]);
		pBuild->Release();
	}

	TEST_METHOD(GetBuildTypesSkipsEmptyDigitsAndColumns)
	{
		int col[24] = { 1, 1, 0, 0, 1020300 };
		col[23] = 9;
		CBuildFakeRecordset res(col);
		CCastleBuild* pBuild = new CCastleBuild;
		Assert::IsTrue(pBuild->CreateByRes(&res));
		std::vector<OBJID> set;
		pBuild->GetBuildTypes(&set);
		Assert::AreEqual((size_t)4, set.size());
		Assert::AreEqual((unsigned long)110233, (unsigned long)set[0]);
		Assert::AreEqual((unsigned long)110252, (unsigned long)set[1]);
		Assert::AreEqual((unsigned long)110271, (unsigned long)set[2]);
		Assert::AreEqual((unsigned long)112119, (unsigned long)set[3]);
		pBuild->Release();
	}

	TEST_METHOD(InitBuildingLevelOneFillsTwoColumnsAndUpdatesOnce)
	{
		int col[24] = { 1, 1 };
		CBuildFakeRecordset res(col);
		CCastleBuild* pBuild = new CCastleBuild;
		Assert::IsTrue(pBuild->CreateByRes(&res));
		pBuild->InitBuilding(0, 18);
		CBuildFakeRecord* pRec = res.m_pLast;
		Assert::AreEqual(111111111, pRec->m_n[CASTLEBUILDDATA_BUILD0]);
		Assert::AreEqual(111111111, pRec->m_n[CASTLEBUILDDATA_BUILD0 + 1]);
		for(int i = CASTLEBUILDDATA_BUILD0 + 2; i <= CASTLEBUILDDATA_BUILD21; i++)
			Assert::AreEqual(0, pRec->m_n[i]);
		Assert::AreEqual(1, pRec->m_nUpdate);
		pBuild->Release();
	}

	TEST_METHOD(InitBuildingContinuesInsideAColumn)
	{
		int col[24] = { 1, 1, 111111111, 111000000 };
		CBuildFakeRecordset res(col);
		CCastleBuild* pBuild = new CCastleBuild;
		Assert::IsTrue(pBuild->CreateByRes(&res));
		pBuild->InitBuilding(12, 15);
		CBuildFakeRecord* pRec = res.m_pLast;
		Assert::AreEqual(111111111, pRec->m_n[CASTLEBUILDDATA_BUILD0]);
		Assert::AreEqual(111111000, pRec->m_n[CASTLEBUILDDATA_BUILD0 + 1]);
		Assert::AreEqual(0, pRec->m_n[CASTLEBUILDDATA_BUILD0 + 2]);
		pBuild->Release();
	}
};
