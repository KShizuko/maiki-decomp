#include <string.h>
#include <map>
#include "common.h"
#include "DbCommon/DbCommon.h"
#include "Svar.h"
#include "DbFieldDef.h"

struct FIELDDEF_LESS
{
	bool operator()(const char* a, const char* b) const	{ return strcmp(a, b) < 0; }
};
typedef std::map<const char*, DbFieldDef*, FIELDDEF_LESS>	MAP_FIELDDEF;
static MAP_FIELDDEF	g_mapFieldDef;

DbFieldDef* FindFieldDef(const char* szTable)
{
	MAP_FIELDDEF::iterator it = g_mapFieldDef.find(szTable);
	if(it != g_mapFieldDef.end())
		return it->second;
	return NULL;
}

void AddFieldDef(const char* szTable, DbFieldDef* def)
{
	if(FindFieldDef(szTable))
		ASSERT(!"Dup create field def.");
	g_mapFieldDef.insert(MAP_FIELDDEF::value_type(szTable, def));
}

DbFieldDef* CreateFieldDef(const char* szTable, MYSQL_FIELD* fields, int nFields)
{
	if(nFields <= 0)
		return NULL;

	DbFieldDef* def = (DbFieldDef*)DbCalloc(1, offsetof(DbFieldDef, field) + nFields*sizeof(DbField));
	if(!def)
		return NULL;

	def->numFields	= nFields;
	int offset = 0;
	for(int i = 0; i < def->numFields; i++)
	{
		DbField* f = &def->field[i];
		f->name	= Svar_GetString(fields[i].name);
		switch(fields[i].type)
		{
		case FIELD_TYPE_TINY:
		case FIELD_TYPE_SHORT:
		case FIELD_TYPE_LONG:
			f->length	= 4;
			f->type		= DB_TYPE_INT;
			f->offset	= offset;
			break;
		case FIELD_TYPE_LONGLONG:
			f->length	= 8;
			f->type		= DB_TYPE_INT64;
			f->offset	= offset;
			break;
		case FIELD_TYPE_VAR_STRING:
		case FIELD_TYPE_STRING:
			f->type		= DB_TYPE_STRING;
			f->length	= (int)(fields[i].length + 4) & ~3;
			f->offset	= offset;
			break;
		default:
			LOGERROR("CreateFieldDef - not support type %s!", szTable);
			DestroyFieldDef(def);
			return NULL;
		}
		offset += f->length;

		if((fields[i].flags & PRI_KEY_FLAG) || (fields[i].flags & AUTO_INCREMENT_FLAG))
			f->flags |= DB_FLAG_KEY;
		if(fields[i].flags & UNSIGNED_FLAG)
			f->flags |= DB_FLAG_UNSIGNED;
	}

	def->ref	= 1;
	return def;
}

void DestroyFieldDef(DbFieldDef* def)
{
	free(def);
}
