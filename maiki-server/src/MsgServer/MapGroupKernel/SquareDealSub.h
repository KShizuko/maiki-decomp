#if !defined(MK_SQUAREDEALSUB_H)
#define MK_SQUAREDEALSUB_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"

class CUser;
class CSquareDealSub
{
public:
	CSquareDealSub();
	virtual ~CSquareDealSub();
	void	Release()		{ delete this; }
	bool	Create();

public:
	void	StopTrade(CUser* pUser);
};

#endif
