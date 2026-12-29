#include <windows.h>
#include <stddef.h>
#include <vector>

#ifdef	NDEBUG
#define	protected	public
#include "Analyst.h"
#undef	protected

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(AnalystStatis) == 0x28, "");
static_assert(offsetof(AnalystStatis, nTimeTotal) == 0x04, "");
static_assert(offsetof(AnalystStatis, nTimeMax) == 0x08, "");
static_assert(offsetof(AnalystStatis, nSizeTotal) == 0x0C, "");
static_assert(offsetof(AnalystStatis, nSizeMax) == 0x10, "");
static_assert(offsetof(AnalystStatis, nTimeCount) == 0x18, "");
static_assert(offsetof(AnalystStatis, nSizeCount) == 0x1C, "");
static_assert(offsetof(AnalystStatis, pszName) == 0x24, "");
static_assert(sizeof(AnalystStatisTbl) == 0xA008, "");
static_assert(offsetof(AnalystStatisTbl, nCount) == 0x04, "");
static_assert(offsetof(AnalystStatisTbl, set) == 0x08, "");
static_assert(sizeof(AnalystStatis2) == 0x18, "");
static_assert(offsetof(AnalystStatis2, nTotal) == 0x04, "");
static_assert(offsetof(AnalystStatis2, nMax) == 0x08, "");
static_assert(offsetof(AnalystStatis2, nCount) == 0x0C, "");
static_assert(offsetof(AnalystStatis2, pszName) == 0x10, "");
static_assert(offsetof(AnalystStatis2, pNext) == 0x14, "");
static_assert(sizeof(AnalystStatis2Tbl) == 0x100C, "");
static_assert(offsetof(AnalystStatis2Tbl, setBucket) == 0x08, "");
static_assert(offsetof(AnalystStatis2Tbl, pSet) == 0x408, "");
static_assert(offsetof(AnalystStatis2Tbl, set) == 0x40C, "");
static_assert(sizeof(CAnalystTimer) == 0x0C, "");
static_assert(offsetof(CAnalystTimer, m_dwEnd) == 0x04, "");
static_assert(offsetof(CAnalystTimer, m_nType) == 0x08, "");
#endif
