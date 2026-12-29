#ifndef	DBFIELDDEF_H
#define	DBFIELDDEF_H

#include <windows.h>
#include "mysql.h"

enum { DB_TYPE_INT = 0, DB_TYPE_INT64 = 1, DB_TYPE_STRING = 2 };
enum { DB_FLAG_KEY = 1, DB_FLAG_UNSIGNED = 2 };

struct DbField
{
	const char*	name;
	int			unk04;
	int			offset;
	int			length;
	int			type;
	DWORD		flags;
};

struct DbFieldDef
{
	int			ref;
	int			numFields;
	DbField		field[1];
};

DbFieldDef*	FindFieldDef	(const char* szTable);
void		AddFieldDef		(const char* szTable, DbFieldDef* def);
DbFieldDef*	CreateFieldDef	(const char* szTable, MYSQL_FIELD* fields, int nFields);
void		DestroyFieldDef	(DbFieldDef* def);

#endif
