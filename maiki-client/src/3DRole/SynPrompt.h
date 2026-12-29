#if !defined(AFX_SYNPROMPT_H__INCLUDED_)
#define AFX_SYNPROMPT_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <deque>
#include <vector>
#include <string>

typedef struct
{
	int		nKind;
	int		nData;
}SynPromptKind;

typedef struct
{
	USHORT	usKey;
	USHORT	usData02;
	DWORD	dwData04;
	DWORD	dwData08;
}SynPromptInfo0C;

typedef struct
{
	OBJID	idItem;
	DWORD	dwData04;
	int		nData08;
	UCHAR	ucData0C;
	UCHAR	ucData0D;
	USHORT	usData0E;
	DWORD	dwData10[3];
}SynPromptInfo;

typedef struct
{
	std::string	strOwner;
	std::string	strName;
	std::string	strList;
	int			nRank;
}SynPromptStarInfo;

typedef struct
{
	std::string	strType;
	std::string	strRank;
}SynPromptRankInfo;

typedef std::deque<SynPromptKind>			DEQUE_SYNPROMPTKIND;
typedef std::deque<SynPromptInfo>			DEQUE_SYNPROMPTINFO;
typedef std::vector<SynPromptInfo0C>		VEC_SYNPROMPTINFO0C;
typedef std::vector<SynPromptStarInfo>		VEC_SYNPROMPTSTARINFO;
typedef std::vector<SynPromptRankInfo>		VEC_SYNPROMPTRANKINFO;

class CSynPrompt
{
public:
	CSynPrompt();

	static CSynPrompt*	GetInstance();

public:
	virtual void		Refresh			();
	virtual void		AddInfo			(const SynPromptInfo* pInfo);
	virtual void		Reset			();
	virtual void		SetReady		(bool bReady);
	virtual bool		IsReady			();
	virtual void		PostPrompt		();
	virtual bool		IsPromptEmpty	();
	virtual void		ClearPrompt		();
	virtual void		ClearInfo0C		();
	virtual int			GetInfo0CAmount	();
	virtual void		AddInfo0C		(const SynPromptInfo0C& info);
	virtual SynPromptInfo0C*	GetInfo0C	(int nIndex);
	virtual bool		HasKey			(USHORT usKey, int nList);
	virtual void		SendName0C		(const char* pszName);
	virtual bool		HasInfo0C		();
	virtual void		SendName1C		(const char* pszName);
	virtual void		AddInfo1C		(const SynPromptInfo0C& info);
	virtual int			GetData04		();
	virtual void		SetData04		(int nData);
	virtual void		SetData09		(bool bData);
	virtual bool		GetData09		();
	virtual void		ClearStarInfo	();
	virtual int			GetStarInfoAmount();
	virtual void		AddStarInfo		(const SynPromptStarInfo& info);
	virtual void		CheckStarInfo	(const SynPromptStarInfo* pInfo);
	virtual SynPromptStarInfo*	GetStarInfo	(int nIndex);
	virtual void		SetData6C		(int nData);
	virtual int			GetData6C		();
	virtual void		ShowInfo		(OBJID idItem);
	virtual void		AddInfoQuiet	(const SynPromptInfo* pInfo);
	virtual SynPromptInfo*	GetInfo		(int nIndex);
	virtual void		CheckRank		();
	virtual int			GetRankInfoAmount();
	virtual void		AddRankInfo		(const SynPromptRankInfo& info);
	virtual bool		MakeRankInfo	(int* pIndex);
	static DWORD		RankKindText	(int nKind)
	{
		const DWORD setStr[6] = { 160342, 160343, 160344, 160345, 160353, 190000 };
		return setStr[nKind - 1];
	}
	virtual SynPromptRankInfo*	GetRankInfo	(int nIndex);
	virtual ~CSynPrompt();

private:
	void	PushPrompt	(int nKind, int nData);

private:
	int						m_nData04;
	bool					m_bReady;
	bool					m_bData09;
	VEC_SYNPROMPTINFO0C		m_setInfo0C;
	VEC_SYNPROMPTINFO0C		m_setInfo1C;
	VEC_SYNPROMPTSTARINFO	m_setStarInfo;
	DEQUE_SYNPROMPTKIND		m_setPrompt;
	int						m_nData6C;
	DEQUE_SYNPROMPTINFO		m_setInfo;
	VEC_SYNPROMPTRANKINFO	m_setRankInfo;
};

CSynPrompt*	SynPromptQuery	();

typedef struct
{
	DWORD	dwOnlineMin;
	DWORD	dwOnlineMax;
	DWORD	idStr;
	DWORD	dwPosted;
}AntiAddictionStep;

class CAntiAddiction
{
public:
	CAntiAddiction();
	~CAntiAddiction();

	static CAntiAddiction*	GetInstance();

public:
	virtual void		SetEnable		(DWORD dwEnable);
	virtual DWORD		IsEnable		();
	virtual void		SetTime			(DWORD dwOnline, DWORD dwOffline);
	virtual DWORD		GetOnlineTime	();
	virtual DWORD		GetOfflineTime	();
	virtual void		Reset			();
	virtual void		Process			();
	virtual int			GetState		();

private:
	DWORD				m_dwCount;
	DWORD				m_dwEnable;
	DWORD				m_dwOnline;
	DWORD				m_dwOffline;
	DWORD				m_dwSetSecond;
	DWORD				m_dwLastPost;
	AntiAddictionStep	m_setStep[3];
	int					m_nState;
};

CAntiAddiction*	AntiAddictionQuery	();

#endif
