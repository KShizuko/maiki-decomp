#include "ImgNumCounter.h"

CImgNumCounter g_objImgNumCounter;

CImgNumCounter::CImgNumCounter()
{
	m_nNumber		= 0;
	m_nCurrent		= 0;
	m_nStep			= 0;

	m_dwBeginTime	= 0;
	m_dwInterval	= 0;
	m_nData5C		= -1;
}

CImgNumCounter::~CImgNumCounter()
{

}

void CImgNumCounter::Start	(int nNumber, int nStep , DWORD dwInterval , int nData5C )
{
	MYASSERT (nNumber > 0);

	m_nNumber		= nNumber;
	m_nCurrent		= nNumber;
	m_nStep			= nStep;

	m_dwInterval	= dwInterval;
	m_dwBeginTime	= ::TimeGet();
	m_nData5C		= nData5C;
}

void CImgNumCounter::End(void)
{
	m_dwBeginTime	= 0;
}

#include "CorpsWar.h"
#include "3DGameMap.h"

BOOL CImgNumCounter::Show (void)
{
	if (m_nNumber == 0 || m_dwBeginTime <= 0 || m_dwInterval <= 0)
		return true;

	int nPassedStep = (::TimeGet()-m_dwBeginTime)/m_dwInterval;
	int nShowNum	= m_nNumber+m_nStep*nPassedStep;
	m_nCurrent		= nShowNum > 0 ? nShowNum : 0;
	if ((g_objGameMap.GetType() & 0x80)
		&& m_nData5C == 0
		&& !CorpsWarQuery()->GetData04())
	{
		if (CorpsWarQuery()->GetState() == 0 && nShowNum < 70)
		{
			CorpsWarQuery()->SetData04(true);
			::PostCmd(CMD_NORMAL + 843, 0);
		}
		else if (CorpsWarQuery()->GetState() != 0 && nShowNum < 0)
			CorpsWarQuery()->SetData04(true);
	}
	if (nShowNum < 0)
	{
		m_nData5C	= -1;
		return true;
	}

	char szStrShow[256] = "";
	sprintf(szStrShow, "%d", nShowNum);
	m_objImgString.SetString(szStrShow);
	m_objImgString.Show();

	return (nShowNum <= 0);
}

bool CImgNumCounter::IsData5CZero(void)
{
	return (m_nData5C == 0);
}
