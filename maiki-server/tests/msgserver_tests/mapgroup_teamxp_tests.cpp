#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "Team.h"
#include "GameConfig.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern CConfigSet*	g_pConfigSet;

struct CTeamXpFakeRow
{
	int			n[12];
	const char*	sz[12];
};
struct CTeamXpFakeRecord : public IRecord
{
	CTeamXpFakeRecord(const CTeamXpFakeRow& row)	{ for(int i = 0; i < 12; i++) { m_n[i] = row.n[i]; m_sz[i] = row.sz[i] ? row.sz[i] : ""; } }
	virtual ~CTeamXpFakeRecord()					{}
	virtual void	Release()						{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)		{ return strcmp(szField, "id") == 0 ? m_n[0] : 0; }
	virtual int		GetInt(int nIdx)				{ return m_n[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)				{ return m_sz[nIdx].c_str(); }
	virtual void	SetInt(int nIdx, int nData)		{ m_n[nIdx] = nData; }
	virtual bool	UpdateRecord(bool bFlag)		{ return true; }
	int				m_n[12];
	std::string		m_sz[12];
};
struct CTeamXpFakeRecordset : public IRecordset
{
	CTeamXpFakeRecordset(const CTeamXpFakeRow* pRows, int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CTeamXpFakeRecord(m_pRows[m_nRow]); }
	virtual void		Release()							{}
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow].n[nIdx]; }
	virtual LPCTSTR		GetStr(int nIdx)					{ return m_pRows[m_nRow].sz[nIdx] ? m_pRows[m_nRow].sz[nIdx] : ""; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const CTeamXpFakeRow*	m_pRows;
	int		m_nRows, m_nRow;
};
struct CTeamXpFakeDb : public IDatabase
{
	void	Add(const char* pszTable, IRecordset* pSet)		{ m_setTable.push_back(std::make_pair(std::string(pszTable), pSet)); }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)
	{
		for(UINT i = 0; i < m_setTable.size(); i++)
		{
			std::string strName = std::string(" ") + m_setTable[i].first;
			const char* p = strstr(szSQL, strName.c_str());
			if(p && (p[strName.size()] == 0 || p[strName.size()] == ' '))
				return m_setTable[i].second;
		}
		return NULL;
	}
	virtual bool	ExecuteSQL(char* szSQL, bool bFlag)		{ return true; }
	std::vector<std::pair<std::string, IRecordset*> >	m_setTable;
};

TEST_CLASS(CoreTeamXpTests)
{
public:
	TEST_METHOD(ProfitShareStatusBitsAreTheOpenShares)
	{
		CTeam team(4);
		team.SetCloseMoney(true);	team.SetCloseItem(true);	team.SetCloseGemAccess(true);	team.SetCloseEudemonAccess(true);	team.SetCloseEquipAccess(true);
		Assert::AreEqual(0, team.GetProfitShareStatues());

		team.SetCloseMoney(false);
		Assert::AreEqual(0x01, team.GetProfitShareStatues());
		team.SetCloseMoney(true);	team.SetCloseEudemonAccess(false);
		Assert::AreEqual(0x02, team.GetProfitShareStatues());
		team.SetCloseEudemonAccess(true);	team.SetCloseGemAccess(false);
		Assert::AreEqual(0x04, team.GetProfitShareStatues());
		team.SetCloseGemAccess(true);	team.SetCloseEquipAccess(false);
		Assert::AreEqual(0x08, team.GetProfitShareStatues());
		team.SetCloseEquipAccess(true);	team.SetCloseItem(false);
		Assert::AreEqual(0x10, team.GetProfitShareStatues());

		team.SetCloseMoney(false);	team.SetCloseGemAccess(false);	team.SetCloseEudemonAccess(false);	team.SetCloseEquipAccess(false);
		Assert::AreEqual(0x1F, team.GetProfitShareStatues());
	}

	TEST_METHOD(XpShareConfigTypeIsTheFirstBandHoldingTheDistance)
	{
		static const CTeamXpFakeRow rows[] = {
			{ { 1, 2001, 137 } },
			{ { 2, 1022, 1000, 10, 20, 5, 6 } },
			{ { 3, 8020 }, { 0, 0, 0, 0, 0, 0, 0, 0, "813000 813002 0" } },
			{ { 4, 1001, 10, 900 } },
			{ { 5, 1002, 20, 800 } },
			{ { 6, 1003, 30, 700 } },
			{ { 7, 1004, 40, 600 } },
			{ { 8, 1005, 50, 500 } },
			{ { 9, 1006, 60, 400 } },
			{ { 10, 1007, 70, 300 } },
		};
		static const CTeamXpFakeRow rowsValue[] = { { { 1, 1, 0, 0, 1000 } } };
		CTeamXpFakeRecordset res(rows, sizeof(rows) / sizeof(rows[0]));
		CTeamXpFakeRecordset resValue(rowsValue, sizeof(rowsValue) / sizeof(rowsValue[0]));
		CTeamXpFakeDb db;
		db.Add("cq_config", &res);
		db.Add("cq_item_value_type", &resValue);
		CConfigSet* pSet = new CConfigSet;
		Assert::IsTrue(pSet->Create(&db));

		CConfigSet* pOld = g_pConfigSet;
		g_pConfigSet = pSet;
		Assert::AreEqual(1001, CTeam::GetXpShareConfigType(0));
		Assert::AreEqual(1001, CTeam::GetXpShareConfigType(10));
		Assert::AreEqual(1002, CTeam::GetXpShareConfigType(11));
		Assert::AreEqual(1004, CTeam::GetXpShareConfigType(35));
		Assert::AreEqual(1007, CTeam::GetXpShareConfigType(70));
		Assert::AreEqual(0, CTeam::GetXpShareConfigType(71));
		g_pConfigSet = pOld;
		pSet->Release();
	}

	TEST_METHOD(EmptyTeamShareRoundDoesNothing)
	{
		CTeam team(4);
		Assert::AreEqual(0, team.GetMinXpAddValue());
		Assert::IsTrue(team.IsAllBurstEnd());
		team.IncPersonXpVal();
		Assert::AreEqual(0, team.GetMinXpAddValue());
	}
};
