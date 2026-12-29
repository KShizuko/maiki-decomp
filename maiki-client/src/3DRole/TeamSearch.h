#if !defined(AFX_TEAMSEARCH_H__INCLUDED_)
#define AFX_TEAMSEARCH_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <deque>
#include <string>

typedef struct
{
	OBJID		idLeader;
	std::string	strName;
	int			nLevel;
	int			nData18;
	int			nData1C;
	int			nData20;
	bool		bData24;
}TeamSearchTeamInfo;

typedef struct
{
	OBJID		idPlayer;
	std::string	strName;
	int			nLevel;
	bool		bExpDouble;
}TeamSearchPlayerInfo;

typedef struct
{
	char			szName[_MAX_NAMESIZE];
	OBJID			id;
	DWORD			dwFace;
	DWORD			dwLook;
	DWORD			dwData1C;
	unsigned short	usData20;
	unsigned short	usData22;
	char			szData24[_MAX_NAMESIZE];
	unsigned char	ucNobility;
	DWORD			dwData38;
	DWORD			dwData3C;
	char			szNobility[_MAX_NAMESIZE];
}TeamSearchMemberInfo;

typedef std::deque<TeamSearchTeamInfo*>		DEQUE_TEAMSEARCH_TEAM;
typedef std::deque<TeamSearchPlayerInfo*>	DEQUE_TEAMSEARCH_PLAYER;
typedef std::deque<TeamSearchMemberInfo*>	DEQUE_TEAMSEARCH_MEMBER;

class ITeamSearch
{
public:
	virtual void					AddTeam				(TeamSearchTeamInfo* pInfo)		= 0;
	virtual TeamSearchTeamInfo*		FindTeam			(OBJID idLeader)				= 0;
	virtual DWORD					Reserved2			(DWORD dwData)					= 0;
	virtual TeamSearchTeamInfo*		GetTeamByIndex		(int nIndex)					= 0;
	virtual bool					DelTeam				(OBJID idLeader)				= 0;
	virtual void					ClearTeam			()								= 0;
	virtual void					SortTeam			()								= 0;
	virtual int						GetTeamAmount		()								= 0;
	virtual void					UpdateTeam			(TeamSearchTeamInfo* pInfo)		= 0;
	virtual void					AddPlayer			(TeamSearchPlayerInfo* pInfo)	= 0;
	virtual TeamSearchPlayerInfo*	FindPlayer			(OBJID idPlayer)				= 0;
	virtual DWORD					Reserved11			(DWORD dwData)					= 0;
	virtual TeamSearchPlayerInfo*	GetPlayerByIndex	(int nIndex)					= 0;
	virtual bool					DelPlayer			(OBJID idPlayer)				= 0;
	virtual void					ClearPlayer			()								= 0;
	virtual int						GetPlayerAmount		()								= 0;
	virtual void					ClearMember			()								= 0;
	virtual void					AddMember			(TeamSearchMemberInfo* pInfo)	= 0;
	virtual TeamSearchMemberInfo*	GetMemberByIndex	(int nIndex)					= 0;
	virtual int						GetMemberAmount		()								= 0;
	virtual const char*				GetApplicantName	()								= 0;
	virtual const char*				GetInviterName		()								= 0;
	virtual void					SetApplicantName	(const char* pszName)			= 0;
	virtual void					SetInviterName		(const char* pszName)			= 0;
};

class CTeamSearch : public ITeamSearch
{
public:
	CTeamSearch();
	virtual ~CTeamSearch();

	static ITeamSearch*	GetInstance();

public:
	virtual void					AddTeam				(TeamSearchTeamInfo* pInfo);
	virtual TeamSearchTeamInfo*		FindTeam			(OBJID idLeader);
	virtual DWORD					Reserved2			(DWORD dwData);
	virtual TeamSearchTeamInfo*		GetTeamByIndex		(int nIndex);
	virtual bool					DelTeam				(OBJID idLeader);
	virtual void					ClearTeam			();
	virtual void					SortTeam			();
	virtual int						GetTeamAmount		();
	virtual void					UpdateTeam			(TeamSearchTeamInfo* pInfo);
	virtual void					AddPlayer			(TeamSearchPlayerInfo* pInfo);
	virtual TeamSearchPlayerInfo*	FindPlayer			(OBJID idPlayer);
	virtual DWORD					Reserved11			(DWORD dwData);
	virtual TeamSearchPlayerInfo*	GetPlayerByIndex	(int nIndex);
	virtual bool					DelPlayer			(OBJID idPlayer);
	virtual void					ClearPlayer			();
	virtual int						GetPlayerAmount		();
	virtual void					ClearMember			();
	virtual void					AddMember			(TeamSearchMemberInfo* pInfo);
	virtual TeamSearchMemberInfo*	GetMemberByIndex	(int nIndex);
	virtual int						GetMemberAmount		();
	virtual const char*				GetApplicantName	();
	virtual const char*				GetInviterName		();
	virtual void					SetApplicantName	(const char* pszName);
	virtual void					SetInviterName		(const char* pszName);

private:
	DEQUE_TEAMSEARCH_TEAM		m_setTeam;
	DEQUE_TEAMSEARCH_PLAYER		m_setPlayer;
	DEQUE_TEAMSEARCH_MEMBER		m_setMember;
	std::string					m_strApplicant;
	std::string					m_strInviter;
};

bool			CompareTeamSearchTeam	(const TeamSearchTeamInfo* pInfo1, const TeamSearchTeamInfo* pInfo2);
ITeamSearch*	TeamSearchQuery			();

#endif
