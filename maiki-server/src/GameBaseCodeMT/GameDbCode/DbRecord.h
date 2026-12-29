#ifndef	DBRECORD_H
#define	DBRECORD_H

#include <windows.h>
#include "mysql.h"
#include "DbFieldDef.h"

const int	INVALID_KEY_IDX		= -1;
const int	OP_MAX_LEN			= 0x200;

struct DbRecord
{
	const char*	table;
	DbFieldDef*	fieldDef;
	bool		bOwnDef;
	int			numFields;
	int			keyIndex;
	char*		data;
	int			recLength;
	BYTE*		updateFlags;
};

extern int	g_nDbRecords;

DbRecord*	CreateRecord		(const char* table, MYSQL_ROW row, MYSQL_FIELD* field, int nFields, DbFieldDef* def);
DbRecord*	CreateEmptyRecord	(const char* table, MYSQL_FIELD* field, int nFields, DbFieldDef* def);
DbRecord*	CloneRecord			(DbRecord* rec, int idNewKey);
void		FreeRecord			(DbRecord* r);

int			RecGetInt			(DbRecord* r, int idx);
void		RecSetInt			(DbRecord* r, int idx, int nData);
__int64		RecGetInt64			(DbRecord* r, int idx);
void		RecSetInt64			(DbRecord* r, int idx, __int64 nData);
void		RecSetStr			(DbRecord* r, int idx, const char* szData, int len);
char*		RecGetStr			(DbRecord* r, int idx);

void		RecSetIntByName		(DbRecord* r, const char* field, int nData);
void		RecSetStrByName		(DbRecord* r, const char* field, const char* szData, int len);
int			RecGetIntByName		(DbRecord* r, const char* field);
char*		RecGetStrByName		(DbRecord* r, const char* field);
__int64		RecGetInt64ByName	(DbRecord* r, const char* field);
void		RecSetInt64ByName	(DbRecord* r, const char* field, __int64 nData);

void		RecClearUpdateFlags	(DbRecord* r);
int			RecGetKeyIndex		(DbRecord* r);

bool		RecBuildUpdateSQL	(DbRecord* r, char* szSQL, int nBufLen);
bool		RecBuildInsertSQL	(DbRecord* r, char* szSQL, int nBufLen);
bool		RecBuildDeleteSQL	(DbRecord* r, char* szSQL, int nBufLen);

#ifdef	MK_NPCSERVER
bool		RecPackRecord		(DbRecord* r, char* buf, int nBufLen, int* pLen);
bool		RecPackRecordEx		(DbRecord* r, char* buf, int nBufLen, int* pLen, bool bFlag);
#endif

#endif
