#if !defined(MK_SYNPROFFERSORT_H)
#define MK_SYNPROFFERSORT_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>
#include <map>

enum
{
	SYNPROFFERSORT_NONE		= 0,
	SYNPROFFERSORT_TOTAL,
	SYNPROFFERSORT_MONEY,
	SYNPROFFERSORT_TRAIN,
	SYNPROFFERSORT_EXPLOIT,
	SYNPROFFERSORT_TOTEM,
	SYNPROFFERSORT_EMONEY,
	SYNPROFFERSORT_FLOWER,
	SYNPROFFERSORT_FLOWER_W,
	SYNPROFFERSORT_LAST,
};

struct SYNPROFFERSORT_INFO
{
	OBJID	id;
	int		nValue;
	int		nExtra;
};

class CSynProfferSort
{
protected:
	CSynProfferSort();
public:
	static CSynProfferSort*	CreateNew();
	virtual bool		Create		(int nSize);
	virtual bool		Update		(OBJID id, int nValue, int nExtra);
	virtual bool		Remove		(OBJID id);
	virtual void		Release		()			{ delete this; }
	virtual int			GetAmount	();
	virtual SYNPROFFERSORT_INFO*	GetByIndex	(int nIndex);
	virtual void		Clear		();
protected:
	virtual ~CSynProfferSort();

protected:
	typedef std::vector<SYNPROFFERSORT_INFO>	SORT_SET;
	SORT_SET		m_setSort;
	int				m_nSize;
};

class CUser;
class CSyndicate;
class CSynProfferSortMgr
{
public:
	CSynProfferSortMgr();
	virtual ~CSynProfferSortMgr();
	static CSynProfferSortMgr*	CreateNew()		{ return new CSynProfferSortMgr; }
	void	Release()							{ delete this; }

public:
	bool	Create			(CSyndicate* pSyn);
	bool	Update			(int nType, OBJID idUser, int nValue);
	bool	Remove			(OBJID idUser);
	int		GetRank			(int nType, OBJID idUser);
	bool	SendSortList	(CUser* pReceive, int nType, BYTE nPage, bool bSnoop);

protected:
	void	Init			();
	void	ReleaseAll		();

protected:
	typedef std::map<int, CSynProfferSort*>		SORT_SET;
	SORT_SET		m_setSort;
	CSyndicate*		m_pSyn;
};

#include "TotemGroup.h"
class CSynUserEudSortMgr
{
public:
	CSynUserEudSortMgr();
	virtual ~CSynUserEudSortMgr();
	void	Release()							{ delete this; }

public:
	bool	Create			(CUser* pUser);
	bool	Add				(const TOTEM_MEMBER* pInfo);
	bool	Remove			(OBJID idEudemon);
	bool	SetValue		(OBJID idEudemon, int nValue);
	bool	SetName			(OBJID idEudemon, LPCTSTR szName);
	bool	SendList		(int nPage);

protected:
	void	Refresh			();

protected:
	CUser*			m_pUser;
	std::vector<TOTEM_MEMBER>	m_setEud;
};

#endif
