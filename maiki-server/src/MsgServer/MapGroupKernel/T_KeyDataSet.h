#if !defined(MK_T_KEYDATASET_H)
#define MK_T_KEYDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "I_mydb.h"
#include "AutoPtr.h"
#include <map>

template<class T>
class CKeyDataSet
{
public:
	CKeyDataSet()					{}
	virtual ~CKeyDataSet();	void	Release()	{ delete this; }
	T*		GetObj(OBJID idKey)		{ return m_setData[idKey]; }
protected:
	typedef	std::map<OBJID, T*>	DATA_SET;
	DATA_SET		m_setData;

public:
	bool	Create(LPCTSTR szSQL, IDatabase* pDb, int nKeyIdx)
	{
		CHECKF(pDb);
		CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
		if(pRes)
		{
			for(UINT i = 0; i < pRes->RecordCount(); i++)
			{
				T* pData = T::CreateNew();
				if(!pData || !pData->Create(pRes))
					return false;
				m_setData[pRes->GetInt(nKeyIdx)] = pData;
				pRes->MoveNext();
			}
		}
		return true;
	}
};

template<class T>
CKeyDataSet<T>::~CKeyDataSet()
{
	for(typename DATA_SET::iterator it = m_setData.begin(); it != m_setData.end(); it++)
	{
		if(it->second)
			it->second->Release();
		it->second = NULL;
	}
}

#endif
