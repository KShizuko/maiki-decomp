#pragma once

#include "GameObjSet.h"

template<class T>
class CGameObjOrderSet : public CGameObjSet<T>
{
protected:
	CGameObjOrderSet(bool bOwner) : CGameObjSet<T>(bOwner) {}
public:
	static CGameObjOrderSet<T>*	CreateNew(bool bOwner=true) { return new CGameObjOrderSet<T>(bOwner); }

public:
	bool		AddObj			(T* pObj);
	bool		DelObj			(OBJID idObj);
	T*			GetObj			(OBJID idObj);
	T*			PopObj			(OBJID idObj);
	bool		DelObjByIndex	(int idx);
protected:
	bool		FindObj			(OBJID idObj, int& nPos);
public:
	T*			GetObjByIndex	(int idx)		{ CHECKF(idx>=0 && idx<m_setObj.size()); return m_setObj[idx]; }
};

template<class T>
bool CGameObjOrderSet<T>::AddObj(T* pObj)
{
	CHECKF(pObj && pObj->GetID());
	int pos = 0;
	if(FindObj(pObj->GetID(), pos))
	{
		DelObjByIndex(pos);
		LOGERROR("Dup obj id:%u.", pObj->GetID());
	}

	CHECKF(pos >= 0 && pos <= m_setObj.size());
	m_setObj.insert(m_setObj.begin() + pos, pObj);
	return true;
}
template<class T>
bool CGameObjOrderSet<T>::DelObjByIndex(int idx)
{
	CHECKF(idx >= 0 && idx < m_setObj.size());
	T* pObj = m_setObj[idx];
	m_setObj.erase(m_setObj.begin() + idx);
	if(m_bOwner && pObj)
		pObj->ReleaseByOwner();
	return true;
}

template<class T>
bool CGameObjOrderSet<T>::FindObj(OBJID idObj, int& nPos)
{
	nPos = 0;
	if(m_setObj.size() == 0)
		return false;
	int nLow = 0;
	int nHigh = m_setObj.size() - 1;
	while(nLow <= nHigh)
	{
		int nMid = (nLow + nHigh) / 2;
		OBJID id = m_setObj[nMid]->GetID();
		if(idObj == id)
		{
			nPos = nMid;
			return true;
		}
		else if(idObj < id)
			nHigh = nMid - 1;
		else if(idObj > id)
			nLow = nMid + 1;
	}
	nPos = nLow;
	if(nPos < 0)
		nPos = 0;
	return false;
}
template<class T>
bool CGameObjOrderSet<T>::DelObj(OBJID idObj)
{
	CHECKF(idObj);
	int nPos = 0;
	if(FindObj(idObj, nPos))
	{	T* pObj = m_setObj[nPos];
		IF_OK(pObj)
		{
			m_setObj.erase(m_setObj.begin() + nPos);
			if(m_bOwner)
				pObj->ReleaseByOwner();
			return true;
		}
	}
	return false;
}

template<class T>
T* CGameObjOrderSet<T>::GetObj(OBJID idObj)
{
	int nPos = 0;
	if(FindObj(idObj, nPos))
		return m_setObj[nPos];
	return NULL;
}
template<class T>
T* CGameObjOrderSet<T>::PopObj(OBJID idObj)
{
	ASSERT(m_bOwner);

	int nPos = 0;
	if(FindObj(idObj, nPos))
	{
		T* pObj = m_setObj[nPos];
		if(m_bOwner)
			m_setObj.erase(m_setObj.begin() + nPos);
		return pObj;
	}
	return NULL;
}
