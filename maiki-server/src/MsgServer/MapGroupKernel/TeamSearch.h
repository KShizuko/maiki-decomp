#if !defined(MK_TEAMSEARCH_H)
#define MK_TEAMSEARCH_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>

class CUser;
class CTeam;
template<class T> class IGameObjSet;
typedef	IGameObjSet<CTeam>		ITeamSet;

struct TEAMSEARCH_INFO
{
	OBJID	idLeader;
	DWORD	dwLev;
	int		nAmount;
	int		nSameMapAmount;
	BYTE	bAddExp;
	char	szName[_MAX_NAMESIZE];
};

class CTeamSearch
{
public:
	CTeamSearch();
	virtual ~CTeamSearch();

public:
	bool	Create(CUser* pUser);
	bool	SearchTeam(ITeamSet* pTeamSet);
	bool	SearchMember();
	bool	FillTeamInfo(CTeam* pTeam, TEAMSEARCH_INFO* pInfo);
	void	AddTeam(const TEAMSEARCH_INFO& info);
	void	SendTeamList(bool bUpdateMode);
	void	SendMemberList();

protected:
	bool	CanSearch(CUser* pUser);
	bool	IsTeamFit(CTeam* pTeam);
	void	Clear();
	void	AddMember(CUser* pMember);

protected:
	CUser*							m_pOwner;
	std::vector<TEAMSEARCH_INFO>	m_vecTeam;
	std::vector<CUser*>				m_vecMember;
};

#endif
