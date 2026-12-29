#ifndef	TSINGLEMAP_H
#define TSINGLEMAP_H

#include "Define.h"
#include "basefunc.h"
#include "logfile.h"

#include "T_StlHashMap.h"
#include <map>
using namespace std;

template<TYPENAME T>
class ISingleMap
{
public:
	typedef	CStlHashMap<OBJID, T*> MAPINDEX;	typedef	typename MAPINDEX::iterator	Iter;	typedef	void (*DUP_FUNC)(T* pOld, T* pNew);
	virtual void		Release()							PURE_VIRTUAL_FUNCTION
	virtual Iter		Begin() 							PURE_VIRTUAL_FUNCTION_(Iter)
	virtual Iter		End()								PURE_VIRTUAL_FUNCTION_(Iter)
	virtual T*			GetObjByIter(Iter i)				PURE_VIRTUAL_FUNCTION_0
	virtual bool		AddObj(T* pObj)						PURE_VIRTUAL_FUNCTION_0
	virtual bool		DelObj(OBJID key)						PURE_VIRTUAL_FUNCTION_0
	virtual T*			GetObj(OBJID key)						PURE_VIRTUAL_FUNCTION_0
	virtual int			GetAmount()							PURE_VIRTUAL_FUNCTION_0
	virtual void		Clear()								PURE_VIRTUAL_FUNCTION
	virtual void		SetDupFunc(DUP_FUNC pFunc)			PURE_VIRTUAL_FUNCTION
};
template	< TYPENAME T >
class CSingleMap : public ISingleMap<T>
{
protected:
	typedef	CStlHashMap<OBJID, T*>	MAP_SET;
	typedef	typename MAP_SET::iterator	MAP_ITER;
public:
	class	Iterator{
	private:
		Iterator(MAP_SET* pSet) : m_pSet(pSet),m_iter(pSet->begin()),m_pObj(0) {}
		friend class CSingleMap<T>;
	public:
	public:
		bool	Next()		{ if(m_iter==m_pSet->end()) return m_pObj=NULL,false; ASSERT(m_pObj=m_iter->second); m_iter++; return true; }
		void	Reset()		{ m_iter=m_pSet->begin(); m_pObj=NULL; }
		operator T*()							{ return m_pObj; }
		T * operator->()						{ return m_pObj; }

	protected:
		MAP_SET*	m_pSet;
		MAP_ITER	m_iter;
		T*			m_pObj;
	};
public:
	Iterator	NewEnum		() 						{ return Iterator(&m_map); }
	int			Size		() const				{ return m_map.size(); }

protected:
	CSingleMap(bool bOwner) { m_bOwner = bOwner; m_pDupFunc = NULL; }
	virtual ~CSingleMap();
public:
	static CSingleMap<T>*	CreateNew(bool bOwner) { return new CSingleMap<T>(bOwner); }
public:
	void	Release() { delete this; }
	Iter	Begin() 										{ return m_map.begin(); }
	Iter	End()											{ return m_map.end(); }
	T*		GetObjByIter(Iter i)							{ return i->second; }
	bool	AddObj(T* pObj);
	bool	DelObj(OBJID key);
	bool	DelObj(Iterator& iter);
	T*		PopObj(Iterator& iter);
	T*		GetObj(OBJID key);
	int		GetAmount()										{ return m_map.size(); }
	void	SetDupFunc(DUP_FUNC pFunc)						{ m_pDupFunc = pFunc; }
public:
	void		Clear			();
protected:
	bool		m_bOwner;
	MAPINDEX	m_map;
	DUP_FUNC	m_pDupFunc;
};

template	< TYPENAME T >
CSingleMap<T>::~CSingleMap()
{
	Clear();
}

template	< TYPENAME T >
void CSingleMap<T>::Clear()
{
	if(m_bOwner && m_map.size())
	{
		for(Iter i = Begin(); i != End(); i++)
		{
			GetObjByIter(i)->ReleaseByOwner();
			i->second = NULL;
		}
	}
	m_map.clear();
}
template	< TYPENAME T >
bool	CSingleMap<T>::AddObj(T* pObj)
{
	CHECKF(pObj && pObj->GetID());
	OBJID idObj = pObj->GetID();
	if(m_bOwner)
	{
		T* pOld = GetObj(idObj);
		if(pOld)
		{
			if(m_pDupFunc)
				m_pDupFunc(pOld, pObj);
			if(DelObj(idObj))
				LOGERROR("CSingleMap::AddObj %u dup.", idObj);
		}
	}
	m_map[idObj] = pObj;
	return true;
}

template	< TYPENAME T >
bool	CSingleMap<T>::DelObj(Iterator& iter)
{
	CHECKF(iter.m_pSet==&m_map);

	T* pObj = PopObj(iter);
	try
	{
		if(pObj && m_bOwner)
			pObj->ReleaseByOwner();
	}
	catch(...) { ASSERT(!"DelObj(Iterator& iter)"); }

	return pObj != NULL;
}

template	< TYPENAME T >
T*	CSingleMap<T>::PopObj(Iterator& iter)
{
	if(iter.m_pObj)
	{
		T* pObj = iter.m_pObj;
		iter.m_pObj	= NULL;

		IF_OK(iter.m_iter != m_map.begin())
		{
			m_map.erase(pObj->GetID());
			return pObj;
		}
	}
	return NULL;
}

template	< TYPENAME T >
bool	CSingleMap<T>::DelObj(OBJID key)
{
	if(m_bOwner)
	{
		Iter i = m_map.find(key);
		if(i != m_map.end())
		{
			DEBUG_TRY
			GetObjByIter(i)->ReleaseByOwner();
			DEBUG_CATCH("SingleMap::ReleaseObject")
			m_map.erase(i);
			return true;
		}
		return false;
	}
	else
		return m_map.erase(key) != 0;
}

template	< TYPENAME T >
T*		CSingleMap<T>::GetObj(OBJID key)
{
	Iter i;
	if((i=m_map.find(key)) != m_map.end())
		return i->second;

	return NULL;
}

#endif
