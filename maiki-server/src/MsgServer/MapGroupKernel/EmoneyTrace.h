#if !defined(MK_EMONEYTRACE_H)
#define MK_EMONEYTRACE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>

class CEmoneyTrace
{
public:
	CEmoneyTrace()		{ m_i64DelUserStart = 0; m_i64DelUserFinish = 0; m_i64Start = 0; m_i64Finish = 0; m_i64Changed = 0; }
	void	Release()	{ delete this; }

public:
	void	Startup				();
	void	Finish				();
	void	AddDelUserEmoney	(int nType, int nNumber);
	void	AddUserEmoney		(__int64 i64Data);

protected:
	void	LogResult			();
	__int64	SumUserEmoney		();
	__int64	SumDelUserEmoney	();

protected:
	__int64		m_i64DelUserStart;
	__int64		m_i64DelUserFinish;
	__int64		m_i64Start;
	__int64		m_i64Finish;
	__int64		m_i64Changed;
	typedef std::map<int, int>	MAP_EMONEY;
	MAP_EMONEY	m_setEmoney;
};

#endif
