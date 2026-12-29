#include "CppUnitTest.h"
#include <windows.h>
#include <string.h>
#include "GameDbCode\MkCountField.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
MYSQL_FIELD MkField(enum_field_types type, const char* szOrgTable)
{
	MYSQL_FIELD f;
	memset(&f, 0, sizeof(f));
	f.type		= type;
	f.org_table	= (char*)szOrgTable;
	return f;
}
}

TEST_CLASS(MkCountFieldTests)
{
public:
	TEST_METHOD(CountAloneBecomesLong)
	{
		MYSQL_FIELD f[1] = { MkField(MYSQL_TYPE_LONGLONG, "") };
		MkCountFieldsAsLong(f, 1, "SELECT COUNT(*) FROM cq_synattr as s LEFT JOIN cq_user AS u ON u.id=s.id WHERE s.syn_id=1 && u.id IS NOT NULL");
		Assert::AreEqual((int)MYSQL_TYPE_LONG, (int)f[0].type);
	}
	TEST_METHOD(CountAliasedBecomesLong)
	{
		MYSQL_FIELD f[1] = { MkField(MYSQL_TYPE_LONGLONG, NULL) };
		MkCountFieldsAsLong(f, 1, "SELECT COUNT(*) AS amount  FROM cq_user WHERE account_id = 7");
		Assert::AreEqual((int)MYSQL_TYPE_LONG, (int)f[0].type);
	}
	TEST_METHOD(LowerCaseCountBecomesLong)
	{
		MYSQL_FIELD f[1] = { MkField(MYSQL_TYPE_LONGLONG, "") };
		MkCountFieldsAsLong(f, 1, "SELECT count(*) FROM cq_user WHERE name = 'a'");
		Assert::AreEqual((int)MYSQL_TYPE_LONG, (int)f[0].type);
	}
	TEST_METHOD(CastSumStaysLongLong)
	{
		MYSQL_FIELD f[1] = { MkField(MYSQL_TYPE_LONGLONG, "") };
		MkCountFieldsAsLong(f, 1, "SELECT CAST(SUM(emoney) AS SIGNED) FROM cq_user");
		Assert::AreEqual((int)MYSQL_TYPE_LONGLONG, (int)f[0].type);
	}
	TEST_METHOD(TableBigintStaysLongLong)
	{
		MYSQL_FIELD f[3] = { MkField(MYSQL_TYPE_LONG, "cq_syndicate"), MkField(MYSQL_TYPE_VAR_STRING, "cq_syndicate"), MkField(MYSQL_TYPE_LONGLONG, "cq_syndicate") };
		MkCountFieldsAsLong(f, 3, "SELECT * FROM cq_syndicate");
		Assert::AreEqual((int)MYSQL_TYPE_LONGLONG, (int)f[2].type);
		Assert::AreEqual((int)MYSQL_TYPE_LONG, (int)f[0].type);
	}
	TEST_METHOD(OnlyTheCountItemOfSeveral)
	{
		MYSQL_FIELD f[3] = { MkField(MYSQL_TYPE_LONGLONG, ""), MkField(MYSQL_TYPE_LONGLONG, ""), MkField(MYSQL_TYPE_LONGLONG, "") };
		MkCountFieldsAsLong(f, 3, "SELECT IFNULL(a, 'x,y'), COUNT(id), CAST(SUM(b) AS SIGNED) FROM t GROUP BY a");
		Assert::AreEqual((int)MYSQL_TYPE_LONGLONG, (int)f[0].type);
		Assert::AreEqual((int)MYSQL_TYPE_LONG, (int)f[1].type);
		Assert::AreEqual((int)MYSQL_TYPE_LONGLONG, (int)f[2].type);
	}
	TEST_METHOD(NotASelectIsLeftAlone)
	{
		MYSQL_FIELD f[1] = { MkField(MYSQL_TYPE_LONGLONG, "") };
		MkCountFieldsAsLong(f, 1, "SHOW TABLES");
		MkCountFieldsAsLong(NULL, 1, "SELECT COUNT(*) FROM t");
		MkCountFieldsAsLong(f, 1, NULL);
		Assert::AreEqual((int)MYSQL_TYPE_LONGLONG, (int)f[0].type);
	}
};
