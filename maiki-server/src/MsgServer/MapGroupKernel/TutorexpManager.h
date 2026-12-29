#if !defined(MK_TUTOREXPMANAGER_H)
#define MK_TUTOREXPMANAGER_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "BattleSystem.h"
#include <vector>
#include <map>

struct TUTOREXP_INFO
{
	CTutorexpData*		pData;
	std::vector<OBJID>	setUser;
};

struct TUTOREXP_ST
{
	OBJID	idTutor;
	int		nTutorLev;
};

struct TUTOREXP_USERDATA
{
	int		nPart1;
	int		nPart2;
};

class CTutorexpManager
{
public:
	CTutorexpManager();
	~CTutorexpManager();	void	Release()	{ delete this; }

public:
	CTutorexpData*	CreateTutorexp		(const TUTOREXP_ST* pSt);
	CTutorexpData*	AddTutorexpRef		(OBJID idUser, OBJID idTutor);
	void			ReleaseTutorexpRef	(OBJID idUser, OBJID idTutor);
	CTutorexpData*	QueryTutorexp		(OBJID idTutor);

public:
	static TUTOREXP_USERDATA*	QueryUserData	(OBJID idUser);
	static void					SetUserData0	(int nData, OBJID idUser);
	static void					SetUserData1	(int nData, OBJID idUser);

protected:
	typedef std::map<OBJID, TUTOREXP_INFO*>		MAP_TUTOREXP;
	MAP_TUTOREXP		m_setTutorexp;

	typedef std::map<OBJID, TUTOREXP_USERDATA>	MAP_USERDATA;
	static MAP_USERDATA	s_setUserData;
};

#endif
