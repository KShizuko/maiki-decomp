#ifndef _NETCMD_H
#define _NETCMD_H

#include "BaseFunc.h"

class CNetCmd  
{
private:
	enum
	{
		_ID_BEGIN						= 1500000,
		_ID_SYN_DONATE					= _ID_BEGIN + 1,
		_ID_SYN_DEMISE					= _ID_BEGIN + 2,
		_ID_SYN_UNAPPOINT				= _ID_BEGIN + 3,
		_ID_SYN_CREATE_SUBSYN			= _ID_BEGIN + 4,
		_ID_SYN_UPDATE_SUBSYN_LEADER	= _ID_BEGIN + 5,
		_ID_SYN_ANTAGONIZE				= _ID_BEGIN + 6,
		_ID_SYN_UNANTAGONIZE			= _ID_BEGIN + 7,
		_ID_SYN_ALLY					= _ID_BEGIN + 8,
		_ID_SYN_UNALLY					= _ID_BEGIN + 9,
		_ID_SYN_FIRE_MEMBER				= _ID_BEGIN + 10,
		_ID_SYN_MOVE_MEMBER				= _ID_BEGIN + 11,
		_ID_SYN_BUY_EMBLEM				= _ID_BEGIN + 12,
	};
private:
	static void SendCmd(int nIndex, const char* fmt, ...);

public:
	static BOOL SynBuyEmblem(DWORD dwIndex);
};

#endif
