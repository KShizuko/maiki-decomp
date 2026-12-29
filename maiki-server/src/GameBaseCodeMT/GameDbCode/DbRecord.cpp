#include <string.h>
#include <stddef.h>
#include "common.h"
#include "DbCommon/DbCommon.h"
#include "Svar.h"
#include "DbFieldDef.h"
#include "DbRecord.h"

int	g_nDbRecords = 0;

#define	UPDATE_BYTE(r, i)		((r)->updateFlags[(i)/8])
#define	UPDATE_BIT(i)			(1 << (7 - (i)%8))

DbRecord* CreateRecord(const char* table, MYSQL_ROW row, MYSQL_FIELD* field, int nFields, DbFieldDef* def)
{
	bool bNewDef = (def == NULL);
	if(!def)
		def = CreateFieldDef(table, field, nFields);
	if(!def || def->numFields <= 0)
		return NULL;
	CHECKF(nFields == def->numFields);

	int recLength = def->field[def->numFields-1].offset + def->field[def->numFields-1].length;
	DbRecord* r = (DbRecord*)DbCalloc(1, (nFields+7)/8 + recLength + sizeof(DbRecord));
	if(!r)
	{
		if(bNewDef)
			DestroyFieldDef(def);
		return NULL;
	}

	r->table		= Svar_GetString(table);
	r->keyIndex		= INVALID_KEY_IDX;
	r->bOwnDef		= bNewDef;
	r->data			= (char*)r + sizeof(DbRecord);
	r->updateFlags	= (BYTE*)r->data + recLength;
	r->numFields	= def->numFields;
	r->fieldDef		= def;
	r->recLength	= recLength;

	int pos = 0;
	for(int i = 0; i < r->numFields; i++)
	{
		char* dst = r->data + pos;
		int len = 0;
		switch(field[i].type)
		{
		case FIELD_TYPE_VAR_STRING:
		case FIELD_TYPE_STRING:
			len = (int)(field[i].length + 4) & ~3;
			CHECKF(def->field[i].type == DB_TYPE_STRING);
			CHECKF(def->field[i].length == len);
			if(len > 0 && row[i])
				strncpy(dst, row[i], len-1);
			break;
		case FIELD_TYPE_TINY:
		case FIELD_TYPE_SHORT:
		case FIELD_TYPE_LONG:
			len = 4;
			CHECKF(def->field[i].type == DB_TYPE_INT);
			CHECKF(def->field[i].length == len);
			if(row[i])
				*(int*)dst = atoi(row[i]);
			break;
		case FIELD_TYPE_LONGLONG:
			len = 8;
			CHECKF(def->field[i].type == DB_TYPE_INT64);
			CHECKF(def->field[i].length == len);
			if(row[i])
				*(__int64*)dst = _atoi64(row[i]);
			break;
		default:
			ASSERT(!"Not support!");
			break;
		}

		if(r->keyIndex == INVALID_KEY_IDX && (def->field[i].flags & DB_FLAG_KEY))
			r->keyIndex	= i;
		pos += len;
	}

	if(!bNewDef)
		def->ref++;
	g_nDbRecords++;
	return r;
}

DbRecord* CreateEmptyRecord(const char* table, MYSQL_FIELD* field, int nFields, DbFieldDef* def)
{
	bool bNewDef = (def == NULL);
	if(!def)
		def = CreateFieldDef(table, field, nFields);
	if(!def || def->numFields <= 0)
		return NULL;
	CHECKF(nFields == def->numFields);

	int recLength = def->field[def->numFields-1].offset + def->field[def->numFields-1].length;
	DbRecord* r = (DbRecord*)DbCalloc(1, (nFields+7)/8 + recLength + sizeof(DbRecord));
	if(!r)
	{
		if(bNewDef)
			DestroyFieldDef(def);
		return NULL;
	}

	r->table		= Svar_GetString(table);
	r->keyIndex		= INVALID_KEY_IDX;
	r->numFields	= nFields;
	r->bOwnDef		= bNewDef;
	r->fieldDef		= def;
	if(!bNewDef)
		def->ref++;
	r->data			= (char*)r + sizeof(DbRecord);
	r->updateFlags	= (BYTE*)r->data + recLength;
	r->recLength	= recLength;

	int pos = 0;
	for(int i = 0; i < r->numFields; i++)
	{
		char* dst = r->data + pos;
		int len = 0;
		switch(field[i].type)
		{
		case FIELD_TYPE_VAR_STRING:
		case FIELD_TYPE_STRING:
			len = (int)(field[i].length + 4) & ~3;
			CHECKF(def->field[i].type == DB_TYPE_STRING);
			CHECKF(def->field[i].length == len);
			if(len > 0 && field[i].def)
				strncpy(dst, field[i].def, len-1);
			break;
		case FIELD_TYPE_TINY:
		case FIELD_TYPE_SHORT:
		case FIELD_TYPE_LONG:
			len = 4;
			CHECKF(def->field[i].type == DB_TYPE_INT);
			CHECKF(def->field[i].length == len);
			if(field[i].def)
				*(int*)dst = atoi(field[i].def);
			break;
		case FIELD_TYPE_LONGLONG:
			len = 8;
			CHECKF(def->field[i].type == DB_TYPE_INT64);
			CHECKF(def->field[i].length == len);
			if(field[i].def)
				*(__int64*)dst = _atoi64(field[i].def);
			break;
		default:
			ASSERT(!"Not support!");
			break;
		}

		if(r->keyIndex == INVALID_KEY_IDX && (def->field[i].flags & DB_FLAG_KEY))
			r->keyIndex	= i;
		pos += len;
	}

	g_nDbRecords++;
	return r;
}

DbRecord* CloneRecord(DbRecord* rec, int idNewKey)
{
	CHECKF(rec && rec->numFields > 0 && rec->recLength > 0);

	int nFlagSize = (rec->numFields+7)/8;
	DbRecord* r = (DbRecord*)DbCalloc(1, rec->recLength + nFlagSize + sizeof(DbRecord));
	if(!r)
		return NULL;

	r->table		= Svar_GetString(rec->table);
	r->numFields	= rec->numFields;
	r->keyIndex		= rec->keyIndex;
	r->data			= (char*)r + sizeof(DbRecord);
	r->recLength	= rec->recLength;
	r->updateFlags	= (BYTE*)r->data + r->recLength;
	memcpy(r->data, rec->data, r->recLength + nFlagSize);
	r->bOwnDef		= rec->bOwnDef;
	if(rec->bOwnDef)
	{
		int nDefSize = rec->numFields*sizeof(DbField) + offsetof(DbFieldDef, field);
		DbFieldDef* def = (DbFieldDef*)DbCalloc(1, nDefSize);
		if(!def)
		{
			LOGERROR("Alloc field def failed.");
			FreeRecord(r);
			return NULL;
		}
		memcpy(def, rec->fieldDef, nDefSize);
		r->fieldDef	= def;
	}
	else
	{
		r->fieldDef	= rec->fieldDef;
		rec->fieldDef->ref++;
	}

	if(idNewKey != -1)
		*(int*)(r->data + r->fieldDef->field[r->keyIndex].offset) = idNewKey;

	g_nDbRecords++;
	return r;
}

void FreeRecord(DbRecord* r)
{
	if(!r)
		return;
	if(r->bOwnDef && r->fieldDef)
		DestroyFieldDef(r->fieldDef);
	else
	{
		r->fieldDef->ref--;
		ASSERT(r->fieldDef->ref >= 0);
	}
	free(r);
	g_nDbRecords--;
}

int RecGetInt(DbRecord* r, int idx)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return 0;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_INT)
	{
		LOGERROR("GetInt invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return 0;
	}
	return *(int*)(r->data + r->fieldDef->field[idx].offset);
}

void RecSetInt(DbRecord* r, int idx, int nData)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_INT)
	{
		LOGERROR("SetInt invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return;
	}
	*(int*)(r->data + r->fieldDef->field[idx].offset) = nData;
	UPDATE_BYTE(r, idx) |= UPDATE_BIT(idx);
}

__int64 RecGetInt64(DbRecord* r, int idx)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return 0;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_INT64)
	{
		LOGERROR("GetInt64 invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return 0;
	}
	return *(__int64*)(r->data + r->fieldDef->field[idx].offset);
}

void RecSetInt64(DbRecord* r, int idx, __int64 nData)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_INT64)
	{
		LOGERROR("SetInt64 invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return;
	}
	*(__int64*)(r->data + r->fieldDef->field[idx].offset) = nData;
	UPDATE_BYTE(r, idx) |= UPDATE_BIT(idx);
}

void RecSetStr(DbRecord* r, int idx, const char* szData, int len)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_STRING)
	{
		LOGERROR("SetStr invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return;
	}
	CHECK(len <= r->fieldDef->field[idx].length);
	char* dst = r->data + r->fieldDef->field[idx].offset;
	strncpy(dst, szData, len);
	dst[r->fieldDef->field[idx].length - 1] = 0;
	UPDATE_BYTE(r, idx) |= UPDATE_BIT(idx);
}

char* RecGetStr(DbRecord* r, int idx)
{
	if(idx < 0 || idx >= r->numFields)
	{
		LOGERROR("Invalid index[%d] in table [%s].", idx, r->table);
		return NULL;
	}
	int type = r->fieldDef->field[idx].type;
	if(type != DB_TYPE_STRING)
	{
		LOGERROR("GetStr invalid type in table [%s] index[%d] type[%d].", r->table, idx, type);
		return NULL;
	}
	return r->data + r->fieldDef->field[idx].offset;
}

void RecSetIntByName(DbRecord* r, const char* field, int nData)
{
	int i;
	CHECK(field && field[0]);
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return; }
	CHECK(r->fieldDef->field[i].type == DB_TYPE_INT);
	*(int*)(r->data + r->fieldDef->field[i].offset) = nData;
	UPDATE_BYTE(r, i) |= UPDATE_BIT(i);
}

void RecSetStrByName(DbRecord* r, const char* field, const char* szData, int len)
{
	CHECK(field && field[0]);
	int i;
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return; }
	int length = r->fieldDef->field[i].length;
	CHECK(r->fieldDef->field[i].type == DB_TYPE_STRING);
	CHECK(len <= length);
	char* dst = r->data + r->fieldDef->field[i].offset;
	strncpy(dst, szData, len);
	dst[r->fieldDef->field[i].length - 1] = 0;
	UPDATE_BYTE(r, i) |= UPDATE_BIT(i);
}

int RecGetIntByName(DbRecord* r, const char* field)
{
	CHECKF(field && field[0]);
	int i;
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return 0; }
	return *(int*)(r->data + r->fieldDef->field[i].offset);
}

char* RecGetStrByName(DbRecord* r, const char* field)
{
	CHECKF(field && field[0]);
	int i;
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return NULL; }
	return r->data + r->fieldDef->field[i].offset;
}

__int64 RecGetInt64ByName(DbRecord* r, const char* field)
{
	CHECKF(field && field[0]);
	int i;
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return 0; }
	return *(__int64*)(r->data + r->fieldDef->field[i].offset);
}

void RecSetInt64ByName(DbRecord* r, const char* field, __int64 nData)
{
	int i;
	CHECK(field && field[0]);
	for(i = 0; i < r->numFields; i++)
		if(_stricmp(r->fieldDef->field[i].name, field) == 0)
			break;
	if(i >= r->numFields)
		{ LOGERROR("Invalid field[%s] in table [%s].", field, r->table); return; }
	CHECK(r->fieldDef->field[i].type == DB_TYPE_INT64);
	*(__int64*)(r->data + r->fieldDef->field[i].offset) = nData;
	UPDATE_BYTE(r, i) |= UPDATE_BIT(i);
}

void RecClearUpdateFlags(DbRecord* r)
{
	if(r)
		memset(r->updateFlags, 0, (r->numFields+7)/8);
}

int RecGetKeyIndex(DbRecord* r)
{
	return r->keyIndex;
}

static int	OpLength	(const char* name, const char* value);

bool RecBuildUpdateSQL(DbRecord* r, char* szSQL, int nBufLen)
{
	CHECKF(r->keyIndex != INVALID_KEY_IDX);
	CHECKF(r->table != NULL);
	CHECKF(szSQL && nBufLen > 1024);

	int i;
	for(i = 0; i < r->numFields; i++)
		if(UPDATE_BYTE(r, i) & UPDATE_BIT(i))
			break;
	if(i == r->numFields)
		return false;

	memset(szSQL, 0, nBufLen);
	char szKey[128];
	SafeCopy(szKey, r->fieldDef->field[r->keyIndex].name, sizeof(szKey));
	sprintf(szSQL, "UPDATE %s SET ", r->table);
	int nSqlLen = strlen(szSQL);

	char szOp[OP_MAX_LEN];
	for(i = 0; i < r->numFields; i++)
	{
		if(!(UPDATE_BYTE(r, i) & UPDATE_BIT(i)))
			continue;
		szOp[0] = 0;
		DbField* f = &r->fieldDef->field[i];
		switch(f->type)
		{
		case DB_TYPE_STRING:
			{
				const char* s = RecGetStr(r, i);
				int nLen = OpLength(f->name, s);
				CHECKF(nLen < OP_MAX_LEN-1);
				if(s)
					{ sprintf(szOp, "%s='%s'", f->name, s); szOp[OP_MAX_LEN-1] = 0; }
			}
			break;
		case DB_TYPE_INT64:	if(f->flags & DB_FLAG_UNSIGNED) sprintf(szOp, "%s=%I64u", f->name, RecGetInt64(r, i)); else sprintf(szOp, "%s=%I64d", f->name, RecGetInt64(r, i));	break;
		case DB_TYPE_INT:	if(f->flags & DB_FLAG_UNSIGNED) sprintf(szOp, "%s=%u", f->name, RecGetInt(r, i)); else sprintf(szOp, "%s=%d", f->name, RecGetInt(r, i));	break;
		default:
			ASSERT(!"not support");
			return false;
		}
		if(szOp[0])
		{
			nSqlLen += strlen(szOp) + 1;
			CHECKF(nSqlLen < nBufLen);
			strcat(szSQL, szOp);
			strcat(szSQL, ",");
		}
	}

	int last = strlen(szSQL) - 1;
	CHECKF(last > 0 && last < 2048);
	szSQL[last] = ' ';

	char szWhere[256];
	if(r->fieldDef->field[r->keyIndex].type == DB_TYPE_INT)
		sprintf(szWhere, "WHERE %s = %u LIMIT 1", szKey, RecGetInt(r, r->keyIndex));
	else
		sprintf(szWhere, "WHERE %s = '%s' LIMIT 1", szKey, RecGetStr(r, r->keyIndex));
	strcat(szSQL, szWhere);
	nSqlLen += strlen(szWhere);
	CHECKF(nSqlLen < nBufLen);
	return true;
}
static int OpLength(const char* name, const char* value)
{
	return (value ? strlen(value) : 0) + (name ? strlen(name) : 0) + 3;
}
bool RecBuildInsertSQL(DbRecord* r, char* szSQL, int nBufLen)
{
	CHECKF(r->keyIndex != INVALID_KEY_IDX);
	CHECKF(r->table != NULL);
	CHECKF(szSQL && nBufLen > 1024);

	memset(szSQL, 0, nBufLen);
	sprintf(szSQL, "INSERT %s SET ", r->table);
	int nSqlLen = strlen(szSQL);

	char szOp[OP_MAX_LEN];
	for(int i = 0; i < r->numFields; i++)
	{
		szOp[0] = 0;
		DbField* f = &r->fieldDef->field[i];
		switch(f->type)
		{
		case DB_TYPE_STRING:
			{
				const char* s = RecGetStr(r, i);
				int len = OpLength(f->name, s);
				CHECKF(len < OP_MAX_LEN-1);
				if(s && s[0])
					{ sprintf(szOp, "%s='%s'", f->name, s); szOp[OP_MAX_LEN-1] = 0; }
			}
			break;
		case DB_TYPE_INT64:	if(f->flags & DB_FLAG_UNSIGNED) sprintf(szOp, "%s=%I64u", f->name, RecGetInt64(r, i)); else sprintf(szOp, "%s=%I64d", f->name, RecGetInt64(r, i));	break;
		case DB_TYPE_INT:	if(f->flags & DB_FLAG_UNSIGNED) sprintf(szOp, "%s=%u", f->name, RecGetInt(r, i)); else sprintf(szOp, "%s=%d", f->name, RecGetInt(r, i));	break;
		default:
			ASSERT(!"not support");
			return false;
		}
		if(szOp[0])
		{
			nSqlLen += strlen(szOp) + 1;
			CHECKF(nSqlLen < nBufLen);
			strcat(szSQL, szOp);
			strcat(szSQL, ",");
		}
	}

	int last = strlen(szSQL) - 1;
	CHECKF(last > 0 && last < 2048);
	szSQL[last] = ' ';
	CHECKF(nSqlLen < nBufLen);
	return true;
}

bool RecBuildDeleteSQL(DbRecord* r, char* szSQL, int nBufLen)
{
	CHECKF(r->keyIndex != INVALID_KEY_IDX);
	CHECKF(r->table != NULL);
	CHECKF(szSQL && nBufLen > 1024);

	memset(szSQL, 0, nBufLen);
	char szKey[128];
	strcpy(szKey, r->fieldDef->field[r->keyIndex].name);
	sprintf(szSQL, "DELETE FROM %s", r->table);
	char szWhere[256];
	if(r->fieldDef->field[r->keyIndex].type == DB_TYPE_INT)
		sprintf(szWhere, " WHERE %s = %u", szKey, RecGetInt(r, r->keyIndex));
	else
		sprintf(szWhere, " WHERE %s = '%s'", szKey, RecGetStr(r, r->keyIndex));
	strcat(szSQL, szWhere);
	return true;
}

#ifdef	MK_NPCSERVER
bool RecPackRecord(DbRecord* r, char* buf, int nBufLen, int* pLen)
{
	return false;
}

bool RecPackRecordEx(DbRecord* r, char* buf, int nBufLen, int* pLen, bool bFlag)
{
	return false;
}
#endif
