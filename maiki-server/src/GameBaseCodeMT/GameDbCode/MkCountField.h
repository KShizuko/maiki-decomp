#ifndef MK_COUNT_FIELD_H
#define MK_COUNT_FIELD_H

#include <mysql.h>

void	MkCountFieldsAsLong		(MYSQL_FIELD* pFields, int nFields, const char* szSQL);

#endif
