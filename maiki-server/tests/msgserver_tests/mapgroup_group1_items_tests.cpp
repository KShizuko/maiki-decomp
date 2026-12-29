#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <map>
#include <vector>
#include "CppUnitTest.h"

#include "ItemType.h"
#include "ItemAddition.h"
#include "TotemTypeDataSet.h"
#include "EudAuxRbnRqrData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(ItemInfoStruct) == 0x64, "");
static_assert(offsetof(ItemInfoStruct, idType) == 0x04 && offsetof(ItemInfoStruct, idOwner) == 0x08 && offsetof(ItemInfoStruct, idPlayer) == 0x0C, "");
static_assert(offsetof(ItemInfoStruct, nAmount) == 0x10 && offsetof(ItemInfoStruct, nAmountLimit) == 0x14 && offsetof(ItemInfoStruct, nIdent) == 0x18 && offsetof(ItemInfoStruct, nPosition) == 0x1C, "");
static_assert(offsetof(ItemInfoStruct, nData) == 0x20 && offsetof(ItemInfoStruct, nGem1) == 0x24 && offsetof(ItemInfoStruct, nGem2) == 0x28 && offsetof(ItemInfoStruct, nMagic1) == 0x2C, "");
static_assert(offsetof(ItemInfoStruct, nMagic3) == 0x34 && offsetof(ItemInfoStruct, dwWarGhostExp) == 0x38 && offsetof(ItemInfoStruct, dwGemAtkType) == 0x3C && offsetof(ItemInfoStruct, dwAvailabeTime) == 0x40, "");
static_assert(offsetof(ItemInfoStruct, ucEudemonAttack1) == 0x44 && offsetof(ItemInfoStruct, ucSpecialEffect) == 0x48 && offsetof(ItemInfoStruct, ucMonopoly) == 0x49 && offsetof(ItemInfoStruct, nPlunder) == 0x4C && offsetof(ItemInfoStruct, nLocked) == 0x50 && offsetof(ItemInfoStruct, szName) == 0x54 && sizeof(((ItemInfoStruct*)0)->szName) == 16, "");
struct CItemTypeLayout : CItemType { using CItemType::m_setType; };
struct CItemAdditionLayout : CItemAddition { using CItemAddition::m_setAddition; };
struct CTotemTypeDataSetLayout : CTotemTypeDataSet { using CTotemTypeDataSet::m_map; };
struct CEudAuxRbnRqrDataSetLayout : CEudAuxRbnRqrDataSet { using CEudAuxRbnRqrDataSet::m_map; };
static_assert(offsetof(CItemTypeLayout, m_setType) == 4 && sizeof(CItemType) == 8, "");
static_assert(offsetof(CItemAdditionLayout, m_setAddition) == 4 && sizeof(CItemAddition) == 8, "");
static_assert(offsetof(CTotemTypeDataSetLayout, m_map) == 4, "");
static_assert(offsetof(CEudAuxRbnRqrDataSetLayout, m_map) == 4, "");
static_assert(ITEMTYPEDATA_AMOUNT == 21 && ITEMTYPEDATA_AMOUNT_LIMIT == 22 && ITEMTYPEDATA_IDENT == 23 && ITEMTYPEDATA_GEM1 == 24 && ITEMTYPEDATA_MAGIC3 == 28, "");
static_assert(ITEMADDITIONDATA_TYPEID == 1 && ITEMADDITIONDATA_LEVEL == 2 && ITEMADDITIONDATA_DODGE == 11, "");
static_assert(TOTEMTYPEDATA_TYPE == 1 && EUDAUXRBNRQRDATA_EUDEMON_TYPE == 1 && EUDAUXRBNRQRDATA_SACRIFICE_STARLEV == 2, "");
#endif

struct CItemsFakeRecord : public IRecord
{
	CItemsFakeRecord(const int* pRow, int nCols) : m_nCols(nCols)	{ memset(m_row, 0, sizeof(m_row)); memcpy(m_row, pRow, nCols * sizeof(int)); }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return nIdx < m_nCols ? m_row[nIdx] : 0; }
	int		m_row[48];
	int		m_nCols;
};
struct CItemsFakeSet : public IRecordset
{
	CItemsFakeSet(const int (*pRows)[48], int nRows, int nCols) : m_pRows(pRows), m_nRows(nRows), m_nCols(nCols), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CItemsFakeRecord(m_pRows[m_nRow], m_nCols); }
	virtual int			GetInt(int nIdx)					{ return nIdx < m_nCols ? m_pRows[m_nRow][nIdx] : 0; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	virtual void		Release()							{ m_nReleased++; }
	const int (*m_pRows)[48];
	int		m_nRows, m_nCols, m_nRow, m_nReleased;
};
struct CItemsFakeDb : public IDatabase
{
	CItemsFakeDb(CItemsFakeSet* pSet) : m_pSet(pSet), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return m_pSet; }
	CItemsFakeSet*	m_pSet;
	char	m_szSQL[256];
	bool	m_bNoEmpty;
};

TEST_CLASS(ItemsGroupTests)
{
public:
	TEST_METHOD(ItemTypeGetInfo)
	{
		static int rows[2][48];
		rows[0][ITEMTYPEDATA_ID_] = 410010;
		rows[0][ITEMTYPEDATA_AMOUNT] = 3000;		rows[0][ITEMTYPEDATA_AMOUNT_LIMIT] = 4000;
		rows[0][ITEMTYPEDATA_IDENT] = 2;			rows[0][ITEMTYPEDATA_GEM1] = 7;		rows[0][ITEMTYPEDATA_GEM2] = 8;
		rows[0][ITEMTYPEDATA_MAGIC1] = 11;			rows[0][ITEMTYPEDATA_MAGIC2] = 12;	rows[0][ITEMTYPEDATA_MAGIC3] = 13;
		rows[1][ITEMTYPEDATA_ID_] = 1000000;
		CItemsFakeSet set(rows, 2, 36);
		CItemsFakeDb db(&set);
		CItemType* pType = CItemType::CreateNew();
		Assert::IsTrue(pType->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_itemtype", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::IsNotNull(pType->QueryItemType(1000000));
		Assert::IsNull(pType->QueryItemType(1000001));

		ItemInfoStruct info;
		memset(&info, 0xCC, sizeof(info));
		Assert::IsTrue(pType->GetInfo(410010, &info));
		Assert::AreEqual((OBJID)0, info.id);
		Assert::AreEqual((OBJID)410010, info.idType);
		Assert::AreEqual((OBJID)0, info.idOwner);
		Assert::AreEqual((OBJID)0, info.idPlayer);
		Assert::AreEqual(3000, info.nAmount);
		Assert::AreEqual(4000, info.nAmountLimit);
		Assert::AreEqual(2, info.nIdent);
		Assert::AreEqual(255, info.nPosition);
		Assert::AreEqual(0, info.nData);
		Assert::AreEqual(7, info.nGem1);
		Assert::AreEqual(8, info.nGem2);
		Assert::AreEqual(11, info.nMagic1);
		Assert::AreEqual(13, info.nMagic3);
		Assert::AreEqual((DWORD)0, info.dwAvailabeTime);
		Assert::AreEqual(0, (int)info.ucEudemonAttack1);
		Assert::AreEqual(0, (int)info.ucSpecialEffect);
		for(int i = 0x49; i < (int)sizeof(info); i++)
			Assert::AreEqual(0, (int)((const BYTE*)&info)[i]);
		pType->Release();
	}

	TEST_METHOD(ItemAdditionKeyDropsTheQuality)
	{
		static int rows[2][48] = { { 1, 410010, 3, 100 }, { 2, 410010, 4, 200 } };
		CItemsFakeSet set(rows, 2, 12);
		CItemsFakeDb db(&set);
		CItemAddition* pAdd = CItemAddition::CreateNew();
		Assert::IsTrue(pAdd->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_itemaddition", db.m_szSQL);
		CItemAdditionData* pData = pAdd->QueryItemAddition(410015, 4);
		Assert::IsNotNull(pData);
		Assert::AreEqual(200, pData->GetInt(ITEMADDITIONDATA_LIFE));
		Assert::IsNotNull(pAdd->QueryItemAddition(410019, 3));
		Assert::IsNull(pAdd->QueryItemAddition(410020, 3));
		Assert::IsNull(pAdd->QueryItemAddition(410010, 5));
		pAdd->Release();
	}

	TEST_METHOD(TotemTypesLoadedByType)
	{
		static int rows[3][48] = { { 1, 1071000, 1 }, { 2, 1071010, 1 }, { 64, 1071020, 2 } };
		CItemsFakeSet set(rows, 3, 3);
		CItemsFakeDb db(&set);
		CTotemTypeDataSet* pSet = CTotemTypeDataSet::CreateNew();
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_totem_pole_type", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, set.m_nReleased);
		CTotemTypeData* pData = pSet->GetObjByType(1071010);
		Assert::IsNotNull(pData);
		Assert::AreEqual(2, pData->GetInt(TOTEMTYPEDATA_ID_));
		Assert::IsNull(pSet->GetObjByType(1071011));
		Assert::IsTrue(pSet->GetObjByID(64) == pSet->GetObjByType(1071020));
		Assert::IsNull(pSet->GetObjByID(3));
		Assert::IsTrue(pSet->IsValidID(1));
		Assert::IsFalse(pSet->IsValidID(3));
		Assert::IsFalse(pSet->IsValidTypeIDEx(0));
		Assert::IsTrue(pSet->IsValidTypeIDEx(64));
		Assert::IsFalse(pSet->IsValidTypeIDEx(65));
		Assert::IsFalse(pSet->IsValidTypeIDEx(-1));
		pSet->Release();
	}

	TEST_METHOD(EudAuxLookupByTypeAndStar)
	{
		static int rows[2][48] = { { 5, 1071000, 3, 2, 10, 20, 30, 40, 50 }, { 6, 1071000, 4, 2, 11, 21, 31, 41, 51 } };
		CItemsFakeSet set(rows, 2, 9);
		CItemsFakeDb db(&set);
		CEudAuxRbnRqrDataSet* pSet = CEudAuxRbnRqrDataSet::CreateNew();
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_eudemon_auxrbn_rqr", db.m_szSQL);
		CEudAuxRbnRqrData* pData = pSet->GetObjByType(1071000, 4);
		Assert::IsNotNull(pData);
		Assert::AreEqual((DWORD)6, pData->GetID());
		Assert::AreEqual(51, pData->GetInt(EUDAUXRBNRQRDATA_AUX5_EMONEY));
		Assert::IsNull(pSet->GetObjByType(1071000, 5));
		Assert::IsNull(pSet->GetObjByType(1071010, 3));
		pSet->Release();

		CItemsFakeDb dbEmpty(NULL);
		CEudAuxRbnRqrDataSet* pEmpty = CEudAuxRbnRqrDataSet::CreateNew();
		Assert::IsTrue(pEmpty->Create(&dbEmpty));
		Assert::IsNull(pEmpty->GetObjByType(0, 0));
		pEmpty->Release();
	}
};
