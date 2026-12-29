#if !defined(MK_SYNPOSTDISTRIBUTE_H)
#define MK_SYNPOSTDISTRIBUTE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>
#include <map>

struct SYNPOST_ENTRY
{
	OBJID	id;
	int		nRank;
	int		nValue;
	SYNPOST_ENTRY(OBJID idMember, int nRankSet, int nValueSet)	{ id = idMember; nRank = nRankSet; nValue = nValueSet; }
	bool	operator<(const SYNPOST_ENTRY& info) const		{ return nValue > info.nValue; }
};
struct SYNPOST_OFFICER
{
	OBJID	id;
	int		nRank;
	DWORD	dwEmployTime;
};
struct SYNPOST_ASSIGNED
{
	int		nRank;
	int		nSub;
	int		nValue;
};

class CSyndicate;
class CSynPostDistribute
{
public:
	CSynPostDistribute();
	virtual ~CSynPostDistribute();
	static CSynPostDistribute*	CreateNew()		{ return new CSynPostDistribute; }
	void	Release()								{ delete this; }

public:
	bool	Create			(CSyndicate* pSyn);
	bool	AddMember		(OBJID id, OBJID idAssistant, OBJID idMaster, int nRank, int nExploit, int nMoney, int nTrain, int nTotem,
							 int nFlower, int nFlowerW, DWORD dwEmployTime, BYTE ucSex, int nEmoney);
	bool	Distribute		();
	int		PreviewPost		(OBJID idUser, int nExploit, int nMoney, int nTrain, int nTotem, int nEmoney);

protected:
	typedef std::vector<SYNPOST_ENTRY>		SORT_SET;
	void	Clear			();
	bool	IsAssistant		(OBJID id);
	bool	IsAssigned		(OBJID id);
	bool	AssignFromList	(SORT_SET& setSort, CSyndicate* pSyn, int nMax, int nRank, int nSub);
	void	SetAssigned		(OBJID id, int nRank, int nSub, int nValue);
	int		GetAssignedRank	(OBJID id);
	void	CheckOfficerTerm();
	void	TrimViceLeaders	(CSyndicate* pSyn, int nKeep);
	bool	RepairAssistants(CSyndicate* pSyn);

protected:
	CSyndicate*		m_pSyn;
	SORT_SET		m_setTotal;
	SORT_SET		m_setMoney;
	SORT_SET		m_setTrain;
	SORT_SET		m_setExploit;
	SORT_SET		m_setTotem;
	SORT_SET		m_setFlower;
	SORT_SET		m_setFlowerW;
	SORT_SET		m_setEmoney;
	SORT_SET		m_setViceLeader;
	typedef std::map<OBJID, OBJID>				ASSISTANT_SET;
	typedef std::map<OBJID, SYNPOST_ASSIGNED>	ASSIGNED_SET;
	ASSISTANT_SET	m_setAssistant;
	ASSIGNED_SET	m_setAssigned;
	std::vector<SYNPOST_OFFICER>	m_setOfficer;
	std::vector<OBJID>				m_setContributor;
};

#endif
