#if !defined(BEAUTYMANAGER_H)
#define BEAUTYMANAGER_H

#include <windows.h>
#include <map>
#include "define.h"
#include "AllMsg.h"

bool	GetCirclePos(const POINT& posCenter, int nRadius, int index, int amount, POINT* pPos);

class CBeautyManager
{
public:
	CBeautyManager()			{}
	~CBeautyManager()			{}
	void	Release()			{ delete this; }

public:
	bool	CreateBeauty(const CMsgBeauty::MSG_Info* pInfo);

protected:
	std::map<OBJID, OBJID>	m_setBeauty;
};

extern CBeautyManager*	g_pBeautyManager;

#endif
