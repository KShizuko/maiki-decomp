#if !defined(AFX_QUIZ_H__INCLUDED_)
#define AFX_QUIZ_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "SecretText.h"
#include <deque>
#include <string>

struct QUIZ_RECORD
{
	DWORD			dwData0;
	DWORD			dwData4;
	std::string		strText;
};

struct QUIZ_MODE
{
	int				nKind;
	DWORD			dwDuration;
	DWORD			dwBegin;
};

struct QUIZ_TIME
{
	int				nData0;
	int				nData1;
	int				nData2;
};

struct QUIZ_INFO
{
	int				nKind;
	std::string		strName;
	int				nData0;
	int				nData1;
	int				nData2;
};

struct QUIZ_TEXT
{
	std::string		str0;
	std::string		str1;
	std::string		str2;
};

class IQuiz
{
public:
	virtual void			AddData			(void* pData, QUIZ_MODE mode)		= 0;
	virtual void*			PopData			()									= 0;
	virtual void			Process			()									= 0;
	virtual void			Reset			()									= 0;
	virtual QUIZ_MODE*		GetMode			()									= 0;
	virtual DWORD			GetDataA8		()									= 0;
	virtual void			SetDataA8		(DWORD dwData, int nEnd)			= 0;
	virtual void			SendAction3		(int nData)							= 0;
	virtual void			SendAction10	()									= 0;
	virtual QUIZ_TEXT*		GetText			()									= 0;
	virtual void			SetText			(const QUIZ_TEXT& text)				= 0;
	virtual void			SetInfo			(const QUIZ_INFO* pInfo, int nIndex)	= 0;
	virtual QUIZ_INFO*		GetInfo			(int nKind, int nIndex)				= 0;
	virtual void			ClearInfo		(int nKind)							= 0;
	virtual void			SendAction16	(int nData)							= 0;
	virtual void			SetData188		(DWORD dwData)						= 0;
	virtual void			SetData18C		(DWORD dwData)						= 0;
	virtual DWORD			GetData188		()									= 0;
	virtual DWORD			GetData18C		()									= 0;
};

class CQuiz : public IQuiz
{
public:
	CQuiz();
	~CQuiz();

	static IQuiz*	GetInstance();

public:
	virtual void			AddData			(void* pData, QUIZ_MODE mode);
	virtual void*			PopData			();
	virtual void			Process			();
	virtual void			Reset			();
	virtual QUIZ_MODE*		GetMode			();
	virtual DWORD			GetDataA8		();
	virtual void			SetDataA8		(DWORD dwData, int nEnd);
	virtual void			SendAction3		(int nData);
	virtual void			SendAction10	();
	virtual QUIZ_TEXT*		GetText			();
	virtual void			SetText			(const QUIZ_TEXT& text);
	virtual void			SetInfo			(const QUIZ_INFO* pInfo, int nIndex);
	virtual QUIZ_INFO*		GetInfo			(int nKind, int nIndex);
	virtual void			ClearInfo		(int nKind);
	virtual void			SendAction16	(int nData);
	virtual void			SetData188		(DWORD dwData);
	virtual void			SetData18C		(DWORD dwData);
	virtual DWORD			GetData188		();
	virtual DWORD			GetData18C		();

private:
	QUIZ_RECORD*				m_pRecord;
	std::deque<QUIZ_RECORD*>	m_deqRecord;
	QUIZ_MODE					m_mode;
	std::deque<QUIZ_MODE>		m_deqMode;
	SECRET_TEXT*				m_pSecret;
	std::deque<SECRET_TEXT*>	m_deqSecret;
	DWORD						m_dwDataA8;
	QUIZ_TEXT					m_text;
	QUIZ_TIME					m_time;
	QUIZ_INFO					m_infoKind0;
	QUIZ_INFO					m_setInfoKind1[3];
	QUIZ_INFO					m_infoKind2;
	DWORD						m_dwData188;
	DWORD						m_dwData18C;
};

IQuiz*	QuizQuery	();

#endif
