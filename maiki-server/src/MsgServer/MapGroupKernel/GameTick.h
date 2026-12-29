#if !defined(MK_GAMETICK_H__INCLUDED_)
#define MK_GAMETICK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <deque>

class CUser;
class CGameTick
{
public:
	CGameTick()								{}	void Release() { delete this; }
public:
	bool	Create			(CUser* pUser, DWORD dwData);
	void	Reset			();
	void	SendTick		();
	void	OnTimer			();
	void	ProcessTick		(DWORD dwClientStamp);
protected:
	void	Punish			(int nType);

protected:
	CUser*				m_pUser;
	DWORD				m_dwPart2;
	std::deque<DWORD>	m_setTick;
	DWORD				m_dwLastSend;
	DWORD				m_dwLastStamp;
	int					m_nPunish;
};

#endif
