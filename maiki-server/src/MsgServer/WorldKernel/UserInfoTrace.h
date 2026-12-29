#if !defined(USERINFOTRACE_H_HEADFILE)
#define USERINFOTRACE_H_HEADFILE

#pragma warning(disable:4786)
#include "define.h"
#include <map>
using namespace std;

struct USERTRACE_INFO
{
	OBJID		idAccount;
	USHORT		usTimes;
	USHORT		usState;
};

class CUserInfoTrace
{
public:
	~CUserInfoTrace();
	void	FeeBegin	(OBJID idAccount);
	void	FeeEnd		(OBJID idAccount);
	void	FeeOffline	(OBJID idAccount);
	void	KickOut		(OBJID idAccount);

protected:
	typedef	map<OBJID, USERTRACE_INFO>	TRACE_SET;
	TRACE_SET	m_setTrace;
};

extern CUserInfoTrace*	g_pUserTrace;
inline CUserInfoTrace*	UserTrace()		{ CHECKF(g_pUserTrace); return g_pUserTrace; }

#endif
