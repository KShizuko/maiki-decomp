#if !defined(MK_BEAUTYBEASTMANAGER_H)
#define MK_BEAUTYBEASTMANAGER_H
struct BEAUTY_INFO;
#if _MSC_VER > 1000
#pragma once
#endif
class IRole;
#pragma warning(disable:4786)
#include "define.h"
#include <map>
#include <vector>
class CBeautyBeast
{
public:
	void	SetLeaderID(OBJID idLeader)		{ CHECK(m_pInfo); m_idLeader = idLeader; }	OBJID	GetLeaderID()	{ return m_idLeader; }	void	AddMonster(OBJID idMonster);	void	OnMonsterDie(IRole* pKiller, OBJID idMonster);
	CBeautyBeast();
	~CBeautyBeast();
	virtual void	Release()		{ delete this; }
	BEAUTY_INFO*	QueryInfo()		{ CHECKF(m_pInfo); return m_pInfo; }

protected:
	OBJID				m_idLeader;
	std::vector<OBJID>	m_setMonster;
	BEAUTY_INFO*		m_pInfo;
	bool				m_bGenOK;
};

class CBeautyBeastManager
{
public:
	CBeautyBeastManager();
	~CBeautyBeastManager();
	virtual void	Release()		{ delete this; }	CBeautyBeast*	QueryBeauty(OBJID id);	void	DelBeauty(OBJID id);

protected:
	OBJID			m_idMkNext;
	typedef std::map<OBJID, CBeautyBeast*>	BEAUTY_SET;
	BEAUTY_SET		m_setBeauty;
};

struct BEAUTY_INFO
{
	OBJID	idBeauty;
	OBJID	idMap;
	USHORT	usPosX;
	USHORT	usPosY;
	OBJID	idAction;
	DWORD	dwInterval;
	int		nLeaderType;
	int		nTypeAmount;
	struct { DWORD dwType; int nAmount; }	setType[1];
};

#endif
