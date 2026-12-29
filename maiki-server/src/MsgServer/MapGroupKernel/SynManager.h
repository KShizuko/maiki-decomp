#if !defined(AFX_SYNMANAGER_H__500BB831_F770_4231_8391_E7B38A5EF78A__INCLUDED_)
#define AFX_SYNMANAGER_H__500BB831_F770_4231_8391_E7B38A5EF78A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "protocol.h"
#include "GameObjSet.h"
#include "Syndicate.h"

typedef	IGameObjSet<CSyndicate>		ISynSet;
typedef	CGameObjSet<CSyndicate>		CSynSet;

#include <vector>
#include <map>
#include "TimeOut.h"
class CUser;
enum { SYNINFO_LIST = 0, SYNINFO_TREE = 1, };
struct SynTreeInfo
{
	OBJID	idSyn;
	WORD	wLevel;
	std::vector<SynTreeInfo>	idChildSynList;
	SynTreeInfo()	{ idSyn = ID_NONE; wLevel = 0; }
};
enum { SNOOPT_SYN_BASE_INFO = 0, SNOOPT_SYN_PROFFER_SORT, SNOOPT_SYN_TOTEM_BATTLE, SNOOPT_SYN_TOTEM_MEMBER, SNOOPT_MAX, };
const int	SNOOP_SYN_COST		= 25;
struct SNOOP_INFO
{
	int		nSnoopType;
	union { char szName[_MAX_NAMESIZE]; OBJID idSyn; };
	int		nType;
	int		nPage;
};
class ISynMngModify
{
public:
	virtual OBJID	CreateSyndicate(const CreateSyndicateInfo* pInfo)		PURE_VIRTUAL_FUNCTION_0
	virtual bool	DestroySyndicate(OBJID idSyn, OBJID idTarget = ID_NONE)	PURE_VIRTUAL_FUNCTION_0
	virtual bool	CombineSyndicate(OBJID idSyn, OBJID idTarget)			PURE_VIRTUAL_FUNCTION_0
	virtual void	SetMapSynID(OBJID idMap, OBJID idSyn)					PURE_VIRTUAL_FUNCTION
};

class CSynManager : ISynMngModify
{
protected:
	virtual ~CSynManager();
public:
	CSynManager(PROCESS_ID idProcess);
	ULONG	Release()							{ delete this; return 0; }
	bool	Create();
	CSyndicate* QuerySyndicate(OBJID idSyn)		{ if(idSyn==ID_NONE) return NULL; return m_setSyn->GetObj(idSyn); }
	CSynSet*	QuerySynSet()					{ ASSERT(m_setSyn); return m_setSyn; }
	ISynMngModify* QueryModify()				{ return &m_obj; }
	ISynMngModify* QuerySynchro()				{ return (ISynMngModify*)this; }
	CSyndicate* QuerySynByName(LPCTSTR szSyn);
	OBJID	GetMapSynID(OBJID idMap)			{ if(idMap==WHITE_SYN_MAP_ID) return m_idWhiteSyn; if(idMap==BLACK_SYN_MAP_ID) return m_idBlackSyn; return ID_NONE; }
	int		GetSynAmount()					{ CHECKF(m_setSyn); return m_setSyn->GetAmount(); }
	CSyndicate*	GetSynByIndex(int idx)			{ CHECKF(m_setSyn); return m_setSyn->GetObjByIndex(idx); }
	bool	CheckSynRelation();
	void	SaveAll();
	void	OnTimer();
	void	Snoop(CUser* pSnooper, const SNOOP_INFO& stuSnoopInfo, int nArg);
	bool	IsSnooped(OBJID idUser, OBJID idSyn);
	bool	SetSnoop(OBJID idUser, OBJID idSyn);
	bool	ClearSnoop(OBJID idUser);

protected:
	OBJID	CreateSyndicate(const CreateSyndicateInfo* pInfo);
public: 	bool	DestroySyndicate(OBJID idSyn, OBJID idTarget = ID_NONE);	protected:
	bool	CombineSyndicate(OBJID idSyn, OBJID idTarget);
	void	SetMapSynID(OBJID idMap, OBJID idSyn)	{ if(idMap==WHITE_SYN_MAP_ID) m_idWhiteSyn=idSyn; else if(idMap==BLACK_SYN_MAP_ID) m_idBlackSyn=idSyn; }
	bool	BuildSynTree(OBJID idSyn, SynTreeInfo& info, int& nCallDepth, int nType);
protected:
	CSynSet*		m_setSyn;
	OBJID			m_idWhiteSyn;
	OBJID			m_idBlackSyn;
	bool	CombineSyndicateInMemory(OBJID idSyn, OBJID idTarget);
protected:
	PROCESS_ID		m_idProcess;
public:
	MYHEAP_DECLARATION(s_heap)

protected:
	class XSynMngModify : public ISynMngModify
	{
	public:
		OBJID	CreateSyndicate(const CreateSyndicateInfo* pInfo)		{ ASSERT(!"XSynMngModify::CreateSyndicate"); return ID_NONE; }
		bool	DestroySyndicate(OBJID idSyn, OBJID idTarget = ID_NONE)	{ ASSERT(!"XSynMngModify::CreateSyndicate"); return false; }
		bool	CombineSyndicate(OBJID idSyn, OBJID idTarget)			{ ASSERT(!"XSynMngModify::CreateSyndicate"); return false; }
		void	SetMapSynID(OBJID idMap, OBJID idSyn)					{ ASSERT(!"XSynMngModify::CreateSyndicate"); }
	protected:
		CSynManager*	This()	{ return m_pOwner; }
		CSynManager*	m_pOwner;
		friend class CSynManager;
	} m_obj;
	CTimeOut		m_tm;
	typedef std::map<OBJID, int>	MAP_COUNT;
	MAP_COUNT		m_mapEudRegToday;
	MAP_COUNT		m_mapUserTotemCount;
	std::map<OBJID, OBJID>	m_mapSnoop;
public:
	void	AddEudRegToday(OBJID idUser, OBJID idEudemon);
	int		GetEudRegToday(OBJID idEudemon);
	int		GetUserTotemCount(OBJID idUser);
	int		IncUserTotemCount(OBJID idUser);
	int		DecUserTotemCount(OBJID idUser);
	friend class CSynManager::XSynMngModify;
};

#endif
