#if !defined(MK_BOUT_H)
#define MK_BOUT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "Myheap.h"
#include <map>
using namespace std;

class CBoutThing;
class CUser;	class CEudemon;	class CGameMap;
const int	STATUS_BOUT			= 159;
const DWORD	BOUT_DISABLE_MASK	= 0x80000;
const int	BOUT_STATUS_SECS	= 86400;
const int	BOUT_MAX_DISTANCE	= 18;
const int	BOUT_AREA_RADIUS	= 10;

struct EUD_STATE
{
	OBJID		idMaster;
	bool		bOut;
	int			nLife;
};
typedef map<OBJID, EUD_STATE>	EUD_STATE_SET;

struct USER_BOUT_STATE
{
	int			nLife;
	int			nMana;
	int			nEnergy;
	int			nPkMode;
	EUD_STATE_SET	setEudemon;
	USER_BOUT_STATE()	{ nLife = 0; nMana = 0; nEnergy = 0; nPkMode = 0; }
};

struct BOUT_INFO
{
	OBJID		idBeInviter;
	OBJID		idMap;
	CBoutThing*	pBoutThing00;
	CBoutThing*	pBoutThing10;
	CBoutThing*	pBoutThing01;
	CBoutThing*	pBoutThing11;
};

class CBout
{
public:
	CBout();
	virtual ~CBout();	void	Release()	{ delete this; }	bool	OnEudemonDie(CUser* pOwner, CEudemon* pEudemon, bool bFlag);	bool	IsCallOutForbidden(CEudemon* pEudemon);	bool	OnEudemonCallOut(CEudemon* pEudemon);	bool	OnEudemonReborn(CEudemon* pEudemon);

public:
	bool	Create		(PROCESS_ID idProcess);	bool	Finish(OBJID idFail, OBJID idWin, bool bFailIsInviter, bool bRestoreFail, int nType);
	bool	Invite		(OBJID idInviter, OBJID idBeInviter);	bool	Accept		(OBJID idInviter, OBJID idBeInviter);	bool	Refuse		(OBJID idInviter, OBJID idBeInviter);

protected:
	bool	CanBout				(CUser* pUser1, CUser* pUser2);
	bool	SetPkMode			(CUser* pUser, int nMode);
	bool	SaveUserState		(CUser* pUser);
	bool	RestoreUserState	(CUser* pUser, int nType);
	bool	PlaceEudemons		(CUser* pOwner, CEudemon* pEudemon);
	bool	FindPosInArea		(CGameMap* pMap, int x, int y, int x0, int y0, int x1, int y1, POINT* pPos);
	bool	IsInArea			(int x, int y, int x0, int y0, int x1, int y1);
	bool	FindCentre			(CGameMap* pMap, int x1, int y1, int x2, int y2, POINT* pPos);
	bool	GetCorners			(int nWidth, int nHeight, int x, int y, POINT* pPos00, POINT* pPos10, POINT* pPos01, POINT* pPos11);
	bool	AddUserState		(OBJID idUser, USER_BOUT_STATE state);	bool	DelUserState		(OBJID idUser);	bool	ClearUserState		();
	bool	AddEudemonState		(OBJID idUser, OBJID idEudemon, EUD_STATE state);	bool	DelEudemonState		(OBJID idUser, OBJID idEudemon);	bool	SetEudemonFlag		(OBJID idUser, OBJID idEudemon, bool bOut);
	bool	AddBout				(OBJID idInviter, BOUT_INFO info);	bool	DelBout				(OBJID idInviter);	bool	ClearBout			();

protected:
	PROCESS_ID		m_idProcess;
	typedef map<OBJID, USER_BOUT_STATE>	USER_STATE_SET;
	USER_STATE_SET	m_setUserState;
	typedef map<OBJID, BOUT_INFO>		BOUT_SET;
	BOUT_SET		m_setBout;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
