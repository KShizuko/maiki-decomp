#if !defined(MK_NPCEUDEVOLVE_H)
#define MK_NPCEUDEVOLVE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "AutoLink.h"
#include "TimeOut.h"
#include <deque>

class CUser;

struct EVOLVE_INFO
{
	OBJID				idEudemon;
	OBJID				idUser;
	CAutoLink<CUser>	linkUser;
	DWORD				dwPart4;
};

class CNpcEudEvolve
{
public:
	CNpcEudEvolve();
	virtual ~CNpcEudEvolve();
	virtual void	Release()		{ delete this; }
	bool	Create(PROCESS_ID idProcess);

protected:
	typedef std::deque<EVOLVE_INFO>	EVOLVE_QUEUE;
	EVOLVE_QUEUE	m_queEvolve;
	EVOLVE_QUEUE	m_queEvolving;
	CTimeOut		m_tEvolve;
	CTimeOut		m_tEvolving;
	DWORD			m_dwPart73;
	PROCESS_ID		m_idProcess;
	DWORD			m_dwPart74;
};

#endif
