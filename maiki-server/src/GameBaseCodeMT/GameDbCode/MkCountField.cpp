#include <windows.h>
#include <string.h>
#include <ctype.h>
#include "MkCountField.h"

static bool IsCountItem(const char* pItem)
{
	while(*pItem && isspace((unsigned char)*pItem))
		pItem++;
	if(_strnicmp(pItem, "COUNT", 5) != 0)
		return false;
	pItem += 5;
	while(*pItem && isspace((unsigned char)*pItem))
		pItem++;
	return *pItem == '(';
}

static void SetItemType(MYSQL_FIELD* pFields, int nFields, int nItem, const char* pItem)
{
	if(nItem < 0 || nItem >= nFields)
		return;
	MYSQL_FIELD* f = &pFields[nItem];
	if(f->type != MYSQL_TYPE_LONGLONG)
		return;
	if(f->org_table && f->org_table[0])
		return;
	if(IsCountItem(pItem))
		f->type = MYSQL_TYPE_LONG;
}

void MkCountFieldsAsLong(MYSQL_FIELD* pFields, int nFields, const char* szSQL)
{
	if(!pFields || nFields <= 0 || !szSQL)
		return;
	const char* p = szSQL;
	while(*p && isspace((unsigned char)*p))
		p++;
	if(_strnicmp(p, "SELECT", 6) != 0 || !(isspace((unsigned char)p[6])))
		return;
	p += 6;

	int			nItem		= 0;
	const char*	pItem		= p;
	int			nDepth		= 0;
	char		cQuote		= 0;
	for(; *p; p++)
	{
		char c = *p;
		if(cQuote)
		{
			if(c == cQuote)
				cQuote = 0;
			continue;
		}
		if(c == '\'' || c == '"' || c == '`')
			cQuote = c;
		else if(c == '(')
			nDepth++;
		else if(c == ')')
			nDepth--;
		else if(nDepth == 0 && c == ',')
		{
			SetItemType(pFields, nFields, nItem, pItem);
			nItem++;
			pItem = p + 1;
		}
		else if(nDepth == 0 && isspace((unsigned char)p[-1]) && _strnicmp(p, "FROM", 4) == 0
				&& (p[4] == 0 || isspace((unsigned char)p[4])))
			break;
	}
	SetItemType(pFields, nFields, nItem, pItem);
}
