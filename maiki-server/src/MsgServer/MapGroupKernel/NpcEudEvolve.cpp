#include "NpcEudEvolve.h"
#include "User.h"

CNpcEudEvolve::CNpcEudEvolve()
{
	m_dwPart73	= 0;
	m_tEvolve.Startup(15);
	m_tEvolving.Startup(5);
	m_idProcess	= ID_NONE;
	m_dwPart74	= 0;
}

CNpcEudEvolve::~CNpcEudEvolve()		{}

bool CNpcEudEvolve::Create(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
	return true;
}
