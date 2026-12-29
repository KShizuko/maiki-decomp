#include "define.h"
#include "windows.h"
#include "BaseFunc.h"
#include "logfile.h"
#include "UserInfoTrace.h"

CUserInfoTrace::~CUserInfoTrace()
{
	for(TRACE_SET::iterator it = m_setTrace.begin(); it != m_setTrace.end(); it++)
	{
		if(it->second.usState == 0)
			::MyLogSave("syslog/account", "account[%u] not send fee_end.", it->second.idAccount);
	}

	LOGMSG("Total %d account visit this server.", m_setTrace.size());
}

void CUserInfoTrace::FeeBegin(OBJID idAccount)
{
	TRACE_SET::iterator it = m_setTrace.find(idAccount);
	if(it != m_setTrace.end())
	{
		if(it->second.usState == 0)
		{
			it->second.usTimes++;
			::MyLogSave("syslog/account", "account[%u] send fee_begin duplicate.", idAccount);
		}
		else
		{
			it->second.usTimes	= 1;
			it->second.usState	= 0;
		}
	}
	else
	{
		USERTRACE_INFO	info;
		info.idAccount	= idAccount;
		info.usTimes	= 1;
		info.usState	= 0;
		m_setTrace.insert(TRACE_SET::value_type(idAccount, info));
	}
}

void CUserInfoTrace::FeeEnd(OBJID idAccount)
{
	TRACE_SET::iterator it = m_setTrace.find(idAccount);
	if(it == m_setTrace.end())
	{
		::MyLogSave("syslog/account", "account[%u] send fee_end only.", idAccount);
		USERTRACE_INFO	info;
		info.idAccount	= idAccount;
		info.usTimes	= 1;
		info.usState	= 1;
		m_setTrace.insert(TRACE_SET::value_type(idAccount, info));
		return;
	}

	if(it->second.usState == 1)
	{
		it->second.usTimes++;
		::MyLogSave("syslog/account", "account[%u] send fee_end === fee_end.", idAccount);
		return;
	}

	if(it->second.usState == 2)
		::MyLogSave("syslog/account", "account[%u] send fee_offline === fee_end.", idAccount);
	it->second.usTimes	= 1;
	it->second.usState	= 1;
}

void CUserInfoTrace::FeeOffline(OBJID idAccount)
{
	TRACE_SET::iterator it = m_setTrace.find(idAccount);
	if(it != m_setTrace.end())
	{
		it->second.usTimes	= 1;
		it->second.usState	= 2;
	}
	else
	{
		USERTRACE_INFO	info;
		info.idAccount	= idAccount;
		info.usTimes	= 1;
		info.usState	= 2;
		m_setTrace.insert(TRACE_SET::value_type(idAccount, info));
	}
}

void CUserInfoTrace::KickOut(OBJID idAccount)
{
	TRACE_SET::iterator it = m_setTrace.find(idAccount);
	if(it == m_setTrace.end())
		::MyLogSave("syslog/account", "account[%u] kickout but not found.", idAccount);
	else
		::MyLogSave("syslog/account", "account[%u] kickout recent state:%d times:%d.", idAccount, it->second.usState, it->second.usTimes);
}
