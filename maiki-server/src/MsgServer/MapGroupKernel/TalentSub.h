#if !defined(MK_TALENTSUB_H)
#define MK_TALENTSUB_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "TalentTypeSet.h"

class CUser;
class CEudemon;

enum
{
	TALENTSUB_SORT_TELEPORT			= 1,
	TALENTSUB_SORT_JUMP				= 2,
	TALENTSUB_SORT_RETURNCITY		= 3,
	TALENTSUB_SORT_IDENTITEM		= 4,
	TALENTSUB_SORT_REPAIRITEM		= 5,
	TALENTSUB_SORT_PICKMAPITEM		= 200,
	TALENTSUB_SORT_MAGICFIELD_FIRST	= 201,
	TALENTSUB_SORT_MAGICFIELD_LAST	= 205,
};

enum
{
	TALENTSUB_STATE_NONE			= 0,
	TALENTSUB_STATE_INTONE			= 1,
	TALENTSUB_STATE_APPLY			= 2,
	TALENTSUB_STATE_DELAY			= 3,
};

const int	TALENTSUB_RATE_BASE			= 1000;
const int	TALENTSUB_PICK_DISTANCE		= 6;

class CTalentSub
{
public:
	CTalentSub();
	virtual ~CTalentSub()		{}
	virtual void	Release()	{ delete this; }

public:
	bool		Create			(PROCESS_ID idProcess, CUser* pUser, CEudemon* pEudemon, CTalentTypeData* pData, OBJID idTalent);
	bool		Use				(DWORD dwData1, DWORD dwData2, DWORD dwData3);
	void		OnTimer			(DWORD dwTimeNow);

protected:
	bool		Process					();
	bool		ProcessTeleport			();
	bool		ProcessJump				();
	bool		ProcessReturnCity		();
	bool		ProcessPickMapItem		();
	bool		ProcessBattleLevMgcField	();
	bool		ProcessIdentItem		();
	bool		ProcessRepairItem		();

protected:
	CUser*				m_pUser;
	CEudemon*			m_pEudemon;
	PROCESS_ID			m_idProcess;
	CTalentTypeData*	m_pData;
	OBJID				m_idTalent;
	CTimeOutMS			m_tIntone;
	CTimeOutMS			m_tApply;
	CTimeOutMS			m_tDelay;
	int					m_nState;
	DWORD				m_dwData1;
	DWORD				m_dwData2;
	DWORD				m_dwData3;
};

#endif
