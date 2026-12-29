#include "Quiz.h"
#include "MsgQuiz.h"
#include <new>

IQuiz* QuizQuery()
{
	return CQuiz::GetInstance();
}

IQuiz* CQuiz::GetInstance()
{
	static CQuiz s_objQuiz;
	return &s_objQuiz;
}

CQuiz::CQuiz()
{
	m_dwDataA8	=0;
	m_dwData188	=0;
	m_dwData18C	=0;
}

CQuiz::~CQuiz()
{
}

void CQuiz::AddData(void* pData, QUIZ_MODE mode)
{
	switch (mode.nKind)
	{
	case 1:
		{
			if (!pData)
				return;
			QUIZ_RECORD* pRecord = new (std::nothrow) QUIZ_RECORD;
			if (!pRecord)
				return;
			*pRecord	=*(QUIZ_RECORD*)pData;
			m_deqRecord.push_back(pRecord);
		}
		break;

	case 3:
	case 6:
		{
			if (!pData)
				return;
			SECRET_TEXT* pSecret = new (std::nothrow) SECRET_TEXT;
			if (!pSecret)
				return;
			*pSecret	=*(SECRET_TEXT*)pData;
			m_deqSecret.push_back(pSecret);
		}
		break;

	case 4:
		m_time	=*(QUIZ_TIME*)pData;
		break;

	default:
		break;
	}

	m_deqMode.push_back(mode);
}

void* CQuiz::PopData()
{
	switch (m_mode.nKind)
	{
	case 1:
		if (m_deqRecord.size() == 0)
			return NULL;
		if (m_pRecord)
		{
			delete m_pRecord;
			m_pRecord	=NULL;
		}
		m_pRecord	=m_deqRecord[0];
		m_deqRecord.pop_front();
		return m_pRecord;

	case 3:
	case 6:
		if (m_deqSecret.size() == 0)
			return NULL;
		if (m_pSecret)
		{
			delete m_pSecret;
			m_pSecret	=NULL;
		}
		m_pSecret	=m_deqSecret[0];
		m_deqSecret.pop_front();
		return m_pSecret;

	case 4:
		return &m_time;

	default:
		return NULL;
	}
}

void CQuiz::Process()
{
	if (m_mode.nKind != 6 && m_mode.dwDuration != 0)
	{
		if (m_mode.dwBegin + m_mode.dwDuration <= ::TimeGet())
			m_mode.dwDuration	=0;
		if (m_mode.dwDuration != 0)
			return;
	}

	if (m_deqMode.size() == 0)
		return;

	m_mode	=m_deqMode[0];
	m_deqMode.pop_front();
	::PostCmd(CMD_NORMAL + 426, 3);
}

void CQuiz::Reset()
{
	UINT i;
	for (i = 0; i < m_deqRecord.size(); i++)
	{
		if (m_deqRecord[i])
			delete m_deqRecord[i];
		m_deqRecord[i]	=NULL;
	}
	m_deqRecord.clear();

	for (i = 0; i < m_deqSecret.size(); i++)
	{
		if (m_deqSecret[i])
			delete m_deqSecret[i];
		m_deqSecret[i]	=NULL;
	}
	m_deqSecret.clear();

	m_deqMode.clear();
	m_mode.dwDuration	=0;

	if (m_pSecret)
		delete m_pSecret;
	m_pSecret	=NULL;

	if (m_pRecord)
		delete m_pRecord;
	m_pRecord	=NULL;

	m_dwDataA8	=0;
	m_time.nData0	=0;
	m_time.nData1	=0;
	m_time.nData2	=0;
}

QUIZ_MODE* CQuiz::GetMode()
{
	return &m_mode;
}

DWORD CQuiz::GetDataA8()
{
	return m_dwDataA8;
}

void CQuiz::SetDataA8(DWORD dwData, int nEnd)
{
	m_dwDataA8	=dwData;
	if (nEnd == 1)
		m_mode.dwBegin	=1;
}

void CQuiz::SendAction3(int nData)
{
	CMsgQuiz msg;
	if (m_pSecret)
	{
		if (msg.Create(3, 1, m_pSecret->dwReserved, (UCHAR)nData))
			msg.Send();
	}
}

void CQuiz::SendAction10()
{
	CMsgQuiz msg;
	if (m_pSecret)
	{
		if (msg.Create(10, 1, m_pSecret->dwReserved, 1))
			msg.Send();
	}
}

QUIZ_TEXT* CQuiz::GetText()
{
	return &m_text;
}

void CQuiz::SetText(const QUIZ_TEXT& text)
{
	m_text	=text;
	::PostCmd(CMD_NORMAL + 428, 0);
}

void CQuiz::SetInfo(const QUIZ_INFO* pInfo, int nIndex)
{
	if (!pInfo)
		return;

	switch (pInfo->nKind)
	{
	case 0:
		m_infoKind0.nKind	=0;
		m_infoKind0.strName	=pInfo->strName;
		m_infoKind0.nData2	=pInfo->nData2;
		m_infoKind0.nData0	=pInfo->nData0;
		m_infoKind0.nData1	=pInfo->nData1;
		break;

	case 1:
		if (nIndex < 1 || nIndex > 3)
			return;
		m_setInfoKind1[nIndex - 1].nKind	=1;
		m_setInfoKind1[nIndex - 1].strName	=pInfo->strName;
		m_setInfoKind1[nIndex - 1].nData2	=pInfo->nData2;
		m_setInfoKind1[nIndex - 1].nData0	=pInfo->nData0;
		m_setInfoKind1[nIndex - 1].nData1	=pInfo->nData1;
		break;

	case 2:
		m_infoKind2.nKind	=2;
		m_infoKind2.strName	=pInfo->strName;
		m_infoKind2.nData2	=pInfo->nData2;
		m_infoKind2.nData0	=pInfo->nData0;
		m_infoKind2.nData1	=pInfo->nData1;
		break;

	default:
		break;
	}
}

QUIZ_INFO* CQuiz::GetInfo(int nKind, int nIndex)
{
	switch (nKind)
	{
	case 0:
		return &m_infoKind0;
	case 1:
		if (nIndex < 1 || nIndex > 3)
			return NULL;
		return &m_setInfoKind1[nIndex - 1];
	case 2:
		return &m_infoKind2;
	default:
		return NULL;
	}
}

void CQuiz::ClearInfo(int nKind)
{
	int i;
	switch (nKind)
	{
	case -1:
		m_infoKind0.nKind	=0;
		m_infoKind0.strName	="";
		m_infoKind0.nData2	=0;
		m_infoKind0.nData0	=0;
		m_infoKind0.nData1	=0;
		for (i = 0; i < 3; i++)
		{
			m_setInfoKind1[i].nKind		=1;
			m_setInfoKind1[i].strName	="";
			m_setInfoKind1[i].nData2	=0;
			m_setInfoKind1[i].nData0	=0;
			m_setInfoKind1[i].nData1	=0;
		}
		m_infoKind2.nKind	=2;
		m_infoKind2.strName	="";
		m_infoKind2.nData2	=0;
		m_infoKind2.nData0	=0;
		m_infoKind2.nData1	=0;
		break;

	case 0:
		m_infoKind0.nKind	=0;
		m_infoKind0.strName	="";
		m_infoKind0.nData2	=0;
		m_infoKind0.nData0	=0;
		m_infoKind0.nData1	=0;
		break;

	case 1:
		for (i = 0; i < 3; i++)
		{
			m_setInfoKind1[i].nKind		=1;
			m_setInfoKind1[i].strName	="";
			m_setInfoKind1[i].nData2	=0;
			m_setInfoKind1[i].nData0	=0;
			m_setInfoKind1[i].nData1	=0;
		}
		break;

	case 2:
		m_infoKind2.nKind	=2;
		m_infoKind2.strName	="";
		m_infoKind2.nData2	=0;
		m_infoKind2.nData0	=0;
		m_infoKind2.nData1	=0;
		break;

	default:
		break;
	}
}

void CQuiz::SendAction16(int nData)
{
	CMsgQuiz msg;
	if (m_pSecret)
	{
		if (msg.Create(16, 1, m_pSecret->dwReserved, (UCHAR)nData))
			msg.Send();
	}
}

void CQuiz::SetData188(DWORD dwData)
{
	m_dwData188	=dwData;
}

void CQuiz::SetData18C(DWORD dwData)
{
	m_dwData18C	=dwData;
}

DWORD CQuiz::GetData188()
{
	return m_dwData188;
}

DWORD CQuiz::GetData18C()
{
	return m_dwData18C;
}
